// qcommon/qcommon_core: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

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

// AnimName_Set (00011060)
// AnimName_Set (ecx the record; name): h = rotl(h, 5) ^ c over the name, letters through tolower; then the name copied
// (strncpy of 27, the last byte left 0 by the clearing) and lowered. Returns the record
void AnimName_Set(X86Context& c) {
    Push(c, c.ebx);  // 00011060 push ebx
    c.ebx = 0u;  // 00011061 xor ebx, ebx
    Push(c, c.ebp);  // 00011063 push ebp
    Push(c, c.esi);  // 00011064 push esi
    c.esi = c.ecx;  // 00011065 mov esi, ecx
    c.ebp = c.esi + 0x4u;  // 00011067 lea ebp, [esi+0x04]
    Push(c, c.edi);  // 0001106A push edi
    c.edi = R32(c.esp + 0x14u);  // 0001106B mov edi, [esp+0x14]
    W32(c.esi, c.ebx);  // 0001106F mov [esi], ebx
    W32(c.ebp, c.ebx);  // 00011071 mov [ebp], ebx
    W32(c.esi + 0x8u, c.ebx);  // 00011074 mov [esi+0x08], ebx
    W32(c.esi + 0xCu, c.ebx);  // 00011077 mov [esi+0x0C], ebx
    W32(c.esi + 0x10u, c.ebx);  // 0001107A mov [esi+0x10], ebx
    W32(c.esi + 0x14u, c.ebx);  // 0001107D mov [esi+0x14], ebx
    W32(c.esi + 0x18u, c.ebx);  // 00011080 mov [esi+0x18], ebx
    W32(c.esi + 0x1Cu, c.ebx);  // 00011083 mov [esi+0x1C], ebx
    W32(c.esi, c.ebx);  // 00011086 mov [esi], ebx
    if (uint32_t(R8(c.edi)) == (c.ebx & 0xFF)) goto loc_000110CA;  // 0001108A jz 0x000110CA
    // 0001108C lea esp, [esp] (filler)
loc_00011090:
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.edi)))));  // 00011090 movsx eax, byte ptr [edi]
    Push(c, c.eax);  // 00011093 push eax
    CallAt(c, 0x001EEF49, 0x00011099);  // 00011094 call 0x001EEF49
    c.esp = c.esp + 0x4u;  // 00011099 add esp, 0x04
    if (c.eax != 0) {  // 0001109E jz 0x000110AE
        c.ecx = uint32_t(int32_t(int8_t(uint32_t(R8(c.edi)))));  // 000110A0 movsx ecx, byte ptr [edi]
        Push(c, c.ecx);  // 000110A3 push ecx
        CallAt(c, 0x001EED48, 0x000110A9);  // 000110A4 call 0x001EED48
        c.esp = c.esp + 0x4u;  // 000110A9 add esp, 0x04
        goto loc_000110B1;  // 000110AC jmp 0x000110B1
    }
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.edi)))));  // 000110AE movsx eax, byte ptr [edi]
loc_000110B1:
    c.ecx = R32(c.esi);  // 000110B1 mov ecx, [esi]
    c.edx = c.ecx;  // 000110B3 mov edx, ecx
    c.edx = c.edx >> 27u;  // 000110B5 shr edx, 0x1B
    c.ecx = c.ecx << 5u;  // 000110B8 shl ecx, 0x05
    c.edx = c.edx | c.ecx;  // 000110BB or edx, ecx
    c.edx = c.edx ^ c.eax;  // 000110BD xor edx, eax
    c.edi = c.edi + 1u;  // 000110BF inc edi
    W32(c.esi, c.edx);  // 000110C0 mov [esi], edx
    if (uint32_t(R8(c.edi)) != (c.ebx & 0xFF)) goto loc_00011090;  // 000110C4 jnz 0x00011090
    c.edi = R32(c.esp + 0x14u);  // 000110C6 mov edi, [esp+0x14]
loc_000110CA:
    Push(c, 0x1Bu);  // 000110CA push 0x1B
    Push(c, c.edi);  // 000110CC push edi
    Push(c, c.ebp);  // 000110CD push ebp
    CallAt(c, 0x001EED80, 0x000110D3);  // 000110CE call 0x001EED80
    Push(c, c.ebp);  // 000110D3 push ebp
    CallAt(c, 0x001FA3B2, 0x000110D9);  // 000110D4 call 0x001FA3B2
    c.esp = c.esp + 0x10u;  // 000110D9 add esp, 0x10
    c.edi = Pop(c);  // 000110DC pop edi
    c.eax = c.esi;  // 000110DD mov eax, esi
    c.esi = Pop(c);  // 000110DF pop esi
    c.ebp = Pop(c);  // 000110E0 pop ebp
    c.ebx = Pop(c);  // 000110E1 pop ebx
    return Ret(c, 0x4);  // 000110E2 ret 0x04
}

// std_list_Clear (00015810)
// std_list_Clear: a list's nodes (head +4, size +8) freed, the head linked to itself and the size 0; eax and ecx
// left at the head
void std_list_Clear(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esi + 0x4u);  // 00015810 mov ecx, [esi+0x04]
    c.eax = R32(c.ecx);  // 00015813 mov eax, [ecx]
    W32(c.ecx, c.ecx);  // 00015815 mov [ecx], ecx
    c.ecx = R32(c.esi + 0x4u);  // 00015817 mov ecx, [esi+0x04]
    W32(c.ecx + 0x4u, c.ecx);  // 0001581A mov [ecx+0x04], ecx
    ua = c.eax; ub = R32(c.esi + 0x4u);
    W32(c.esi + 0x8u, 0x0u);  // 00015820 mov dword ptr [esi+0x08], 0x00
    if (ua == ub) goto loc_00015845;  // 00015827 jz 0x00015845
    Push(c, c.edi);  // 00015829 push edi
    // 0001582A lea ebx, [ebx] (filler)
loc_00015830:
    c.edi = R32(c.eax);  // 00015830 mov edi, [eax]
    Push(c, c.eax);  // 00015832 push eax
    CallAt(c, 0x000428D0, 0x00015838);  // 00015833 call 0x000428D0
    c.ecx = R32(c.esi + 0x4u);  // 00015838 mov ecx, [esi+0x04]
    c.esp = c.esp + 0x4u;  // 0001583B add esp, 0x04
    ua = c.edi; ub = c.ecx;
    c.eax = c.edi;  // 00015840 mov eax, edi
    if (ua != ub) goto loc_00015830;  // 00015842 jnz 0x00015830
    c.edi = Pop(c);  // 00015844 pop edi
loc_00015845:
    return Ret(c);  // 00015845 ret
}

// BuyNode8 (00015850)
// std_list_BuyNode8: a node (next, prev, then the 8-byte value read through `value`) from Z_Malloc
void BuyNode8(X86Context& c) {
    Push(c, c.ebp);  // 00015850 push ebp
    c.ebp = c.esp;  // 00015851 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 00015853 push 0xFFFFFFFF
    Push(c, 0x372510u);  // 00015855 push 0x372510
    c.eax = R32(c.fs_base);  // 0001585A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00015860 push eax
    W32(c.fs_base, c.esp);  // 00015861 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00015868 sub esp, 0x0C
    Push(c, c.ebx);  // 0001586B push ebx
    Push(c, c.esi);  // 0001586C push esi
    Push(c, c.edi);  // 0001586D push edi
    W32(c.ebp - 0x10u, c.esp);  // 0001586E mov [ebp-0x10], esp
    c.esi = c.ecx;  // 00015871 mov esi, ecx
    Push(c, 0x10u);  // 00015873 push 0x10
    CallAt(c, 0x00042C10, 0x0001587A);  // 00015875 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0001587A add esp, 0x04
    W32(c.ebp - 0x14u, c.eax);  // 0001587D mov [ebp-0x14], eax
    W32(c.ebp - 0x4u, 0x0u);  // 00015880 mov dword ptr [ebp-0x04], 0x00
    W32(c.ebp - 0x18u, c.eax);  // 00015887 mov [ebp-0x18], eax
    if (c.eax != 0) {  // 0001588C jz 0x000158A4
        c.ecx = R32(c.ebp + 0x8u);  // 0001588E mov ecx, [ebp+0x08]
        W32(c.eax, c.ecx);  // 00015891 mov [eax], ecx
        c.edx = R32(c.ebp + 0xCu);  // 00015893 mov edx, [ebp+0x0C]
        W32(c.eax + 0x4u, c.edx);  // 00015896 mov [eax+0x04], edx
        c.ecx = R32(c.esi);  // 00015899 mov ecx, [esi]
        W32(c.eax + 0x8u, c.ecx);  // 0001589B mov [eax+0x08], ecx
        c.edx = R32(c.esi + 0x4u);  // 0001589E mov edx, [esi+0x04]
        W32(c.eax + 0xCu, c.edx);  // 000158A1 mov [eax+0x0C], edx
    }
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 000158A4 mov dword ptr [ebp-0x04], 0xFFFFFFFF
    c.ecx = R32(c.ebp - 0xCu);  // 000158AB mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 000158AE mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 000158B5 pop edi
    c.esi = Pop(c);  // 000158B6 pop esi
    c.ebx = Pop(c);  // 000158B7 pop ebx
    c.esp = c.ebp;  // 000158B8 mov esp, ebp
    c.ebp = Pop(c);  // 000158BA pop ebp
    return Ret(c, 0x8);  // 000158BB ret 0x08
}

// NameMap_NodeCtor (000158E0)
// NameMap_NodeCtor: a name map's node built: links ecx and edx (+0, +4), the value (+8) and the 32-byte fixed name
// (+0xc, its length byte +0x2b) from the source (value +0, name +4); the length is stored into the pushed ecx slot,
// which the game pops back into ecx
void NameMap_NodeCtor(X86Context& c) {
    Push(c, c.ecx);  // 000158E0 push ecx
    W32(c.esi, c.ecx);  // 000158E1 mov [esi], ecx
    W32(c.esi + 0x4u, c.edx);  // 000158E3 mov [esi+0x04], edx
    c.ecx = R32(c.eax);  // 000158E6 mov ecx, [eax]
    c.eax = c.eax + 0x4u;  // 000158E8 add eax, 0x04
    Push(c, c.edi);  // 000158EB push edi
    W32(c.esi + 0x8u, c.ecx);  // 000158EC mov [esi+0x08], ecx
    c.edx = uint32_t(R8(c.eax + 0x1Fu));  // 000158EF movzx edx, byte ptr [eax+0x1F]
    Push(c, c.edx);  // 000158F3 push edx
    Push(c, c.eax);  // 000158F4 push eax
    Push(c, 0x1Fu);  // 000158F5 push 0x1F
    c.eax = c.esp + 0x10u;  // 000158F7 lea eax, [esp+0x10]
    Push(c, c.eax);  // 000158FB push eax
    c.edi = c.esi + 0xCu;  // 000158FC lea edi, [esi+0x0C]
    Push(c, c.edi);  // 000158FF push edi
    CallAt(c, 0x00044370, 0x00015905);  // 00015900 call 0x00044370
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x18u)));  // 00015905 mov cl, byte ptr [esp+0x18]
    c.esp = c.esp + 0x14u;  // 00015909 add esp, 0x14
    W8(c.edi + 0x1Fu, uint8_t((c.ecx & 0xFF)));  // 0001590C mov byte ptr [edi+0x1F], cl
    c.eax = c.esi;  // 0001590F mov eax, esi
    c.edi = Pop(c);  // 00015911 pop edi
    c.ecx = Pop(c);  // 00015912 pop ecx
    return Ret(c);  // 00015913 ret
}

// Reserve (00015A10)
// DynArray_Reserve: an array (data +0, capacity +4, count +8) given room for n words when it has less: new zeroed
// data, the words copied over, the old data freed
void Reserve(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 00015A10 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 00015A11 mov ebp, [esp+0x08]
    Push(c, c.esi);  // 00015A15 push esi
    c.esi = c.ecx;  // 00015A16 mov esi, ecx
    if (c.ebp <= R32(c.esi + 0x4u)) goto loc_00015A84;  // 00015A1B jbe 0x00015A84
    c.eax = R32(c.esi + 0x8u);  // 00015A1D mov eax, [esi+0x08]
    Push(c, c.ebx);  // 00015A20 push ebx
    Push(c, c.edi);  // 00015A21 push edi
    Push(c, c.eax);  // 00015A22 push eax
    Push(c, c.ebp);  // 00015A23 push ebp
    CallAt(c, 0x0001B660, 0x00015A29);  // 00015A24 call 0x0001B660
    c.ecx = R32(c.esi + 0x8u);  // 00015A29 mov ecx, [esi+0x08]
    c.edi = c.eax;  // 00015A2C mov edi, eax
    c.eax = 0u;  // 00015A2E xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_00015A44;  // 00015A32 jbe 0x00015A44
loc_00015A34:
    c.ecx = R32(c.esi);  // 00015A34 mov ecx, [esi]
    c.edx = R32(c.ecx + c.eax * 4);  // 00015A36 mov edx, [ecx+eax*4]
    W32(c.edi + c.eax * 4, c.edx);  // 00015A39 mov [edi+eax*4], edx
    c.ecx = R32(c.esi + 0x8u);  // 00015A3C mov ecx, [esi+0x08]
    c.eax = c.eax + 1u;  // 00015A3F inc eax
    if (c.eax < c.ecx) goto loc_00015A34;  // 00015A42 jb 0x00015A34
loc_00015A44:
    c.ebx = R32(c.esi);  // 00015A44 mov ebx, [esi]
    if (c.ebx != 0) {  // 00015A48 jz 0x00015A7D
        c.ecx = R32(0x95F4A4u);  // 00015A4A mov ecx, [0x0095F4A4]
        Push(c, c.ebx);  // 00015A50 push ebx
        CallAt(c, 0x00044960, 0x00015A56);  // 00015A51 call 0x00044960
        ua = (c.eax & 0xFF);
        Push(c, c.ebx);  // 00015A58 push ebx
        if (ua != 0) {  // 00015A59 jz 0x00015A72
            c.ecx = R32(0x95F4A4u);  // 00015A5B mov ecx, [0x0095F4A4]
            CallAt(c, 0x00044910, 0x00015A66);  // 00015A61 call 0x00044910
            W32(c.esi, c.edi);  // 00015A66 mov [esi], edi
            c.edi = Pop(c);  // 00015A68 pop edi
            c.ebx = Pop(c);  // 00015A69 pop ebx
            W32(c.esi + 0x4u, c.ebp);  // 00015A6A mov [esi+0x04], ebp
            c.esi = Pop(c);  // 00015A6D pop esi
            c.ebp = Pop(c);  // 00015A6E pop ebp
            return Ret(c, 0x4);  // 00015A6F ret 0x04
        }
        c.ecx = R32(0x95F4A0u);  // 00015A72 mov ecx, [0x0095F4A0]
        CallAt(c, 0x00042E30, 0x00015A7D);  // 00015A78 call 0x00042E30
    }
    W32(c.esi, c.edi);  // 00015A7D mov [esi], edi
    c.edi = Pop(c);  // 00015A7F pop edi
    W32(c.esi + 0x4u, c.ebp);  // 00015A80 mov [esi+0x04], ebp
    c.ebx = Pop(c);  // 00015A83 pop ebx
loc_00015A84:
    c.esi = Pop(c);  // 00015A84 pop esi
    c.ebp = Pop(c);  // 00015A85 pop ebp
    return Ret(c, 0x4);  // 00015A86 ret 0x04
}

// ResizeZeroed (00015A90)
// DynArray_ResizeZeroed: the count set to n; new slots within the capacity set to 0; past it, new zeroed data of the
// given capacity, the old words copied over and the old data freed
void ResizeZeroed(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 00015A90 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00015A91 mov ebx, [esp+0x08]
    Push(c, c.esi);  // 00015A95 push esi
    c.esi = c.ecx;  // 00015A96 mov esi, ecx
    if (c.ebx > R32(c.esi + 0x4u)) goto loc_00015AD1;  // 00015A9B jnbe 0x00015AD1
    c.eax = R32(c.esi + 0x8u);  // 00015A9D mov eax, [esi+0x08]
    if (c.ebx <= c.eax) goto loc_00015B46;  // 00015AA2 jbe 0x00015B46
    c.ecx = R32(c.esi);  // 00015AA8 mov ecx, [esi]
    c.eax = c.ecx + c.eax * 4;  // 00015AAA lea eax, [ecx+eax*4]
    c.ecx = c.ecx + c.ebx * 4;  // 00015AAD lea ecx, [ecx+ebx*4]
    if (c.eax == c.ecx) goto loc_00015B46;  // 00015AB2 jz 0x00015B46
loc_00015AB8:
    if (c.eax != 0) {  // 00015ABA jz 0x00015AC2
        W32(c.eax, 0x0u);  // 00015ABC mov dword ptr [eax], 0x00
    }
    c.eax = c.eax + 0x4u;  // 00015AC2 add eax, 0x04
    if (c.eax != c.ecx) goto loc_00015AB8;  // 00015AC7 jnz 0x00015AB8
    W32(c.esi + 0x8u, c.ebx);  // 00015AC9 mov [esi+0x08], ebx
    c.esi = Pop(c);  // 00015ACC pop esi
    c.ebx = Pop(c);  // 00015ACD pop ebx
    return Ret(c, 0x8);  // 00015ACE ret 0x08
loc_00015AD1:
    c.eax = R32(c.esp + 0x10u);  // 00015AD1 mov eax, [esp+0x10]
    Push(c, c.ebp);  // 00015AD5 push ebp
    Push(c, c.edi);  // 00015AD6 push edi
    Push(c, c.eax);  // 00015AD7 push eax
    c.ecx = c.esi;  // 00015AD8 mov ecx, esi
    CallAt(c, 0x0001B6D0, 0x00015ADF);  // 00015ADA call 0x0001B6D0
    c.ebp = c.eax;  // 00015ADF mov ebp, eax
    c.eax = 0u;  // 00015AE1 xor eax, eax
loc_00015AE3:
    c.ecx = R32(c.esi + 0x8u);  // 00015AE3 mov ecx, [esi+0x08]
    if (c.ecx >= c.ebx) c.ecx = c.ebx;  // 00015AE8 cmovnb ecx, ebx
    if (c.eax < c.ecx) {  // 00015AED jnb 0x00015AFB
        c.ecx = R32(c.esi);  // 00015AEF mov ecx, [esi]
        c.edx = R32(c.ecx + c.eax * 4);  // 00015AF1 mov edx, [ecx+eax*4]
        W32(c.ebp + c.eax * 4, c.edx);  // 00015AF4 mov [ebp+eax*4], edx
        c.eax = c.eax + 1u;  // 00015AF8 inc eax
        goto loc_00015AE3;  // 00015AF9 jmp 0x00015AE3
    }
    c.edi = R32(c.esi);  // 00015AFB mov edi, [esi]
    if (c.edi != 0) {  // 00015AFF jz 0x00015B3B
        c.ecx = R32(0x95F4A4u);  // 00015B01 mov ecx, [0x0095F4A4]
        Push(c, c.edi);  // 00015B07 push edi
        CallAt(c, 0x00044960, 0x00015B0D);  // 00015B08 call 0x00044960
        ua = (c.eax & 0xFF);
        Push(c, c.edi);  // 00015B0F push edi
        if (ua != 0) {  // 00015B10 jz 0x00015B30
            c.ecx = R32(0x95F4A4u);  // 00015B12 mov ecx, [0x0095F4A4]
            CallAt(c, 0x00044910, 0x00015B1D);  // 00015B18 call 0x00044910
            c.eax = R32(c.esp + 0x18u);  // 00015B1D mov eax, [esp+0x18]
            c.edi = Pop(c);  // 00015B21 pop edi
            W32(c.esi, c.ebp);  // 00015B22 mov [esi], ebp
            c.ebp = Pop(c);  // 00015B24 pop ebp
            W32(c.esi + 0x8u, c.ebx);  // 00015B25 mov [esi+0x08], ebx
            W32(c.esi + 0x4u, c.eax);  // 00015B28 mov [esi+0x04], eax
            c.esi = Pop(c);  // 00015B2B pop esi
            c.ebx = Pop(c);  // 00015B2C pop ebx
            return Ret(c, 0x8);  // 00015B2D ret 0x08
        }
        c.ecx = R32(0x95F4A0u);  // 00015B30 mov ecx, [0x0095F4A0]
        CallAt(c, 0x00042E30, 0x00015B3B);  // 00015B36 call 0x00042E30
    }
    c.eax = R32(c.esp + 0x18u);  // 00015B3B mov eax, [esp+0x18]
    c.edi = Pop(c);  // 00015B3F pop edi
    W32(c.esi, c.ebp);  // 00015B40 mov [esi], ebp
    W32(c.esi + 0x4u, c.eax);  // 00015B42 mov [esi+0x04], eax
    c.ebp = Pop(c);  // 00015B45 pop ebp
loc_00015B46:
    W32(c.esi + 0x8u, c.ebx);  // 00015B46 mov [esi+0x08], ebx
    c.esi = Pop(c);  // 00015B49 pop esi
    c.ebx = Pop(c);  // 00015B4A pop ebx
    return Ret(c, 0x8);  // 00015B4B ret 0x08
}

// DynArray_PushBack (00015B50)
// DynArray_PushBack: a word added at the end (the value read through a pointer), the array grown to count + 4 first
// when full (its old data back to the small heap or the script heap)
void DynArray_PushBack(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00015B50 push esi
    c.esi = c.ecx;  // 00015B51 mov esi, ecx
    c.eax = R32(c.esi + 0x8u);  // 00015B53 mov eax, [esi+0x08]
    if (c.eax < R32(c.esi + 0x4u)) goto loc_00015BBD;  // 00015B59 jb 0x00015BBD
    Push(c, c.ebx);  // 00015B5B push ebx
    Push(c, c.ebp);  // 00015B5C push ebp
    c.ebp = c.eax + 0x4u;  // 00015B5D lea ebp, [eax+0x04]
    Push(c, c.edi);  // 00015B60 push edi
    c.eax = c.eax + 1u;  // 00015B61 inc eax
    Push(c, c.eax);  // 00015B62 push eax
    Push(c, c.ebp);  // 00015B63 push ebp
    c.ecx = c.esi;  // 00015B64 mov ecx, esi
    CallAt(c, 0x0001B660, 0x00015B6B);  // 00015B66 call 0x0001B660
    c.ecx = R32(c.esi + 0x8u);  // 00015B6B mov ecx, [esi+0x08]
    c.edi = c.eax;  // 00015B6E mov edi, eax
    c.eax = 0u;  // 00015B70 xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_00015B86;  // 00015B74 jbe 0x00015B86
loc_00015B76:
    c.ecx = R32(c.esi);  // 00015B76 mov ecx, [esi]
    c.edx = R32(c.ecx + c.eax * 4);  // 00015B78 mov edx, [ecx+eax*4]
    W32(c.edi + c.eax * 4, c.edx);  // 00015B7B mov [edi+eax*4], edx
    c.ecx = R32(c.esi + 0x8u);  // 00015B7E mov ecx, [esi+0x08]
    c.eax = c.eax + 1u;  // 00015B81 inc eax
    if (c.eax < c.ecx) goto loc_00015B76;  // 00015B84 jb 0x00015B76
loc_00015B86:
    c.ebx = R32(c.esi);  // 00015B86 mov ebx, [esi]
    if (c.ebx == 0) goto loc_00015BB5;  // 00015B8A jz 0x00015BB5
    c.ecx = R32(0x95F4A4u);  // 00015B8C mov ecx, [0x0095F4A4]
    Push(c, c.ebx);  // 00015B92 push ebx
    CallAt(c, 0x00044960, 0x00015B98);  // 00015B93 call 0x00044960
    ua = (c.eax & 0xFF);
    Push(c, c.ebx);  // 00015B9A push ebx
    if (ua != 0) {  // 00015B9B jz 0x00015BAA
        c.ecx = R32(0x95F4A4u);  // 00015B9D mov ecx, [0x0095F4A4]
        CallAt(c, 0x00044910, 0x00015BA8);  // 00015BA3 call 0x00044910
        goto loc_00015BB5;  // 00015BA8 jmp 0x00015BB5
    }
    c.ecx = R32(0x95F4A0u);  // 00015BAA mov ecx, [0x0095F4A0]
    CallAt(c, 0x00042E30, 0x00015BB5);  // 00015BB0 call 0x00042E30
loc_00015BB5:
    W32(c.esi, c.edi);  // 00015BB5 mov [esi], edi
    c.edi = Pop(c);  // 00015BB7 pop edi
    W32(c.esi + 0x4u, c.ebp);  // 00015BB8 mov [esi+0x04], ebp
    c.ebp = Pop(c);  // 00015BBB pop ebp
    c.ebx = Pop(c);  // 00015BBC pop ebx
loc_00015BBD:
    c.eax = R32(c.esi + 0x8u);  // 00015BBD mov eax, [esi+0x08]
    c.edx = R32(c.esp + 0x8u);  // 00015BC0 mov edx, [esp+0x08]
    c.ecx = R32(c.esi);  // 00015BC4 mov ecx, [esi]
    c.edx = R32(c.edx);  // 00015BC6 mov edx, [edx]
    W32(c.ecx + c.eax * 4, c.edx);  // 00015BC8 mov [ecx+eax*4], edx
    W32(c.esi + 0x8u, R32(c.esi + 0x8u) + 1u);  // 00015BCB inc [esi+0x08]
    c.esi = Pop(c);  // 00015BCE pop esi
    return Ret(c, 0x4);  // 00015BCF ret 0x04
}

// VehPathNode_GetString (00016A30)
// VehPathNode_GetString (out, node index): out made as a copy of the node's script string at off (+4 its name, +0x10
// its target), an empty string for index -1 or a missing node; eax out
void VehPathNode_GetString(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x8u);  // 00016A30 mov ecx, [esp+0x08]
    c.eax = R32(c.ecx * 4 + 0x95C228u);  // 00016A34 mov eax, [ecx*4+0x95C228]
    ua = c.eax;
    Push(c, c.esi);  // 00016A3D push esi
    if (ua == 0) goto loc_00016A58;  // 00016A3E jz 0x00016A58
    if (c.ecx == 0xFFFFFFFFu) goto loc_00016A58;  // 00016A43 jz 0x00016A58
    c.esi = R32(c.esp + 0x8u);  // 00016A45 mov esi, [esp+0x08]
    c.eax = c.eax + 0x4u;  // 00016A49 add eax, 0x04
    Push(c, c.eax);  // 00016A4C push eax
    c.ecx = c.esi;  // 00016A4D mov ecx, esi
    CallAt(c, 0x0011D5E0, 0x00016A54);  // 00016A4F call 0x0011D5E0
    c.eax = c.esi;  // 00016A54 mov eax, esi
    c.esi = Pop(c);  // 00016A56 pop esi
    return Ret(c);  // 00016A57 ret
loc_00016A58:
    c.esi = R32(c.esp + 0x8u);  // 00016A58 mov esi, [esp+0x08]
    Push(c, 0x0u);  // 00016A5C push 0x00
    c.ecx = c.esi;  // 00016A5E mov ecx, esi
    CallAt(c, 0x0011D5D0, 0x00016A65);  // 00016A60 call 0x0011D5D0
    c.eax = c.esi;  // 00016A65 mov eax, esi
    c.esi = Pop(c);  // 00016A67 pop esi
    return Ret(c);  // 00016A68 ret
}

// VehPathNode_GetString_00016C20 (00016C20)
// VehPathNode_GetString (out, node index): out made as a copy of the node's script string at off (+4 its name, +0x10
// its target), an empty string for index -1 or a missing node; eax out
void VehPathNode_GetString_00016C20(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x8u);  // 00016C20 mov ecx, [esp+0x08]
    c.eax = R32(c.ecx * 4 + 0x95C228u);  // 00016C24 mov eax, [ecx*4+0x95C228]
    ua = c.eax;
    Push(c, c.esi);  // 00016C2D push esi
    if (ua == 0) goto loc_00016C48;  // 00016C2E jz 0x00016C48
    if (c.ecx == 0xFFFFFFFFu) goto loc_00016C48;  // 00016C33 jz 0x00016C48
    c.esi = R32(c.esp + 0x8u);  // 00016C35 mov esi, [esp+0x08]
    c.eax = c.eax + 0x10u;  // 00016C39 add eax, 0x10
    Push(c, c.eax);  // 00016C3C push eax
    c.ecx = c.esi;  // 00016C3D mov ecx, esi
    CallAt(c, 0x0011D5E0, 0x00016C44);  // 00016C3F call 0x0011D5E0
    c.eax = c.esi;  // 00016C44 mov eax, esi
    c.esi = Pop(c);  // 00016C46 pop esi
    return Ret(c);  // 00016C47 ret
loc_00016C48:
    c.esi = R32(c.esp + 0x8u);  // 00016C48 mov esi, [esp+0x08]
    Push(c, 0x0u);  // 00016C4C push 0x00
    c.ecx = c.esi;  // 00016C4E mov ecx, esi
    CallAt(c, 0x0011D5D0, 0x00016C55);  // 00016C50 call 0x0011D5D0
    c.eax = c.esi;  // 00016C55 mov eax, esi
    c.esi = Pop(c);  // 00016C57 pop esi
    return Ret(c);  // 00016C58 ret
}

// NameTable12_FindFrom1 (00026050)
// NameTable12_FindFrom1: the 12-byte record (+0 its name) of a table (+0 count, +4 records) whose name matches,
// record 0 left out; 0 for none
void NameTable12_FindFrom1(X86Context& c) {
    uint32_t fa = 0, fb = 0;
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00026050 push ebx
    Push(c, c.ebp);  // 00026051 push ebp
    c.ebp = R32(c.eax);  // 00026052 mov ebp, [eax]
    Push(c, c.esi);  // 00026054 push esi
    Push(c, c.edi);  // 00026055 push edi
    c.edi = 0x1u;  // 00026056 mov edi, 0x01
    if (c.ebp <= c.edi) goto loc_000260A6;  // 0002605D jbe 0x000260A6
    c.edx = R32(c.eax + 0x4u);  // 0002605F mov edx, [eax+0x04]
loc_00026062:
    ua = c.edi; ub = c.ebp;
    c.eax = c.edi;  // 00026064 mov eax, edi
    if (ua >= ub) {  // 00026066 jb 0x0002606A
        c.eax = 0u;  // 00026068 xor eax, eax
    }
    c.esi = R32(c.esp + 0x14u);  // 0002606A mov esi, [esp+0x14]
    c.eax = c.eax + c.eax * 2;  // 0002606E lea eax, [eax+eax*2]
    c.eax = R32(c.edx + c.eax * 4);  // 00026071 mov eax, [edx+eax*4]
loc_00026074:
    SetLow8(c.ebx, uint32_t(R8(c.eax)));  // 00026074 mov bl, byte ptr [eax]
    SetLow8(c.ecx, (c.ebx & 0xFF));  // 00026076 mov cl, bl
    fa = (c.ebx & 0xFF); fb = uint32_t(R8(c.esi));  // 00026078 cmp bl, byte ptr [esi]
    if ((c.ebx & 0xFF) != uint32_t(R8(c.esi))) goto loc_00026098;  // 0002607A jnz 0x00026098
    if ((c.ecx & 0xFF) != 0) {  // 0002607E jz 0x00026094
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x1u)));  // 00026080 mov bl, byte ptr [eax+0x01]
        SetLow8(c.ecx, (c.ebx & 0xFF));  // 00026083 mov cl, bl
        fa = (c.ebx & 0xFF); fb = uint32_t(R8(c.esi + 0x1u));  // 00026085 cmp bl, byte ptr [esi+0x01]
        if ((c.ebx & 0xFF) != uint32_t(R8(c.esi + 0x1u))) goto loc_00026098;  // 00026088 jnz 0x00026098
        c.eax = c.eax + 0x2u;  // 0002608A add eax, 0x02
        c.esi = c.esi + 0x2u;  // 0002608D add esi, 0x02
        if ((c.ecx & 0xFF) != 0) goto loc_00026074;  // 00026092 jnz 0x00026074
    }
    c.eax = 0u;  // 00026094 xor eax, eax
    goto loc_0002609D;  // 00026096 jmp 0x0002609D
loc_00026098:
    c.eax = fa < fb ? 0xFFFFFFFFu : 0u;  // 00026098 sbb eax, eax
    c.eax = c.eax != 0 ? 0xFFFFFFFFu : 1u;  // 0002609A sbb eax, 0xFFFFFFFF
loc_0002609D:
    if (c.eax == 0) goto loc_000260AF;  // 0002609F jz 0x000260AF
    c.edi = c.edi + 1u;  // 000260A1 inc edi
    if (c.edi < c.ebp) goto loc_00026062;  // 000260A4 jb 0x00026062
loc_000260A6:
    c.edi = Pop(c);  // 000260A6 pop edi
    c.esi = Pop(c);  // 000260A7 pop esi
    c.ebp = Pop(c);  // 000260A8 pop ebp
    c.eax = 0u;  // 000260A9 xor eax, eax
    c.ebx = Pop(c);  // 000260AB pop ebx
    return Ret(c, 0x4);  // 000260AC ret 0x04
loc_000260AF:
    ua = c.edi; ub = c.ebp;
    c.eax = c.edi;  // 000260B1 mov eax, edi
    if (ua >= ub) {  // 000260B3 jb 0x000260B7
        c.eax = 0u;  // 000260B5 xor eax, eax
    }
    c.edi = Pop(c);  // 000260B7 pop edi
    c.esi = Pop(c);  // 000260B8 pop esi
    c.ecx = c.eax + c.eax * 2;  // 000260B9 lea ecx, [eax+eax*2]
    c.ebp = Pop(c);  // 000260BC pop ebp
    c.eax = c.edx + c.ecx * 4;  // 000260BD lea eax, [edx+ecx*4]
    c.ebx = Pop(c);  // 000260C0 pop ebx
    return Ret(c, 0x4);  // 000260C1 ret 0x04
}

// BlockTail80_Clear (000261D0)
// BlockTail80_Clear: the words +0x80 to +0xfc of a block cleared; ecx 0, as the game leaves it
void BlockTail80_Clear(X86Context& c) {
    c.ecx = 0u;  // 000261D0 xor ecx, ecx
    W32(c.eax + 0x80u, c.ecx);  // 000261D2 mov [eax+0x80], ecx
    W32(c.eax + 0x84u, c.ecx);  // 000261D8 mov [eax+0x84], ecx
    W32(c.eax + 0x88u, c.ecx);  // 000261DE mov [eax+0x88], ecx
    W32(c.eax + 0x8Cu, c.ecx);  // 000261E4 mov [eax+0x8C], ecx
    W32(c.eax + 0x90u, c.ecx);  // 000261EA mov [eax+0x90], ecx
    W32(c.eax + 0x94u, c.ecx);  // 000261F0 mov [eax+0x94], ecx
    W32(c.eax + 0x98u, c.ecx);  // 000261F6 mov [eax+0x98], ecx
    W32(c.eax + 0x9Cu, c.ecx);  // 000261FC mov [eax+0x9C], ecx
    W32(c.eax + 0xA0u, c.ecx);  // 00026202 mov [eax+0xA0], ecx
    W32(c.eax + 0xA4u, c.ecx);  // 00026208 mov [eax+0xA4], ecx
    W32(c.eax + 0xA8u, c.ecx);  // 0002620E mov [eax+0xA8], ecx
    W32(c.eax + 0xACu, c.ecx);  // 00026214 mov [eax+0xAC], ecx
    W32(c.eax + 0xB0u, c.ecx);  // 0002621A mov [eax+0xB0], ecx
    W32(c.eax + 0xB4u, c.ecx);  // 00026220 mov [eax+0xB4], ecx
    W32(c.eax + 0xB8u, c.ecx);  // 00026226 mov [eax+0xB8], ecx
    W32(c.eax + 0xBCu, c.ecx);  // 0002622C mov [eax+0xBC], ecx
    W32(c.eax + 0xC0u, c.ecx);  // 00026232 mov [eax+0xC0], ecx
    W32(c.eax + 0xC4u, c.ecx);  // 00026238 mov [eax+0xC4], ecx
    W32(c.eax + 0xC8u, c.ecx);  // 0002623E mov [eax+0xC8], ecx
    W32(c.eax + 0xCCu, c.ecx);  // 00026244 mov [eax+0xCC], ecx
    W32(c.eax + 0xD0u, c.ecx);  // 0002624A mov [eax+0xD0], ecx
    W32(c.eax + 0xD4u, c.ecx);  // 00026250 mov [eax+0xD4], ecx
    W32(c.eax + 0xD8u, c.ecx);  // 00026256 mov [eax+0xD8], ecx
    W32(c.eax + 0xDCu, c.ecx);  // 0002625C mov [eax+0xDC], ecx
    W32(c.eax + 0xE0u, c.ecx);  // 00026262 mov [eax+0xE0], ecx
    W32(c.eax + 0xE4u, c.ecx);  // 00026268 mov [eax+0xE4], ecx
    W32(c.eax + 0xE8u, c.ecx);  // 0002626E mov [eax+0xE8], ecx
    W32(c.eax + 0xECu, c.ecx);  // 00026274 mov [eax+0xEC], ecx
    W32(c.eax + 0xF0u, c.ecx);  // 0002627A mov [eax+0xF0], ecx
    W32(c.eax + 0xF4u, c.ecx);  // 00026280 mov [eax+0xF4], ecx
    W32(c.eax + 0xF8u, c.ecx);  // 00026286 mov [eax+0xF8], ecx
    W32(c.eax + 0xFCu, c.ecx);  // 0002628C mov [eax+0xFC], ecx
    return Ret(c);  // 00026292 ret
}

// Mem_SetAllocatorHooks (000938F0)
// Mem_SetAllocatorHooks: the aligned allocator's six hooks copied from a table
void Mem_SetAllocatorHooks(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000938F0 mov eax, [esp+0x04]
    c.ecx = R32(c.eax);  // 000938F4 mov ecx, [eax]
    W32(0x9098D8u, c.ecx);  // 000938F6 mov [0x009098D8], ecx
    c.edx = R32(c.eax + 0x4u);  // 000938FC mov edx, [eax+0x04]
    W32(0x9098DCu, c.edx);  // 000938FF mov [0x009098DC], edx
    c.ecx = R32(c.eax + 0x8u);  // 00093905 mov ecx, [eax+0x08]
    W32(0x9098E0u, c.ecx);  // 00093908 mov [0x009098E0], ecx
    c.edx = R32(c.eax + 0xCu);  // 0009390E mov edx, [eax+0x0C]
    W32(0x9098E4u, c.edx);  // 00093911 mov [0x009098E4], edx
    c.ecx = R32(c.eax + 0x10u);  // 00093917 mov ecx, [eax+0x10]
    W32(0x9098E8u, c.ecx);  // 0009391A mov [0x009098E8], ecx
    c.edx = R32(c.eax + 0x14u);  // 00093920 mov edx, [eax+0x14]
    W32(0x9098ECu, c.edx);  // 00093923 mov [0x009098EC], edx
    return Ret(c);  // 00093929 ret
}

// ScrField_IsFloatSet (0012B450)
// ScrField_IsFloatSet (out, ent): whether the float field is there with a value other than the undefined float
// (0x922eac; a NaN counts as set: ucomiss, then lahf and the parity test of ZF and PF); the value passes through a
// stack slot (the pushed ecx) into xmm1, xmm0 the undefined float
void ScrField_IsFloatSet(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0012B450 push ecx
    Push(c, c.esi);  // 0012B451 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012B452 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012B456 push esi
    CallAt(c, R32(0x922214u), 0x0012B45D);  // 0012B457 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012B45D add esp, 0x04
    if (c.eax != 0) {  // 0012B462 jz 0x0012B471
        Push(c, c.esi);  // 0012B464 push esi
        CallAt(c, 0x0011DB20, 0x0012B46A);  // 0012B465 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012B46A add esp, 0x04
        if (c.eax != 0) goto loc_0012B47B;  // 0012B46F jnz 0x0012B47B
    }
    c.eax = R32(c.esp + 0xCu);  // 0012B471 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012B475 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012B478 pop esi
    c.ecx = Pop(c);  // 0012B479 pop ecx
    return Ret(c);  // 0012B47A ret
loc_0012B47B:
    Push(c, 0xDF09FD77u);  // 0012B47B push 0xDF09FD77
    c.ecx = c.eax;  // 0012B480 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012B487);  // 0012B482 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 0012B489 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 0012B491 jz 0x0012B497
        c.eax = R32(c.eax);  // 0012B493 mov eax, [eax]
        goto loc_0012B4A1;  // 0012B495 jmp 0x0012B4A1
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0012B497 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 0012B49D mov eax, [esp+0x04]
loc_0012B4A1:
    W32(c.esp + 0x4u, c.eax);  // 0012B4A1 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 0012B4A5 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0012B4AE lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0012B4B2 jnp 0x0012B4C7
        c.eax = 0x1u;  // 0012B4B4 mov eax, 0x01
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0xCu);  // 0012B4BB mov eax, [esp+0x0C]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012B4BF setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B4C2 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012B4C4 pop esi
        c.ecx = Pop(c);  // 0012B4C5 pop ecx
        return Ret(c);  // 0012B4C6 ret
    }
    c.eax = 0u;  // 0012B4C7 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0xCu);  // 0012B4CB mov eax, [esp+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012B4CF setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B4D2 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012B4D4 pop esi
    c.ecx = Pop(c);  // 0012B4D5 pop ecx
    return Ret(c);  // 0012B4D6 ret
}

// ScrField_InitFloat (0012B580)
// ScrField_InitFloat (ent): the same with the undefined float (0x922eac), passed through a stack slot (the pushed ecx)
void ScrField_InitFloat(X86Context& c) {
    Push(c, c.ecx);  // 0012B580 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012B581 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012B585 push esi
    Push(c, c.eax);  // 0012B586 push eax
    CallAt(c, 0x0011DB20, 0x0012B58C);  // 0012B587 call 0x0011DB20
    c.esi = c.eax;  // 0012B58C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012B58E add esp, 0x04
    if (c.esi == 0) {  // 0012B593 jnz 0x0012B59A
        c.esi = 0x922E94u;  // 0012B595 mov esi, 0x922E94
    }
    Push(c, 0x3873520Au);  // 0012B59A push 0x3873520A
    c.ecx = c.esi;  // 0012B59F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012B5A6);  // 0012B5A1 call 0x0011DB70
    if (c.eax == 0) {  // 0012B5A8 jnz 0x0012B5C9
        LoadSS(c, 0, R32(0x922EACu));  // 0012B5AA movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0012B5B2 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 0012B5B8 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012B5BC push ecx
        Push(c, 0x3873520Au);  // 0012B5BD push 0x3873520A
        c.ecx = c.esi;  // 0012B5C2 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012B5C9);  // 0012B5C4 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012B5C9 pop esi
    c.ecx = Pop(c);  // 0012B5CA pop ecx
    return Ret(c);  // 0012B5CB ret
}

// ScrField_InitString (0012B660)
// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012B660 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0012B664 push eax
    CallAt(c, 0x0011DB20, 0x0012B66A);  // 0012B665 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0012B66A add esp, 0x04
    if (c.eax == 0) {  // 0012B66F jnz 0x0012B676
        c.eax = 0x922E94u;  // 0012B671 mov eax, 0x922E94
    }
    Push(c, 0x1A7E7545u);  // 0012B676 push 0x1A7E7545
    c.ecx = c.eax;  // 0012B67B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0012B682);  // 0012B67D call 0x00458DA0
    return Ret(c);  // 0012B682 ret
}

// ScrField_IsStringSet (0012B690)
// ScrField_IsStringSet (out, ent): whether the string field is a non-empty string: the key table's string get
// (0x52bd10) into a script string in the stack slot of the pushed ecx, its rep tested, the string released; dl the
// answer
void ScrField_IsStringSet(X86Context& c) {
    Push(c, c.ecx);  // 0012B690 push ecx
    Push(c, c.esi);  // 0012B691 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012B692 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012B696 push esi
    CallAt(c, R32(0x922214u), 0x0012B69D);  // 0012B697 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012B69D add esp, 0x04
    if (c.eax != 0) {  // 0012B6A2 jz 0x0012B6B1
        Push(c, c.esi);  // 0012B6A4 push esi
        CallAt(c, 0x0011DB20, 0x0012B6AA);  // 0012B6A5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012B6AA add esp, 0x04
        if (c.eax != 0) goto loc_0012B6BB;  // 0012B6AF jnz 0x0012B6BB
    }
    c.eax = R32(c.esp + 0xCu);  // 0012B6B1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012B6B5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012B6B8 pop esi
    c.ecx = Pop(c);  // 0012B6B9 pop ecx
    return Ret(c);  // 0012B6BA ret
loc_0012B6BB:
    Push(c, 0x1A7E7545u);  // 0012B6BB push 0x1A7E7545
    c.ecx = c.esp + 0x8u;  // 0012B6C0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0012B6C4 push ecx
    c.ecx = c.eax;  // 0012B6C5 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0012B6CC);  // 0012B6C7 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0012B6CC mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0012B6CE mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 0012B6D4 setnz dl
    c.ecx = c.esp + 0x4u;  // 0012B6D7 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0012B6DB mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x0012B6E2);  // 0012B6DD call 0x0011D640
    c.eax = c.esi;  // 0012B6E2 mov eax, esi
    c.esi = Pop(c);  // 0012B6E4 pop esi
    c.ecx = Pop(c);  // 0012B6E5 pop ecx
    return Ret(c);  // 0012B6E6 ret
}

// ScrField_IsIntSet (0012B870)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012B870 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012B871 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012B875 push esi
    CallAt(c, R32(0x922214u), 0x0012B87C);  // 0012B876 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012B87C add esp, 0x04
    if (c.eax != 0) {  // 0012B881 jz 0x0012B890
        Push(c, c.esi);  // 0012B883 push esi
        CallAt(c, 0x0011DB20, 0x0012B889);  // 0012B884 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012B889 add esp, 0x04
        if (c.eax != 0) goto loc_0012B899;  // 0012B88E jnz 0x0012B899
    }
    c.eax = R32(c.esp + 0x8u);  // 0012B890 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012B894 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012B897 pop esi
    return Ret(c);  // 0012B898 ret
loc_0012B899:
    Push(c, 0x8473DD9Du);  // 0012B899 push 0x8473DD9D
    c.ecx = c.eax;  // 0012B89E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012B8A5);  // 0012B8A0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012B8A7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012B8AD jz 0x0012B8BE
        c.eax = R32(c.eax);  // 0012B8AF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012B8B3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012B8B7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B8BA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012B8BC pop esi
        return Ret(c);  // 0012B8BD ret
    }
    c.eax = c.ecx;  // 0012B8BE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012B8C2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012B8C6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B8C9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012B8CB pop esi
    return Ret(c);  // 0012B8CC ret
}

// ScrField_InitZero (0012B970)
// ScrField_InitZero (ent): the same with 0 (a null object or entity field)
void ScrField_InitZero(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012B970 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012B974 push esi
    Push(c, c.eax);  // 0012B975 push eax
    CallAt(c, 0x0011DB20, 0x0012B97B);  // 0012B976 call 0x0011DB20
    c.esi = c.eax;  // 0012B97B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012B97D add esp, 0x04
    if (c.esi == 0) {  // 0012B982 jnz 0x0012B989
        c.esi = 0x922E94u;  // 0012B984 mov esi, 0x922E94
    }
    Push(c, 0x384AD510u);  // 0012B989 push 0x384AD510
    c.ecx = c.esi;  // 0012B98E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012B995);  // 0012B990 call 0x0011DB70
    if (c.eax == 0) {  // 0012B997 jnz 0x0012B9A6
        Push(c, c.eax);  // 0012B999 push eax
        Push(c, 0x384AD510u);  // 0012B99A push 0x384AD510
        c.ecx = c.esi;  // 0012B99F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012B9A6);  // 0012B9A1 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012B9A6 pop esi
    return Ret(c);  // 0012B9A7 ret
}

// ScrField_InitString_0012BAF0 (0012BAF0)
// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString_0012BAF0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012BAF0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0012BAF4 push eax
    CallAt(c, 0x0011DB20, 0x0012BAFA);  // 0012BAF5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0012BAFA add esp, 0x04
    if (c.eax == 0) {  // 0012BAFF jnz 0x0012BB06
        c.eax = 0x922E94u;  // 0012BB01 mov eax, 0x922E94
    }
    Push(c, 0x5D2529Au);  // 0012BB06 push 0x5D2529A
    c.ecx = c.eax;  // 0012BB0B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0012BB12);  // 0012BB0D call 0x00458DA0
    return Ret(c);  // 0012BB12 ret
}

// ScrField_InitFloat_0012BB80 (0012BB80)
// ScrField_InitFloat (ent): the same with the undefined float (0x922eac), passed through a stack slot (the pushed ecx)
void ScrField_InitFloat_0012BB80(X86Context& c) {
    Push(c, c.ecx);  // 0012BB80 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012BB81 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012BB85 push esi
    Push(c, c.eax);  // 0012BB86 push eax
    CallAt(c, 0x0011DB20, 0x0012BB8C);  // 0012BB87 call 0x0011DB20
    c.esi = c.eax;  // 0012BB8C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012BB8E add esp, 0x04
    if (c.esi == 0) {  // 0012BB93 jnz 0x0012BB9A
        c.esi = 0x922E94u;  // 0012BB95 mov esi, 0x922E94
    }
    Push(c, 0x7355C08u);  // 0012BB9A push 0x7355C08
    c.ecx = c.esi;  // 0012BB9F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012BBA6);  // 0012BBA1 call 0x0011DB70
    if (c.eax == 0) {  // 0012BBA8 jnz 0x0012BBC9
        LoadSS(c, 0, R32(0x922EACu));  // 0012BBAA movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0012BBB2 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 0012BBB8 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012BBBC push ecx
        Push(c, 0x7355C08u);  // 0012BBBD push 0x7355C08
        c.ecx = c.esi;  // 0012BBC2 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012BBC9);  // 0012BBC4 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012BBC9 pop esi
    c.ecx = Pop(c);  // 0012BBCA pop ecx
    return Ret(c);  // 0012BBCB ret
}

// ScrField_IsFloatSet_0012BBD0 (0012BBD0)
// ScrField_IsFloatSet (out, ent): whether the float field is there with a value other than the undefined float
// (0x922eac; a NaN counts as set: ucomiss, then lahf and the parity test of ZF and PF); the value passes through a
// stack slot (the pushed ecx) into xmm1, xmm0 the undefined float
void ScrField_IsFloatSet_0012BBD0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0012BBD0 push ecx
    Push(c, c.esi);  // 0012BBD1 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012BBD2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012BBD6 push esi
    CallAt(c, R32(0x922214u), 0x0012BBDD);  // 0012BBD7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012BBDD add esp, 0x04
    if (c.eax != 0) {  // 0012BBE2 jz 0x0012BBF1
        Push(c, c.esi);  // 0012BBE4 push esi
        CallAt(c, 0x0011DB20, 0x0012BBEA);  // 0012BBE5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012BBEA add esp, 0x04
        if (c.eax != 0) goto loc_0012BBFB;  // 0012BBEF jnz 0x0012BBFB
    }
    c.eax = R32(c.esp + 0xCu);  // 0012BBF1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012BBF5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012BBF8 pop esi
    c.ecx = Pop(c);  // 0012BBF9 pop ecx
    return Ret(c);  // 0012BBFA ret
loc_0012BBFB:
    Push(c, 0x7355C08u);  // 0012BBFB push 0x7355C08
    c.ecx = c.eax;  // 0012BC00 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012BC07);  // 0012BC02 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 0012BC09 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 0012BC11 jz 0x0012BC17
        c.eax = R32(c.eax);  // 0012BC13 mov eax, [eax]
        goto loc_0012BC21;  // 0012BC15 jmp 0x0012BC21
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0012BC17 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 0012BC1D mov eax, [esp+0x04]
loc_0012BC21:
    W32(c.esp + 0x4u, c.eax);  // 0012BC21 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 0012BC25 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0012BC2E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0012BC32 jnp 0x0012BC47
        c.eax = 0x1u;  // 0012BC34 mov eax, 0x01
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0xCu);  // 0012BC3B mov eax, [esp+0x0C]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012BC3F setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012BC42 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012BC44 pop esi
        c.ecx = Pop(c);  // 0012BC45 pop ecx
        return Ret(c);  // 0012BC46 ret
    }
    c.eax = 0u;  // 0012BC47 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0xCu);  // 0012BC4B mov eax, [esp+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012BC4F setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012BC52 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012BC54 pop esi
    c.ecx = Pop(c);  // 0012BC55 pop ecx
    return Ret(c);  // 0012BC56 ret
}

// ScrField_InitInt (0012BE10)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012BE10 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012BE14 push esi
    Push(c, c.eax);  // 0012BE15 push eax
    CallAt(c, 0x0011DB20, 0x0012BE1B);  // 0012BE16 call 0x0011DB20
    c.esi = c.eax;  // 0012BE1B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012BE1D add esp, 0x04
    if (c.esi == 0) {  // 0012BE22 jnz 0x0012BE29
        c.esi = 0x922E94u;  // 0012BE24 mov esi, 0x922E94
    }
    Push(c, 0x380A75C4u);  // 0012BE29 push 0x380A75C4
    c.ecx = c.esi;  // 0012BE2E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012BE35);  // 0012BE30 call 0x0011DB70
    if (c.eax == 0) {  // 0012BE37 jnz 0x0012BE4B
        c.eax = R32(0x922EC0u);  // 0012BE39 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012BE3E push eax
        Push(c, 0x380A75C4u);  // 0012BE3F push 0x380A75C4
        c.ecx = c.esi;  // 0012BE44 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012BE4B);  // 0012BE46 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012BE4B pop esi
    return Ret(c);  // 0012BE4C ret
}

// ScrField_InitFloat_0012C010 (0012C010)
// ScrField_InitFloat (ent): the same with the undefined float (0x922eac), passed through a stack slot (the pushed ecx)
void ScrField_InitFloat_0012C010(X86Context& c) {
    Push(c, c.ecx);  // 0012C010 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012C011 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012C015 push esi
    Push(c, c.eax);  // 0012C016 push eax
    CallAt(c, 0x0011DB20, 0x0012C01C);  // 0012C017 call 0x0011DB20
    c.esi = c.eax;  // 0012C01C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012C01E add esp, 0x04
    if (c.esi == 0) {  // 0012C023 jnz 0x0012C02A
        c.esi = 0x922E94u;  // 0012C025 mov esi, 0x922E94
    }
    Push(c, 0xB873524Fu);  // 0012C02A push 0xB873524F
    c.ecx = c.esi;  // 0012C02F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012C036);  // 0012C031 call 0x0011DB70
    if (c.eax == 0) {  // 0012C038 jnz 0x0012C059
        LoadSS(c, 0, R32(0x922EACu));  // 0012C03A movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0012C042 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 0012C048 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012C04C push ecx
        Push(c, 0xB873524Fu);  // 0012C04D push 0xB873524F
        c.ecx = c.esi;  // 0012C052 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012C059);  // 0012C054 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012C059 pop esi
    c.ecx = Pop(c);  // 0012C05A pop ecx
    return Ret(c);  // 0012C05B ret
}

// ScrField_InitFloat_0012C190 (0012C190)
// ScrField_InitFloat (ent): the same with the undefined float (0x922eac), passed through a stack slot (the pushed ecx)
void ScrField_InitFloat_0012C190(X86Context& c) {
    Push(c, c.ecx);  // 0012C190 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012C191 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012C195 push esi
    Push(c, c.eax);  // 0012C196 push eax
    CallAt(c, 0x0011DB20, 0x0012C19C);  // 0012C197 call 0x0011DB20
    c.esi = c.eax;  // 0012C19C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012C19E add esp, 0x04
    if (c.esi == 0) {  // 0012C1A3 jnz 0x0012C1AA
        c.esi = 0x922E94u;  // 0012C1A5 mov esi, 0x922E94
    }
    Push(c, 0xBE149B8Cu);  // 0012C1AA push 0xBE149B8C
    c.ecx = c.esi;  // 0012C1AF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012C1B6);  // 0012C1B1 call 0x0011DB70
    if (c.eax == 0) {  // 0012C1B8 jnz 0x0012C1D9
        LoadSS(c, 0, R32(0x922EACu));  // 0012C1BA movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0012C1C2 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 0012C1C8 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012C1CC push ecx
        Push(c, 0xBE149B8Cu);  // 0012C1CD push 0xBE149B8C
        c.ecx = c.esi;  // 0012C1D2 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012C1D9);  // 0012C1D4 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012C1D9 pop esi
    c.ecx = Pop(c);  // 0012C1DA pop ecx
    return Ret(c);  // 0012C1DB ret
}

// ScrField_IsFloatSet_0012C1E0 (0012C1E0)
// ScrField_IsFloatSet (out, ent): whether the float field is there with a value other than the undefined float
// (0x922eac; a NaN counts as set: ucomiss, then lahf and the parity test of ZF and PF); the value passes through a
// stack slot (the pushed ecx) into xmm1, xmm0 the undefined float
void ScrField_IsFloatSet_0012C1E0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0012C1E0 push ecx
    Push(c, c.esi);  // 0012C1E1 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012C1E2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012C1E6 push esi
    CallAt(c, R32(0x922214u), 0x0012C1ED);  // 0012C1E7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012C1ED add esp, 0x04
    if (c.eax != 0) {  // 0012C1F2 jz 0x0012C201
        Push(c, c.esi);  // 0012C1F4 push esi
        CallAt(c, 0x0011DB20, 0x0012C1FA);  // 0012C1F5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012C1FA add esp, 0x04
        if (c.eax != 0) goto loc_0012C20B;  // 0012C1FF jnz 0x0012C20B
    }
    c.eax = R32(c.esp + 0xCu);  // 0012C201 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012C205 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012C208 pop esi
    c.ecx = Pop(c);  // 0012C209 pop ecx
    return Ret(c);  // 0012C20A ret
loc_0012C20B:
    Push(c, 0xBE149B8Cu);  // 0012C20B push 0xBE149B8C
    c.ecx = c.eax;  // 0012C210 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012C217);  // 0012C212 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 0012C219 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 0012C221 jz 0x0012C227
        c.eax = R32(c.eax);  // 0012C223 mov eax, [eax]
        goto loc_0012C231;  // 0012C225 jmp 0x0012C231
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0012C227 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 0012C22D mov eax, [esp+0x04]
loc_0012C231:
    W32(c.esp + 0x4u, c.eax);  // 0012C231 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 0012C235 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0012C23E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0012C242 jnp 0x0012C257
        c.eax = 0x1u;  // 0012C244 mov eax, 0x01
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0xCu);  // 0012C24B mov eax, [esp+0x0C]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012C24F setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C252 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012C254 pop esi
        c.ecx = Pop(c);  // 0012C255 pop ecx
        return Ret(c);  // 0012C256 ret
    }
    c.eax = 0u;  // 0012C257 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0xCu);  // 0012C25B mov eax, [esp+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012C25F setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C262 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012C264 pop esi
    c.ecx = Pop(c);  // 0012C265 pop ecx
    return Ret(c);  // 0012C266 ret
}

// ScrField_InitFloat_0012C980 (0012C980)
// ScrField_InitFloat (ent): the same with the undefined float (0x922eac), passed through a stack slot (the pushed ecx)
void ScrField_InitFloat_0012C980(X86Context& c) {
    Push(c, c.ecx);  // 0012C980 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012C981 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012C985 push esi
    Push(c, c.eax);  // 0012C986 push eax
    CallAt(c, 0x0011DB20, 0x0012C98C);  // 0012C987 call 0x0011DB20
    c.esi = c.eax;  // 0012C98C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012C98E add esp, 0x04
    if (c.esi == 0) {  // 0012C993 jnz 0x0012C99A
        c.esi = 0x922E94u;  // 0012C995 mov esi, 0x922E94
    }
    Push(c, 0x766FE577u);  // 0012C99A push 0x766FE577
    c.ecx = c.esi;  // 0012C99F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012C9A6);  // 0012C9A1 call 0x0011DB70
    if (c.eax == 0) {  // 0012C9A8 jnz 0x0012C9C9
        LoadSS(c, 0, R32(0x922EACu));  // 0012C9AA movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0012C9B2 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 0012C9B8 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012C9BC push ecx
        Push(c, 0x766FE577u);  // 0012C9BD push 0x766FE577
        c.ecx = c.esi;  // 0012C9C2 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012C9C9);  // 0012C9C4 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012C9C9 pop esi
    c.ecx = Pop(c);  // 0012C9CA pop ecx
    return Ret(c);  // 0012C9CB ret
}

// List_AppendPair (002A8CD0): edx at +0x10 and the argument at +0x19C of slot +0xC of the list at eax, then the
// count raised (ret 4) (in: EAX, EDX)
void List_AppendPair(X86Context& c) {
    c.ecx = R32(c.eax + 0xCu);  // 002A8CD0 mov ecx, [eax+0x0C]
    W32(c.eax + c.ecx * 4 + 0x10u, c.edx);  // 002A8CD3 mov [eax+ecx*4+0x10], edx
    c.ecx = R32(c.eax + 0xCu);  // 002A8CD7 mov ecx, [eax+0x0C]
    c.edx = R32(c.esp + 0x4u);  // 002A8CDA mov edx, [esp+0x04]
    W32(c.eax + c.ecx * 4 + 0x19Cu, c.edx);  // 002A8CDE mov [eax+ecx*4+0x19C], edx
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) + 1u);  // 002A8CE5 inc [eax+0x0C]
    return Ret(c, 0x4);  // 002A8CE8 ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00011060) { decomp::exact::AnimName_Set(ctx); }
DECOMP_FUNC(00015810) { decomp::exact::std_list_Clear(ctx); }
DECOMP_FUNC(00015850) { decomp::exact::BuyNode8(ctx); }
DECOMP_FUNC(000158E0) { decomp::exact::NameMap_NodeCtor(ctx); }
DECOMP_FUNC(00015A10) { decomp::exact::Reserve(ctx); }
DECOMP_FUNC(00015A90) { decomp::exact::ResizeZeroed(ctx); }
DECOMP_FUNC(00015B50) { decomp::exact::DynArray_PushBack(ctx); }
DECOMP_FUNC(00016A30) { decomp::exact::VehPathNode_GetString(ctx); }
DECOMP_FUNC(00016C20) { decomp::exact::VehPathNode_GetString_00016C20(ctx); }
DECOMP_FUNC(00026050) { decomp::exact::NameTable12_FindFrom1(ctx); }
DECOMP_FUNC(000261D0) { decomp::exact::BlockTail80_Clear(ctx); }
DECOMP_FUNC(000938F0) { decomp::exact::Mem_SetAllocatorHooks(ctx); }
DECOMP_FUNC(0012B450) { decomp::exact::ScrField_IsFloatSet(ctx); }
DECOMP_FUNC(0012B580) { decomp::exact::ScrField_InitFloat(ctx); }
DECOMP_FUNC(0012B660) { decomp::exact::ScrField_InitString(ctx); }
DECOMP_FUNC(0012B690) { decomp::exact::ScrField_IsStringSet(ctx); }
DECOMP_FUNC(0012B870) { decomp::exact::ScrField_IsIntSet(ctx); }
DECOMP_FUNC(0012B970) { decomp::exact::ScrField_InitZero(ctx); }
DECOMP_FUNC(0012BAF0) { decomp::exact::ScrField_InitString_0012BAF0(ctx); }
DECOMP_FUNC(0012BB80) { decomp::exact::ScrField_InitFloat_0012BB80(ctx); }
DECOMP_FUNC(0012BBD0) { decomp::exact::ScrField_IsFloatSet_0012BBD0(ctx); }
DECOMP_FUNC(0012BE10) { decomp::exact::ScrField_InitInt(ctx); }
DECOMP_FUNC(0012C010) { decomp::exact::ScrField_InitFloat_0012C010(ctx); }
DECOMP_FUNC(0012C190) { decomp::exact::ScrField_InitFloat_0012C190(ctx); }
DECOMP_FUNC(0012C1E0) { decomp::exact::ScrField_IsFloatSet_0012C1E0(ctx); }
DECOMP_FUNC(0012C980) { decomp::exact::ScrField_InitFloat_0012C980(ctx); }
DECOMP_FUNC(002A8CD0) { decomp::exact::List_AppendPair(ctx); }
