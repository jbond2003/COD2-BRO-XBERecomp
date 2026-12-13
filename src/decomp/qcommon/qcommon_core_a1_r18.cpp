// qcommon / core, agent 1 round 18: the string exceptions' copies, std::vector, list and string tidying, the entity handle free, a fixed string printf, the 48-byte record vectors and the entity search by string field, drafted by tools/decomp/draft.py and reviewed line by line against the
// game's listing (each line keeps the instruction it comes from): the same registers, pushes and return addresses
// as the game. Named from their vtables, callees and data.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// std_vector_Tidy (00015280): (esi the vector) its block (+4) freed (Z_Free) when there is one, and its three pointers (+4, +8, +0xC) cleared
void std_vector_Tidy(X86Context& c) {
    c.eax = R32(c.esi + 0x4u);  // 00015280 mov eax, [esi+0x04]
    if (c.eax != 0) {  // 00015285 jz 0x00015290
        Push(c, c.eax);  // 00015287 push eax
        CallAt(c, 0x000428D0, 0x0001528D);  // 00015288 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0001528D add esp, 0x04
    }
    W32(c.esi + 0x4u, 0x0u);  // 00015290 mov dword ptr [esi+0x04], 0x00
    W32(c.esi + 0x8u, 0x0u);  // 00015297 mov dword ptr [esi+0x08], 0x00
    W32(c.esi + 0xCu, 0x0u);  // 0001529E mov dword ptr [esi+0x0C], 0x00
    return Ret(c);  // 000152A5 ret
}

// StringExceptionA_Copy (00015330): (ecx the new exception; the source, ret 4) the exception base copied (exception_ctor), the vtable 0x7F6748 and an empty string at +0xC given the source's (+0xC, std_string_AssignSubstr whole), then the vtable 0x7F7784; returns it
void StringExceptionA_Copy(X86Context& c) {
    Push(c, c.esi);  // 00015330 push esi
    Push(c, c.edi);  // 00015331 push edi
    c.edi = R32(c.esp + 0xCu);  // 00015332 mov edi, [esp+0x0C]
    Push(c, c.edi);  // 00015336 push edi
    c.esi = c.ecx;  // 00015337 mov esi, ecx
    CallAt(c, 0x001EF711, 0x0001533E);  // 00015339 call 0x001EF711
    c.eax = 0u;  // 0001533E xor eax, eax
    Push(c, 0xFFFFFFFFu);  // 00015340 push 0xFFFFFFFF
    c.ecx = c.esi + 0xCu;  // 00015342 lea ecx, [esi+0x0C]
    W32(c.esi, 0x7F6748u);  // 00015345 mov dword ptr [esi], 0x7F6748
    Push(c, c.eax);  // 0001534B push eax
    c.edi = c.edi + 0xCu;  // 0001534C add edi, 0x0C
    W32(c.ecx + 0x18u, 0xFu);  // 0001534F mov dword ptr [ecx+0x18], 0x0F
    W32(c.ecx + 0x14u, c.eax);  // 00015356 mov [ecx+0x14], eax
    Push(c, c.edi);  // 00015359 push edi
    W8(c.ecx + 0x4u, uint8_t((c.eax & 0xFF)));  // 0001535A mov byte ptr [ecx+0x04], al
    CallAt(c, 0x00014CE0, 0x00015362);  // 0001535D call 0x00014CE0
    c.edi = Pop(c);  // 00015362 pop edi
    W32(c.esi, 0x7F7784u);  // 00015363 mov dword ptr [esi], 0x7F7784
    c.eax = c.esi;  // 00015369 mov eax, esi
    c.esi = Pop(c);  // 0001536B pop esi
    return Ret(c, 0x4);  // 0001536C ret 0x04
}

// StringException_Copy (00015370): (ecx the new exception; the source, ret 4) the exception base copied (exception_ctor), the vtable 0x7F6748 and an empty string at +0xC given the source's (+0xC, std_string_AssignSubstr whole); returns it
void StringException_Copy(X86Context& c) {
    Push(c, c.esi);  // 00015370 push esi
    Push(c, c.edi);  // 00015371 push edi
    c.edi = R32(c.esp + 0xCu);  // 00015372 mov edi, [esp+0x0C]
    Push(c, c.edi);  // 00015376 push edi
    c.esi = c.ecx;  // 00015377 mov esi, ecx
    CallAt(c, 0x001EF711, 0x0001537E);  // 00015379 call 0x001EF711
    c.eax = 0u;  // 0001537E xor eax, eax
    Push(c, 0xFFFFFFFFu);  // 00015380 push 0xFFFFFFFF
    c.ecx = c.esi + 0xCu;  // 00015382 lea ecx, [esi+0x0C]
    W32(c.esi, 0x7F6748u);  // 00015385 mov dword ptr [esi], 0x7F6748
    Push(c, c.eax);  // 0001538B push eax
    c.edi = c.edi + 0xCu;  // 0001538C add edi, 0x0C
    W32(c.ecx + 0x18u, 0xFu);  // 0001538F mov dword ptr [ecx+0x18], 0x0F
    W32(c.ecx + 0x14u, c.eax);  // 00015396 mov [ecx+0x14], eax
    Push(c, c.edi);  // 00015399 push edi
    W8(c.ecx + 0x4u, uint8_t((c.eax & 0xFF)));  // 0001539A mov byte ptr [ecx+0x04], al
    CallAt(c, 0x00014CE0, 0x000153A2);  // 0001539D call 0x00014CE0
    c.edi = Pop(c);  // 000153A2 pop edi
    c.eax = c.esi;  // 000153A3 mov eax, esi
    c.esi = Pop(c);  // 000153A5 pop esi
    return Ret(c, 0x4);  // 000153A6 ret 0x04
}

// std_list_Erase (000157D0): (esi the list, edi the out iterator; the node, ret 4) unless the node is the head (+4): unlinked, freed (Z_Free) and the count (+8) less one; the out iterator given the next node; returns it
void std_list_Erase(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 000157D0 mov eax, [esp+0x04]
    ua = c.eax; ub = R32(c.esi + 0x4u);
    Push(c, c.ebx);  // 000157D7 push ebx
    c.ebx = R32(c.eax);  // 000157D8 mov ebx, [eax]
    if (ua != ub) {  // 000157DA jz 0x000157FB
        c.ecx = R32(c.eax + 0x4u);  // 000157DC mov ecx, [eax+0x04]
        c.edx = R32(c.eax);  // 000157DF mov edx, [eax]
        W32(c.ecx, c.edx);  // 000157E1 mov [ecx], edx
        c.ecx = R32(c.eax);  // 000157E3 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 000157E5 mov edx, [eax+0x04]
        Push(c, c.eax);  // 000157E8 push eax
        W32(c.ecx + 0x4u, c.edx);  // 000157E9 mov [ecx+0x04], edx
        CallAt(c, 0x000428D0, 0x000157F1);  // 000157EC call 0x000428D0
        c.eax = R32(c.esi + 0x8u);  // 000157F1 mov eax, [esi+0x08]
        c.esp = c.esp + 0x4u;  // 000157F4 add esp, 0x04
        c.eax = c.eax - 1u;  // 000157F7 dec eax
        W32(c.esi + 0x8u, c.eax);  // 000157F8 mov [esi+0x08], eax
    }
    W32(c.edi, c.ebx);  // 000157FB mov [edi], ebx
    c.eax = c.edi;  // 000157FD mov eax, edi
    c.ebx = Pop(c);  // 000157FF pop ebx
    return Ret(c, 0x4);  // 00015800 ret 0x04
}

// StringExceptionB_Copy (000225A0): (ecx the new exception; the source, ret 4) the exception base copied (exception_ctor), the vtable 0x7F6748 and an empty string at +0xC given the source's (+0xC, std_string_AssignSubstr whole), then the vtable 0x832778; returns it
void StringExceptionB_Copy(X86Context& c) {
    Push(c, c.esi);  // 000225A0 push esi
    Push(c, c.edi);  // 000225A1 push edi
    c.edi = R32(c.esp + 0xCu);  // 000225A2 mov edi, [esp+0x0C]
    Push(c, c.edi);  // 000225A6 push edi
    c.esi = c.ecx;  // 000225A7 mov esi, ecx
    CallAt(c, 0x001EF711, 0x000225AE);  // 000225A9 call 0x001EF711
    c.eax = 0u;  // 000225AE xor eax, eax
    Push(c, 0xFFFFFFFFu);  // 000225B0 push 0xFFFFFFFF
    c.ecx = c.esi + 0xCu;  // 000225B2 lea ecx, [esi+0x0C]
    W32(c.esi, 0x7F6748u);  // 000225B5 mov dword ptr [esi], 0x7F6748
    Push(c, c.eax);  // 000225BB push eax
    c.edi = c.edi + 0xCu;  // 000225BC add edi, 0x0C
    W32(c.ecx + 0x18u, 0xFu);  // 000225BF mov dword ptr [ecx+0x18], 0x0F
    W32(c.ecx + 0x14u, c.eax);  // 000225C6 mov [ecx+0x14], eax
    Push(c, c.edi);  // 000225C9 push edi
    W8(c.ecx + 0x4u, uint8_t((c.eax & 0xFF)));  // 000225CA mov byte ptr [ecx+0x04], al
    CallAt(c, 0x00014CE0, 0x000225D2);  // 000225CD call 0x00014CE0
    c.edi = Pop(c);  // 000225D2 pop edi
    W32(c.esi, 0x832778u);  // 000225D3 mov dword ptr [esi], 0x832778
    c.eax = c.esi;  // 000225D9 mov eax, esi
    c.esi = Pop(c);  // 000225DB pop esi
    return Ret(c, 0x4);  // 000225DC ret 0x04
}

// std_string_Tidy (00023580): (esi the string) its heap block (+4) freed (Z_Free) when the capacity (+0x18) is 16 or more; then capacity 15, size (+0x14) 0 and the inline text emptied
void std_string_Tidy(X86Context& c) {
    if (R32(c.esi + 0x18u) >= 0x10u) {  // 00023584 jb 0x00023592
        c.eax = R32(c.esi + 0x4u);  // 00023586 mov eax, [esi+0x04]
        Push(c, c.eax);  // 00023589 push eax
        CallAt(c, 0x000428D0, 0x0002358F);  // 0002358A call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0002358F add esp, 0x04
    }
    c.eax = 0u;  // 00023592 xor eax, eax
    W32(c.esi + 0x18u, 0xFu);  // 00023594 mov dword ptr [esi+0x18], 0x0F
    W32(c.esi + 0x14u, c.eax);  // 0002359B mov [esi+0x14], eax
    W8(c.esi + 0x4u, uint8_t((c.eax & 0xFF)));  // 0002359E mov byte ptr [esi+0x04], al
    return Ret(c);  // 000235A1 ret
}

// EntHandleTable_Free (00027FA0): (esi the table; a handle, ret 4) a nonzero handle whose index (low 12 bits) is below 0x540 and whose serial (above) matches the slot's (+0xAC + index*8): its free bit set (the bitmap at +0), the serial raised and the slot's object (+0xA8) cleared
void EntHandleTable_Free(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00027FA0 mov eax, [esp+0x04]
    if (c.eax == 0) goto loc_00027FEE;  // 00027FA6 jz 0x00027FEE
    c.edx = c.eax;  // 00027FA8 mov edx, eax
    c.edx = c.edx & 0xFFFu;  // 00027FAA and edx, 0xFFF
    if (int32_t(c.edx) >= int32_t(0x540u)) goto loc_00027FEE;  // 00027FB6 jnl 0x00027FEE
    c.ecx = R32(c.esi + c.edx * 8 + 0xACu);  // 00027FB8 mov ecx, [esi+edx*8+0xAC]
    c.eax = c.eax >> 12u;  // 00027FBF shr eax, 0x0C
    if (c.ecx != c.eax) goto loc_00027FEE;  // 00027FC4 jnz 0x00027FEE
    Push(c, c.edi);  // 00027FC6 push edi
    c.ecx = c.edx;  // 00027FC7 mov ecx, edx
    c.ecx = c.ecx & 0x1Fu;  // 00027FC9 and ecx, 0x1F
    c.edi = 0x1u;  // 00027FCC mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 00027FD1 shl edi, cl
    c.eax = c.edx;  // 00027FD3 mov eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00027FD5 sar eax, 0x05
    W32(c.esi + c.eax * 4, R32(c.esi + c.eax * 4) | c.edi);  // 00027FD8 or [esi+eax*4], edi
    W32(c.esi + c.edx * 8 + 0xACu, R32(c.esi + c.edx * 8 + 0xACu) + 1u);  // 00027FDB inc [esi+edx*8+0xAC]
    W32(c.esi + c.edx * 8 + 0xA8u, 0x0u);  // 00027FE2 mov dword ptr [esi+edx*8+0xA8], 0x00
    c.edi = Pop(c);  // 00027FED pop edi
loc_00027FEE:
    return Ret(c, 0x4);  // 00027FEE ret 0x04
}

// FixedString_Format (00028000): (esi the 256-byte string; the format and its arguments, cdecl) vsprintf into the text, then its length kept at +0xFE; returns it
void FixedString_Format(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00028000 mov ecx, [esp+0x04]
    c.eax = c.esp + 0x8u;  // 00028004 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00028008 push eax
    Push(c, c.ecx);  // 00028009 push ecx
    Push(c, c.esi);  // 0002800A push esi
    W16(c.esi + 0xFEu, uint16_t(0x0u));  // 0002800B mov word ptr [esi+0xFE], 0x00
    W8(c.esi, uint8_t(0x0u));  // 00028014 mov byte ptr [esi], 0x00
    CallAt(c, 0x001EEA95, 0x0002801C);  // 00028017 call 0x001EEA95
    c.eax = c.esi;  // 0002801C mov eax, esi
    c.esp = c.esp + 0xCu;  // 0002801E add esp, 0x0C
    c.edx = c.eax + 0x1u;  // 00028021 lea edx, [eax+0x01]
loc_00028024:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00028024 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 00028026 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_00028024;  // 00028029 jnz 0x00028024
    c.eax = c.eax - c.edx;  // 0002802B sub eax, edx
    W16(c.esi + 0xFEu, uint16_t((c.eax & 0xFFFF)));  // 0002802D mov word ptr [esi+0xFE], ax
    c.eax = c.esi;  // 00028034 mov eax, esi
    return Ret(c);  // 00028036 ret
}

// std_vector48_Resize (00028570): (esi a vector of 48-byte records: +0 the block, +4 the capacity, +8 the size; the new size, ret 4) within the capacity, the new records' +0x10 zeroed and the size set; beyond it a new block (Mem_AlignedAlloc) with all records' +0x10 zeroed, the old records copied, the old block freed (Mem_AlignedFree) and capacity and size the new size
void std_vector48_Resize(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esi + 0x4u);  // 00028570 mov eax, [esi+0x04]
    c.esp = c.esp - 0x8u;  // 00028573 sub esp, 0x08
    Push(c, c.ebp);  // 00028576 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 00028577 mov ebp, [esp+0x10]
    if (int32_t(c.ebp) > int32_t(c.eax)) goto loc_000285C2;  // 0002857D jnle 0x000285C2
    c.eax = R32(c.esi + 0x8u);  // 0002857F mov eax, [esi+0x08]
    if (int32_t(c.ebp) <= int32_t(c.eax)) goto loc_00028681;  // 00028584 jle 0x00028681
    c.edx = R32(c.esi);  // 0002858A mov edx, [esi]
    c.eax = c.eax + c.eax * 2;  // 0002858C lea eax, [eax+eax*2]
    c.ecx = c.ebp + c.ebp * 2;  // 0002858F lea ecx, [ebp+ebp*2]
    c.eax = c.eax << 4u;  // 00028593 shl eax, 0x04
    c.ecx = c.ecx << 4u;  // 00028596 shl ecx, 0x04
    c.eax = c.eax + c.edx;  // 00028599 add eax, edx
    c.ecx = c.ecx + c.edx;  // 0002859B add ecx, edx
    if (c.eax == c.ecx) goto loc_00028681;  // 0002859F jz 0x00028681
    c.xmm[0] = X86Xmm{};  // 000285A5 xorps xmm0, xmm0
loc_000285A8:
    if (c.eax != 0) {  // 000285AA jz 0x000285B1
        W32(c.eax + 0x10u, c.xmm[0].u[0]);  // 000285AC movss [eax+0x10], xmm0
    }
    c.eax = c.eax + 0x30u;  // 000285B1 add eax, 0x30
    if (c.eax != c.ecx) goto loc_000285A8;  // 000285B6 jnz 0x000285A8
    W32(c.esi + 0x8u, c.ebp);  // 000285B8 mov [esi+0x08], ebp
    c.ebp = Pop(c);  // 000285BB pop ebp
    c.esp = c.esp + 0x8u;  // 000285BC add esp, 0x08
    return Ret(c, 0x4);  // 000285BF ret 0x04
loc_000285C2:
    Push(c, c.ebx);  // 000285C2 push ebx
    Push(c, c.edi);  // 000285C3 push edi
    Push(c, 0x0u);  // 000285C4 push 0x00
    c.edi = c.ebp + c.ebp * 2;  // 000285C6 lea edi, [ebp+ebp*2]
    c.edi = c.edi << 4u;  // 000285CA shl edi, 0x04
    Push(c, 0x4u);  // 000285CD push 0x04
    Push(c, c.edi);  // 000285CF push edi
    CallAt(c, 0x00093950, 0x000285D5);  // 000285D0 call 0x00093950
    c.ebx = c.eax;  // 000285D5 mov ebx, eax
    c.edi = c.edi + c.ebx;  // 000285D7 add edi, ebx
    c.esp = c.esp + 0xCu;  // 000285D9 add esp, 0x0C
    ua = c.ebx; ub = c.edi;
    W32(c.esp + 0x10u, c.ebx);  // 000285DE mov [esp+0x10], ebx
    if (ua == ub) goto loc_000285F7;  // 000285E2 jz 0x000285F7
    c.xmm[0] = X86Xmm{};  // 000285E4 xorps xmm0, xmm0
loc_000285E7:
    if (c.eax != 0) {  // 000285E9 jz 0x000285F0
        W32(c.eax + 0x10u, c.xmm[0].u[0]);  // 000285EB movss [eax+0x10], xmm0
    }
    c.eax = c.eax + 0x30u;  // 000285F0 add eax, 0x30
    if (c.eax != c.edi) goto loc_000285E7;  // 000285F5 jnz 0x000285E7
loc_000285F7:
    c.eax = R32(c.esi + 0x8u);  // 000285F7 mov eax, [esi+0x08]
    c.edx = 0u;  // 000285FA xor edx, edx
    if (int32_t(c.eax) <= 0) goto loc_00028665;  // 000285FE jle 0x00028665
    c.eax = 0xFFFFFFE4u;  // 00028600 mov eax, 0xFFFFFFE4
    c.eax = c.eax - c.ebx;  // 00028605 sub eax, ebx
    c.ecx = c.ebx + 0x1Cu;  // 00028607 lea ecx, [ebx+0x1C]
    W32(c.esp + 0xCu, c.eax);  // 0002860A mov [esp+0x0C], eax
    goto loc_00028614;  // 0002860E jmp 0x00028614
loc_00028610:
    c.eax = R32(c.esp + 0xCu);  // 00028610 mov eax, [esp+0x0C]
loc_00028614:
    c.ebp = R32(c.esi);  // 00028614 mov ebp, [esi]
    c.eax = c.eax + c.ecx;  // 00028616 add eax, ecx
    c.eax = c.eax + c.ebp;  // 00028618 add eax, ebp
    c.ebx = c.eax;  // 0002861A mov ebx, eax
    c.ebp = R32(c.ebx);  // 0002861C mov ebp, [ebx]
    c.edi = c.ecx - 0x1Cu;  // 0002861E lea edi, [ecx-0x1C]
    W32(c.edi, c.ebp);  // 00028621 mov [edi], ebp
    c.ebp = R32(c.ebx + 0x4u);  // 00028623 mov ebp, [ebx+0x04]
    W32(c.edi + 0x4u, c.ebp);  // 00028626 mov [edi+0x04], ebp
    c.ebp = R32(c.ebx + 0x8u);  // 00028629 mov ebp, [ebx+0x08]
    W32(c.edi + 0x8u, c.ebp);  // 0002862C mov [edi+0x08], ebp
    c.ebx = R32(c.ebx + 0xCu);  // 0002862F mov ebx, [ebx+0x0C]
    W32(c.edi + 0xCu, c.ebx);  // 00028632 mov [edi+0x0C], ebx
    c.edi = R32(c.eax + 0x10u);  // 00028635 mov edi, [eax+0x10]
    W32(c.ecx - 0xCu, c.edi);  // 00028638 mov [ecx-0x0C], edi
    c.edi = R32(c.eax + 0x14u);  // 0002863B mov edi, [eax+0x14]
    W32(c.ecx - 0x8u, c.edi);  // 0002863E mov [ecx-0x08], edi
    c.edi = R32(c.eax + 0x18u);  // 00028641 mov edi, [eax+0x18]
    W32(c.ecx - 0x4u, c.edi);  // 00028644 mov [ecx-0x04], edi
    c.edi = R32(c.eax + 0x1Cu);  // 00028647 mov edi, [eax+0x1C]
    W32(c.ecx, c.edi);  // 0002864A mov [ecx], edi
    c.eax = R32(c.eax + 0x20u);  // 0002864C mov eax, [eax+0x20]
    W32(c.ecx + 0x4u, c.eax);  // 0002864F mov [ecx+0x04], eax
    c.eax = R32(c.esi + 0x8u);  // 00028652 mov eax, [esi+0x08]
    c.edx = c.edx + 1u;  // 00028655 inc edx
    c.ecx = c.ecx + 0x30u;  // 00028656 add ecx, 0x30
    if (int32_t(c.edx) < int32_t(c.eax)) goto loc_00028610;  // 0002865B jl 0x00028610
    c.ebx = R32(c.esp + 0x10u);  // 0002865D mov ebx, [esp+0x10]
    c.ebp = R32(c.esp + 0x18u);  // 00028661 mov ebp, [esp+0x18]
loc_00028665:
    c.eax = R32(c.esi);  // 00028665 mov eax, [esi]
    if (c.eax != 0) {  // 00028669 jz 0x0002867A
        Push(c, c.eax);  // 0002866B push eax
        CallAt(c, 0x000939B0, 0x00028671);  // 0002866C call 0x000939B0
        c.esp = c.esp + 0x4u;  // 00028671 add esp, 0x04
        W32(c.esi, 0x0u);  // 00028674 mov dword ptr [esi], 0x00
    }
    c.edi = Pop(c);  // 0002867A pop edi
    W32(c.esi, c.ebx);  // 0002867B mov [esi], ebx
    W32(c.esi + 0x4u, c.ebp);  // 0002867D mov [esi+0x04], ebp
    c.ebx = Pop(c);  // 00028680 pop ebx
loc_00028681:
    W32(c.esi + 0x8u, c.ebp);  // 00028681 mov [esi+0x08], ebp
    c.ebp = Pop(c);  // 00028684 pop ebp
    c.esp = c.esp + 0x8u;  // 00028685 add esp, 0x08
    return Ret(c, 0x4);  // 00028688 ret 0x04
}

// std_vector48_SetSize (00028690): (esi a vector of 48-byte records; the new size, ret 4) within the capacity only the size set; beyond it a new block (Mem_AlignedAlloc), the old records copied, the old block freed (Mem_AlignedFree) and capacity and size the new size
void std_vector48_SetSize(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esi + 0x4u);  // 00028690 mov eax, [esi+0x04]
    c.esp = c.esp - 0x8u;  // 00028693 sub esp, 0x08
    Push(c, c.edi);  // 00028696 push edi
    c.edi = R32(c.esp + 0x10u);  // 00028697 mov edi, [esp+0x10]
    if (int32_t(c.edi) <= int32_t(c.eax)) {  // 0002869D jnle 0x000286B0
        c.eax = R32(c.esi + 0x8u);  // 0002869F mov eax, [esi+0x08]
        W32(c.esi + 0x8u, c.edi);  // 000286A2 mov [esi+0x08], edi
        W32(c.esp + 0x10u, c.eax);  // 000286A5 mov [esp+0x10], eax
        c.edi = Pop(c);  // 000286A9 pop edi
        c.esp = c.esp + 0x8u;  // 000286AA add esp, 0x08
        return Ret(c, 0x4);  // 000286AD ret 0x04
    }
    Push(c, c.ebx);  // 000286B0 push ebx
    Push(c, 0x0u);  // 000286B1 push 0x00
    c.ecx = c.edi + c.edi * 2;  // 000286B3 lea ecx, [edi+edi*2]
    c.ecx = c.ecx << 4u;  // 000286B6 shl ecx, 0x04
    Push(c, 0x4u);  // 000286B9 push 0x04
    Push(c, c.ecx);  // 000286BB push ecx
    CallAt(c, 0x00093950, 0x000286C1);  // 000286BC call 0x00093950
    c.ebx = c.eax;  // 000286C1 mov ebx, eax
    c.eax = R32(c.esi + 0x8u);  // 000286C3 mov eax, [esi+0x08]
    c.esp = c.esp + 0xCu;  // 000286C6 add esp, 0x0C
    c.edx = 0u;  // 000286C9 xor edx, edx
    ua = c.eax;
    W32(c.esp + 0xCu, c.ebx);  // 000286CD mov [esp+0x0C], ebx
    if (int32_t(ua) <= 0) goto loc_00028750;  // 000286D1 jle 0x00028750
    c.eax = 0xFFFFFFD8u;  // 000286D3 mov eax, 0xFFFFFFD8
    c.eax = c.eax - c.ebx;  // 000286D8 sub eax, ebx
    Push(c, c.ebp);  // 000286DA push ebp
    c.ecx = c.ebx + 0x28u;  // 000286DB lea ecx, [ebx+0x28]
    W32(c.esp + 0xCu, c.eax);  // 000286DE mov [esp+0x0C], eax
    goto loc_000286E8;  // 000286E2 jmp 0x000286E8
loc_000286E4:
    c.eax = R32(c.esp + 0xCu);  // 000286E4 mov eax, [esp+0x0C]
loc_000286E8:
    c.ebp = R32(c.esi);  // 000286E8 mov ebp, [esi]
    c.eax = c.eax + c.ecx;  // 000286EA add eax, ecx
    c.eax = c.eax + c.ebp;  // 000286EC add eax, ebp
    c.ebx = c.eax;  // 000286EE mov ebx, eax
    c.ebp = R32(c.ebx);  // 000286F0 mov ebp, [ebx]
    c.edi = c.ecx - 0x28u;  // 000286F2 lea edi, [ecx-0x28]
    W32(c.edi, c.ebp);  // 000286F5 mov [edi], ebp
    c.ebp = R32(c.ebx + 0x4u);  // 000286F7 mov ebp, [ebx+0x04]
    W32(c.edi + 0x4u, c.ebp);  // 000286FA mov [edi+0x04], ebp
    c.ebp = R32(c.ebx + 0x8u);  // 000286FD mov ebp, [ebx+0x08]
    W32(c.edi + 0x8u, c.ebp);  // 00028700 mov [edi+0x08], ebp
    c.ebx = R32(c.ebx + 0xCu);  // 00028703 mov ebx, [ebx+0x0C]
    W32(c.edi + 0xCu, c.ebx);  // 00028706 mov [edi+0x0C], ebx
    c.edi = c.eax + 0x10u;  // 00028709 lea edi, [eax+0x10]
    c.ebp = R32(c.edi);  // 0002870C mov ebp, [edi]
    c.ebx = c.ecx - 0x18u;  // 0002870E lea ebx, [ecx-0x18]
    W32(c.ebx, c.ebp);  // 00028711 mov [ebx], ebp
    c.ebp = R32(c.edi + 0x4u);  // 00028713 mov ebp, [edi+0x04]
    W32(c.ebx + 0x4u, c.ebp);  // 00028716 mov [ebx+0x04], ebp
    c.ebp = R32(c.edi + 0x8u);  // 00028719 mov ebp, [edi+0x08]
    W32(c.ebx + 0x8u, c.ebp);  // 0002871C mov [ebx+0x08], ebp
    c.edi = R32(c.edi + 0xCu);  // 0002871F mov edi, [edi+0x0C]
    W32(c.ebx + 0xCu, c.edi);  // 00028722 mov [ebx+0x0C], edi
    c.edi = R32(c.eax + 0x20u);  // 00028725 mov edi, [eax+0x20]
    W32(c.ecx - 0x8u, c.edi);  // 00028728 mov [ecx-0x08], edi
    c.edi = R32(c.eax + 0x24u);  // 0002872B mov edi, [eax+0x24]
    W32(c.ecx - 0x4u, c.edi);  // 0002872E mov [ecx-0x04], edi
    c.edi = R32(c.eax + 0x28u);  // 00028731 mov edi, [eax+0x28]
    W32(c.ecx, c.edi);  // 00028734 mov [ecx], edi
    c.eax = R32(c.eax + 0x2Cu);  // 00028736 mov eax, [eax+0x2C]
    W32(c.ecx + 0x4u, c.eax);  // 00028739 mov [ecx+0x04], eax
    c.eax = R32(c.esi + 0x8u);  // 0002873C mov eax, [esi+0x08]
    c.edx = c.edx + 1u;  // 0002873F inc edx
    c.ecx = c.ecx + 0x30u;  // 00028740 add ecx, 0x30
    if (int32_t(c.edx) < int32_t(c.eax)) goto loc_000286E4;  // 00028745 jl 0x000286E4
    c.ebx = R32(c.esp + 0x10u);  // 00028747 mov ebx, [esp+0x10]
    c.edi = R32(c.esp + 0x18u);  // 0002874B mov edi, [esp+0x18]
    c.ebp = Pop(c);  // 0002874F pop ebp
loc_00028750:
    c.eax = R32(c.esi);  // 00028750 mov eax, [esi]
    if (c.eax != 0) {  // 00028754 jz 0x00028765
        Push(c, c.eax);  // 00028756 push eax
        CallAt(c, 0x000939B0, 0x0002875C);  // 00028757 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 0002875C add esp, 0x04
        W32(c.esi, 0x0u);  // 0002875F mov dword ptr [esi], 0x00
    }
    W32(c.esi, c.ebx);  // 00028765 mov [esi], ebx
    c.ebx = Pop(c);  // 00028767 pop ebx
    W32(c.esi + 0x4u, c.edi);  // 00028768 mov [esi+0x04], edi
    W32(c.esi + 0x8u, c.edi);  // 0002876B mov [esi+0x08], edi
    c.edi = Pop(c);  // 0002876E pop edi
    c.esp = c.esp + 0x8u;  // 0002876F add esp, 0x08
    return Ret(c, 0x4);  // 00028772 ret 0x04
}

// G_CollectByStringField (00028EF0): (ebx the out list; the field offset and a script string, ret: cdecl) every entity of the list 0x97D370 (count 0x97D36C) whose script string at the offset equals the string (ScriptString_EqualsString) appended to the out list (count +0, at most 0x1000); the string then released (ScriptString_Release, jumped to)
void G_CollectByStringField(X86Context& c) {
    Push(c, c.ebp);  // 00028EF0 push ebp
    c.ebp = R32(0x97D36Cu);  // 00028EF1 mov ebp, [0x0097D36C]
    Push(c, c.edi);  // 00028EF7 push edi
    c.edi = 0x97D370u;  // 00028EF8 mov edi, 0x97D370
    c.ebp = c.ebp * 4 + 0x97D370u;  // 00028EFD lea ebp, [ebp*4+0x97D370]
    if (c.ebp == c.edi) goto loc_00028F46;  // 00028F06 jz 0x00028F46
    Push(c, c.esi);  // 00028F08 push esi
    c.esp = c.esp;  // 00028F09 lea esp, [esp]
loc_00028F10:
    c.esi = R32(c.edi);  // 00028F10 mov esi, [edi]
    if (c.esi == 0) goto loc_00028F3E;  // 00028F14 jz 0x00028F3E
    c.ecx = R32(c.esp + 0x10u);  // 00028F16 mov ecx, [esp+0x10]
    c.eax = c.esp + 0x14u;  // 00028F1A lea eax, [esp+0x14]
    Push(c, c.eax);  // 00028F1E push eax
    c.edx = c.esi + c.ecx * 1;  // 00028F1F lea edx, [esi+ecx*1]
    Push(c, c.edx);  // 00028F22 push edx
    CallAt(c, 0x0011D820, 0x00028F28);  // 00028F23 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 00028F28 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00028F3E;  // 00028F2D jz 0x00028F3E
    c.eax = R32(c.ebx);  // 00028F2F mov eax, [ebx]
    if (int32_t(c.eax) >= int32_t(0x1000u)) goto loc_00028F3E;  // 00028F36 jnl 0x00028F3E
    W32(c.ebx + c.eax * 4 + 0x4u, c.esi);  // 00028F38 mov [ebx+eax*4+0x04], esi
    W32(c.ebx, R32(c.ebx) + 1u);  // 00028F3C inc [ebx]
loc_00028F3E:
    c.edi = c.edi + 0x4u;  // 00028F3E add edi, 0x04
    if (c.edi != c.ebp) goto loc_00028F10;  // 00028F43 jnz 0x00028F10
    c.esi = Pop(c);  // 00028F45 pop esi
loc_00028F46:
    c.edi = Pop(c);  // 00028F46 pop edi
    c.ecx = c.esp + 0xCu;  // 00028F47 lea ecx, [esp+0x0C]
    c.ebp = Pop(c);  // 00028F4B pop ebp
    return Jump(c, 0x0011D640);  // 00028F4C jmp 0x0011D640
}

// ReturnTwo_29120 (00029120): eax 2 (a script wait class's vtable entry)
void ReturnTwo_29120(X86Context& c) {
    c.eax = 0x2u;  // 00029120 mov eax, 0x02
    return Ret(c);  // 00029125 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00015280) { decomp::std_vector_Tidy(ctx); }
DECOMP_FUNC(00015330) { decomp::StringExceptionA_Copy(ctx); }
DECOMP_FUNC(00015370) { decomp::StringException_Copy(ctx); }
DECOMP_FUNC(000157D0) { decomp::std_list_Erase(ctx); }
DECOMP_FUNC(000225A0) { decomp::StringExceptionB_Copy(ctx); }
DECOMP_FUNC(00023580) { decomp::std_string_Tidy(ctx); }
DECOMP_FUNC(00027FA0) { decomp::EntHandleTable_Free(ctx); }
DECOMP_FUNC(00028000) { decomp::FixedString_Format(ctx); }
DECOMP_FUNC(00028570) { decomp::std_vector48_Resize(ctx); }
DECOMP_FUNC(00028690) { decomp::std_vector48_SetSize(ctx); }
DECOMP_FUNC(00028EF0) { decomp::G_CollectByStringField(ctx); }
DECOMP_FUNC(00029120) { decomp::ReturnTwo_29120(ctx); }
