// qcommon/common: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// FS_ReturnPath (00295D90)
// FS_ReturnPath: a file name's folder part (up to its last / or \) copied into path, and the number of folders in it
// written to *depth (one less when the name ends in a slash). Returns the place of the last slash; ecx and edx as the
// game leaves them
void FS_ReturnPath(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00295D90 push ebx
    Push(c, c.ebp);  // 00295D91 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00295D92 mov ebp, [esp+0x0C]
    c.ebx = 0u;  // 00295D96 xor ebx, ebx
    W8(c.ebp, uint8_t((c.ebx & 0xFF)));  // 00295D98 mov byte ptr [ebp], bl
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 00295D9B mov dl, byte ptr [ecx]
    Push(c, c.esi);  // 00295D9D push esi
    c.eax = 0u;  // 00295D9E xor eax, eax
    c.esi = 0u;  // 00295DA0 xor esi, esi
    if ((c.edx & 0xFF) == 0) goto loc_00295DBC;  // 00295DA4 jz 0x00295DBC
loc_00295DA6:
    if ((c.edx & 0xFF) != 0x2Fu) {  // 00295DA9 jz 0x00295DB0
        if ((c.edx & 0xFF) != 0x5Cu) goto loc_00295DB3;  // 00295DAE jnz 0x00295DB3
    }
    c.eax = c.esi;  // 00295DB0 mov eax, esi
    c.ebx = c.ebx + 1u;  // 00295DB2 inc ebx
loc_00295DB3:
    SetLow8(c.edx, uint32_t(R8(c.esi + c.ecx * 1 + 0x1u)));  // 00295DB3 mov dl, byte ptr [esi+ecx*1+0x01]
    c.esi = c.esi + 1u;  // 00295DB7 inc esi
    if ((c.edx & 0xFF) != 0) goto loc_00295DA6;  // 00295DBA jnz 0x00295DA6
loc_00295DBC:
    Push(c, c.edi);  // 00295DBC push edi
    c.edi = c.ebp;  // 00295DBD mov edi, ebp
    c.edi = c.edi - c.ecx;  // 00295DBF sub edi, ecx
loc_00295DC1:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 00295DC1 mov dl, byte ptr [ecx]
    W8(c.edi + c.ecx * 1, uint8_t((c.edx & 0xFF)));  // 00295DC3 mov byte ptr [edi+ecx*1], dl
    c.ecx = c.ecx + 1u;  // 00295DC6 inc ecx
    if ((c.edx & 0xFF) != 0) goto loc_00295DC1;  // 00295DC9 jnz 0x00295DC1
    c.ecx = c.eax + 0x1u;  // 00295DCB lea ecx, [eax+0x01]
    ua = c.ecx; ub = c.esi;
    W8(c.eax + c.ebp * 1, uint8_t((c.edx & 0xFF)));  // 00295DD0 mov byte ptr [eax+ebp*1], dl
    c.edi = Pop(c);  // 00295DD3 pop edi
    if (ua == ub) {  // 00295DD4 jnz 0x00295DE1
        c.edx = R32(c.esp + 0x14u);  // 00295DD6 mov edx, [esp+0x14]
        c.esi = Pop(c);  // 00295DDA pop esi
        c.ebx = c.ebx - 1u;  // 00295DDB dec ebx
        c.ebp = Pop(c);  // 00295DDC pop ebp
        W32(c.edx, c.ebx);  // 00295DDD mov [edx], ebx
        c.ebx = Pop(c);  // 00295DDF pop ebx
        return Ret(c);  // 00295DE0 ret
    }
    c.ecx = R32(c.esp + 0x14u);  // 00295DE1 mov ecx, [esp+0x14]
    c.esi = Pop(c);  // 00295DE5 pop esi
    c.ebp = Pop(c);  // 00295DE6 pop ebp
    W32(c.ecx, c.ebx);  // 00295DE7 mov [ecx], ebx
    c.ebx = Pop(c);  // 00295DE9 pop ebx
    return Ret(c);  // 00295DEA ret
}

// FS_CreatePath (00295EB0)
// FS_CreatePath: 1 when the path holds either of the two strings at 0x8380a4 and 0x8380a0 (".." and "::"), which the
// game refuses; else the path walked from its second character (each '\\' written back as it is) and 0
void FS_CreatePath(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0x8380A4u);  // 00295EB0 push 0x8380A4
    Push(c, c.esi);  // 00295EB5 push esi
    CallAt(c, 0x001EFB10, 0x00295EBB);  // 00295EB6 call 0x001EFB10
    c.esp = c.esp + 0x8u;  // 00295EBB add esp, 0x08
    if (c.eax != 0) goto loc_00295EF3;  // 00295EC0 jnz 0x00295EF3
    Push(c, 0x8380A0u);  // 00295EC2 push 0x8380A0
    Push(c, c.esi);  // 00295EC7 push esi
    CallAt(c, 0x001EFB10, 0x00295ECD);  // 00295EC8 call 0x001EFB10
    c.esp = c.esp + 0x8u;  // 00295ECD add esp, 0x08
    if (c.eax != 0) goto loc_00295EF3;  // 00295ED2 jnz 0x00295EF3
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x1u)));  // 00295ED4 mov cl, byte ptr [esi+0x01]
    ua = (c.ecx & 0xFF);
    c.eax = c.esi + 0x1u;  // 00295ED9 lea eax, [esi+0x01]
    if (ua == 0) goto loc_00295EF0;  // 00295EDC jz 0x00295EF0
    // 00295EDE mov edi, edi (filler)
loc_00295EE0:
    if (uint32_t(R8(c.eax)) == 0x5Cu) {  // 00295EE3 jnz 0x00295EE8
        W8(c.eax, uint8_t(0x5Cu));  // 00295EE5 mov byte ptr [eax], 0x5C
    }
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 00295EE8 mov cl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 00295EEB inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_00295EE0;  // 00295EEE jnz 0x00295EE0
loc_00295EF0:
    c.eax = 0u;  // 00295EF0 xor eax, eax
    return Ret(c);  // 00295EF2 ret
loc_00295EF3:
    c.eax = 0x1u;  // 00295EF3 mov eax, 0x01
    return Ret(c);  // 00295EF8 ret
}

// FS_HashFileName (00295F90)
// FS_HashFileName: a file name's hash for a table of size entries (a power of two): each character made lower case
// (\ as /) times 0x77 plus its place, summed up to the end or a dot, folded by two arithmetic shifts of 10
void FS_HashFileName(X86Context& c) {
    Push(c, c.esi);  // 00295F90 push esi
    c.esi = c.eax;  // 00295F91 mov esi, eax
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 00295F93 mov al, byte ptr [esi]
    Push(c, c.edi);  // 00295F95 push edi
    c.edi = 0u;  // 00295F96 xor edi, edi
    if ((c.eax & 0xFF) == 0) goto loc_00295FD0;  // 00295F9A jz 0x00295FD0
    Push(c, c.ebx);  // 00295F9C push ebx
    c.ebx = 0x77u;  // 00295F9D mov ebx, 0x77
    c.ebx = c.ebx - c.esi;  // 00295FA2 sub ebx, esi
loc_00295FA4:
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.esi)))));  // 00295FA4 movsx eax, byte ptr [esi]
    Push(c, c.eax);  // 00295FA7 push eax
    CallAt(c, 0x001EED48, 0x00295FAD);  // 00295FA8 call 0x001EED48
    c.esp = c.esp + 0x4u;  // 00295FAD add esp, 0x04
    if (c.eax != 0x2Eu) {  // 00295FB3 jz 0x00295FCF
        if (c.eax == 0x5Cu) {  // 00295FB8 jnz 0x00295FBF
            c.eax = 0x2Fu;  // 00295FBA mov eax, 0x2F
        }
        c.ecx = c.ebx + c.esi * 1;  // 00295FBF lea ecx, [ebx+esi*1]
        c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(c.eax));  // 00295FC2 imul ecx, eax
        SetLow8(c.eax, uint32_t(R8(c.esi + 0x1u)));  // 00295FC5 mov al, byte ptr [esi+0x01]
        c.edi = c.edi + c.ecx;  // 00295FC8 add edi, ecx
        c.esi = c.esi + 1u;  // 00295FCA inc esi
        if ((c.eax & 0xFF) != 0) goto loc_00295FA4;  // 00295FCD jnz 0x00295FA4
    }
    c.ebx = Pop(c);  // 00295FCF pop ebx
loc_00295FD0:
    c.edx = R32(c.esp + 0xCu);  // 00295FD0 mov edx, [esp+0x0C]
    c.eax = c.edi;  // 00295FD4 mov eax, edi
    c.eax = uint32_t(int32_t(c.eax) >> 10u);  // 00295FD6 sar eax, 0x0A
    c.eax = c.eax ^ c.edi;  // 00295FD9 xor eax, edi
    c.eax = uint32_t(int32_t(c.eax) >> 10u);  // 00295FDB sar eax, 0x0A
    c.eax = c.eax ^ c.edi;  // 00295FDE xor eax, edi
    c.edx = c.edx - 1u;  // 00295FE0 dec edx
    c.edi = Pop(c);  // 00295FE1 pop edi
    c.eax = c.eax & c.edx;  // 00295FE2 and eax, edx
    c.esi = Pop(c);  // 00295FE4 pop esi
    return Ret(c);  // 00295FE5 ret
}

// FS_FreeFileList (002979F0)
// FS_FreeFileList: a file list's names freed, then the list
void FS_FreeFileList(X86Context& c) {
    Push(c, c.edi);  // 002979F0 push edi
    c.edi = R32(c.esp + 0x8u);  // 002979F1 mov edi, [esp+0x08]
    if (c.edi == 0) goto loc_00297A1F;  // 002979F7 jz 0x00297A1F
    c.eax = R32(c.edi);  // 002979F9 mov eax, [edi]
    if (c.eax == 0) goto loc_00297A16;  // 002979FD jz 0x00297A16
    Push(c, c.esi);  // 002979FF push esi
    c.esi = c.edi;  // 00297A00 mov esi, edi
loc_00297A02:
    Push(c, c.eax);  // 00297A02 push eax
    CallAt(c, 0x000428D0, 0x00297A08);  // 00297A03 call 0x000428D0
    c.eax = R32(c.esi + 0x4u);  // 00297A08 mov eax, [esi+0x04]
    c.esi = c.esi + 0x4u;  // 00297A0B add esi, 0x04
    c.esp = c.esp + 0x4u;  // 00297A0E add esp, 0x04
    if (c.eax != 0) goto loc_00297A02;  // 00297A13 jnz 0x00297A02
    c.esi = Pop(c);  // 00297A15 pop esi
loc_00297A16:
    Push(c, c.edi);  // 00297A16 push edi
    CallAt(c, 0x000428D0, 0x00297A1C);  // 00297A17 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 00297A1C add esp, 0x04
loc_00297A1F:
    c.edi = Pop(c);  // 00297A1F pop edi
    return Ret(c);  // 00297A20 ret
}

// FS_FreeFile (00297A30)
// FS_FreeFile: a file's buffer from FS_ReadFile given back (Z_Free) and the count of loaded files (0x00940a0c) taken
// down; an error (Com_Error) for a null buffer
void FS_FreeFile(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00297A30 mov eax, [esp+0x04]
    if (c.eax == 0) {  // 00297A36 jnz 0x00297A46
        Push(c, 0x837F10u);  // 00297A38 push 0x837F10
        Push(c, c.eax);  // 00297A3D push eax
        CallAt(c, 0x002938F0, 0x00297A43);  // 00297A3E call 0x002938F0
        c.esp = c.esp + 0x8u;  // 00297A43 add esp, 0x08
    }
    W32(0x940A0Cu, R32(0x940A0Cu) - 1u);  // 00297A46 dec [0x00940A0C]
    W32(c.esp + 0x4u, c.eax);  // 00297A4C mov [esp+0x04], eax
    return Jump(c, 0x000428D0);  // 00297A50 jmp 0x000428D0
}

// FS_FilenameCompare (00297D10)
// FS_FilenameCompare: two file names compared without case (a-z made upper case), \ and : counting as /: 0 when they
// match, else -1. ecx the last character of s1 read and edx the place reached in s2, as the game leaves them
void FS_FilenameCompare(X86Context& c) {
    Push(c, c.esi);  // 00297D10 push esi
    c.esi = c.eax;  // 00297D11 mov esi, eax
loc_00297D13:
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.edx)))));  // 00297D13 movsx eax, byte ptr [edx]
    c.ecx = uint32_t(int32_t(int8_t(uint32_t(R8(c.esi)))));  // 00297D16 movsx ecx, byte ptr [esi]
    c.edx = c.edx + 1u;  // 00297D19 inc edx
    c.esi = c.esi + 1u;  // 00297D1A inc esi
    if (int32_t(c.eax) < int32_t(0x61u)) goto loc_00297D28;  // 00297D1E jl 0x00297D28
    if (int32_t(c.eax) > int32_t(0x7Au)) goto loc_00297D28;  // 00297D23 jnle 0x00297D28
    c.eax = c.eax - 0x20u;  // 00297D25 sub eax, 0x20
loc_00297D28:
    if (int32_t(c.ecx) < int32_t(0x61u)) goto loc_00297D35;  // 00297D2B jl 0x00297D35
    if (int32_t(c.ecx) > int32_t(0x7Au)) goto loc_00297D35;  // 00297D30 jnle 0x00297D35
    c.ecx = c.ecx - 0x20u;  // 00297D32 sub ecx, 0x20
loc_00297D35:
    if (c.eax != 0x5Cu) {  // 00297D38 jz 0x00297D3F
        if (c.eax != 0x3Au) goto loc_00297D44;  // 00297D3D jnz 0x00297D44
    }
    c.eax = 0x2Fu;  // 00297D3F mov eax, 0x2F
loc_00297D44:
    if (c.ecx != 0x5Cu) {  // 00297D47 jz 0x00297D4E
        if (c.ecx != 0x3Au) goto loc_00297D53;  // 00297D4C jnz 0x00297D53
    }
    c.ecx = 0x2Fu;  // 00297D4E mov ecx, 0x2F
loc_00297D53:
    if (c.eax == c.ecx) {  // 00297D55 jnz 0x00297D5D
        if (c.eax != 0) goto loc_00297D13;  // 00297D59 jnz 0x00297D13
        c.esi = Pop(c);  // 00297D5B pop esi
        return Ret(c);  // 00297D5C ret
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 00297D5D or eax, 0xFFFFFFFF
    c.esi = Pop(c);  // 00297D60 pop esi
    return Ret(c);  // 00297D61 ret
}

// Cvar_Shutdown (00299670): every cvar's strings and name freed through the hash chains and the cvar globals cleared
void Cvar_Shutdown(X86Context& c) {
    Push(c, c.ebx);  // 00299670 push ebx
    Push(c, c.esi);  // 00299671 push esi
    Push(c, c.edi);  // 00299672 push edi
    c.edi = 0u;  // 00299673 xor edi, edi
    c.ebx = 0u;  // 00299675 xor ebx, ebx
    goto loc_00299680;  // 00299677 jmp 0x00299680
loc_00299680:
    c.esi = R32(c.ebx + 0x9472F8u);  // 00299680 mov esi, [ebx+0x9472F8]
    if (c.esi == c.edi) goto loc_002996DD;  // 00299688 jz 0x002996DD
    // 0029968A lea ebx, [ebx] (filler)
loc_00299690:
    c.eax = R32(c.esi + 0xCu);  // 00299690 mov eax, [esi+0x0C]
    if (c.eax != c.edi) {  // 00299695 jz 0x002996A3
        Push(c, c.eax);  // 00299697 push eax
        CallAt(c, 0x000428D0, 0x0029969D);  // 00299698 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0029969D add esp, 0x04
        W32(c.esi + 0xCu, c.edi);  // 002996A0 mov [esi+0x0C], edi
    }
    c.eax = R32(c.esi + 0x4u);  // 002996A3 mov eax, [esi+0x04]
    if (c.eax != c.edi) {  // 002996A8 jz 0x002996B6
        Push(c, c.eax);  // 002996AA push eax
        CallAt(c, 0x000428D0, 0x002996B0);  // 002996AB call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002996B0 add esp, 0x04
        W32(c.esi + 0x4u, c.edi);  // 002996B3 mov [esi+0x04], edi
    }
    c.eax = R32(c.esi + 0x8u);  // 002996B6 mov eax, [esi+0x08]
    if (c.eax != c.edi) {  // 002996BB jz 0x002996C9
        Push(c, c.eax);  // 002996BD push eax
        CallAt(c, 0x000428D0, 0x002996C3);  // 002996BE call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002996C3 add esp, 0x04
        W32(c.esi + 0x8u, c.edi);  // 002996C6 mov [esi+0x08], edi
    }
    c.eax = R32(c.esi);  // 002996C9 mov eax, [esi]
    Push(c, c.eax);  // 002996CB push eax
    CallAt(c, 0x000428D0, 0x002996D1);  // 002996CC call 0x000428D0
    W32(c.esi, c.edi);  // 002996D1 mov [esi], edi
    c.esi = R32(c.esi + 0x28u);  // 002996D3 mov esi, [esi+0x28]
    c.esp = c.esp + 0x4u;  // 002996D6 add esp, 0x04
    if (c.esi != c.edi) goto loc_00299690;  // 002996DB jnz 0x00299690
loc_002996DD:
    W32(c.ebx + 0x9472F8u, c.edi);  // 002996DD mov [ebx+0x9472F8], edi
    c.ebx = c.ebx + 0x4u;  // 002996E3 add ebx, 0x04
    if (c.ebx < 0x400u) goto loc_00299680;  // 002996EC jb 0x00299680
    W32(0x9476F8u, c.edi);  // 002996EE mov [0x009476F8], edi
    W32(0x93FCECu, c.edi);  // 002996F4 mov [0x0093FCEC], edi
    W32(0x940358u, c.edi);  // 002996FA mov [0x00940358], edi
    W32(0x9403ECu, c.edi);  // 00299700 mov [0x009403EC], edi
    c.edi = Pop(c);  // 00299706 pop edi
    c.esi = Pop(c);  // 00299707 pop esi
    c.ebx = Pop(c);  // 00299708 pop ebx
    return Ret(c);  // 00299709 ret
}

// Com_PushEvent (00299800)
// Com_PushEvent: an event (0x18 bytes) copied into the pushed-event queue; when the queue is full the oldest is
// dropped (its data freed) and the overflow flag set, else the flag is cleared. eax the new head, ecx and edx the
// event's last two words
void Com_PushEvent(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x95F588u);  // 00299800 mov ecx, [0x0095F588]
    c.edx = R32(0x95F58Cu);  // 00299806 mov edx, [0x0095F58C]
    c.eax = c.ecx;  // 0029980C mov eax, ecx
    c.eax = c.eax & 0x3Fu;  // 0029980E and eax, 0x3F
    Push(c, c.esi);  // 00299811 push esi
    c.ecx = c.ecx - c.edx;  // 00299812 sub ecx, edx
    ua = c.ecx; ub = 0x40u;
    c.esi = c.eax + c.eax * 2;  // 00299817 lea esi, [eax+eax*2]
    c.esi = c.esi * 8 + 0x940400u;  // 0029981A lea esi, [esi*8+0x940400]
    if (int32_t(ua) >= int32_t(ub)) {  // 00299821 jl 0x0029984E
        c.eax = R32(0x98AD44u);  // 00299823 mov eax, [0x0098AD44]
        if (c.eax == 0) {  // 0029982A jnz 0x00299836
            W32(0x98AD44u, 0x1u);  // 0029982C mov dword ptr [0x0098AD44], 0x01
        }
        c.eax = R32(c.esi + 0x14u);  // 00299836 mov eax, [esi+0x14]
        if (c.eax != 0) {  // 0029983B jz 0x00299846
            Push(c, c.eax);  // 0029983D push eax
            CallAt(c, 0x000428D0, 0x00299843);  // 0029983E call 0x000428D0
            c.esp = c.esp + 0x4u;  // 00299843 add esp, 0x04
        }
        W32(0x95F58Cu, R32(0x95F58Cu) + 1u);  // 00299846 inc [0x0095F58C]
        goto loc_00299858;  // 0029984C jmp 0x00299858
    }
    W32(0x98AD44u, 0x0u);  // 0029984E mov dword ptr [0x0098AD44], 0x00
loc_00299858:
    c.eax = R32(c.edi);  // 00299858 mov eax, [edi]
    W32(c.esi, c.eax);  // 0029985A mov [esi], eax
    c.ecx = R32(c.edi + 0x4u);  // 0029985C mov ecx, [edi+0x04]
    W32(c.esi + 0x4u, c.ecx);  // 0029985F mov [esi+0x04], ecx
    c.edx = R32(c.edi + 0x8u);  // 00299862 mov edx, [edi+0x08]
    W32(c.esi + 0x8u, c.edx);  // 00299865 mov [esi+0x08], edx
    c.eax = R32(c.edi + 0xCu);  // 00299868 mov eax, [edi+0x0C]
    W32(c.esi + 0xCu, c.eax);  // 0029986B mov [esi+0x0C], eax
    c.ecx = R32(c.edi + 0x10u);  // 0029986E mov ecx, [edi+0x10]
    c.eax = R32(0x95F588u);  // 00299871 mov eax, [0x0095F588]
    W32(c.esi + 0x10u, c.ecx);  // 00299876 mov [esi+0x10], ecx
    c.edx = R32(c.edi + 0x14u);  // 00299879 mov edx, [edi+0x14]
    c.eax = c.eax + 1u;  // 0029987C inc eax
    W32(c.esi + 0x14u, c.edx);  // 0029987D mov [esi+0x14], edx
    W32(0x95F588u, c.eax);  // 00299880 mov [0x0095F588], eax
    c.esi = Pop(c);  // 00299885 pop esi
    return Ret(c);  // 00299886 ret
}

// CopyString (00299C80)
// CopyString: a text (ebx) copied into a zeroed zone block of its length; the copy in eax
void CopyString(X86Context& c) {
    c.eax = c.ebx;  // 00299C80 mov eax, ebx
    c.edx = c.eax + 0x1u;  // 00299C82 lea edx, [eax+0x01]
loc_00299C85:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00299C85 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 00299C87 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_00299C85;  // 00299C8A jnz 0x00299C85
    Push(c, c.esi);  // 00299C8C push esi
    c.eax = c.eax - c.edx;  // 00299C8D sub eax, edx
    c.esi = c.eax + 0x1u;  // 00299C8F lea esi, [eax+0x01]
    Push(c, c.edi);  // 00299C92 push edi
    Push(c, c.esi);  // 00299C93 push esi
    CallAt(c, 0x00042C10, 0x00299C99);  // 00299C94 call 0x00042C10
    Push(c, c.esi);  // 00299C99 push esi
    c.edi = c.eax;  // 00299C9A mov edi, eax
    Push(c, 0x0u);  // 00299C9C push 0x00
    Push(c, c.edi);  // 00299C9E push edi
    CallAt(c, 0x002971A0, 0x00299CA4);  // 00299C9F call 0x002971A0
    c.ecx = c.edi;  // 00299CA4 mov ecx, edi
    c.esp = c.esp + 0x10u;  // 00299CA6 add esp, 0x10
    c.eax = c.ebx;  // 00299CA9 mov eax, ebx
    c.ecx = c.ecx - c.ebx;  // 00299CAB sub ecx, ebx
    // 00299CAD lea ecx, [ecx] (filler)
loc_00299CB0:
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 00299CB0 mov dl, byte ptr [eax]
    W8(c.ecx + c.eax * 1, uint8_t((c.edx & 0xFF)));  // 00299CB2 mov byte ptr [ecx+eax*1], dl
    c.eax = c.eax + 1u;  // 00299CB5 inc eax
    if ((c.edx & 0xFF) != 0) goto loc_00299CB0;  // 00299CB8 jnz 0x00299CB0
    c.eax = c.edi;  // 00299CBA mov eax, edi
    c.edi = Pop(c);  // 00299CBC pop edi
    c.esi = Pop(c);  // 00299CBD pop esi
    return Ret(c);  // 00299CBE ret
}

// FS_AddFileToList (0029A810)
// FS_AddFileToList: a file name (esi) added to a list of up to 0xfff names unless one already matches it (Q_stricmpn
// 0x441c0, 99999 characters): a zeroed copy made with Z_Malloc (0x42c10) and memset (0x2971a0), the count plus one
// returned; the count as it was when full or found. ecx and edx as the game leaves them
void FS_AddFileToList(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0029A810 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0029A811 mov ebp, [esp+0x0C]
    if (c.ebp == 0xFFFu) {  // 0029A81B jnz 0x0029A821
        c.eax = c.ebp;  // 0029A81D mov eax, ebp
        c.ebp = Pop(c);  // 0029A81F pop ebp
        return Ret(c);  // 0029A820 ret
    }
    Push(c, c.edi);  // 0029A821 push edi
    c.edi = 0u;  // 0029A822 xor edi, edi
    if (int32_t(c.ebp) <= 0) goto loc_0029A857;  // 0029A826 jle 0x0029A857
    goto loc_0029A830;  // 0029A828 jmp 0x0029A830
loc_0029A830:
    ua = c.esi;
    c.eax = R32(c.esp + 0xCu);  // 0029A832 mov eax, [esp+0x0C]
    c.eax = R32(c.eax + c.edi * 4);  // 0029A836 mov eax, [eax+edi*4]
    if (ua == 0) goto loc_0029A852;  // 0029A839 jz 0x0029A852
    if (c.eax == 0) goto loc_0029A852;  // 0029A83D jz 0x0029A852
    Push(c, 0x1869Fu);  // 0029A83F push 0x1869F
    Push(c, c.eax);  // 0029A844 push eax
    Push(c, c.esi);  // 0029A845 push esi
    CallAt(c, 0x000441C0, 0x0029A84B);  // 0029A846 call 0x000441C0
    c.esp = c.esp + 0xCu;  // 0029A84B add esp, 0x0C
    if (c.eax == 0) goto loc_0029A89F;  // 0029A850 jz 0x0029A89F
loc_0029A852:
    c.edi = c.edi + 1u;  // 0029A852 inc edi
    if (int32_t(c.edi) < int32_t(c.ebp)) goto loc_0029A830;  // 0029A855 jl 0x0029A830
loc_0029A857:
    c.eax = c.esi;  // 0029A857 mov eax, esi
    c.edx = c.eax + 0x1u;  // 0029A859 lea edx, [eax+0x01]
    // 0029A85C lea esp, [esp] (filler)
loc_0029A860:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0029A860 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 0029A862 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_0029A860;  // 0029A865 jnz 0x0029A860
    c.eax = c.eax - c.edx;  // 0029A867 sub eax, edx
    c.edi = c.eax + 0x1u;  // 0029A869 lea edi, [eax+0x01]
    Push(c, c.ebx);  // 0029A86C push ebx
    Push(c, c.edi);  // 0029A86D push edi
    CallAt(c, 0x00042C10, 0x0029A873);  // 0029A86E call 0x00042C10
    Push(c, c.edi);  // 0029A873 push edi
    c.ebx = c.eax;  // 0029A874 mov ebx, eax
    Push(c, 0x0u);  // 0029A876 push 0x00
    Push(c, c.ebx);  // 0029A878 push ebx
    CallAt(c, 0x002971A0, 0x0029A87E);  // 0029A879 call 0x002971A0
    c.edi = c.ebx;  // 0029A87E mov edi, ebx
    c.esp = c.esp + 0x10u;  // 0029A880 add esp, 0x10
    c.eax = c.esi;  // 0029A883 mov eax, esi
    c.edi = c.edi - c.esi;  // 0029A885 sub edi, esi
loc_0029A887:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0029A887 mov cl, byte ptr [eax]
    W8(c.edi + c.eax * 1, uint8_t((c.ecx & 0xFF)));  // 0029A889 mov byte ptr [edi+eax*1], cl
    c.eax = c.eax + 1u;  // 0029A88C inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_0029A887;  // 0029A88F jnz 0x0029A887
    c.ecx = R32(c.esp + 0x10u);  // 0029A891 mov ecx, [esp+0x10]
    W32(c.ecx + c.ebp * 4, c.ebx);  // 0029A895 mov [ecx+ebp*4], ebx
    c.ebx = Pop(c);  // 0029A898 pop ebx
    c.edi = Pop(c);  // 0029A899 pop edi
    c.eax = c.ebp + 0x1u;  // 0029A89A lea eax, [ebp+0x01]
    c.ebp = Pop(c);  // 0029A89D pop ebp
    return Ret(c);  // 0029A89E ret
loc_0029A89F:
    c.edi = Pop(c);  // 0029A89F pop edi
    c.eax = c.ebp;  // 0029A8A0 mov eax, ebp
    c.ebp = Pop(c);  // 0029A8A2 pop ebp
    return Ret(c);  // 0029A8A3 ret
}

// Cvar_Get (0029C2D0)
// Cvar_Get: the cvar of a name, made when there is none (its name, value, reset value, float and integer, flags,
// put in the sorted list and its hash chain); for one there is: a user-made or unsafe one given these flags its value
// as reset value, the flags added, an empty reset value set, a latched value applied, and the value set when the
// flags ask (0x40, or a cheat cvar while cheats are off). A null or bad name is an error. Returns it in eax.
void Cvar_Get(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 0029C2D0 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 0029C2D1 mov ebx, [esp+0x08]
    ua = c.ebx;
    Push(c, c.ebp);  // 0029C2D7 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 0029C2D8 mov ebp, [esp+0x10]
    Push(c, c.esi);  // 0029C2DC push esi
    Push(c, c.edi);  // 0029C2DD push edi
    if (ua != 0) {  // 0029C2DE jz 0x0029C2E4
        if (c.ebp != 0) goto loc_0029C2F3;  // 0029C2E2 jnz 0x0029C2F3
    }
    Push(c, 0x837B40u);  // 0029C2E4 push 0x837B40
    Push(c, 0x0u);  // 0029C2E9 push 0x00
    CallAt(c, 0x002938F0, 0x0029C2F0);  // 0029C2EB call 0x002938F0
    c.esp = c.esp + 0x8u;  // 0029C2F0 add esp, 0x08
loc_0029C2F3:
    if (c.ebx == 0) goto loc_0029C324;  // 0029C2F5 jz 0x0029C324
    Push(c, 0x5Cu);  // 0029C2F7 push 0x5C
    Push(c, c.ebx);  // 0029C2F9 push ebx
    CallAt(c, 0x001EF5E0, 0x0029C2FF);  // 0029C2FA call 0x001EF5E0
    c.esp = c.esp + 0x8u;  // 0029C2FF add esp, 0x08
    if (c.eax != 0) goto loc_0029C324;  // 0029C304 jnz 0x0029C324
    Push(c, 0x22u);  // 0029C306 push 0x22
    Push(c, c.ebx);  // 0029C308 push ebx
    CallAt(c, 0x001EF5E0, 0x0029C30E);  // 0029C309 call 0x001EF5E0
    c.esp = c.esp + 0x8u;  // 0029C30E add esp, 0x08
    if (c.eax != 0) goto loc_0029C324;  // 0029C313 jnz 0x0029C324
    Push(c, 0x3Bu);  // 0029C315 push 0x3B
    Push(c, c.ebx);  // 0029C317 push ebx
    CallAt(c, 0x001EF5E0, 0x0029C31D);  // 0029C318 call 0x001EF5E0
    c.esp = c.esp + 0x8u;  // 0029C31D add esp, 0x08
    if (c.eax == 0) goto loc_0029C33A;  // 0029C322 jz 0x0029C33A
loc_0029C324:
    Push(c, c.ebx);  // 0029C324 push ebx
    Push(c, 0x837B20u);  // 0029C325 push 0x837B20
    CallAt(c, 0x002A93D0, 0x0029C32F);  // 0029C32A call 0x002A93D0
    Push(c, c.eax);  // 0029C32F push eax
    Push(c, 0x0u);  // 0029C330 push 0x00
    CallAt(c, 0x002938F0, 0x0029C337);  // 0029C332 call 0x002938F0
    c.esp = c.esp + 0x10u;  // 0029C337 add esp, 0x10
loc_0029C33A:
    Push(c, c.ebx);  // 0029C33A push ebx
    CallAt(c, 0x00299710, 0x0029C340);  // 0029C33B call 0x00299710
    c.esi = c.eax;  // 0029C340 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0029C342 add esp, 0x04
    if (c.esi == 0) goto loc_0029C42B;  // 0029C347 jz 0x0029C42B
    c.eax = R32(c.esi + 0x10u);  // 0029C34D mov eax, [esi+0x10]
    if ((c.eax & 0x1080u) == 0) goto loc_0029C396;  // 0029C355 jz 0x0029C396
    c.ecx = R32(c.esp + 0x1Cu);  // 0029C357 mov ecx, [esp+0x1C]
    if ((c.ecx & 0x1080u) != 0) goto loc_0029C396;  // 0029C361 jnz 0x0029C396
    if (uint32_t(R8(c.ebp)) == 0x0u) {  // 0029C367 jnz 0x0029C36E
        if ((((c.ecx >> 8) & 0xFF) & 0x2u) == 0) goto loc_0029C396;  // 0029C36C jz 0x0029C396
    }
    c.eax = c.eax & 0xFFFFEF7Fu;  // 0029C36E and eax, 0xFFFFEF7F
    W32(c.esi + 0x10u, c.eax);  // 0029C373 mov [esi+0x10], eax
    c.eax = R32(c.esi + 0x8u);  // 0029C376 mov eax, [esi+0x08]
    Push(c, c.eax);  // 0029C379 push eax
    CallAt(c, 0x000428D0, 0x0029C37F);  // 0029C37A call 0x000428D0
    c.esp = c.esp + 0x4u;  // 0029C37F add esp, 0x04
    c.ebx = c.ebp;  // 0029C382 mov ebx, ebp
    CallAt(c, 0x00299C80, 0x0029C389);  // 0029C384 call 0x00299C80
    c.ecx = R32(c.esp + 0x1Cu);  // 0029C389 mov ecx, [esp+0x1C]
    W32(c.esi + 0x8u, c.eax);  // 0029C38D mov [esi+0x08], eax
    W32(0x9403ECu, R32(0x9403ECu) | c.ecx);  // 0029C390 or [0x009403EC], ecx
loc_0029C396:
    c.edi = R32(c.esi + 0x10u);  // 0029C396 mov edi, [esi+0x10]
    c.edx = R32(c.esp + 0x1Cu);  // 0029C399 mov edx, [esp+0x1C]
    c.eax = R32(c.esi + 0x8u);  // 0029C39D mov eax, [esi+0x08]
    c.edi = c.edi | c.edx;  // 0029C3A0 or edi, edx
    W32(c.esi + 0x10u, c.edi);  // 0029C3A2 mov [esi+0x10], edi
    if (uint32_t(R8(c.eax)) == 0x0u) {  // 0029C3A8 jnz 0x0029C3BD
        Push(c, c.eax);  // 0029C3AA push eax
        CallAt(c, 0x000428D0, 0x0029C3B0);  // 0029C3AB call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0029C3B0 add esp, 0x04
        c.ebx = c.ebp;  // 0029C3B3 mov ebx, ebp
        CallAt(c, 0x00299C80, 0x0029C3BA);  // 0029C3B5 call 0x00299C80
        W32(c.esi + 0x8u, c.eax);  // 0029C3BA mov [esi+0x08], eax
    }
    c.edi = R32(c.esi + 0xCu);  // 0029C3BD mov edi, [esi+0x0C]
    ua = c.edi;
    c.ebx = R32(c.esp + 0x14u);  // 0029C3C2 mov ebx, [esp+0x14]
    if (ua != 0) {  // 0029C3C6 jz 0x0029C3E1
        Push(c, 0x1u);  // 0029C3C8 push 0x01
        Push(c, c.edi);  // 0029C3CA push edi
        Push(c, c.ebx);  // 0029C3CB push ebx
        W32(c.esi + 0xCu, 0x0u);  // 0029C3CC mov dword ptr [esi+0x0C], 0x00
        CallAt(c, 0x0029C030, 0x0029C3D8);  // 0029C3D3 call 0x0029C030
        Push(c, c.edi);  // 0029C3D8 push edi
        CallAt(c, 0x000428D0, 0x0029C3DE);  // 0029C3D9 call 0x000428D0
        c.esp = c.esp + 0x10u;  // 0029C3DE add esp, 0x10
    }
    if ((uint32_t(R8(c.esp + 0x1Cu)) & 0x40u) != 0) {  // 0029C3E6 jz 0x0029C3F4
        Push(c, 0x1u);  // 0029C3E8 push 0x01
        Push(c, c.ebp);  // 0029C3EA push ebp
        Push(c, c.ebx);  // 0029C3EB push ebx
        CallAt(c, 0x0029C030, 0x0029C3F1);  // 0029C3EC call 0x0029C030
        c.esp = c.esp + 0xCu;  // 0029C3F1 add esp, 0x0C
    }
    c.eax = R32(c.esi + 0x10u);  // 0029C3F4 mov eax, [esi+0x10]
    if ((((c.eax >> 8) & 0xFF) & 0x2u) == 0) goto loc_0029C4E9;  // 0029C3FA jz 0x0029C4E9
    c.eax = R32(0x940358u);  // 0029C400 mov eax, [0x00940358]
    if (c.eax == 0) goto loc_0029C4E9;  // 0029C407 jz 0x0029C4E9
    c.ecx = R32(c.eax + 0x20u);  // 0029C40D mov ecx, [eax+0x20]
    if (c.ecx != 0) goto loc_0029C4E9;  // 0029C412 jnz 0x0029C4E9
    Push(c, 0x1u);  // 0029C418 push 0x01
    Push(c, c.ebp);  // 0029C41A push ebp
    Push(c, c.ebx);  // 0029C41B push ebx
    CallAt(c, 0x0029C030, 0x0029C421);  // 0029C41C call 0x0029C030
    c.esp = c.esp + 0xCu;  // 0029C421 add esp, 0x0C
    c.edi = Pop(c);  // 0029C424 pop edi
    c.eax = c.esi;  // 0029C425 mov eax, esi
    c.esi = Pop(c);  // 0029C427 pop esi
    c.ebp = Pop(c);  // 0029C428 pop ebp
    c.ebx = Pop(c);  // 0029C429 pop ebx
    return Ret(c);  // 0029C42A ret
loc_0029C42B:
    c.eax = R32(0x9476F8u);  // 0029C42B mov eax, [0x009476F8]
    if (int32_t(c.eax) >= int32_t(0x262u)) {  // 0029C435 jl 0x0029C446
        Push(c, 0x837B14u);  // 0029C437 push 0x837B14
        Push(c, 0x0u);  // 0029C43C push 0x00
        CallAt(c, 0x002938F0, 0x0029C443);  // 0029C43E call 0x002938F0
        c.esp = c.esp + 0x8u;  // 0029C443 add esp, 0x08
    }
    c.esi = c.eax;  // 0029C446 mov esi, eax
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x2Cu));  // 0029C448 imul esi, esi, 0x2C
    c.esi = c.esi + 0x940A10u;  // 0029C44B add esi, 0x940A10
    c.eax = c.eax + 1u;  // 0029C451 inc eax
    W32(0x9476F8u, c.eax);  // 0029C452 mov [0x009476F8], eax
    CallAt(c, 0x00299C80, 0x0029C45C);  // 0029C457 call 0x00299C80
    c.ebx = c.ebp;  // 0029C45C mov ebx, ebp
    W32(c.esi, c.eax);  // 0029C45E mov [esi], eax
    CallAt(c, 0x00299C80, 0x0029C465);  // 0029C460 call 0x00299C80
    c.ecx = 0x1u;  // 0029C465 mov ecx, 0x01
    Push(c, c.eax);  // 0029C46A push eax
    W32(c.esi + 0x4u, c.eax);  // 0029C46B mov [esi+0x04], eax
    W32(c.esi + 0x14u, c.ecx);  // 0029C46E mov [esi+0x14], ecx
    W32(c.esi + 0x18u, c.ecx);  // 0029C471 mov [esi+0x18], ecx
    CallAt(c, 0x001EF056, 0x0029C479);  // 0029C474 call 0x001EF056
    FstpF(c, c.esi + 0x1Cu);  // 0029C479 fstp [esi+0x1C]
    c.eax = R32(c.esi + 0x4u);  // 0029C47C mov eax, [esi+0x04]
    Push(c, c.eax);  // 0029C47F push eax
    CallAt(c, 0x001EEB81, 0x0029C485);  // 0029C480 call 0x001EEB81
    c.esp = c.esp + 0x8u;  // 0029C485 add esp, 0x08
    W32(c.esi + 0x20u, c.eax);  // 0029C488 mov [esi+0x20], eax
    CallAt(c, 0x00299C80, 0x0029C490);  // 0029C48B call 0x00299C80
    W32(c.esi + 0x8u, c.eax);  // 0029C490 mov [esi+0x08], eax
    c.eax = R32(0x93FCECu);  // 0029C493 mov eax, [0x0093FCEC]
    ua = c.eax;
    c.edi = 0x93FCECu;  // 0029C49A mov edi, 0x93FCEC
    if (ua == 0) goto loc_0029C4C1;  // 0029C49F jz 0x0029C4C1
loc_0029C4A1:
    c.ecx = R32(c.edi);  // 0029C4A1 mov ecx, [edi]
    c.edx = R32(c.ecx);  // 0029C4A3 mov edx, [ecx]
    c.eax = R32(c.esi);  // 0029C4A5 mov eax, [esi]
    Push(c, c.edx);  // 0029C4A7 push edx
    Push(c, c.eax);  // 0029C4A8 push eax
    CallAt(c, 0x001F1443, 0x0029C4AE);  // 0029C4A9 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0029C4AE add esp, 0x08
    if (int32_t(c.eax) < 0) goto loc_0029C4C1;  // 0029C4B3 jl 0x0029C4C1
    c.edi = R32(c.edi);  // 0029C4B5 mov edi, [edi]
    c.eax = R32(c.edi + 0x24u);  // 0029C4B7 mov eax, [edi+0x24]
    c.edi = c.edi + 0x24u;  // 0029C4BA add edi, 0x24
    if (c.eax != 0) goto loc_0029C4A1;  // 0029C4BF jnz 0x0029C4A1
loc_0029C4C1:
    c.ecx = R32(c.edi);  // 0029C4C1 mov ecx, [edi]
    c.edx = R32(c.esp + 0x1Cu);  // 0029C4C3 mov edx, [esp+0x1C]
    c.eax = R32(c.esp + 0x14u);  // 0029C4C7 mov eax, [esp+0x14]
    W32(c.esi + 0x24u, c.ecx);  // 0029C4CB mov [esi+0x24], ecx
    W32(c.edi, c.esi);  // 0029C4CE mov [edi], esi
    W32(c.esi + 0x10u, c.edx);  // 0029C4D0 mov [esi+0x10], edx
    CallAt(c, 0x00296F60, 0x0029C4D8);  // 0029C4D3 call 0x00296F60
    c.ecx = R32(c.eax * 4 + 0x9472F8u);  // 0029C4D8 mov ecx, [eax*4+0x9472F8]
    W32(c.esi + 0x28u, c.ecx);  // 0029C4DF mov [esi+0x28], ecx
    W32(c.eax * 4 + 0x9472F8u, c.esi);  // 0029C4E2 mov [eax*4+0x9472F8], esi
loc_0029C4E9:
    c.edi = Pop(c);  // 0029C4E9 pop edi
    c.eax = c.esi;  // 0029C4EA mov eax, esi
    c.esi = Pop(c);  // 0029C4EC pop esi
    c.ebp = Pop(c);  // 0029C4ED pop ebp
    c.ebx = Pop(c);  // 0029C4EE pop ebx
    return Ret(c);  // 0029C4EF ret
}

// Cvar_WriteNamedValues (0029C4F0)
// Cvar_WriteNamedValues: "name value" lines (the format at 0x834544) of each named cvar into a buffer, a missing
// cvar's value the empty string 0x82dfeb; 0 when the buffer runs out (_snprintf below 0), else 1
void Cvar_WriteNamedValues(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x8u);  // 0029C4F0 mov eax, [esp+0x08]
    Push(c, c.ebx);  // 0029C4F4 push ebx
    Push(c, c.ebp);  // 0029C4F5 push ebp
    Push(c, c.esi);  // 0029C4F6 push esi
    c.esi = 0u;  // 0029C4F7 xor esi, esi
    ua = c.eax;
    Push(c, c.edi);  // 0029C4FB push edi
    if (int32_t(ua) <= 0) goto loc_0029C551;  // 0029C4FC jle 0x0029C551
    c.ebp = R32(c.esp + 0x14u);  // 0029C4FE mov ebp, [esp+0x14]
    c.ebx = R32(c.esp + 0x20u);  // 0029C502 mov ebx, [esp+0x20]
    c.edi = R32(c.esp + 0x1Cu);  // 0029C506 mov edi, [esp+0x1C]
    // 0029C50A lea ebx, [ebx] (filler)
loc_0029C510:
    c.eax = R32(c.ebp + c.esi * 4);  // 0029C510 mov eax, [ebp+esi*4]
    Push(c, c.eax);  // 0029C514 push eax
    CallAt(c, 0x00299710, 0x0029C51A);  // 0029C515 call 0x00299710
    c.esp = c.esp + 0x4u;  // 0029C51A add esp, 0x04
    if (c.eax == 0) {  // 0029C51F jnz 0x0029C528
        c.eax = 0x82DFEBu;  // 0029C521 mov eax, 0x82DFEB
        goto loc_0029C52B;  // 0029C526 jmp 0x0029C52B
    }
    c.eax = R32(c.eax + 0x4u);  // 0029C528 mov eax, [eax+0x04]
loc_0029C52B:
    Push(c, c.eax);  // 0029C52B push eax
    c.eax = R32(c.ebp + c.esi * 4);  // 0029C52C mov eax, [ebp+esi*4]
    Push(c, c.eax);  // 0029C530 push eax
    Push(c, 0x834544u);  // 0029C531 push 0x834544
    Push(c, c.ebx);  // 0029C536 push ebx
    Push(c, c.edi);  // 0029C537 push edi
    CallAt(c, 0x001EEBFF, 0x0029C53D);  // 0029C538 call 0x001EEBFF
    c.esp = c.esp + 0x14u;  // 0029C53D add esp, 0x14
    if (int32_t(c.eax) < 0) goto loc_0029C55B;  // 0029C542 jl 0x0029C55B
    c.edi = c.edi + c.eax;  // 0029C544 add edi, eax
    c.ebx = c.ebx - c.eax;  // 0029C546 sub ebx, eax
    c.eax = R32(c.esp + 0x18u);  // 0029C548 mov eax, [esp+0x18]
    c.esi = c.esi + 1u;  // 0029C54C inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_0029C510;  // 0029C54F jl 0x0029C510
loc_0029C551:
    c.edi = Pop(c);  // 0029C551 pop edi
    c.esi = Pop(c);  // 0029C552 pop esi
    c.ebp = Pop(c);  // 0029C553 pop ebp
    c.eax = 0x1u;  // 0029C554 mov eax, 0x01
    c.ebx = Pop(c);  // 0029C559 pop ebx
    return Ret(c);  // 0029C55A ret
loc_0029C55B:
    c.edi = Pop(c);  // 0029C55B pop edi
    c.esi = Pop(c);  // 0029C55C pop esi
    c.ebp = Pop(c);  // 0029C55D pop ebp
    c.eax = 0u;  // 0029C55E xor eax, eax
    c.ebx = Pop(c);  // 0029C560 pop ebx
    return Ret(c);  // 0029C561 ret
}

// Cmd_Vstr_f (002C0D30)
// Cmd_Vstr_f: "vstr name": the cvar's value (empty when there is none) with a newline put in front of the command
// buffer
void Cmd_Vstr_f(X86Context& c) {
    if (R32(0x934248u) == 0x2u) {  // 002C0D37 jnz 0x002C0D79
        c.eax = R32(0x92DF94u);  // 002C0D39 mov eax, [0x0092DF94]
        Push(c, c.eax);  // 002C0D3E push eax
        CallAt(c, 0x00299710, 0x002C0D44);  // 002C0D3F call 0x00299710
        c.esp = c.esp + 0x4u;  // 002C0D44 add esp, 0x04
        if (c.eax == 0) {  // 002C0D49 jnz 0x002C0D63
            c.eax = 0x82DFEBu;  // 002C0D4B mov eax, 0x82DFEB
            Push(c, c.eax);  // 002C0D50 push eax
            Push(c, 0x8325CCu);  // 002C0D51 push 0x8325CC
            CallAt(c, 0x002A93D0, 0x002C0D5B);  // 002C0D56 call 0x002A93D0
            c.esp = c.esp + 0x8u;  // 002C0D5B add esp, 0x08
            return Jump(c, 0x002AAB40);  // 002C0D5E jmp 0x002AAB40
        }
        c.eax = R32(c.eax + 0x4u);  // 002C0D63 mov eax, [eax+0x04]
        Push(c, c.eax);  // 002C0D66 push eax
        Push(c, 0x8325CCu);  // 002C0D67 push 0x8325CC
        CallAt(c, 0x002A93D0, 0x002C0D71);  // 002C0D6C call 0x002A93D0
        c.esp = c.esp + 0x8u;  // 002C0D71 add esp, 0x08
        return Jump(c, 0x002AAB40);  // 002C0D74 jmp 0x002AAB40
    }
    return Ret(c);  // 002C0D79 ret
}

// Loc_FindFlagBit (002C5700): a localisation flag's bit found by name (in: EDX, ECX)
void Loc_FindFlagBit(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x1Cu;  // 002C5700 sub esp, 0x1C
    Push(c, c.ebx);  // 002C5703 push ebx
    Push(c, c.ebp);  // 002C5704 push ebp
    c.ebp = R32(c.esp + 0x28u);  // 002C5705 mov ebp, [esp+0x28]
    Push(c, c.esi);  // 002C5709 push esi
    c.ebx = 0u;  // 002C570A xor ebx, ebx
    c.eax = c.edx;  // 002C570C mov eax, edx
    Push(c, c.edi);  // 002C570E push edi
    W32(c.esp + 0x28u, 0xFu);  // 002C570F mov dword ptr [esp+0x28], 0x0F
    W32(c.esp + 0x24u, c.ebx);  // 002C5717 mov [esp+0x24], ebx
    W8(c.esp + 0x14u, uint8_t((c.ebx & 0xFF)));  // 002C571B mov byte ptr [esp+0x14], bl
    c.esi = c.eax + 0x1u;  // 002C571F lea esi, [eax+0x01]
loc_002C5722:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002C5722 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002C5724 inc eax
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_002C5722;  // 002C5727 jnz 0x002C5722
    c.eax = c.eax - c.esi;  // 002C5729 sub eax, esi
    Push(c, c.eax);  // 002C572B push eax
    Push(c, c.edx);  // 002C572C push edx
    c.ecx = c.esp + 0x18u;  // 002C572D lea ecx, [esp+0x18]
    CallAt(c, 0x00015920, 0x002C5736);  // 002C5731 call 0x00015920
    c.edi = c.ebp + 0x98u;  // 002C5736 lea edi, [ebp+0x98]
    c.esi = c.esp + 0x10u;  // 002C573C lea esi, [esp+0x10]
    c.ebx = c.esp + 0x30u;  // 002C5740 lea ebx, [esp+0x30]
    CallAt(c, 0x0001F500, 0x002C5749);  // 002C5744 call 0x0001F500
    if (R32(c.esp + 0x28u) >= 0x10u) {  // 002C574E jb 0x002C575D
        c.eax = R32(c.esp + 0x14u);  // 002C5750 mov eax, [esp+0x14]
        Push(c, c.eax);  // 002C5754 push eax
        CallAt(c, 0x000428D0, 0x002C575A);  // 002C5755 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002C575A add esp, 0x04
    }
    c.ecx = R32(c.ebp + 0x9Cu);  // 002C575D mov ecx, [ebp+0x9C]
    c.eax = R32(c.esp + 0x30u);  // 002C5763 mov eax, [esp+0x30]
    ua = c.eax; ub = c.ecx;
    c.edi = Pop(c);  // 002C5769 pop edi
    c.esi = Pop(c);  // 002C576A pop esi
    c.ebp = Pop(c);  // 002C576B pop ebp
    c.ebx = Pop(c);  // 002C576C pop ebx
    if (ua != ub) {  // 002C576D jz 0x002C5778
        c.eax = R32(c.eax + 0x28u);  // 002C576F mov eax, [eax+0x28]
        c.esp = c.esp + 0x1Cu;  // 002C5772 add esp, 0x1C
        return Ret(c, 0x4);  // 002C5775 ret 0x04
    }
    c.eax = 0u;  // 002C5778 xor eax, eax
    c.esp = c.esp + 0x1Cu;  // 002C577A add esp, 0x1C
    return Ret(c, 0x4);  // 002C577D ret 0x04
}

// Loc_FindReferenceEntry (002C5780): a localisation reference's entry found (in: EAX)
void Loc_FindReferenceEntry(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 002C5780 push esi
    c.esi = c.eax;  // 002C5781 mov esi, eax
    ua = uint32_t(R8(0x98BCD8u)); ub = 0x1u;
    Push(c, c.edi);  // 002C578A push edi
    if ((ua & ub) == 0) {  // 002C578B jnz 0x002C57C4
        c.edx = R32(0x98BCD8u);  // 002C578D mov edx, [0x0098BCD8]
        c.edx = c.edx | 0x1u;  // 002C5793 or edx, 0x01
        Push(c, 0x379990u);  // 002C5796 push 0x379990
        W32(0x98BCD8u, c.edx);  // 002C579B mov [0x0098BCD8], edx
        W32(0x98BCD4u, 0xFu);  // 002C57A1 mov dword ptr [0x0098BCD4], 0x0F
        W32(0x98BCD0u, 0x0u);  // 002C57AB mov dword ptr [0x0098BCD0], 0x00
        W8(0x98BCC0u, uint8_t(0x0u));  // 002C57B5 mov byte ptr [0x0098BCC0], 0x00
        CallAt(c, 0x001EED36, 0x002C57C1);  // 002C57BC call 0x001EED36
        c.esp = c.esp + 0x4u;  // 002C57C1 add esp, 0x04
    }
    Push(c, 0x0u);  // 002C57C4 push 0x00
    Push(c, 0x82DFEBu);  // 002C57C6 push 0x82DFEB
    c.ecx = 0x98BCBCu;  // 002C57CB mov ecx, 0x98BCBC
    CallAt(c, 0x00015920, 0x002C57D5);  // 002C57D0 call 0x00015920
loc_002C57D5:
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 002C57D5 mov al, byte ptr [esi]
    if ((c.eax & 0xFF) != 0x20u) {  // 002C57D9 jz 0x002C57DF
        if ((c.eax & 0xFF) != 0x9u) goto loc_002C57E2;  // 002C57DD jnz 0x002C57E2
    }
    c.esi = c.esi + 1u;  // 002C57DF inc esi
    goto loc_002C57D5;  // 002C57E0 jmp 0x002C57D5
loc_002C57E2:
    if (uint32_t(R8(c.esi)) == 0x22u) {  // 002C57E5 jnz 0x002C57E8
        c.esi = c.esi + 1u;  // 002C57E7 inc esi
    }
    c.eax = c.esi;  // 002C57E8 mov eax, esi
    c.edx = c.eax + 0x1u;  // 002C57EA lea edx, [eax+0x01]
    // 002C57ED lea ecx, [ecx] (filler)
loc_002C57F0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002C57F0 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002C57F2 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002C57F0;  // 002C57F5 jnz 0x002C57F0
    c.eax = c.eax - c.edx;  // 002C57F7 sub eax, edx
    Push(c, c.eax);  // 002C57F9 push eax
    Push(c, c.esi);  // 002C57FA push esi
    c.ecx = 0x98BCBCu;  // 002C57FB mov ecx, 0x98BCBC
    CallAt(c, 0x00015920, 0x002C5805);  // 002C5800 call 0x00015920
    if (uint32_t(R8(c.esi)) == 0x0u) goto loc_002C5907;  // 002C5808 jz 0x002C5907
    // 002C580E mov edi, edi (filler)
loc_002C5810:
    c.edi = R32(0x98BCD4u);  // 002C5810 mov edi, [0x0098BCD4]
    ua = c.edi; ub = 0x10u;
    c.eax = R32(0x98BCC0u);  // 002C5819 mov eax, [0x0098BCC0]
    c.ecx = c.eax;  // 002C581E mov ecx, eax
    if (ua < ub) {  // 002C5820 jnb 0x002C5827
        c.ecx = 0x98BCC0u;  // 002C5822 mov ecx, 0x98BCC0
    }
    c.esi = c.ecx + 0x1u;  // 002C5827 lea esi, [ecx+0x01]
    // 002C582A lea ebx, [ebx] (filler)
loc_002C5830:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 002C5830 mov dl, byte ptr [ecx]
    c.ecx = c.ecx + 1u;  // 002C5832 inc ecx
    if ((c.edx & 0xFF) != 0) goto loc_002C5830;  // 002C5835 jnz 0x002C5830
    c.ecx = c.ecx - c.esi;  // 002C5837 sub ecx, esi
    ua = c.edi; ub = 0x10u;
    c.edx = c.eax;  // 002C583C mov edx, eax
    if (ua < ub) {  // 002C583E jnb 0x002C5845
        c.edx = 0x98BCC0u;  // 002C5840 mov edx, 0x98BCC0
    }
    if (uint32_t(R8(c.edx + c.ecx * 1 - 0x1u)) == 0x20u) goto loc_002C587C;  // 002C584A jz 0x002C587C
    ua = c.edi; ub = 0x10u;
    c.ecx = c.eax;  // 002C584F mov ecx, eax
    if (ua < ub) {  // 002C5851 jnb 0x002C5858
        c.ecx = 0x98BCC0u;  // 002C5853 mov ecx, 0x98BCC0
    }
    c.esi = c.ecx + 0x1u;  // 002C5858 lea esi, [ecx+0x01]
    goto loc_002C5860;  // 002C585B jmp 0x002C5860
loc_002C5860:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 002C5860 mov dl, byte ptr [ecx]
    c.ecx = c.ecx + 1u;  // 002C5862 inc ecx
    if ((c.edx & 0xFF) != 0) goto loc_002C5860;  // 002C5865 jnz 0x002C5860
    c.ecx = c.ecx - c.esi;  // 002C5867 sub ecx, esi
    ua = c.edi; ub = 0x10u;
    c.edx = c.eax;  // 002C586C mov edx, eax
    if (ua < ub) {  // 002C586E jnb 0x002C5875
        c.edx = 0x98BCC0u;  // 002C5870 mov edx, 0x98BCC0
    }
    if (uint32_t(R8(c.edx + c.ecx * 1 - 0x1u)) != 0x9u) goto loc_002C58AC;  // 002C587A jnz 0x002C58AC
loc_002C587C:
    if (c.edi < 0x10u) {  // 002C587F jnb 0x002C5886
        c.eax = 0x98BCC0u;  // 002C5881 mov eax, 0x98BCC0
    }
    c.edx = c.eax + 0x1u;  // 002C5886 lea edx, [eax+0x01]
    // 002C5889 lea esp, [esp] (filler)
loc_002C5890:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002C5890 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002C5892 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002C5890;  // 002C5895 jnz 0x002C5890
    c.eax = c.eax - c.edx;  // 002C5897 sub eax, edx
    Push(c, 0x1u);  // 002C5899 push 0x01
    c.eax = c.eax - 1u;  // 002C589B dec eax
    Push(c, c.eax);  // 002C589C push eax
    c.ecx = 0x98BCBCu;  // 002C589D mov ecx, 0x98BCBC
    CallAt(c, 0x00015110, 0x002C58A7);  // 002C58A2 call 0x00015110
    goto loc_002C5810;  // 002C58A7 jmp 0x002C5810
loc_002C58AC:
    ua = c.edi; ub = 0x10u;
    c.ecx = c.eax;  // 002C58AF mov ecx, eax
    if (ua < ub) {  // 002C58B1 jnb 0x002C58B8
        c.ecx = 0x98BCC0u;  // 002C58B3 mov ecx, 0x98BCC0
    }
    c.esi = c.ecx + 0x1u;  // 002C58B8 lea esi, [ecx+0x01]
    goto loc_002C58C0;  // 002C58BB jmp 0x002C58C0
loc_002C58C0:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 002C58C0 mov dl, byte ptr [ecx]
    c.ecx = c.ecx + 1u;  // 002C58C2 inc ecx
    if ((c.edx & 0xFF) != 0) goto loc_002C58C0;  // 002C58C5 jnz 0x002C58C0
    c.ecx = c.ecx - c.esi;  // 002C58C7 sub ecx, esi
    ua = c.edi; ub = 0x10u;
    c.edx = c.eax;  // 002C58CC mov edx, eax
    if (ua < ub) {  // 002C58CE jnb 0x002C58D5
        c.edx = 0x98BCC0u;  // 002C58D0 mov edx, 0x98BCC0
    }
    if (uint32_t(R8(c.edx + c.ecx * 1 - 0x1u)) != 0x22u) goto loc_002C5912;  // 002C58DA jnz 0x002C5912
    if (c.edi < 0x10u) {  // 002C58DF jnb 0x002C58E6
        c.eax = 0x98BCC0u;  // 002C58E1 mov eax, 0x98BCC0
    }
    c.edx = c.eax + 0x1u;  // 002C58E6 lea edx, [eax+0x01]
    // 002C58E9 lea esp, [esp] (filler)
loc_002C58F0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002C58F0 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002C58F2 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002C58F0;  // 002C58F5 jnz 0x002C58F0
    c.eax = c.eax - c.edx;  // 002C58F7 sub eax, edx
    Push(c, 0x1u);  // 002C58F9 push 0x01
    c.eax = c.eax - 1u;  // 002C58FB dec eax
    Push(c, c.eax);  // 002C58FC push eax
    c.ecx = 0x98BCBCu;  // 002C58FD mov ecx, 0x98BCBC
    CallAt(c, 0x00015110, 0x002C5907);  // 002C5902 call 0x00015110
loc_002C5907:
    c.eax = R32(0x98BCC0u);  // 002C5907 mov eax, [0x0098BCC0]
    c.edi = R32(0x98BCD4u);  // 002C590C mov edi, [0x0098BCD4]
loc_002C5912:
    ua = c.edi; ub = 0x10u;
    c.edi = Pop(c);  // 002C5915 pop edi
    c.esi = Pop(c);  // 002C5916 pop esi
    if (ua < ub) {  // 002C5917 jnb 0x002C591E
        c.eax = 0x98BCC0u;  // 002C5919 mov eax, 0x98BCC0
    }
    return Ret(c);  // 002C591E ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00295D90) { decomp::exact::FS_ReturnPath(ctx); }
DECOMP_FUNC(00295EB0) { decomp::exact::FS_CreatePath(ctx); }
DECOMP_FUNC(00295F90) { decomp::exact::FS_HashFileName(ctx); }
DECOMP_FUNC(002979F0) { decomp::exact::FS_FreeFileList(ctx); }
DECOMP_FUNC(00297A30) { decomp::exact::FS_FreeFile(ctx); }
DECOMP_FUNC(00297D10) { decomp::exact::FS_FilenameCompare(ctx); }
DECOMP_FUNC(00299670) { decomp::exact::Cvar_Shutdown(ctx); }
DECOMP_FUNC(00299800) { decomp::exact::Com_PushEvent(ctx); }
DECOMP_FUNC(00299C80) { decomp::exact::CopyString(ctx); }
DECOMP_FUNC(0029A810) { decomp::exact::FS_AddFileToList(ctx); }
DECOMP_FUNC(0029C2D0) { decomp::exact::Cvar_Get(ctx); }
DECOMP_FUNC(0029C4F0) { decomp::exact::Cvar_WriteNamedValues(ctx); }
DECOMP_FUNC(002C0D30) { decomp::exact::Cmd_Vstr_f(ctx); }
DECOMP_FUNC(002C5700) { decomp::exact::Loc_FindFlagBit(ctx); }
DECOMP_FUNC(002C5780) { decomp::exact::Loc_FindReferenceEntry(ctx); }
