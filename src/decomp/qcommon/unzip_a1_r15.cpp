// qcommon / unzip, agent 1 round 15: minizip's unzip functions, drafted by tools/decomp/draft.py and reviewed line
// by line against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Names follow minizip's (unzip.c, zlib licence) as Ghidra gives them.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// unzlocal_SearchCentralDir (00056C20): (file) minizip's search for the end of central directory record: the file's size (fseek end, ftell), then backwards in 0x400-byte steps (a 0x404-byte buffer, malloc) over at most the last 0xFFFF bytes for the signature PK 05 06; its offset returned, 0 when not found or on a seek/read/allocation failure
void unzlocal_SearchCentralDir(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;  // 00056C20 sub esp, 0x0C
    Push(c, c.ebp);  // 00056C23 push ebp
    Push(c, c.esi);  // 00056C24 push esi
    c.esi = R32(c.esp + 0x18u);  // 00056C25 mov esi, [esp+0x18]
    Push(c, 0x2u);  // 00056C29 push 0x02
    Push(c, 0x0u);  // 00056C2B push 0x00
    c.ebp = 0xFFFFu;  // 00056C2D mov ebp, 0xFFFF
    Push(c, c.esi);  // 00056C32 push esi
    W32(c.esp + 0x14u, c.ebp);  // 00056C33 mov [esp+0x14], ebp
    W32(c.esp + 0x18u, 0x0u);  // 00056C37 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x001F06FB, 0x00056C44);  // 00056C3F call 0x001F06FB
    c.esp = c.esp + 0xCu;  // 00056C44 add esp, 0x0C
    if (c.eax != 0) {  // 00056C49 jz 0x00056C53
        c.esi = Pop(c);  // 00056C4B pop esi
        c.eax = 0u;  // 00056C4C xor eax, eax
        c.ebp = Pop(c);  // 00056C4E pop ebp
        c.esp = c.esp + 0xCu;  // 00056C4F add esp, 0x0C
        return Ret(c);  // 00056C52 ret
    }
    Push(c, c.edi);  // 00056C53 push edi
    Push(c, c.esi);  // 00056C54 push esi
    CallAt(c, 0x001F062B, 0x00056C5A);  // 00056C55 call 0x001F062B
    c.edi = c.eax;  // 00056C5A mov edi, eax
    c.esp = c.esp + 0x4u;  // 00056C5C add esp, 0x04
    ua = c.edi; ub = 0xFFFFu;
    W32(c.esp + 0x14u, c.edi);  // 00056C65 mov [esp+0x14], edi
    if (ua < ub) {  // 00056C69 jnb 0x00056C71
        W32(c.esp + 0xCu, c.edi);  // 00056C6B mov [esp+0x0C], edi
        c.ebp = c.eax;  // 00056C6F mov ebp, eax
    }
    Push(c, 0x404u);  // 00056C71 push 0x404
    CallAt(c, 0x001F0D14, 0x00056C7B);  // 00056C76 call 0x001F0D14
    c.esi = c.eax;  // 00056C7B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00056C7D add esp, 0x04
    if (c.esi == 0) {  // 00056C82 jnz 0x00056C8B
        c.edi = Pop(c);  // 00056C84 pop edi
        c.esi = Pop(c);  // 00056C85 pop esi
        c.ebp = Pop(c);  // 00056C86 pop ebp
        c.esp = c.esp + 0xCu;  // 00056C87 add esp, 0x0C
        return Ret(c);  // 00056C8A ret
    }
    Push(c, c.ebx);  // 00056C8B push ebx
    c.ebx = 0x4u;  // 00056C8C mov ebx, 0x04
    if (c.ebp <= c.ebx) goto loc_00056D2E;  // 00056C93 jbe 0x00056D2E
    goto loc_00056CA3;  // 00056C99 jmp 0x00056CA3
loc_00056C9B:
    c.ebp = R32(c.esp + 0x10u);  // 00056C9B mov ebp, [esp+0x10]
    c.edi = R32(c.esp + 0x18u);  // 00056C9F mov edi, [esp+0x18]
loc_00056CA3:
    c.eax = c.ebx + 0x400u;  // 00056CA3 lea eax, [ebx+0x400]
    c.ebx = c.ebp;  // 00056CAB mov ebx, ebp
    if (c.eax <= c.ebp) c.ebx = c.eax;  // 00056CA9 cmp eax, ebp; 00056CAD cmovbe ebx, eax
    c.ebp = c.edi;  // 00056CB0 mov ebp, edi
    c.ebp = c.ebp - c.ebx;  // 00056CB2 sub ebp, ebx
    c.eax = c.edi;  // 00056CB4 mov eax, edi
    c.eax = c.eax - c.ebp;  // 00056CB6 sub eax, ebp
    ua = c.eax; ub = 0x404u;
    c.edi = 0x404u;  // 00056CBD mov edi, 0x404
    if (ua <= ub) {  // 00056CC2 jnbe 0x00056CC6
        c.edi = c.eax;  // 00056CC4 mov edi, eax
    }
    c.eax = R32(c.esp + 0x20u);  // 00056CC6 mov eax, [esp+0x20]
    Push(c, 0x0u);  // 00056CCA push 0x00
    Push(c, c.ebp);  // 00056CCC push ebp
    Push(c, c.eax);  // 00056CCD push eax
    CallAt(c, 0x001F06FB, 0x00056CD3);  // 00056CCE call 0x001F06FB
    c.esp = c.esp + 0xCu;  // 00056CD3 add esp, 0x0C
    if (c.eax != 0) goto loc_00056D2E;  // 00056CD8 jnz 0x00056D2E
    c.ecx = R32(c.esp + 0x20u);  // 00056CDA mov ecx, [esp+0x20]
    Push(c, c.ecx);  // 00056CDE push ecx
    Push(c, 0x1u);  // 00056CDF push 0x01
    Push(c, c.edi);  // 00056CE1 push edi
    Push(c, c.esi);  // 00056CE2 push esi
    CallAt(c, 0x001F019A, 0x00056CE8);  // 00056CE3 call 0x001F019A
    c.esp = c.esp + 0x10u;  // 00056CE8 add esp, 0x10
    if (c.eax != 0x1u) goto loc_00056D2E;  // 00056CEE jnz 0x00056D2E
    c.eax = c.edi - 0x3u;  // 00056CF0 lea eax, [edi-0x03]
    if (int32_t(c.eax) <= 0) goto loc_00056D24;  // 00056CF5 jle 0x00056D24
loc_00056CF7:
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.esi * 1 - 0x1u)));  // 00056CF7 mov cl, byte ptr [eax+esi*1-0x01]
    c.eax = c.eax - 1u;  // 00056CFB dec eax
    if ((c.ecx & 0xFF) != 0x50u) goto loc_00056D16;  // 00056CFF jnz 0x00056D16
    if (uint32_t(R8(c.eax + c.esi * 1 + 0x1u)) != 0x4Bu) goto loc_00056D16;  // 00056D06 jnz 0x00056D16
    if (uint32_t(R8(c.eax + c.esi * 1 + 0x2u)) != 0x5u) goto loc_00056D16;  // 00056D0D jnz 0x00056D16
    if (uint32_t(R8(c.eax + c.esi * 1 + 0x3u)) == 0x6u) goto loc_00056D1C;  // 00056D14 jz 0x00056D1C
loc_00056D16:
    if (int32_t(c.eax) > 0) goto loc_00056CF7;  // 00056D18 jnle 0x00056CF7
    goto loc_00056D24;  // 00056D1A jmp 0x00056D24
loc_00056D1C:
    c.eax = c.eax + c.ebp;  // 00056D1C add eax, ebp
    ua = c.eax;
    W32(c.esp + 0x14u, c.eax);  // 00056D1E mov [esp+0x14], eax
    if (ua != 0) goto loc_00056D2E;  // 00056D22 jnz 0x00056D2E
loc_00056D24:
    if (c.ebx < R32(c.esp + 0x10u)) goto loc_00056C9B;  // 00056D28 jb 0x00056C9B
loc_00056D2E:
    Push(c, c.esi);  // 00056D2E push esi
    CallAt(c, 0x001F0C69, 0x00056D34);  // 00056D2F call 0x001F0C69
    c.eax = R32(c.esp + 0x18u);  // 00056D34 mov eax, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 00056D38 add esp, 0x04
    c.ebx = Pop(c);  // 00056D3B pop ebx
    c.edi = Pop(c);  // 00056D3C pop edi
    c.esi = Pop(c);  // 00056D3D pop esi
    c.ebp = Pop(c);  // 00056D3E pop ebp
    c.esp = c.esp + 0xCu;  // 00056D3F add esp, 0x0C
    return Ret(c);  // 00056D42 ret
}

// unzSetCurrentFileInfoPosition (000572F0): (file, position) minizip's jump to a central directory entry: the position stored (+0x14), the entry's info read (unzlocal_GetCurrentFileInfoInternal into +0x28 and +0x78) and the current-file-ok flag (+0x18) set when that succeeded; returns UNZ_OK, or UNZ_PARAMERROR (-102) for no file
void unzSetCurrentFileInfoPosition(X86Context& c) {
    Push(c, c.esi);  // 000572F0 push esi
    c.esi = R32(c.esp + 0x8u);  // 000572F1 mov esi, [esp+0x08]
    if (c.esi == 0) {  // 000572F7 jnz 0x00057300
        c.eax = 0xFFFFFF9Au;  // 000572F9 mov eax, 0xFFFFFF9A
        c.esi = Pop(c);  // 000572FE pop esi
        return Ret(c);  // 000572FF ret
    }
    c.eax = R32(c.esp + 0xCu);  // 00057300 mov eax, [esp+0x0C]
    Push(c, 0x0u);  // 00057304 push 0x00
    Push(c, 0x0u);  // 00057306 push 0x00
    Push(c, 0x0u);  // 00057308 push 0x00
    Push(c, 0x0u);  // 0005730A push 0x00
    Push(c, 0x0u);  // 0005730C push 0x00
    Push(c, 0x0u);  // 0005730E push 0x00
    c.ecx = c.esi + 0x78u;  // 00057310 lea ecx, [esi+0x78]
    Push(c, c.ecx);  // 00057313 push ecx
    c.edx = c.esi + 0x28u;  // 00057314 lea edx, [esi+0x28]
    W32(c.esi + 0x14u, c.eax);  // 00057317 mov [esi+0x14], eax
    Push(c, c.edx);  // 0005731A push edx
    c.eax = c.esi;  // 0005731B mov eax, esi
    CallAt(c, 0x00056E10, 0x00057322);  // 0005731D call 0x00056E10
    c.esp = c.esp + 0x20u;  // 00057322 add esp, 0x20
    c.eax = (c.eax != 0) ? 0xFFFFFFFFu : 0u;  // 00057325 neg eax; 00057327 sbb eax, eax
    c.eax = c.eax + 1u;  // 00057329 inc eax
    W32(c.esi + 0x18u, c.eax);  // 0005732A mov [esi+0x18], eax
    c.eax = 0u;  // 0005732D xor eax, eax
    c.esi = Pop(c);  // 0005732F pop esi
    return Ret(c);  // 00057330 ret
}

// unzlocal_CheckCurrentFileCoherencyHeader (00057470): (esi the unz state; out extra count, out extra offset, out local extra size) minizip's local header check: seek to the entry's local header, its signature, version, flags, method, time, CRC, sizes and name length read (fread through 0x1F019A) and compared with the central directory's (CRC and sizes skipped when bit 3 of the flags is set); the extra field's offset and size given back; returns 0, UNZ_BADZIPFILE (-103) on a mismatch, -1 on a seek failure
void unzlocal_CheckCurrentFileCoherencyHeader(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 00057470 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0xCu);  // 00057474 mov ecx, [esp+0x0C]
    Push(c, c.ebp);  // 00057478 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 00057479 mov ebp, [esp+0x08]
    Push(c, c.edi);  // 0005747D push edi
    c.edi = 0u;  // 0005747E xor edi, edi
    W32(c.ebp, c.edi);  // 00057480 mov [ebp], edi
    W32(c.eax, c.edi);  // 00057483 mov [eax], edi
    W32(c.ecx, c.edi);  // 00057485 mov [ecx], edi
    c.edx = R32(c.esi + 0xCu);  // 00057487 mov edx, [esi+0x0C]
    c.ecx = R32(c.esi + 0x78u);  // 0005748A mov ecx, [esi+0x78]
    c.eax = R32(c.esi);  // 0005748D mov eax, [esi]
    Push(c, c.edi);  // 0005748F push edi
    c.edx = c.edx + c.ecx;  // 00057490 add edx, ecx
    Push(c, c.edx);  // 00057492 push edx
    Push(c, c.eax);  // 00057493 push eax
    CallAt(c, 0x001F06FB, 0x00057499);  // 00057494 call 0x001F06FB
    c.esp = c.esp + 0xCu;  // 00057499 add esp, 0x0C
    if (c.eax != 0) {  // 0005749E jz 0x000574A6
        c.edi = Pop(c);  // 000574A0 pop edi
        c.eax = c.eax | 0xFFFFFFFFu;  // 000574A1 or eax, 0xFFFFFFFF
        c.ebp = Pop(c);  // 000574A4 pop ebp
        return Ret(c);  // 000574A5 ret
    }
    c.ecx = R32(c.esi);  // 000574A6 mov ecx, [esi]
    Push(c, c.ecx);  // 000574A8 push ecx
    Push(c, 0x1u);  // 000574A9 push 0x01
    c.edx = c.esp + 0x14u;  // 000574AB lea edx, [esp+0x14]
    Push(c, 0x4u);  // 000574AF push 0x04
    Push(c, c.edx);  // 000574B1 push edx
    CallAt(c, 0x001F019A, 0x000574B7);  // 000574B2 call 0x001F019A
    c.eax = R32(c.esp + 0x1Cu);  // 000574B7 mov eax, [esp+0x1C]
    c.esp = c.esp + 0x10u;  // 000574BB add esp, 0x10
    if (c.eax != 0x4034B50u) {  // 000574C3 jz 0x000574CA
        c.edi = 0xFFFFFF99u;  // 000574C5 mov edi, 0xFFFFFF99
    }
    c.eax = R32(c.esi);  // 000574CA mov eax, [esi]
    Push(c, c.ebx);  // 000574CC push ebx
    Push(c, c.eax);  // 000574CD push eax
    Push(c, 0x1u);  // 000574CE push 0x01
    c.ecx = c.esp + 0x18u;  // 000574D0 lea ecx, [esp+0x18]
    Push(c, 0x2u);  // 000574D4 push 0x02
    Push(c, c.ecx);  // 000574D6 push ecx
    CallAt(c, 0x001F019A, 0x000574DC);  // 000574D7 call 0x001F019A
    c.edx = R32(c.esi);  // 000574DC mov edx, [esi]
    Push(c, c.edx);  // 000574DE push edx
    Push(c, 0x1u);  // 000574DF push 0x01
    c.eax = c.esp + 0x28u;  // 000574E1 lea eax, [esp+0x28]
    Push(c, 0x2u);  // 000574E5 push 0x02
    Push(c, c.eax);  // 000574E7 push eax
    CallAt(c, 0x001F019A, 0x000574ED);  // 000574E8 call 0x001F019A
    c.ecx = R32(c.esi);  // 000574ED mov ecx, [esi]
    c.ebx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esp + 0x30u)))));  // 000574EF movsx ebx, word ptr [esp+0x30]
    Push(c, c.ecx);  // 000574F4 push ecx
    Push(c, 0x1u);  // 000574F5 push 0x01
    c.edx = c.esp + 0x38u;  // 000574F7 lea edx, [esp+0x38]
    Push(c, 0x2u);  // 000574FB push 0x02
    Push(c, c.edx);  // 000574FD push edx
    CallAt(c, 0x001F019A, 0x00057503);  // 000574FE call 0x001F019A
    c.esp = c.esp + 0x30u;  // 00057503 add esp, 0x30
    if (c.edi != 0) goto loc_00057524;  // 00057508 jnz 0x00057524
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esp + 0x10u)))));  // 0005750A movsx ecx, word ptr [esp+0x10]
    c.eax = R32(c.esi + 0x34u);  // 0005750F mov eax, [esi+0x34]
    if (c.ecx == c.eax) {  // 00057514 jnz 0x0005751F
        if (c.eax == 0) goto loc_00057524;  // 00057518 jz 0x00057524
        if (c.eax == 0x8u) goto loc_00057524;  // 0005751D jz 0x00057524
    }
    c.edi = 0xFFFFFF99u;  // 0005751F mov edi, 0xFFFFFF99
loc_00057524:
    c.edx = R32(c.esi);  // 00057524 mov edx, [esi]
    Push(c, c.edx);  // 00057526 push edx
    Push(c, 0x1u);  // 00057527 push 0x01
    c.eax = c.esp + 0x18u;  // 00057529 lea eax, [esp+0x18]
    Push(c, 0x4u);  // 0005752D push 0x04
    Push(c, c.eax);  // 0005752F push eax
    CallAt(c, 0x001F019A, 0x00057535);  // 00057530 call 0x001F019A
    c.ecx = R32(c.esi);  // 00057535 mov ecx, [esi]
    Push(c, c.ecx);  // 00057537 push ecx
    Push(c, 0x1u);  // 00057538 push 0x01
    c.edx = c.esp + 0x28u;  // 0005753A lea edx, [esp+0x28]
    Push(c, 0x4u);  // 0005753E push 0x04
    Push(c, c.edx);  // 00057540 push edx
    CallAt(c, 0x001F019A, 0x00057546);  // 00057541 call 0x001F019A
    c.esp = c.esp + 0x20u;  // 00057546 add esp, 0x20
    if (c.edi != 0) goto loc_00057560;  // 0005754B jnz 0x00057560
    c.eax = R32(c.esp + 0x10u);  // 0005754D mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x3Cu)) goto loc_00057560;  // 00057554 jz 0x00057560
    if (((c.ebx & 0xFF) & 0x8u) != 0) goto loc_00057560;  // 00057559 jnz 0x00057560
    c.edi = 0xFFFFFF99u;  // 0005755B mov edi, 0xFFFFFF99
loc_00057560:
    c.ecx = R32(c.esi);  // 00057560 mov ecx, [esi]
    Push(c, c.ecx);  // 00057562 push ecx
    Push(c, 0x1u);  // 00057563 push 0x01
    c.edx = c.esp + 0x18u;  // 00057565 lea edx, [esp+0x18]
    Push(c, 0x4u);  // 00057569 push 0x04
    Push(c, c.edx);  // 0005756B push edx
    CallAt(c, 0x001F019A, 0x00057571);  // 0005756C call 0x001F019A
    c.esp = c.esp + 0x10u;  // 00057571 add esp, 0x10
    if (c.edi != 0) goto loc_0005758B;  // 00057576 jnz 0x0005758B
    c.eax = R32(c.esp + 0x10u);  // 00057578 mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x40u)) goto loc_0005758B;  // 0005757F jz 0x0005758B
    if (((c.ebx & 0xFF) & 0x8u) != 0) goto loc_0005758B;  // 00057584 jnz 0x0005758B
    c.edi = 0xFFFFFF99u;  // 00057586 mov edi, 0xFFFFFF99
loc_0005758B:
    c.ecx = R32(c.esi);  // 0005758B mov ecx, [esi]
    Push(c, c.ecx);  // 0005758D push ecx
    Push(c, 0x1u);  // 0005758E push 0x01
    c.edx = c.esp + 0x18u;  // 00057590 lea edx, [esp+0x18]
    Push(c, 0x4u);  // 00057594 push 0x04
    Push(c, c.edx);  // 00057596 push edx
    CallAt(c, 0x001F019A, 0x0005759C);  // 00057597 call 0x001F019A
    c.esp = c.esp + 0x10u;  // 0005759C add esp, 0x10
    if (c.edi != 0) goto loc_000575B6;  // 000575A1 jnz 0x000575B6
    c.eax = R32(c.esp + 0x10u);  // 000575A3 mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x44u)) goto loc_000575B6;  // 000575AA jz 0x000575B6
    if (((c.ebx & 0xFF) & 0x8u) != 0) goto loc_000575B6;  // 000575AF jnz 0x000575B6
    c.edi = 0xFFFFFF99u;  // 000575B1 mov edi, 0xFFFFFF99
loc_000575B6:
    c.ecx = R32(c.esi);  // 000575B6 mov ecx, [esi]
    Push(c, c.ecx);  // 000575B8 push ecx
    Push(c, 0x1u);  // 000575B9 push 0x01
    c.edx = c.esp + 0x18u;  // 000575BB lea edx, [esp+0x18]
    Push(c, 0x2u);  // 000575BF push 0x02
    Push(c, c.edx);  // 000575C1 push edx
    CallAt(c, 0x001F019A, 0x000575C7);  // 000575C2 call 0x001F019A
    c.ebx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esp + 0x20u)))));  // 000575C7 movsx ebx, word ptr [esp+0x20]
    c.esp = c.esp + 0x10u;  // 000575CC add esp, 0x10
    if (c.edi != 0) goto loc_000575DD;  // 000575D1 jnz 0x000575DD
    if (c.ebx == R32(c.esi + 0x48u)) goto loc_000575DD;  // 000575D6 jz 0x000575DD
    c.edi = 0xFFFFFF99u;  // 000575D8 mov edi, 0xFFFFFF99
loc_000575DD:
    W32(c.ebp, R32(c.ebp) + c.ebx);  // 000575DD add [ebp], ebx
    c.eax = R32(c.esi);  // 000575E0 mov eax, [esi]
    Push(c, c.eax);  // 000575E2 push eax
    Push(c, 0x1u);  // 000575E3 push 0x01
    c.ecx = c.esp + 0x18u;  // 000575E5 lea ecx, [esp+0x18]
    Push(c, 0x2u);  // 000575E9 push 0x02
    Push(c, c.ecx);  // 000575EB push ecx
    CallAt(c, 0x001F019A, 0x000575F1);  // 000575EC call 0x001F019A
    c.edx = R32(c.esi + 0x78u);  // 000575F1 mov edx, [esi+0x78]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esp + 0x20u)))));  // 000575F4 movsx eax, word ptr [esp+0x20]
    c.ecx = c.edx + c.ebx * 1 + 0x1Eu;  // 000575F9 lea ecx, [edx+ebx*1+0x1E]
    c.edx = R32(c.esp + 0x24u);  // 000575FD mov edx, [esp+0x24]
    W32(c.edx, c.ecx);  // 00057601 mov [edx], ecx
    c.ecx = R32(c.esp + 0x28u);  // 00057603 mov ecx, [esp+0x28]
    W32(c.ecx, c.eax);  // 00057607 mov [ecx], eax
    c.ecx = R32(c.ebp);  // 00057609 mov ecx, [ebp]
    c.esp = c.esp + 0x10u;  // 0005760C add esp, 0x10
    c.ecx = c.ecx + c.eax;  // 0005760F add ecx, eax
    c.ebx = Pop(c);  // 00057611 pop ebx
    c.eax = c.edi;  // 00057612 mov eax, edi
    c.edi = Pop(c);  // 00057614 pop edi
    W32(c.ebp, c.ecx);  // 00057615 mov [ebp], ecx
    c.ebp = Pop(c);  // 00057618 pop ebp
    return Ret(c);  // 00057619 ret
}

// unzCloseCurrentFile (000578F0): (file) minizip's close of the entry being read: UNZ_CRCERROR (-105) when all was read and the CRC differs, the read buffer freed, the inflate stream ended (inflateEnd) when it was set up, and the read state freed and cleared (+0x7C); returns 0 or that error, UNZ_PARAMERROR (-102) for no file or no open entry
void unzCloseCurrentFile(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 000578F0 push ebx
    Push(c, c.edi);  // 000578F1 push edi
    c.edi = R32(c.esp + 0xCu);  // 000578F2 mov edi, [esp+0x0C]
    c.ebx = 0u;  // 000578F6 xor ebx, ebx
    if (c.edi == 0) {  // 000578FA jnz 0x00057904
        c.edi = Pop(c);  // 000578FC pop edi
        c.eax = 0xFFFFFF9Au;  // 000578FD mov eax, 0xFFFFFF9A
        c.ebx = Pop(c);  // 00057902 pop ebx
        return Ret(c);  // 00057903 ret
    }
    Push(c, c.esi);  // 00057904 push esi
    c.esi = R32(c.edi + 0x7Cu);  // 00057905 mov esi, [edi+0x7C]
    if (c.esi == 0) {  // 0005790A jnz 0x00057915
        c.esi = Pop(c);  // 0005790C pop esi
        c.edi = Pop(c);  // 0005790D pop edi
        c.eax = 0xFFFFFF9Au;  // 0005790E mov eax, 0xFFFFFF9A
        c.ebx = Pop(c);  // 00057913 pop ebx
        return Ret(c);  // 00057914 ret
    }
    c.eax = R32(c.esi + 0x5Cu);  // 00057915 mov eax, [esi+0x5C]
    if (c.eax != 0) goto loc_00057929;  // 0005791A jnz 0x00057929
    c.eax = R32(c.esi + 0x50u);  // 0005791C mov eax, [esi+0x50]
    if (c.eax == R32(c.esi + 0x54u)) goto loc_00057929;  // 00057922 jz 0x00057929
    c.ebx = 0xFFFFFF97u;  // 00057924 mov ebx, 0xFFFFFF97
loc_00057929:
    c.ecx = R32(c.esi);  // 00057929 mov ecx, [esi]
    Push(c, c.ecx);  // 0005792B push ecx
    CallAt(c, 0x001F0C69, 0x00057931);  // 0005792C call 0x001F0C69
    c.eax = R32(c.esi + 0x40u);  // 00057931 mov eax, [esi+0x40]
    c.esp = c.esp + 0x4u;  // 00057934 add esp, 0x04
    ua = c.eax;
    W32(c.esi, 0x0u);  // 00057939 mov dword ptr [esi], 0x00
    if (ua != 0) {  // 0005793F jz 0x0005794D
        c.edx = c.esi + 0x4u;  // 00057941 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00057944 push edx
        CallAt(c, 0x00057EB0, 0x0005794A);  // 00057945 call 0x00057EB0
        c.esp = c.esp + 0x4u;  // 0005794A add esp, 0x04
    }
    Push(c, c.esi);  // 0005794D push esi
    W32(c.esi + 0x40u, 0x0u);  // 0005794E mov dword ptr [esi+0x40], 0x00
    CallAt(c, 0x001F0C69, 0x0005795A);  // 00057955 call 0x001F0C69
    c.esp = c.esp + 0x4u;  // 0005795A add esp, 0x04
    c.esi = Pop(c);  // 0005795D pop esi
    W32(c.edi + 0x7Cu, 0x0u);  // 0005795E mov dword ptr [edi+0x7C], 0x00
    c.edi = Pop(c);  // 00057965 pop edi
    c.eax = c.ebx;  // 00057966 mov eax, ebx
    c.ebx = Pop(c);  // 00057968 pop ebx
    return Ret(c);  // 00057969 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00056C20) { decomp::unzlocal_SearchCentralDir(ctx); }
DECOMP_FUNC(000572F0) { decomp::unzSetCurrentFileInfoPosition(ctx); }
DECOMP_FUNC(00057470) { decomp::unzlocal_CheckCurrentFileCoherencyHeader(ctx); }
DECOMP_FUNC(000578F0) { decomp::unzCloseCurrentFile(ctx); }
