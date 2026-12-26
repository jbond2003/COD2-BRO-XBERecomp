// game / g_client, agent 2 round 52: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
// tools/decomp/draft.py (each line keeps the instruction it comes from): the same registers, pushes and return addresses as
// the game. How each was checked is in its row of the batch table.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;


// ClientSpawn (00272800): the player's spawn: the entity's and player state's fields set up, cvars, view angles, its two 16-aligned blocks, linked in the world, the camera and streams moved there and the first frame ended
void ClientSpawn(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00272800 push ebp
    c.ebp = c.esp;  // 00272801 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00272803 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x98u;  // 00272806 sub esp, 0x98
    Push(c, c.esi);  // 0027280C push esi
    Push(c, c.edi);  // 0027280D push edi
    c.edi = c.eax;  // 0027280E mov edi, eax
    c.eax = R32(c.ebx + 0x23Cu);  // 00272810 mov eax, [ebx+0x23C]
    W32(c.esp + 0x28u, c.eax);  // 00272816 mov [esp+0x28], eax
    c.eax = c.eax + 0x520u;  // 0027281A add eax, 0x520
    W32(c.esp + 0x24u, c.eax);  // 0027281F mov [esp+0x24], eax
    W32(c.eax, 0x2u);  // 00272823 mov dword ptr [eax], 0x02
    c.eax = c.ebx;  // 00272829 mov eax, ebx
    c.esi = c.ecx;  // 0027282B mov esi, ecx
    CallAt(c, 0x00231670, 0x00272832);  // 0027282D call 0x00231670
    LoadSS(c, 0, R32(c.esi));  // 00272832 movss xmm0, dword ptr [esi]
    c.eax = R32(c.ebx + 0x23Cu);  // 00272836 mov eax, [ebx+0x23C]
    c.eax = R32(c.eax + 0xC0u);  // 0027283C mov eax, [eax+0xC0]
    c.edx = R32(c.esp + 0x28u);  // 00272842 mov edx, [esp+0x28]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00272846 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 0027284C movss xmm0, dword ptr [esi+0x04]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00272851 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 00272857 movss xmm0, dword ptr [esi+0x08]
    c.esi = R32(c.esp + 0x24u);  // 0027285C mov esi, [esp+0x24]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00272860 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(c.edi));  // 00272866 movss xmm0, dword ptr [edi]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0027286A movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.edi + 0x4u));  // 00272870 movss xmm0, dword ptr [edi+0x04]
    c.eax = ~c.eax;  // 00272875 not eax
    c.eax = c.eax & 0x8u;  // 00272877 and eax, 0x08
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0027287A movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.edi + 0x8u));  // 00272880 movss xmm0, dword ptr [edi+0x08]
    W32(c.esp + 0x20u, c.eax);  // 00272885 mov [esp+0x20], eax
    c.ecx = 0x19u;  // 00272889 mov ecx, 0x19
    c.edi = c.esp + 0x38u;  // 0027288E lea edi, [esp+0x38]
    x86_rep_movs(c, kernel::g_base, 4);  // 00272892 rep movsd
    c.ecx = R32(c.edx + 0x98u);  // 00272894 mov ecx, [edx+0x98]
    W32(c.esp + 0x24u, c.ecx);  // 0027289A mov [esp+0x24], ecx
    c.eax = 0u;  // 0027289E xor eax, eax
    c.edi = c.edx;  // 002728A0 mov edi, edx
    c.ecx = 0x190u;  // 002728A2 mov ecx, 0x190
    x86_rep_stos(c, kernel::g_base, 4);  // 002728A7 rep stosd
    c.eax = R32(c.esp + 0x24u);  // 002728A9 mov eax, [esp+0x24]
    W32(c.edx + 0x98u, c.eax);  // 002728AD mov [edx+0x98], eax
    c.edi = c.edx + 0x520u;  // 002728B3 lea edi, [edx+0x520]
    c.ecx = 0x19u;  // 002728B9 mov ecx, 0x19
    c.esi = c.esp + 0x38u;  // 002728BE lea esi, [esp+0x38]
    x86_rep_movs(c, kernel::g_base, 4);  // 002728C2 rep movsd
    c.eax = R32(c.ebx + 0x224u);  // 002728C4 mov eax, [ebx+0x224]
    c.ecx = R32(c.edx + 0x580u);  // 002728CA mov ecx, [edx+0x580]
    W32(c.edx + 0x7Cu, c.eax);  // 002728D0 mov [edx+0x7C], eax
    c.eax = R32(c.esp + 0x20u);  // 002728D3 mov eax, [esp+0x20]
    W32(c.edx + 0x108u, c.ecx);  // 002728D7 mov [edx+0x108], ecx
    c.eax = c.eax | 0x10u;  // 002728DD or eax, 0x10
    W32(c.edx + 0xC0u, c.eax);  // 002728E0 mov [edx+0xC0], eax
    c.edx = R32(c.ebx + 0xD4u);  // 002728E6 mov edx, [ebx+0xD4]
    c.edx = c.edx | 0x200u;  // 002728EC or edx, 0x200
    W32(c.ebx + 0xD4u, c.edx);  // 002728F2 mov [ebx+0xD4], edx
    c.eax = c.edx;  // 002728F8 mov eax, edx
    c.edx = R32(0x95F534u);  // 002728FA mov edx, [0x0095F534]
    ua = c.ebx; ub = R32(c.edx + 0x4u);
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00272903 movss [esp+0x18], xmm0
    if (ua != ub) {  // 00272909 jz 0x00272916
        c.eax = c.eax | 0x8u;  // 0027290B or eax, 0x08
        W32(c.ebx + 0xD4u, c.eax);  // 0027290E mov [ebx+0xD4], eax
        goto loc_0027292A;  // 00272914 jmp 0x0027292A
    }
    Push(c, 0x1u);  // 00272916 push 0x01
    Push(c, 0x82E058u);  // 00272918 push 0x82E058
    Push(c, 0x82C538u);  // 0027291D push 0x82C538
    CallAt(c, 0x0029C030, 0x00272927);  // 00272922 call 0x0029C030
    c.esp = c.esp + 0xCu;  // 00272927 add esp, 0x0C
loc_0027292A:
    c.edi = 0u;  // 0027292A xor edi, edi
    c.esi = c.ebx + 0x25Cu;  // 0027292C lea esi, [ebx+0x25C]
    W32(c.ebx + 0xCu, c.edi);  // 00272932 mov [ebx+0x0C], edi
    Push(c, 0x984BCCu);  // 00272935 push 0x984BCC
    c.ecx = c.esi;  // 0027293A mov ecx, esi
    W32(c.ebx + 0x29Cu, 0x1u);  // 0027293C mov dword ptr [ebx+0x29C], 0x01
    CallAt(c, 0x0011D600, 0x0027294B);  // 00272946 call 0x0011D600
    c.esi = R32(c.esi);  // 0027294B mov esi, [esi]
    if (c.esi != c.edi) {  // 0027294F jz 0x00272956
        c.edx = c.esi + 0x6u;  // 00272951 lea edx, [esi+0x06]
        goto loc_00272958;  // 00272954 jmp 0x00272958
    }
    c.edx = 0u;  // 00272956 xor edx, edx
loc_00272958:
    CallAt(c, 0x00292FE0, 0x0027295D);  // 00272958 call 0x00292FE0
    c.esi = c.ebx;  // 0027295D mov esi, ebx
    W32(c.ebx + 0x260u, c.eax);  // 0027295F mov [ebx+0x260], eax
    W32(c.ebx + 0x134u, 0x2000000u);  // 00272965 mov dword ptr [ebx+0x134], 0x2000000
    W32(c.ebx + 0x2A8u, 0x381C011u);  // 0027296F mov dword ptr [ebx+0x2A8], 0x381C011
    W32(c.ebx + 0x344u, 0x3u);  // 00272979 mov dword ptr [ebx+0x344], 0x03
    W32(c.ebx + 0x2A4u, 0xC000u);  // 00272983 mov dword ptr [ebx+0x2A4], 0xC000
    CallAt(c, 0x002FB310, 0x00272992);  // 0027298D call 0x002FB310
    LoadSS(c, 0, R32(0x97A8A0u));  // 00272992 movss xmm0, dword ptr [0x0097A8A0]
    W32(c.ebx + 0xE0u, c.xmm[0].u[0]);  // 0027299A movss [ebx+0xE0], xmm0
    LoadSS(c, 0, R32(0x97A8A4u));  // 002729A2 movss xmm0, dword ptr [0x0097A8A4]
    W32(c.ebx + 0xE4u, c.xmm[0].u[0]);  // 002729AA movss [ebx+0xE4], xmm0
    LoadSS(c, 0, R32(0x97A8A8u));  // 002729B2 movss xmm0, dword ptr [0x0097A8A8]
    W32(c.ebx + 0xE8u, c.xmm[0].u[0]);  // 002729BA movss [ebx+0xE8], xmm0
    LoadSS(c, 0, R32(0x984D00u));  // 002729C2 movss xmm0, dword ptr [0x00984D00]
    W32(c.ebx + 0xF0u, c.xmm[0].u[0]);  // 002729CA movss [ebx+0xF0], xmm0
    LoadSS(c, 0, R32(0x984D04u));  // 002729D2 movss xmm0, dword ptr [0x00984D04]
    c.eax = R32(c.esp + 0x28u);  // 002729DA mov eax, [esp+0x28]
    W32(c.ebx + 0xF4u, c.xmm[0].u[0]);  // 002729DE movss [ebx+0xF4], xmm0
    LoadSS(c, 0, R32(0x984D08u));  // 002729E6 movss xmm0, dword ptr [0x00984D08]
    W32(c.ebx + 0xF8u, c.xmm[0].u[0]);  // 002729EE movss [ebx+0xF8], xmm0
    c.ecx = R32(c.ebx + 0xE0u);  // 002729F6 mov ecx, [ebx+0xE0]
    W32(c.eax + 0x408u, c.ecx);  // 002729FC mov [eax+0x408], ecx
    c.edx = R32(c.ebx + 0xE4u);  // 00272A02 mov edx, [ebx+0xE4]
    W32(c.eax + 0x40Cu, c.edx);  // 00272A08 mov [eax+0x40C], edx
    c.ecx = R32(c.ebx + 0xE8u);  // 00272A0E mov ecx, [ebx+0xE8]
    W32(c.eax + 0x410u, c.ecx);  // 00272A14 mov [eax+0x410], ecx
    c.edx = R32(c.ebx + 0xF0u);  // 00272A1A mov edx, [ebx+0xF0]
    W32(c.eax + 0x414u, c.edx);  // 00272A20 mov [eax+0x414], edx
    c.ecx = R32(c.ebx + 0xF4u);  // 00272A26 mov ecx, [ebx+0xF4]
    W32(c.eax + 0x418u, c.ecx);  // 00272A2C mov [eax+0x418], ecx
    c.edx = R32(c.ebx + 0xF8u);  // 00272A32 mov edx, [ebx+0xF8]
    LoadSS(c, 3, R32(0x83F124u));  // 00272A38 movss xmm3, dword ptr [0x0083F124]
    W32(c.eax + 0x41Cu, c.edx);  // 00272A40 mov [eax+0x41C], edx
    c.ecx = R32(0x929B6Cu);  // 00272A46 mov ecx, [0x00929B6C]
    c.xmm[1] = X86Xmm{};  // 00272A4C xorps xmm1, xmm1
    LoadSS(c, 2, R32(0x83EC44u));  // 00272A4F movss xmm2, dword ptr [0x0083EC44]
    W32(c.eax + 0x420u, c.ecx);  // 00272A57 mov [eax+0x420], ecx
    c.edx = R32(0x9354B4u);  // 00272A5D mov edx, [0x009354B4]
    W32(c.eax + 0x424u, c.edx);  // 00272A63 mov [eax+0x424], edx
    c.ecx = R32(0x9341C4u);  // 00272A69 mov ecx, [0x009341C4]
    W32(c.eax + 0x428u, c.ecx);  // 00272A6F mov [eax+0x428], ecx
    c.ecx = R32(c.eax + 0x108u);  // 00272A75 mov ecx, [eax+0x108]
    W32(c.eax + 0x42Cu, 0x8u);  // 00272A7B mov dword ptr [eax+0x42C], 0x08
    c.edx = R32(0x9341C4u);  // 00272A85 mov edx, [0x009341C4]
    W32(c.eax + 0xA8u, c.edx);  // 00272A8B mov [eax+0xA8], edx
    c.xmm[0].f[0] = float(int32_t(R32(0x9341C4u)));  // 00272A91 cvtsi2ss xmm0, [0x009341C4]
    W32(c.eax + 0x438u, c.xmm[3].u[0]);  // 00272A99 movss [eax+0x438], xmm3
    LoadSS(c, 3, R32(0x83ED2Cu));  // 00272AA1 movss xmm3, dword ptr [0x0083ED2C]
    W32(c.eax + 0xACu, c.xmm[0].u[0]);  // 00272AA9 movss [eax+0xAC], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 00272AB1 movss xmm0, dword ptr [0x0083EB20]
    W32(c.eax + 0x43Cu, c.xmm[3].u[0]);  // 00272AB9 movss [eax+0x43C], xmm3
    LoadSS(c, 3, R32(0x83F08Cu));  // 00272AC1 movss xmm3, dword ptr [0x0083F08C]
    W32(c.eax + 0x430u, c.xmm[2].u[0]);  // 00272AC9 movss [eax+0x430], xmm2
    W32(c.eax + 0x434u, c.xmm[0].u[0]);  // 00272AD1 movss [eax+0x434], xmm0
    W32(c.eax + 0x440u, c.xmm[3].u[0]);  // 00272AD9 movss [eax+0x440], xmm3
    LoadSS(c, 3, R32(c.esp + 0x34u));  // 00272AE1 movss xmm3, dword ptr [esp+0x34]
    W32(c.eax + 0x444u, c.xmm[0].u[0]);  // 00272AE7 movss [eax+0x444], xmm0
    W32(c.eax + 0x448u, c.xmm[0].u[0]);  // 00272AEF movss [eax+0x448], xmm0
    W32(c.eax + 0x44Cu, c.xmm[2].u[0]);  // 00272AF7 movss [eax+0x44C], xmm2
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 00272AFF movss xmm2, dword ptr [esp+0x30]
    W32(c.eax + 0x478u, c.xmm[0].u[0]);  // 00272B05 movss [eax+0x478], xmm0
    W32(c.eax + 0x45Cu, c.xmm[0].u[0]);  // 00272B0D movss [eax+0x45C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 00272B15 movss xmm0, dword ptr [esp+0x2C]
    W32(c.eax + 0xB0u, c.edi);  // 00272B1B mov [eax+0xB0], edi
    W32(c.eax + 0xBCu, c.xmm[1].u[0]);  // 00272B21 movss [eax+0xBC], xmm1
    W32(c.eax + 0x100u, c.ecx);  // 00272B29 mov [eax+0x100], ecx
    W32(c.ebx + 0x350u, c.ecx);  // 00272B2F mov [ebx+0x350], ecx
    W32(c.ebx + 0x20u, c.xmm[0].u[0]);  // 00272B35 movss [ebx+0x20], xmm0
    W32(c.ebx + 0x24u, c.xmm[2].u[0]);  // 00272B3A movss [ebx+0x24], xmm2
    W32(c.ebx + 0x28u, c.xmm[3].u[0]);  // 00272B3F movss [ebx+0x28], xmm3
    W32(c.ebx + 0x14u, c.edi);  // 00272B44 mov [ebx+0x14], edi
    W32(c.ebx + 0x18u, c.edi);  // 00272B47 mov [ebx+0x18], edi
    W32(c.ebx + 0x1Cu, c.edi);  // 00272B4A mov [ebx+0x1C], edi
    W32(c.ebx + 0x34u, c.xmm[1].u[0]);  // 00272B4D movss [ebx+0x34], xmm1
    W32(c.ebx + 0x30u, c.xmm[1].u[0]);  // 00272B52 movss [ebx+0x30], xmm1
    W32(c.ebx + 0x2Cu, c.xmm[1].u[0]);  // 00272B57 movss [ebx+0x2C], xmm1
    W32(c.ebx + 0x140u, c.xmm[0].u[0]);  // 00272B5C movss [ebx+0x140], xmm0
    W32(c.ebx + 0x144u, c.xmm[2].u[0]);  // 00272B64 movss [ebx+0x144], xmm2
    W32(c.ebx + 0x148u, c.xmm[3].u[0]);  // 00272B6C movss [ebx+0x148], xmm3
    W32(c.eax, c.xmm[0].u[0]);  // 00272B74 movss [eax], xmm0
    W32(c.eax + 0x4u, c.xmm[2].u[0]);  // 00272B78 movss [eax+0x04], xmm2
    W32(c.eax + 0x8u, c.xmm[3].u[0]);  // 00272B7D movss [eax+0x08], xmm3
    c.ecx = R32(c.eax + 0x2Cu);  // 00272B82 mov ecx, [eax+0x2C]
    c.ecx = c.ecx & 0xFFFFFFDFu;  // 00272B85 and ecx, 0xFFFFFFDF
    c.ecx = c.ecx | 0x800u;  // 00272B88 or ecx, 0x800
    W32(c.eax + 0x2Cu, c.ecx);  // 00272B8E mov [eax+0x2C], ecx
    c.edx = R32(0x985370u);  // 00272B91 mov edx, [0x00985370]
    c.edi = R32(c.ebx + 0x23Cu);  // 00272B97 mov edi, [ebx+0x23C]
    c.ecx = c.eax;  // 00272B9D mov ecx, eax
    c.ecx = c.ecx - c.edx;  // 00272B9F sub ecx, edx
    c.eax = 0x51EB851Fu;  // 00272BA1 mov eax, 0x51EB851F
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 00272BA6 imul ecx
    c.edx = uint32_t(int32_t(c.edx) >> 9u);  // 00272BA8 sar edx, 0x09
    c.eax = c.edx;  // 00272BAB mov eax, edx
    c.eax = c.eax >> 31u;  // 00272BAD shr eax, 0x1F
    c.edi = c.edi + 0x524u;  // 00272BB0 add edi, 0x524
    c.eax = c.eax + c.edx;  // 00272BB6 add eax, edx
    if (int32_t(c.eax) >= 0) {  // 00272BB8 js 0x00272BBF
        if (int32_t(c.eax) < int32_t(0x1u)) goto loc_00272BCF;  // 00272BBD jl 0x00272BCF
    }
    Push(c, c.eax);  // 00272BBF push eax
    Push(c, 0x832E34u);  // 00272BC0 push 0x832E34
    Push(c, 0x1u);  // 00272BC5 push 0x01
    CallAt(c, 0x002938F0, 0x00272BCC);  // 00272BC7 call 0x002938F0
    c.esp = c.esp + 0xCu;  // 00272BCC add esp, 0x0C
loc_00272BCF:
    c.edx = R32(0x927E8Cu);  // 00272BCF mov edx, [0x00927E8C]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xEC0u));  // 00272BD5 imul eax, eax, 0xEC0
    c.esi = c.eax + c.edx * 1 + 0x30u;  // 00272BDB lea esi, [eax+edx*1+0x30]
    c.ecx = 0xBu;  // 00272BDF mov ecx, 0x0B
    c.eax = c.esp + 0x10u;  // 00272BE4 lea eax, [esp+0x10]
    c.edx = c.ebx;  // 00272BE8 mov edx, ebx
    x86_rep_movs(c, kernel::g_base, 4);  // 00272BEA rep movsd
    CallAt(c, 0x0024EBF0, 0x00272BF1);  // 00272BEC call 0x0024EBF0
    LoadSS(c, 0, R32(0x82EED0u));  // 00272BF1 movss xmm0, dword ptr [0x0082EED0]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00272BF9 movss [esp+0x1C], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00272BFF movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00272C05 movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00272C0B movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00272C11 movaps xmm0, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00272C16 movaps [esp+0x10], xmm0
    c.edx = R32(c.esp + 0x10u);  // 00272C1B mov edx, [esp+0x10]
    c.eax = c.ebx + 0x430u;  // 00272C1F lea eax, [ebx+0x430]
    c.ecx = c.eax;  // 00272C25 mov ecx, eax
    W32(c.ecx, c.edx);  // 00272C27 mov [ecx], edx
    c.edx = R32(c.esp + 0x14u);  // 00272C29 mov edx, [esp+0x14]
    W32(c.ecx + 0x4u, c.edx);  // 00272C2D mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x18u);  // 00272C30 mov edx, [esp+0x18]
    W32(c.ecx + 0x8u, c.edx);  // 00272C34 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x1Cu);  // 00272C37 mov edx, [esp+0x1C]
    W32(c.ecx + 0xCu, c.edx);  // 00272C3B mov [ecx+0x0C], edx
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00272C3E movaps xmm0, [eax]
    { uint32_t ea = (uint32_t)(0x82E0B0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00272C41 movaps xmm1, [0x0082E0B0]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 00272C48 xorps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00272C4B movaps [esp+0x10], xmm1
    c.ecx = R32(c.esp + 0x10u);  // 00272C50 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0x14u);  // 00272C54 mov edx, [esp+0x14]
    c.eax = c.ebx + 0x440u;  // 00272C58 lea eax, [ebx+0x440]
    W32(c.eax, c.ecx);  // 00272C5E mov [eax], ecx
    c.ecx = R32(c.esp + 0x18u);  // 00272C60 mov ecx, [esp+0x18]
    W32(c.eax + 0x4u, c.edx);  // 00272C64 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x1Cu);  // 00272C67 mov edx, [esp+0x1C]
    W32(c.eax + 0x8u, c.ecx);  // 00272C6B mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.edx);  // 00272C6E mov [eax+0x0C], edx
    c.eax = R32(c.ebx + 0x450u);  // 00272C71 mov eax, [ebx+0x450]
    c.esi = 0u;  // 00272C77 xor esi, esi
    if (c.eax != c.esi) goto loc_00272CE2;  // 00272C7B jnz 0x00272CE2
    c.eax = R32(c.ebx + 0x220u);  // 00272C7D mov eax, [ebx+0x220]
    ua = c.eax; ub = 0xFFFFFFFFu;
    c.ecx = R32(0x95F638u);  // 00272C86 mov ecx, [0x0095F638]
    if (ua == ub) {  // 00272C8C jnz 0x00272C96
        c.eax = R32(c.ecx + 0x34u);  // 00272C8E mov eax, [ecx+0x34]
        if (c.eax == 0xFFFFFFFFu) goto loc_00272CB9;  // 00272C94 jz 0x00272CB9
    }
    if (int32_t(c.eax) < int32_t(c.esi)) goto loc_00272CA5;  // 00272C98 jl 0x00272CA5
    if (int32_t(c.eax) >= int32_t(0x63u)) goto loc_00272CA5;  // 00272C9D jnl 0x00272CA5
    c.eax = R32(c.ecx + c.eax * 4 + 0x38u);  // 00272C9F mov eax, [ecx+eax*4+0x38]
    goto loc_00272CA7;  // 00272CA3 jmp 0x00272CA7
loc_00272CA5:
    c.eax = 0u;  // 00272CA5 xor eax, eax
loc_00272CA7:
    Push(c, 0x1010u);  // 00272CA7 push 0x1010
    Push(c, 0x10u);  // 00272CAC push 0x10
    c.ecx = c.eax;  // 00272CAE mov ecx, eax
    CallAt(c, 0x0028C0F0, 0x00272CB5);  // 00272CB0 call 0x0028C0F0
    if (c.eax != c.esi) goto loc_00272CCC;  // 00272CB7 jnz 0x00272CCC
loc_00272CB9:
    Push(c, 0x1010u);  // 00272CB9 push 0x1010
    Push(c, 0x10u);  // 00272CBE push 0x10
    CallAt(c, 0x00042C50, 0x00272CC5);  // 00272CC0 call 0x00042C50
    c.esp = c.esp + 0x8u;  // 00272CC5 add esp, 0x08
    if (c.eax == c.esi) goto loc_00272CDA;  // 00272CCA jz 0x00272CDA
loc_00272CCC:
    W32(c.eax + 0x1000u, c.eax);  // 00272CCC mov [eax+0x1000], eax
    W32(c.eax + 0x1004u, c.esi);  // 00272CD2 mov [eax+0x1004], esi
    goto loc_00272CDC;  // 00272CD8 jmp 0x00272CDC
loc_00272CDA:
    c.eax = 0u;  // 00272CDA xor eax, eax
loc_00272CDC:
    W32(c.ebx + 0x450u, c.eax);  // 00272CDC mov [ebx+0x450], eax
loc_00272CE2:
    if (R32(c.ebx + 0x454u) != c.esi) goto loc_00272D4F;  // 00272CE8 jnz 0x00272D4F
    c.eax = R32(c.ebx + 0x220u);  // 00272CEA mov eax, [ebx+0x220]
    ua = c.eax; ub = 0xFFFFFFFFu;
    c.ecx = R32(0x95F638u);  // 00272CF3 mov ecx, [0x0095F638]
    if (ua == ub) {  // 00272CF9 jnz 0x00272D03
        c.eax = R32(c.ecx + 0x34u);  // 00272CFB mov eax, [ecx+0x34]
        if (c.eax == 0xFFFFFFFFu) goto loc_00272D26;  // 00272D01 jz 0x00272D26
    }
    if (int32_t(c.eax) < int32_t(c.esi)) goto loc_00272D12;  // 00272D05 jl 0x00272D12
    if (int32_t(c.eax) >= int32_t(0x63u)) goto loc_00272D12;  // 00272D0A jnl 0x00272D12
    c.eax = R32(c.ecx + c.eax * 4 + 0x38u);  // 00272D0C mov eax, [ecx+eax*4+0x38]
    goto loc_00272D14;  // 00272D10 jmp 0x00272D14
loc_00272D12:
    c.eax = 0u;  // 00272D12 xor eax, eax
loc_00272D14:
    Push(c, 0x810u);  // 00272D14 push 0x810
    Push(c, 0x10u);  // 00272D19 push 0x10
    c.ecx = c.eax;  // 00272D1B mov ecx, eax
    CallAt(c, 0x0028C0F0, 0x00272D22);  // 00272D1D call 0x0028C0F0
    if (c.eax != c.esi) goto loc_00272D39;  // 00272D24 jnz 0x00272D39
loc_00272D26:
    Push(c, 0x810u);  // 00272D26 push 0x810
    Push(c, 0x10u);  // 00272D2B push 0x10
    CallAt(c, 0x00042C50, 0x00272D32);  // 00272D2D call 0x00042C50
    c.esp = c.esp + 0x8u;  // 00272D32 add esp, 0x08
    if (c.eax == c.esi) goto loc_00272D47;  // 00272D37 jz 0x00272D47
loc_00272D39:
    W32(c.eax + 0x800u, c.eax);  // 00272D39 mov [eax+0x800], eax
    W32(c.eax + 0x804u, c.esi);  // 00272D3F mov [eax+0x804], esi
    goto loc_00272D49;  // 00272D45 jmp 0x00272D49
loc_00272D47:
    c.eax = 0u;  // 00272D47 xor eax, eax
loc_00272D49:
    W32(c.ebx + 0x454u, c.eax);  // 00272D49 mov [ebx+0x454], eax
loc_00272D4F:
    c.edi = c.ebx;  // 00272D4F mov edi, ebx
    CallAt(c, 0x002D7FE0, 0x00272D56);  // 00272D51 call 0x002D7FE0
    c.esi = R32(c.esp + 0x28u);  // 00272D56 mov esi, [esp+0x28]
    c.edi = R32(c.esi + 0x2Cu);  // 00272D5A mov edi, [esi+0x2C]
    c.xmm[0] = X86Xmm{};  // 00272D5D xorps xmm0, xmm0
    W32(c.esi + 0x30u, 0x64u);  // 00272D60 mov dword ptr [esi+0x30], 0x64
    c.edi = c.edi | 0x200u;  // 00272D67 or edi, 0x200
    W32(c.esi + 0x2Cu, c.edi);  // 00272D6D mov [esi+0x2C], edi
    c.eax = R32(0x98540Cu);  // 00272D70 mov eax, [0x0098540C]
    W32(c.esi + 0x5E8u, c.eax);  // 00272D75 mov [esi+0x5E8], eax
    c.eax = 0u;  // 00272D7B xor eax, eax
    W32(c.esi + 0x59Cu, c.eax);  // 00272D7D mov [esi+0x59C], eax
    W32(c.esi + 0x5A8u, c.eax);  // 00272D83 mov [esi+0x5A8], eax
    W32(c.esi + 0x610u, c.xmm[0].u[0]);  // 00272D89 movss [esi+0x610], xmm0
    W32(c.esi + 0x60Cu, c.xmm[0].u[0]);  // 00272D91 movss [esi+0x60C], xmm0
    W32(c.esi + 0x608u, c.xmm[0].u[0]);  // 00272D99 movss [esi+0x608], xmm0
    W32(c.esi + 0x61Cu, c.xmm[0].u[0]);  // 00272DA1 movss [esi+0x61C], xmm0
    W32(c.esi + 0x618u, c.xmm[0].u[0]);  // 00272DA9 movss [esi+0x618], xmm0
    W32(c.esi + 0x614u, c.xmm[0].u[0]);  // 00272DB1 movss [esi+0x614], xmm0
    c.ecx = R32(0x98540Cu);  // 00272DB9 mov ecx, [0x0098540C]
    c.ecx = c.ecx + 0xFFFFFF9Cu;  // 00272DBF add ecx, 0xFFFFFF9C
    W32(c.esi + 0x20u, c.ecx);  // 00272DC2 mov [esi+0x20], ecx
    c.eax = R32(0x98540Cu);  // 00272DC5 mov eax, [0x0098540C]
    c.edx = R32(c.ebx + 0x23Cu);  // 00272DCA mov edx, [ebx+0x23C]
    W32(c.edx + 0x524u, c.eax);  // 00272DD0 mov [edx+0x524], eax
    c.eax = R32(c.ebx + 0x224u);  // 00272DD6 mov eax, [ebx+0x224]
    Push(c, c.eax);  // 00272DDC push eax
    CallAt(c, 0x002726B0, 0x00272DE2);  // 00272DDD call 0x002726B0
    c.esp = c.esp + 0x4u;  // 00272DE2 add esp, 0x04
    c.eax = c.ebx;  // 00272DE5 mov eax, ebx
    c.ecx = c.esi;  // 00272DE7 mov ecx, esi
    CallAt(c, 0x002BCF90, 0x00272DEE);  // 00272DE9 call 0x002BCF90
    c.ecx = R32(c.ebx + 0x23Cu);  // 00272DEE mov ecx, [ebx+0x23C]
    c.edx = R32(c.ecx);  // 00272DF4 mov edx, [ecx]
    W32(c.ebx + 0x140u, c.edx);  // 00272DF6 mov [ebx+0x140], edx
    c.eax = R32(c.ebx + 0x23Cu);  // 00272DFC mov eax, [ebx+0x23C]
    c.ecx = R32(c.eax + 0x4u);  // 00272E02 mov ecx, [eax+0x04]
    W32(c.ebx + 0x144u, c.ecx);  // 00272E05 mov [ebx+0x144], ecx
    c.edx = R32(c.ebx + 0x23Cu);  // 00272E0B mov edx, [ebx+0x23C]
    c.eax = R32(c.edx + 0x8u);  // 00272E11 mov eax, [edx+0x08]
    c.edi = c.ebx;  // 00272E14 mov edi, ebx
    W32(c.ebx + 0x148u, c.eax);  // 00272E16 mov [ebx+0x148], eax
    CallAt(c, 0x002D7FE0, 0x00272E21);  // 00272E1C call 0x002D7FE0
    c.ecx = R32(0x95F534u);  // 00272E21 mov ecx, [0x0095F534]
    if (c.ebx != R32(c.ecx + 0x4u)) goto loc_00272E6E;  // 00272E2A jnz 0x00272E6E
    c.edx = R32(c.ebx + 0x458u);  // 00272E2C mov edx, [ebx+0x458]
    Push(c, 0x1u);  // 00272E32 push 0x01
    c.eax = c.ebx + 0x140u;  // 00272E34 lea eax, [ebx+0x140]
    Push(c, c.eax);  // 00272E3A push eax
    c.eax = R32(0x95F640u);  // 00272E3B mov eax, [0x0095F640]
    Push(c, c.edx);  // 00272E40 push edx
    Push(c, c.eax);  // 00272E41 push eax
    CallAt(c, 0x002914F0, 0x00272E47);  // 00272E42 call 0x002914F0
    c.eax = R32(0x95F638u);  // 00272E47 mov eax, [0x0095F638]
    c.edi = c.eax + 0x14u;  // 00272E4C lea edi, [eax+0x14]
    W32(c.esp + 0x20u, c.eax);  // 00272E4F mov [esp+0x20], eax
    W8(c.edi, uint8_t(0x0u));  // 00272E53 mov byte ptr [edi], 0x00
    W8(c.eax + 0x360u, uint8_t(0x0u));  // 00272E56 mov byte ptr [eax+0x360], 0x00
    c.ecx = c.ecx;  // 00272E5D lea ecx, [ecx]
loc_00272E60:
    c.eax = R32(c.esp + 0x20u);  // 00272E60 mov eax, [esp+0x20]
    CallAt(c, 0x00292C20, 0x00272E69);  // 00272E64 call 0x00292C20
    if (uint32_t(R8(c.edi)) == 0x0u) goto loc_00272E60;  // 00272E6C jz 0x00272E60
loc_00272E6E:
    c.ecx = R32(0x8DDA9Cu);  // 00272E6E mov ecx, [0x008DDA9C]
    Push(c, c.ecx);  // 00272E74 push ecx
    c.eax = c.ebx;  // 00272E75 mov eax, ebx
    CallAt(c, 0x002723C0, 0x00272E7C);  // 00272E77 call 0x002723C0
    c.esp = c.esp + 0x4u;  // 00272E7C add esp, 0x04
    c.eax = c.ebx;  // 00272E7F mov eax, ebx
    c.ecx = c.esi;  // 00272E81 mov ecx, esi
    CallAt(c, 0x002BCF90, 0x00272E88);  // 00272E83 call 0x002BCF90
    c.edi = Pop(c);  // 00272E88 pop edi
    c.esi = Pop(c);  // 00272E89 pop esi
    c.esp = c.ebp;  // 00272E8A mov esp, ebp
    c.ebp = Pop(c);  // 00272E8C pop ebp
    return Ret(c);  // 00272E8D ret
}

// Pickup_Weapon (002688C0): (the weapon entity, the player, in: registers) a weapon taken up: random ammunition for a dropped one, clip and stock limits, a free slot or the old weapon dropped in its place, or only its ammunition, the HUD message, notifies and the respawn time
void Pickup_Weapon(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x20u;  // 002688C0 sub esp, 0x20
    c.eax = R32(c.ebx + 0x3B0u);  // 002688C3 mov eax, [ebx+0x3B0]
    c.ecx = R32(0x95F4D8u);  // 002688C9 mov ecx, [0x0095F4D8]
    Push(c, c.ebp);  // 002688CF push ebp
    Push(c, c.esi);  // 002688D0 push esi
    Push(c, c.edi);  // 002688D1 push edi
    c.edi = R32(c.eax + 0x28u);  // 002688D2 mov edi, [eax+0x28]
    c.eax = R32(c.ebx + 0x370u);  // 002688D5 mov eax, [ebx+0x370]
    c.edx = R32(c.ecx + c.edi * 4);  // 002688DB mov edx, [ecx+edi*4]
    c.esi = 0u;  // 002688DE xor esi, esi
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.edi);  // 002688E2 mov [esp+0x18], edi
    W32(c.esp + 0x14u, c.edx);  // 002688E6 mov [esp+0x14], edx
    if (int32_t(ua) < int32_t(ub)) {  // 002688EA jnl 0x002688F5
        W32(c.esp + 0xCu, c.esi);  // 002688EC mov [esp+0x0C], esi
        goto loc_002689C5;  // 002688F0 jmp 0x002689C5
    }
    if (ua != ub) goto loc_0026899B;  // 002688F5 jnz 0x0026899B
    c.eax = R32(c.edx + 0x720u);  // 002688FB mov eax, [edx+0x720]
    c.ebp = R32(c.edx + 0x71Cu);  // 00268901 mov ebp, [edx+0x71C]
    c.esi = c.eax;  // 00268907 mov esi, eax
    ua = c.esi; ub = c.ebp;
    if (int32_t(c.esi) < int32_t(c.ebp)) c.esi = c.ebp;  // 0026890B cmovl esi, ebp
    if (int32_t(ua) < int32_t(ub)) c.ebp = c.eax;  // 0026890E cmovl ebp, eax
    ua = c.esi; ub = 0u;
    if (ua == 0) {  // 00268913 jnz 0x0026896B
        if (c.ebp != 0) goto loc_00268971;  // 00268917 jnz 0x00268971
        c.ecx = R32(c.edx + 0x5A0u);  // 00268919 mov ecx, [edx+0x5A0]
        c.esi = R32(c.ecx * 4 + 0x935338u);  // 0026891F mov esi, [ecx*4+0x935338]
        CallAt(c, 0x001EFCC0, 0x0026892B);  // 00268926 call 0x001EFCC0
        c.ecx = R32(0x95F4D8u);  // 0026892B mov ecx, [0x0095F4D8]
        c.esi = c.esi - 1u;  // 00268931 dec esi
        c.xmm[1].f[0] = float(int32_t(c.eax));  // 00268932 cvtsi2ss xmm1, eax
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EBE0u));  // 00268936 mulss xmm1, [0x0083EBE0]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x83EB20u));  // 0026893E addss xmm1, [0x0083EB20]
        c.xmm[0].f[0] = float(int32_t(c.esi));  // 00268946 cvtsi2ss xmm0, esi
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0026894A mulss xmm1, xmm0
        LoadSS(c, 0, R32(0x83EB24u));  // 0026894E movss xmm0, dword ptr [0x0083EB24]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00268956 mulss xmm1, xmm0
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0026895A addss xmm1, xmm0
        c.edx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 0026895E cvttss2si edx, xmm1
        c.edx = c.edx + 1u;  // 00268962 inc edx
        W32(c.ebx + 0x370u, c.edx);  // 00268963 mov [ebx+0x370], edx
        goto loc_0026899B;  // 00268969 jmp 0x0026899B
    }
    if (int32_t(ua) < 0) goto loc_00268991;  // 0026896B jl 0x00268991
    if (c.esi == c.ebp) goto loc_00268985;  // 0026896F jz 0x00268985
loc_00268971:
    CallAt(c, 0x001EFCC0, 0x00268976);  // 00268971 call 0x001EFCC0
    c.esi = c.esi - c.ebp;  // 00268976 sub esi, ebp
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00268978 cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.esi; if (!d) x86_trap(c, 0x268979, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x268979, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x268979, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 00268979 idiv esi
    c.ecx = R32(0x95F4D8u);  // 0026897B mov ecx, [0x0095F4D8]
    c.edx = c.edx + c.ebp;  // 00268981 add edx, ebp
    goto loc_00268987;  // 00268983 jmp 0x00268987
loc_00268985:
    c.edx = c.ebp;  // 00268985 mov edx, ebp
loc_00268987:
    ua = c.edx;
    W32(c.ebx + 0x370u, c.edx);  // 00268989 mov [ebx+0x370], edx
    if (int32_t(ua) > 0) goto loc_0026899B;  // 0026898F jnle 0x0026899B
loc_00268991:
    W32(c.ebx + 0x370u, 0x0u);  // 00268991 mov dword ptr [ebx+0x370], 0x00
loc_0026899B:
    c.eax = R32(c.ecx + c.edi * 4);  // 0026899B mov eax, [ecx+edi*4]
    c.edx = R32(c.eax + 0x598u);  // 0026899E mov edx, [eax+0x598]
    c.eax = R32(c.edx * 4 + 0x929818u);  // 002689A4 mov eax, [edx*4+0x929818]
    if (int32_t(R32(c.ebx + 0x370u)) > int32_t(c.eax)) {  // 002689B1 jle 0x002689B9
        W32(c.ebx + 0x370u, c.eax);  // 002689B3 mov [ebx+0x370], eax
    }
    c.eax = R32(c.ebx + 0x370u);  // 002689B9 mov eax, [ebx+0x370]
    W32(c.esp + 0xCu, c.eax);  // 002689BF mov [esp+0x0C], eax
    c.esi = 0u;  // 002689C3 xor esi, esi
loc_002689C5:
    c.edx = R32(c.ebx + 0x3BCu);  // 002689C5 mov edx, [ebx+0x3BC]
    ua = c.edx; ub = c.esi;
    if (int32_t(ua) < int32_t(ub)) {  // 002689CD jnl 0x002689D5
        W32(c.esp + 0x10u, c.esi);  // 002689CF mov [esp+0x10], esi
        goto loc_00268A49;  // 002689D3 jmp 0x00268A49
    }
    if (ua != ub) goto loc_00268A21;  // 002689D5 jnz 0x00268A21
    if (int32_t(c.eax) < int32_t(c.esi)) {  // 002689D9 jnl 0x002689E3
        W32(c.ebx + 0x3BCu, c.esi);  // 002689DB mov [ebx+0x3BC], esi
        goto loc_00268A21;  // 002689E1 jmp 0x00268A21
    }
    c.eax = R32(c.ecx + c.edi * 4);  // 002689E3 mov eax, [ecx+edi*4]
    c.edx = R32(c.eax + 0x5A0u);  // 002689E6 mov edx, [eax+0x5A0]
    c.eax = R32(c.edx * 4 + 0x935338u);  // 002689EC mov eax, [edx*4+0x935338]
    c.edx = R32(c.ebx + 0x370u);  // 002689F3 mov edx, [ebx+0x370]
    ua = c.eax; ub = c.edx;
    W32(c.ebx + 0x3BCu, c.eax);  // 002689FB mov [ebx+0x3BC], eax
    if (int32_t(ua) > int32_t(ub)) {  // 00268A01 jle 0x00268A09
        W32(c.ebx + 0x3BCu, c.edx);  // 00268A03 mov [ebx+0x3BC], edx
    }
    c.edx = R32(c.ebx + 0x370u);  // 00268A09 mov edx, [ebx+0x370]
    c.eax = R32(c.ebx + 0x3BCu);  // 00268A0F mov eax, [ebx+0x3BC]
    c.edx = c.edx - c.eax;  // 00268A15 sub edx, eax
    W32(c.ebx + 0x370u, c.edx);  // 00268A17 mov [ebx+0x370], edx
    W32(c.esp + 0xCu, c.edx);  // 00268A1D mov [esp+0x0C], edx
loc_00268A21:
    c.eax = R32(c.ecx + c.edi * 4);  // 00268A21 mov eax, [ecx+edi*4]
    c.ecx = R32(c.eax + 0x5A0u);  // 00268A24 mov ecx, [eax+0x5A0]
    c.eax = R32(c.ecx * 4 + 0x935338u);  // 00268A2A mov eax, [ecx*4+0x935338]
    if (int32_t(R32(c.ebx + 0x3BCu)) > int32_t(c.eax)) {  // 00268A37 jle 0x00268A3F
        W32(c.ebx + 0x3BCu, c.eax);  // 00268A39 mov [ebx+0x3BC], eax
    }
    c.edx = R32(c.ebx + 0x3BCu);  // 00268A3F mov edx, [ebx+0x3BC]
    W32(c.esp + 0x10u, c.edx);  // 00268A45 mov [esp+0x10], edx
loc_00268A49:
    c.esi = R32(c.esp + 0x30u);  // 00268A49 mov esi, [esp+0x30]
    c.ebp = R32(c.esi + 0x23Cu);  // 00268A4D mov ebp, [esi+0x23C]
    c.ecx = c.edi;  // 00268A53 mov ecx, edi
    c.ecx = c.ecx & 0x1Fu;  // 00268A55 and ecx, 0x1F
    c.eax = 0x1u;  // 00268A58 mov eax, 0x01
    c.eax = c.eax << (c.ecx & 31);  // 00268A5D shl eax, cl
    c.ecx = c.edi;  // 00268A5F mov ecx, edi
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 00268A61 sar ecx, 0x05
    c.eax = c.eax & R32(c.ebp + c.ecx * 4 + 0x3F0u);  // 00268A64 and eax, [ebp+ecx*4+0x3F0]
    ua = 0u; ub = c.eax;
    c.eax = 0u - c.eax;  // 00268A6B neg eax
    c.eax = (ua < ub) ? 0xFFFFFFFFu : 0u;  // 00268A6D sbb eax, eax
    ua = 0u; ub = c.eax;
    c.eax = 0u - c.eax;  // 00268A6F neg eax
    W32(c.esp + 0x1Cu, c.eax);  // 00268A71 mov [esp+0x1C], eax
    if (ua != ub) goto loc_00268CBC;  // 00268A75 jnz 0x00268CBC
    c.eax = R32(c.ebp + 0x80u);  // 00268A7B mov eax, [ebp+0x80]
    if (c.eax == 0) goto loc_00268B09;  // 00268A83 jz 0x00268B09
    c.edx = c.ebp;  // 00268A89 mov edx, ebp
    c.eax = R32(c.edx + 0x80u);  // 00268A8B mov eax, [edx+0x80]
    c.ecx = c.eax;  // 00268A91 mov ecx, eax
    c.ecx = c.ecx & 0x1Fu;  // 00268A93 and ecx, 0x1F
    c.edi = 0x1u;  // 00268A96 mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 00268A9B shl edi, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00268A9D sar eax, 0x05
    if ((R32(c.edx + c.eax * 4 + 0x3F0u) & c.edi) == 0) goto loc_00268D8D;  // 00268AA7 jz 0x00268D8D
    c.esi = c.ebp;  // 00268AAD mov esi, ebp
    c.edx = R32(c.esi + 0x80u);  // 00268AAF mov edx, [esi+0x80]
    Push(c, 0x1u);  // 00268AB5 push 0x01
    Push(c, c.edx);  // 00268AB7 push edx
    c.edi = c.esi;  // 00268AB8 mov edi, esi
    CallAt(c, 0x002B5400, 0x00268ABF);  // 00268ABA call 0x002B5400
    c.esp = c.esp + 0x8u;  // 00268ABF add esp, 0x08
    if (c.eax != 0) goto loc_00268B01;  // 00268AC4 jnz 0x00268B01
    c.eax = R32(c.esp + 0x30u);  // 00268AC6 mov eax, [esp+0x30]
    c.esi = R32(c.eax + 0x23Cu);  // 00268ACA mov esi, [eax+0x23C]
    c.ecx = R32(c.esi + 0x80u);  // 00268AD0 mov ecx, [esi+0x80]
    c.edx = R32(0x95F4D8u);  // 00268AD6 mov edx, [0x0095F4D8]
    c.eax = R32(c.edx + c.ecx * 4);  // 00268ADC mov eax, [edx+ecx*4]
    c.eax = R32(c.eax + 0x9Cu);  // 00268ADF mov eax, [eax+0x9C]
    CallAt(c, 0x002B52B0, 0x00268AEA);  // 00268AE5 call 0x002B52B0
    if (c.eax != 0) goto loc_00268B01;  // 00268AEC jnz 0x00268B01
    c.ecx = R32(c.esp + 0x18u);  // 00268AEE mov ecx, [esp+0x18]
    c.edx = c.ebp;  // 00268AF2 mov edx, ebp
    CallAt(c, 0x002B5390, 0x00268AF9);  // 00268AF4 call 0x002B5390
    if (c.eax == 0) goto loc_00268D8D;  // 00268AFB jz 0x00268D8D
loc_00268B01:
    c.edi = R32(c.esp + 0x18u);  // 00268B01 mov edi, [esp+0x18]
    c.esi = R32(c.esp + 0x30u);  // 00268B05 mov esi, [esp+0x30]
loc_00268B09:
    c.ecx = c.edi;  // 00268B09 mov ecx, edi
    c.edx = c.ebp;  // 00268B0B mov edx, ebp
    CallAt(c, 0x002B5390, 0x00268B12);  // 00268B0D call 0x002B5390
    if (c.eax != 0) goto loc_00268C60;  // 00268B14 jnz 0x00268C60
    c.esi = R32(c.esi + 0x23Cu);  // 00268B1A mov esi, [esi+0x23C]
    c.ecx = R32(c.esi + 0x80u);  // 00268B20 mov ecx, [esi+0x80]
    c.edx = R32(0x95F4D8u);  // 00268B26 mov edx, [0x0095F4D8]
    c.eax = R32(c.edx + c.ecx * 4);  // 00268B2C mov eax, [edx+ecx*4]
    c.eax = R32(c.eax + 0x9Cu);  // 00268B2F mov eax, [eax+0x9C]
    c.ecx = c.edi;  // 00268B35 mov ecx, edi
    CallAt(c, 0x002B52B0, 0x00268B3C);  // 00268B37 call 0x002B52B0
    if (c.eax != 0) goto loc_00268C5C;  // 00268B3E jnz 0x00268C5C
    c.ecx = R32(c.esp + 0x14u);  // 00268B44 mov ecx, [esp+0x14]
    c.eax = R32(c.ecx + 0x9Cu);  // 00268B48 mov eax, [ecx+0x9C]
    c.ecx = R32(c.ebp + 0x80u);  // 00268B4E mov ecx, [ebp+0x80]
    c.edx = R32(0x95F4D8u);  // 00268B54 mov edx, [0x0095F4D8]
    c.esi = R32(c.edx + c.ecx * 4);  // 00268B5A mov esi, [edx+ecx*4]
    if (c.eax == R32(c.esi + 0x9Cu)) goto loc_00268BFC;  // 00268B63 jz 0x00268BFC
    if (c.eax == 0x3u) goto loc_00268BF4;  // 00268B6C jz 0x00268BF4
    if (c.eax == 0x4u) goto loc_00268BF4;  // 00268B75 jz 0x00268BF4
    c.edi = R32(c.edx + c.edi * 4);  // 00268B77 mov edi, [edx+edi*4]
    c.edx = R32(c.edi + 0x598u);  // 00268B7A mov edx, [edi+0x598]
    c.eax = R32(c.ebp + c.edx * 4 + 0x110u);  // 00268B80 mov eax, [ebp+edx*4+0x110]
    W32(c.esp + 0x1Cu, c.eax);  // 00268B87 mov [esp+0x1C], eax
    c.esi = 0x1u;  // 00268B8B mov esi, 0x01
    c.eax = c.ebp + 0x3F9u;  // 00268B90 lea eax, [ebp+0x3F9]
loc_00268B96:
    c.edx = R32(c.esp + 0x1Cu);  // 00268B96 mov edx, [esp+0x1C]
    ua = c.edx;
    c.ecx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax)))));  // 00268B9C movsx ecx, byte ptr [eax]
    if (ua == 0) {  // 00268B9F jnz 0x00268BB1
        c.edx = R32(c.edi + 0x5A0u);  // 00268BA1 mov edx, [edi+0x5A0]
        if (R32(c.ebp + c.edx * 4 + 0x280u) == 0x0u) goto loc_00268BBA;  // 00268BAF jz 0x00268BBA
    }
    c.esi = c.esi + 1u;  // 00268BB1 inc esi
    c.eax = c.eax + 1u;  // 00268BB2 inc eax
    if (int32_t(c.esi) <= int32_t(0x2u)) goto loc_00268B96;  // 00268BB6 jle 0x00268B96
    goto loc_00268BCE;  // 00268BB8 jmp 0x00268BCE
loc_00268BBA:
    c.edi = R32(c.esp + 0x30u);  // 00268BBA mov edi, [esp+0x30]
    Push(c, 0x0u);  // 00268BBE push 0x00
    Push(c, c.ecx);  // 00268BC0 push ecx
    CallAt(c, 0x00268350, 0x00268BC6);  // 00268BC1 call 0x00268350
    c.esp = c.esp + 0x8u;  // 00268BC6 add esp, 0x08
    if (int32_t(c.esi) <= int32_t(0x2u)) goto loc_00268C0B;  // 00268BCC jle 0x00268C0B
loc_00268BCE:
    c.eax = R32(c.esp + 0x30u);  // 00268BCE mov eax, [esp+0x30]
    c.esi = R32(c.eax + 0x224u);  // 00268BD2 mov esi, [eax+0x224]
    Push(c, 0x83B738u);  // 00268BD8 push 0x83B738
    CallAt(c, 0x002A93D0, 0x00268BE2);  // 00268BDD call 0x002A93D0
    Push(c, c.esi);  // 00268BE2 push esi
    CallAt(c, 0x002BFFD0, 0x00268BE8);  // 00268BE3 call 0x002BFFD0
    c.esp = c.esp + 0x8u;  // 00268BE8 add esp, 0x08
    c.edi = Pop(c);  // 00268BEB pop edi
    c.esi = Pop(c);  // 00268BEC pop esi
    c.eax = 0u;  // 00268BED xor eax, eax
    c.ebp = Pop(c);  // 00268BEF pop ebp
    c.esp = c.esp + 0x20u;  // 00268BF0 add esp, 0x20
    return Ret(c);  // 00268BF3 ret
loc_00268BF4:
    c.ecx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + c.ebp * 1 + 0x3F8u)))));  // 00268BF4 movsx ecx, byte ptr [eax+ebp*1+0x3F8]
loc_00268BFC:
    c.edi = R32(c.esp + 0x30u);  // 00268BFC mov edi, [esp+0x30]
    Push(c, 0x0u);  // 00268C00 push 0x00
    Push(c, c.ecx);  // 00268C02 push ecx
    CallAt(c, 0x00268350, 0x00268C08);  // 00268C03 call 0x00268350
    c.esp = c.esp + 0x8u;  // 00268C08 add esp, 0x08
loc_00268C0B:
    if (c.eax == 0) goto loc_00268D8D;  // 00268C0D jz 0x00268D8D
    LoadSS(c, 0, R32(c.ebx + 0x140u));  // 00268C13 movss xmm0, dword ptr [ebx+0x140]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00268C1B movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x144u));  // 00268C21 movss xmm0, dword ptr [ebx+0x144]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00268C29 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x148u));  // 00268C2F movss xmm0, dword ptr [ebx+0x148]
    c.ecx = c.esp + 0x20u;  // 00268C37 lea ecx, [esp+0x20]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00268C3B movss [esp+0x28], xmm0
    CallAt(c, 0x002B7730, 0x00268C46);  // 00268C41 call 0x002B7730
    c.ecx = c.ebx + 0x150u;  // 00268C46 lea ecx, [ebx+0x150]
    CallAt(c, 0x002B7640, 0x00268C51);  // 00268C4C call 0x002B7640
    c.edi = c.eax;  // 00268C51 mov edi, eax
    CallAt(c, 0x002D7FE0, 0x00268C58);  // 00268C53 call 0x002D7FE0
    c.edi = R32(c.esp + 0x18u);  // 00268C58 mov edi, [esp+0x18]
loc_00268C5C:
    c.esi = R32(c.esp + 0x30u);  // 00268C5C mov esi, [esp+0x30]
loc_00268C60:
    c.esi = R32(c.esi + 0x23Cu);  // 00268C60 mov esi, [esi+0x23C]
    c.eax = c.edi;  // 00268C66 mov eax, edi
    CallAt(c, 0x002B5690, 0x00268C6D);  // 00268C68 call 0x002B5690
    c.eax = R32(c.esp + 0x38u);  // 00268C6D mov eax, [esp+0x38]
    ua = c.eax;
    c.ebp = R32(c.esp + 0x30u);  // 00268C73 mov ebp, [esp+0x30]
    if (ua != 0) goto loc_00268C98;  // 00268C77 jnz 0x00268C98
    c.edx = R32(0x95F534u);  // 00268C79 mov edx, [0x0095F534]
    if (c.ebp != R32(c.edx + 0x4u)) goto loc_00268C98;  // 00268C82 jnz 0x00268C98
    c.eax = R32(c.esp + 0x14u);  // 00268C84 mov eax, [esp+0x14]
    if (R32(c.eax + 0x98u) == 0x5u) goto loc_00268C98;  // 00268C8F jz 0x00268C98
    c.esi = c.edi;  // 00268C91 mov esi, edi
    CallAt(c, 0x002CDE20, 0x00268C98);  // 00268C93 call 0x002CDE20
loc_00268C98:
    c.edx = R32(c.esp + 0x14u);  // 00268C98 mov edx, [esp+0x14]
    if (R32(c.edx + 0x98u) != 0x5u) goto loc_00268D96;  // 00268CA3 jnz 0x00268D96
    c.ecx = R32(c.esp + 0xCu);  // 00268CA9 mov ecx, [esp+0x0C]
    c.eax = R32(c.esp + 0x10u);  // 00268CAD mov eax, [esp+0x10]
    c.ecx = c.ecx + c.eax;  // 00268CB1 add ecx, eax
    W32(c.esp + 0xCu, c.ecx);  // 00268CB3 mov [esp+0x0C], ecx
    goto loc_00268DE8;  // 00268CB7 jmp 0x00268DE8
loc_00268CBC:
    c.eax = R32(c.esp + 0xCu);  // 00268CBC mov eax, [esp+0x0C]
    c.edx = R32(c.esp + 0x10u);  // 00268CC0 mov edx, [esp+0x10]
    c.ecx = R32(c.esp + 0x34u);  // 00268CC4 mov ecx, [esp+0x34]
    c.eax = c.eax + c.edx;  // 00268CC8 add eax, edx
    Push(c, 0x0u);  // 00268CCA push 0x00
    Push(c, c.eax);  // 00268CCC push eax
    W32(c.esp + 0x14u, c.eax);  // 00268CCD mov [esp+0x14], eax
    Push(c, c.edi);  // 00268CD1 push edi
    c.eax = c.esi;  // 00268CD2 mov eax, esi
    W32(c.ecx, 0x96u);  // 00268CD4 mov dword ptr [ecx], 0x96
    CallAt(c, 0x0024E7A0, 0x00268CDF);  // 00268CDA call 0x0024E7A0
    c.ebp = c.eax;  // 00268CDF mov ebp, eax
    c.esp = c.esp + 0xCu;  // 00268CE1 add esp, 0x0C
    if (c.ebp == 0) goto loc_00268D2B;  // 00268CE6 jz 0x00268D2B
    c.edx = R32(0x95F4D8u);  // 00268CE8 mov edx, [0x0095F4D8]
    c.eax = R32(c.edx + c.edi * 4);  // 00268CEE mov eax, [edx+edi*4]
    c.ecx = R32(c.eax + 0x6ECu);  // 00268CF1 mov ecx, [eax+0x6EC]
    ua = c.ecx;
    c.esi = R32(c.esi + 0x224u);  // 00268CF9 mov esi, [esi+0x224]
    if (ua != 0) {  // 00268CFF jz 0x00268D10
        c.ecx = R32(c.esp + 0x14u);  // 00268D01 mov ecx, [esp+0x14]
        c.edx = R32(c.ecx + 0xCu);  // 00268D05 mov edx, [ecx+0x0C]
        Push(c, c.edx);  // 00268D08 push edx
        Push(c, 0x83B77Cu);  // 00268D09 push 0x83B77C
        goto loc_00268D1D;  // 00268D0E jmp 0x00268D1D
    }
    c.eax = R32(c.esp + 0x14u);  // 00268D10 mov eax, [esp+0x14]
    c.ecx = R32(c.eax + 0xCu);  // 00268D14 mov ecx, [eax+0x0C]
    Push(c, c.ecx);  // 00268D17 push ecx
    Push(c, 0x83B760u);  // 00268D18 push 0x83B760
loc_00268D1D:
    CallAt(c, 0x002A93D0, 0x00268D22);  // 00268D1D call 0x002A93D0
    Push(c, c.esi);  // 00268D22 push esi
    CallAt(c, 0x002BFFD0, 0x00268D28);  // 00268D23 call 0x002BFFD0
    c.esp = c.esp + 0xCu;  // 00268D28 add esp, 0x0C
loc_00268D2B:
    if (c.ebp == R32(c.esp + 0xCu)) goto loc_00268E05;  // 00268D2F jz 0x00268E05
    c.edx = R32(c.ebx + 0x370u);  // 00268D35 mov edx, [ebx+0x370]
    c.edx = c.edx - c.ebp;  // 00268D3B sub edx, ebp
    c.eax = c.edx;  // 00268D3D mov eax, edx
    ua = c.eax;
    W32(c.ebx + 0x370u, c.edx);  // 00268D41 mov [ebx+0x370], edx
    if (int32_t(ua) > 0) goto loc_00268D6C;  // 00268D47 jnle 0x00268D6C
    c.edx = R32(c.ebx + 0x3BCu);  // 00268D49 mov edx, [ebx+0x3BC]
    c.edx = c.edx + c.eax;  // 00268D4F add edx, eax
    c.eax = c.eax | 0xFFFFFFFFu;  // 00268D51 or eax, 0xFFFFFFFF
    c.ecx = c.edx;  // 00268D54 mov ecx, edx
    ua = c.ecx;
    W32(c.ebx + 0x3BCu, c.edx);  // 00268D58 mov [ebx+0x3BC], edx
    W32(c.ebx + 0x370u, c.eax);  // 00268D5E mov [ebx+0x370], eax
    if (int32_t(ua) > 0) goto loc_00268D6C;  // 00268D64 jnle 0x00268D6C
    W32(c.ebx + 0x3BCu, c.eax);  // 00268D66 mov [ebx+0x3BC], eax
loc_00268D6C:
    c.eax = R32(c.ebx + 0x370u);  // 00268D6C mov eax, [ebx+0x370]
    if (int32_t(c.eax) <= 0) {  // 00268D74 jnle 0x00268D84
        c.eax = R32(c.ebx + 0x3BCu);  // 00268D76 mov eax, [ebx+0x3BC]
        if (int32_t(c.eax) <= 0) goto loc_00268E05;  // 00268D7E jle 0x00268E05
    }
    c.eax = R32(0x950D7Cu);  // 00268D84 mov eax, [0x00950D7C]
    if (c.eax == 0) goto loc_00268E05;  // 00268D8B jz 0x00268E05
loc_00268D8D:
    c.edi = Pop(c);  // 00268D8D pop edi
    c.esi = Pop(c);  // 00268D8E pop esi
    c.eax = 0u;  // 00268D8F xor eax, eax
    c.ebp = Pop(c);  // 00268D91 pop ebp
    c.esp = c.esp + 0x20u;  // 00268D92 add esp, 0x20
    return Ret(c);  // 00268D95 ret
loc_00268D96:
    c.eax = R32(c.esp + 0x10u);  // 00268D96 mov eax, [esp+0x10]
    if (int32_t(c.eax) < 0) goto loc_00268DE8;  // 00268D9C jl 0x00268DE8
    c.eax = R32(0x95F4D8u);  // 00268D9E mov eax, [0x0095F4D8]
    c.ecx = R32(c.eax + c.edi * 4);  // 00268DA3 mov ecx, [eax+edi*4]
    c.edx = R32(c.ecx + 0x5A0u);  // 00268DA6 mov edx, [ecx+0x5A0]
    c.ecx = R32(c.esp + 0x10u);  // 00268DAC mov ecx, [esp+0x10]
    if (int32_t(c.ecx) > int32_t(R32(c.edx * 4 + 0x935338u))) {  // 00268DB7 jle 0x00268DDB
        c.eax = R32(c.eax + c.edi * 4);  // 00268DB9 mov eax, [eax+edi*4]
        c.eax = R32(c.eax + 0x5A0u);  // 00268DBC mov eax, [eax+0x5A0]
        c.eax = R32(c.eax * 4 + 0x935338u);  // 00268DC2 mov eax, [eax*4+0x935338]
        c.esi = R32(c.esp + 0xCu);  // 00268DC9 mov esi, [esp+0x0C]
        c.ecx = c.ecx - c.eax;  // 00268DCD sub ecx, eax
        c.esi = c.esi + c.ecx;  // 00268DCF add esi, ecx
        W32(c.esp + 0xCu, c.esi);  // 00268DD1 mov [esp+0x0C], esi
        W32(c.esp + 0x10u, c.eax);  // 00268DD5 mov [esp+0x10], eax
        c.ecx = c.eax;  // 00268DD9 mov ecx, eax
    }
    c.eax = R32(c.ebp + 0x23Cu);  // 00268DDB mov eax, [ebp+0x23C]
    W32(c.eax + c.edx * 4 + 0x280u, c.ecx);  // 00268DE1 mov [eax+edx*4+0x280], ecx
loc_00268DE8:
    c.edx = R32(c.esp + 0x10u);  // 00268DE8 mov edx, [esp+0x10]
    c.ecx = 0u;  // 00268DEC xor ecx, ecx
    ua = c.edx; ub = 0xFFFFFFFFu;
    c.edx = R32(c.esp + 0xCu);  // 00268DF1 mov edx, [esp+0x0C]
    SetLow8(c.ecx, (ua == ub) ? 1u : 0u);  // 00268DF5 setz cl
    c.eax = c.ebp;  // 00268DF8 mov eax, ebp
    Push(c, c.ecx);  // 00268DFA push ecx
    Push(c, c.edx);  // 00268DFB push edx
    Push(c, c.edi);  // 00268DFC push edi
    CallAt(c, 0x0024E7A0, 0x00268E02);  // 00268DFD call 0x0024E7A0
    c.esp = c.esp + 0xCu;  // 00268E02 add esp, 0x0C
loc_00268E05:
    c.eax = R32(0x97A818u);  // 00268E05 mov eax, [0x0097A818]
    Push(c, c.eax);  // 00268E0A push eax
    c.esi = c.ebx;  // 00268E0B mov esi, ebx
    CallAt(c, 0x002B75C0, 0x00268E12);  // 00268E0D call 0x002B75C0
    c.esi = R32(c.esp + 0x30u);  // 00268E12 mov esi, [esp+0x30]
    c.eax = R32(c.esi + 0x23Cu);  // 00268E16 mov eax, [esi+0x23C]
    c.edi = 0u;  // 00268E1C xor edi, edi
    if (c.eax != c.edi) {  // 00268E20 jz 0x00268E2E
        c.ecx = R32(0x97A758u);  // 00268E22 mov ecx, [0x0097A758]
        Push(c, c.ecx);  // 00268E28 push ecx
        CallAt(c, 0x002B75C0, 0x00268E2E);  // 00268E29 call 0x002B75C0
    }
    if ((uint32_t(R8(c.ebx + 0x2A0u)) & 0x8u) == 0) {  // 00268E35 jnz 0x00268E43
        c.edi = Pop(c);  // 00268E37 pop edi
        c.esi = Pop(c);  // 00268E38 pop esi
        c.eax = 0xFFFFFFFFu;  // 00268E39 mov eax, 0xFFFFFFFF
        c.ebp = Pop(c);  // 00268E3E pop ebp
        c.esp = c.esp + 0x20u;  // 00268E3F add esp, 0x20
        return Ret(c);  // 00268E42 ret
    }
    W32(c.ebx + 0x370u, c.edi);  // 00268E43 mov [ebx+0x370], edi
    W32(c.ebx + 0x3BCu, c.edi);  // 00268E49 mov [ebx+0x3BC], edi
    c.eax = R32(0x950914u);  // 00268E4F mov eax, [0x00950914]
    c.edi = Pop(c);  // 00268E54 pop edi
    c.esi = Pop(c);  // 00268E55 pop esi
    c.ebp = Pop(c);  // 00268E56 pop ebp
    c.esp = c.esp + 0x20u;  // 00268E57 add esp, 0x20
    return Ret(c);  // 00268E5A ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00272800) { decomp::ClientSpawn(ctx); }
DECOMP_FUNC(002688C0) { decomp::Pickup_Weapon(ctx); }
