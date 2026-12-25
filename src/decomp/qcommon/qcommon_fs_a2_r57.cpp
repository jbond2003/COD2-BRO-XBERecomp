// qcommon / qcommon_fs, agent 2 round 57: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
// tools/decomp/draft.py (each line keeps the instruction it comes from): the same registers, pushes and return addresses as
// the game. How each was checked is in its row of the batch table.
#include <cmath>

#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;


// FS_FOpenFileRead (0029CDE0): (name, where the handle goes, unique) a file opened for reading: each search path in turn, the pack's hash table or the disk, its handle and length; copied from the CD path when set; -1 when not found
void FS_FOpenFileRead(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x108u;  // 0029CDE0 sub esp, 0x108
    Push(c, c.ebx);  // 0029CDE6 push ebx
    Push(c, c.ebp);  // 0029CDE7 push ebp
    c.ebp = R32(c.esp + 0x118u);  // 0029CDE8 mov ebp, [esp+0x118]
    c.ebx = 0u;  // 0029CDEF xor ebx, ebx
    ua = c.ebp; ub = c.ebx;
    Push(c, c.esi);  // 0029CDF3 push esi
    Push(c, c.edi);  // 0029CDF4 push edi
    W32(c.esp + 0x10u, c.ebx);  // 0029CDF5 mov [esp+0x10], ebx
    if (ua != ub) goto loc_0029CF74;  // 0029CDF9 jnz 0x0029CF74
    c.ebp = R32(0x95F578u);  // 0029CDFF mov ebp, [0x0095F578]
    if (c.ebp == c.ebx) goto loc_0029CF4E;  // 0029CE07 jz 0x0029CF4E
    c.ecx = c.ecx;  // 0029CE0D lea ecx, [ecx]
loc_0029CE10:
    c.eax = R32(c.ebp + 0xCu);  // 0029CE10 mov eax, [ebp+0x0C]
    if (c.eax == c.ebx) goto loc_0029CE3B;  // 0029CE15 jz 0x0029CE3B
    c.ecx = R32(0x940A04u);  // 0029CE17 mov ecx, [0x00940A04]
    if (R32(c.ecx + 0x20u) != c.ebx) goto loc_0029CF43;  // 0029CE20 jnz 0x0029CF43
    if (c.eax == c.ebx) goto loc_0029CE3B;  // 0029CE28 jz 0x0029CE3B
    c.eax = R32(0x93F7FCu);  // 0029CE2A mov eax, [0x0093F7FC]
    c.edx = R32(c.ebp + 0x10u);  // 0029CE2F mov edx, [ebp+0x10]
    if (c.edx != R32(c.eax + 0x20u)) goto loc_0029CF43;  // 0029CE35 jnz 0x0029CF43
loc_0029CE3B:
    c.eax = R32(c.ebp + 0x4u);  // 0029CE3B mov eax, [ebp+0x04]
    ua = c.eax; ub = c.ebx;
    c.edi = R32(c.esp + 0x11Cu);  // 0029CE40 mov edi, [esp+0x11C]
    if (ua != ub) {  // 0029CE47 jz 0x0029CE5E
        c.ecx = R32(c.eax + 0x194u);  // 0029CE49 mov ecx, [eax+0x194]
        Push(c, c.ecx);  // 0029CE4F push ecx
        c.eax = c.edi;  // 0029CE50 mov eax, edi
        CallAt(c, 0x00295F90, 0x0029CE57);  // 0029CE52 call 0x00295F90
        c.esp = c.esp + 0x4u;  // 0029CE57 add esp, 0x04
        W32(c.esp + 0x10u, c.eax);  // 0029CE5A mov [esp+0x10], eax
    }
    c.eax = R32(c.ebp + 0x4u);  // 0029CE5E mov eax, [ebp+0x04]
    if (c.eax == c.ebx) goto loc_0029CE94;  // 0029CE63 jz 0x0029CE94
    c.edx = R32(c.eax + 0x198u);  // 0029CE65 mov edx, [eax+0x198]
    c.eax = R32(c.esp + 0x10u);  // 0029CE6B mov eax, [esp+0x10]
    c.esi = R32(c.edx + c.eax * 4);  // 0029CE6F mov esi, [edx+eax*4]
    if (c.esi == c.ebx) goto loc_0029CE94;  // 0029CE74 jz 0x0029CE94
loc_0029CE76:
    c.edx = R32(c.esi + 0x10u);  // 0029CE76 mov edx, [esi+0x10]
    c.eax = c.edi;  // 0029CE79 mov eax, edi
    CallAt(c, 0x00297D10, 0x0029CE80);  // 0029CE7B call 0x00297D10
    if (c.eax == 0) goto loc_0029CF64;  // 0029CE82 jz 0x0029CF64
    c.esi = R32(c.esi + 0x14u);  // 0029CE88 mov esi, [esi+0x14]
    if (c.esi != c.ebx) goto loc_0029CE76;  // 0029CE8D jnz 0x0029CE76
    goto loc_0029CF43;  // 0029CE8F jmp 0x0029CF43
loc_0029CE94:
    c.ecx = R32(c.ebp + 0x8u);  // 0029CE94 mov ecx, [ebp+0x08]
    if (c.ecx == c.ebx) goto loc_0029CF43;  // 0029CE99 jz 0x0029CF43
    c.edx = R32(c.esp + 0x128u);  // 0029CE9F mov edx, [esp+0x128]
    Push(c, c.edx);  // 0029CEA6 push edx
    c.eax = c.esp + 0x1Cu;  // 0029CEA7 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0029CEAB push eax
    Push(c, c.edi);  // 0029CEAC push edi
    c.eax = c.ecx + 0x80u;  // 0029CEAD lea eax, [ecx+0x80]
    CallAt(c, 0x00297EF0, 0x0029CEB8);  // 0029CEB3 call 0x00297EF0
    c.ecx = c.esp + 0x24u;  // 0029CEB8 lea ecx, [esp+0x24]
    Push(c, 0x838080u);  // 0029CEBC push 0x838080
    Push(c, c.ecx);  // 0029CEC1 push ecx
    CallAt(c, 0x001EFFB3, 0x0029CEC7);  // 0029CEC2 call 0x001EFFB3
    c.esp = c.esp + 0x14u;  // 0029CEC7 add esp, 0x14
    if (c.eax != c.ebx) goto loc_0029CF5B;  // 0029CECC jnz 0x0029CF5B
    c.eax = 0u;  // 0029CED2 xor eax, eax
loc_0029CED4:
    SetLow8(c.ecx, uint32_t(R8(c.esp + c.eax * 1 + 0x18u)));  // 0029CED4 mov cl, byte ptr [esp+eax*1+0x18]
    W8(c.esp + c.eax * 1 + 0x98u, uint8_t((c.ecx & 0xFF)));  // 0029CED8 mov byte ptr [esp+eax*1+0x98], cl
    c.eax = c.eax + 1u;  // 0029CEDF inc eax
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_0029CED4;  // 0029CEE2 jnz 0x0029CED4
    c.eax = c.esp + 0x98u;  // 0029CEE4 lea eax, [esp+0x98]
    c.edx = 0u;  // 0029CEEB xor edx, edx
    c.esi = c.eax + 0x1u;  // 0029CEED lea esi, [eax+0x01]
loc_0029CEF0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0029CEF0 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 0029CEF2 inc eax
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_0029CEF0;  // 0029CEF5 jnz 0x0029CEF0
    ua = c.eax; ub = c.esi;
    c.eax = c.eax - c.esi;  // 0029CEF7 sub eax, esi
    W32(c.esp + 0x14u, c.eax);  // 0029CEF9 mov [esp+0x14], eax
    if (ua == ub) goto loc_0029CF2D;  // 0029CEFD jz 0x0029CF2D
loc_0029CF00:
    if (uint32_t(R8(c.esp + c.edx * 1 + 0x98u)) == 0x40u) {  // 0029CF08 jnz 0x0029CF12
        W8(c.esp + c.edx * 1 + 0x98u, uint8_t(0x24u));  // 0029CF0A mov byte ptr [esp+edx*1+0x98], 0x24
    }
    c.eax = c.esp + 0x98u;  // 0029CF12 lea eax, [esp+0x98]
    c.edx = c.edx + 1u;  // 0029CF19 inc edx
    c.esi = c.eax + 0x1u;  // 0029CF1A lea esi, [eax+0x01]
    c.ecx = c.ecx;  // 0029CF1D lea ecx, [ecx]
loc_0029CF20:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0029CF20 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 0029CF22 inc eax
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_0029CF20;  // 0029CF25 jnz 0x0029CF20
    c.eax = c.eax - c.esi;  // 0029CF27 sub eax, esi
    if (c.edx < c.eax) goto loc_0029CF00;  // 0029CF2B jb 0x0029CF00
loc_0029CF2D:
    c.edx = c.esp + 0x18u;  // 0029CF2D lea edx, [esp+0x18]
    Push(c, 0x838080u);  // 0029CF31 push 0x838080
    Push(c, c.edx);  // 0029CF36 push edx
    CallAt(c, 0x001EFFB3, 0x0029CF3C);  // 0029CF37 call 0x001EFFB3
    c.esp = c.esp + 0x8u;  // 0029CF3C add esp, 0x08
    if (c.eax != c.ebx) goto loc_0029CF5B;  // 0029CF41 jnz 0x0029CF5B
loc_0029CF43:
    c.ebp = R32(c.ebp);  // 0029CF43 mov ebp, [ebp]
    if (c.ebp != c.ebx) goto loc_0029CE10;  // 0029CF48 jnz 0x0029CE10
loc_0029CF4E:
    c.edi = Pop(c);  // 0029CF4E pop edi
    c.esi = Pop(c);  // 0029CF4F pop esi
    c.ebp = Pop(c);  // 0029CF50 pop ebp
    c.eax = 0u;  // 0029CF51 xor eax, eax
    c.ebx = Pop(c);  // 0029CF53 pop ebx
    c.esp = c.esp + 0x108u;  // 0029CF54 add esp, 0x108
    return Ret(c);  // 0029CF5A ret
loc_0029CF5B:
    Push(c, c.eax);  // 0029CF5B push eax
    CallAt(c, 0x001F0790, 0x0029CF61);  // 0029CF5C call 0x001F0790
    c.esp = c.esp + 0x4u;  // 0029CF61 add esp, 0x04
loc_0029CF64:
    c.edi = Pop(c);  // 0029CF64 pop edi
    c.esi = Pop(c);  // 0029CF65 pop esi
    c.ebp = Pop(c);  // 0029CF66 pop ebp
    c.eax = 0x1u;  // 0029CF67 mov eax, 0x01
    c.ebx = Pop(c);  // 0029CF6C pop ebx
    c.esp = c.esp + 0x108u;  // 0029CF6D add esp, 0x108
    return Ret(c);  // 0029CF73 ret
loc_0029CF74:
    c.esi = R32(c.esp + 0x11Cu);  // 0029CF74 mov esi, [esp+0x11C]
    Push(c, 0x8380A4u);  // 0029CF7B push 0x8380A4
    Push(c, c.esi);  // 0029CF80 push esi
    CallAt(c, 0x001EFB10, 0x0029CF86);  // 0029CF81 call 0x001EFB10
    c.esp = c.esp + 0x8u;  // 0029CF86 add esp, 0x08
    if (c.eax != 0) goto loc_0029D12A;  // 0029CF8B jnz 0x0029D12A
    Push(c, 0x8380A0u);  // 0029CF91 push 0x8380A0
    Push(c, c.esi);  // 0029CF96 push esi
    CallAt(c, 0x001EFB10, 0x0029CF9C);  // 0029CF97 call 0x001EFB10
    c.esp = c.esp + 0x8u;  // 0029CF9C add esp, 0x08
    if (c.eax != 0) goto loc_0029D12A;  // 0029CFA1 jnz 0x0029D12A
    c.eax = R32(c.esp + 0x128u);  // 0029CFA7 mov eax, [esp+0x128]
    CallAt(c, 0x00295F30, 0x0029CFB3);  // 0029CFAE call 0x00295F30
    c.edi = R32(0x95F578u);  // 0029CFB3 mov edi, [0x0095F578]
    c.ecx = R32(c.esp + 0x124u);  // 0029CFB9 mov ecx, [esp+0x124]
    W32(c.ebp, c.eax);  // 0029CFC0 mov [ebp], eax
    c.eax = c.eax + c.eax * 8;  // 0029CFC3 lea eax, [eax+eax*8]
    c.eax = c.eax << 5u;  // 0029CFC6 shl eax, 0x05
    ua = c.edi; ub = c.ebx;
    W32(c.eax + 0x9477A4u, c.ecx);  // 0029CFCB mov [eax+0x9477A4], ecx
    if (ua == ub) goto loc_0029D12A;  // 0029CFD1 jz 0x0029D12A
loc_0029CFD7:
    c.eax = R32(c.edi + 0xCu);  // 0029CFD7 mov eax, [edi+0x0C]
    if (c.eax == c.ebx) goto loc_0029D003;  // 0029CFDC jz 0x0029D003
    c.edx = R32(0x940A04u);  // 0029CFDE mov edx, [0x00940A04]
    if (R32(c.edx + 0x20u) != c.ebx) goto loc_0029D120;  // 0029CFE7 jnz 0x0029D120
    if (c.eax == c.ebx) goto loc_0029D003;  // 0029CFEF jz 0x0029D003
    c.ecx = R32(0x93F7FCu);  // 0029CFF1 mov ecx, [0x0093F7FC]
    c.eax = R32(c.edi + 0x10u);  // 0029CFF7 mov eax, [edi+0x10]
    if (c.eax != R32(c.ecx + 0x20u)) goto loc_0029D120;  // 0029CFFD jnz 0x0029D120
loc_0029D003:
    c.esi = R32(c.edi + 0x4u);  // 0029D003 mov esi, [edi+0x04]
    if (c.esi != c.ebx) {  // 0029D008 jz 0x0029D024
        c.edx = R32(c.esi + 0x194u);  // 0029D00A mov edx, [esi+0x194]
        c.eax = R32(c.esp + 0x11Cu);  // 0029D010 mov eax, [esp+0x11C]
        Push(c, c.edx);  // 0029D017 push edx
        CallAt(c, 0x00295F90, 0x0029D01D);  // 0029D018 call 0x00295F90
        c.esp = c.esp + 0x4u;  // 0029D01D add esp, 0x04
        W32(c.esp + 0x10u, c.eax);  // 0029D020 mov [esp+0x10], eax
    }
    c.eax = R32(c.esp + 0x11Cu);  // 0029D024 mov eax, [esp+0x11C]
    Push(c, 0x837FACu);  // 0029D02B push 0x837FAC
    Push(c, c.eax);  // 0029D030 push eax
    CallAt(c, 0x001EFB10, 0x0029D036);  // 0029D031 call 0x001EFB10
    c.esp = c.esp + 0x8u;  // 0029D036 add esp, 0x08
    if (c.eax == 0) goto loc_0029D07A;  // 0029D03B jz 0x0029D07A
    if (c.esi == c.ebx) goto loc_0029D058;  // 0029D03F jz 0x0029D058
    c.ecx = R32(c.esi + 0x198u);  // 0029D041 mov ecx, [esi+0x198]
    c.edx = R32(c.esp + 0x10u);  // 0029D047 mov edx, [esp+0x10]
    if (R32(c.ecx + c.edx * 4) == c.ebx) goto loc_0029D058;  // 0029D04E jz 0x0029D058
    c.eax = c.esi + 0x100u;  // 0029D050 lea eax, [esi+0x100]
    goto loc_0029D064;  // 0029D056 jmp 0x0029D064
loc_0029D058:
    c.eax = R32(c.edi + 0x8u);  // 0029D058 mov eax, [edi+0x08]
    if (c.eax == c.ebx) goto loc_0029D07A;  // 0029D05D jz 0x0029D07A
    c.eax = c.eax + 0x80u;  // 0029D05F add eax, 0x80
loc_0029D064:
    Push(c, 0x7Fu);  // 0029D064 push 0x7F
    Push(c, c.eax);  // 0029D066 push eax
    Push(c, 0x940200u);  // 0029D067 push 0x940200
    CallAt(c, 0x001EED80, 0x0029D071);  // 0029D06C call 0x001EED80
    c.esp = c.esp + 0xCu;  // 0029D071 add esp, 0x0C
    W8(0x94027Fu, uint8_t((c.ebx & 0xFF)));  // 0029D074 mov byte ptr [0x0094027F], bl
loc_0029D07A:
    if (c.esi != c.ebx) {  // 0029D07C jz 0x0029D091
        c.ecx = R32(c.esi + 0x198u);  // 0029D07E mov ecx, [esi+0x198]
        c.edx = R32(c.esp + 0x10u);  // 0029D084 mov edx, [esp+0x10]
        if (R32(c.ecx + c.edx * 4) != c.ebx) goto loc_0029D120;  // 0029D08B jnz 0x0029D120
    }
    if (R32(c.edi + 0x8u) == c.ebx) goto loc_0029D120;  // 0029D094 jz 0x0029D120
    c.edx = R32(c.esp + 0x11Cu);  // 0029D09A mov edx, [esp+0x11C]
    CallAt(c, 0x00295E00, 0x0029D0A6);  // 0029D0A1 call 0x00295E00
    c.ecx = R32(0x93FCC4u);  // 0029D0A6 mov ecx, [0x0093FCC4]
    if (R32(c.ecx + 0x20u) == c.ebx) {  // 0029D0AF jnz 0x0029D0B9
        if (R32(0x93FCC8u) == c.ebx) goto loc_0029D0C7;  // 0029D0B7 jz 0x0029D0C7
    }
    if (R32(c.edi + 0xCu) != c.ebx) goto loc_0029D0C7;  // 0029D0BC jnz 0x0029D0C7
    CallAt(c, 0x0029AB20, 0x0029D0C3);  // 0029D0BE call 0x0029AB20
    if (c.eax == 0) goto loc_0029D120;  // 0029D0C5 jz 0x0029D120
loc_0029D0C7:
    c.edx = R32(c.esp + 0x128u);  // 0029D0C7 mov edx, [esp+0x128]
    c.esi = R32(c.edi + 0x8u);  // 0029D0CE mov esi, [edi+0x08]
    c.ecx = R32(c.esp + 0x11Cu);  // 0029D0D1 mov ecx, [esp+0x11C]
    Push(c, c.edx);  // 0029D0D8 push edx
    c.eax = c.esp + 0x1Cu;  // 0029D0D9 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0029D0DD push eax
    Push(c, c.ecx);  // 0029D0DE push ecx
    c.eax = c.esi + 0x80u;  // 0029D0DF lea eax, [esi+0x80]
    c.ecx = c.esi;  // 0029D0E5 mov ecx, esi
    CallAt(c, 0x00297EF0, 0x0029D0EC);  // 0029D0E7 call 0x00297EF0
    c.edx = c.esp + 0x24u;  // 0029D0EC lea edx, [esp+0x24]
    Push(c, 0x838080u);  // 0029D0F0 push 0x838080
    Push(c, c.edx);  // 0029D0F5 push edx
    CallAt(c, 0x001EFFB3, 0x0029D0FB);  // 0029D0F6 call 0x001EFFB3
    c.ecx = R32(c.ebp);  // 0029D0FB mov ecx, [ebp]
    c.ecx = c.ecx + c.ecx * 8;  // 0029D0FE lea ecx, [ecx+ecx*8]
    c.ecx = c.ecx << 5u;  // 0029D101 shl ecx, 0x05
    W32(c.ecx + 0x9477A0u, c.eax);  // 0029D104 mov [ecx+0x9477A0], eax
    c.eax = R32(c.ebp);  // 0029D10A mov eax, [ebp]
    c.edx = c.eax + c.eax * 8;  // 0029D10D lea edx, [eax+eax*8]
    c.edx = c.edx << 5u;  // 0029D110 shl edx, 0x05
    c.eax = R32(c.edx + 0x9477A0u);  // 0029D113 mov eax, [edx+0x9477A0]
    c.esp = c.esp + 0x14u;  // 0029D119 add esp, 0x14
    if (c.eax != c.ebx) goto loc_0029D13B;  // 0029D11E jnz 0x0029D13B
loc_0029D120:
    c.edi = R32(c.edi);  // 0029D120 mov edi, [edi]
    if (c.edi != c.ebx) goto loc_0029CFD7;  // 0029D124 jnz 0x0029CFD7
loc_0029D12A:
    c.edi = Pop(c);  // 0029D12A pop edi
    c.esi = Pop(c);  // 0029D12B pop esi
    W32(c.ebp, c.ebx);  // 0029D12C mov [ebp], ebx
    c.ebp = Pop(c);  // 0029D12F pop ebp
    c.eax = c.eax | 0xFFFFFFFFu;  // 0029D130 or eax, 0xFFFFFFFF
    c.ebx = Pop(c);  // 0029D133 pop ebx
    c.esp = c.esp + 0x108u;  // 0029D134 add esp, 0x108
    return Ret(c);  // 0029D13A ret
loc_0029D13B:
    c.eax = R32(c.ebp);  // 0029D13B mov eax, [ebp]
    c.edi = c.eax + c.eax * 8;  // 0029D13E lea edi, [eax+eax*8]
    c.eax = R32(c.esp + 0x11Cu);  // 0029D141 mov eax, [esp+0x11C]
    Push(c, 0xFFu);  // 0029D148 push 0xFF
    c.edi = c.edi << 5u;  // 0029D14D shl edi, 0x05
    Push(c, c.eax);  // 0029D150 push eax
    c.edi = c.edi + 0x9477C0u;  // 0029D151 add edi, 0x9477C0
    Push(c, c.edi);  // 0029D157 push edi
    CallAt(c, 0x001EED80, 0x0029D15D);  // 0029D158 call 0x001EED80
    c.edx = R32(0x93F80Cu);  // 0029D15D mov edx, [0x0093F80C]
    W8(c.edi + 0xFFu, uint8_t((c.ebx & 0xFF)));  // 0029D163 mov byte ptr [edi+0xFF], bl
    c.eax = R32(c.ebp);  // 0029D169 mov eax, [ebp]
    c.ecx = c.eax + c.eax * 8;  // 0029D16C lea ecx, [eax+eax*8]
    c.ecx = c.ecx << 5u;  // 0029D16F shl ecx, 0x05
    W32(c.ecx + 0x9477B8u, c.ebx);  // 0029D172 mov [ecx+0x9477B8], ebx
    c.eax = R32(c.edx + 0x20u);  // 0029D178 mov eax, [edx+0x20]
    c.esp = c.esp + 0xCu;  // 0029D17B add esp, 0x0C
    if (c.eax == c.ebx) goto loc_0029D1D4;  // 0029D180 jz 0x0029D1D4
    c.eax = R32(0x93F810u);  // 0029D182 mov eax, [0x0093F810]
    c.eax = R32(c.eax + 0x4u);  // 0029D187 mov eax, [eax+0x04]
    c.ecx = c.esi;  // 0029D18A mov ecx, esi
    CallAt(c, 0x002B00F0, 0x0029D191);  // 0029D18C call 0x002B00F0
    if (c.eax != 0) goto loc_0029D1D4;  // 0029D193 jnz 0x0029D1D4
    c.ecx = R32(c.esp + 0x128u);  // 0029D195 mov ecx, [esp+0x128]
    c.eax = R32(c.esp + 0x11Cu);  // 0029D19C mov eax, [esp+0x11C]
    Push(c, c.ecx);  // 0029D1A3 push ecx
    c.ecx = R32(0x9403E4u);  // 0029D1A4 mov ecx, [0x009403E4]
    c.ecx = R32(c.ecx + 0x4u);  // 0029D1AA mov ecx, [ecx+0x04]
    c.edx = c.esp + 0x9Cu;  // 0029D1AD lea edx, [esp+0x9C]
    Push(c, c.edx);  // 0029D1B4 push edx
    Push(c, c.eax);  // 0029D1B5 push eax
    c.eax = c.esi + 0x80u;  // 0029D1B6 lea eax, [esi+0x80]
    CallAt(c, 0x00297EF0, 0x0029D1C1);  // 0029D1BC call 0x00297EF0
    c.esp = c.esp + 0xCu;  // 0029D1C1 add esp, 0x0C
    c.eax = c.esp + 0x98u;  // 0029D1C4 lea eax, [esp+0x98]
    c.ecx = c.esp + 0x18u;  // 0029D1CB lea ecx, [esp+0x18]
    CallAt(c, 0x00297DF0, 0x0029D1D4);  // 0029D1CF call 0x00297DF0
loc_0029D1D4:
    c.eax = R32(c.ebp);  // 0029D1D4 mov eax, [ebp]
    CallAt(c, 0x00298000, 0x0029D1DC);  // 0029D1D7 call 0x00298000
    c.edi = Pop(c);  // 0029D1DC pop edi
    c.esi = Pop(c);  // 0029D1DD pop esi
    c.ebp = Pop(c);  // 0029D1DE pop ebp
    c.ebx = Pop(c);  // 0029D1DF pop ebx
    c.esp = c.esp + 0x108u;  // 0029D1E0 add esp, 0x108
    return Ret(c);  // 0029D1E6 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0029CDE0) { decomp::FS_FOpenFileRead(ctx); }
