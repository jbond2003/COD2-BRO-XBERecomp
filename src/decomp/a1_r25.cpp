// Agent 1, round 25: more of the game's script interface functions (the table filled at 0x309xxx, after those of
// scr_misc_api.cpp): entity links to tags, bad places, box and item spawns, rotations and moves along one axis,
// cached tag matrices, anim deltas and start origins, actor grenades, turrets, prone, melee, visibility and cover,
// doors' paths, sounds, radius damage, magic bullets and actor spawners.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Entity handles hold the entity's index in the
// low 12 bits (below 0x540) and the slot's serial above, checked against the table at 0x97a968 (entity, serial).
// Script strings hold a pointer to their rep, whose text starts at +6.
#include <cmath>

#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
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

}  // namespace

// Ent_AttachToTagWithOffset (00303260): two entity handles, a tag name and an offset: the offset stored in the first's +0x23c (+0x614..+0x61c), the first linked to the second's tag (0x2df740) and then 0x2e3f10 when that worked
void Ent_AttachToTagWithOffset(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00303260 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00303264 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00303266 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00303322;  // 00303270 jnl 0x00303322
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00303276 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0030327D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00303322;  // 00303282 jnz 0x00303322
    Push(c, c.esi);  // 00303288 push esi
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00303289 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_00303321;  // 00303292 jz 0x00303321
    c.ecx = R32(c.esp + 0xCu);  // 00303298 mov ecx, [esp+0x0C]
    c.eax = c.ecx;  // 0030329C mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0030329E and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00303321;  // 003032A8 jnl 0x00303321
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 003032AA mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 003032B1 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00303321;  // 003032B6 jnz 0x00303321
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 003032B8 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00303321;  // 003032C1 jz 0x00303321
    c.ecx = R32(c.esp + 0x14u);  // 003032C3 mov ecx, [esp+0x14]
    c.edx = R32(c.esi + 0x23Cu);  // 003032C7 mov edx, [esi+0x23C]
    Push(c, c.edi);  // 003032CD push edi
    c.edi = R32(c.ecx);  // 003032CE mov edi, [ecx]
    W32(c.edx + 0x614u, c.edi);  // 003032D0 mov [edx+0x614], edi
    c.edi = R32(c.ecx + 0x4u);  // 003032D6 mov edi, [ecx+0x04]
    c.edx = R32(c.esi + 0x23Cu);  // 003032D9 mov edx, [esi+0x23C]
    W32(c.edx + 0x618u, c.edi);  // 003032DF mov [edx+0x618], edi
    c.edx = R32(c.esi + 0x23Cu);  // 003032E5 mov edx, [esi+0x23C]
    c.ecx = R32(c.ecx + 0x8u);  // 003032EB mov ecx, [ecx+0x08]
    W32(c.edx + 0x61Cu, c.ecx);  // 003032EE mov [edx+0x61C], ecx
    c.edx = R32(c.esp + 0x14u);  // 003032F4 mov edx, [esp+0x14]
    c.ecx = R32(c.edx);  // 003032F8 mov ecx, [edx]
    ua = c.ecx;
    c.edi = Pop(c);  // 003032FC pop edi
    if (ua != 0) {  // 003032FD jz 0x00303304
        c.ecx = c.ecx + 0x6u;  // 003032FF add ecx, 0x06
        goto loc_00303306;  // 00303302 jmp 0x00303306
    }
    c.ecx = 0u;  // 00303304 xor ecx, ecx
loc_00303306:
    Push(c, 0x0u);  // 00303306 push 0x00
    Push(c, c.ecx);  // 00303308 push ecx
    Push(c, c.esi);  // 00303309 push esi
    CallAt(c, 0x002DF740, 0x0030330F);  // 0030330A call 0x002DF740
    c.esp = c.esp + 0xCu;  // 0030330F add esp, 0x0C
    if (c.eax == 0) goto loc_00303321;  // 00303314 jz 0x00303321
    Push(c, 0x0u);  // 00303316 push 0x00
    Push(c, c.esi);  // 00303318 push esi
    CallAt(c, 0x002E3F10, 0x0030331E);  // 00303319 call 0x002E3F10
    c.esp = c.esp + 0x8u;  // 0030331E add esp, 0x08
loc_00303321:
    c.esi = Pop(c);  // 00303321 pop esi
loc_00303322:
    return Ret(c);  // 00303322 ret
}

// Ent_AttachToTagChecked (00303400): two entity handles and a tag name: the first linked to the second's tag (0x2df740, 0x2e3f10), the "does not support linkTo" text printed to a local buffer (and dropped) for an entity without flag 0x8000 of +0x2a4
void Ent_AttachToTagChecked(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00303400 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00303404 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00303406 and eax, 0xFFF
    c.esp = c.esp - 0x100u;  // 0030340B sub esp, 0x100
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_003034D8;  // 00303416 jnl 0x003034D8
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0030341C mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00303423 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_003034D8;  // 00303428 jnz 0x003034D8
    Push(c, c.esi);  // 0030342E push esi
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 0030342F mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_003034D7;  // 00303438 jz 0x003034D7
    c.ecx = R32(c.esp + 0x10Cu);  // 0030343E mov ecx, [esp+0x10C]
    c.eax = c.ecx;  // 00303445 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00303447 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_003034D7;  // 00303451 jnl 0x003034D7
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00303457 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0030345E shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_003034D7;  // 00303463 jnz 0x003034D7
    Push(c, c.edi);  // 00303465 push edi
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 00303466 mov edi, [eax*8+0x97A968]
    if (c.edi == 0) goto loc_003034D6;  // 0030346F jz 0x003034D6
    c.eax = R32(c.esi + 0x2A4u);  // 00303471 mov eax, [esi+0x2A4]
    if (int8_t(((c.eax >> 8) & 0xFF)) < 0) goto loc_003034A5;  // 00303479 js 0x003034A5
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 0030347B mov al, byte ptr [esi]
    if ((c.eax & 0xFF) < 0x11u) {  // 0030347F jnb 0x0030348D
        c.eax = (c.eax & 0xFF);  // 00303481 movzx eax, al
        c.eax = R32(c.eax * 4 + 0x8D5090u);  // 00303484 mov eax, [eax*4+0x8D5090]
        goto loc_00303492;  // 0030348B jmp 0x00303492
    }
    c.eax = 0x832838u;  // 0030348D mov eax, 0x832838
loc_00303492:
    Push(c, c.eax);  // 00303492 push eax
    c.ecx = c.esp + 0xCu;  // 00303493 lea ecx, [esp+0x0C]
    Push(c, 0x832284u);  // 00303497 push 0x832284
    Push(c, c.ecx);  // 0030349C push ecx
    CallAt(c, 0x001EE901, 0x003034A2);  // 0030349D call 0x001EE901
    c.esp = c.esp + 0xCu;  // 003034A2 add esp, 0x0C
loc_003034A5:
    c.edx = R32(c.esp + 0x114u);  // 003034A5 mov edx, [esp+0x114]
    c.eax = R32(c.edx);  // 003034AC mov eax, [edx]
    if (c.eax != 0) {  // 003034B0 jz 0x003034B7
        c.eax = c.eax + 0x6u;  // 003034B2 add eax, 0x06
        goto loc_003034B9;  // 003034B5 jmp 0x003034B9
    }
    c.eax = 0u;  // 003034B7 xor eax, eax
loc_003034B9:
    Push(c, 0x0u);  // 003034B9 push 0x00
    Push(c, c.eax);  // 003034BB push eax
    Push(c, c.esi);  // 003034BC push esi
    c.eax = c.edi;  // 003034BD mov eax, edi
    CallAt(c, 0x002DF740, 0x003034C4);  // 003034BF call 0x002DF740
    c.esp = c.esp + 0xCu;  // 003034C4 add esp, 0x0C
    if (c.eax == 0) goto loc_003034D6;  // 003034C9 jz 0x003034D6
    Push(c, 0x0u);  // 003034CB push 0x00
    Push(c, c.esi);  // 003034CD push esi
    CallAt(c, 0x002E3F10, 0x003034D3);  // 003034CE call 0x002E3F10
    c.esp = c.esp + 0x8u;  // 003034D3 add esp, 0x08
loc_003034D6:
    c.edi = Pop(c);  // 003034D6 pop edi
loc_003034D7:
    c.esi = Pop(c);  // 003034D7 pop esi
loc_003034D8:
    c.esp = c.esp + 0x100u;  // 003034D8 add esp, 0x100
    return Ret(c);  // 003034DE ret
}

// Scr_BadPlaceDelete (00303880): a script string: the bad place of that name deleted (BadPlace_Delete) when the text is not empty
void Scr_BadPlaceDelete(X86Context& c) {
    Push(c, c.ebx);  // 00303880 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00303881 mov ebx, [esp+0x08]
    c.eax = R32(c.ebx);  // 00303885 mov eax, [ebx]
    if (c.eax == 0) goto loc_0030389A;  // 00303889 jz 0x0030389A
    c.eax = c.eax + 0x6u;  // 0030388B add eax, 0x06
    if (c.eax == 0) goto loc_0030389A;  // 0030388E jz 0x0030389A
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_0030389A;  // 00303893 jz 0x0030389A
    CallAt(c, 0x00205AD0, 0x0030389A);  // 00303895 call 0x00205AD0
loc_0030389A:
    c.ebx = Pop(c);  // 0030389A pop ebx
    return Ret(c);  // 0030389B ret
}

// Scr_SpawnBoxEntity (003038A0): two corners (sorted into mins and maxs, axis by axis), a solid flag and a memory context: a new entity (G_Spawn) with the classname 0x984c64 and its hash, the bounds at +0xe0 and +0xf0, BoxEntity_SetSolidity and the string hashes; eax the entity number
void Scr_SpawnBoxEntity(X86Context& c) {
    Push(c, c.ebx);  // 003038A0 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 003038A1 mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 003038A5 push ebp
    Push(c, c.esi);  // 003038A6 push esi
    Push(c, c.edi);  // 003038A7 push edi
    c.edi = R32(c.esp + 0x14u);  // 003038A8 mov edi, [esp+0x14]
    LoadSS(c, 0, R32(c.edi));  // 003038AC movss xmm0, dword ptr [edi]
    if (c.xmm[0].f[0] > F(c.ebx)) {  // 003038B3 jbe 0x003038BD
        c.eax = R32(c.ebx);  // 003038B5 mov eax, [ebx]
        W32(c.edi, c.eax);  // 003038B7 mov [edi], eax
        W32(c.ebx, c.xmm[0].u[0]);  // 003038B9 movss [ebx], xmm0
    }
    LoadSS(c, 0, R32(c.edi + 0x4u));  // 003038BD movss xmm0, dword ptr [edi+0x04]
    if (c.xmm[0].f[0] > F(c.ebx + 0x4u)) {  // 003038C6 jbe 0x003038D3
        c.ecx = R32(c.ebx + 0x4u);  // 003038C8 mov ecx, [ebx+0x04]
        W32(c.edi + 0x4u, c.ecx);  // 003038CB mov [edi+0x04], ecx
        W32(c.ebx + 0x4u, c.xmm[0].u[0]);  // 003038CE movss [ebx+0x04], xmm0
    }
    LoadSS(c, 0, R32(c.edi + 0x8u));  // 003038D3 movss xmm0, dword ptr [edi+0x08]
    if (c.xmm[0].f[0] > F(c.ebx + 0x8u)) {  // 003038DC jbe 0x003038E9
        c.edx = R32(c.ebx + 0x8u);  // 003038DE mov edx, [ebx+0x08]
        W32(c.edi + 0x8u, c.edx);  // 003038E1 mov [edi+0x08], edx
        W32(c.ebx + 0x8u, c.xmm[0].u[0]);  // 003038E4 movss [ebx+0x08], xmm0
    }
    c.eax = R32(c.esp + 0x20u);  // 003038E9 mov eax, [esp+0x20]
    if (c.eax == 0) {  // 003038EF jnz 0x003038F6
        c.eax = c.eax | 0xFFFFFFFFu;  // 003038F1 or eax, 0xFFFFFFFF
        goto loc_003038F9;  // 003038F4 jmp 0x003038F9
    }
    c.eax = R32(c.eax + 0x28u);  // 003038F6 mov eax, [eax+0x28]
loc_003038F9:
    CallAt(c, 0x002D7030, 0x003038FE);  // 003038F9 call 0x002D7030
    c.esi = c.eax;  // 003038FE mov esi, eax
    c.ebp = c.esi + 0x25Cu;  // 00303900 lea ebp, [esi+0x25C]
    Push(c, 0x984C64u);  // 00303906 push 0x984C64
    c.ecx = c.ebp;  // 0030390B mov ecx, ebp
    CallAt(c, 0x0011D600, 0x00303912);  // 0030390D call 0x0011D600
    c.ebp = R32(c.ebp);  // 00303912 mov ebp, [ebp]
    if (c.ebp != 0) {  // 00303917 jz 0x0030391E
        c.edx = c.ebp + 0x6u;  // 00303919 lea edx, [ebp+0x06]
        goto loc_00303920;  // 0030391C jmp 0x00303920
    }
    c.edx = 0u;  // 0030391E xor edx, edx
loc_00303920:
    CallAt(c, 0x00292FE0, 0x00303925);  // 00303920 call 0x00292FE0
    W32(c.esi + 0x260u, c.eax);  // 00303925 mov [esi+0x260], eax
    c.eax = R32(c.edi);  // 0030392B mov eax, [edi]
    W32(c.esi + 0xE0u, c.eax);  // 0030392D mov [esi+0xE0], eax
    c.ecx = R32(c.edi + 0x4u);  // 00303933 mov ecx, [edi+0x04]
    W32(c.esi + 0xE4u, c.ecx);  // 00303936 mov [esi+0xE4], ecx
    c.edx = R32(c.edi + 0x8u);  // 0030393C mov edx, [edi+0x08]
    W32(c.esi + 0xE8u, c.edx);  // 0030393F mov [esi+0xE8], edx
    c.eax = R32(c.ebx);  // 00303945 mov eax, [ebx]
    W32(c.esi + 0xF0u, c.eax);  // 00303947 mov [esi+0xF0], eax
    c.ecx = R32(c.ebx + 0x4u);  // 0030394D mov ecx, [ebx+0x04]
    W32(c.esi + 0xF4u, c.ecx);  // 00303950 mov [esi+0xF4], ecx
    c.edx = R32(c.ebx + 0x8u);  // 00303956 mov edx, [ebx+0x08]
    c.ecx = uint32_t(R8(c.esp + 0x1Cu));  // 00303959 movzx ecx, byte ptr [esp+0x1C]
    c.eax = c.esi;  // 0030395E mov eax, esi
    W32(c.esi + 0xF8u, c.edx);  // 00303960 mov [esi+0xF8], edx
    CallAt(c, 0x00259180, 0x0030396B);  // 00303966 call 0x00259180
    CallAt(c, 0x002FB310, 0x00303970);  // 0030396B call 0x002FB310
    c.eax = R32(c.esi + 0x224u);  // 00303970 mov eax, [esi+0x224]
    c.edi = Pop(c);  // 00303976 pop edi
    c.esi = Pop(c);  // 00303977 pop esi
    c.ebp = Pop(c);  // 00303978 pop ebp
    c.ebx = Pop(c);  // 00303979 pop ebx
    return Ret(c);  // 0030397A ret
}

// Ent_RotateRoll (00303980): an entity handle, an angle, a time and accel/decel times: Ent_RotateAxis on axis 2
void Ent_RotateRoll(X86Context& c) {
    c.eax = R32(c.esp + 0x14u);  // 00303980 mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x10u);  // 00303984 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 00303988 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0030398C push eax
    c.eax = R32(c.esp + 0xCu);  // 0030398D mov eax, [esp+0x0C]
    Push(c, c.ecx);  // 00303991 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00303992 mov ecx, [esp+0x0C]
    Push(c, c.edx);  // 00303996 push edx
    Push(c, c.eax);  // 00303997 push eax
    Push(c, 0x2u);  // 00303998 push 0x02
    CallAt(c, 0x00302FB0, 0x0030399F);  // 0030399A call 0x00302FB0
    c.esp = c.esp + 0x14u;  // 0030399F add esp, 0x14
    return Ret(c);  // 003039A2 ret
}

// Ent_RotateYaw (003039B0): the same on axis 1
void Ent_RotateYaw(X86Context& c) {
    c.eax = R32(c.esp + 0x14u);  // 003039B0 mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x10u);  // 003039B4 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 003039B8 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 003039BC push eax
    c.eax = R32(c.esp + 0xCu);  // 003039BD mov eax, [esp+0x0C]
    Push(c, c.ecx);  // 003039C1 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 003039C2 mov ecx, [esp+0x0C]
    Push(c, c.edx);  // 003039C6 push edx
    Push(c, c.eax);  // 003039C7 push eax
    Push(c, 0x1u);  // 003039C8 push 0x01
    CallAt(c, 0x00302FB0, 0x003039CF);  // 003039CA call 0x00302FB0
    c.esp = c.esp + 0x14u;  // 003039CF add esp, 0x14
    return Ret(c);  // 003039D2 ret
}

// Ent_MoveZ (00303A10): an entity handle, a distance, a time and accel/decel times: ScriptEnt_MoveAxis on axis 2
void Ent_MoveZ(X86Context& c) {
    c.eax = R32(c.esp + 0x14u);  // 00303A10 mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x10u);  // 00303A14 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 00303A18 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 00303A1C push eax
    c.eax = R32(c.esp + 0xCu);  // 00303A1D mov eax, [esp+0x0C]
    Push(c, c.ecx);  // 00303A21 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00303A22 mov ecx, [esp+0x0C]
    Push(c, c.edx);  // 00303A26 push edx
    Push(c, c.eax);  // 00303A27 push eax
    Push(c, 0x2u);  // 00303A28 push 0x02
    CallAt(c, 0x00303080, 0x00303A2F);  // 00303A2A call 0x00303080
    c.esp = c.esp + 0x14u;  // 00303A2F add esp, 0x14
    return Ret(c);  // 00303A32 ret
}

// Ent_MoveY (00303A40): the same on axis 1
void Ent_MoveY(X86Context& c) {
    c.eax = R32(c.esp + 0x14u);  // 00303A40 mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x10u);  // 00303A44 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 00303A48 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 00303A4C push eax
    c.eax = R32(c.esp + 0xCu);  // 00303A4D mov eax, [esp+0x0C]
    Push(c, c.ecx);  // 00303A51 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00303A52 mov ecx, [esp+0x0C]
    Push(c, c.edx);  // 00303A56 push edx
    Push(c, c.eax);  // 00303A57 push eax
    Push(c, 0x1u);  // 00303A58 push 0x01
    CallAt(c, 0x00303080, 0x00303A5F);  // 00303A5A call 0x00303080
    c.esp = c.esp + 0x14u;  // 00303A5F add esp, 0x14
    return Ret(c);  // 00303A62 ret
}

// Ent_MoveX (00303A70): the same on axis 0
void Ent_MoveX(X86Context& c) {
    c.eax = R32(c.esp + 0x14u);  // 00303A70 mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x10u);  // 00303A74 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 00303A78 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 00303A7C push eax
    c.eax = R32(c.esp + 0xCu);  // 00303A7D mov eax, [esp+0x0C]
    Push(c, c.ecx);  // 00303A81 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00303A82 mov ecx, [esp+0x0C]
    Push(c, c.edx);  // 00303A86 push edx
    Push(c, c.eax);  // 00303A87 push eax
    Push(c, 0x0u);  // 00303A88 push 0x00
    CallAt(c, 0x00303080, 0x00303A8F);  // 00303A8A call 0x00303080
    c.esp = c.esp + 0x14u;  // 00303A8F add esp, 0x14
    return Ret(c);  // 00303A92 ret
}

// Ent_GetTagMatrixCached (00303AA0): an entity handle and a tag name: the tag's world matrix (G_DObjGetWorldTagMatrix into 0x98602c), cached for the same entity, frame time and tag name (0x986024, 0x986020, 0x986028); eax 0x98602c, 0 for no model or tag
void Ent_GetTagMatrixCached(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x986024u);  // 00303AA0 mov eax, [0x00986024]
    Push(c, c.ebx);  // 00303AA5 push ebx
    Push(c, c.ebp);  // 00303AA6 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00303AA7 mov ebp, [esp+0x0C]
    ua = c.ebp; ub = c.eax;
    Push(c, c.edi);  // 00303AAD push edi
    if (ua != ub) goto loc_00303AD7;  // 00303AAE jnz 0x00303AD7
    c.eax = R32(0x98540Cu);  // 00303AB0 mov eax, [0x0098540C]
    if (c.eax != R32(0x986020u)) goto loc_00303AD7;  // 00303ABB jnz 0x00303AD7
    c.ecx = R32(c.esp + 0x14u);  // 00303ABD mov ecx, [esp+0x14]
    Push(c, 0x986028u);  // 00303AC1 push 0x986028
    Push(c, c.ecx);  // 00303AC6 push ecx
    CallAt(c, 0x0011D820, 0x00303ACC);  // 00303AC7 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 00303ACC add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00303B5D;  // 00303AD1 jnz 0x00303B5D
loc_00303AD7:
    c.eax = c.ebp;  // 00303AD7 mov eax, ebp
    c.eax = c.eax & 0xFFFu;  // 00303AD9 and eax, 0xFFF
    c.ebx = 0u;  // 00303ADE xor ebx, ebx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00303AFE;  // 00303AE5 jnl 0x00303AFE
    c.ecx = R32(c.eax * 8 + 0x97A96Cu);  // 00303AE7 mov ecx, [eax*8+0x97A96C]
    c.edx = c.ebp;  // 00303AEE mov edx, ebp
    c.edx = c.edx >> 12u;  // 00303AF0 shr edx, 0x0C
    if (c.edx != c.ecx) goto loc_00303AFE;  // 00303AF5 jnz 0x00303AFE
    c.ebx = R32(c.eax * 8 + 0x97A968u);  // 00303AF7 mov ebx, [eax*8+0x97A968]
loc_00303AFE:
    c.edi = R32(c.ebx + 0x22Cu);  // 00303AFE mov edi, [ebx+0x22C]
    if (c.edi == 0) goto loc_00303B66;  // 00303B06 jz 0x00303B66
    c.eax = R32(c.esp + 0x14u);  // 00303B08 mov eax, [esp+0x14]
    c.eax = R32(c.eax);  // 00303B0C mov eax, [eax]
    if (c.eax != 0) {  // 00303B10 jz 0x00303B17
        c.edx = c.eax + 0x6u;  // 00303B12 lea edx, [eax+0x06]
        goto loc_00303B19;  // 00303B15 jmp 0x00303B19
    }
    c.edx = 0u;  // 00303B17 xor edx, edx
loc_00303B19:
    Push(c, c.esi);  // 00303B19 push esi
    CallAt(c, 0x00292FE0, 0x00303B1F);  // 00303B1A call 0x00292FE0
    c.esi = c.eax;  // 00303B1F mov esi, eax
    c.eax = c.edi;  // 00303B21 mov eax, edi
    CallAt(c, 0x0023AEA0, 0x00303B28);  // 00303B23 call 0x0023AEA0
    ua = c.eax;
    c.esi = Pop(c);  // 00303B2A pop esi
    if (int32_t(ua) < 0) goto loc_00303B66;  // 00303B2B jl 0x00303B66
    Push(c, 0x98602Cu);  // 00303B2D push 0x98602C
    Push(c, c.eax);  // 00303B32 push eax
    Push(c, c.ebx);  // 00303B33 push ebx
    CallAt(c, 0x002E3780, 0x00303B39);  // 00303B34 call 0x002E3780
    c.ecx = R32(0x98540Cu);  // 00303B39 mov ecx, [0x0098540C]
    c.edx = R32(c.esp + 0x20u);  // 00303B3F mov edx, [esp+0x20]
    c.esp = c.esp + 0xCu;  // 00303B43 add esp, 0x0C
    W32(0x986020u, c.ecx);  // 00303B46 mov [0x00986020], ecx
    Push(c, c.edx);  // 00303B4C push edx
    c.ecx = 0x986028u;  // 00303B4D mov ecx, 0x986028
    W32(0x986024u, c.ebp);  // 00303B52 mov [0x00986024], ebp
    CallAt(c, 0x0011D600, 0x00303B5D);  // 00303B58 call 0x0011D600
loc_00303B5D:
    c.edi = Pop(c);  // 00303B5D pop edi
    c.ebp = Pop(c);  // 00303B5E pop ebp
    c.eax = 0x98602Cu;  // 00303B5F mov eax, 0x98602C
    c.ebx = Pop(c);  // 00303B64 pop ebx
    return Ret(c);  // 00303B65 ret
loc_00303B66:
    c.edi = Pop(c);  // 00303B66 pop edi
    c.ebp = Pop(c);  // 00303B67 pop ebp
    c.eax = 0u;  // 00303B68 xor eax, eax
    c.ebx = Pop(c);  // 00303B6A pop ebx
    return Ret(c);  // 00303B6B ret
}

// Scr_ActorStopUseTurret (00303B70): an entity handle: the actor (+0x240) leaves its turret (Actor_LeaveTurret)
void Scr_ActorStopUseTurret(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00303B70 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00303B74 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00303B76 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00303BAE;  // 00303B80 jnl 0x00303BAE
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00303B82 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00303B89 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00303BAE;  // 00303B8E jnz 0x00303BAE
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00303B90 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00303BAE;  // 00303B99 jz 0x00303BAE
    c.eax = R32(c.eax + 0x240u);  // 00303B9B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00303BAE;  // 00303BA3 jz 0x00303BAE
    Push(c, c.esi);  // 00303BA5 push esi
    c.esi = c.eax;  // 00303BA6 mov esi, eax
    CallAt(c, 0x00205EF0, 0x00303BAD);  // 00303BA8 call 0x00205EF0
    c.esi = Pop(c);  // 00303BAD pop esi
loc_00303BAE:
    return Ret(c);  // 00303BAE ret
}

// Scr_BadPlaceArc (00303D20): a name, a time, an origin, a radius, a height, a direction and two yaw spreads and a team: an arc bad place (BadPlace 0x206020, "badplace_arc"), its yaws (from vectoyaw) brought into 0..360
void Scr_BadPlaceArc(X86Context& c) {
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x1Cu;  // 00303D20 sub esp, 0x1C
    x87_push(c, double(F(c.esp + 0x24u)));  // 00303D23 fld [esp+0x24]
    Push(c, c.esi);  // 00303D27 push esi
    { uint32_t ea = (uint32_t)(0x83EB9Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00303D28 fmul [0x0083EB9C]
    Push(c, c.edi);  // 00303D2E push edi
    c.esp = c.esp - 0x8u;  // 00303D2F sub esp, 0x08
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 00303D32 fstp [esp]
    CallAt(c, 0x001EF3FD, 0x00303D3A);  // 00303D35 call 0x001EF3FD
    FstpF(c, c.esp + 0x34u);  // 00303D3A fstp [esp+0x34]
    c.esp = c.esp + 0x8u;  // 00303D3E add esp, 0x08
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 00303D41 fld [esp+0x2C]
    CallAt(c, 0x001F0BF4, 0x00303D4A);  // 00303D45 call 0x001F0BF4
    c.ecx = R32(c.esp + 0x3Cu);  // 00303D4A mov ecx, [esp+0x3C]
    c.edi = c.eax;  // 00303D4E mov edi, eax
    c.eax = R32(c.esp + 0x30u);  // 00303D50 mov eax, [esp+0x30]
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 00303D54 movss xmm0, dword ptr [eax+0x08]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00303D59 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 00303D5F movss xmm0, dword ptr [eax+0x04]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00303D64 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 00303D6A movss xmm0, dword ptr [eax+0x08]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00303D6F movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 00303D75 movss xmm0, dword ptr [esp+0x34]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00303D7B movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 00303D81 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB24u);  // 00303D87 mulss xmm0, [0x0083EB24]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00303D8F movss [esp+0x18], xmm0
    CallAt(c, 0x002A1830, 0x00303D9A);  // 00303D95 call 0x002A1830
    LoadSS(c, 2, R32(0x83EBCCu));  // 00303D9A movss xmm2, dword ptr [0x0083EBCC]
    c.xmm[1] = c.xmm[0];  // 00303DA2 movaps xmm1, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x44u);  // 00303DA5 addss xmm0, [esp+0x44]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x40u);  // 00303DAB subss xmm1, [esp+0x40]
    c.xmm[3] = c.xmm[0];  // 00303DB1 movaps xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 00303DB4 subss xmm3, xmm1
    fa = c.xmm[3].f[0]; fb = c.xmm[2].f[0];
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 00303DBB movss [esp+0x1C], xmm1
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00303DC1 movss [esp+0x20], xmm0
    if (fa >= fb) {  // 00303DC7 jb 0x00303DDA
        c.xmm[0] = X86Xmm{};  // 00303DC9 xorps xmm0, xmm0
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00303DCC movss [esp+0x1C], xmm0
        W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 00303DD2 movss [esp+0x20], xmm2
        goto loc_00303E25;  // 00303DD8 jmp 0x00303E25
    }
    c.xmm[3] = X86Xmm{};  // 00303DDA xorps xmm3, xmm3
    if (!(c.xmm[3].f[0] > c.xmm[1].f[0])) goto loc_00303DED;  // 00303DE0 jbe 0x00303DED
loc_00303DE2:
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 00303DE2 addss xmm1, xmm2
    if (c.xmm[3].f[0] > c.xmm[1].f[0]) goto loc_00303DE2;  // 00303DE9 jnbe 0x00303DE2
    goto loc_00303DFB;  // 00303DEB jmp 0x00303DFB
loc_00303DED:
    if (!(c.xmm[1].f[0] >= c.xmm[2].f[0])) goto loc_00303E01;  // 00303DF0 jb 0x00303E01
loc_00303DF2:
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00303DF2 subss xmm1, xmm2
    if (c.xmm[1].f[0] >= c.xmm[2].f[0]) goto loc_00303DF2;  // 00303DF9 jnb 0x00303DF2
loc_00303DFB:
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 00303DFB movss [esp+0x1C], xmm1
loc_00303E01:
    if (!(c.xmm[3].f[0] > c.xmm[0].f[0])) goto loc_00303E11;  // 00303E04 jbe 0x00303E11
loc_00303E06:
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 00303E06 addss xmm0, xmm2
    if (c.xmm[3].f[0] > c.xmm[0].f[0]) goto loc_00303E06;  // 00303E0D jnbe 0x00303E06
    goto loc_00303E1F;  // 00303E0F jmp 0x00303E1F
loc_00303E11:
    if (!(c.xmm[0].f[0] >= c.xmm[2].f[0])) goto loc_00303E25;  // 00303E14 jb 0x00303E25
loc_00303E16:
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00303E16 subss xmm0, xmm2
    if (c.xmm[0].f[0] >= c.xmm[2].f[0]) goto loc_00303E16;  // 00303E1D jnb 0x00303E16
loc_00303E1F:
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00303E1F movss [esp+0x20], xmm0
loc_00303E25:
    Push(c, 0x83240Cu);  // 00303E25 push 0x83240C
    c.ecx = c.esp + 0x30u;  // 00303E2A lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x00303E33);  // 00303E2E call 0x0011EB50
    c.esi = R32(c.esp + 0x48u);  // 00303E33 mov esi, [esp+0x48]
    CallAt(c, 0x002F5250, 0x00303E3C);  // 00303E37 call 0x002F5250
    c.ecx = c.esp + 0x2Cu;  // 00303E3C lea ecx, [esp+0x2C]
    c.esi = c.eax;  // 00303E40 mov esi, eax
    CallAt(c, 0x0011D640, 0x00303E47);  // 00303E42 call 0x0011D640
    c.eax = R32(c.esp + 0x28u);  // 00303E47 mov eax, [esp+0x28]
    Push(c, c.esi);  // 00303E4B push esi
    Push(c, c.eax);  // 00303E4C push eax
    c.edx = c.esp + 0x10u;  // 00303E4D lea edx, [esp+0x10]
    c.eax = c.edi;  // 00303E51 mov eax, edi
    CallAt(c, 0x00206020, 0x00303E58);  // 00303E53 call 0x00206020
    c.esp = c.esp + 0x8u;  // 00303E58 add esp, 0x08
    c.edi = Pop(c);  // 00303E5B pop edi
    c.esi = Pop(c);  // 00303E5C pop esi
    c.esp = c.esp + 0x1Cu;  // 00303E5D add esp, 0x1C
    return Ret(c);  // 00303E60 ret
}

// Scr_BadPlaceCylinder (00303E70): a name, a time, an origin, a radius, a height and a team: a cylinder bad place (0x206020, "badplace_cylinder") with the full 0..360 arc
void Scr_BadPlaceCylinder(X86Context& c) {
    c.esp = c.esp - 0x1Cu;  // 00303E70 sub esp, 0x1C
    x87_push(c, double(F(c.esp + 0x24u)));  // 00303E73 fld [esp+0x24]
    Push(c, c.ebx);  // 00303E77 push ebx
    { uint32_t ea = (uint32_t)(0x83EB9Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00303E78 fmul [0x0083EB9C]
    Push(c, c.esi);  // 00303E7E push esi
    Push(c, c.edi);  // 00303E7F push edi
    c.esp = c.esp - 0x8u;  // 00303E80 sub esp, 0x08
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 00303E83 fstp [esp]
    CallAt(c, 0x001EF3FD, 0x00303E8B);  // 00303E86 call 0x001EF3FD
    c.esp = c.esp + 0x8u;  // 00303E8B add esp, 0x08
    CallAt(c, 0x001F0BF4, 0x00303E93);  // 00303E8E call 0x001F0BF4
    c.edi = c.eax;  // 00303E93 mov edi, eax
    c.eax = R32(c.esp + 0x34u);  // 00303E95 mov eax, [esp+0x34]
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 00303E99 movss xmm0, dword ptr [eax+0x08]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00303E9E movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 00303EA4 movss xmm0, dword ptr [eax+0x04]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00303EA9 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 00303EAF movss xmm0, dword ptr [eax+0x08]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00303EB4 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 00303EBA movss xmm0, dword ptr [esp+0x38]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00303EC0 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 00303EC6 movss xmm0, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB24u);  // 00303ECC mulss xmm0, [0x0083EB24]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00303ED4 movss [esp+0x1C], xmm0
    c.xmm[0] = X86Xmm{};  // 00303EDA xorps xmm0, xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00303EDD movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x83EBCCu));  // 00303EE3 movss xmm0, dword ptr [0x0083EBCC]
    Push(c, 0x83241Cu);  // 00303EEB push 0x83241C
    c.ecx = c.esp + 0x34u;  // 00303EF0 lea ecx, [esp+0x34]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00303EF4 movss [esp+0x28], xmm0
    CallAt(c, 0x0011EB50, 0x00303EFF);  // 00303EFA call 0x0011EB50
    c.esi = R32(c.esp + 0x2Cu);  // 00303EFF mov esi, [esp+0x2C]
    CallAt(c, 0x002F5250, 0x00303F08);  // 00303F03 call 0x002F5250
    c.ecx = c.esp + 0x30u;  // 00303F08 lea ecx, [esp+0x30]
    c.ebx = c.eax;  // 00303F0C mov ebx, eax
    CallAt(c, 0x0011D640, 0x00303F13);  // 00303F0E call 0x0011D640
    Push(c, c.ebx);  // 00303F13 push ebx
    Push(c, c.esi);  // 00303F14 push esi
    c.edx = c.esp + 0x14u;  // 00303F15 lea edx, [esp+0x14]
    c.eax = c.edi;  // 00303F19 mov eax, edi
    CallAt(c, 0x00206020, 0x00303F20);  // 00303F1B call 0x00206020
    c.esp = c.esp + 0x8u;  // 00303F20 add esp, 0x08
    c.edi = Pop(c);  // 00303F23 pop edi
    c.esi = Pop(c);  // 00303F24 pop esi
    c.ebx = Pop(c);  // 00303F25 pop ebx
    c.esp = c.esp + 0x1Cu;  // 00303F26 add esp, 0x1C
    return Ret(c);  // 00303F29 ret
}

// Anim_GetAngleDeltaBetween (00303F30): an anim (tree 0x95f524 by the high word, anim by the low word) and two times: st0 the yaw of the root delta between them (AnimTree_GetRootDeltaBetween, vectoyaw_2)
void Anim_GetAngleDeltaBetween(X86Context& c) {
    c.eax = R32(0x95F524u);  // 00303F30 mov eax, [0x0095F524]
    c.edx = R32(c.eax + 0x4u);  // 00303F35 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x4u);  // 00303F38 mov ecx, [esp+0x04]
    c.eax = R32(c.edx);  // 00303F3C mov eax, [edx]
    c.ecx = c.ecx >> 16u;  // 00303F3E shr ecx, 0x10
    c.esp = c.esp - 0x14u;  // 00303F41 sub esp, 0x14
    if (c.ecx >= c.eax) {  // 00303F46 jb 0x00303F4A
        c.ecx = 0u;  // 00303F48 xor ecx, ecx
    }
    c.eax = R32(c.esp + 0x20u);  // 00303F4A mov eax, [esp+0x20]
    c.edx = R32(c.edx + 0x4u);  // 00303F4E mov edx, [edx+0x04]
    Push(c, c.esi);  // 00303F51 push esi
    Push(c, c.edi);  // 00303F52 push edi
    Push(c, c.eax);  // 00303F53 push eax
    c.eax = R32(c.esp + 0x28u);  // 00303F54 mov eax, [esp+0x28]
    Push(c, c.eax);  // 00303F58 push eax
    c.eax = uint32_t(R16(c.esp + 0x28u));  // 00303F59 movzx eax, word ptr [esp+0x28]
    c.ecx = c.ecx + c.ecx * 2;  // 00303F5E lea ecx, [ecx+ecx*2]
    c.ecx = c.edx + c.ecx * 4;  // 00303F61 lea ecx, [edx+ecx*4]
    c.esi = c.esp + 0x18u;  // 00303F64 lea esi, [esp+0x18]
    c.edi = c.esp + 0x10u;  // 00303F68 lea edi, [esp+0x10]
    CallAt(c, 0x002E6710, 0x00303F71);  // 00303F6C call 0x002E6710
    c.esp = c.esp + 0x8u;  // 00303F71 add esp, 0x08
    c.ecx = c.edi;  // 00303F74 mov ecx, edi
    CallAt(c, 0x002A1540, 0x00303F7B);  // 00303F76 call 0x002A1540
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00303F7B movss [esp+0x20], xmm0
    x87_push(c, double(F(c.esp + 0x20u)));  // 00303F81 fld [esp+0x20]
    c.edi = Pop(c);  // 00303F85 pop edi
    c.esi = Pop(c);  // 00303F86 pop esi
    c.esp = c.esp + 0x14u;  // 00303F87 add esp, 0x14
    return Ret(c);  // 00303F8A ret
}

// Anim_GetMoveDeltaBetween (00303F90): an out point, an anim and two times: the root move between the times (AnimTree_GetRootDeltaBetween)
void Anim_GetMoveDeltaBetween(X86Context& c) {
    c.eax = R32(0x95F524u);  // 00303F90 mov eax, [0x0095F524]
    c.edx = R32(c.eax + 0x4u);  // 00303F95 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 00303F98 mov ecx, [esp+0x08]
    c.eax = R32(c.edx);  // 00303F9C mov eax, [edx]
    c.ecx = c.ecx >> 16u;  // 00303F9E shr ecx, 0x10
    c.esp = c.esp - 0x8u;  // 00303FA1 sub esp, 0x08
    if (c.ecx >= c.eax) {  // 00303FA6 jb 0x00303FAA
        c.ecx = 0u;  // 00303FA8 xor ecx, ecx
    }
    c.eax = R32(c.esp + 0x18u);  // 00303FAA mov eax, [esp+0x18]
    c.edx = R32(c.edx + 0x4u);  // 00303FAE mov edx, [edx+0x04]
    Push(c, c.esi);  // 00303FB1 push esi
    c.esi = R32(c.esp + 0x10u);  // 00303FB2 mov esi, [esp+0x10]
    Push(c, c.edi);  // 00303FB6 push edi
    Push(c, c.eax);  // 00303FB7 push eax
    c.eax = R32(c.esp + 0x20u);  // 00303FB8 mov eax, [esp+0x20]
    Push(c, c.eax);  // 00303FBC push eax
    c.eax = uint32_t(R16(c.esp + 0x20u));  // 00303FBD movzx eax, word ptr [esp+0x20]
    c.ecx = c.ecx + c.ecx * 2;  // 00303FC2 lea ecx, [ecx+ecx*2]
    c.ecx = c.edx + c.ecx * 4;  // 00303FC5 lea ecx, [edx+ecx*4]
    c.edi = c.esp + 0x10u;  // 00303FC8 lea edi, [esp+0x10]
    CallAt(c, 0x002E6710, 0x00303FD1);  // 00303FCC call 0x002E6710
    c.esp = c.esp + 0x8u;  // 00303FD1 add esp, 0x08
    c.edi = Pop(c);  // 00303FD4 pop edi
    c.esi = Pop(c);  // 00303FD5 pop esi
    c.esp = c.esp + 0x8u;  // 00303FD6 add esp, 0x08
    return Ret(c);  // 00303FD9 ret
}

// Anim_GetCycleOriginOffset (00303FE0): an out point, angles and an anim: the root move from time 0 to 1 turned by the angles (AnglesToAxis)
void Anim_GetCycleOriginOffset(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x54u;  // 00303FE0 sub esp, 0x54
    c.ecx = R32(c.esp + 0x5Cu);  // 00303FE3 mov ecx, [esp+0x5C]
    Push(c, c.ebx);  // 00303FE7 push ebx
    Push(c, c.ebp);  // 00303FE8 push ebp
    Push(c, c.esi);  // 00303FE9 push esi
    Push(c, c.edi);  // 00303FEA push edi
    c.eax = c.esp + 0x34u;  // 00303FEB lea eax, [esp+0x34]
    Push(c, c.eax);  // 00303FEF push eax
    Push(c, c.ecx);  // 00303FF0 push ecx
    c.esi = c.esp + 0x54u;  // 00303FF1 lea esi, [esp+0x54]
    c.edi = c.esp + 0x18u;  // 00303FF5 lea edi, [esp+0x18]
    CallAt(c, 0x002A2AF0, 0x00303FFE);  // 00303FF9 call 0x002A2AF0
    c.xmm[0] = X86Xmm{};  // 00303FFE xorps xmm0, xmm0
    c.edx = R32(0x95F524u);  // 00304001 mov edx, [0x0095F524]
    c.ebp = uint32_t(R16(c.esp + 0x7Au));  // 00304007 movzx ebp, word ptr [esp+0x7A]
    c.ecx = R32(c.edx + 0x4u);  // 0030400C mov ecx, [edx+0x04]
    c.edx = R32(c.ecx);  // 0030400F mov edx, [ecx]
    c.xmm[1] = c.xmm[0];  // 00304011 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x18u);  // 00304014 subss xmm1, [esp+0x18]
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 0030401A movss [esp+0x48], xmm1
    c.xmm[1] = c.xmm[0];  // 00304020 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x1Cu);  // 00304023 subss xmm1, [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x20u);  // 00304029 subss xmm0, [esp+0x20]
    c.eax = c.ebp;  // 0030402F mov eax, ebp
    c.esp = c.esp + 0x8u;  // 00304031 add esp, 0x08
    ua = c.eax; ub = c.edx;
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 00304036 movss [esp+0x44], xmm1
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0030403C movss [esp+0x48], xmm0
    if (ua >= ub) {  // 00304042 jb 0x00304046
        c.eax = 0u;  // 00304044 xor eax, eax
    }
    c.ebx = uint32_t(R16(c.esp + 0x70u));  // 00304046 movzx ebx, word ptr [esp+0x70]
    c.ecx = R32(c.ecx + 0x4u);  // 0030404B mov ecx, [ecx+0x04]
    c.eax = c.eax + c.eax * 2;  // 0030404E lea eax, [eax+eax*2]
    c.ecx = c.ecx + c.eax * 4;  // 00304051 lea ecx, [ecx+eax*4]
    Push(c, 0x0u);  // 00304054 push 0x00
    c.esi = c.esp + 0x2Cu;  // 00304056 lea esi, [esp+0x2C]
    c.edi = c.esp + 0x14u;  // 0030405A lea edi, [esp+0x14]
    c.eax = c.ebx;  // 0030405E mov eax, ebx
    CallAt(c, 0x002E6650, 0x00304065);  // 00304060 call 0x002E6650
    c.edx = R32(0x95F524u);  // 00304065 mov edx, [0x0095F524]
    c.ecx = R32(c.edx + 0x4u);  // 0030406B mov ecx, [edx+0x04]
    c.edx = R32(c.ecx);  // 0030406E mov edx, [ecx]
    c.eax = c.ebp;  // 00304070 mov eax, ebp
    c.esp = c.esp + 0x4u;  // 00304072 add esp, 0x04
    if (c.eax >= c.edx) {  // 00304077 jb 0x0030407B
        c.eax = 0u;  // 00304079 xor eax, eax
    }
    c.ecx = R32(c.ecx + 0x4u);  // 0030407B mov ecx, [ecx+0x04]
    c.eax = c.eax + c.eax * 2;  // 0030407E lea eax, [eax+eax*2]
    c.ecx = c.ecx + c.eax * 4;  // 00304081 lea ecx, [ecx+eax*4]
    Push(c, 0x3F800000u);  // 00304084 push 0x3F800000
    c.esi = c.esp + 0x20u;  // 00304089 lea esi, [esp+0x20]
    c.edi = c.esp + 0x14u;  // 0030408D lea edi, [esp+0x14]
    c.eax = c.ebx;  // 00304091 mov eax, ebx
    CallAt(c, 0x002E6650, 0x00304098);  // 00304093 call 0x002E6650
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00304098 movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x2Cu);  // 0030409E subss xmm0, [esp+0x2C]
    LoadSS(c, 2, R32(c.esp + 0x28u));  // 003040A4 movss xmm2, dword ptr [esp+0x28]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x34u);  // 003040AA subss xmm2, [esp+0x34]
    LoadSS(c, 4, R32(c.esp + 0x50u));  // 003040B0 movss xmm4, dword ptr [esp+0x50]
    LoadSS(c, 3, R32(c.esp + 0x38u));  // 003040B6 movss xmm3, dword ptr [esp+0x38]
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 003040BC movss xmm1, dword ptr [esp+0x24]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x30u);  // 003040C2 subss xmm1, [esp+0x30]
    c.eax = R32(c.esp + 0x6Cu);  // 003040C8 mov eax, [esp+0x6C]
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[0].f[0];  // 003040CC mulss xmm3, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 003040D0 mulss xmm4, xmm2
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[3].f[0];  // 003040D4 addss xmm4, xmm3
    LoadSS(c, 3, R32(c.esp + 0x44u));  // 003040D8 movss xmm3, dword ptr [esp+0x44]
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[1].f[0];  // 003040DE mulss xmm3, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[3].f[0];  // 003040E2 addss xmm4, xmm3
    LoadSS(c, 3, R32(c.esp + 0x3Cu));  // 003040E6 movss xmm3, dword ptr [esp+0x3C]
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[0].f[0];  // 003040EC mulss xmm3, xmm0
    W32(c.eax, c.xmm[4].u[0]);  // 003040F0 movss [eax], xmm4
    LoadSS(c, 4, R32(c.esp + 0x54u));  // 003040F4 movss xmm4, dword ptr [esp+0x54]
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 003040FA mulss xmm4, xmm2
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[3].f[0];  // 003040FE addss xmm4, xmm3
    LoadSS(c, 3, R32(c.esp + 0x48u));  // 00304102 movss xmm3, dword ptr [esp+0x48]
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[1].f[0];  // 00304108 mulss xmm3, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[3].f[0];  // 0030410C addss xmm4, xmm3
    LoadSS(c, 3, R32(c.esp + 0x58u));  // 00304110 movss xmm3, dword ptr [esp+0x58]
    c.esp = c.esp + 0x4u;  // 00304116 add esp, 0x04
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 00304119 mulss xmm3, xmm2
    LoadSS(c, 2, R32(c.esp + 0x3Cu));  // 0030411D movss xmm2, dword ptr [esp+0x3C]
    c.edi = Pop(c);  // 00304123 pop edi
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 00304124 mulss xmm2, xmm0
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 00304128 movss xmm0, dword ptr [esp+0x44]
    c.esi = Pop(c);  // 0030412E pop esi
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];  // 0030412F addss xmm3, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 00304133 mulss xmm0, xmm1
    c.ebp = Pop(c);  // 00304137 pop ebp
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[0].f[0];  // 00304138 addss xmm3, xmm0
    W32(c.eax + 0x4u, c.xmm[4].u[0]);  // 0030413C movss [eax+0x04], xmm4
    W32(c.eax + 0x8u, c.xmm[3].u[0]);  // 00304141 movss [eax+0x08], xmm3
    c.ebx = Pop(c);  // 00304146 pop ebx
    c.esp = c.esp + 0x54u;  // 00304147 add esp, 0x54
    return Ret(c);  // 0030414A ret
}

// Anim_GetStartOrigin (003043C0): an out point, an origin, angles and an anim: the origin less the anim's root move to time 0 turned by the angles
void Anim_GetStartOrigin(X86Context& c) {
    c.eax = R32(0x95F524u);  // 003043C0 mov eax, [0x0095F524]
    c.edx = R32(c.eax + 0x4u);  // 003043C5 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x10u);  // 003043C8 mov ecx, [esp+0x10]
    c.eax = R32(c.edx);  // 003043CC mov eax, [edx]
    c.ecx = c.ecx >> 16u;  // 003043CE shr ecx, 0x10
    c.esp = c.esp - 0x48u;  // 003043D1 sub esp, 0x48
    if (c.ecx >= c.eax) {  // 003043D6 jb 0x003043DA
        c.ecx = 0u;  // 003043D8 xor ecx, ecx
    }
    c.edx = R32(c.edx + 0x4u);  // 003043DA mov edx, [edx+0x04]
    c.eax = uint32_t(R16(c.esp + 0x58u));  // 003043DD movzx eax, word ptr [esp+0x58]
    Push(c, c.esi);  // 003043E2 push esi
    Push(c, c.edi);  // 003043E3 push edi
    c.ecx = c.ecx + c.ecx * 2;  // 003043E4 lea ecx, [ecx+ecx*2]
    Push(c, 0x0u);  // 003043E7 push 0x00
    c.ecx = c.edx + c.ecx * 4;  // 003043E9 lea ecx, [edx+ecx*4]
    c.esi = c.esp + 0x18u;  // 003043EC lea esi, [esp+0x18]
    c.edi = c.esp + 0xCu;  // 003043F0 lea edi, [esp+0x0C]
    CallAt(c, 0x002E6650, 0x003043F9);  // 003043F4 call 0x002E6650
    c.eax = R32(c.esp + 0x5Cu);  // 003043F9 mov eax, [esp+0x5C]
    LoadSS(c, 0, R32(c.eax));  // 003043FD movss xmm0, dword ptr [eax]
    c.ecx = R32(c.esp + 0x60u);  // 00304401 mov ecx, [esp+0x60]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00304405 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 0030440B movss xmm0, dword ptr [eax+0x04]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00304410 movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 00304416 movss xmm0, dword ptr [eax+0x08]
    c.eax = c.esp + 0x24u;  // 0030441B lea eax, [esp+0x24]
    Push(c, c.eax);  // 0030441F push eax
    Push(c, c.ecx);  // 00304420 push ecx
    c.esi = c.esp + 0x44u;  // 00304421 lea esi, [esp+0x44]
    c.edi = c.esp + 0x14u;  // 00304425 lea edi, [esp+0x14]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00304429 movss [esp+0x58], xmm0
    CallAt(c, 0x002A2AF0, 0x00304434);  // 0030442F call 0x002A2AF0
    LoadSS(c, 4, R32(c.esp + 0x28u));  // 00304434 movss xmm4, dword ptr [esp+0x28]
    LoadSS(c, 5, R32(c.esp + 0x20u));  // 0030443A movss xmm5, dword ptr [esp+0x20]
    c.xmm[0] = X86Xmm{};  // 00304440 xorps xmm0, xmm0
    LoadSS(c, 6, R32(c.esp + 0x44u));  // 00304443 movss xmm6, dword ptr [esp+0x44]
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 00304449 movss xmm1, dword ptr [esp+0x2C]
    c.eax = R32(c.esp + 0x60u);  // 0030444F mov eax, [esp+0x60]
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[4].f[0];  // 00304453 mulss xmm6, xmm4
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[5].f[0];  // 00304457 mulss xmm1, xmm5
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[1].f[0];  // 0030445B addss xmm6, xmm1
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 0030445F movss xmm1, dword ptr [esp+0x24]
    c.xmm[2] = c.xmm[0];  // 00304465 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x14u);  // 00304468 subss xmm2, [esp+0x14]
    c.xmm[7] = c.xmm[1];  // 0030446E movaps xmm7, xmm1
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[2].f[0];  // 00304471 mulss xmm7, xmm2
    LoadSS(c, 2, R32(c.esp + 0x48u));  // 00304475 movss xmm2, dword ptr [esp+0x48]
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[7].f[0];  // 0030447B addss xmm6, xmm7
    c.xmm[6].f[0] = c.xmm[6].f[0] + F(c.esp + 0x50u);  // 0030447F addss xmm6, [esp+0x50]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[4].f[0];  // 00304485 mulss xmm2, xmm4
    W32(c.eax, c.xmm[6].u[0]);  // 00304489 movss [eax], xmm6
    LoadSS(c, 6, R32(c.esp + 0x30u));  // 0030448D movss xmm6, dword ptr [esp+0x30]
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[5].f[0];  // 00304493 mulss xmm6, xmm5
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[6].f[0];  // 00304497 addss xmm2, xmm6
    c.xmm[3] = c.xmm[0];  // 0030449B movaps xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.esp + 0x18u);  // 0030449E subss xmm3, [esp+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x1Cu);  // 003044A4 subss xmm0, [esp+0x1C]
    c.xmm[6] = c.xmm[1];  // 003044AA movaps xmm6, xmm1
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[3].f[0];  // 003044AD mulss xmm6, xmm3
    LoadSS(c, 3, R32(c.esp + 0x34u));  // 003044B1 movss xmm3, dword ptr [esp+0x34]
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[6].f[0];  // 003044B7 addss xmm2, xmm6
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.esp + 0x54u);  // 003044BB addss xmm2, [esp+0x54]
    W32(c.eax + 0x4u, c.xmm[2].u[0]);  // 003044C1 movss [eax+0x04], xmm2
    LoadSS(c, 2, R32(c.esp + 0x4Cu));  // 003044C6 movss xmm2, dword ptr [esp+0x4C]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[4].f[0];  // 003044CC mulss xmm2, xmm4
    c.esp = c.esp + 0xCu;  // 003044D0 add esp, 0x0C
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[5].f[0];  // 003044D3 mulss xmm3, xmm5
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[3].f[0];  // 003044D7 addss xmm2, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 003044DB mulss xmm1, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];  // 003044DF addss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.esp + 0x4Cu);  // 003044E3 addss xmm2, [esp+0x4C]
    c.edi = Pop(c);  // 003044E9 pop edi
    W32(c.eax + 0x8u, c.xmm[2].u[0]);  // 003044EA movss [eax+0x08], xmm2
    c.esi = Pop(c);  // 003044EF pop esi
    c.esp = c.esp + 0x48u;  // 003044F0 add esp, 0x48
    return Ret(c);  // 003044F3 ret
}

// Scr_EntSetModel (00304DC0): an entity handle and a model name: Ent_SetModel with no flags, for a valid handle
void Scr_EntSetModel(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00304DC0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00304DC4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00304DC6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00304DFF;  // 00304DD0 jnl 0x00304DFF
    Push(c, c.esi);  // 00304DD2 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 00304DD3 mov esi, [eax*8+0x97A96C]
    c.edx = c.ecx;  // 00304DDA mov edx, ecx
    c.edx = c.edx >> 12u;  // 00304DDC shr edx, 0x0C
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 00304DE1 pop esi
    if (ua != ub) goto loc_00304DFF;  // 00304DE2 jnz 0x00304DFF
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00304DE4 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00304DFF;  // 00304DED jz 0x00304DFF
    c.eax = R32(c.esp + 0x8u);  // 00304DEF mov eax, [esp+0x08]
    Push(c, 0x0u);  // 00304DF3 push 0x00
    Push(c, c.eax);  // 00304DF5 push eax
    Push(c, c.ecx);  // 00304DF6 push ecx
    CallAt(c, 0x00304570, 0x00304DFC);  // 00304DF7 call 0x00304570
    c.esp = c.esp + 0xCu;  // 00304DFC add esp, 0x0C
loc_00304DFF:
    return Ret(c);  // 00304DFF ret
}

// Scr_ActorMagicGrenade (00304E00): an entity handle, a velocity, a start point and a fuse time: the actor's grenade (+0x131c) fired from the point (G_FireGrenade 0x25e6e0, the time in ms)
void Scr_ActorMagicGrenade(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00304E00 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00304E04 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00304E06 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00304E5F;  // 00304E10 jnl 0x00304E5F
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00304E12 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00304E19 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00304E5F;  // 00304E1E jnz 0x00304E5F
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 00304E20 mov edx, [eax*8+0x97A968]
    if (c.edx == 0) goto loc_00304E5F;  // 00304E29 jz 0x00304E5F
    c.eax = R32(c.edx + 0x240u);  // 00304E2B mov eax, [edx+0x240]
    if (c.eax == 0) goto loc_00304E5F;  // 00304E33 jz 0x00304E5F
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00304E35 movss xmm0, dword ptr [esp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 00304E3B mulss xmm0, [0x0083EB9C]
    c.eax = R32(c.eax + 0x131Cu);  // 00304E43 mov eax, [eax+0x131C]
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00304E49 cvttss2si ecx, xmm0
    Push(c, c.ecx);  // 00304E4D push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00304E4E mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00304E52 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 00304E53 mov ecx, [esp+0x14]
    CallAt(c, 0x0025E6E0, 0x00304E5C);  // 00304E57 call 0x0025E6E0
    c.esp = c.esp + 0x8u;  // 00304E5C add esp, 0x08
loc_00304E5F:
    return Ret(c);  // 00304E5F ret
}

// Ent_ClearAnimTree (00304E60): an entity handle: an actor's anim tree made when missing (AnimTree_Create), the "cannot change the animtree" text formatted when it differs, then the entity's tree (+0x254) cleared (0x2e8be0) and queued on the clear list 0x987074 (AnimTree_FlushClearLists, jumped to)
void Ent_ClearAnimTree(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00304E60 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00304E64 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00304E66 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00304F43;  // 00304E70 jnl 0x00304F43
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00304E76 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00304E7D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00304F43;  // 00304E82 jnz 0x00304F43
    Push(c, c.esi);  // 00304E88 push esi
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00304E89 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_00304F42;  // 00304E92 jz 0x00304F42
    c.eax = uint32_t(R8(c.esi));  // 00304E98 movzx eax, byte ptr [esi]
    ua = c.eax; ub = 0xBu;
    c.eax = c.eax - 0xBu;  // 00304E9B sub eax, 0x0B
    Push(c, c.edi);  // 00304E9E push edi
    if (ua != ub) {  // 00304E9F jz 0x00304EAC
        c.eax = c.eax - 0x2u;  // 00304EA1 sub eax, 0x02
        c.eax = R32(c.esi + 0x254u);  // 00304EA4 mov eax, [esi+0x254]
        goto loc_00304EDE;  // 00304EAA jmp 0x00304EDE
    }
    c.edi = R32(c.esi + 0x240u);  // 00304EAC mov edi, [esi+0x240]
    c.eax = R32(c.edi);  // 00304EB2 mov eax, [edi]
    c.ecx = R32(c.eax + 0x254u);  // 00304EB4 mov ecx, [eax+0x254]
    if (c.ecx == 0) {  // 00304EBC jnz 0x00304ED6
        c.ecx = R32(0x987A90u);  // 00304EBE mov ecx, [0x00987A90]
        Push(c, c.ecx);  // 00304EC4 push ecx
        Push(c, c.eax);  // 00304EC5 push eax
        CallAt(c, 0x002C4A00, 0x00304ECB);  // 00304EC6 call 0x002C4A00
        c.edx = R32(c.edi);  // 00304ECB mov edx, [edi]
        c.esp = c.esp + 0x8u;  // 00304ECD add esp, 0x08
        W32(c.edx + 0x254u, c.eax);  // 00304ED0 mov [edx+0x254], eax
    }
    c.eax = R32(c.edi);  // 00304ED6 mov eax, [edi]
    c.eax = R32(c.eax + 0x254u);  // 00304ED8 mov eax, [eax+0x254]
loc_00304EDE:
    if (c.eax == R32(c.esi + 0x254u)) goto loc_00304F05;  // 00304EE4 jz 0x00304F05
    c.eax = R32(c.esi + 0x25Cu);  // 00304EE6 mov eax, [esi+0x25C]
    if (c.eax != 0) {  // 00304EEE jz 0x00304EF5
        c.eax = c.eax + 0x6u;  // 00304EF0 add eax, 0x06
        goto loc_00304EF7;  // 00304EF3 jmp 0x00304EF7
    }
    c.eax = 0u;  // 00304EF5 xor eax, eax
loc_00304EF7:
    Push(c, c.eax);  // 00304EF7 push eax
    Push(c, 0x831F78u);  // 00304EF8 push 0x831F78
    CallAt(c, 0x002A93D0, 0x00304F02);  // 00304EFD call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 00304F02 add esp, 0x08
loc_00304F05:
    c.edi = R32(c.esi + 0x254u);  // 00304F05 mov edi, [esi+0x254]
    if (c.edi != 0) {  // 00304F0D jz 0x00304F41
        Push(c, c.esi);  // 00304F0F push esi
        W32(c.esi + 0x254u, 0x0u);  // 00304F10 mov dword ptr [esi+0x254], 0x00
        CallAt(c, 0x002E8BE0, 0x00304F1F);  // 00304F1A call 0x002E8BE0
        c.ecx = R32(0x987070u);  // 00304F1F mov ecx, [0x00987070]
        W32(c.ecx * 4 + 0x987074u, c.edi);  // 00304F25 mov [ecx*4+0x987074], edi
        c.eax = R32(0x987070u);  // 00304F2C mov eax, [0x00987070]
        c.esp = c.esp + 0x4u;  // 00304F31 add esp, 0x04
        c.eax = c.eax + 1u;  // 00304F34 inc eax
        c.edi = Pop(c);  // 00304F35 pop edi
        W32(0x987070u, c.eax);  // 00304F36 mov [0x00987070], eax
        c.esi = Pop(c);  // 00304F3B pop esi
        return Jump(c, 0x002CED30);  // 00304F3C jmp 0x002CED30
    }
    c.edi = Pop(c);  // 00304F41 pop edi
loc_00304F42:
    c.esi = Pop(c);  // 00304F42 pop esi
loc_00304F43:
    return Ret(c);  // 00304F43 ret
}

// Door_ConnectPaths (00304FF0): an entity handle: a door (classname hash 0x97a6e0 or 0x97a6dc) given +0x3b4 = 0 and its paths updated (Door_UpdatePaths, jumped to)
void Door_ConnectPaths(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00304FF0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00304FF4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00304FF6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00305040;  // 00305000 jnl 0x00305040
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00305002 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00305009 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00305040;  // 0030500E jnz 0x00305040
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00305010 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00305040;  // 00305019 jz 0x00305040
    c.ecx = R32(c.eax + 0x260u);  // 0030501B mov ecx, [eax+0x260]
    if (c.ecx != R32(0x97A6E0u)) {  // 00305027 jz 0x00305031
        if (c.ecx != R32(0x97A6DCu)) goto loc_00305040;  // 0030502F jnz 0x00305040
    }
    W32(c.eax + 0x3B4u, 0x0u);  // 00305031 mov dword ptr [eax+0x3B4], 0x00
    return Jump(c, 0x0025DFC0);  // 0030503B jmp 0x0025DFC0
loc_00305040:
    return Ret(c);  // 00305040 ret
}

// Door_DisconnectPaths (00305050): the same with +0x3b4 = 1
void Door_DisconnectPaths(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00305050 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00305054 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00305056 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_003050A0;  // 00305060 jnl 0x003050A0
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00305062 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00305069 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_003050A0;  // 0030506E jnz 0x003050A0
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00305070 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_003050A0;  // 00305079 jz 0x003050A0
    c.ecx = R32(c.eax + 0x260u);  // 0030507B mov ecx, [eax+0x260]
    if (c.ecx != R32(0x97A6E0u)) {  // 00305087 jz 0x00305091
        if (c.ecx != R32(0x97A6DCu)) goto loc_003050A0;  // 0030508F jnz 0x003050A0
    }
    W32(c.eax + 0x3B4u, 0x1u);  // 00305091 mov dword ptr [eax+0x3B4], 0x01
    return Jump(c, 0x0025DFC0);  // 0030509B jmp 0x0025DFC0
loc_003050A0:
    return Ret(c);  // 003050A0 ret
}

// Scr_SpawnItem (00305280): a classname, an origin, an item name, angles and a memory context: a new entity (G_Spawn) with the classname and its hash, the origin (+0x140) and angles (+0x150), the item set up from the name (0x25e9b0) and the string hashes; eax the entity number
void Scr_SpawnItem(X86Context& c) {
    c.eax = R32(c.esp + 0x14u);  // 00305280 mov eax, [esp+0x14]
    if (c.eax == 0) {  // 00305286 jnz 0x0030528D
        c.eax = c.eax | 0xFFFFFFFFu;  // 00305288 or eax, 0xFFFFFFFF
        goto loc_00305290;  // 0030528B jmp 0x00305290
    }
    c.eax = R32(c.eax + 0x28u);  // 0030528D mov eax, [eax+0x28]
loc_00305290:
    Push(c, c.esi);  // 00305290 push esi
    Push(c, c.edi);  // 00305291 push edi
    CallAt(c, 0x002D7030, 0x00305297);  // 00305292 call 0x002D7030
    c.esi = c.eax;  // 00305297 mov esi, eax
    c.eax = R32(c.esp + 0xCu);  // 00305299 mov eax, [esp+0x0C]
    c.edi = c.esi + 0x25Cu;  // 0030529D lea edi, [esi+0x25C]
    Push(c, c.eax);  // 003052A3 push eax
    c.ecx = c.edi;  // 003052A4 mov ecx, edi
    CallAt(c, 0x0011D600, 0x003052AB);  // 003052A6 call 0x0011D600
    c.edi = R32(c.edi);  // 003052AB mov edi, [edi]
    if (c.edi != 0) {  // 003052AF jz 0x003052B6
        c.edx = c.edi + 0x6u;  // 003052B1 lea edx, [edi+0x06]
        goto loc_003052B8;  // 003052B4 jmp 0x003052B8
    }
    c.edx = 0u;  // 003052B6 xor edx, edx
loc_003052B8:
    CallAt(c, 0x00292FE0, 0x003052BD);  // 003052B8 call 0x00292FE0
    W32(c.esi + 0x260u, c.eax);  // 003052BD mov [esi+0x260], eax
    c.eax = R32(c.esp + 0x10u);  // 003052C3 mov eax, [esp+0x10]
    c.ecx = R32(c.eax);  // 003052C7 mov ecx, [eax]
    W32(c.esi + 0x140u, c.ecx);  // 003052C9 mov [esi+0x140], ecx
    c.edx = R32(c.eax + 0x4u);  // 003052CF mov edx, [eax+0x04]
    W32(c.esi + 0x144u, c.edx);  // 003052D2 mov [esi+0x144], edx
    c.eax = R32(c.eax + 0x8u);  // 003052D8 mov eax, [eax+0x08]
    W32(c.esi + 0x148u, c.eax);  // 003052DB mov [esi+0x148], eax
    c.eax = R32(c.esp + 0x18u);  // 003052E1 mov eax, [esp+0x18]
    c.ecx = R32(c.eax);  // 003052E5 mov ecx, [eax]
    W32(c.esi + 0x150u, c.ecx);  // 003052E7 mov [esi+0x150], ecx
    c.edx = R32(c.eax + 0x4u);  // 003052ED mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x14u);  // 003052F0 mov ecx, [esp+0x14]
    W32(c.esi + 0x154u, c.edx);  // 003052F4 mov [esi+0x154], edx
    c.eax = R32(c.eax + 0x8u);  // 003052FA mov eax, [eax+0x08]
    W32(c.esi + 0x158u, c.eax);  // 003052FD mov [esi+0x158], eax
    c.eax = R32(c.ecx);  // 00305303 mov eax, [ecx]
    if (c.eax != 0) {  // 00305307 jz 0x0030530E
        c.eax = c.eax + 0x6u;  // 00305309 add eax, 0x06
        goto loc_00305310;  // 0030530C jmp 0x00305310
    }
    c.eax = 0u;  // 0030530E xor eax, eax
loc_00305310:
    Push(c, c.eax);  // 00305310 push eax
    CallAt(c, 0x0025E9B0, 0x00305316);  // 00305311 call 0x0025E9B0
    c.esp = c.esp + 0x4u;  // 00305316 add esp, 0x04
    CallAt(c, 0x002FB310, 0x0030531E);  // 00305319 call 0x002FB310
    c.eax = R32(c.esi + 0x224u);  // 0030531E mov eax, [esi+0x224]
    c.edi = Pop(c);  // 00305324 pop edi
    c.esi = Pop(c);  // 00305325 pop esi
    return Ret(c);  // 00305326 ret
}

// Vehicle_EjectDriver (003053C0): an entity handle: its driver (handle +0x1a0) ejected (0x260480) when it has a client (+0x23c); "No driver to eject" formatted (va, jumped to) for no driver
void Vehicle_EjectDriver(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 003053C0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 003053C4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 003053C6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00305462;  // 003053D0 jnl 0x00305462
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 003053D6 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 003053DD shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00305462;  // 003053E2 jnz 0x00305462
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 003053E4 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00305462;  // 003053ED jz 0x00305462
    c.ecx = R32(c.eax + 0x1A0u);  // 003053EF mov ecx, [eax+0x1A0]
    c.eax = c.ecx;  // 003053F5 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 003053F7 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.edi);  // 00305401 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_0030541F;  // 00305402 jnl 0x0030541F
    c.edi = R32(c.eax * 8 + 0x97A96Cu);  // 00305404 mov edi, [eax*8+0x97A96C]
    c.edx = c.ecx;  // 0030540B mov edx, ecx
    c.edx = c.edx >> 12u;  // 0030540D shr edx, 0x0C
    if (c.edx != c.edi) goto loc_0030541F;  // 00305412 jnz 0x0030541F
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 00305414 mov edx, [eax*8+0x97A968]
    if (c.edx != 0) goto loc_0030542D;  // 0030541D jnz 0x0030542D
loc_0030541F:
    c.edi = Pop(c);  // 0030541F pop edi
    W32(c.esp + 0x4u, 0x831968u);  // 00305420 mov dword ptr [esp+0x04], 0x831968
    return Jump(c, 0x002A93D0);  // 00305428 jmp 0x002A93D0
loc_0030542D:
    c.eax = c.ecx;  // 0030542D mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0030542F and eax, 0xFFF
    c.edi = 0u;  // 00305434 xor edi, edi
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00305452;  // 0030543B jnl 0x00305452
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0030543D mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00305444 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00305452;  // 00305449 jnz 0x00305452
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 0030544B mov edi, [eax*8+0x97A968]
loc_00305452:
    c.eax = R32(c.edi + 0x23Cu);  // 00305452 mov eax, [edi+0x23C]
    if (c.eax != 0) {  // 0030545A jz 0x00305461
        CallAt(c, 0x00260480, 0x00305461);  // 0030545C call 0x00260480
    }
    c.edi = Pop(c);  // 00305461 pop edi
loc_00305462:
    return Ret(c);  // 00305462 ret
}

// Actor_CheckMoveTo (00305470): an entity handle, a point and a byte: the actor's move to the point tested (0x2dcc60 with bounds 0x98a550 / 24 / 60 and the callbacks 0x2601a0, 0x2601e0); al whether it passed, 0 for no actor
void Actor_CheckMoveTo(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00305470 push ebp
    c.ebp = c.esp;  // 00305471 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00305473 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x2Cu;  // 00305476 sub esp, 0x2C
    c.edx = R32(c.ebp + 0x8u);  // 00305479 mov edx, [ebp+0x08]
    c.eax = c.edx;  // 0030547C mov eax, edx
    c.eax = c.eax & 0xFFFu;  // 0030547E and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 00305488 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_003054B0;  // 00305489 jnl 0x003054B0
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 0030548B mov esi, [eax*8+0x97A96C]
    c.ecx = c.edx;  // 00305492 mov ecx, edx
    c.ecx = c.ecx >> 12u;  // 00305494 shr ecx, 0x0C
    if (c.ecx != c.esi) goto loc_003054B0;  // 00305499 jnz 0x003054B0
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0030549B mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_003054B0;  // 003054A4 jz 0x003054B0
    c.ecx = R32(c.eax + 0x240u);  // 003054A6 mov ecx, [eax+0x240]
    if (c.ecx != 0) goto loc_003054B7;  // 003054AE jnz 0x003054B7
loc_003054B0:
    SetLow8(c.eax, 0u);  // 003054B0 xor al, al
    c.esi = Pop(c);  // 003054B2 pop esi
    c.esp = c.ebp;  // 003054B3 mov esp, ebp
    c.ebp = Pop(c);  // 003054B5 pop ebp
    return Ret(c);  // 003054B6 ret
loc_003054B7:
    c.eax = R32(0x82E110u);  // 003054B7 mov eax, [0x0082E110]
    c.ecx = R32(0x82E114u);  // 003054BC mov ecx, [0x0082E114]
    Push(c, 0x42700000u);  // 003054C2 push 0x42700000
    W32(c.esp + 0x24u, c.eax);  // 003054C7 mov [esp+0x24], eax
    c.eax = R32(0x82E118u);  // 003054CB mov eax, [0x0082E118]
    Push(c, 0x1u);  // 003054D0 push 0x01
    Push(c, 0x2601E0u);  // 003054D2 push 0x2601E0
    W32(c.esp + 0x34u, c.eax);  // 003054D7 mov [esp+0x34], eax
    c.eax = R32(c.ebp + 0xCu);  // 003054DB mov eax, [ebp+0x0C]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 003054DE movss xmm1, dword ptr [eax+0x08]
    LoadSS(c, 0, R32(c.eax));  // 003054E3 movss xmm0, dword ptr [eax]
    Push(c, 0x2601A0u);  // 003054E7 push 0x2601A0
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 003054EC movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 003054F2 movss xmm1, dword ptr [eax+0x04]
    c.eax = c.esp + 0x30u;  // 003054F7 lea eax, [esp+0x30]
    Push(c, c.eax);  // 003054FB push eax
    c.eax = R32(c.ebp + 0x10u);  // 003054FC mov eax, [ebp+0x10]
    Push(c, 0x1u);  // 003054FF push 0x01
    Push(c, 0x0u);  // 00305501 push 0x00
    Push(c, 0x0u);  // 00305503 push 0x00
    Push(c, 0x0u);  // 00305505 push 0x00
    Push(c, c.eax);  // 00305507 push eax
    c.eax = R32(0x98A550u);  // 00305508 mov eax, [0x0098A550]
    Push(c, 0x41C00000u);  // 0030550D push 0x41C00000
    W32(c.esp + 0x50u, c.ecx);  // 00305512 mov [esp+0x50], ecx
    c.ecx = R32(0x82E11Cu);  // 00305516 mov ecx, [0x0082E11C]
    Push(c, c.eax);  // 0030551C push eax
    c.eax = c.esp + 0x40u;  // 0030551D lea eax, [esp+0x40]
    W32(c.esp + 0x5Cu, c.ecx);  // 00305521 mov [esp+0x5C], ecx
    c.ecx = uint32_t(R8(c.ebp + 0x14u));  // 00305525 movzx ecx, byte ptr [ebp+0x14]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00305529 movss [esp+0x4C], xmm0
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 0030552F movss [esp+0x44], xmm1
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00305535 movss [esp+0x40], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0030553B movaps xmm0, [esp+0x40]
    Push(c, c.eax);  // 00305540 push eax
    Push(c, c.edx);  // 00305541 push edx
    { uint32_t ea = (uint32_t)(c.esp + 0x48u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00305542 movaps [esp+0x48], xmm0
    CallAt(c, 0x002DCC60, 0x0030554C);  // 00305547 call 0x002DCC60
    c.esp = c.esp + 0x38u;  // 0030554C add esp, 0x38
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 00305551 setnz al
    c.esi = Pop(c);  // 00305554 pop esi
    c.esp = c.ebp;  // 00305555 mov esp, ebp
    c.ebp = Pop(c);  // 00305557 pop ebp
    return Ret(c);  // 00305558 ret
}

// Scr_ActorGrabGrenade (00305560): an entity handle: the actor grabs its grenade (Actor_Grenade_Grab) when it has one (+0x1310)
void Scr_ActorGrabGrenade(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00305560 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00305564 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00305566 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_003055A6;  // 00305570 jnl 0x003055A6
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00305572 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00305579 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_003055A6;  // 0030557E jnz 0x003055A6
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00305580 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_003055A6;  // 00305589 jz 0x003055A6
    Push(c, c.esi);  // 0030558B push esi
    c.esi = R32(c.eax + 0x240u);  // 0030558C mov esi, [eax+0x240]
    if (c.esi == 0) goto loc_003055A5;  // 00305594 jz 0x003055A5
    c.eax = R32(c.esi + 0x1310u);  // 00305596 mov eax, [esi+0x1310]
    if (c.eax == 0) goto loc_003055A5;  // 0030559E jz 0x003055A5
    CallAt(c, 0x002091E0, 0x003055A5);  // 003055A0 call 0x002091E0
loc_003055A5:
    c.esi = Pop(c);  // 003055A5 pop esi
loc_003055A6:
    return Ret(c);  // 003055A6 ret
}

// Scr_ActorEnterProne (003055B0): an entity handle and a time: the actor goes prone (Actor_EnterProne) over the time in ms
void Scr_ActorEnterProne(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 003055B0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 003055B4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 003055B6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00305602;  // 003055C0 jnl 0x00305602
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 003055C2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 003055C9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00305602;  // 003055CE jnz 0x00305602
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 003055D0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00305602;  // 003055D9 jz 0x00305602
    c.eax = R32(c.eax + 0x240u);  // 003055DB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00305602;  // 003055E3 jz 0x00305602
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 003055E5 movss xmm0, dword ptr [esp+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 003055EB mulss xmm0, [0x0083EB9C]
    Push(c, c.ebx);  // 003055F3 push ebx
    Push(c, c.edi);  // 003055F4 push edi
    c.edi = c.eax;  // 003055F5 mov edi, eax
    c.ebx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 003055F7 cvttss2si ebx, xmm0
    CallAt(c, 0x00265900, 0x00305600);  // 003055FB call 0x00265900
    c.edi = Pop(c);  // 00305600 pop edi
    c.ebx = Pop(c);  // 00305601 pop ebx
loc_00305602:
    return Ret(c);  // 00305602 ret
}

// Scr_ActorMagicGrenadeDefault (00305610): an entity handle, a velocity and a start point: Scr_ActorMagicGrenade with a 5 second fuse
void Scr_ActorMagicGrenadeDefault(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 00305610 mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x8u);  // 00305614 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 00305618 mov edx, [esp+0x04]
    Push(c, 0x40A00000u);  // 0030561C push 0x40A00000
    Push(c, c.eax);  // 00305621 push eax
    Push(c, c.ecx);  // 00305622 push ecx
    Push(c, c.edx);  // 00305623 push edx
    CallAt(c, 0x00304E00, 0x00305629);  // 00305624 call 0x00304E00
    c.esp = c.esp + 0x10u;  // 00305629 add esp, 0x10
    return Ret(c);  // 0030562C ret
}

// Ent_CallWithNamesEmpty (00305630): an entity and a name: Ent_CallWithNames with an empty script string as the third name
void Ent_CallWithNamesEmpty(X86Context& c) {
    Push(c, c.ecx);  // 00305630 push ecx
    Push(c, 0x82DFEBu);  // 00305631 push 0x82DFEB
    c.ecx = c.esp + 0x4u;  // 00305636 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0030563F);  // 0030563A call 0x0011EB50
    c.ecx = R32(c.esp + 0xCu);  // 0030563F mov ecx, [esp+0x0C]
    c.edx = R32(c.esp + 0x8u);  // 00305643 mov edx, [esp+0x08]
    c.eax = c.esp;  // 00305647 lea eax, [esp]
    Push(c, c.eax);  // 0030564A push eax
    Push(c, c.ecx);  // 0030564B push ecx
    Push(c, c.edx);  // 0030564C push edx
    CallAt(c, 0x00305150, 0x00305652);  // 0030564D call 0x00305150
    c.esp = c.esp + 0xCu;  // 00305652 add esp, 0x0C
    c.ecx = c.esp;  // 00305655 lea ecx, [esp]
    CallAt(c, 0x0011D640, 0x0030565D);  // 00305658 call 0x0011D640
    c.ecx = Pop(c);  // 0030565D pop ecx
    return Ret(c);  // 0030565E ret
}

// Ent_SetAnimRateEmpty (00305660): an entity and a value: Ent_SetAnimRate with an empty script string and two zeros
void Ent_SetAnimRateEmpty(X86Context& c) {
    Push(c, c.ecx);  // 00305660 push ecx
    Push(c, 0x82DFEBu);  // 00305661 push 0x82DFEB
    c.ecx = c.esp + 0x4u;  // 00305666 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0030566F);  // 0030566A call 0x0011EB50
    c.ecx = R32(c.esp + 0xCu);  // 0030566F mov ecx, [esp+0x0C]
    c.edx = R32(c.esp + 0x8u);  // 00305673 mov edx, [esp+0x08]
    Push(c, 0x0u);  // 00305677 push 0x00
    Push(c, 0x0u);  // 00305679 push 0x00
    c.eax = c.esp + 0x8u;  // 0030567B lea eax, [esp+0x08]
    Push(c, c.eax);  // 0030567F push eax
    Push(c, c.ecx);  // 00305680 push ecx
    Push(c, c.edx);  // 00305681 push edx
    CallAt(c, 0x003051C0, 0x00305687);  // 00305682 call 0x003051C0
    c.esp = c.esp + 0x14u;  // 00305687 add esp, 0x14
    c.ecx = c.esp;  // 0030568A lea ecx, [esp]
    CallAt(c, 0x0011D640, 0x00305692);  // 0030568D call 0x0011D640
    c.ecx = Pop(c);  // 00305692 pop ecx
    return Ret(c);  // 00305693 ret
}

// Ent_PlaySoundAlias (00305D80): an entity handle, a sound alias and a value: FXCmd_PlaySoundAliasMode7 on the entity; eax its result, -1 for an empty alias or bad handle
void Ent_PlaySoundAlias(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x8u);  // 00305D80 mov eax, [esp+0x08]
    c.eax = R32(c.eax);  // 00305D84 mov eax, [eax]
    if (c.eax == 0) goto loc_00305D96;  // 00305D88 jz 0x00305D96
    c.edx = c.eax + 0x6u;  // 00305D8A lea edx, [eax+0x06]
    if (c.edx == 0) goto loc_00305D96;  // 00305D8F jz 0x00305D96
    if (uint32_t(R8(c.edx)) != 0x0u) goto loc_00305D9C;  // 00305D94 jnz 0x00305D9C
loc_00305D96:
    c.eax = 0xFFFFFFFFu;  // 00305D96 mov eax, 0xFFFFFFFF
    return Ret(c);  // 00305D9B ret
loc_00305D9C:
    c.ecx = R32(c.esp + 0x4u);  // 00305D9C mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00305DA0 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00305DA2 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00305DD9;  // 00305DAC jnl 0x00305DD9
    Push(c, c.esi);  // 00305DAE push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 00305DAF mov esi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00305DB6 shr ecx, 0x0C
    ua = c.ecx; ub = c.esi;
    c.esi = Pop(c);  // 00305DBB pop esi
    if (ua != ub) goto loc_00305DD9;  // 00305DBC jnz 0x00305DD9
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00305DBE mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00305DD9;  // 00305DC7 jz 0x00305DD9
    c.ecx = R32(c.esp + 0xCu);  // 00305DC9 mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00305DCD push ecx
    Push(c, c.edx);  // 00305DCE push edx
    Push(c, c.eax);  // 00305DCF push eax
    CallAt(c, 0x002A6880, 0x00305DD5);  // 00305DD0 call 0x002A6880
    c.esp = c.esp + 0xCu;  // 00305DD5 add esp, 0x0C
    return Ret(c);  // 00305DD8 ret
loc_00305DD9:
    c.eax = c.eax | 0xFFFFFFFFu;  // 00305DD9 or eax, 0xFFFFFFFF
    return Ret(c);  // 00305DDC ret
}

// Ent_PlaySoundWithNotify (00305E70): an entity handle, a sound alias, a value and a notify flag: on an entity without +0x3c4, G_SetSoundDoneNotify when asked and FXCmd_PlaySoundAliasAtPoint; eax its result, -1 otherwise
void Ent_PlaySoundWithNotify(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.edi);  // 00305E70 push edi
    c.edi = R32(c.esp + 0xCu);  // 00305E71 mov edi, [esp+0x0C]
    c.eax = R32(c.edi);  // 00305E75 mov eax, [edi]
    if (c.eax == 0) goto loc_00305E85;  // 00305E79 jz 0x00305E85
    c.eax = c.eax + 0x6u;  // 00305E7B add eax, 0x06
    if (c.eax == 0) goto loc_00305E85;  // 00305E7E jz 0x00305E85
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_00305E8A;  // 00305E83 jnz 0x00305E8A
loc_00305E85:
    c.eax = c.eax | 0xFFFFFFFFu;  // 00305E85 or eax, 0xFFFFFFFF
    c.edi = Pop(c);  // 00305E88 pop edi
    return Ret(c);  // 00305E89 ret
loc_00305E8A:
    c.ecx = R32(c.esp + 0x8u);  // 00305E8A mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 00305E8E mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00305E90 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 00305E9A push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00305EF2;  // 00305E9B jnl 0x00305EF2
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00305E9D mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00305EA4 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00305EF2;  // 00305EA9 jnz 0x00305EF2
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00305EAB mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_00305EF2;  // 00305EB4 jz 0x00305EF2
    c.eax = R32(c.esi + 0x3C4u);  // 00305EB6 mov eax, [esi+0x3C4]
    if (c.eax != 0) goto loc_00305EF2;  // 00305EBE jnz 0x00305EF2
    Push(c, c.ebx);  // 00305EC0 push ebx
    c.ebx = R32(c.esp + 0x1Cu);  // 00305EC1 mov ebx, [esp+0x1C]
    if (c.ebx != 0) {  // 00305EC7 jz 0x00305ED0
        c.eax = c.esi;  // 00305EC9 mov eax, esi
        CallAt(c, 0x002BE3E0, 0x00305ED0);  // 00305ECB call 0x002BE3E0
    }
    c.eax = R32(c.edi);  // 00305ED0 mov eax, [edi]
    ua = c.eax;
    c.ebx = Pop(c);  // 00305ED4 pop ebx
    if (ua != 0) {  // 00305ED5 jz 0x00305EDC
        c.eax = c.eax + 0x6u;  // 00305ED7 add eax, 0x06
        goto loc_00305EDE;  // 00305EDA jmp 0x00305EDE
    }
    c.eax = 0u;  // 00305EDC xor eax, eax
loc_00305EDE:
    c.ecx = R32(c.esp + 0x14u);  // 00305EDE mov ecx, [esp+0x14]
    Push(c, 0x0u);  // 00305EE2 push 0x00
    Push(c, c.ecx);  // 00305EE4 push ecx
    Push(c, c.eax);  // 00305EE5 push eax
    Push(c, c.esi);  // 00305EE6 push esi
    CallAt(c, 0x002A6740, 0x00305EEC);  // 00305EE7 call 0x002A6740
    c.esp = c.esp + 0x10u;  // 00305EEC add esp, 0x10
    c.esi = Pop(c);  // 00305EEF pop esi
    c.edi = Pop(c);  // 00305EF0 pop edi
    return Ret(c);  // 00305EF1 ret
loc_00305EF2:
    c.esi = Pop(c);  // 00305EF2 pop esi
    c.eax = c.eax | 0xFFFFFFFFu;  // 00305EF3 or eax, 0xFFFFFFFF
    c.edi = Pop(c);  // 00305EF6 pop edi
    return Ret(c);  // 00305EF7 ret
}

// Turret_PlayWeaponSound (00305F90): an entity handle and a sound kind 0, 1 or 2: FXCmd_PlayWeaponSound (jumped to) with the turret's weapon (+0x23c +0x80 in 0x96bd10) and sound 0x17, 0x18 or 0x19
void Turret_PlayWeaponSound(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00305F90 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00305F94 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00305F96 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0030601F;  // 00305FA0 jnl 0x0030601F
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00305FA2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00305FA9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0030601F;  // 00305FAE jnz 0x0030601F
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00305FB0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0030601F;  // 00305FB9 jz 0x0030601F
    c.ecx = R32(c.eax + 0x23Cu);  // 00305FBB mov ecx, [eax+0x23C]
    if (c.ecx == 0) goto loc_0030601F;  // 00305FC3 jz 0x0030601F
    c.ecx = R32(c.ecx + 0x80u);  // 00305FC5 mov ecx, [ecx+0x80]
    c.edx = R32(c.esp + 0x8u);  // 00305FCB mov edx, [esp+0x08]
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x34u));  // 00305FCF imul ecx, ecx, 0x34
    c.ecx = c.ecx + 0x96BD10u;  // 00305FD2 add ecx, 0x96BD10
    ua = c.edx; ub = 0x0u;
    c.edx = c.edx - 0x0u;  // 00305FD8 sub edx, 0x00
    if (ua != ub) {  // 00305FDB jz 0x0030600B
        c.edx = c.edx - 1u;  // 00305FDD dec edx
        if (c.edx != 0) {  // 00305FDE jz 0x00305FF7
            c.edx = c.edx - 1u;  // 00305FE0 dec edx
            if (c.edx != 0) goto loc_0030601F;  // 00305FE1 jnz 0x0030601F
            W32(c.esp + 0x8u, 0x19u);  // 00305FE3 mov dword ptr [esp+0x08], 0x19
            c.ecx = R32(c.ecx + 0x4u);  // 00305FEB mov ecx, [ecx+0x04]
            W32(c.esp + 0x4u, c.ecx);  // 00305FEE mov [esp+0x04], ecx
            return Jump(c, 0x002A62D0);  // 00305FF2 jmp 0x002A62D0
        }
        W32(c.esp + 0x8u, 0x18u);  // 00305FF7 mov dword ptr [esp+0x08], 0x18
        c.edx = R32(c.ecx + 0x4u);  // 00305FFF mov edx, [ecx+0x04]
        W32(c.esp + 0x4u, c.edx);  // 00306002 mov [esp+0x04], edx
        return Jump(c, 0x002A62D0);  // 00306006 jmp 0x002A62D0
    }
    W32(c.esp + 0x8u, 0x17u);  // 0030600B mov dword ptr [esp+0x08], 0x17
    c.ecx = R32(c.ecx + 0x4u);  // 00306013 mov ecx, [ecx+0x04]
    W32(c.esp + 0x4u, c.ecx);  // 00306016 mov [esp+0x04], ecx
    return Jump(c, 0x002A62D0);  // 0030601A jmp 0x002A62D0
loc_0030601F:
    c.eax = c.eax | 0xFFFFFFFFu;  // 0030601F or eax, 0xFFFFFFFF
    return Ret(c);  // 00306022 ret
}

// Scr_Spawn (00306120): a classname, an origin, spawn flags and a memory context: a new entity (G_Spawn) with the classname and its hash, the origin and flags (+0x2a0), G_CallSpawn; eax the entity number, 0 with "unable to spawn" formatted when it fails
void Scr_Spawn(X86Context& c) {
    c.eax = R32(c.esp + 0x10u);  // 00306120 mov eax, [esp+0x10]
    if (c.eax == 0) {  // 00306126 jnz 0x0030612D
        c.eax = c.eax | 0xFFFFFFFFu;  // 00306128 or eax, 0xFFFFFFFF
        goto loc_00306130;  // 0030612B jmp 0x00306130
    }
    c.eax = R32(c.eax + 0x28u);  // 0030612D mov eax, [eax+0x28]
loc_00306130:
    Push(c, c.ebx);  // 00306130 push ebx
    Push(c, c.esi);  // 00306131 push esi
    Push(c, c.edi);  // 00306132 push edi
    CallAt(c, 0x002D7030, 0x00306138);  // 00306133 call 0x002D7030
    c.ebx = R32(c.esp + 0x10u);  // 00306138 mov ebx, [esp+0x10]
    c.esi = c.eax;  // 0030613C mov esi, eax
    c.edi = c.esi + 0x25Cu;  // 0030613E lea edi, [esi+0x25C]
    Push(c, c.ebx);  // 00306144 push ebx
    c.ecx = c.edi;  // 00306145 mov ecx, edi
    CallAt(c, 0x0011D600, 0x0030614C);  // 00306147 call 0x0011D600
    c.edi = R32(c.edi);  // 0030614C mov edi, [edi]
    if (c.edi != 0) {  // 00306150 jz 0x00306157
        c.edx = c.edi + 0x6u;  // 00306152 lea edx, [edi+0x06]
        goto loc_00306159;  // 00306155 jmp 0x00306159
    }
    c.edx = 0u;  // 00306157 xor edx, edx
loc_00306159:
    CallAt(c, 0x00292FE0, 0x0030615E);  // 00306159 call 0x00292FE0
    W32(c.esi + 0x260u, c.eax);  // 0030615E mov [esi+0x260], eax
    c.eax = R32(c.esp + 0x14u);  // 00306164 mov eax, [esp+0x14]
    c.ecx = R32(c.eax);  // 00306168 mov ecx, [eax]
    W32(c.esi + 0x140u, c.ecx);  // 0030616A mov [esi+0x140], ecx
    c.edx = R32(c.eax + 0x4u);  // 00306170 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x18u);  // 00306173 mov ecx, [esp+0x18]
    W32(c.esi + 0x144u, c.edx);  // 00306177 mov [esi+0x144], edx
    c.eax = R32(c.eax + 0x8u);  // 0030617D mov eax, [eax+0x08]
    W32(c.esi + 0x148u, c.eax);  // 00306180 mov [esi+0x148], eax
    c.edi = c.esi;  // 00306186 mov edi, esi
    W32(c.esi + 0x2A0u, c.ecx);  // 00306188 mov [esi+0x2A0], ecx
    CallAt(c, 0x00260220, 0x00306193);  // 0030618E call 0x00260220
    if (c.eax != 0) {  // 00306195 jz 0x003061A6
        CallAt(c, 0x002FB310, 0x0030619C);  // 00306197 call 0x002FB310
        c.eax = R32(c.esi + 0x224u);  // 0030619C mov eax, [esi+0x224]
        c.edi = Pop(c);  // 003061A2 pop edi
        c.esi = Pop(c);  // 003061A3 pop esi
        c.ebx = Pop(c);  // 003061A4 pop ebx
        return Ret(c);  // 003061A5 ret
    }
    c.eax = R32(c.ebx);  // 003061A6 mov eax, [ebx]
    if (c.eax != 0) {  // 003061AA jz 0x003061C3
        c.eax = c.eax + 0x6u;  // 003061AC add eax, 0x06
        Push(c, c.eax);  // 003061AF push eax
        Push(c, 0x832598u);  // 003061B0 push 0x832598
        CallAt(c, 0x002A93D0, 0x003061BA);  // 003061B5 call 0x002A93D0
        c.esp = c.esp + 0x8u;  // 003061BA add esp, 0x08
        c.edi = Pop(c);  // 003061BD pop edi
        c.esi = Pop(c);  // 003061BE pop esi
        c.eax = 0u;  // 003061BF xor eax, eax
        c.ebx = Pop(c);  // 003061C1 pop ebx
        return Ret(c);  // 003061C2 ret
    }
    c.eax = 0u;  // 003061C3 xor eax, eax
    Push(c, c.eax);  // 003061C5 push eax
    Push(c, 0x832598u);  // 003061C6 push 0x832598
    CallAt(c, 0x002A93D0, 0x003061D0);  // 003061CB call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 003061D0 add esp, 0x08
    c.edi = Pop(c);  // 003061D3 pop edi
    c.esi = Pop(c);  // 003061D4 pop esi
    c.eax = 0u;  // 003061D5 xor eax, eax
    c.ebx = Pop(c);  // 003061D7 pop ebx
    return Ret(c);  // 003061D8 ret
}

// Actor_GetNearestNode (003062A0): an entity handle: the actor's nearest path node (Sentient_CachedNearestNode, radius 192) stored at +0x7e0; eax its number, 0 for none
void Actor_GetNearestNode(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 003062A0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 003062A4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 003062A6 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 003062B0 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00306308;  // 003062B1 jnl 0x00306308
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 003062B3 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 003062BA shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00306308;  // 003062BF jnz 0x00306308
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 003062C1 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00306308;  // 003062CA jz 0x00306308
    c.esi = R32(c.eax + 0x240u);  // 003062CC mov esi, [eax+0x240]
    if (c.esi == 0) goto loc_00306308;  // 003062D4 jz 0x00306308
    Push(c, c.edi);  // 003062D6 push edi
    c.edi = R32(c.esi + 0x4u);  // 003062D7 mov edi, [esi+0x04]
    Push(c, 0x0u);  // 003062DA push 0x00
    Push(c, 0x43400000u);  // 003062DC push 0x43400000
    Push(c, 0x0u);  // 003062E1 push 0x00
    Push(c, 0x0u);  // 003062E3 push 0x00
    Push(c, 0x0u);  // 003062E5 push 0x00
    Push(c, 0x0u);  // 003062E7 push 0x00
    CallAt(c, 0x002095C0, 0x003062EE);  // 003062E9 call 0x002095C0
    ua = c.eax;
    c.edi = Pop(c);  // 003062F0 pop edi
    if (ua != 0) {  // 003062F1 jz 0x003062FE
        W32(c.esi + 0x7E0u, c.eax);  // 003062F3 mov [esi+0x7E0], eax
        c.eax = uint32_t(R16(c.eax));  // 003062F9 movzx eax, word ptr [eax]
        c.esi = Pop(c);  // 003062FC pop esi
        return Ret(c);  // 003062FD ret
    }
    W32(c.esi + 0x7E0u, 0x0u);  // 003062FE mov dword ptr [esi+0x7E0], 0x00
loc_00306308:
    c.eax = 0u;  // 00306308 xor eax, eax
    c.esi = Pop(c);  // 0030630A pop esi
    return Ret(c);  // 0030630B ret
}

// Actor_NodeSeesEnemyNode (00306310): an entity handle: eax 1 when the actor's and its enemy's nearest nodes are the same or see each other (PathNode_CanSee), 0 otherwise
void Actor_NodeSeesEnemyNode(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00306310 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00306314 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00306316 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.ebx);  // 00306320 push ebx
    if (int32_t(ua) >= int32_t(ub)) goto loc_00306346;  // 00306321 jnl 0x00306346
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00306323 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0030632A shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00306346;  // 0030632F jnz 0x00306346
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00306331 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00306346;  // 0030633A jz 0x00306346
    c.ebx = R32(c.eax + 0x240u);  // 0030633C mov ebx, [eax+0x240]
    if (c.ebx != 0) goto loc_0030634A;  // 00306344 jnz 0x0030634A
loc_00306346:
    c.eax = 0u;  // 00306346 xor eax, eax
    c.ebx = Pop(c);  // 00306348 pop ebx
    return Ret(c);  // 00306349 ret
loc_0030634A:
    Push(c, c.edi);  // 0030634A push edi
    c.edi = R32(c.ebx + 0x4u);  // 0030634B mov edi, [ebx+0x04]
    c.eax = R32(c.edi + 0x3Cu);  // 0030634E mov eax, [edi+0x3C]
    if (c.eax == 0) {  // 00306353 jnz 0x0030635A
        c.edi = Pop(c);  // 00306355 pop edi
        c.eax = 0u;  // 00306356 xor eax, eax
        c.ebx = Pop(c);  // 00306358 pop ebx
        return Ret(c);  // 00306359 ret
    }
    Push(c, c.esi);  // 0030635A push esi
    Push(c, 0x0u);  // 0030635B push 0x00
    Push(c, 0x43400000u);  // 0030635D push 0x43400000
    Push(c, 0x1u);  // 00306362 push 0x01
    Push(c, 0x0u);  // 00306364 push 0x00
    Push(c, 0x0u);  // 00306366 push 0x00
    Push(c, 0x0u);  // 00306368 push 0x00
    CallAt(c, 0x002095C0, 0x0030636F);  // 0030636A call 0x002095C0
    Push(c, 0x0u);  // 0030636F push 0x00
    Push(c, 0x43400000u);  // 00306371 push 0x43400000
    Push(c, 0x1u);  // 00306376 push 0x01
    Push(c, 0x0u);  // 00306378 push 0x00
    c.esi = c.eax;  // 0030637A mov esi, eax
    c.eax = R32(c.ebx + 0x4u);  // 0030637C mov eax, [ebx+0x04]
    c.edi = R32(c.eax + 0x3Cu);  // 0030637F mov edi, [eax+0x3C]
    Push(c, 0x0u);  // 00306382 push 0x00
    Push(c, 0x0u);  // 00306384 push 0x00
    CallAt(c, 0x002095C0, 0x0030638B);  // 00306386 call 0x002095C0
    if (c.esi == 0) goto loc_003063B1;  // 0030638D jz 0x003063B1
    if (c.eax == 0) goto loc_003063B1;  // 00306391 jz 0x003063B1
    if (c.esi != c.eax) {  // 00306395 jz 0x003063A8
        Push(c, c.eax);  // 00306397 push eax
        c.eax = R32(0x95F4F4u);  // 00306398 mov eax, [0x0095F4F4]
        c.ecx = c.esi;  // 0030639D mov ecx, esi
        CallAt(c, 0x002B0D10, 0x003063A4);  // 0030639F call 0x002B0D10
        if ((c.eax & 0xFF) == 0) goto loc_003063B1;  // 003063A6 jz 0x003063B1
    }
    c.esi = Pop(c);  // 003063A8 pop esi
    c.edi = Pop(c);  // 003063A9 pop edi
    c.eax = 0x1u;  // 003063AA mov eax, 0x01
    c.ebx = Pop(c);  // 003063AF pop ebx
    return Ret(c);  // 003063B0 ret
loc_003063B1:
    c.esi = Pop(c);  // 003063B1 pop esi
    c.edi = Pop(c);  // 003063B2 pop edi
    c.eax = 0u;  // 003063B3 xor eax, eax
    c.ebx = Pop(c);  // 003063B5 pop ebx
    return Ret(c);  // 003063B6 ret
}

// Actor_FindNodeNear (00306D50): an entity handle and two values: a path node found for the actor (0x209700); eax its number, 0 for none
void Actor_FindNodeNear(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00306D50 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00306D54 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00306D56 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00306DAA;  // 00306D60 jnl 0x00306DAA
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00306D62 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00306D69 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00306DAA;  // 00306D6E jnz 0x00306DAA
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00306D70 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00306DAA;  // 00306D79 jz 0x00306DAA
    c.eax = R32(c.eax + 0x240u);  // 00306D7B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00306DAA;  // 00306D83 jz 0x00306DAA
    c.ecx = R32(c.esp + 0xCu);  // 00306D85 mov ecx, [esp+0x0C]
    c.edx = R32(c.esp + 0x8u);  // 00306D89 mov edx, [esp+0x08]
    c.eax = R32(c.eax + 0x4u);  // 00306D8D mov eax, [eax+0x04]
    Push(c, c.ebx);  // 00306D90 push ebx
    Push(c, c.ecx);  // 00306D91 push ecx
    Push(c, c.edx);  // 00306D92 push edx
    Push(c, 0x0u);  // 00306D93 push 0x00
    Push(c, 0x0u);  // 00306D95 push 0x00
    Push(c, c.eax);  // 00306D97 push eax
    c.ebx = 0u;  // 00306D98 xor ebx, ebx
    c.edx = 0u;  // 00306D9A xor edx, edx
    CallAt(c, 0x00209700, 0x00306DA1);  // 00306D9C call 0x00209700
    ua = c.eax;
    c.ebx = Pop(c);  // 00306DA3 pop ebx
    if (ua == 0) goto loc_00306DAA;  // 00306DA4 jz 0x00306DAA
    c.eax = uint32_t(R16(c.eax));  // 00306DA6 movzx eax, word ptr [eax]
    return Ret(c);  // 00306DA9 ret
loc_00306DAA:
    c.eax = 0u;  // 00306DAA xor eax, eax
    return Ret(c);  // 00306DAC ret
}

// Actor_TraceFromMuzzle (00306DB0): an entity handle, an offset and a value: the actor's muzzle (Actor_GetMuzzleInfo) plus the offset traced (0x20a140, 0x95f704 the actor's entity meanwhile); eax its result, 0 without a muzzle
void Actor_TraceFromMuzzle(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00306DB0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00306DB4 mov eax, ecx
    c.esp = c.esp - 0x18u;  // 00306DB6 sub esp, 0x18
    c.eax = c.eax & 0xFFFu;  // 00306DB9 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.edi);  // 00306DC3 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00306E13;  // 00306DC4 jnl 0x00306E13
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00306DC6 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00306DCD shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00306E13;  // 00306DD2 jnz 0x00306E13
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00306DD4 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00306E13;  // 00306DDD jz 0x00306E13
    c.edi = R32(c.eax + 0x240u);  // 00306DDF mov edi, [eax+0x240]
    if (c.edi == 0) goto loc_00306E13;  // 00306DE7 jz 0x00306E13
    LoadSS(c, 0, R32(0x922EB8u));  // 00306DE9 movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x0u);  // 00306DF1 push 0x00
    c.eax = c.esp + 0x8u;  // 00306DF3 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00306DF7 push eax
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00306DF8 movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00306DFE movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00306E04 movss [esp+0x14], xmm0
    CallAt(c, 0x00206080, 0x00306E0F);  // 00306E0A call 0x00206080
    if (c.eax != 0) goto loc_00306E1A;  // 00306E11 jnz 0x00306E1A
loc_00306E13:
    c.eax = 0u;  // 00306E13 xor eax, eax
    c.edi = Pop(c);  // 00306E15 pop edi
    c.esp = c.esp + 0x18u;  // 00306E16 add esp, 0x18
    return Ret(c);  // 00306E19 ret
loc_00306E1A:
    c.eax = R32(c.esp + 0x28u);  // 00306E1A mov eax, [esp+0x28]
    LoadSS(c, 0, R32(c.eax));  // 00306E1E movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x4u);  // 00306E22 addss xmm0, [esp+0x04]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00306E28 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 00306E2E movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x8u);  // 00306E33 addss xmm0, [esp+0x08]
    c.ecx = R32(c.esp + 0x10u);  // 00306E39 mov ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00306E3D movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 00306E43 movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0xCu);  // 00306E48 addss xmm0, [esp+0x0C]
    c.edx = R32(c.esp + 0x14u);  // 00306E4E mov edx, [esp+0x14]
    W32(c.esp + 0x4u, c.ecx);  // 00306E52 mov [esp+0x04], ecx
    c.ecx = R32(c.edi);  // 00306E56 mov ecx, [edi]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00306E58 movss [esp+0x18], xmm0
    c.eax = R32(c.esp + 0x18u);  // 00306E5E mov eax, [esp+0x18]
    W32(c.esp + 0xCu, c.eax);  // 00306E62 mov [esp+0x0C], eax
    W32(0x95F704u, c.ecx);  // 00306E66 mov [0x0095F704], ecx
    c.ecx = R32(c.esp + 0x24u);  // 00306E6C mov ecx, [esp+0x24]
    Push(c, c.edi);  // 00306E70 push edi
    c.eax = c.esp + 0x8u;  // 00306E71 lea eax, [esp+0x08]
    W32(c.esp + 0xCu, c.edx);  // 00306E75 mov [esp+0x0C], edx
    CallAt(c, 0x0020A140, 0x00306E7E);  // 00306E79 call 0x0020A140
    W32(0x95F704u, 0x0u);  // 00306E7E mov dword ptr [0x0095F704], 0x00
    c.edi = Pop(c);  // 00306E88 pop edi
    c.esp = c.esp + 0x18u;  // 00306E89 add esp, 0x18
    return Ret(c);  // 00306E8C ret
}

// Actor_SetAnimPairWeights (00306E90): an entity handle, two anims, a weight and a time: when the actor's anim timers (+0x198, +0x19c, +0x1a0) allow, the first anim's goal weight set and the second's cleared (AnimTree_SetGoalWeight), then 0x20d430 (jumped to)
void Actor_SetAnimPairWeights(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00306E90 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00306E94 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00306E96 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00306EF9;  // 00306EA0 jnl 0x00306EF9
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00306EA2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00306EA9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00306EF9;  // 00306EAE jnz 0x00306EF9
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00306EB0 mov eax, [eax*8+0x97A968]
    Push(c, c.ebx);  // 00306EB7 push ebx
    c.ebx = 0u;  // 00306EB8 xor ebx, ebx
    if (c.eax == c.ebx) goto loc_00306EF8;  // 00306EBC jz 0x00306EF8
    Push(c, c.esi);  // 00306EBE push esi
    c.esi = R32(c.eax + 0x240u);  // 00306EBF mov esi, [eax+0x240]
    if (c.esi == c.ebx) goto loc_00306EF7;  // 00306EC7 jz 0x00306EF7
    c.ecx = R32(c.esi + 0x19Cu);  // 00306EC9 mov ecx, [esi+0x19C]
    if (c.ecx == c.ebx) goto loc_00306EF7;  // 00306ED1 jz 0x00306EF7
    if (R32(c.esi + 0x198u) != c.ebx) goto loc_00306EF7;  // 00306ED9 jnz 0x00306EF7
    c.eax = R32(c.esi + 0x1A0u);  // 00306EDB mov eax, [esi+0x1A0]
    if (c.eax == c.ebx) goto loc_00306F0A;  // 00306EE3 jz 0x00306F0A
    if (int32_t(c.eax) >= int32_t(c.ebx)) goto loc_00306EFA;  // 00306EE5 jnl 0x00306EFA
    c.ecx = c.ecx - c.eax;  // 00306EE7 sub ecx, eax
    if (int32_t(c.ecx) >= int32_t(R32(0x98540Cu))) goto loc_00306F0A;  // 00306EEF jnl 0x00306F0A
    W32(c.esi + 0x19Cu, c.ebx);  // 00306EF1 mov [esi+0x19C], ebx
loc_00306EF7:
    c.esi = Pop(c);  // 00306EF7 pop esi
loc_00306EF8:
    c.ebx = Pop(c);  // 00306EF8 pop ebx
loc_00306EF9:
    return Ret(c);  // 00306EF9 ret
loc_00306EFA:
    c.eax = c.eax + c.ecx;  // 00306EFA add eax, ecx
    if (int32_t(c.eax) >= int32_t(R32(0x98540Cu))) goto loc_00306F0A;  // 00306F02 jnl 0x00306F0A
    W32(c.esi + 0x1A0u, c.ebx);  // 00306F04 mov [esi+0x1A0], ebx
loc_00306F0A:
    Push(c, c.ebp);  // 00306F0A push ebp
    Push(c, c.edi);  // 00306F0B push edi
    CallAt(c, 0x00204060, 0x00306F11);  // 00306F0C call 0x00204060
    c.ebp = R32(c.esp + 0x24u);  // 00306F11 mov ebp, [esp+0x24]
    Push(c, c.ebx);  // 00306F15 push ebx
    Push(c, c.ebx);  // 00306F16 push ebx
    Push(c, c.ebx);  // 00306F17 push ebx
    c.ebx = R32(c.esp + 0x34u);  // 00306F18 mov ebx, [esp+0x34]
    c.edi = c.eax;  // 00306F1C mov edi, eax
    c.eax = R32(c.esp + 0x2Cu);  // 00306F1E mov eax, [esp+0x2C]
    Push(c, c.ebx);  // 00306F22 push ebx
    Push(c, c.ebp);  // 00306F23 push ebp
    Push(c, c.eax);  // 00306F24 push eax
    c.eax = uint32_t(R16(c.esp + 0x30u));  // 00306F25 movzx eax, word ptr [esp+0x30]
    Push(c, c.edi);  // 00306F2A push edi
    CallAt(c, 0x002CF090, 0x00306F30);  // 00306F2B call 0x002CF090
    c.ecx = R32(c.esp + 0x3Cu);  // 00306F30 mov ecx, [esp+0x3C]
    c.eax = uint32_t(R16(c.esp + 0x38u));  // 00306F34 movzx eax, word ptr [esp+0x38]
    Push(c, 0x0u);  // 00306F39 push 0x00
    Push(c, 0x0u);  // 00306F3B push 0x00
    Push(c, 0x0u);  // 00306F3D push 0x00
    Push(c, c.ebx);  // 00306F3F push ebx
    Push(c, c.ebp);  // 00306F40 push ebp
    Push(c, c.ecx);  // 00306F41 push ecx
    Push(c, c.edi);  // 00306F42 push edi
    CallAt(c, 0x002CF090, 0x00306F48);  // 00306F43 call 0x002CF090
    c.esp = c.esp + 0x38u;  // 00306F48 add esp, 0x38
    c.edi = Pop(c);  // 00306F4B pop edi
    c.ebp = Pop(c);  // 00306F4C pop ebp
    c.ecx = c.esi;  // 00306F4D mov ecx, esi
    c.esi = Pop(c);  // 00306F4F pop esi
    c.eax = 0u;  // 00306F50 xor eax, eax
    c.ebx = Pop(c);  // 00306F52 pop ebx
    return Jump(c, 0x0020D430);  // 00306F53 jmp 0x0020D430
}

// Scr_RadiusDamage (00306F60): an origin, a range, two damages and an entity handle: 0x268e60 (means 0x17) with the entity as inflictor and attacker, 0x98600c set from 0x986010 meanwhile
void Scr_RadiusDamage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00306F60 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00306F64 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00306F66 and eax, 0xFFF
    c.edx = 0u;  // 00306F6B xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00306F8B;  // 00306F72 jnl 0x00306F8B
    Push(c, c.esi);  // 00306F74 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 00306F75 mov esi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00306F7C shr ecx, 0x0C
    ua = c.ecx; ub = c.esi;
    c.esi = Pop(c);  // 00306F81 pop esi
    if (ua != ub) goto loc_00306F8B;  // 00306F82 jnz 0x00306F8B
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 00306F84 mov edx, [eax*8+0x97A968]
loc_00306F8B:
    c.eax = R32(0x986010u);  // 00306F8B mov eax, [0x00986010]
    c.ecx = R32(c.esp + 0xCu);  // 00306F90 mov ecx, [esp+0x0C]
    Push(c, 0x17u);  // 00306F94 push 0x17
    Push(c, 0x0u);  // 00306F96 push 0x00
    Push(c, c.ecx);  // 00306F98 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00306F99 mov ecx, [esp+0x1C]
    W32(0x98600Cu, c.eax);  // 00306F9D mov [0x0098600C], eax
    c.eax = R32(c.esp + 0x20u);  // 00306FA2 mov eax, [esp+0x20]
    Push(c, c.eax);  // 00306FA6 push eax
    Push(c, c.ecx);  // 00306FA7 push ecx
    Push(c, c.edx);  // 00306FA8 push edx
    Push(c, c.edx);  // 00306FA9 push edx
    c.edx = R32(c.esp + 0x24u);  // 00306FAA mov edx, [esp+0x24]
    Push(c, c.edx);  // 00306FAE push edx
    CallAt(c, 0x00268E60, 0x00306FB4);  // 00306FAF call 0x00268E60
    c.esp = c.esp + 0x20u;  // 00306FB4 add esp, 0x20
    W32(0x98600Cu, 0x0u);  // 00306FB7 mov dword ptr [0x0098600C], 0x00
    return Ret(c);  // 00306FC1 ret
}

// Scr_ActorCanUseTurret (00307250): two entity handles: al whether the actor can use the turret (Actor_CanUseTurret)
void Scr_ActorCanUseTurret(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00307250 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00307254 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00307256 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00307285;  // 00307260 jnl 0x00307285
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00307262 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00307269 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00307285;  // 0030726E jnz 0x00307285
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00307270 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00307285;  // 00307279 jz 0x00307285
    c.ecx = R32(c.eax + 0x240u);  // 0030727B mov ecx, [eax+0x240]
    if (c.ecx != 0) goto loc_00307288;  // 00307283 jnz 0x00307288
loc_00307285:
    SetLow8(c.eax, 0u);  // 00307285 xor al, al
    return Ret(c);  // 00307287 ret
loc_00307288:
    c.edx = R32(c.esp + 0x8u);  // 00307288 mov edx, [esp+0x08]
    c.eax = c.edx;  // 0030728C mov eax, edx
    c.eax = c.eax & 0xFFFu;  // 0030728E and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.edi);  // 00307298 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_003072B4;  // 00307299 jnl 0x003072B4
    c.edi = R32(c.eax * 8 + 0x97A96Cu);  // 0030729B mov edi, [eax*8+0x97A96C]
    c.edx = c.edx >> 12u;  // 003072A2 shr edx, 0x0C
    if (c.edx != c.edi) goto loc_003072B4;  // 003072A7 jnz 0x003072B4
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 003072A9 mov eax, [eax*8+0x97A968]
    if (c.eax != 0) goto loc_003072B8;  // 003072B2 jnz 0x003072B8
loc_003072B4:
    SetLow8(c.eax, 0u);  // 003072B4 xor al, al
    c.edi = Pop(c);  // 003072B6 pop edi
    return Ret(c);  // 003072B7 ret
loc_003072B8:
    c.edi = c.eax;  // 003072B8 mov edi, eax
    CallAt(c, 0x0026C4D0, 0x003072BF);  // 003072BA call 0x0026C4D0
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 003072C1 setnz al
    c.edi = Pop(c);  // 003072C4 pop edi
    return Ret(c);  // 003072C5 ret
}

// Actor_TraceFromMuzzleNoOffset (003072D0): an entity handle and a value: Actor_TraceFromMuzzle with a zero offset
void Actor_TraceFromMuzzleNoOffset(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 003072D0 sub esp, 0x0C
    c.ecx = R32(c.esp + 0x14u);  // 003072D3 mov ecx, [esp+0x14]
    c.xmm[0] = X86Xmm{};  // 003072D7 xorps xmm0, xmm0
    c.edx = R32(c.esp + 0x10u);  // 003072DA mov edx, [esp+0x10]
    c.eax = c.esp;  // 003072DE lea eax, [esp]
    Push(c, c.eax);  // 003072E1 push eax
    Push(c, c.ecx);  // 003072E2 push ecx
    Push(c, c.edx);  // 003072E3 push edx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 003072E4 movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 003072EA movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 003072F0 movss [esp+0x14], xmm0
    CallAt(c, 0x00306DB0, 0x003072FB);  // 003072F6 call 0x00306DB0
    c.esp = c.esp + 0x18u;  // 003072FB add esp, 0x18
    return Ret(c);  // 003072FE ret
}

// Scr_ActorMelee (00307300): an entity handle: Actor_MeleeAttack, 0x95f704 the actor's entity meanwhile
void Scr_ActorMelee(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00307300 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00307304 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00307306 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0030734C;  // 00307310 jnl 0x0030734C
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00307312 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00307319 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0030734C;  // 0030731E jnz 0x0030734C
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00307320 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0030734C;  // 00307329 jz 0x0030734C
    c.eax = R32(c.eax + 0x240u);  // 0030732B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0030734C;  // 00307333 jz 0x0030734C
    c.ecx = R32(c.eax);  // 00307335 mov ecx, [eax]
    W32(0x95F704u, c.ecx);  // 00307337 mov [0x0095F704], ecx
    CallAt(c, 0x0020FD20, 0x00307342);  // 0030733D call 0x0020FD20
    W32(0x95F704u, 0x0u);  // 00307342 mov dword ptr [0x0095F704], 0x00
loc_0030734C:
    return Ret(c);  // 0030734C ret
}

// Actor_ThrowGrenadeAt (00307350): an entity handle, a target point and a fuse time: a throw found by 0x20fb40, 0x20fc20 (twice) or 0x20f860 from the actor's facing frame, then the grenade fired (G_FireGrenade 0x25e6e0)
void Actor_ThrowGrenadeAt(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00307350 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00307354 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00307356 and eax, 0xFFF
    c.esp = c.esp - 0x18u;  // 0030735B sub esp, 0x18
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00307454;  // 00307363 jnl 0x00307454
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00307369 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00307370 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00307454;  // 00307375 jnz 0x00307454
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0030737B mov eax, [eax*8+0x97A968]
    ua = c.eax;
    W32(c.esp + 0x1Cu, c.eax);  // 00307384 mov [esp+0x1C], eax
    if (ua == 0) goto loc_00307454;  // 00307388 jz 0x00307454
    Push(c, c.ebp);  // 0030738E push ebp
    c.ebp = R32(c.eax + 0x240u);  // 0030738F mov ebp, [eax+0x240]
    if (c.ebp == 0) goto loc_00307453;  // 00307397 jz 0x00307453
    c.xmm[0] = X86Xmm{};  // 0030739D xorps xmm0, xmm0
    Push(c, c.ebx);  // 003073A0 push ebx
    Push(c, c.esi);  // 003073A1 push esi
    c.esi = R32(c.esp + 0x2Cu);  // 003073A2 mov esi, [esp+0x2C]
    Push(c, c.edi);  // 003073A6 push edi
    c.edi = R32(c.esp + 0x34u);  // 003073A7 mov edi, [esp+0x34]
    c.eax = c.esp + 0x10u;  // 003073AB lea eax, [esp+0x10]
    Push(c, c.eax);  // 003073AF push eax
    Push(c, c.esi);  // 003073B0 push esi
    c.ebx = c.esp + 0x24u;  // 003073B1 lea ebx, [esp+0x24]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 003073B5 movss [esp+0x2C], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 003073BB movss [esp+0x28], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 003073C1 movss [esp+0x24], xmm0
    CallAt(c, 0x001FF110, 0x003073CC);  // 003073C7 call 0x001FF110
    c.ebx = c.esi;  // 003073CC mov ebx, esi
    Push(c, c.ebp);  // 003073CE push ebp
    c.ecx = c.esp + 0x20u;  // 003073CF lea ecx, [esp+0x20]
    c.edx = c.esp + 0x14u;  // 003073D3 lea edx, [esp+0x14]
    c.eax = c.ebx;  // 003073D7 mov eax, ebx
    CallAt(c, 0x0020FB40, 0x003073DE);  // 003073D9 call 0x0020FB40
    if (c.eax != 0) goto loc_00307426;  // 003073E0 jnz 0x00307426
    Push(c, c.ebp);  // 003073E2 push ebp
    c.edx = c.esp + 0x20u;  // 003073E3 lea edx, [esp+0x20]
    c.esi = 0u;  // 003073E7 xor esi, esi
    c.ecx = c.esp + 0x14u;  // 003073E9 lea ecx, [esp+0x14]
    c.eax = c.ebx;  // 003073ED mov eax, ebx
    CallAt(c, 0x0020FC20, 0x003073F4);  // 003073EF call 0x0020FC20
    if (c.eax != 0) goto loc_00307426;  // 003073F6 jnz 0x00307426
    Push(c, c.ebp);  // 003073F8 push ebp
    c.edx = c.esp + 0x20u;  // 003073F9 lea edx, [esp+0x20]
    c.esi = 0x1u;  // 003073FD mov esi, 0x01
    c.ecx = c.esp + 0x14u;  // 00307402 lea ecx, [esp+0x14]
    c.eax = c.ebx;  // 00307406 mov eax, ebx
    CallAt(c, 0x0020FC20, 0x0030740D);  // 00307408 call 0x0020FC20
    if (c.eax != 0) goto loc_00307426;  // 0030740F jnz 0x00307426
    c.ecx = c.esp + 0x1Cu;  // 00307411 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00307415 push ecx
    Push(c, c.ebp);  // 00307416 push ebp
    c.edi = c.esp + 0x18u;  // 00307417 lea edi, [esp+0x18]
    c.esi = c.ebx;  // 0030741B mov esi, ebx
    CallAt(c, 0x0020F860, 0x00307422);  // 0030741D call 0x0020F860
    if (c.eax == 0) goto loc_00307450;  // 00307424 jz 0x00307450
loc_00307426:
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 00307426 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 0030742C mulss xmm0, [0x0083EB9C]
    c.eax = R32(c.ebp + 0x131Cu);  // 00307434 mov eax, [ebp+0x131C]
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0030743A cvttss2si edx, xmm0
    Push(c, c.edx);  // 0030743E push edx
    c.edx = R32(c.esp + 0x30u);  // 0030743F mov edx, [esp+0x30]
    Push(c, c.ebx);  // 00307443 push ebx
    c.ecx = c.esp + 0x24u;  // 00307444 lea ecx, [esp+0x24]
    CallAt(c, 0x0025E6E0, 0x0030744D);  // 00307448 call 0x0025E6E0
    c.esp = c.esp + 0x8u;  // 0030744D add esp, 0x08
loc_00307450:
    c.edi = Pop(c);  // 00307450 pop edi
    c.esi = Pop(c);  // 00307451 pop esi
    c.ebx = Pop(c);  // 00307452 pop ebx
loc_00307453:
    c.ebp = Pop(c);  // 00307453 pop ebp
loc_00307454:
    c.esp = c.esp + 0x18u;  // 00307454 add esp, 0x18
    return Ret(c);  // 00307457 ret
}

// G_FindEntsByField280 (00307590): a value: G_FindEntsByField on field +0x280 (the caller's edi as out) around a scratch entity (G_InitGentity, G_FreeEntityContents); eax its result
void G_FindEntsByField280(X86Context& c) {
    Push(c, c.ebp);  // 00307590 push ebp
    c.ebp = c.esp;  // 00307591 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00307593 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x46Cu;  // 00307596 sub esp, 0x46C
    Push(c, c.esi);  // 0030759C push esi
    Push(c, 0xFFFFFFFFu);  // 0030759D push 0xFFFFFFFF
    c.eax = c.esp + 0x14u;  // 0030759F lea eax, [esp+0x14]
    CallAt(c, 0x002D6BA0, 0x003075A8);  // 003075A3 call 0x002D6BA0
    c.eax = R32(c.ebp + 0x8u);  // 003075A8 mov eax, [ebp+0x08]
    Push(c, c.eax);  // 003075AB push eax
    Push(c, 0x280u);  // 003075AC push 0x280
    CallAt(c, 0x002F5CB0, 0x003075B6);  // 003075B1 call 0x002F5CB0
    c.esp = c.esp + 0x8u;  // 003075B6 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 003075B9 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 003075BD mov esi, eax
    CallAt(c, 0x002EDA30, 0x003075C4);  // 003075BF call 0x002EDA30
    c.eax = c.esi;  // 003075C4 mov eax, esi
    c.esi = Pop(c);  // 003075C6 pop esi
    c.esp = c.ebp;  // 003075C7 mov esp, ebp
    c.ebp = Pop(c);  // 003075C9 pop ebp
    return Ret(c);  // 003075CA ret
}

// G_FindEntsByTargetname (00307610): the same on field +0x268 (the targetname's hash)
void G_FindEntsByTargetname(X86Context& c) {
    Push(c, c.ebp);  // 00307610 push ebp
    c.ebp = c.esp;  // 00307611 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00307613 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x46Cu;  // 00307616 sub esp, 0x46C
    Push(c, c.esi);  // 0030761C push esi
    Push(c, 0xFFFFFFFFu);  // 0030761D push 0xFFFFFFFF
    c.eax = c.esp + 0x14u;  // 0030761F lea eax, [esp+0x14]
    CallAt(c, 0x002D6BA0, 0x00307628);  // 00307623 call 0x002D6BA0
    c.eax = R32(c.ebp + 0x8u);  // 00307628 mov eax, [ebp+0x08]
    Push(c, c.eax);  // 0030762B push eax
    Push(c, 0x268u);  // 0030762C push 0x268
    CallAt(c, 0x002F5CB0, 0x00307636);  // 00307631 call 0x002F5CB0
    c.esp = c.esp + 0x8u;  // 00307636 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00307639 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0030763D mov esi, eax
    CallAt(c, 0x002EDA30, 0x00307644);  // 0030763F call 0x002EDA30
    c.eax = c.esi;  // 00307644 mov eax, esi
    c.esi = Pop(c);  // 00307646 pop esi
    c.esp = c.ebp;  // 00307647 mov esp, ebp
    c.ebp = Pop(c);  // 00307649 pop ebp
    return Ret(c);  // 0030764A ret
}

// G_FindEntsByField270 (00307650): the same on field +0x270
void G_FindEntsByField270(X86Context& c) {
    Push(c, c.ebp);  // 00307650 push ebp
    c.ebp = c.esp;  // 00307651 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00307653 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x46Cu;  // 00307656 sub esp, 0x46C
    Push(c, c.esi);  // 0030765C push esi
    Push(c, 0xFFFFFFFFu);  // 0030765D push 0xFFFFFFFF
    c.eax = c.esp + 0x14u;  // 0030765F lea eax, [esp+0x14]
    CallAt(c, 0x002D6BA0, 0x00307668);  // 00307663 call 0x002D6BA0
    c.eax = R32(c.ebp + 0x8u);  // 00307668 mov eax, [ebp+0x08]
    Push(c, c.eax);  // 0030766B push eax
    Push(c, 0x270u);  // 0030766C push 0x270
    CallAt(c, 0x002F5CB0, 0x00307676);  // 00307671 call 0x002F5CB0
    c.esp = c.esp + 0x8u;  // 00307676 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00307679 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0030767D mov esi, eax
    CallAt(c, 0x002EDA30, 0x00307684);  // 0030767F call 0x002EDA30
    c.eax = c.esi;  // 00307684 mov eax, esi
    c.esi = Pop(c);  // 00307686 pop esi
    c.esp = c.ebp;  // 00307687 mov esp, ebp
    c.ebp = Pop(c);  // 00307689 pop ebp
    return Ret(c);  // 0030768A ret
}

// Scr_ActorUseTurret (00307690): two entity handles: the turret set as the actor's (+0x136c) when Actor_CanUseTurret, cleared otherwise; al whether it was
void Scr_ActorUseTurret(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00307690 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00307694 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00307696 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 003076A0 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_003076C6;  // 003076A1 jnl 0x003076C6
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 003076A3 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 003076AA shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_003076C6;  // 003076AF jnz 0x003076C6
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 003076B1 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_003076C6;  // 003076BA jz 0x003076C6
    c.esi = R32(c.eax + 0x240u);  // 003076BC mov esi, [eax+0x240]
    if (c.esi != 0) goto loc_003076CA;  // 003076C4 jnz 0x003076CA
loc_003076C6:
    SetLow8(c.eax, 0u);  // 003076C6 xor al, al
    c.esi = Pop(c);  // 003076C8 pop esi
    return Ret(c);  // 003076C9 ret
loc_003076CA:
    c.ecx = R32(c.esp + 0xCu);  // 003076CA mov ecx, [esp+0x0C]
    c.eax = c.ecx;  // 003076CE mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 003076D0 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.edi);  // 003076DA push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00307707;  // 003076DB jnl 0x00307707
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 003076DD mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 003076E4 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00307707;  // 003076E9 jnz 0x00307707
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 003076EB mov edi, [eax*8+0x97A968]
    if (c.edi == 0) goto loc_00307707;  // 003076F4 jz 0x00307707
    c.ecx = c.esi;  // 003076F6 mov ecx, esi
    CallAt(c, 0x0026C4D0, 0x003076FD);  // 003076F8 call 0x0026C4D0
    if (c.eax != 0) goto loc_0030770C;  // 003076FF jnz 0x0030770C
    W32(c.esi + 0x136Cu, c.eax);  // 00307701 mov [esi+0x136C], eax
loc_00307707:
    c.edi = Pop(c);  // 00307707 pop edi
    SetLow8(c.eax, 0u);  // 00307708 xor al, al
    c.esi = Pop(c);  // 0030770A pop esi
    return Ret(c);  // 0030770B ret
loc_0030770C:
    W32(c.esi + 0x136Cu, c.edi);  // 0030770C mov [esi+0x136C], edi
    c.edi = Pop(c);  // 00307712 pop edi
    SetLow8(c.eax, 0x1u);  // 00307713 mov al, 0x01
    c.esi = Pop(c);  // 00307715 pop esi
    return Ret(c);  // 00307716 ret
}

// Actor_ThrowGrenadeAtDefault (00307CA0): an entity handle and a target point: Actor_ThrowGrenadeAt with a 5 second fuse
void Actor_ThrowGrenadeAtDefault(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 00307CA0 mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x8u);  // 00307CA4 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 00307CA8 mov edx, [esp+0x04]
    Push(c, 0x40A00000u);  // 00307CAC push 0x40A00000
    Push(c, c.eax);  // 00307CB1 push eax
    Push(c, c.ecx);  // 00307CB2 push ecx
    Push(c, c.edx);  // 00307CB3 push edx
    CallAt(c, 0x00307350, 0x00307CB9);  // 00307CB4 call 0x00307350
    c.esp = c.esp + 0x10u;  // 00307CB9 add esp, 0x10
    return Ret(c);  // 00307CBC ret
}

// Ent_PlayAnimNotifyNoFlag (00307CC0): seven arguments passed on to GScr_EntityPlayAnimNotify with a zero eighth
void Ent_PlayAnimNotifyNoFlag(X86Context& c) {
    c.eax = R32(c.esp + 0x1Cu);  // 00307CC0 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x18u);  // 00307CC4 mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x14u);  // 00307CC8 mov edx, [esp+0x14]
    Push(c, 0x0u);  // 00307CCC push 0x00
    Push(c, c.eax);  // 00307CCE push eax
    c.eax = R32(c.esp + 0x18u);  // 00307CCF mov eax, [esp+0x18]
    Push(c, c.ecx);  // 00307CD3 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 00307CD4 mov ecx, [esp+0x18]
    Push(c, c.edx);  // 00307CD8 push edx
    c.edx = R32(c.esp + 0x18u);  // 00307CD9 mov edx, [esp+0x18]
    Push(c, c.eax);  // 00307CDD push eax
    c.eax = R32(c.esp + 0x18u);  // 00307CDE mov eax, [esp+0x18]
    Push(c, c.ecx);  // 00307CE2 push ecx
    Push(c, c.edx);  // 00307CE3 push edx
    Push(c, c.eax);  // 00307CE4 push eax
    CallAt(c, 0x00307460, 0x00307CEA);  // 00307CE5 call 0x00307460
    c.esp = c.esp + 0x20u;  // 00307CEA add esp, 0x20
    return Ret(c);  // 00307CED ret
}

// Actor_GetVisibilityOf (00307ED0): two entity handles and a time: st0 the actor's visibility of the other (Actor_UpdateVisibilityIfStale for a sentient, 0x210d10 otherwise), 0 for bad handles
void Actor_GetVisibilityOf(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00307ED0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00307ED4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00307ED6 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 00307EE0 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00307F06;  // 00307EE1 jnl 0x00307F06
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00307EE3 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00307EEA shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00307F06;  // 00307EEF jnz 0x00307F06
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00307EF1 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00307F06;  // 00307EFA jz 0x00307F06
    c.esi = R32(c.eax + 0x240u);  // 00307EFC mov esi, [eax+0x240]
    if (c.esi != 0) goto loc_00307F0E;  // 00307F04 jnz 0x00307F0E
loc_00307F06:
    x87_push(c, double(F(0x83EAFCu)));  // 00307F06 fld [0x0083EAFC]
    c.esi = Pop(c);  // 00307F0C pop esi
    return Ret(c);  // 00307F0D ret
loc_00307F0E:
    c.ecx = R32(c.esp + 0xCu);  // 00307F0E mov ecx, [esp+0x0C]
    c.eax = c.ecx;  // 00307F12 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00307F14 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.ebx);  // 00307F1E push ebx
    if (int32_t(ua) >= int32_t(ub)) goto loc_00307F3A;  // 00307F1F jnl 0x00307F3A
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00307F21 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00307F28 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00307F3A;  // 00307F2D jnz 0x00307F3A
    c.ebx = R32(c.eax * 8 + 0x97A968u);  // 00307F2F mov ebx, [eax*8+0x97A968]
    if (c.ebx != 0) goto loc_00307F43;  // 00307F38 jnz 0x00307F43
loc_00307F3A:
    x87_push(c, double(F(0x83EAFCu)));  // 00307F3A fld [0x0083EAFC]
    c.ebx = Pop(c);  // 00307F40 pop ebx
    c.esi = Pop(c);  // 00307F41 pop esi
    return Ret(c);  // 00307F42 ret
loc_00307F43:
    c.eax = R32(c.ebx + 0x244u);  // 00307F43 mov eax, [ebx+0x244]
    if (c.eax != 0) {  // 00307F4B jz 0x00307F72
        LoadSS(c, 0, R32(c.esp + 0x14u));  // 00307F4D movss xmm0, dword ptr [esp+0x14]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 00307F53 mulss xmm0, [0x0083EB9C]
        c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00307F5B cvttss2si ecx, xmm0
        Push(c, c.ecx);  // 00307F5F push ecx
        CallAt(c, 0x00212190, 0x00307F65);  // 00307F60 call 0x00212190
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00307F65 movss [esp+0x0C], xmm0
        x87_push(c, double(F(c.esp + 0xCu)));  // 00307F6B fld [esp+0x0C]
        c.ebx = Pop(c);  // 00307F6F pop ebx
        c.esi = Pop(c);  // 00307F70 pop esi
        return Ret(c);  // 00307F71 ret
    }
    c.edx = R32(c.esi + 0x82Cu);  // 00307F72 mov edx, [esi+0x82C]
    c.eax = R32(c.esi + 0x828u);  // 00307F78 mov eax, [esi+0x828]
    Push(c, c.edx);  // 00307F7E push edx
    Push(c, c.eax);  // 00307F7F push eax
    c.eax = c.esi;  // 00307F80 mov eax, esi
    CallAt(c, 0x00210D10, 0x00307F87);  // 00307F82 call 0x00210D10
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00307F87 movss [esp+0x0C], xmm0
    x87_push(c, double(F(c.esp + 0xCu)));  // 00307F8D fld [esp+0x0C]
    c.ebx = Pop(c);  // 00307F91 pop ebx
    c.esi = Pop(c);  // 00307F92 pop esi
    return Ret(c);  // 00307F93 ret
}

// Actor_GetEnemyVisibility (00308010): an entity handle: st0 the visibility of the actor's enemy (Actor_UpdateVisibilityIfStale with the age +0x830), 0 for none
void Actor_GetEnemyVisibility(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00308010 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00308014 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00308016 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 00308020 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00308046;  // 00308021 jnl 0x00308046
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00308023 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0030802A shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00308046;  // 0030802F jnz 0x00308046
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00308031 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00308046;  // 0030803A jz 0x00308046
    c.esi = R32(c.eax + 0x240u);  // 0030803C mov esi, [eax+0x240]
    if (c.esi != 0) goto loc_0030804E;  // 00308044 jnz 0x0030804E
loc_00308046:
    x87_push(c, double(F(0x83EAFCu)));  // 00308046 fld [0x0083EAFC]
    c.esi = Pop(c);  // 0030804C pop esi
    return Ret(c);  // 0030804D ret
loc_0030804E:
    c.eax = R32(c.esi + 0x4u);  // 0030804E mov eax, [esi+0x04]
    c.eax = R32(c.eax + 0x3Cu);  // 00308051 mov eax, [eax+0x3C]
    if (c.eax == 0) goto loc_00308046;  // 00308056 jz 0x00308046
    c.ecx = R32(c.esi + 0x830u);  // 00308058 mov ecx, [esi+0x830]
    Push(c, c.ecx);  // 0030805E push ecx
    CallAt(c, 0x00212190, 0x00308064);  // 0030805F call 0x00212190
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00308064 movss [esp+0x08], xmm0
    x87_push(c, double(F(c.esp + 0x8u)));  // 0030806A fld [esp+0x08]
    c.esi = Pop(c);  // 0030806E pop esi
    return Ret(c);  // 0030806F ret
}

// Actor_GetEnemyVisibilityAge (00308070): an entity handle and a time: the same with the time in ms as the age
void Actor_GetEnemyVisibilityAge(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00308070 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00308074 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00308076 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 00308080 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_003080A6;  // 00308081 jnl 0x003080A6
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00308083 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0030808A shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_003080A6;  // 0030808F jnz 0x003080A6
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00308091 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_003080A6;  // 0030809A jz 0x003080A6
    c.esi = R32(c.eax + 0x240u);  // 0030809C mov esi, [eax+0x240]
    if (c.esi != 0) goto loc_003080AE;  // 003080A4 jnz 0x003080AE
loc_003080A6:
    x87_push(c, double(F(0x83EAFCu)));  // 003080A6 fld [0x0083EAFC]
    c.esi = Pop(c);  // 003080AC pop esi
    return Ret(c);  // 003080AD ret
loc_003080AE:
    c.eax = R32(c.esi + 0x4u);  // 003080AE mov eax, [esi+0x04]
    c.eax = R32(c.eax + 0x3Cu);  // 003080B1 mov eax, [eax+0x3C]
    if (c.eax == 0) goto loc_003080A6;  // 003080B6 jz 0x003080A6
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 003080B8 movss xmm0, dword ptr [esp+0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 003080BE mulss xmm0, [0x0083EB9C]
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 003080C6 cvttss2si ecx, xmm0
    Push(c, c.ecx);  // 003080CA push ecx
    CallAt(c, 0x00212190, 0x003080D0);  // 003080CB call 0x00212190
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 003080D0 movss [esp+0x08], xmm0
    x87_push(c, double(F(c.esp + 0x8u)));  // 003080D6 fld [esp+0x08]
    c.esi = Pop(c);  // 003080DA pop esi
    return Ret(c);  // 003080DB ret
}

// Actor_GetVisibilityOfDefault (003080E0): two entity handles: Actor_GetVisibilityOf with the actor's age (+0x830 times 0.001)
void Actor_GetVisibilityOfDefault(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 003080E0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 003080E4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 003080E6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00308119;  // 003080F0 jnl 0x00308119
    Push(c, c.esi);  // 003080F2 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 003080F3 mov esi, [eax*8+0x97A96C]
    c.edx = c.ecx;  // 003080FA mov edx, ecx
    c.edx = c.edx >> 12u;  // 003080FC shr edx, 0x0C
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 00308101 pop esi
    if (ua != ub) goto loc_00308119;  // 00308102 jnz 0x00308119
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00308104 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00308119;  // 0030810D jz 0x00308119
    c.eax = R32(c.eax + 0x240u);  // 0030810F mov eax, [eax+0x240]
    if (c.eax != 0) goto loc_00308120;  // 00308117 jnz 0x00308120
loc_00308119:
    x87_push(c, double(F(0x83EAFCu)));  // 00308119 fld [0x0083EAFC]
    return Ret(c);  // 0030811F ret
loc_00308120:
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + 0x830u)));  // 00308120 cvtsi2ss xmm0, [eax+0x830]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);  // 00308128 mulss xmm0, [0x0083EB4C]
    c.eax = R32(c.esp + 0x8u);  // 00308130 mov eax, [esp+0x08]
    Push(c, c.ecx);  // 00308134 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00308135 movss [esp], xmm0
    Push(c, c.eax);  // 0030813A push eax
    Push(c, c.ecx);  // 0030813B push ecx
    CallAt(c, 0x00307ED0, 0x00308141);  // 0030813C call 0x00307ED0
    c.esp = c.esp + 0xCu;  // 00308141 add esp, 0x0C
    return Ret(c);  // 00308144 ret
}

// Scr_MagicBullet (00308720): a weapon name, a start and an end point: a bullet of the weapon fired between them (Weapon_FireBullet) and an event 0xa3 temp entity with the weapon index; a message formatted for an unknown weapon
void Scr_MagicBullet(X86Context& c) {
    double da = 0, db = 0;
    c.esp = c.esp - 0x4Cu;  // 00308720 sub esp, 0x4C
    Push(c, c.ebx);  // 00308723 push ebx
    Push(c, c.esi);  // 00308724 push esi
    Push(c, c.edi);  // 00308725 push edi
    c.edi = R32(c.esp + 0x5Cu);  // 00308726 mov edi, [esp+0x5C]
    c.eax = R32(c.edi);  // 0030872A mov eax, [edi]
    if (c.eax == 0) goto loc_0030874A;  // 0030872E jz 0x0030874A
    c.edx = c.eax + 0x6u;  // 00308730 lea edx, [eax+0x06]
    if (c.edx == 0) goto loc_0030874A;  // 00308735 jz 0x0030874A
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_0030874A;  // 0030873A jz 0x0030874A
    CallAt(c, 0x00292FE0, 0x00308741);  // 0030873C call 0x00292FE0
    c.esi = c.eax;  // 00308741 mov esi, eax
    CallAt(c, 0x002ACB00, 0x00308748);  // 00308743 call 0x002ACB00
    goto loc_0030874C;  // 00308748 jmp 0x0030874C
loc_0030874A:
    SetLow8(c.eax, 0u);  // 0030874A xor al, al
loc_0030874C:
    c.ebx = (c.eax & 0xFF);  // 0030874C movzx ebx, al
    if (c.ebx == 0) {  // 00308751 jnz 0x0030876A
        c.eax = R32(c.edi);  // 00308753 mov eax, [edi]
        Push(c, c.eax);  // 00308755 push eax
        Push(c, 0x832454u);  // 00308756 push 0x832454
        CallAt(c, 0x002A93D0, 0x00308760);  // 0030875B call 0x002A93D0
        c.esp = c.esp + 0x8u;  // 00308760 add esp, 0x08
        c.edi = Pop(c);  // 00308763 pop edi
        c.esi = Pop(c);  // 00308764 pop esi
        c.ebx = Pop(c);  // 00308765 pop ebx
        c.esp = c.esp + 0x4Cu;  // 00308766 add esp, 0x4C
        return Ret(c);  // 00308769 ret
    }
    c.esi = R32(c.esp + 0x60u);  // 0030876A mov esi, [esp+0x60]
    c.ecx = R32(0x95F4D8u);  // 0030876E mov ecx, [0x0095F4D8]
    c.edi = R32(c.ecx + c.ebx * 4);  // 00308774 mov edi, [ecx+ebx*4]
    c.eax = R32(c.esp + 0x64u);  // 00308777 mov eax, [esp+0x64]
    LoadSS(c, 0, R32(c.esi));  // 0030877B movss xmm0, dword ptr [esi]
    LoadSS(c, 2, R32(c.eax + 0x8u));  // 0030877F movss xmm2, dword ptr [eax+0x08]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esi + 0x8u);  // 00308784 subss xmm2, [esi+0x08]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 00308789 movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x4u);  // 0030878E subss xmm1, [esi+0x04]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00308793 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 00308799 movss xmm0, dword ptr [esi+0x04]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0030879E movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 003087A4 movss xmm0, dword ptr [esi+0x08]
    c.xmm[3] = c.xmm[2];  // 003087A9 movaps xmm3, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 003087AC mulss xmm3, xmm2
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 003087B0 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(c.eax));  // 003087B6 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi);  // 003087BA subss xmm0, [esi]
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 003087BE movss [esp+0x14], xmm2
    c.xmm[2] = c.xmm[1];  // 003087C4 movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 003087C7 mulss xmm2, xmm1
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 003087CB movss [esp+0x10], xmm1
    c.xmm[1] = c.xmm[0];  // 003087D1 movaps xmm1, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];  // 003087D4 addss xmm3, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 003087D8 mulss xmm1, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];  // 003087DC addss xmm3, xmm1
    W32(c.esp + 0x5Cu, c.xmm[3].u[0]);  // 003087E0 movss [esp+0x5C], xmm3
    x87_push(c, double(F(c.esp + 0x5Cu)));  // 003087E6 fld [esp+0x5C]
    W32(c.esp + 0x54u, c.edi);  // 003087EA mov [esp+0x54], edi
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 003087EE movss [esp+0x0C], xmm0
    CallAt(c, 0x0033ACF4, 0x003087F9);  // 003087F4 call 0x0033ACF4
    FstpF(c, c.esp + 0x5Cu);  // 003087F9 fstp [esp+0x5C]
    x87_push(c, double(F(c.esp + 0x5Cu)));  // 003087FD fld [esp+0x5C]
    FstpF(c, c.esp + 0x5Cu);  // 00308801 fstp [esp+0x5C]
    x87_push(c, double(F(0x83EAFCu)));  // 00308805 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0x5Cu)));  // 0030880B fld [esp+0x5C]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0030880F fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00308811 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 00308813 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00308817 jnp 0x00308841
        LoadSS(c, 0, R32(0x83EB20u));  // 00308819 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x5Cu);  // 00308821 divss xmm0, [esp+0x5C]
        c.xmm[1] = c.xmm[0];  // 00308827 movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0xCu);  // 0030882A mulss xmm1, [esp+0x0C]
        c.xmm[2] = c.xmm[0];  // 00308830 movaps xmm2, xmm0
        c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esp + 0x10u);  // 00308833 mulss xmm2, [esp+0x10]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x14u);  // 00308839 mulss xmm0, [esp+0x14]
        goto loc_00308853;  // 0030883F jmp 0x00308853
    }
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00308841 movss xmm0, dword ptr [esp+0x14]
    LoadSS(c, 2, R32(c.esp + 0x10u));  // 00308847 movss xmm2, dword ptr [esp+0x10]
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 0030884D movss xmm1, dword ptr [esp+0x0C]
loc_00308853:
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 00308853 movss [esp+0x18], xmm1
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 00308859 movss [esp+0x1C], xmm2
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0030885F movss [esp+0x20], xmm0
    c.eax = R32(c.edi + 0x94u);  // 00308865 mov eax, [edi+0x94]
    if (c.eax == 0) {  // 0030886D jnz 0x0030889F
        c.edx = R32(c.edi + 0x5B8u);  // 0030886F mov edx, [edi+0x5B8]
        c.eax = R32(0x95F534u);  // 00308875 mov eax, [0x0095F534]
        c.ecx = R32(c.eax + 0x8u);  // 0030887A mov ecx, [eax+0x08]
        Push(c, 0x0u);  // 0030887D push 0x00
        Push(c, 0x0u);  // 0030887F push 0x00
        Push(c, c.edx);  // 00308881 push edx
        Push(c, 0x0u);  // 00308882 push 0x00
        Push(c, c.ecx);  // 00308884 push ecx
        c.eax = c.esp + 0x2Cu;  // 00308885 lea eax, [esp+0x2C]
        CallAt(c, 0x002704C0, 0x0030888E);  // 00308889 call 0x002704C0
        Push(c, 0xA3u);  // 0030888E push 0xA3
        Push(c, c.esi);  // 00308893 push esi
        CallAt(c, 0x002DE2D0, 0x00308899);  // 00308894 call 0x002DE2D0
        c.esp = c.esp + 0x1Cu;  // 00308899 add esp, 0x1C
        W8(c.eax + 0x3u, uint8_t((c.ebx & 0xFF)));  // 0030889C mov byte ptr [eax+0x03], bl
    }
    c.edi = Pop(c);  // 0030889F pop edi
    c.esi = Pop(c);  // 003088A0 pop esi
    c.ebx = Pop(c);  // 003088A1 pop ebx
    c.esp = c.esp + 0x4Cu;  // 003088A2 add esp, 0x4C
    return Ret(c);  // 003088A5 ret
}

// Scr_ActorShoot (00308A30): an entity handle and a value: the actor fires (0x219390 with value, 0, 1), 0x95f704 the actor's entity meanwhile
void Scr_ActorShoot(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00308A30 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00308A34 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00308A36 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00308A89;  // 00308A40 jnl 0x00308A89
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00308A42 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00308A49 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00308A89;  // 00308A4E jnz 0x00308A89
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00308A50 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00308A89;  // 00308A59 jz 0x00308A89
    c.eax = R32(c.eax + 0x240u);  // 00308A5B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00308A89;  // 00308A63 jz 0x00308A89
    c.edx = R32(c.esp + 0x8u);  // 00308A65 mov edx, [esp+0x08]
    c.ecx = R32(c.eax);  // 00308A69 mov ecx, [eax]
    Push(c, 0x1u);  // 00308A6B push 0x01
    Push(c, 0x0u);  // 00308A6D push 0x00
    Push(c, c.edx);  // 00308A6F push edx
    Push(c, c.eax);  // 00308A70 push eax
    W32(0x95F704u, c.ecx);  // 00308A71 mov [0x0095F704], ecx
    CallAt(c, 0x00219390, 0x00308A7C);  // 00308A77 call 0x00219390
    c.esp = c.esp + 0x10u;  // 00308A7C add esp, 0x10
    W32(0x95F704u, 0x0u);  // 00308A7F mov dword ptr [0x0095F704], 0x00
loc_00308A89:
    return Ret(c);  // 00308A89 ret
}

// Scr_ActorShootAccuracy (00308A90): an entity handle and a value: the same with (1.0, value, 1)
void Scr_ActorShootAccuracy(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00308A90 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00308A94 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00308A96 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00308AEC;  // 00308AA0 jnl 0x00308AEC
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00308AA2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00308AA9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00308AEC;  // 00308AAE jnz 0x00308AEC
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00308AB0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00308AEC;  // 00308AB9 jz 0x00308AEC
    c.eax = R32(c.eax + 0x240u);  // 00308ABB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00308AEC;  // 00308AC3 jz 0x00308AEC
    c.edx = R32(c.esp + 0xCu);  // 00308AC5 mov edx, [esp+0x0C]
    c.ecx = R32(c.eax);  // 00308AC9 mov ecx, [eax]
    Push(c, 0x1u);  // 00308ACB push 0x01
    Push(c, c.edx);  // 00308ACD push edx
    Push(c, 0x3F800000u);  // 00308ACE push 0x3F800000
    Push(c, c.eax);  // 00308AD3 push eax
    W32(0x95F704u, c.ecx);  // 00308AD4 mov [0x0095F704], ecx
    CallAt(c, 0x00219390, 0x00308ADF);  // 00308ADA call 0x00219390
    c.esp = c.esp + 0x10u;  // 00308ADF add esp, 0x10
    W32(0x95F704u, 0x0u);  // 00308AE2 mov dword ptr [0x0095F704], 0x00
loc_00308AEC:
    return Ret(c);  // 00308AEC ret
}

// Ent_SetSightFlags (00308AF0): an entity handle and three bools: flags 0x10000000 and 0x8000000 of +0x2a4 set or cleared; with the third, the sentient's (+0x244) claimed node (+0x3c) released and an actor's +0x34 put off to 500 ms ahead
void Ent_SetSightFlags(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00308AF0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00308AF4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00308AF6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00308BAE;  // 00308B00 jnl 0x00308BAE
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00308B06 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00308B0D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00308BAE;  // 00308B12 jnz 0x00308BAE
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00308B18 mov eax, [eax*8+0x97A968]
    c.edx = 0u;  // 00308B1F xor edx, edx
    if (c.eax == c.edx) goto loc_00308BAE;  // 00308B23 jz 0x00308BAE
    ua = uint32_t(R8(c.esp + 0x8u)); ub = (c.edx & 0xFF);
    c.ecx = R32(c.eax + 0x2A4u);  // 00308B2D mov ecx, [eax+0x2A4]
    if (ua != ub) {  // 00308B33 jz 0x00308B3D
        c.ecx = c.ecx | 0x10000000u;  // 00308B35 or ecx, 0x10000000
        goto loc_00308B43;  // 00308B3B jmp 0x00308B43
    }
    c.ecx = c.ecx & 0xEFFFFFFFu;  // 00308B3D and ecx, 0xEFFFFFFF
loc_00308B43:
    W32(c.eax + 0x2A4u, c.ecx);  // 00308B43 mov [eax+0x2A4], ecx
    ua = uint32_t(R8(c.esp + 0xCu)); ub = (c.edx & 0xFF);
    c.ecx = R32(c.eax + 0x2A4u);  // 00308B4D mov ecx, [eax+0x2A4]
    if (ua != ub) {  // 00308B53 jz 0x00308B5D
        c.ecx = c.ecx | 0x8000000u;  // 00308B55 or ecx, 0x8000000
        goto loc_00308B63;  // 00308B5B jmp 0x00308B63
    }
    c.ecx = c.ecx & 0xF7FFFFFFu;  // 00308B5D and ecx, 0xF7FFFFFF
loc_00308B63:
    W32(c.eax + 0x2A4u, c.ecx);  // 00308B63 mov [eax+0x2A4], ecx
    if (uint32_t(R8(c.esp + 0x10u)) == (c.edx & 0xFF)) goto loc_00308BAE;  // 00308B6D jz 0x00308BAE
    c.eax = R32(c.eax + 0x244u);  // 00308B6F mov eax, [eax+0x244]
    c.ecx = R32(c.eax + 0x3Cu);  // 00308B75 mov ecx, [eax+0x3C]
    if (c.ecx == c.edx) goto loc_00308BAE;  // 00308B7A jz 0x00308BAE
    W16(c.ecx + 0x44u, uint16_t(uint32_t(R16(c.ecx + 0x44u)) - 1u));  // 00308B7C dec word ptr [ecx+0x44]
    ua = R32(c.eax + 0x4u); ub = 0x2u;
    W32(c.eax + 0x40u, c.edx);  // 00308B84 mov [eax+0x40], edx
    W32(c.eax + 0x3Cu, c.edx);  // 00308B87 mov [eax+0x3C], edx
    if (ua != ub) goto loc_00308BAE;  // 00308B8A jnz 0x00308BAE
    c.eax = R32(c.eax);  // 00308B8C mov eax, [eax]
    c.eax = R32(c.eax + 0x240u);  // 00308B8E mov eax, [eax+0x240]
    if (c.eax == c.edx) goto loc_00308BAE;  // 00308B96 jz 0x00308BAE
    c.ecx = R32(0x98540Cu);  // 00308B98 mov ecx, [0x0098540C]
    c.edx = R32(c.eax + 0x34u);  // 00308B9E mov edx, [eax+0x34]
    c.ecx = c.ecx + 0x1F4u;  // 00308BA1 add ecx, 0x1F4
    if (int32_t(c.edx) >= int32_t(c.ecx)) goto loc_00308BAE;  // 00308BA9 jnl 0x00308BAE
    W32(c.eax + 0x34u, c.ecx);  // 00308BAB mov [eax+0x34], ecx
loc_00308BAE:
    return Ret(c);  // 00308BAE ret
}

// Scr_TurretFire (00308BB0): two entity handles: Turret_FireForUserOrDriver (jumped to) for a turret (+0x24c), "is not a turret" formatted (va, jumped to) otherwise
void Scr_TurretFire(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00308BB0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00308BB4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00308BB6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00308C4E;  // 00308BC0 jnl 0x00308C4E
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00308BC6 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00308BCD shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00308C4E;  // 00308BD2 jnz 0x00308C4E
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00308BD4 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00308C4E;  // 00308BDD jz 0x00308C4E
    Push(c, c.esi);  // 00308BDF push esi
    c.esi = R32(c.esp + 0xCu);  // 00308BE0 mov esi, [esp+0x0C]
    c.edx = c.esi;  // 00308BE4 mov edx, esi
    c.edx = c.edx & 0xFFFu;  // 00308BE6 and edx, 0xFFF
    c.ecx = 0u;  // 00308BEC xor ecx, ecx
    if (int32_t(c.edx) >= int32_t(0x540u)) goto loc_00308C0D;  // 00308BF4 jnl 0x00308C0D
    Push(c, c.edi);  // 00308BF6 push edi
    c.edi = R32(c.edx * 8 + 0x97A96Cu);  // 00308BF7 mov edi, [edx*8+0x97A96C]
    c.esi = c.esi >> 12u;  // 00308BFE shr esi, 0x0C
    ua = c.esi; ub = c.edi;
    c.edi = Pop(c);  // 00308C03 pop edi
    if (ua != ub) goto loc_00308C0D;  // 00308C04 jnz 0x00308C0D
    c.ecx = R32(c.edx * 8 + 0x97A968u);  // 00308C06 mov ecx, [edx*8+0x97A968]
loc_00308C0D:
    c.edx = R32(c.eax + 0x24Cu);  // 00308C0D mov edx, [eax+0x24C]
    ua = c.edx;
    c.esi = Pop(c);  // 00308C15 pop esi
    if (ua == 0) {  // 00308C16 jnz 0x00308C49
        c.eax = R32(c.eax + 0x25Cu);  // 00308C18 mov eax, [eax+0x25C]
        if (c.eax != 0) {  // 00308C20 jz 0x00308C36
            c.eax = c.eax + 0x6u;  // 00308C22 add eax, 0x06
            W32(c.esp + 0x8u, c.eax);  // 00308C25 mov [esp+0x08], eax
            W32(c.esp + 0x4u, 0x832094u);  // 00308C29 mov dword ptr [esp+0x04], 0x832094
            return Jump(c, 0x002A93D0);  // 00308C31 jmp 0x002A93D0
        }
        c.eax = 0u;  // 00308C36 xor eax, eax
        W32(c.esp + 0x8u, c.eax);  // 00308C38 mov [esp+0x08], eax
        W32(c.esp + 0x4u, 0x832094u);  // 00308C3C mov dword ptr [esp+0x04], 0x832094
        return Jump(c, 0x002A93D0);  // 00308C44 jmp 0x002A93D0
    }
    return Jump(c, 0x00271B20);  // 00308C49 jmp 0x00271B20
loc_00308C4E:
    return Ret(c);  // 00308C4E ret
}

// Scr_ActorFindBetterCover (00308C50): an entity handle: Actor_Cover_FindBetterCover when the actor's +0x8 or +0xa4 is 1, 0x95f704 the actor's entity meanwhile; eax its result, 0 otherwise
void Scr_ActorFindBetterCover(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00308C50 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00308C54 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00308C56 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00308C99;  // 00308C60 jnl 0x00308C99
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00308C62 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00308C69 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00308C99;  // 00308C6E jnz 0x00308C99
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00308C70 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00308C99;  // 00308C79 jz 0x00308C99
    c.eax = R32(c.eax + 0x240u);  // 00308C7B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00308C99;  // 00308C83 jz 0x00308C99
    c.edx = R32(c.eax + 0x8u);  // 00308C85 mov edx, [eax+0x08]
    c.ecx = 0x1u;  // 00308C88 mov ecx, 0x01
    if (c.edx == c.ecx) goto loc_00308C9C;  // 00308C8F jz 0x00308C9C
    if (R32(c.eax + 0xA4u) == c.ecx) goto loc_00308C9C;  // 00308C97 jz 0x00308C9C
loc_00308C99:
    c.eax = 0u;  // 00308C99 xor eax, eax
    return Ret(c);  // 00308C9B ret
loc_00308C9C:
    c.ecx = R32(c.eax);  // 00308C9C mov ecx, [eax]
    W32(0x95F704u, c.ecx);  // 00308C9E mov [0x0095F704], ecx
    CallAt(c, 0x0021D590, 0x00308CA9);  // 00308CA4 call 0x0021D590
    W32(0x95F704u, 0x0u);  // 00308CA9 mov dword ptr [0x0095F704], 0x00
    return Ret(c);  // 00308CB3 ret
}

// Scr_StalingradSpawn (00308CC0): a spawner's entity handle, a name and a memory context: an actor spawned (0x21ceb0, forced) from an actor spawner not used this frame (+0x2f0 set); eax the new entity number, 0 with a message formatted for another entity
void Scr_StalingradSpawn(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00308CC0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00308CC4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00308CC6 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 00308CD0 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00308D94;  // 00308CD1 jnl 0x00308D94
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00308CD7 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00308CDE shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00308D94;  // 00308CE3 jnz 0x00308D94
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00308CE9 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_00308D94;  // 00308CF2 jz 0x00308D94
    Push(c, 0x0u);  // 00308CF8 push 0x00
    c.ecx = c.esp + 0xCu;  // 00308CFA lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D5D0, 0x00308D03);  // 00308CFE call 0x0011D5D0
    c.eax = R32(c.esp + 0xCu);  // 00308D03 mov eax, [esp+0x0C]
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x8u;  // 00308D0A lea ecx, [esp+0x08]
    if (ua != ub) {  // 00308D0E jz 0x00308D18
        Push(c, c.eax);  // 00308D10 push eax
        CallAt(c, 0x0011D600, 0x00308D16);  // 00308D11 call 0x0011D600
        goto loc_00308D1F;  // 00308D16 jmp 0x00308D1F
    }
    Push(c, 0x0u);  // 00308D18 push 0x00
    CallAt(c, 0x0011E0F0, 0x00308D1F);  // 00308D1A call 0x0011E0F0
loc_00308D1F:
    if (uint32_t(R8(c.esi)) == 0xCu) goto loc_00308D98;  // 00308D22 jz 0x00308D98
    c.eax = R32(c.esi + 0x264u);  // 00308D24 mov eax, [esi+0x264]
    if (c.eax == 0) goto loc_00308D46;  // 00308D2C jz 0x00308D46
    c.eax = c.eax + 0x6u;  // 00308D2E add eax, 0x06
    if (c.eax == 0) goto loc_00308D46;  // 00308D31 jz 0x00308D46
    c.eax = R32(c.esi + 0x264u);  // 00308D33 mov eax, [esi+0x264]
    if (c.eax != 0) {  // 00308D3B jz 0x00308D42
        c.ecx = c.eax + 0x6u;  // 00308D3D lea ecx, [eax+0x06]
        goto loc_00308D4B;  // 00308D40 jmp 0x00308D4B
    }
    c.ecx = 0u;  // 00308D42 xor ecx, ecx
    goto loc_00308D4B;  // 00308D44 jmp 0x00308D4B
loc_00308D46:
    c.ecx = 0x83223Cu;  // 00308D46 mov ecx, 0x83223C
loc_00308D4B:
    c.eax = R32(c.esi + 0x25Cu);  // 00308D4B mov eax, [esi+0x25C]
    if (c.eax != 0) {  // 00308D53 jz 0x00308D5A
        c.eax = c.eax + 0x6u;  // 00308D55 add eax, 0x06
        goto loc_00308D5C;  // 00308D58 jmp 0x00308D5C
    }
    c.eax = 0u;  // 00308D5A xor eax, eax
loc_00308D5C:
    x87_push(c, double(F(c.esi + 0x148u)));  // 00308D5C fld [esi+0x148]
    c.esp = c.esp - 0x18u;  // 00308D62 sub esp, 0x18
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 00308D65 fstp [esp+0x10]
    x87_push(c, double(F(c.esi + 0x144u)));  // 00308D69 fld [esi+0x144]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 00308D6F fstp [esp+0x08]
    x87_push(c, double(F(c.esi + 0x140u)));  // 00308D73 fld [esi+0x140]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 00308D79 fstp [esp]
    Push(c, c.eax);  // 00308D7C push eax
    Push(c, c.ecx);  // 00308D7D push ecx
    Push(c, 0x8321B8u);  // 00308D7E push 0x8321B8
    CallAt(c, 0x002A93D0, 0x00308D88);  // 00308D83 call 0x002A93D0
    c.esp = c.esp + 0x24u;  // 00308D88 add esp, 0x24
loc_00308D8B:
    c.ecx = c.esp + 0x8u;  // 00308D8B lea ecx, [esp+0x08]
    CallAt(c, 0x0011D640, 0x00308D94);  // 00308D8F call 0x0011D640
loc_00308D94:
    c.eax = 0u;  // 00308D94 xor eax, eax
    c.esi = Pop(c);  // 00308D96 pop esi
    return Ret(c);  // 00308D97 ret
loc_00308D98:
    c.eax = R32(c.esi + 0x2F0u);  // 00308D98 mov eax, [esi+0x2F0]
    if (int32_t(c.eax) >= int32_t(R32(0x98540Cu))) goto loc_00308D8B;  // 00308DA4 jnl 0x00308D8B
    c.eax = R32(c.esp + 0x10u);  // 00308DA6 mov eax, [esp+0x10]
    if (c.eax == 0) {  // 00308DAC jnz 0x00308DB3
        c.eax = c.eax | 0xFFFFFFFFu;  // 00308DAE or eax, 0xFFFFFFFF
        goto loc_00308DB6;  // 00308DB1 jmp 0x00308DB6
    }
    c.eax = R32(c.eax + 0x28u);  // 00308DB3 mov eax, [eax+0x28]
loc_00308DB6:
    Push(c, c.eax);  // 00308DB6 push eax
    Push(c, 0x1u);  // 00308DB7 push 0x01
    c.ecx = c.esp + 0x10u;  // 00308DB9 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00308DBD push ecx
    Push(c, c.esi);  // 00308DBE push esi
    CallAt(c, 0x0021CEB0, 0x00308DC4);  // 00308DBF call 0x0021CEB0
    c.esp = c.esp + 0x10u;  // 00308DC4 add esp, 0x10
    if (c.eax == 0) goto loc_00308D8B;  // 00308DC9 jz 0x00308D8B
    c.edx = R32(0x98540Cu);  // 00308DCB mov edx, [0x0098540C]
    W32(c.esi + 0x2F0u, c.edx);  // 00308DD1 mov [esi+0x2F0], edx
    c.esi = R32(c.eax + 0x224u);  // 00308DD7 mov esi, [eax+0x224]
    c.ecx = c.esp + 0x8u;  // 00308DDD lea ecx, [esp+0x08]
    CallAt(c, 0x0011D640, 0x00308DE6);  // 00308DE1 call 0x0011D640
    c.eax = c.esi;  // 00308DE6 mov eax, esi
    c.esi = Pop(c);  // 00308DE8 pop esi
    return Ret(c);  // 00308DE9 ret
}

// Scr_DoSpawn (00308DF0): the same, not forced
void Scr_DoSpawn(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00308DF0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00308DF4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00308DF6 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 00308E00 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00308EBB;  // 00308E01 jnl 0x00308EBB
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00308E07 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00308E0E shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00308EBB;  // 00308E13 jnz 0x00308EBB
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00308E19 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_00308EBB;  // 00308E22 jz 0x00308EBB
    Push(c, 0x0u);  // 00308E28 push 0x00
    c.ecx = c.esp + 0xCu;  // 00308E2A lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D5D0, 0x00308E33);  // 00308E2E call 0x0011D5D0
    c.eax = R32(c.esp + 0xCu);  // 00308E33 mov eax, [esp+0x0C]
    if (R32(c.eax) != 0x0u) {  // 00308E3A jz 0x00308E46
        Push(c, c.eax);  // 00308E3C push eax
        c.ecx = c.esp + 0xCu;  // 00308E3D lea ecx, [esp+0x0C]
        CallAt(c, 0x0011D600, 0x00308E46);  // 00308E41 call 0x0011D600
    }
    if (uint32_t(R8(c.esi)) == 0xCu) goto loc_00308EBF;  // 00308E49 jz 0x00308EBF
    c.eax = R32(c.esi + 0x264u);  // 00308E4B mov eax, [esi+0x264]
    if (c.eax == 0) goto loc_00308E6D;  // 00308E53 jz 0x00308E6D
    c.eax = c.eax + 0x6u;  // 00308E55 add eax, 0x06
    if (c.eax == 0) goto loc_00308E6D;  // 00308E58 jz 0x00308E6D
    c.eax = R32(c.esi + 0x264u);  // 00308E5A mov eax, [esi+0x264]
    if (c.eax != 0) {  // 00308E62 jz 0x00308E69
        c.ecx = c.eax + 0x6u;  // 00308E64 lea ecx, [eax+0x06]
        goto loc_00308E72;  // 00308E67 jmp 0x00308E72
    }
    c.ecx = 0u;  // 00308E69 xor ecx, ecx
    goto loc_00308E72;  // 00308E6B jmp 0x00308E72
loc_00308E6D:
    c.ecx = 0x83223Cu;  // 00308E6D mov ecx, 0x83223C
loc_00308E72:
    c.eax = R32(c.esi + 0x25Cu);  // 00308E72 mov eax, [esi+0x25C]
    if (c.eax != 0) {  // 00308E7A jz 0x00308E81
        c.eax = c.eax + 0x6u;  // 00308E7C add eax, 0x06
        goto loc_00308E83;  // 00308E7F jmp 0x00308E83
    }
    c.eax = 0u;  // 00308E81 xor eax, eax
loc_00308E83:
    x87_push(c, double(F(c.esi + 0x148u)));  // 00308E83 fld [esi+0x148]
    c.esp = c.esp - 0x18u;  // 00308E89 sub esp, 0x18
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 00308E8C fstp [esp+0x10]
    x87_push(c, double(F(c.esi + 0x144u)));  // 00308E90 fld [esi+0x144]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 00308E96 fstp [esp+0x08]
    x87_push(c, double(F(c.esi + 0x140u)));  // 00308E9A fld [esi+0x140]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 00308EA0 fstp [esp]
    Push(c, c.eax);  // 00308EA3 push eax
    Push(c, c.ecx);  // 00308EA4 push ecx
    Push(c, 0x8321B8u);  // 00308EA5 push 0x8321B8
    CallAt(c, 0x002A93D0, 0x00308EAF);  // 00308EAA call 0x002A93D0
    c.esp = c.esp + 0x24u;  // 00308EAF add esp, 0x24
loc_00308EB2:
    c.ecx = c.esp + 0x8u;  // 00308EB2 lea ecx, [esp+0x08]
    CallAt(c, 0x0011D640, 0x00308EBB);  // 00308EB6 call 0x0011D640
loc_00308EBB:
    c.eax = 0u;  // 00308EBB xor eax, eax
    c.esi = Pop(c);  // 00308EBD pop esi
    return Ret(c);  // 00308EBE ret
loc_00308EBF:
    c.eax = R32(c.esi + 0x2F0u);  // 00308EBF mov eax, [esi+0x2F0]
    if (int32_t(c.eax) >= int32_t(R32(0x98540Cu))) goto loc_00308EB2;  // 00308ECB jnl 0x00308EB2
    c.eax = R32(c.esp + 0x10u);  // 00308ECD mov eax, [esp+0x10]
    if (c.eax == 0) {  // 00308ED3 jnz 0x00308EDA
        c.eax = c.eax | 0xFFFFFFFFu;  // 00308ED5 or eax, 0xFFFFFFFF
        goto loc_00308EDD;  // 00308ED8 jmp 0x00308EDD
    }
    c.eax = R32(c.eax + 0x28u);  // 00308EDA mov eax, [eax+0x28]
loc_00308EDD:
    Push(c, c.eax);  // 00308EDD push eax
    Push(c, 0x0u);  // 00308EDE push 0x00
    c.ecx = c.esp + 0x10u;  // 00308EE0 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00308EE4 push ecx
    Push(c, c.esi);  // 00308EE5 push esi
    CallAt(c, 0x0021CEB0, 0x00308EEB);  // 00308EE6 call 0x0021CEB0
    c.esp = c.esp + 0x10u;  // 00308EEB add esp, 0x10
    if (c.eax == 0) goto loc_00308EB2;  // 00308EF0 jz 0x00308EB2
    c.edx = R32(0x98540Cu);  // 00308EF2 mov edx, [0x0098540C]
    W32(c.esi + 0x2F0u, c.edx);  // 00308EF8 mov [esi+0x2F0], edx
    c.esi = R32(c.eax + 0x224u);  // 00308EFE mov esi, [eax+0x224]
    c.ecx = c.esp + 0x8u;  // 00308F04 lea ecx, [esp+0x08]
    CallAt(c, 0x0011D640, 0x00308F0D);  // 00308F08 call 0x0011D640
    c.eax = c.esi;  // 00308F0D mov eax, esi
    c.esi = Pop(c);  // 00308F0F pop esi
    return Ret(c);  // 00308F10 ret
}

// Actor_RestartThink (00308F20): an entity handle: the actor's +0x278 from +0x280 (4 when 0), +0x284 set, moved (0x21dc80 by the frame time) and updated (0x21be30), its model's anims blended (AnimTree_BlendWeightsForModel)
void Actor_RestartThink(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00308F20 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00308F24 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00308F26 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00308FA7;  // 00308F30 jnl 0x00308FA7
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00308F32 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00308F39 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00308FA7;  // 00308F3E jnz 0x00308FA7
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00308F40 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00308FA7;  // 00308F49 jz 0x00308FA7
    Push(c, c.esi);  // 00308F4B push esi
    c.esi = R32(c.eax + 0x240u);  // 00308F4C mov esi, [eax+0x240]
    if (c.esi == 0) goto loc_00308FA6;  // 00308F54 jz 0x00308FA6
    c.eax = R32(c.esi + 0x280u);  // 00308F56 mov eax, [esi+0x280]
    if (c.eax != 0) {  // 00308F5E jz 0x00308F68
        W32(c.esi + 0x278u, c.eax);  // 00308F60 mov [esi+0x278], eax
        goto loc_00308F72;  // 00308F66 jmp 0x00308F72
    }
    W32(c.esi + 0x278u, 0x4u);  // 00308F68 mov dword ptr [esi+0x278], 0x04
loc_00308F72:
    Push(c, c.edi);  // 00308F72 push edi
    c.edi = R32(c.esi);  // 00308F73 mov edi, [esi]
    W8(c.esi + 0x284u, uint8_t(0x1u));  // 00308F75 mov byte ptr [esi+0x284], 0x01
    c.eax = R32(0x8DDA9Cu);  // 00308F7C mov eax, [0x008DDA9C]
    Push(c, c.eax);  // 00308F81 push eax
    Push(c, c.esi);  // 00308F82 push esi
    CallAt(c, 0x0021DC80, 0x00308F88);  // 00308F83 call 0x0021DC80
    Push(c, c.esi);  // 00308F88 push esi
    CallAt(c, 0x0021BE30, 0x00308F8E);  // 00308F89 call 0x0021BE30
    c.edi = R32(c.edi + 0x22Cu);  // 00308F8E mov edi, [edi+0x22C]
    if (c.edi != 0) {  // 00308F96 jz 0x00308FA5
        LoadSS(c, 0, R32(0x8DDAA0u));  // 00308F98 movss xmm0, dword ptr [0x008DDAA0]
        CallAt(c, 0x002CF530, 0x00308FA5);  // 00308FA0 call 0x002CF530
    }
    c.edi = Pop(c);  // 00308FA5 pop edi
loc_00308FA6:
    c.esi = Pop(c);  // 00308FA6 pop esi
loc_00308FA7:
    return Ret(c);  // 00308FA7 ret
}

// Scr_DoSpawnUnnamed (00308FF0): a spawner's entity handle and a memory context: Scr_DoSpawn with an empty name
void Scr_DoSpawnUnnamed(X86Context& c) {
    Push(c, c.ecx);  // 00308FF0 push ecx
    Push(c, c.esi);  // 00308FF1 push esi
    Push(c, 0x0u);  // 00308FF2 push 0x00
    c.ecx = c.esp + 0x8u;  // 00308FF4 lea ecx, [esp+0x08]
    CallAt(c, 0x0011D5D0, 0x00308FFD);  // 00308FF8 call 0x0011D5D0
    c.eax = R32(c.esp + 0x10u);  // 00308FFD mov eax, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 00309001 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 00309005 push eax
    c.ecx = c.esp + 0x8u;  // 00309006 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0030900A push ecx
    Push(c, c.edx);  // 0030900B push edx
    CallAt(c, 0x00308DF0, 0x00309011);  // 0030900C call 0x00308DF0
    c.esp = c.esp + 0xCu;  // 00309011 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 00309014 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00309018 mov esi, eax
    CallAt(c, 0x0011D640, 0x0030901F);  // 0030901A call 0x0011D640
    c.eax = c.esi;  // 0030901F mov eax, esi
    c.esi = Pop(c);  // 00309021 pop esi
    c.ecx = Pop(c);  // 00309022 pop ecx
    return Ret(c);  // 00309023 ret
}

// Mission_IndexInCampaign (0030BD30): edx a mission record: eax the mission's place (+0x130 by its campaign +0x22) within its campaign's chapter, by the game's fixed ranges; 0 for campaigns 3 to 5
void Mission_IndexInCampaign(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow16(c.ecx, uint32_t(R16(c.edx + 0x22u)));  // 0030BD30 mov cx, word ptr [edx+0x22]
    ua = (c.ecx & 0xFFFF); ub = 0x3u;
    c.eax = uint32_t(int32_t(int16_t((c.ecx & 0xFFFF))));  // 0030BD38 movsx eax, cx
    c.eax = R32(c.edx + c.eax * 4 + 0x130u);  // 0030BD3B mov eax, [edx+eax*4+0x130]
    if (ua == ub) goto loc_0030BE4E;  // 0030BD42 jz 0x0030BE4E
    if ((c.ecx & 0xFFFF) == 0x4u) goto loc_0030BE4E;  // 0030BD4C jz 0x0030BE4E
    if ((c.ecx & 0xFFFF) == 0x5u) goto loc_0030BE4E;  // 0030BD56 jz 0x0030BE4E
    if ((c.ecx & 0xFFFF) != 0) goto loc_0030BDAB;  // 0030BD5F jnz 0x0030BDAB
    if (int32_t(c.eax) >= int32_t(0x1u)) {  // 0030BD64 jl 0x0030BD6F
        if (int32_t(c.eax) <= int32_t(0x3u)) goto loc_0030BE50;  // 0030BD69 jle 0x0030BE50
    }
    if (int32_t(c.eax) < int32_t(0x4u)) goto loc_0030BD7D;  // 0030BD72 jl 0x0030BD7D
    if (int32_t(c.eax) > int32_t(0xBu)) goto loc_0030BD7D;  // 0030BD77 jnle 0x0030BD7D
    c.eax = c.eax + 0xFFFFFFFDu;  // 0030BD79 add eax, 0xFFFFFFFD
    return Ret(c);  // 0030BD7C ret
loc_0030BD7D:
    if (int32_t(c.eax) < int32_t(0xCu)) goto loc_0030BD8B;  // 0030BD80 jl 0x0030BD8B
    if (int32_t(c.eax) > int32_t(0x12u)) goto loc_0030BD8B;  // 0030BD85 jnle 0x0030BD8B
loc_0030BD87:
    c.eax = c.eax + 0xFFFFFFF5u;  // 0030BD87 add eax, 0xFFFFFFF5
    return Ret(c);  // 0030BD8A ret
loc_0030BD8B:
    if (int32_t(c.eax) < int32_t(0x13u)) goto loc_0030BD99;  // 0030BD8E jl 0x0030BD99
    if (int32_t(c.eax) > int32_t(0x1Au)) goto loc_0030BD99;  // 0030BD93 jnle 0x0030BD99
    c.eax = c.eax + 0xFFFFFFEEu;  // 0030BD95 add eax, 0xFFFFFFEE
    return Ret(c);  // 0030BD98 ret
loc_0030BD99:
    if (int32_t(c.eax) < int32_t(0x1Bu)) goto loc_0030BDA7;  // 0030BD9C jl 0x0030BDA7
    if (int32_t(c.eax) > int32_t(0x21u)) goto loc_0030BDA7;  // 0030BDA1 jnle 0x0030BDA7
    c.eax = c.eax + 0xFFFFFFE6u;  // 0030BDA3 add eax, 0xFFFFFFE6
    return Ret(c);  // 0030BDA6 ret
loc_0030BDA7:
    c.eax = c.eax + 0xFFFFFFDFu;  // 0030BDA7 add eax, 0xFFFFFFDF
    return Ret(c);  // 0030BDAA ret
loc_0030BDAB:
    if ((c.ecx & 0xFFFF) != 0x1u) goto loc_0030BE10;  // 0030BDAF jnz 0x0030BE10
    if (int32_t(c.eax) >= int32_t(0x1u)) {  // 0030BDB4 jl 0x0030BDBF
        if (int32_t(c.eax) <= int32_t(0x2u)) goto loc_0030BE50;  // 0030BDB9 jle 0x0030BE50
    }
    if (int32_t(c.eax) < int32_t(0x3u)) goto loc_0030BDCD;  // 0030BDC2 jl 0x0030BDCD
    if (int32_t(c.eax) > int32_t(0x4u)) goto loc_0030BDCD;  // 0030BDC7 jnle 0x0030BDCD
    c.eax = c.eax + 0xFFFFFFFEu;  // 0030BDC9 add eax, 0xFFFFFFFE
    return Ret(c);  // 0030BDCC ret
loc_0030BDCD:
    if (int32_t(c.eax) < int32_t(0x5u)) goto loc_0030BDDB;  // 0030BDD0 jl 0x0030BDDB
    if (int32_t(c.eax) > int32_t(0x7u)) goto loc_0030BDDB;  // 0030BDD5 jnle 0x0030BDDB
loc_0030BDD7:
    c.eax = c.eax + 0xFFFFFFFCu;  // 0030BDD7 add eax, 0xFFFFFFFC
    return Ret(c);  // 0030BDDA ret
loc_0030BDDB:
    if (int32_t(c.eax) < int32_t(0x8u)) goto loc_0030BDE9;  // 0030BDDE jl 0x0030BDE9
    if (int32_t(c.eax) > int32_t(0x9u)) goto loc_0030BDE9;  // 0030BDE3 jnle 0x0030BDE9
    c.eax = c.eax + 0xFFFFFFF9u;  // 0030BDE5 add eax, 0xFFFFFFF9
    return Ret(c);  // 0030BDE8 ret
loc_0030BDE9:
    if (int32_t(c.eax) < int32_t(0xAu)) goto loc_0030BDF7;  // 0030BDEC jl 0x0030BDF7
    if (int32_t(c.eax) > int32_t(0xBu)) goto loc_0030BDF7;  // 0030BDF1 jnle 0x0030BDF7
    c.eax = c.eax + 0xFFFFFFF7u;  // 0030BDF3 add eax, 0xFFFFFFF7
    return Ret(c);  // 0030BDF6 ret
loc_0030BDF7:
    if (int32_t(c.eax) >= int32_t(0xCu)) {  // 0030BDFA jl 0x0030BE01
        if (int32_t(c.eax) <= int32_t(0xDu)) goto loc_0030BD87;  // 0030BDFF jle 0x0030BD87
    }
    if (c.eax != 0xEu) goto loc_0030BE0C;  // 0030BE04 jnz 0x0030BE0C
loc_0030BE06:
    c.eax = 0x1u;  // 0030BE06 mov eax, 0x01
    return Ret(c);  // 0030BE0B ret
loc_0030BE0C:
    c.eax = c.eax + 0xFFFFFFF2u;  // 0030BE0C add eax, 0xFFFFFFF2
    return Ret(c);  // 0030BE0F ret
loc_0030BE10:
    if (int32_t(c.eax) >= int32_t(0x1u)) {  // 0030BE13 jl 0x0030BE1A
        if (int32_t(c.eax) <= int32_t(0x2u)) goto loc_0030BE50;  // 0030BE18 jle 0x0030BE50
    }
    if (c.eax == 0x3u) goto loc_0030BE06;  // 0030BE1D jz 0x0030BE06
    if (c.eax == 0x4u) goto loc_0030BE06;  // 0030BE22 jz 0x0030BE06
    if (int32_t(c.eax) >= int32_t(0x5u)) {  // 0030BE27 jl 0x0030BE2E
        if (int32_t(c.eax) <= int32_t(0x8u)) goto loc_0030BDD7;  // 0030BE2C jle 0x0030BDD7
    }
    if (int32_t(c.eax) < int32_t(0x9u)) goto loc_0030BE3C;  // 0030BE31 jl 0x0030BE3C
    if (int32_t(c.eax) > int32_t(0xBu)) goto loc_0030BE3C;  // 0030BE36 jnle 0x0030BE3C
    c.eax = c.eax + 0xFFFFFFF8u;  // 0030BE38 add eax, 0xFFFFFFF8
    return Ret(c);  // 0030BE3B ret
loc_0030BE3C:
    if (int32_t(c.eax) >= int32_t(0xCu)) {  // 0030BE3F jl 0x0030BE4A
        if (int32_t(c.eax) <= int32_t(0xDu)) goto loc_0030BD87;  // 0030BE44 jle 0x0030BD87
    }
    c.eax = c.eax + 0xFFFFFFF3u;  // 0030BE4A add eax, 0xFFFFFFF3
    return Ret(c);  // 0030BE4D ret
loc_0030BE4E:
    c.eax = 0u;  // 0030BE4E xor eax, eax
loc_0030BE50:
    return Ret(c);  // 0030BE50 ret
}

}  // namespace decomp

DECOMP_FUNC(00303260) { decomp::Ent_AttachToTagWithOffset(ctx); }
DECOMP_FUNC(00303400) { decomp::Ent_AttachToTagChecked(ctx); }
DECOMP_FUNC(00303880) { decomp::Scr_BadPlaceDelete(ctx); }
DECOMP_FUNC(003038A0) { decomp::Scr_SpawnBoxEntity(ctx); }
DECOMP_FUNC(00303980) { decomp::Ent_RotateRoll(ctx); }
DECOMP_FUNC(003039B0) { decomp::Ent_RotateYaw(ctx); }
DECOMP_FUNC(00303A10) { decomp::Ent_MoveZ(ctx); }
DECOMP_FUNC(00303A40) { decomp::Ent_MoveY(ctx); }
DECOMP_FUNC(00303A70) { decomp::Ent_MoveX(ctx); }
DECOMP_FUNC(00303AA0) { decomp::Ent_GetTagMatrixCached(ctx); }
DECOMP_FUNC(00303B70) { decomp::Scr_ActorStopUseTurret(ctx); }
DECOMP_FUNC(00303D20) { decomp::Scr_BadPlaceArc(ctx); }
DECOMP_FUNC(00303E70) { decomp::Scr_BadPlaceCylinder(ctx); }
DECOMP_FUNC(00303F30) { decomp::Anim_GetAngleDeltaBetween(ctx); }
DECOMP_FUNC(00303F90) { decomp::Anim_GetMoveDeltaBetween(ctx); }
DECOMP_FUNC(00303FE0) { decomp::Anim_GetCycleOriginOffset(ctx); }
DECOMP_FUNC(003043C0) { decomp::Anim_GetStartOrigin(ctx); }
DECOMP_FUNC(00304DC0) { decomp::Scr_EntSetModel(ctx); }
DECOMP_FUNC(00304E00) { decomp::Scr_ActorMagicGrenade(ctx); }
DECOMP_FUNC(00304E60) { decomp::Ent_ClearAnimTree(ctx); }
DECOMP_FUNC(00304FF0) { decomp::Door_ConnectPaths(ctx); }
DECOMP_FUNC(00305050) { decomp::Door_DisconnectPaths(ctx); }
DECOMP_FUNC(00305280) { decomp::Scr_SpawnItem(ctx); }
DECOMP_FUNC(003053C0) { decomp::Vehicle_EjectDriver(ctx); }
DECOMP_FUNC(00305470) { decomp::Actor_CheckMoveTo(ctx); }
DECOMP_FUNC(00305560) { decomp::Scr_ActorGrabGrenade(ctx); }
DECOMP_FUNC(003055B0) { decomp::Scr_ActorEnterProne(ctx); }
DECOMP_FUNC(00305610) { decomp::Scr_ActorMagicGrenadeDefault(ctx); }
DECOMP_FUNC(00305630) { decomp::Ent_CallWithNamesEmpty(ctx); }
DECOMP_FUNC(00305660) { decomp::Ent_SetAnimRateEmpty(ctx); }
DECOMP_FUNC(00305D80) { decomp::Ent_PlaySoundAlias(ctx); }
DECOMP_FUNC(00305E70) { decomp::Ent_PlaySoundWithNotify(ctx); }
DECOMP_FUNC(00305F90) { decomp::Turret_PlayWeaponSound(ctx); }
DECOMP_FUNC(00306120) { decomp::Scr_Spawn(ctx); }
DECOMP_FUNC(003062A0) { decomp::Actor_GetNearestNode(ctx); }
DECOMP_FUNC(00306310) { decomp::Actor_NodeSeesEnemyNode(ctx); }
DECOMP_FUNC(00306D50) { decomp::Actor_FindNodeNear(ctx); }
DECOMP_FUNC(00306DB0) { decomp::Actor_TraceFromMuzzle(ctx); }
DECOMP_FUNC(00306E90) { decomp::Actor_SetAnimPairWeights(ctx); }
DECOMP_FUNC(00306F60) { decomp::Scr_RadiusDamage(ctx); }
DECOMP_FUNC(00307250) { decomp::Scr_ActorCanUseTurret(ctx); }
DECOMP_FUNC(003072D0) { decomp::Actor_TraceFromMuzzleNoOffset(ctx); }
DECOMP_FUNC(00307300) { decomp::Scr_ActorMelee(ctx); }
DECOMP_FUNC(00307350) { decomp::Actor_ThrowGrenadeAt(ctx); }
DECOMP_FUNC(00307590) { decomp::G_FindEntsByField280(ctx); }
DECOMP_FUNC(00307610) { decomp::G_FindEntsByTargetname(ctx); }
DECOMP_FUNC(00307650) { decomp::G_FindEntsByField270(ctx); }
DECOMP_FUNC(00307690) { decomp::Scr_ActorUseTurret(ctx); }
DECOMP_FUNC(00307CA0) { decomp::Actor_ThrowGrenadeAtDefault(ctx); }
DECOMP_FUNC(00307CC0) { decomp::Ent_PlayAnimNotifyNoFlag(ctx); }
DECOMP_FUNC(00307ED0) { decomp::Actor_GetVisibilityOf(ctx); }
DECOMP_FUNC(00308010) { decomp::Actor_GetEnemyVisibility(ctx); }
DECOMP_FUNC(00308070) { decomp::Actor_GetEnemyVisibilityAge(ctx); }
DECOMP_FUNC(003080E0) { decomp::Actor_GetVisibilityOfDefault(ctx); }
DECOMP_FUNC(00308720) { decomp::Scr_MagicBullet(ctx); }
DECOMP_FUNC(00308A30) { decomp::Scr_ActorShoot(ctx); }
DECOMP_FUNC(00308A90) { decomp::Scr_ActorShootAccuracy(ctx); }
DECOMP_FUNC(00308AF0) { decomp::Ent_SetSightFlags(ctx); }
DECOMP_FUNC(00308BB0) { decomp::Scr_TurretFire(ctx); }
DECOMP_FUNC(00308C50) { decomp::Scr_ActorFindBetterCover(ctx); }
DECOMP_FUNC(00308CC0) { decomp::Scr_StalingradSpawn(ctx); }
DECOMP_FUNC(00308DF0) { decomp::Scr_DoSpawn(ctx); }
DECOMP_FUNC(00308F20) { decomp::Actor_RestartThink(ctx); }
DECOMP_FUNC(00308FF0) { decomp::Scr_DoSpawnUnnamed(ctx); }
DECOMP_FUNC(0030BD30) { decomp::Mission_IndexInCampaign(ctx); }
