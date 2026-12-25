// qcommon / unzip, agent 1 round 87: the read of an archive's central directory entry
// Drafted by tools/decomp/draft.py and reviewed against the game's listing (each line keeps the instruction it comes
// from): the same registers, pushes, frames and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// unzlocal_GetCurrentFileInfoInternal (00056E10): zlib's minizip: the current file's entry of the archive's central directory read from the file (eax the archive's handle; stack the file info, the internal info, the name, extra field and comment buffers with their sizes): the signature 0x02014B50 and each little-endian field read byte by byte (_fread, _fseek), the DOS date taken apart, then the name, extra field and comment copied as far as the buffers go; 0, -1 on a read error, -103 for a bad entry, -102 without an archive
void unzlocal_GetCurrentFileInfoInternal(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x58u;  // 00056E10 sub esp, 0x58
    Push(c, c.esi);  // 00056E13 push esi
    c.esi = c.eax;  // 00056E14 mov esi, eax
    ua = c.esi;
    W32(c.esp + 0x8u, 0x0u);  // 00056E18 mov dword ptr [esp+0x08], 0x00
    if (ua == 0) {  // 00056E20 jnz 0x00056E2C
        c.eax = 0xFFFFFF9Au;  // 00056E22 mov eax, 0xFFFFFF9A
        c.esi = Pop(c);  // 00056E27 pop esi
        c.esp = c.esp + 0x58u;  // 00056E28 add esp, 0x58
        return Ret(c);  // 00056E2B ret
    }
    c.eax = R32(c.esi + 0x14u);  // 00056E2C mov eax, [esi+0x14]
    c.ecx = R32(c.esi);  // 00056E2F mov ecx, [esi]
    Push(c, c.ebx);  // 00056E31 push ebx
    Push(c, c.ebp);  // 00056E32 push ebp
    c.ebp = R32(c.esi + 0xCu);  // 00056E33 mov ebp, [esi+0x0C]
    Push(c, c.edi);  // 00056E36 push edi
    Push(c, 0x0u);  // 00056E37 push 0x00
    c.eax = c.eax + c.ebp;  // 00056E39 add eax, ebp
    Push(c, c.eax);  // 00056E3B push eax
    Push(c, c.ecx);  // 00056E3C push ecx
    CallAt(c, 0x001F06FB, 0x00056E42);  // 00056E3D call 0x001F06FB
    c.esp = c.esp + 0xCu;  // 00056E42 add esp, 0x0C
    if (c.eax != 0) {  // 00056E47 jz 0x00056E53
        W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00056E49 mov dword ptr [esp+0x14], 0xFFFFFFFF
        goto loc_00056E7A;  // 00056E51 jmp 0x00056E7A
    }
    c.edx = R32(c.esi);  // 00056E53 mov edx, [esi]
    Push(c, c.edx);  // 00056E55 push edx
    Push(c, 0x1u);  // 00056E56 push 0x01
    c.eax = c.esp + 0x18u;  // 00056E58 lea eax, [esp+0x18]
    Push(c, 0x4u);  // 00056E5C push 0x04
    Push(c, c.eax);  // 00056E5E push eax
    CallAt(c, 0x001F019A, 0x00056E64);  // 00056E5F call 0x001F019A
    c.eax = R32(c.esp + 0x20u);  // 00056E64 mov eax, [esp+0x20]
    c.esp = c.esp + 0x10u;  // 00056E68 add esp, 0x10
    if (c.eax == 0x2014B50u) goto loc_00056E7A;  // 00056E70 jz 0x00056E7A
    W32(c.esp + 0x14u, 0xFFFFFF99u);  // 00056E72 mov dword ptr [esp+0x14], 0xFFFFFF99
loc_00056E7A:
    c.ecx = R32(c.esi);  // 00056E7A mov ecx, [esi]
    Push(c, c.ecx);  // 00056E7C push ecx
    Push(c, 0x1u);  // 00056E7D push 0x01
    c.edx = c.esp + 0x18u;  // 00056E7F lea edx, [esp+0x18]
    Push(c, 0x2u);  // 00056E83 push 0x02
    Push(c, c.edx);  // 00056E85 push edx
    CallAt(c, 0x001F019A, 0x00056E8B);  // 00056E86 call 0x001F019A
    c.ecx = R32(c.esi);  // 00056E8B mov ecx, [esi]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esp + 0x20u)))));  // 00056E8D movsx eax, word ptr [esp+0x20]
    Push(c, c.ecx);  // 00056E92 push ecx
    Push(c, 0x1u);  // 00056E93 push 0x01
    c.edx = c.esp + 0x28u;  // 00056E95 lea edx, [esp+0x28]
    Push(c, 0x2u);  // 00056E99 push 0x02
    Push(c, c.edx);  // 00056E9B push edx
    W32(c.esp + 0x38u, c.eax);  // 00056E9C mov [esp+0x38], eax
    CallAt(c, 0x001F019A, 0x00056EA5);  // 00056EA0 call 0x001F019A
    c.ecx = R32(c.esi);  // 00056EA5 mov ecx, [esi]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esp + 0x30u)))));  // 00056EA7 movsx eax, word ptr [esp+0x30]
    Push(c, c.ecx);  // 00056EAC push ecx
    Push(c, 0x1u);  // 00056EAD push 0x01
    c.edx = c.esp + 0x38u;  // 00056EAF lea edx, [esp+0x38]
    Push(c, 0x2u);  // 00056EB3 push 0x02
    Push(c, c.edx);  // 00056EB5 push edx
    W32(c.esp + 0x4Cu, c.eax);  // 00056EB6 mov [esp+0x4C], eax
    CallAt(c, 0x001F019A, 0x00056EBF);  // 00056EBA call 0x001F019A
    c.ecx = R32(c.esi);  // 00056EBF mov ecx, [esi]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esp + 0x40u)))));  // 00056EC1 movsx eax, word ptr [esp+0x40]
    Push(c, c.ecx);  // 00056EC6 push ecx
    Push(c, 0x1u);  // 00056EC7 push 0x01
    c.edx = c.esp + 0x48u;  // 00056EC9 lea edx, [esp+0x48]
    Push(c, 0x2u);  // 00056ECD push 0x02
    Push(c, c.edx);  // 00056ECF push edx
    W32(c.esp + 0x60u, c.eax);  // 00056ED0 mov [esp+0x60], eax
    CallAt(c, 0x001F019A, 0x00056ED9);  // 00056ED4 call 0x001F019A
    c.ecx = R32(c.esi);  // 00056ED9 mov ecx, [esi]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esp + 0x50u)))));  // 00056EDB movsx eax, word ptr [esp+0x50]
    c.esp = c.esp + 0x40u;  // 00056EE0 add esp, 0x40
    Push(c, c.ecx);  // 00056EE3 push ecx
    Push(c, 0x1u);  // 00056EE4 push 0x01
    c.edx = c.esp + 0x18u;  // 00056EE6 lea edx, [esp+0x18]
    Push(c, 0x4u);  // 00056EEA push 0x04
    Push(c, c.edx);  // 00056EEC push edx
    W32(c.esp + 0x34u, c.eax);  // 00056EED mov [esp+0x34], eax
    CallAt(c, 0x001F019A, 0x00056EF6);  // 00056EF1 call 0x001F019A
    c.ecx = R32(c.esp + 0x20u);  // 00056EF6 mov ecx, [esp+0x20]
    c.eax = c.ecx;  // 00056EFA mov eax, ecx
    c.eax = c.eax >> 16u;  // 00056EFC shr eax, 0x10
    c.edx = c.eax;  // 00056EFF mov edx, eax
    c.edx = c.edx & 0x1Fu;  // 00056F01 and edx, 0x1F
    W32(c.esp + 0x6Cu, c.edx);  // 00056F04 mov [esp+0x6C], edx
    c.edx = c.eax;  // 00056F08 mov edx, eax
    c.eax = c.eax >> 9u;  // 00056F0A shr eax, 0x09
    c.eax = c.eax & 0x7Fu;  // 00056F0D and eax, 0x7F
    c.eax = c.eax + 0x7BCu;  // 00056F10 add eax, 0x7BC
    c.edx = c.edx >> 5u;  // 00056F15 shr edx, 0x05
    W32(c.esp + 0x74u, c.eax);  // 00056F18 mov [esp+0x74], eax
    c.eax = c.ecx;  // 00056F1C mov eax, ecx
    c.edx = c.edx & 0xFu;  // 00056F1E and edx, 0x0F
    c.edx = c.edx - 1u;  // 00056F21 dec edx
    c.eax = c.eax >> 11u;  // 00056F22 shr eax, 0x0B
    c.eax = c.eax & 0x1Fu;  // 00056F25 and eax, 0x1F
    W32(c.esp + 0x70u, c.edx);  // 00056F28 mov [esp+0x70], edx
    c.edx = c.ecx;  // 00056F2C mov edx, ecx
    W32(c.esp + 0x38u, c.ecx);  // 00056F2E mov [esp+0x38], ecx
    W32(c.esp + 0x68u, c.eax);  // 00056F32 mov [esp+0x68], eax
    c.eax = R32(c.esi);  // 00056F36 mov eax, [esi]
    c.ecx = c.ecx & 0x1Fu;  // 00056F38 and ecx, 0x1F
    Push(c, c.eax);  // 00056F3B push eax
    c.ecx = c.ecx << 1u;  // 00056F3C shl ecx, 0x01
    Push(c, 0x1u);  // 00056F3E push 0x01
    c.edx = c.edx >> 5u;  // 00056F40 shr edx, 0x05
    W32(c.esp + 0x68u, c.ecx);  // 00056F43 mov [esp+0x68], ecx
    c.ecx = c.esp + 0x28u;  // 00056F47 lea ecx, [esp+0x28]
    c.edx = c.edx & 0x3Fu;  // 00056F4B and edx, 0x3F
    Push(c, 0x4u);  // 00056F4E push 0x04
    Push(c, c.ecx);  // 00056F50 push ecx
    W32(c.esp + 0x74u, c.edx);  // 00056F51 mov [esp+0x74], edx
    CallAt(c, 0x001F019A, 0x00056F5A);  // 00056F55 call 0x001F019A
    c.edx = R32(c.esp + 0x30u);  // 00056F5A mov edx, [esp+0x30]
    c.eax = R32(c.esi);  // 00056F5E mov eax, [esi]
    W32(c.esp + 0x4Cu, c.edx);  // 00056F60 mov [esp+0x4C], edx
    Push(c, c.eax);  // 00056F64 push eax
    Push(c, 0x1u);  // 00056F65 push 0x01
    c.ecx = c.esp + 0x38u;  // 00056F67 lea ecx, [esp+0x38]
    Push(c, 0x4u);  // 00056F6B push 0x04
    Push(c, c.ecx);  // 00056F6D push ecx
    CallAt(c, 0x001F019A, 0x00056F73);  // 00056F6E call 0x001F019A
    c.eax = R32(c.esi);  // 00056F73 mov eax, [esi]
    c.edx = R32(c.esp + 0x40u);  // 00056F75 mov edx, [esp+0x40]
    Push(c, c.eax);  // 00056F79 push eax
    Push(c, 0x1u);  // 00056F7A push 0x01
    c.ecx = c.esp + 0x48u;  // 00056F7C lea ecx, [esp+0x48]
    Push(c, 0x4u);  // 00056F80 push 0x04
    Push(c, c.ecx);  // 00056F82 push ecx
    W32(c.esp + 0x70u, c.edx);  // 00056F83 mov [esp+0x70], edx
    CallAt(c, 0x001F019A, 0x00056F8C);  // 00056F87 call 0x001F019A
    c.eax = R32(c.esi);  // 00056F8C mov eax, [esi]
    c.edx = R32(c.esp + 0x50u);  // 00056F8E mov edx, [esp+0x50]
    c.esp = c.esp + 0x40u;  // 00056F92 add esp, 0x40
    Push(c, c.eax);  // 00056F95 push eax
    Push(c, 0x1u);  // 00056F96 push 0x01
    c.ecx = c.esp + 0x18u;  // 00056F98 lea ecx, [esp+0x18]
    Push(c, 0x2u);  // 00056F9C push 0x02
    Push(c, c.ecx);  // 00056F9E push ecx
    W32(c.esp + 0x44u, c.edx);  // 00056F9F mov [esp+0x44], edx
    CallAt(c, 0x001F019A, 0x00056FA8);  // 00056FA3 call 0x001F019A
    c.edx = R32(c.esi);  // 00056FA8 mov edx, [esi]
    c.ebx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esp + 0x20u)))));  // 00056FAA movsx ebx, word ptr [esp+0x20]
    Push(c, c.edx);  // 00056FAF push edx
    Push(c, 0x1u);  // 00056FB0 push 0x01
    c.eax = c.esp + 0x28u;  // 00056FB2 lea eax, [esp+0x28]
    Push(c, 0x2u);  // 00056FB6 push 0x02
    Push(c, c.eax);  // 00056FB8 push eax
    W32(c.esp + 0x58u, c.ebx);  // 00056FB9 mov [esp+0x58], ebx
    CallAt(c, 0x001F019A, 0x00056FC2);  // 00056FBD call 0x001F019A
    c.ecx = R32(c.esi);  // 00056FC2 mov ecx, [esi]
    c.ebp = uint32_t(int32_t(int16_t(uint32_t(R16(c.esp + 0x30u)))));  // 00056FC4 movsx ebp, word ptr [esp+0x30]
    Push(c, c.ecx);  // 00056FC9 push ecx
    Push(c, 0x1u);  // 00056FCA push 0x01
    c.edx = c.esp + 0x38u;  // 00056FCC lea edx, [esp+0x38]
    Push(c, 0x2u);  // 00056FD0 push 0x02
    Push(c, c.edx);  // 00056FD2 push edx
    W32(c.esp + 0x6Cu, c.ebp);  // 00056FD3 mov [esp+0x6C], ebp
    CallAt(c, 0x001F019A, 0x00056FDC);  // 00056FD7 call 0x001F019A
    c.eax = R32(c.esi);  // 00056FDC mov eax, [esi]
    c.edi = uint32_t(int32_t(int16_t(uint32_t(R16(c.esp + 0x40u)))));  // 00056FDE movsx edi, word ptr [esp+0x40]
    Push(c, c.eax);  // 00056FE3 push eax
    Push(c, 0x1u);  // 00056FE4 push 0x01
    c.ecx = c.esp + 0x48u;  // 00056FE6 lea ecx, [esp+0x48]
    Push(c, 0x2u);  // 00056FEA push 0x02
    Push(c, c.ecx);  // 00056FEC push ecx
    W32(c.esp + 0x80u, c.edi);  // 00056FED mov [esp+0x80], edi
    CallAt(c, 0x001F019A, 0x00056FF9);  // 00056FF4 call 0x001F019A
    c.eax = R32(c.esi);  // 00056FF9 mov eax, [esi]
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esp + 0x50u)))));  // 00056FFB movsx edx, word ptr [esp+0x50]
    c.esp = c.esp + 0x40u;  // 00057000 add esp, 0x40
    Push(c, c.eax);  // 00057003 push eax
    Push(c, 0x1u);  // 00057004 push 0x01
    c.ecx = c.esp + 0x18u;  // 00057006 lea ecx, [esp+0x18]
    Push(c, 0x2u);  // 0005700A push 0x02
    Push(c, c.ecx);  // 0005700C push ecx
    W32(c.esp + 0x54u, c.edx);  // 0005700D mov [esp+0x54], edx
    CallAt(c, 0x001F019A, 0x00057016);  // 00057011 call 0x001F019A
    c.eax = R32(c.esi);  // 00057016 mov eax, [esi]
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esp + 0x20u)))));  // 00057018 movsx edx, word ptr [esp+0x20]
    Push(c, c.eax);  // 0005701D push eax
    Push(c, 0x1u);  // 0005701E push 0x01
    c.ecx = c.esp + 0x28u;  // 00057020 lea ecx, [esp+0x28]
    Push(c, 0x4u);  // 00057024 push 0x04
    Push(c, c.ecx);  // 00057026 push ecx
    W32(c.esp + 0x68u, c.edx);  // 00057027 mov [esp+0x68], edx
    CallAt(c, 0x001F019A, 0x00057030);  // 0005702B call 0x001F019A
    c.eax = R32(c.esi);  // 00057030 mov eax, [esi]
    c.edx = R32(c.esp + 0x30u);  // 00057032 mov edx, [esp+0x30]
    Push(c, c.eax);  // 00057036 push eax
    Push(c, 0x1u);  // 00057037 push 0x01
    c.ecx = c.esp + 0x38u;  // 00057039 lea ecx, [esp+0x38]
    Push(c, 0x4u);  // 0005703D push 0x04
    Push(c, c.ecx);  // 0005703F push ecx
    W32(c.esp + 0x7Cu, c.edx);  // 00057040 mov [esp+0x7C], edx
    CallAt(c, 0x001F019A, 0x00057049);  // 00057044 call 0x001F019A
    c.esp = c.esp + 0x30u;  // 00057049 add esp, 0x30
    c.eax = R32(c.esp + 0x14u);  // 0005704C mov eax, [esp+0x14]
    if (c.eax != 0) goto loc_0005710F;  // 00057052 jnz 0x0005710F
    c.eax = R32(c.esp + 0x74u);  // 00057058 mov eax, [esp+0x74]
    if (c.eax == 0) goto loc_000570A4;  // 0005705E jz 0x000570A4
    c.ecx = R32(c.esp + 0x78u);  // 00057060 mov ecx, [esp+0x78]
    if (c.ebx < c.ecx) {  // 00057066 jnb 0x00057070
        W8(c.ebx + c.eax * 1, uint8_t(0x0u));  // 00057068 mov byte ptr [ebx+eax*1], 0x00
        c.edi = c.ebx;  // 0005706C mov edi, ebx
        goto loc_00057072;  // 0005706E jmp 0x00057072
    }
    c.edi = c.ecx;  // 00057070 mov edi, ecx
loc_00057072:
    if (int32_t(c.ebx) == 0) goto loc_00057096;  // 00057074 jbe 0x00057096
    if (int32_t(c.ecx) == 0) goto loc_00057096;  // 00057078 jbe 0x00057096
    c.edx = R32(c.esi);  // 0005707A mov edx, [esi]
    Push(c, c.edx);  // 0005707C push edx
    Push(c, 0x1u);  // 0005707D push 0x01
    Push(c, c.edi);  // 0005707F push edi
    Push(c, c.eax);  // 00057080 push eax
    CallAt(c, 0x001F019A, 0x00057086);  // 00057081 call 0x001F019A
    c.esp = c.esp + 0x10u;  // 00057086 add esp, 0x10
    if (c.eax == 0x1u) goto loc_00057096;  // 0005708C jz 0x00057096
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0005708E mov dword ptr [esp+0x14], 0xFFFFFFFF
loc_00057096:
    c.eax = R32(c.esp + 0x14u);  // 00057096 mov eax, [esp+0x14]
    c.ebx = c.ebx - c.edi;  // 0005709A sub ebx, edi
    ua = c.eax;
    c.edi = R32(c.esp + 0x40u);  // 0005709E mov edi, [esp+0x40]
    if (ua != 0) goto loc_0005710F;  // 000570A2 jnz 0x0005710F
loc_000570A4:
    c.eax = R32(c.esp + 0x7Cu);  // 000570A4 mov eax, [esp+0x7C]
    if (c.eax == 0) goto loc_0005710F;  // 000570AA jz 0x0005710F
    c.edi = R32(c.esp + 0x80u);  // 000570AC mov edi, [esp+0x80]
    if (c.ebp < c.edi) c.edi = c.ebp;  // 000570B5 cmovb edi, ebp
    if (c.ebx == 0) goto loc_000570DA;  // 000570BA jz 0x000570DA
    c.eax = R32(c.esi);  // 000570BC mov eax, [esi]
    Push(c, 0x1u);  // 000570BE push 0x01
    Push(c, c.ebx);  // 000570C0 push ebx
    Push(c, c.eax);  // 000570C1 push eax
    CallAt(c, 0x001F06FB, 0x000570C7);  // 000570C2 call 0x001F06FB
    c.esp = c.esp + 0xCu;  // 000570C7 add esp, 0x0C
    if (c.eax == 0) {  // 000570CC jnz 0x000570D2
        c.ebx = 0u;  // 000570CE xor ebx, ebx
        goto loc_000570DA;  // 000570D0 jmp 0x000570DA
    }
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 000570D2 mov dword ptr [esp+0x14], 0xFFFFFFFF
loc_000570DA:
    if (int32_t(c.ebp) == 0) goto loc_00057109;  // 000570DC jbe 0x00057109
    c.eax = R32(c.esp + 0x80u);  // 000570DE mov eax, [esp+0x80]
    if (int32_t(c.eax) == 0) goto loc_00057109;  // 000570E7 jbe 0x00057109
    c.ecx = R32(c.esi);  // 000570E9 mov ecx, [esi]
    c.edx = R32(c.esp + 0x7Cu);  // 000570EB mov edx, [esp+0x7C]
    Push(c, c.ecx);  // 000570EF push ecx
    Push(c, 0x1u);  // 000570F0 push 0x01
    Push(c, c.edi);  // 000570F2 push edi
    Push(c, c.edx);  // 000570F3 push edx
    CallAt(c, 0x001F019A, 0x000570F9);  // 000570F4 call 0x001F019A
    c.esp = c.esp + 0x10u;  // 000570F9 add esp, 0x10
    if (c.eax == 0x1u) goto loc_00057109;  // 000570FF jz 0x00057109
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00057101 mov dword ptr [esp+0x14], 0xFFFFFFFF
loc_00057109:
    c.ebp = c.ebp - c.edi;  // 00057109 sub ebp, edi
    c.edi = R32(c.esp + 0x40u);  // 0005710B mov edi, [esp+0x40]
loc_0005710F:
    c.eax = R32(c.esp + 0x14u);  // 0005710F mov eax, [esp+0x14]
    c.ebx = c.ebx + c.ebp;  // 00057113 add ebx, ebp
    if (c.eax != 0) goto loc_000571BE;  // 00057117 jnz 0x000571BE
    c.eax = R32(c.esp + 0x84u);  // 0005711D mov eax, [esp+0x84]
    if (c.eax == 0) goto loc_0005719D;  // 00057126 jz 0x0005719D
    c.ebp = R32(c.esp + 0x88u);  // 00057128 mov ebp, [esp+0x88]
    if (c.edi < c.ebp) {  // 00057131 jnb 0x00057139
        W8(c.edi + c.eax * 1, uint8_t(0x0u));  // 00057133 mov byte ptr [edi+eax*1], 0x00
        c.ebp = c.edi;  // 00057137 mov ebp, edi
    }
    if (c.ebx == 0) goto loc_00057157;  // 0005713B jz 0x00057157
    c.eax = R32(c.esi);  // 0005713D mov eax, [esi]
    Push(c, 0x1u);  // 0005713F push 0x01
    Push(c, c.ebx);  // 00057141 push ebx
    Push(c, c.eax);  // 00057142 push eax
    CallAt(c, 0x001F06FB, 0x00057148);  // 00057143 call 0x001F06FB
    c.esp = c.esp + 0xCu;  // 00057148 add esp, 0x0C
    if (c.eax == 0) goto loc_00057157;  // 0005714D jz 0x00057157
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0005714F mov dword ptr [esp+0x14], 0xFFFFFFFF
loc_00057157:
    if (int32_t(c.edi) == 0) goto loc_00057195;  // 00057159 jbe 0x00057195
    c.eax = R32(c.esp + 0x88u);  // 0005715B mov eax, [esp+0x88]
    if (int32_t(c.eax) == 0) goto loc_00057195;  // 00057164 jbe 0x00057195
    c.ecx = R32(c.esi);  // 00057166 mov ecx, [esi]
    c.edx = R32(c.esp + 0x84u);  // 00057168 mov edx, [esp+0x84]
    Push(c, c.ecx);  // 0005716F push ecx
    Push(c, 0x1u);  // 00057170 push 0x01
    Push(c, c.ebp);  // 00057172 push ebp
    Push(c, c.edx);  // 00057173 push edx
    CallAt(c, 0x001F019A, 0x00057179);  // 00057174 call 0x001F019A
    c.esp = c.esp + 0x10u;  // 00057179 add esp, 0x10
    if (c.eax == 0x1u) goto loc_00057195;  // 0005717F jz 0x00057195
    c.edi = Pop(c);  // 00057181 pop edi
    c.ebp = Pop(c);  // 00057182 pop ebp
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00057183 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    c.eax = R32(c.esp + 0xCu);  // 0005718B mov eax, [esp+0x0C]
    c.ebx = Pop(c);  // 0005718F pop ebx
    c.esi = Pop(c);  // 00057190 pop esi
    c.esp = c.esp + 0x58u;  // 00057191 add esp, 0x58
    return Ret(c);  // 00057194 ret
loc_00057195:
    c.eax = R32(c.esp + 0x14u);  // 00057195 mov eax, [esp+0x14]
    if (c.eax != 0) goto loc_000571BE;  // 0005719B jnz 0x000571BE
loc_0005719D:
    c.edi = R32(c.esp + 0x6Cu);  // 0005719D mov edi, [esp+0x6C]
    if (c.edi != 0) {  // 000571A3 jz 0x000571B0
        c.ecx = 0x14u;  // 000571A5 mov ecx, 0x14
        c.esi = c.esp + 0x18u;  // 000571AA lea esi, [esp+0x18]
        x86_rep_movs(c, kernel::g_base, 4);  // 000571AE rep movsd
    }
    c.eax = R32(c.esp + 0x70u);  // 000571B0 mov eax, [esp+0x70]
    if (c.eax == 0) goto loc_000571BE;  // 000571B6 jz 0x000571BE
    c.ecx = R32(c.esp + 0x10u);  // 000571B8 mov ecx, [esp+0x10]
    W32(c.eax, c.ecx);  // 000571BC mov [eax], ecx
loc_000571BE:
    c.eax = R32(c.esp + 0x14u);  // 000571BE mov eax, [esp+0x14]
    c.edi = Pop(c);  // 000571C2 pop edi
    c.ebp = Pop(c);  // 000571C3 pop ebp
    c.ebx = Pop(c);  // 000571C4 pop ebx
    c.esi = Pop(c);  // 000571C5 pop esi
    c.esp = c.esp + 0x58u;  // 000571C6 add esp, 0x58
    return Ret(c);  // 000571C9 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00056E10) { decomp::unzlocal_GetCurrentFileInfoInternal(ctx); }
