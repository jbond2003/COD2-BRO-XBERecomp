// cgame / cg_view, agent 2 round 57: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
// tools/decomp/draft.py (each line keeps the instruction it comes from): the same registers, pushes and return addresses as
// the game. How each was checked is in its row of the batch table.
#include <cmath>

#include "decomp/fpu.h"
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

// CG_RegisterWeapon (002832B0): (a weapon number) a weapon made ready for the client: its view and world models, arms, anims with their rates, icons and its name, mode and overlay texts translated, with a message for one missing
void CG_RegisterWeapon(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x168u;  // 002832B0 sub esp, 0x168
    Push(c, c.ebx);  // 002832B6 push ebx
    Push(c, c.ebp);  // 002832B7 push ebp
    c.ebp = R32(c.esp + 0x174u);  // 002832B8 mov ebp, [esp+0x174]
    Push(c, c.esi);  // 002832BF push esi
    Push(c, c.edi);  // 002832C0 push edi
    c.esi = c.esp + 0x40u;  // 002832C1 lea esi, [esp+0x40]
    c.edi = 0x4u;  // 002832C5 mov edi, 0x04
    c.ebx = 0u;  // 002832CA xor ebx, ebx
    c.esp = c.esp;  // 002832CC lea esp, [esp]
loc_002832D0:
    Push(c, c.ebx);  // 002832D0 push ebx
    c.ecx = c.esi - 0x8u;  // 002832D1 lea ecx, [esi-0x08]
    W32(c.esi - 0xCu, c.ebx);  // 002832D4 mov [esi-0x0C], ebx
    CallAt(c, 0x0011D5D0, 0x002832DC);  // 002832D7 call 0x0011D5D0
    W32(c.esi, c.ebx);  // 002832DC mov [esi], ebx
    c.esi = c.esi + 0x10u;  // 002832DE add esi, 0x10
    c.edi = c.edi - 1u;  // 002832E1 dec edi
    if (c.edi != 0) goto loc_002832D0;  // 002832E2 jnz 0x002832D0
    c.eax = R32(0x95F638u);  // 002832E4 mov eax, [0x0095F638]
    c.ecx = R32(c.eax + 0x34u);  // 002832E9 mov ecx, [eax+0x34]
    c.ebx = 0u;  // 002832EC xor ebx, ebx
    ua = c.ebp; ub = c.ebx;
    W32(c.esp + 0x2Cu, c.ebx);  // 002832F0 mov [esp+0x2C], ebx
    W32(c.esp + 0x28u, c.ecx);  // 002832F4 mov [esp+0x28], ecx
    if (ua != ub) goto loc_0028331B;  // 002832F8 jnz 0x0028331B
    c.esi = c.esp + 0x78u;  // 002832FA lea esi, [esp+0x78]
    c.edi = 0x4u;  // 002832FE mov edi, 0x04
loc_00283303:
    c.esi = c.esi - 0x10u;  // 00283303 sub esi, 0x10
    c.ecx = c.esi;  // 00283306 mov ecx, esi
    CallAt(c, 0x0011D640, 0x0028330D);  // 00283308 call 0x0011D640
    c.edi = c.edi - 1u;  // 0028330D dec edi
    if (c.edi != 0) goto loc_00283303;  // 0028330E jnz 0x00283303
    c.edi = Pop(c);  // 00283310 pop edi
    c.esi = Pop(c);  // 00283311 pop esi
    c.ebp = Pop(c);  // 00283312 pop ebp
    c.ebx = Pop(c);  // 00283313 pop ebx
    c.esp = c.esp + 0x168u;  // 00283314 add esp, 0x168
    return Ret(c);  // 0028331A ret
loc_0028331B:
    c.edx = R32(0x95F4D8u);  // 0028331B mov edx, [0x0095F4D8]
    c.ecx = R32(c.edx + c.ebp * 4);  // 00283321 mov ecx, [edx+ebp*4]
    c.eax = c.ebp;  // 00283324 mov eax, ebp
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xC4u));  // 00283326 imul eax, eax, 0xC4
    c.eax = c.eax + 0x975FA8u;  // 0028332C add eax, 0x975FA8
    SetLow8(c.edx, uint32_t(R8(c.eax + 0x85u)));  // 00283331 mov dl, byte ptr [eax+0x85]
    ua = (c.edx & 0xFF);
    W32(c.esp + 0x1Cu, c.eax);  // 00283339 mov [esp+0x1C], eax
    W32(c.esp + 0x18u, c.ecx);  // 0028333D mov [esp+0x18], ecx
    if (ua != 0) goto loc_002840AE;  // 00283341 jnz 0x002840AE
    if (c.ecx == c.ebx) goto loc_002840AE;  // 00283349 jz 0x002840AE
    c.esi = R32(c.esp + 0x1Cu);  // 0028334F mov esi, [esp+0x1C]
    c.eax = 0u;  // 00283353 xor eax, eax
    c.ecx = 0x31u;  // 00283355 mov ecx, 0x31
    c.edi = c.esi;  // 0028335A mov edi, esi
    x86_rep_stos(c, kernel::g_base, 4);  // 0028335C rep stosd
    c.eax = c.ebp;  // 0028335E mov eax, ebp
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x34u));  // 00283360 imul eax, eax, 0x34
    c.eax = c.eax + 0x96BD10u;  // 00283363 lea eax, [eax+0x96BD10]
    Push(c, c.ebp);  // 00283369 push ebp
    W8(c.esi + 0x85u, uint8_t(0x1u));  // 0028336A mov byte ptr [esi+0x85], 0x01
    W32(c.esp + 0x34u, c.eax);  // 00283371 mov [esp+0x34], eax
    W32(c.esi + 0x88u, c.eax);  // 00283375 mov [esi+0x88], eax
    CallAt(c, 0x00285D50, 0x00283380);  // 0028337B call 0x00285D50
    c.edi = R32(c.esp + 0x1Cu);  // 00283380 mov edi, [esp+0x1C]
    W32(c.esi + 0x80u, 0xFFFFFFFFu);  // 00283384 mov dword ptr [esi+0x80], 0xFFFFFFFF
    c.ecx = R32(c.edi + 0x14u);  // 0028338E mov ecx, [edi+0x14]
    SetLow8(c.eax, uint32_t(R8(c.ecx)));  // 00283391 mov al, byte ptr [ecx]
    c.esp = c.esp + 0x4u;  // 00283393 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_00283DC9;  // 00283398 jz 0x00283DC9
    c.eax = R32(c.edi + 0x18u);  // 0028339E mov eax, [edi+0x18]
    c.esi = 0u;  // 002833A1 xor esi, esi
    if (c.eax != c.esi) {  // 002833A5 jz 0x002833AC
        if (uint32_t(R8(c.eax)) != 0x0u) goto loc_002833BF;  // 002833AA jnz 0x002833BF
    }
    c.edx = R32(c.edi + 0xCu);  // 002833AC mov edx, [edi+0x0C]
    Push(c, c.edx);  // 002833AF push edx
    Push(c, 0x838954u);  // 002833B0 push 0x838954
    Push(c, 0x1u);  // 002833B5 push 0x01
    CallAt(c, 0x002938F0, 0x002833BC);  // 002833B7 call 0x002938F0
    c.esp = c.esp + 0xCu;  // 002833BC add esp, 0x0C
loc_002833BF:
    c.eax = R32(c.edi + 0x30u);  // 002833BF mov eax, [edi+0x30]
    if (c.eax != c.esi) {  // 002833C4 jz 0x002833CB
        if (uint32_t(R8(c.eax)) != 0x0u) goto loc_002833DE;  // 002833C9 jnz 0x002833DE
    }
    c.eax = R32(c.edi + 0xCu);  // 002833CB mov eax, [edi+0x0C]
    Push(c, c.eax);  // 002833CE push eax
    Push(c, 0x838920u);  // 002833CF push 0x838920
    Push(c, 0x1u);  // 002833D4 push 0x01
    CallAt(c, 0x002938F0, 0x002833DB);  // 002833D6 call 0x002938F0
    c.esp = c.esp + 0xCu;  // 002833DB add esp, 0x0C
loc_002833DE:
    c.ecx = R32(0x95F638u);  // 002833DE mov ecx, [0x0095F638]
    c.edx = R32(c.ecx + 0x34u);  // 002833E4 mov edx, [ecx+0x34]
    c.ecx = R32(0x95F6ACu);  // 002833E7 mov ecx, [0x0095F6AC]
    Push(c, c.edx);  // 002833ED push edx
    c.eax = c.esp + 0x24u;  // 002833EE lea eax, [esp+0x24]
    Push(c, c.eax);  // 002833F2 push eax
    c.eax = R32(c.edi + 0x18u);  // 002833F3 mov eax, [edi+0x18]
    Push(c, c.ecx);  // 002833F6 push ecx
    CallAt(c, 0x00241F40, 0x002833FC);  // 002833F7 call 0x00241F40
    c.edx = R32(c.esp + 0x20u);  // 002833FC mov edx, [esp+0x20]
    Push(c, c.esi);  // 00283400 push esi
    c.ecx = c.esp + 0x3Cu;  // 00283401 lea ecx, [esp+0x3C]
    W32(c.esp + 0x38u, c.edx);  // 00283405 mov [esp+0x38], edx
    CallAt(c, 0x0011E0F0, 0x0028340E);  // 00283409 call 0x0011E0F0
    c.eax = R32(0x95F638u);  // 0028340E mov eax, [0x0095F638]
    W32(c.esp + 0x3Cu, c.esi);  // 00283413 mov [esp+0x3C], esi
    c.ecx = R32(c.eax + 0x34u);  // 00283417 mov ecx, [eax+0x34]
    c.eax = R32(0x95F6ACu);  // 0028341A mov eax, [0x0095F6AC]
    Push(c, c.ecx);  // 0028341F push ecx
    c.edx = c.esp + 0x24u;  // 00283420 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00283424 push edx
    Push(c, c.eax);  // 00283425 push eax
    c.eax = R32(c.edi + 0x14u);  // 00283426 mov eax, [edi+0x14]
    CallAt(c, 0x00241F40, 0x0028342E);  // 00283429 call 0x00241F40
    c.ecx = R32(c.esp + 0x20u);  // 0028342E mov ecx, [esp+0x20]
    W32(c.esp + 0x44u, c.ecx);  // 00283432 mov [esp+0x44], ecx
    Push(c, 0x838914u);  // 00283436 push 0x838914
    c.ecx = c.esp + 0x4Cu;  // 0028343B lea ecx, [esp+0x4C]
    CallAt(c, 0x0011DD20, 0x00283444);  // 0028343F call 0x0011DD20
    c.eax = R32(c.esp + 0x44u);  // 00283444 mov eax, [esp+0x44]
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x4Cu, c.esi);  // 0028344A mov [esp+0x4C], esi
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 0028344E mov byte ptr [esp+0x13], 0x00
    if (ua == ub) goto loc_00283469;  // 00283453 jz 0x00283469
    c.esi = R32(c.eax + 0x20u);  // 00283455 mov esi, [eax+0x20]
    c.eax = R32(c.esi + 0x38u);  // 00283458 mov eax, [esi+0x38]
    if (c.eax == 0) goto loc_00283469;  // 0028345D jz 0x00283469
    CallAt(c, 0x00278D80, 0x00283464);  // 0028345F call 0x00278D80
    W8(c.esp + 0x13u, uint8_t(0x1u));  // 00283464 mov byte ptr [esp+0x13], 0x01
loc_00283469:
    c.esi = R32(c.esp + 0x18u);  // 00283469 mov esi, [esp+0x18]
    c.eax = R32(c.esi + 0x1Cu);  // 0028346D mov eax, [esi+0x1C]
    ua = uint32_t(R8(c.eax)); ub = 0x0u;
    W32(c.esp + 0x24u, 0x2u);  // 00283473 mov dword ptr [esp+0x24], 0x02
    if (ua != ub) {  // 0028347B jz 0x002834BA
        c.edx = R32(0x95F638u);  // 0028347D mov edx, [0x0095F638]
        c.ecx = R32(c.edx + 0x34u);  // 00283483 mov ecx, [edx+0x34]
        Push(c, 0x6u);  // 00283486 push 0x06
        Push(c, c.ecx);  // 00283488 push ecx
        Push(c, c.eax);  // 00283489 push eax
        c.eax = c.esp + 0x20u;  // 0028348A lea eax, [esp+0x20]
        Push(c, c.eax);  // 0028348E push eax
        W32(c.esp + 0x34u, 0x3u);  // 0028348F mov dword ptr [esp+0x34], 0x03
        CallAt(c, 0x00243FB0, 0x0028349C);  // 00283497 call 0x00243FB0
        c.ecx = R32(c.eax);  // 0028349C mov ecx, [eax]
        W32(c.esp + 0x64u, c.ecx);  // 0028349E mov [esp+0x64], ecx
        c.edx = R32(c.esi + 0x24u);  // 002834A2 mov edx, [esi+0x24]
        c.esp = c.esp + 0x10u;  // 002834A5 add esp, 0x10
        Push(c, c.edx);  // 002834A8 push edx
        c.ecx = c.esp + 0x5Cu;  // 002834A9 lea ecx, [esp+0x5C]
        CallAt(c, 0x0011DD20, 0x002834B2);  // 002834AD call 0x0011DD20
        W32(c.esp + 0x5Cu, 0x0u);  // 002834B2 mov dword ptr [esp+0x5C], 0x00
    }
    c.ecx = R32(c.esi + 0x20u);  // 002834BA mov ecx, [esi+0x20]
    if (uint32_t(R8(c.ecx)) != 0x0u) {  // 002834C0 jz 0x0028351E
        c.edi = R32(c.esp + 0x18u);  // 002834C2 mov edi, [esp+0x18]
        c.esi = R32(c.esp + 0x24u);  // 002834C6 mov esi, [esp+0x24]
        c.eax = R32(c.edi + 0x1Cu);  // 002834CA mov eax, [edi+0x1C]
        SetLow8(c.edx, uint32_t(R8(c.eax)));  // 002834CD mov dl, byte ptr [eax]
        c.esi = c.esi + 1u;  // 002834CF inc esi
        ua = (c.edx & 0xFF);
        W32(c.esp + 0x24u, c.esi);  // 002834D2 mov [esp+0x24], esi
        c.esi = 0x3u;  // 002834D6 mov esi, 0x03
        if (ua == 0) {  // 002834DB jnz 0x002834E2
            c.esi = 0x2u;  // 002834DD mov esi, 0x02
        }
        c.edx = R32(0x95F638u);  // 002834E2 mov edx, [0x0095F638]
        c.eax = R32(c.edx + 0x34u);  // 002834E8 mov eax, [edx+0x34]
        Push(c, 0x6u);  // 002834EB push 0x06
        Push(c, c.eax);  // 002834ED push eax
        Push(c, c.ecx);  // 002834EE push ecx
        c.eax = c.esp + 0x20u;  // 002834EF lea eax, [esp+0x20]
        Push(c, c.eax);  // 002834F3 push eax
        CallAt(c, 0x00243FB0, 0x002834F9);  // 002834F4 call 0x00243FB0
        c.ecx = R32(c.eax);  // 002834F9 mov ecx, [eax]
        c.esi = c.esi << 4u;  // 002834FB shl esi, 0x04
        W32(c.esp + c.esi * 1 + 0x44u, c.ecx);  // 002834FE mov [esp+esi*1+0x44], ecx
        c.edx = R32(c.edi + 0x28u);  // 00283502 mov edx, [edi+0x28]
        c.esp = c.esp + 0x10u;  // 00283505 add esp, 0x10
        Push(c, c.edx);  // 00283508 push edx
        c.ecx = c.esp + c.esi * 1 + 0x3Cu;  // 00283509 lea ecx, [esp+esi*1+0x3C]
        CallAt(c, 0x0011DD20, 0x00283512);  // 0028350D call 0x0011DD20
        W32(c.esp + c.esi * 1 + 0x3Cu, 0x0u);  // 00283512 mov dword ptr [esp+esi*1+0x3C], 0x00
        c.esi = R32(c.esp + 0x18u);  // 0028351A mov esi, [esp+0x18]
    }
    c.eax = R32(c.esi + 0x8u);  // 0028351E mov eax, [esi+0x08]
    c.ecx = R32(0x95F524u);  // 00283521 mov ecx, [0x0095F524]
    Push(c, c.eax);  // 00283527 push eax
    c.eax = R32(c.ecx + 0x4u);  // 00283528 mov eax, [ecx+0x04]
    CallAt(c, 0x00026050, 0x00283530);  // 0028352B call 0x00026050
    c.ebp = c.eax;  // 00283530 mov ebp, eax
    if (c.ebp == 0) {  // 00283534 jnz 0x00283554
        Push(c, 0x1EC00u);  // 00283536 push 0x1EC00
        Push(c, 0x4u);  // 0028353B push 0x04
        Push(c, 0x10u);  // 0028353D push 0x10
        c.edx = c.esp + 0x40u;  // 0028353F lea edx, [esp+0x40]
        Push(c, c.edx);  // 00283543 push edx
        CallAt(c, 0x00011280, 0x00283549);  // 00283544 call 0x00011280
        c.edi = Pop(c);  // 00283549 pop edi
        c.esi = Pop(c);  // 0028354A pop esi
        c.ebp = Pop(c);  // 0028354B pop ebp
        c.ebx = Pop(c);  // 0028354C pop ebx
        c.esp = c.esp + 0x168u;  // 0028354D add esp, 0x168
        return Ret(c);  // 00283553 ret
    }
    c.eax = R32(c.ebp + 0x4u);  // 00283554 mov eax, [ebp+0x04]
    c.edi = 0u;  // 00283557 xor edi, edi
    if (int32_t(c.eax) == 0) goto loc_0028359E;  // 0028355B jbe 0x0028359E
    c.ecx = c.ecx;  // 0028355D lea ecx, [ecx]
loc_00283560:
    ua = c.edi; ub = R32(c.ebp + 0x4u);
    c.eax = c.edi;  // 00283563 mov eax, edi
    if (ua >= ub) {  // 00283565 jb 0x00283569
        c.eax = 0u;  // 00283567 xor eax, eax
    }
    c.ecx = R32(c.ebp + 0x8u);  // 00283569 mov ecx, [ebp+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 0028356C imul eax, eax, 0x38
    c.eax = c.eax + c.ecx;  // 0028356F add eax, ecx
    c.esi = c.eax;  // 00283571 mov esi, eax
    Push(c, c.esi);  // 00283573 push esi
    W32(c.esi + 0x2Cu, 0x0u);  // 00283574 mov dword ptr [esi+0x2C], 0x00
    CallAt(c, 0x0008D950, 0x00283580);  // 0028357B call 0x0008D950
    c.esp = c.esp + 0x4u;  // 00283580 add esp, 0x04
    if (c.eax != 0) {  // 00283585 jz 0x00283591
        c.ecx = R32(c.eax);  // 00283587 mov ecx, [eax]
        if (c.ecx == R32(0x903F98u)) goto loc_00283593;  // 0028358F jz 0x00283593
    }
    c.eax = 0u;  // 00283591 xor eax, eax
loc_00283593:
    W32(c.esi + 0x24u, c.eax);  // 00283593 mov [esi+0x24], eax
    c.eax = R32(c.ebp + 0x4u);  // 00283596 mov eax, [ebp+0x04]
    c.edi = c.edi + 1u;  // 00283599 inc edi
    if (c.edi < c.eax) goto loc_00283560;  // 0028359C jb 0x00283560
loc_0028359E:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 0028359E mov al, byte ptr [esp+0x13]
    ua = (c.eax & 0xFF);
    c.esi = R32(c.esp + 0x18u);  // 002835A4 mov esi, [esp+0x18]
    if (ua == 0) goto loc_00283628;  // 002835A8 jz 0x00283628
    c.edx = R32(c.esi + 0x8u);  // 002835AA mov edx, [esi+0x08]
    Push(c, 0x83890Cu);  // 002835AD push 0x83890C
    Push(c, c.edx);  // 002835B2 push edx
    c.eax = c.esp + 0x80u;  // 002835B3 lea eax, [esp+0x80]
    Push(c, 0x82D800u);  // 002835BA push 0x82D800
    Push(c, c.eax);  // 002835BF push eax
    CallAt(c, 0x001EE901, 0x002835C5);  // 002835C0 call 0x001EE901
    c.edx = R32(0x95F524u);  // 002835C5 mov edx, [0x0095F524]
    c.eax = R32(c.edx + 0x4u);  // 002835CB mov eax, [edx+0x04]
    c.esp = c.esp + 0x10u;  // 002835CE add esp, 0x10
    c.ecx = c.esp + 0x78u;  // 002835D1 lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 002835D5 push ecx
    CallAt(c, 0x00026050, 0x002835DB);  // 002835D6 call 0x00026050
    c.ebx = c.eax;  // 002835DB mov ebx, eax
    c.eax = R32(c.ebx + 0x4u);  // 002835DD mov eax, [ebx+0x04]
    c.edi = 0u;  // 002835E0 xor edi, edi
    if (int32_t(c.eax) == 0) goto loc_00283628;  // 002835E4 jbe 0x00283628
loc_002835E6:
    ua = c.edi; ub = R32(c.ebx + 0x4u);
    c.eax = c.edi;  // 002835E9 mov eax, edi
    if (ua >= ub) {  // 002835EB jb 0x002835EF
        c.eax = 0u;  // 002835ED xor eax, eax
    }
    c.ecx = R32(c.ebx + 0x8u);  // 002835EF mov ecx, [ebx+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002835F2 imul eax, eax, 0x38
    c.eax = c.eax + c.ecx;  // 002835F5 add eax, ecx
    c.esi = c.eax;  // 002835F7 mov esi, eax
    Push(c, c.esi);  // 002835F9 push esi
    W32(c.esi + 0x2Cu, 0x0u);  // 002835FA mov dword ptr [esi+0x2C], 0x00
    CallAt(c, 0x0008D950, 0x00283606);  // 00283601 call 0x0008D950
    c.esp = c.esp + 0x4u;  // 00283606 add esp, 0x04
    if (c.eax != 0) {  // 0028360B jz 0x00283617
        c.ecx = R32(c.eax);  // 0028360D mov ecx, [eax]
        if (c.ecx == R32(0x903F98u)) goto loc_00283619;  // 00283615 jz 0x00283619
    }
    c.eax = 0u;  // 00283617 xor eax, eax
loc_00283619:
    W32(c.esi + 0x24u, c.eax);  // 00283619 mov [esi+0x24], eax
    c.eax = R32(c.ebx + 0x4u);  // 0028361C mov eax, [ebx+0x04]
    c.edi = c.edi + 1u;  // 0028361F inc edi
    if (c.edi < c.eax) goto loc_002835E6;  // 00283622 jb 0x002835E6
    c.esi = R32(c.esp + 0x18u);  // 00283624 mov esi, [esp+0x18]
loc_00283628:
    Push(c, c.ebp);  // 00283628 push ebp
    Push(c, 0x0u);  // 00283629 push 0x00
    CallAt(c, 0x002C4A00, 0x00283630);  // 0028362B call 0x002C4A00
    W32(c.esp + 0x28u, c.eax);  // 00283630 mov [esp+0x28], eax
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x1Bu)));  // 00283634 mov al, byte ptr [esp+0x1B]
    c.esp = c.esp + 0x8u;  // 00283638 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0028363D jz 0x0028364E
        Push(c, c.ebx);  // 0028363F push ebx
        Push(c, 0x0u);  // 00283640 push 0x00
        CallAt(c, 0x002C4A00, 0x00283647);  // 00283642 call 0x002C4A00
        c.esp = c.esp + 0x8u;  // 00283647 add esp, 0x08
        W32(c.esp + 0x2Cu, c.eax);  // 0028364A mov [esp+0x2C], eax
    }
    c.ebx = R32(c.esp + 0x1Cu);  // 0028364E mov ebx, [esp+0x1C]
    c.edx = 0x3F800000u;  // 00283652 mov edx, 0x3F800000
    W32(c.ebx + 0x4u, c.edx);  // 00283657 mov [ebx+0x04], edx
    W32(c.ebx + 0x8u, c.edx);  // 0028365A mov [ebx+0x08], edx
    W32(c.ebx + 0xCu, c.edx);  // 0028365D mov [ebx+0x0C], edx
    W32(c.ebx + 0x10u, c.edx);  // 00283660 mov [ebx+0x10], edx
    W32(c.ebx + 0x14u, c.edx);  // 00283663 mov [ebx+0x14], edx
    W32(c.ebx + 0x18u, c.edx);  // 00283666 mov [ebx+0x18], edx
    W32(c.ebx + 0x1Cu, c.edx);  // 00283669 mov [ebx+0x1C], edx
    W32(c.ebx + 0x20u, c.edx);  // 0028366C mov [ebx+0x20], edx
    W32(c.ebx + 0x24u, c.edx);  // 0028366F mov [ebx+0x24], edx
    W32(c.ebx + 0x28u, c.edx);  // 00283672 mov [ebx+0x28], edx
    W32(c.ebx + 0x2Cu, c.edx);  // 00283675 mov [ebx+0x2C], edx
    W32(c.ebx + 0x30u, c.edx);  // 00283678 mov [ebx+0x30], edx
    W32(c.ebx + 0x34u, c.edx);  // 0028367B mov [ebx+0x34], edx
    W32(c.ebx + 0x38u, c.edx);  // 0028367E mov [ebx+0x38], edx
    W32(c.ebx + 0x3Cu, c.edx);  // 00283681 mov [ebx+0x3C], edx
    c.xmm[2] = X86Xmm{};  // 00283684 xorps xmm2, xmm2
    W32(c.ebx + 0x40u, c.edx);  // 00283687 mov [ebx+0x40], edx
    W32(c.ebx + 0x44u, c.edx);  // 0028368A mov [ebx+0x44], edx
    W32(c.ebx + 0x48u, c.edx);  // 0028368D mov [ebx+0x48], edx
    W32(c.ebx + 0x4Cu, c.edx);  // 00283690 mov [ebx+0x4C], edx
    W32(c.ebx + 0x50u, c.edx);  // 00283693 mov [ebx+0x50], edx
    W32(c.ebx + 0x54u, c.edx);  // 00283696 mov [ebx+0x54], edx
    W32(c.ebx + 0x58u, c.edx);  // 00283699 mov [ebx+0x58], edx
    W32(c.ebx + 0x5Cu, c.edx);  // 0028369C mov [ebx+0x5C], edx
    W32(c.ebx + 0x60u, c.edx);  // 0028369F mov [ebx+0x60], edx
    W32(c.ebx + 0x64u, c.edx);  // 002836A2 mov [ebx+0x64], edx
    c.eax = R32(c.esi + 0x5E8u);  // 002836A5 mov eax, [esi+0x5E8]
    ua = c.eax;
    c.xmm[0] = c.xmm[2];  // 002836AD movaps xmm0, xmm2
    if (int32_t(ua) <= 0) goto loc_00283708;  // 002836B0 jle 0x00283708
    c.ecx = R32(c.ebp + 0x4u);  // 002836B2 mov ecx, [ebp+0x04]
    c.eax = 0x5u;  // 002836B5 mov eax, 0x05
    if (c.ecx <= c.eax) {  // 002836BC jnbe 0x002836C0
        c.eax = 0u;  // 002836BE xor eax, eax
    }
    c.ecx = R32(c.ebp + 0x8u);  // 002836C0 mov ecx, [ebp+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002836C3 imul eax, eax, 0x38
    c.eax = c.eax + c.ecx;  // 002836C6 add eax, ecx
    c.edi = c.eax;  // 002836C8 mov edi, eax
    c.eax = R32(c.edi + 0x24u);  // 002836CA mov eax, [edi+0x24]
    if (c.eax == 0) {  // 002836CF jnz 0x002836D9
        CallAt(c, 0x002BFB90, 0x002836D6);  // 002836D1 call 0x002BFB90
        c.xmm[2] = X86Xmm{};  // 002836D6 xorps xmm2, xmm2
    }
    c.edi = R32(c.edi + 0x24u);  // 002836D9 mov edi, [edi+0x24]
    ua = c.edi;
    LoadSS(c, 3, R32(0x83EB20u));  // 002836DE movss xmm3, dword ptr [0x0083EB20]
    if (ua != 0) {  // 002836E6 jz 0x002836EF
        LoadSS(c, 0, R32(c.edi + 0x38u));  // 002836E8 movss xmm0, dword ptr [edi+0x38]
        goto loc_002836F2;  // 002836ED jmp 0x002836F2
    }
    c.xmm[0] = c.xmm[3];  // 002836EF movaps xmm0, xmm3
loc_002836F2:
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB9Cu));  // 002836F2 mulss xmm0, [0x0083EB9C]
    c.xmm[1].f[0] = float(int32_t(R32(c.esi + 0x5E8u)));  // 002836FA cvtsi2ss xmm1, [esi+0x5E8]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 00283702 divss xmm0, xmm1
    goto loc_00283710;  // 00283706 jmp 0x00283710
loc_00283708:
    LoadSS(c, 3, R32(0x83EB20u));  // 00283708 movss xmm3, dword ptr [0x0083EB20]
loc_00283710:
    W32(c.ebx + 0x18u, c.xmm[0].u[0]);  // 00283710 movss [ebx+0x18], xmm0
    c.eax = R32(c.esi + 0x5ECu);  // 00283715 mov eax, [esi+0x5EC]
    ua = c.eax;
    c.xmm[0] = c.xmm[2];  // 0028371D movaps xmm0, xmm2
    if (int32_t(ua) <= 0) goto loc_00283776;  // 00283720 jle 0x00283776
    c.ecx = R32(c.ebp + 0x4u);  // 00283722 mov ecx, [ebp+0x04]
    c.eax = 0x8u;  // 00283725 mov eax, 0x08
    if (c.ecx <= c.eax) {  // 0028372C jnbe 0x00283730
        c.eax = 0u;  // 0028372E xor eax, eax
    }
    c.ecx = R32(c.ebp + 0x8u);  // 00283730 mov ecx, [ebp+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 00283733 imul eax, eax, 0x38
    c.eax = c.eax + c.ecx;  // 00283736 add eax, ecx
    c.edi = c.eax;  // 00283738 mov edi, eax
    c.eax = R32(c.edi + 0x24u);  // 0028373A mov eax, [edi+0x24]
    if (c.eax == 0) {  // 0028373F jnz 0x00283751
        CallAt(c, 0x002BFB90, 0x00283746);  // 00283741 call 0x002BFB90
        LoadSS(c, 3, R32(0x83EB20u));  // 00283746 movss xmm3, dword ptr [0x0083EB20]
        c.xmm[2] = X86Xmm{};  // 0028374E xorps xmm2, xmm2
    }
    c.edi = R32(c.edi + 0x24u);  // 00283751 mov edi, [edi+0x24]
    if (c.edi != 0) {  // 00283756 jz 0x0028375F
        LoadSS(c, 0, R32(c.edi + 0x38u));  // 00283758 movss xmm0, dword ptr [edi+0x38]
        goto loc_00283762;  // 0028375D jmp 0x00283762
    }
    c.xmm[0] = c.xmm[3];  // 0028375F movaps xmm0, xmm3
loc_00283762:
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB9Cu));  // 00283762 mulss xmm0, [0x0083EB9C]
    c.xmm[1].f[0] = float(int32_t(R32(c.esi + 0x5ECu)));  // 0028376A cvtsi2ss xmm1, [esi+0x5EC]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 00283772 divss xmm0, xmm1
loc_00283776:
    W32(c.ebx + 0x24u, c.xmm[0].u[0]);  // 00283776 movss [ebx+0x24], xmm0
    c.eax = R32(c.esi + 0x5F0u);  // 0028377B mov eax, [esi+0x5F0]
    ua = c.eax;
    c.xmm[0] = c.xmm[2];  // 00283783 movaps xmm0, xmm2
    if (int32_t(ua) <= 0) goto loc_002837DC;  // 00283786 jle 0x002837DC
    c.ecx = R32(c.ebp + 0x4u);  // 00283788 mov ecx, [ebp+0x04]
    c.eax = 0x9u;  // 0028378B mov eax, 0x09
    if (c.ecx <= c.eax) {  // 00283792 jnbe 0x00283796
        c.eax = 0u;  // 00283794 xor eax, eax
    }
    c.ecx = R32(c.ebp + 0x8u);  // 00283796 mov ecx, [ebp+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 00283799 imul eax, eax, 0x38
    c.eax = c.eax + c.ecx;  // 0028379C add eax, ecx
    c.edi = c.eax;  // 0028379E mov edi, eax
    c.eax = R32(c.edi + 0x24u);  // 002837A0 mov eax, [edi+0x24]
    if (c.eax == 0) {  // 002837A5 jnz 0x002837B7
        CallAt(c, 0x002BFB90, 0x002837AC);  // 002837A7 call 0x002BFB90
        LoadSS(c, 3, R32(0x83EB20u));  // 002837AC movss xmm3, dword ptr [0x0083EB20]
        c.xmm[2] = X86Xmm{};  // 002837B4 xorps xmm2, xmm2
    }
    c.edi = R32(c.edi + 0x24u);  // 002837B7 mov edi, [edi+0x24]
    if (c.edi != 0) {  // 002837BC jz 0x002837C5
        LoadSS(c, 0, R32(c.edi + 0x38u));  // 002837BE movss xmm0, dword ptr [edi+0x38]
        goto loc_002837C8;  // 002837C3 jmp 0x002837C8
    }
    c.xmm[0] = c.xmm[3];  // 002837C5 movaps xmm0, xmm3
loc_002837C8:
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB9Cu));  // 002837C8 mulss xmm0, [0x0083EB9C]
    c.xmm[1].f[0] = float(int32_t(R32(c.esi + 0x5F0u)));  // 002837D0 cvtsi2ss xmm1, [esi+0x5F0]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 002837D8 divss xmm0, xmm1
loc_002837DC:
    W32(c.ebx + 0x28u, c.xmm[0].u[0]);  // 002837DC movss [ebx+0x28], xmm0
    c.eax = R32(c.esi + 0x5F4u);  // 002837E1 mov eax, [esi+0x5F4]
    ua = c.eax;
    c.xmm[0] = c.xmm[2];  // 002837E9 movaps xmm0, xmm2
    if (int32_t(ua) <= 0) goto loc_00283842;  // 002837EC jle 0x00283842
    c.ecx = R32(c.ebp + 0x4u);  // 002837EE mov ecx, [ebp+0x04]
    c.eax = 0xAu;  // 002837F1 mov eax, 0x0A
    if (c.ecx <= c.eax) {  // 002837F8 jnbe 0x002837FC
        c.eax = 0u;  // 002837FA xor eax, eax
    }
    c.ecx = R32(c.ebp + 0x8u);  // 002837FC mov ecx, [ebp+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002837FF imul eax, eax, 0x38
    c.eax = c.eax + c.ecx;  // 00283802 add eax, ecx
    c.edi = c.eax;  // 00283804 mov edi, eax
    c.eax = R32(c.edi + 0x24u);  // 00283806 mov eax, [edi+0x24]
    if (c.eax == 0) {  // 0028380B jnz 0x0028381D
        CallAt(c, 0x002BFB90, 0x00283812);  // 0028380D call 0x002BFB90
        LoadSS(c, 3, R32(0x83EB20u));  // 00283812 movss xmm3, dword ptr [0x0083EB20]
        c.xmm[2] = X86Xmm{};  // 0028381A xorps xmm2, xmm2
    }
    c.edi = R32(c.edi + 0x24u);  // 0028381D mov edi, [edi+0x24]
    if (c.edi != 0) {  // 00283822 jz 0x0028382B
        LoadSS(c, 0, R32(c.edi + 0x38u));  // 00283824 movss xmm0, dword ptr [edi+0x38]
        goto loc_0028382E;  // 00283829 jmp 0x0028382E
    }
    c.xmm[0] = c.xmm[3];  // 0028382B movaps xmm0, xmm3
loc_0028382E:
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB9Cu));  // 0028382E mulss xmm0, [0x0083EB9C]
    c.xmm[1].f[0] = float(int32_t(R32(c.esi + 0x5F4u)));  // 00283836 cvtsi2ss xmm1, [esi+0x5F4]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 0028383E divss xmm0, xmm1
loc_00283842:
    W32(c.ebx + 0x2Cu, c.xmm[0].u[0]);  // 00283842 movss [ebx+0x2C], xmm0
    c.eax = R32(c.esi + 0x5FCu);  // 00283847 mov eax, [esi+0x5FC]
    ua = c.eax;
    c.xmm[0] = c.xmm[2];  // 0028384F movaps xmm0, xmm2
    if (int32_t(ua) <= 0) goto loc_002838A8;  // 00283852 jle 0x002838A8
    c.ecx = R32(c.ebp + 0x4u);  // 00283854 mov ecx, [ebp+0x04]
    c.eax = 0xBu;  // 00283857 mov eax, 0x0B
    if (c.ecx <= c.eax) {  // 0028385E jnbe 0x00283862
        c.eax = 0u;  // 00283860 xor eax, eax
    }
    c.ecx = R32(c.ebp + 0x8u);  // 00283862 mov ecx, [ebp+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 00283865 imul eax, eax, 0x38
    c.eax = c.eax + c.ecx;  // 00283868 add eax, ecx
    c.edi = c.eax;  // 0028386A mov edi, eax
    c.eax = R32(c.edi + 0x24u);  // 0028386C mov eax, [edi+0x24]
    if (c.eax == 0) {  // 00283871 jnz 0x00283883
        CallAt(c, 0x002BFB90, 0x00283878);  // 00283873 call 0x002BFB90
        LoadSS(c, 3, R32(0x83EB20u));  // 00283878 movss xmm3, dword ptr [0x0083EB20]
        c.xmm[2] = X86Xmm{};  // 00283880 xorps xmm2, xmm2
    }
    c.edi = R32(c.edi + 0x24u);  // 00283883 mov edi, [edi+0x24]
    if (c.edi != 0) {  // 00283888 jz 0x00283891
        LoadSS(c, 0, R32(c.edi + 0x38u));  // 0028388A movss xmm0, dword ptr [edi+0x38]
        goto loc_00283894;  // 0028388F jmp 0x00283894
    }
    c.xmm[0] = c.xmm[3];  // 00283891 movaps xmm0, xmm3
loc_00283894:
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB9Cu));  // 00283894 mulss xmm0, [0x0083EB9C]
    c.xmm[1].f[0] = float(int32_t(R32(c.esi + 0x5FCu)));  // 0028389C cvtsi2ss xmm1, [esi+0x5FC]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 002838A4 divss xmm0, xmm1
loc_002838A8:
    W32(c.ebx + 0x30u, c.xmm[0].u[0]);  // 002838A8 movss [ebx+0x30], xmm0
    c.eax = R32(c.esi + 0x5F0u);  // 002838AD mov eax, [esi+0x5F0]
    ua = c.eax;
    c.xmm[0] = c.xmm[2];  // 002838B5 movaps xmm0, xmm2
    if (int32_t(ua) <= 0) goto loc_0028390E;  // 002838B8 jle 0x0028390E
    c.ecx = R32(c.ebp + 0x4u);  // 002838BA mov ecx, [ebp+0x04]
    c.eax = 0xCu;  // 002838BD mov eax, 0x0C
    if (c.ecx <= c.eax) {  // 002838C4 jnbe 0x002838C8
        c.eax = 0u;  // 002838C6 xor eax, eax
    }
    c.ecx = R32(c.ebp + 0x8u);  // 002838C8 mov ecx, [ebp+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002838CB imul eax, eax, 0x38
    c.eax = c.eax + c.ecx;  // 002838CE add eax, ecx
    c.edi = c.eax;  // 002838D0 mov edi, eax
    c.eax = R32(c.edi + 0x24u);  // 002838D2 mov eax, [edi+0x24]
    if (c.eax == 0) {  // 002838D7 jnz 0x002838E9
        CallAt(c, 0x002BFB90, 0x002838DE);  // 002838D9 call 0x002BFB90
        LoadSS(c, 3, R32(0x83EB20u));  // 002838DE movss xmm3, dword ptr [0x0083EB20]
        c.xmm[2] = X86Xmm{};  // 002838E6 xorps xmm2, xmm2
    }
    c.edi = R32(c.edi + 0x24u);  // 002838E9 mov edi, [edi+0x24]
    if (c.edi != 0) {  // 002838EE jz 0x002838F7
        LoadSS(c, 0, R32(c.edi + 0x38u));  // 002838F0 movss xmm0, dword ptr [edi+0x38]
        goto loc_002838FA;  // 002838F5 jmp 0x002838FA
    }
    c.xmm[0] = c.xmm[3];  // 002838F7 movaps xmm0, xmm3
loc_002838FA:
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB9Cu));  // 002838FA mulss xmm0, [0x0083EB9C]
    c.xmm[1].f[0] = float(int32_t(R32(c.esi + 0x5F0u)));  // 00283902 cvtsi2ss xmm1, [esi+0x5F0]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 0028390A divss xmm0, xmm1
loc_0028390E:
    W32(c.ebx + 0x34u, c.xmm[0].u[0]);  // 0028390E movss [ebx+0x34], xmm0
    c.eax = R32(c.esi + 0x60Cu);  // 00283913 mov eax, [esi+0x60C]
    ua = c.eax;
    c.xmm[0] = c.xmm[2];  // 0028391B movaps xmm0, xmm2
    if (int32_t(ua) <= 0) goto loc_00283974;  // 0028391E jle 0x00283974
    c.ecx = R32(c.ebp + 0x4u);  // 00283920 mov ecx, [ebp+0x04]
    c.eax = 0xDu;  // 00283923 mov eax, 0x0D
    if (c.ecx <= c.eax) {  // 0028392A jnbe 0x0028392E
        c.eax = 0u;  // 0028392C xor eax, eax
    }
    c.ecx = R32(c.ebp + 0x8u);  // 0028392E mov ecx, [ebp+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 00283931 imul eax, eax, 0x38
    c.eax = c.eax + c.ecx;  // 00283934 add eax, ecx
    c.edi = c.eax;  // 00283936 mov edi, eax
    c.eax = R32(c.edi + 0x24u);  // 00283938 mov eax, [edi+0x24]
    if (c.eax == 0) {  // 0028393D jnz 0x0028394F
        CallAt(c, 0x002BFB90, 0x00283944);  // 0028393F call 0x002BFB90
        LoadSS(c, 3, R32(0x83EB20u));  // 00283944 movss xmm3, dword ptr [0x0083EB20]
        c.xmm[2] = X86Xmm{};  // 0028394C xorps xmm2, xmm2
    }
    c.edi = R32(c.edi + 0x24u);  // 0028394F mov edi, [edi+0x24]
    if (c.edi != 0) {  // 00283954 jz 0x0028395D
        LoadSS(c, 0, R32(c.edi + 0x38u));  // 00283956 movss xmm0, dword ptr [edi+0x38]
        goto loc_00283960;  // 0028395B jmp 0x00283960
    }
    c.xmm[0] = c.xmm[3];  // 0028395D movaps xmm0, xmm3
loc_00283960:
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB9Cu));  // 00283960 mulss xmm0, [0x0083EB9C]
    c.xmm[1].f[0] = float(int32_t(R32(c.esi + 0x60Cu)));  // 00283968 cvtsi2ss xmm1, [esi+0x60C]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 00283970 divss xmm0, xmm1
loc_00283974:
    W32(c.ebx + 0x38u, c.xmm[0].u[0]);  // 00283974 movss [ebx+0x38], xmm0
    c.eax = R32(c.esi + 0x608u);  // 00283979 mov eax, [esi+0x608]
    ua = c.eax;
    c.xmm[0] = c.xmm[2];  // 00283981 movaps xmm0, xmm2
    if (int32_t(ua) <= 0) goto loc_002839DA;  // 00283984 jle 0x002839DA
    c.ecx = R32(c.ebp + 0x4u);  // 00283986 mov ecx, [ebp+0x04]
    c.eax = 0xEu;  // 00283989 mov eax, 0x0E
    if (c.ecx <= c.eax) {  // 00283990 jnbe 0x00283994
        c.eax = 0u;  // 00283992 xor eax, eax
    }
    c.ecx = R32(c.ebp + 0x8u);  // 00283994 mov ecx, [ebp+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 00283997 imul eax, eax, 0x38
    c.eax = c.eax + c.ecx;  // 0028399A add eax, ecx
    c.edi = c.eax;  // 0028399C mov edi, eax
    c.eax = R32(c.edi + 0x24u);  // 0028399E mov eax, [edi+0x24]
    if (c.eax == 0) {  // 002839A3 jnz 0x002839B5
        CallAt(c, 0x002BFB90, 0x002839AA);  // 002839A5 call 0x002BFB90
        LoadSS(c, 3, R32(0x83EB20u));  // 002839AA movss xmm3, dword ptr [0x0083EB20]
        c.xmm[2] = X86Xmm{};  // 002839B2 xorps xmm2, xmm2
    }
    c.edi = R32(c.edi + 0x24u);  // 002839B5 mov edi, [edi+0x24]
    if (c.edi != 0) {  // 002839BA jz 0x002839C3
        LoadSS(c, 0, R32(c.edi + 0x38u));  // 002839BC movss xmm0, dword ptr [edi+0x38]
        goto loc_002839C6;  // 002839C1 jmp 0x002839C6
    }
    c.xmm[0] = c.xmm[3];  // 002839C3 movaps xmm0, xmm3
loc_002839C6:
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB9Cu));  // 002839C6 mulss xmm0, [0x0083EB9C]
    c.xmm[1].f[0] = float(int32_t(R32(c.esi + 0x608u)));  // 002839CE cvtsi2ss xmm1, [esi+0x608]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 002839D6 divss xmm0, xmm1
loc_002839DA:
    W32(c.ebx + 0x3Cu, c.xmm[0].u[0]);  // 002839DA movss [ebx+0x3C], xmm0
    c.eax = R32(c.esi + 0x614u);  // 002839DF mov eax, [esi+0x614]
    ua = c.eax;
    c.xmm[0] = c.xmm[2];  // 002839E7 movaps xmm0, xmm2
    if (int32_t(ua) <= 0) goto loc_00283A40;  // 002839EA jle 0x00283A40
    c.ecx = R32(c.ebp + 0x4u);  // 002839EC mov ecx, [ebp+0x04]
    c.eax = 0xFu;  // 002839EF mov eax, 0x0F
    if (c.ecx <= c.eax) {  // 002839F6 jnbe 0x002839FA
        c.eax = 0u;  // 002839F8 xor eax, eax
    }
    c.ecx = R32(c.ebp + 0x8u);  // 002839FA mov ecx, [ebp+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002839FD imul eax, eax, 0x38
    c.eax = c.eax + c.ecx;  // 00283A00 add eax, ecx
    c.edi = c.eax;  // 00283A02 mov edi, eax
    c.eax = R32(c.edi + 0x24u);  // 00283A04 mov eax, [edi+0x24]
    if (c.eax == 0) {  // 00283A09 jnz 0x00283A1B
        CallAt(c, 0x002BFB90, 0x00283A10);  // 00283A0B call 0x002BFB90
        LoadSS(c, 3, R32(0x83EB20u));  // 00283A10 movss xmm3, dword ptr [0x0083EB20]
        c.xmm[2] = X86Xmm{};  // 00283A18 xorps xmm2, xmm2
    }
    c.edi = R32(c.edi + 0x24u);  // 00283A1B mov edi, [edi+0x24]
    if (c.edi != 0) {  // 00283A20 jz 0x00283A29
        LoadSS(c, 0, R32(c.edi + 0x38u));  // 00283A22 movss xmm0, dword ptr [edi+0x38]
        goto loc_00283A2C;  // 00283A27 jmp 0x00283A2C
    }
    c.xmm[0] = c.xmm[3];  // 00283A29 movaps xmm0, xmm3
loc_00283A2C:
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB9Cu));  // 00283A2C mulss xmm0, [0x0083EB9C]
    c.xmm[1].f[0] = float(int32_t(R32(c.esi + 0x614u)));  // 00283A34 cvtsi2ss xmm1, [esi+0x614]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 00283A3C divss xmm0, xmm1
loc_00283A40:
    W32(c.ebx + 0x40u, c.xmm[0].u[0]);  // 00283A40 movss [ebx+0x40], xmm0
    c.eax = R32(c.esi + 0x610u);  // 00283A45 mov eax, [esi+0x610]
    ua = c.eax;
    c.xmm[0] = c.xmm[2];  // 00283A4D movaps xmm0, xmm2
    if (int32_t(ua) <= 0) goto loc_00283AA6;  // 00283A50 jle 0x00283AA6
    c.ecx = R32(c.ebp + 0x4u);  // 00283A52 mov ecx, [ebp+0x04]
    c.eax = 0x10u;  // 00283A55 mov eax, 0x10
    if (c.ecx <= c.eax) {  // 00283A5C jnbe 0x00283A60
        c.eax = 0u;  // 00283A5E xor eax, eax
    }
    c.ecx = R32(c.ebp + 0x8u);  // 00283A60 mov ecx, [ebp+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 00283A63 imul eax, eax, 0x38
    c.eax = c.eax + c.ecx;  // 00283A66 add eax, ecx
    c.edi = c.eax;  // 00283A68 mov edi, eax
    c.eax = R32(c.edi + 0x24u);  // 00283A6A mov eax, [edi+0x24]
    if (c.eax == 0) {  // 00283A6F jnz 0x00283A81
        CallAt(c, 0x002BFB90, 0x00283A76);  // 00283A71 call 0x002BFB90
        LoadSS(c, 3, R32(0x83EB20u));  // 00283A76 movss xmm3, dword ptr [0x0083EB20]
        c.xmm[2] = X86Xmm{};  // 00283A7E xorps xmm2, xmm2
    }
    c.edi = R32(c.edi + 0x24u);  // 00283A81 mov edi, [edi+0x24]
    if (c.edi != 0) {  // 00283A86 jz 0x00283A8F
        LoadSS(c, 0, R32(c.edi + 0x38u));  // 00283A88 movss xmm0, dword ptr [edi+0x38]
        goto loc_00283A92;  // 00283A8D jmp 0x00283A92
    }
    c.xmm[0] = c.xmm[3];  // 00283A8F movaps xmm0, xmm3
loc_00283A92:
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB9Cu));  // 00283A92 mulss xmm0, [0x0083EB9C]
    c.xmm[1].f[0] = float(int32_t(R32(c.esi + 0x610u)));  // 00283A9A cvtsi2ss xmm1, [esi+0x610]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 00283AA2 divss xmm0, xmm1
loc_00283AA6:
    c.edi = R32(c.esp + 0x20u);  // 00283AA6 mov edi, [esp+0x20]
    Push(c, 0x0u);  // 00283AAA push 0x00
    Push(c, 0x0u);  // 00283AAC push 0x00
    Push(c, c.edi);  // 00283AAE push edi
    W32(c.ebx + 0x44u, c.xmm[0].u[0]);  // 00283AAF movss [ebx+0x44], xmm0
    CallAt(c, 0x002C3E60, 0x00283AB9);  // 00283AB4 call 0x002C3E60
    SetLow16(c.eax, uint32_t(R16(c.edi + 0x18u)));  // 00283AB9 mov ax, word ptr [edi+0x18]
    c.esp = c.esp + 0xCu;  // 00283ABD add esp, 0x0C
    ua = (c.eax & 0xFFFF);
    W32(0x928588u, c.edi);  // 00283AC3 mov [0x00928588], edi
    if (ua == 0) {  // 00283AC9 jnz 0x00283AE5
        Push(c, c.edi);  // 00283ACB push edi
        c.eax = 0u;  // 00283ACC xor eax, eax
        CallAt(c, 0x002C3ED0, 0x00283AD3);  // 00283ACE call 0x002C3ED0
        LoadSS(c, 3, R32(0x83EB20u));  // 00283AD3 movss xmm3, dword ptr [0x0083EB20]
        c.xmm[2] = X86Xmm{};  // 00283ADB xorps xmm2, xmm2
        c.esp = c.esp + 0x4u;  // 00283ADE add esp, 0x04
        c.ecx = c.eax;  // 00283AE1 mov ecx, eax
        goto loc_00283AF4;  // 00283AE3 jmp 0x00283AF4
    }
    c.eax = (c.eax & 0xFFFF);  // 00283AE5 movzx eax, ax
    c.ecx = c.eax + c.eax * 2;  // 00283AE8 lea ecx, [eax+eax*2]
    c.ecx = c.ecx << 4u;  // 00283AEB shl ecx, 0x04
    c.ecx = c.ecx + 0x965CF0u;  // 00283AEE add ecx, 0x965CF0
loc_00283AF4:
    LoadSS(c, 1, R32(0x83EB4Cu));  // 00283AF4 movss xmm1, dword ptr [0x0083EB4C]
    c.xmm[0] = c.xmm[3];  // 00283AFC movaps xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x24u);  // 00283AFF subss xmm0, [ecx+0x24]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00283B04 movss [esp+0x14], xmm0
    c.eax = R32(c.esp + 0x14u);  // 00283B0A mov eax, [esp+0x14]
    c.eax = c.eax & 0x7FFFFFFFu;  // 00283B0E and eax, 0x7FFFFFFF
    W32(c.esp + 0x14u, c.eax);  // 00283B13 mov [esp+0x14], eax
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00283B17 movss xmm0, dword ptr [esp+0x14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00283B1D mulss xmm0, xmm2
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.ecx + 0x20u, c.xmm[3].u[0]);  // 00283B24 movss [ecx+0x20], xmm3
    W32(c.ecx + 0x1Cu, c.xmm[0].u[0]);  // 00283B29 movss [ecx+0x1C], xmm0
    if (fa > fb) {  // 00283B2E jbe 0x00283B3C
        W32(c.ecx + 0x1Cu, c.xmm[2].u[0]);  // 00283B30 movss [ecx+0x1C], xmm2
        W32(c.ecx + 0x24u, c.xmm[3].u[0]);  // 00283B35 movss [ecx+0x24], xmm3
        goto loc_00283B4F;  // 00283B3A jmp 0x00283B4F
    }
    LoadSS(c, 0, R32(c.ecx + 0x24u));  // 00283B3C movss xmm0, dword ptr [ecx+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 00283B44 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00283B4F;  // 00283B48 jp 0x00283B4F
    W32(c.ecx + 0x24u, c.xmm[1].u[0]);  // 00283B4A movss [ecx+0x24], xmm1
loc_00283B4F:
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00283B4F or ebx, 0xFFFFFFFF
    Push(c, 0x0u);  // 00283B52 push 0x00
    c.eax = 0u;  // 00283B54 xor eax, eax
    W32(c.ecx + 0x28u, c.xmm[3].u[0]);  // 00283B56 movss [ecx+0x28], xmm3
    W16(c.ecx + 0x2u, uint16_t((c.ebx & 0xFFFF)));  // 00283B5B mov word ptr [ecx+0x02], bx
    W16(c.ecx, uint16_t(0x0u));  // 00283B5F mov word ptr [ecx], 0x00
    CallAt(c, 0x002CF220, 0x00283B69);  // 00283B64 call 0x002CF220
    Push(c, 0x0u);  // 00283B69 push 0x00
    Push(c, 0x0u);  // 00283B6B push 0x00
    CallAt(c, 0x002BE5A0, 0x00283B72);  // 00283B6D call 0x002BE5A0
    c.esp = c.esp + 0xCu;  // 00283B72 add esp, 0x0C
    c.edx = 0u;  // 00283B75 xor edx, edx
    CallAt(c, 0x002AEBF0, 0x00283B7C);  // 00283B77 call 0x002AEBF0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 00283B7C mov al, byte ptr [esp+0x13]
    ua = (c.eax & 0xFF);
    W32(c.esp + 0x40u, c.edi);  // 00283B82 mov [esp+0x40], edi
    if (ua == 0) goto loc_00283C5F;  // 00283B86 jz 0x00283C5F
    c.edi = R32(c.esp + 0x2Cu);  // 00283B8C mov edi, [esp+0x2C]
    Push(c, 0x0u);  // 00283B90 push 0x00
    Push(c, 0x0u);  // 00283B92 push 0x00
    Push(c, c.edi);  // 00283B94 push edi
    CallAt(c, 0x002C3E60, 0x00283B9A);  // 00283B95 call 0x002C3E60
    SetLow16(c.eax, uint32_t(R16(c.edi + 0x18u)));  // 00283B9A mov ax, word ptr [edi+0x18]
    c.esp = c.esp + 0xCu;  // 00283B9E add esp, 0x0C
    ua = (c.eax & 0xFFFF);
    W32(0x928588u, c.edi);  // 00283BA4 mov [0x00928588], edi
    if (ua == 0) {  // 00283BAA jnz 0x00283BBB
        Push(c, c.edi);  // 00283BAC push edi
        c.eax = 0u;  // 00283BAD xor eax, eax
        CallAt(c, 0x002C3ED0, 0x00283BB4);  // 00283BAF call 0x002C3ED0
        c.esp = c.esp + 0x4u;  // 00283BB4 add esp, 0x04
        c.ecx = c.eax;  // 00283BB7 mov ecx, eax
        goto loc_00283BCA;  // 00283BB9 jmp 0x00283BCA
    }
    c.eax = (c.eax & 0xFFFF);  // 00283BBB movzx eax, ax
    c.ecx = c.eax + c.eax * 2;  // 00283BBE lea ecx, [eax+eax*2]
    c.ecx = c.ecx << 4u;  // 00283BC1 shl ecx, 0x04
    c.ecx = c.ecx + 0x965CF0u;  // 00283BC4 add ecx, 0x965CF0
loc_00283BCA:
    LoadSS(c, 1, R32(0x83EB20u));  // 00283BCA movss xmm1, dword ptr [0x0083EB20]
    c.xmm[2] = X86Xmm{};  // 00283BD2 xorps xmm2, xmm2
    LoadSS(c, 3, R32(0x83EB4Cu));  // 00283BD5 movss xmm3, dword ptr [0x0083EB4C]
    c.xmm[0] = c.xmm[1];  // 00283BDD movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x24u);  // 00283BE0 subss xmm0, [ecx+0x24]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00283BE5 movss [esp+0x14], xmm0
    c.edx = R32(c.esp + 0x14u);  // 00283BEB mov edx, [esp+0x14]
    c.edx = c.edx & 0x7FFFFFFFu;  // 00283BEF and edx, 0x7FFFFFFF
    W32(c.esp + 0x14u, c.edx);  // 00283BF5 mov [esp+0x14], edx
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00283BF9 movss xmm0, dword ptr [esp+0x14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00283BFF mulss xmm0, xmm2
    fa = c.xmm[3].f[0]; fb = c.xmm[0].f[0];
    W32(c.ecx + 0x20u, c.xmm[1].u[0]);  // 00283C06 movss [ecx+0x20], xmm1
    W32(c.ecx + 0x1Cu, c.xmm[0].u[0]);  // 00283C0B movss [ecx+0x1C], xmm0
    if (fa > fb) {  // 00283C10 jbe 0x00283C1E
        W32(c.ecx + 0x1Cu, c.xmm[2].u[0]);  // 00283C12 movss [ecx+0x1C], xmm2
        W32(c.ecx + 0x24u, c.xmm[1].u[0]);  // 00283C17 movss [ecx+0x24], xmm1
        goto loc_00283C31;  // 00283C1C jmp 0x00283C31
    }
    LoadSS(c, 0, R32(c.ecx + 0x24u));  // 00283C1E movss xmm0, dword ptr [ecx+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 00283C26 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00283C31;  // 00283C2A jp 0x00283C31
    W32(c.ecx + 0x24u, c.xmm[3].u[0]);  // 00283C2C movss [ecx+0x24], xmm3
loc_00283C31:
    Push(c, 0x0u);  // 00283C31 push 0x00
    c.eax = 0u;  // 00283C33 xor eax, eax
    W32(c.ecx + 0x28u, c.xmm[1].u[0]);  // 00283C35 movss [ecx+0x28], xmm1
    W16(c.ecx + 0x2u, uint16_t((c.ebx & 0xFFFF)));  // 00283C3A mov word ptr [ecx+0x02], bx
    W16(c.ecx, uint16_t(0x0u));  // 00283C3E mov word ptr [ecx], 0x00
    CallAt(c, 0x002CF220, 0x00283C48);  // 00283C43 call 0x002CF220
    Push(c, 0x0u);  // 00283C48 push 0x00
    Push(c, 0x0u);  // 00283C4A push 0x00
    CallAt(c, 0x002BE5A0, 0x00283C51);  // 00283C4C call 0x002BE5A0
    c.esp = c.esp + 0xCu;  // 00283C51 add esp, 0x0C
    c.edx = 0u;  // 00283C54 xor edx, edx
    CallAt(c, 0x002AEBF0, 0x00283C5B);  // 00283C56 call 0x002AEBF0
    W32(c.esp + 0x50u, c.edi);  // 00283C5B mov [esp+0x50], edi
loc_00283C5F:
    c.eax = R32(c.esi + 0x88u);  // 00283C5F mov eax, [esi+0x88]
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_00283CCC;  // 00283C68 jz 0x00283CCC
    c.ecx = R32(c.ebp + 0x4u);  // 00283C6A mov ecx, [ebp+0x04]
    c.eax = 0x17u;  // 00283C6D mov eax, 0x17
    if (c.ecx <= c.eax) {  // 00283C74 jnbe 0x00283C78
        c.eax = 0u;  // 00283C76 xor eax, eax
    }
    c.ecx = R32(c.ebp + 0x8u);  // 00283C78 mov ecx, [ebp+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 00283C7B imul eax, eax, 0x38
    c.eax = c.eax + c.ecx;  // 00283C7E add eax, ecx
    c.edi = c.eax;  // 00283C80 mov edi, eax
    if (uint32_t(R16(c.edi + 0x20u)) != 0x0u) {  // 00283C87 jz 0x00283C93
        c.eax = 0u;  // 00283C89 xor eax, eax
        SetLow8(c.eax, uint32_t(R8(c.edi + 0x34u)));  // 00283C8B mov al, byte ptr [edi+0x34]
        c.eax = c.eax & 0x1u;  // 00283C8E and eax, 0x01
        goto loc_00283CB2;  // 00283C91 jmp 0x00283CB2
    }
    c.eax = R32(c.edi + 0x24u);  // 00283C93 mov eax, [edi+0x24]
    if (c.eax == 0) {  // 00283C98 jnz 0x00283C9F
        CallAt(c, 0x002BFB90, 0x00283C9F);  // 00283C9A call 0x002BFB90
    }
    c.edi = R32(c.edi + 0x24u);  // 00283C9F mov edi, [edi+0x24]
    if (c.edi != 0) {  // 00283CA4 jz 0x00283CAD
        SetLow8(c.eax, uint32_t(R8(c.edi + 0x34u)));  // 00283CA6 mov al, byte ptr [edi+0x34]
        SetLow8(c.eax, (c.eax & 0xFF) & 0x1u);  // 00283CA9 and al, 0x01
        goto loc_00283CAF;  // 00283CAB jmp 0x00283CAF
    }
    SetLow8(c.eax, 0u);  // 00283CAD xor al, al
loc_00283CAF:
    c.eax = (c.eax & 0xFF);  // 00283CAF movzx eax, al
loc_00283CB2:
    if (c.eax == 0) goto loc_00283CCC;  // 00283CB4 jz 0x00283CCC
    c.ecx = R32(c.esi + 0x88u);  // 00283CB6 mov ecx, [esi+0x88]
    Push(c, c.ecx);  // 00283CBC push ecx
    Push(c, 0x8388D8u);  // 00283CBD push 0x8388D8
    Push(c, 0x1u);  // 00283CC2 push 0x01
    CallAt(c, 0x002938F0, 0x00283CC9);  // 00283CC4 call 0x002938F0
    c.esp = c.esp + 0xCu;  // 00283CC9 add esp, 0x0C
loc_00283CCC:
    c.edx = R32(c.esi + 0x8Cu);  // 00283CCC mov edx, [esi+0x8C]
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_00283D39;  // 00283CD5 jz 0x00283D39
    c.ecx = R32(c.ebp + 0x4u);  // 00283CD7 mov ecx, [ebp+0x04]
    c.eax = 0x18u;  // 00283CDA mov eax, 0x18
    if (c.ecx <= c.eax) {  // 00283CE1 jnbe 0x00283CE5
        c.eax = 0u;  // 00283CE3 xor eax, eax
    }
    c.ecx = R32(c.ebp + 0x8u);  // 00283CE5 mov ecx, [ebp+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 00283CE8 imul eax, eax, 0x38
    c.eax = c.eax + c.ecx;  // 00283CEB add eax, ecx
    c.edi = c.eax;  // 00283CED mov edi, eax
    if (uint32_t(R16(c.edi + 0x20u)) != 0x0u) {  // 00283CF4 jz 0x00283D00
        c.eax = 0u;  // 00283CF6 xor eax, eax
        SetLow8(c.eax, uint32_t(R8(c.edi + 0x34u)));  // 00283CF8 mov al, byte ptr [edi+0x34]
        c.eax = c.eax & 0x1u;  // 00283CFB and eax, 0x01
        goto loc_00283D1F;  // 00283CFE jmp 0x00283D1F
    }
    c.eax = R32(c.edi + 0x24u);  // 00283D00 mov eax, [edi+0x24]
    if (c.eax == 0) {  // 00283D05 jnz 0x00283D0C
        CallAt(c, 0x002BFB90, 0x00283D0C);  // 00283D07 call 0x002BFB90
    }
    c.edi = R32(c.edi + 0x24u);  // 00283D0C mov edi, [edi+0x24]
    if (c.edi != 0) {  // 00283D11 jz 0x00283D1A
        SetLow8(c.eax, uint32_t(R8(c.edi + 0x34u)));  // 00283D13 mov al, byte ptr [edi+0x34]
        SetLow8(c.eax, (c.eax & 0xFF) & 0x1u);  // 00283D16 and al, 0x01
        goto loc_00283D1C;  // 00283D18 jmp 0x00283D1C
    }
    SetLow8(c.eax, 0u);  // 00283D1A xor al, al
loc_00283D1C:
    c.eax = (c.eax & 0xFF);  // 00283D1C movzx eax, al
loc_00283D1F:
    if (c.eax == 0) goto loc_00283D39;  // 00283D21 jz 0x00283D39
    c.eax = R32(c.esi + 0x8Cu);  // 00283D23 mov eax, [esi+0x8C]
    Push(c, c.eax);  // 00283D29 push eax
    Push(c, 0x8388D8u);  // 00283D2A push 0x8388D8
    Push(c, 0x1u);  // 00283D2F push 0x01
    CallAt(c, 0x002938F0, 0x00283D36);  // 00283D31 call 0x002938F0
    c.esp = c.esp + 0xCu;  // 00283D36 add esp, 0x0C
loc_00283D39:
    c.eax = R32(c.esp + 0x28u);  // 00283D39 mov eax, [esp+0x28]
    if (c.eax == c.ebx) goto loc_00283D68;  // 00283D3F jz 0x00283D68
    if (int32_t(c.eax) < 0) goto loc_00283D56;  // 00283D43 jl 0x00283D56
    if (int32_t(c.eax) >= int32_t(0x63u)) goto loc_00283D56;  // 00283D48 jnl 0x00283D56
    c.ecx = R32(0x95F638u);  // 00283D4A mov ecx, [0x0095F638]
    c.ecx = R32(c.ecx + c.eax * 4 + 0x38u);  // 00283D50 mov ecx, [ecx+eax*4+0x38]
    goto loc_00283D58;  // 00283D54 jmp 0x00283D58
loc_00283D56:
    c.ecx = 0u;  // 00283D56 xor ecx, ecx
loc_00283D58:
    Push(c, 0xA0u);  // 00283D58 push 0xA0
    Push(c, 0x10u);  // 00283D5D push 0x10
    CallAt(c, 0x0028C0F0, 0x00283D64);  // 00283D5F call 0x0028C0F0
    if (c.eax != 0) goto loc_00283D77;  // 00283D66 jnz 0x00283D77
loc_00283D68:
    Push(c, 0xA0u);  // 00283D68 push 0xA0
    Push(c, 0x10u);  // 00283D6D push 0x10
    CallAt(c, 0x00042C50, 0x00283D74);  // 00283D6F call 0x00042C50
    c.esp = c.esp + 0x8u;  // 00283D74 add esp, 0x08
loc_00283D77:
    c.esi = c.eax;  // 00283D77 mov esi, eax
    if (c.esi != 0) {  // 00283D7B jz 0x00283D8A
        c.eax = R32(c.esp + 0x28u);  // 00283D7D mov eax, [esp+0x28]
        CallAt(c, 0x0023AFF0, 0x00283D86);  // 00283D81 call 0x0023AFF0
        c.esi = c.eax;  // 00283D86 mov esi, eax
        goto loc_00283D8C;  // 00283D88 jmp 0x00283D8C
    }
    c.esi = 0u;  // 00283D8A xor esi, esi
loc_00283D8C:
    c.edx = R32(c.esp + 0x24u);  // 00283D8C mov edx, [esp+0x24]
    c.eax = R32(c.esp + 0x20u);  // 00283D90 mov eax, [esp+0x20]
    Push(c, c.esi);  // 00283D94 push esi
    Push(c, c.edx);  // 00283D95 push edx
    c.ecx = 0u;  // 00283D96 xor ecx, ecx
    c.edx = c.esp + 0x3Cu;  // 00283D98 lea edx, [esp+0x3C]
    CallAt(c, 0x00245FF0, 0x00283DA1);  // 00283D9C call 0x00245FF0
    c.eax = R32(c.esp + 0x24u);  // 00283DA1 mov eax, [esp+0x24]
    W32(c.eax, c.esi);  // 00283DA5 mov [eax], esi
    c.esi = c.eax + 0x68u;  // 00283DA7 lea esi, [eax+0x68]
    c.eax = R32(c.esp + 0x20u);  // 00283DAA mov eax, [esp+0x20]
    c.ecx = R32(c.eax + 0x18u);  // 00283DAE mov ecx, [eax+0x18]
    Push(c, 0x17u);  // 00283DB1 push 0x17
    Push(c, c.ecx);  // 00283DB3 push ecx
    Push(c, c.esi);  // 00283DB4 push esi
    CallAt(c, 0x001EED80, 0x00283DBA);  // 00283DB5 call 0x001EED80
    c.edi = R32(c.esp + 0x2Cu);  // 00283DBA mov edi, [esp+0x2C]
    W8(c.esi + 0x17u, uint8_t(0x0u));  // 00283DBE mov byte ptr [esi+0x17], 0x00
    c.esi = R32(c.esp + 0x30u);  // 00283DC2 mov esi, [esp+0x30]
    c.esp = c.esp + 0x14u;  // 00283DC6 add esp, 0x14
loc_00283DC9:
    c.eax = R32(c.edi + 0x57Cu);  // 00283DC9 mov eax, [edi+0x57C]
    if (uint32_t(R8(c.eax)) != 0x0u) {  // 00283DD2 jz 0x00283DF9
        c.edx = R32(0x95F638u);  // 00283DD4 mov edx, [0x0095F638]
        c.ecx = R32(c.edx + 0x34u);  // 00283DDA mov ecx, [edx+0x34]
        Push(c, c.ecx);  // 00283DDD push ecx
        c.ecx = R32(0x95F6ACu);  // 00283DDE mov ecx, [0x0095F6AC]
        c.edx = c.esp + 0x18u;  // 00283DE4 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00283DE8 push edx
        Push(c, c.ecx);  // 00283DE9 push ecx
        CallAt(c, 0x00241F40, 0x00283DEF);  // 00283DEA call 0x00241F40
        c.edx = R32(c.esp + 0x14u);  // 00283DEF mov edx, [esp+0x14]
        W32(c.esi + 0x98u, c.edx);  // 00283DF3 mov [esi+0x98], edx
    }
    c.eax = R32(c.edi + 0x580u);  // 00283DF9 mov eax, [edi+0x580]
    if (uint32_t(R8(c.eax)) != 0x0u) {  // 00283E02 jz 0x00283E2B
        c.ecx = R32(0x95F638u);  // 00283E04 mov ecx, [0x0095F638]
        c.edx = R32(c.ecx + 0x34u);  // 00283E0A mov edx, [ecx+0x34]
        Push(c, c.edx);  // 00283E0D push edx
        c.edx = R32(0x95F6ACu);  // 00283E0E mov edx, [0x0095F6AC]
        c.ecx = c.esp + 0x18u;  // 00283E14 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00283E18 push ecx
        Push(c, c.edx);  // 00283E19 push edx
        CallAt(c, 0x00241F40, 0x00283E1F);  // 00283E1A call 0x00241F40
        c.eax = R32(c.esp + 0x14u);  // 00283E1F mov eax, [esp+0x14]
        W32(c.esi + 0x9Cu, c.eax);  // 00283E23 mov [esi+0x9C], eax
        goto loc_00283E37;  // 00283E29 jmp 0x00283E37
    }
    c.ecx = R32(c.esi + 0x98u);  // 00283E2B mov ecx, [esi+0x98]
    W32(c.esi + 0x9Cu, c.ecx);  // 00283E31 mov [esi+0x9C], ecx
loc_00283E37:
    c.ebx = R32(c.esp + 0x30u);  // 00283E37 mov ebx, [esp+0x30]
    c.edx = R32(c.ebx + 0x14u);  // 00283E3B mov edx, [ebx+0x14]
    CallAt(c, 0x0023EC30, 0x00283E43);  // 00283E3E call 0x0023EC30
    W32(c.esi + 0xA0u, c.eax);  // 00283E43 mov [esi+0xA0], eax
    c.edx = R32(c.ebx + 0x14u);  // 00283E49 mov edx, [ebx+0x14]
    Push(c, c.edx);  // 00283E4C push edx
    Push(c, 0x8388CCu);  // 00283E4D push 0x8388CC
    CallAt(c, 0x002A93D0, 0x00283E57);  // 00283E52 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 00283E57 add esp, 0x08
    c.edx = c.eax;  // 00283E5A mov edx, eax
    CallAt(c, 0x0023EC30, 0x00283E61);  // 00283E5C call 0x0023EC30
    W32(c.esi + 0xA4u, c.eax);  // 00283E61 mov [esi+0xA4], eax
    c.edx = R32(c.ebx + 0x18u);  // 00283E67 mov edx, [ebx+0x18]
    CallAt(c, 0x0023EC30, 0x00283E6F);  // 00283E6A call 0x0023EC30
    W32(c.esi + 0xA8u, c.eax);  // 00283E6F mov [esi+0xA8], eax
    c.edx = R32(c.edi + 0x4BCu);  // 00283E75 mov edx, [edi+0x4BC]
    if (uint32_t(R8(c.edx)) != 0x0u) {  // 00283E7E jz 0x00283E8B
        CallAt(c, 0x0023EC30, 0x00283E85);  // 00283E80 call 0x0023EC30
        W32(c.esi + 0xB8u, c.eax);  // 00283E85 mov [esi+0xB8], eax
    }
    c.edx = R32(c.edi + 0x4C0u);  // 00283E8B mov edx, [edi+0x4C0]
    if (uint32_t(R8(c.edx)) != 0x0u) {  // 00283E94 jz 0x00283EA1
        CallAt(c, 0x0023EC30, 0x00283E9B);  // 00283E96 call 0x0023EC30
        W32(c.esi + 0xBCu, c.eax);  // 00283E9B mov [esi+0xBC], eax
    }
    c.edx = R32(c.edi + 0x634u);  // 00283EA1 mov edx, [edi+0x634]
    if (uint32_t(R8(c.edx)) != 0x0u) {  // 00283EAA jz 0x00283EB7
        CallAt(c, 0x0023EC30, 0x00283EB1);  // 00283EAC call 0x0023EC30
        W32(c.esi + 0xC0u, c.eax);  // 00283EB1 mov [esi+0xC0], eax
    }
    c.edx = R32(c.edi + 0x584u);  // 00283EB7 mov edx, [edi+0x584]
    if (uint32_t(R8(c.edx)) != 0x0u) {  // 00283EC0 jz 0x00283ECD
        CallAt(c, 0x0023EC30, 0x00283EC7);  // 00283EC2 call 0x0023EC30
        W32(c.esi + 0xACu, c.eax);  // 00283EC7 mov [esi+0xAC], eax
    }
    c.edx = R32(c.edi + 0x58Cu);  // 00283ECD mov edx, [edi+0x58C]
    if (uint32_t(R8(c.edx)) != 0x0u) {  // 00283ED6 jz 0x00283EE3
        CallAt(c, 0x0023EC30, 0x00283EDD);  // 00283ED8 call 0x0023EC30
        W32(c.esi + 0xB0u, c.eax);  // 00283EDD mov [esi+0xB0], eax
    }
    c.ecx = R32(0x929B4Cu);  // 00283EE3 mov ecx, [0x00929B4C]
    ua = c.ecx;
    c.eax = R32(c.edi + 0xCu);  // 00283EEB mov eax, [edi+0x0C]
    if (ua == 0) goto loc_00283F38;  // 00283EEE jz 0x00283F38
    c.edx = R32(c.ecx + 0x20u);  // 00283EF0 mov edx, [ecx+0x20]
    if (c.edx == 0) goto loc_00283F38;  // 00283EF5 jz 0x00283F38
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_00283F38;  // 00283EFA jz 0x00283F38
    SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 00283EFC mov dl, byte ptr [eax+0x01]
    if ((c.edx & 0xFF) == 0) goto loc_00283F38;  // 00283F01 jz 0x00283F38
    c.edi = R32(0x95F5D8u);  // 00283F03 mov edi, [0x0095F5D8]
    c.esi = c.eax;  // 00283F09 mov esi, eax
    CallAt(c, 0x00024440, 0x00283F10);  // 00283F0B call 0x00024440
    Push(c, c.eax);  // 00283F10 push eax
    c.eax = c.edi;  // 00283F11 mov eax, edi
    CallAt(c, 0x002984F0, 0x00283F18);  // 00283F13 call 0x002984F0
    if (c.eax == 0) goto loc_00283F28;  // 00283F1A jz 0x00283F28
    c.esi = R32(c.eax + 0x8u);  // 00283F1C mov esi, [eax+0x08]
    if (c.esi != 0) goto loc_00283F28;  // 00283F21 jnz 0x00283F28
    c.esi = 0x8379B4u;  // 00283F23 mov esi, 0x8379B4
loc_00283F28:
    c.ecx = R32(0x929B4Cu);  // 00283F28 mov ecx, [0x00929B4C]
    c.edi = R32(c.esp + 0x18u);  // 00283F2E mov edi, [esp+0x18]
    c.eax = c.esi;  // 00283F32 mov eax, esi
    c.esi = R32(c.esp + 0x1Cu);  // 00283F34 mov esi, [esp+0x1C]
loc_00283F38:
    ua = c.eax;
    W32(c.esi + 0x8Cu, c.eax);  // 00283F3A mov [esi+0x8C], eax
    if (ua != 0) goto loc_00283F74;  // 00283F40 jnz 0x00283F74
    c.eax = R32(0x949984u);  // 00283F42 mov eax, [0x00949984]
    if (c.eax == 0) goto loc_00283F6B;  // 00283F49 jz 0x00283F6B
    c.eax = R32(0x9491A4u);  // 00283F4B mov eax, [0x009491A4]
    if (c.eax == 0) goto loc_00283F6B;  // 00283F52 jz 0x00283F6B
    c.eax = R32(c.edi + 0xCu);  // 00283F54 mov eax, [edi+0x0C]
    c.edx = R32(c.edi + 0x8u);  // 00283F57 mov edx, [edi+0x08]
    Push(c, c.eax);  // 00283F5A push eax
    Push(c, c.edx);  // 00283F5B push edx
    Push(c, 0x838898u);  // 00283F5C push 0x838898
    Push(c, 0x7u);  // 00283F61 push 0x07
    CallAt(c, 0x002938F0, 0x00283F68);  // 00283F63 call 0x002938F0
    c.esp = c.esp + 0x10u;  // 00283F68 add esp, 0x10
loc_00283F6B:
    c.eax = R32(c.edi + 0xCu);  // 00283F6B mov eax, [edi+0x0C]
    W32(c.esi + 0x8Cu, c.eax);  // 00283F6E mov [esi+0x8C], eax
loc_00283F74:
    ua = c.ecx;
    c.eax = R32(c.edi + 0x90u);  // 00283F76 mov eax, [edi+0x90]
    if (ua == 0) goto loc_00283FC6;  // 00283F7C jz 0x00283FC6
    c.edx = R32(c.ecx + 0x20u);  // 00283F7E mov edx, [ecx+0x20]
    if (c.edx == 0) goto loc_00283FC6;  // 00283F83 jz 0x00283FC6
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_00283FC6;  // 00283F88 jz 0x00283FC6
    SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 00283F8A mov dl, byte ptr [eax+0x01]
    if ((c.edx & 0xFF) == 0) goto loc_00283FC6;  // 00283F8F jz 0x00283FC6
    c.edi = R32(0x95F5D8u);  // 00283F91 mov edi, [0x0095F5D8]
    c.esi = c.eax;  // 00283F97 mov esi, eax
    CallAt(c, 0x00024440, 0x00283F9E);  // 00283F99 call 0x00024440
    Push(c, c.eax);  // 00283F9E push eax
    c.eax = c.edi;  // 00283F9F mov eax, edi
    CallAt(c, 0x002984F0, 0x00283FA6);  // 00283FA1 call 0x002984F0
    if (c.eax == 0) goto loc_00283FB6;  // 00283FA8 jz 0x00283FB6
    c.esi = R32(c.eax + 0x8u);  // 00283FAA mov esi, [eax+0x08]
    if (c.esi != 0) goto loc_00283FB6;  // 00283FAF jnz 0x00283FB6
    c.esi = 0x8379B4u;  // 00283FB1 mov esi, 0x8379B4
loc_00283FB6:
    c.ecx = R32(0x929B4Cu);  // 00283FB6 mov ecx, [0x00929B4C]
    c.edi = R32(c.esp + 0x18u);  // 00283FBC mov edi, [esp+0x18]
    c.eax = c.esi;  // 00283FC0 mov eax, esi
    c.esi = R32(c.esp + 0x1Cu);  // 00283FC2 mov esi, [esp+0x1C]
loc_00283FC6:
    ua = c.eax;
    W32(c.esi + 0x90u, c.eax);  // 00283FC8 mov [esi+0x90], eax
    if (ua != 0) goto loc_00284008;  // 00283FCE jnz 0x00284008
    c.eax = R32(0x949984u);  // 00283FD0 mov eax, [0x00949984]
    if (c.eax == 0) goto loc_00283FFC;  // 00283FD7 jz 0x00283FFC
    c.eax = R32(0x9491A4u);  // 00283FD9 mov eax, [0x009491A4]
    if (c.eax == 0) goto loc_00283FFC;  // 00283FE0 jz 0x00283FFC
    c.edx = R32(c.edi + 0x90u);  // 00283FE2 mov edx, [edi+0x90]
    c.eax = R32(c.edi + 0x8u);  // 00283FE8 mov eax, [edi+0x08]
    Push(c, c.edx);  // 00283FEB push edx
    Push(c, c.eax);  // 00283FEC push eax
    Push(c, 0x838868u);  // 00283FED push 0x838868
    Push(c, 0x7u);  // 00283FF2 push 0x07
    CallAt(c, 0x002938F0, 0x00283FF9);  // 00283FF4 call 0x002938F0
    c.esp = c.esp + 0x10u;  // 00283FF9 add esp, 0x10
loc_00283FFC:
    c.edx = R32(c.edi + 0x90u);  // 00283FFC mov edx, [edi+0x90]
    W32(c.esi + 0x90u, c.edx);  // 00284002 mov [esi+0x90], edx
loc_00284008:
    ua = c.ecx;
    c.eax = R32(c.edi + 0x10u);  // 0028400A mov eax, [edi+0x10]
    if (ua == 0) goto loc_00284051;  // 0028400D jz 0x00284051
    c.edx = R32(c.ecx + 0x20u);  // 0028400F mov edx, [ecx+0x20]
    if (c.edx == 0) goto loc_00284051;  // 00284014 jz 0x00284051
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_00284051;  // 00284019 jz 0x00284051
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 0028401B mov cl, byte ptr [eax+0x01]
    if ((c.ecx & 0xFF) == 0) goto loc_00284051;  // 00284020 jz 0x00284051
    c.edi = R32(0x95F5D8u);  // 00284022 mov edi, [0x0095F5D8]
    c.esi = c.eax;  // 00284028 mov esi, eax
    CallAt(c, 0x00024440, 0x0028402F);  // 0028402A call 0x00024440
    Push(c, c.eax);  // 0028402F push eax
    c.eax = c.edi;  // 00284030 mov eax, edi
    CallAt(c, 0x002984F0, 0x00284037);  // 00284032 call 0x002984F0
    if (c.eax == 0) goto loc_00284047;  // 00284039 jz 0x00284047
    c.esi = R32(c.eax + 0x8u);  // 0028403B mov esi, [eax+0x08]
    if (c.esi != 0) goto loc_00284047;  // 00284040 jnz 0x00284047
    c.esi = 0x8379B4u;  // 00284042 mov esi, 0x8379B4
loc_00284047:
    c.edi = R32(c.esp + 0x18u);  // 00284047 mov edi, [esp+0x18]
    c.eax = c.esi;  // 0028404B mov eax, esi
    c.esi = R32(c.esp + 0x1Cu);  // 0028404D mov esi, [esp+0x1C]
loc_00284051:
    ua = c.eax;
    W32(c.esi + 0x94u, c.eax);  // 00284053 mov [esi+0x94], eax
    if (ua != 0) goto loc_0028408D;  // 00284059 jnz 0x0028408D
    c.eax = R32(0x949984u);  // 0028405B mov eax, [0x00949984]
    if (c.eax == 0) goto loc_00284084;  // 00284062 jz 0x00284084
    c.eax = R32(0x9491A4u);  // 00284064 mov eax, [0x009491A4]
    if (c.eax == 0) goto loc_00284084;  // 0028406B jz 0x00284084
    c.eax = R32(c.edi + 0x10u);  // 0028406D mov eax, [edi+0x10]
    c.ecx = R32(c.edi + 0x8u);  // 00284070 mov ecx, [edi+0x08]
    Push(c, c.eax);  // 00284073 push eax
    Push(c, c.ecx);  // 00284074 push ecx
    Push(c, 0x83882Cu);  // 00284075 push 0x83882C
    Push(c, 0x7u);  // 0028407A push 0x07
    CallAt(c, 0x002938F0, 0x00284081);  // 0028407C call 0x002938F0
    c.esp = c.esp + 0x10u;  // 00284081 add esp, 0x10
loc_00284084:
    c.edx = R32(c.edi + 0x10u);  // 00284084 mov edx, [edi+0x10]
    W32(c.esi + 0x94u, c.edx);  // 00284087 mov [esi+0x94], edx
loc_0028408D:
    c.esi = c.esp + 0x78u;  // 0028408D lea esi, [esp+0x78]
    c.edi = 0x4u;  // 00284091 mov edi, 0x04
loc_00284096:
    c.esi = c.esi - 0x10u;  // 00284096 sub esi, 0x10
    c.ecx = c.esi;  // 00284099 mov ecx, esi
    CallAt(c, 0x0011D640, 0x002840A0);  // 0028409B call 0x0011D640
    c.edi = c.edi - 1u;  // 002840A0 dec edi
    if (c.edi != 0) goto loc_00284096;  // 002840A1 jnz 0x00284096
    c.edi = Pop(c);  // 002840A3 pop edi
    c.esi = Pop(c);  // 002840A4 pop esi
    c.ebp = Pop(c);  // 002840A5 pop ebp
    c.ebx = Pop(c);  // 002840A6 pop ebx
    c.esp = c.esp + 0x168u;  // 002840A7 add esp, 0x168
    return Ret(c);  // 002840AD ret
loc_002840AE:
    c.esi = c.esp + 0x78u;  // 002840AE lea esi, [esp+0x78]
    c.edi = 0x4u;  // 002840B2 mov edi, 0x04
    goto loc_002840C0;  // 002840B7 jmp 0x002840C0
loc_002840C0:
    c.esi = c.esi - 0x10u;  // 002840C0 sub esi, 0x10
    c.ecx = c.esi;  // 002840C3 mov ecx, esi
    CallAt(c, 0x0011D640, 0x002840CA);  // 002840C5 call 0x0011D640
    c.edi = c.edi - 1u;  // 002840CA dec edi
    if (c.edi != 0) goto loc_002840C0;  // 002840CB jnz 0x002840C0
    c.edi = Pop(c);  // 002840CD pop edi
    c.esi = Pop(c);  // 002840CE pop esi
    c.ebp = Pop(c);  // 002840CF pop ebp
    c.ebx = Pop(c);  // 002840D0 pop ebx
    c.esp = c.esp + 0x168u;  // 002840D1 add esp, 0x168
    return Ret(c);  // 002840D7 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002832B0) { decomp::CG_RegisterWeapon(ctx); }
