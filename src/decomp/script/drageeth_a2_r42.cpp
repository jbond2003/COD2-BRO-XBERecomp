// script / DRAGEETH mission section, agent 2 round 42: drageeth level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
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

// BroLvl_drageeth_ScrWait_NotifyName_GetAIAll_death (00795150): calls ScrWait_NotifyName ("death"), the script interface's GScr_GetAIAll, DynArray_Resize, ScrCall_ScrEnt_GetTargetname, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, Scr_StartThread_ent_b_u_ORAN, DynArray_Resize, ScrCall_ScrEnt_GetGroupname, DynArray_Resize, ScrCall_ScrEnt_GetGroupname, DynArray_Resize, the script interface's GScr_IsAlive, BroLvl_prologue_DynArray_At_Resize, Scr_StartThread_ent_b_u_ORAN, Scr_Free, Scr_HashName ("all_are_dead") (2 times), the script interface's Scr_QueueNotify (notify hash 0xFFFFFFFF); sets to 1 the bytes +0x58, +0x64, +0x4C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_drageeth_ScrWait_NotifyName_GetAIAll_death(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00795150 push 0xFFFFFFFF
    Push(c, 0x36A2A6u);  // 00795152 push 0x36A2A6
    c.eax = R32(c.fs_base);  // 00795157 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079515D push eax
    W32(c.fs_base, c.esp);  // 0079515E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 00795165 sub esp, 0x34
    Push(c, c.ebx);  // 00795168 push ebx
    Push(c, c.ebp);  // 00795169 push ebp
    Push(c, c.esi);  // 0079516A push esi
    c.ebp = 0u;  // 0079516B xor ebp, ebp
    Push(c, c.edi);  // 0079516D push edi
    W32(c.esp + 0x10u, c.ebp);  // 0079516E mov [esp+0x10], ebp
    Push(c, 0x831F60u);  // 00795172 push 0x831F60
    Push(c, c.ecx);  // 00795177 push ecx
    c.ecx = R32(c.esp + 0x60u);  // 00795178 mov ecx, [esp+0x60]
    c.eax = c.esp;  // 0079517C mov eax, esp
    c.esi = 0x1u;  // 0079517E mov esi, 0x01
    W32(c.esp + 0x54u, c.esi);  // 00795183 mov [esp+0x54], esi
    W32(c.esp + 0x2Cu, c.esp);  // 00795187 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 0079518B mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00795192);  // 0079518D call 0x0011E750
    c.eax = R32(0x9220D8u);  // 00795192 mov eax, [0x009220D8]
    c.ecx = R32(c.eax + 0x84Cu);  // 00795197 mov ecx, [eax+0x84C]
    c.edx = R32(c.esp + 0x64u);  // 0079519D mov edx, [esp+0x64]
    c.esp = c.esp + 0x8u;  // 007951A1 add esp, 0x08
    c.ecx = c.ecx - 1u;  // 007951A4 dec ecx
    W32(c.eax + 0x84Cu, c.ecx);  // 007951A5 mov [eax+0x84C], ecx
    if (c.edx == R32(0x922EC0u)) {  // 007951B1 jnz 0x007951B7
        W32(c.esp + 0x5Cu, c.ebp);  // 007951B3 mov [esp+0x5C], ebp
    }
    c.eax = R32(0x9220D8u);  // 007951B7 mov eax, [0x009220D8]
    c.ecx = R32(c.eax + 0x84Cu);  // 007951BC mov ecx, [eax+0x84C]
    if (int32_t(c.ecx) > int32_t(R32(c.esp + 0x5Cu))) goto loc_00795540;  // 007951C6 jnle 0x00795540
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x60u)));  // 007951CC mov al, byte ptr [esp+0x60]
    if ((c.eax & 0xFF) == 0) goto loc_007954EB;  // 007951D2 jz 0x007954EB
    W32(c.esp + 0x2Cu, c.ebp);  // 007951D8 mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 007951DC mov [esp+0x30], ebp
    W32(c.esp + 0x34u, c.ebp);  // 007951E0 mov [esp+0x34], ebp
    c.edx = c.esp + 0x2Cu;  // 007951E4 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 007951E8 push edx
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 007951E9 mov byte ptr [esp+0x50], 0x02
    CallAt(c, R32(0x9223D4u), 0x007951F4);  // 007951EE call [0x009223D4]
    c.esp = c.esp + 0x4u;  // 007951F4 add esp, 0x04
    W32(c.esp + 0x38u, c.ebp);  // 007951F7 mov [esp+0x38], ebp
    W32(c.esp + 0x3Cu, c.ebp);  // 007951FB mov [esp+0x3C], ebp
    W32(c.esp + 0x40u, c.ebp);  // 007951FF mov [esp+0x40], ebp
    c.ecx = R32(c.esp + 0x34u);  // 00795203 mov ecx, [esp+0x34]
    c.eax = 0u;  // 00795207 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 0079520B setnle al
    W8(c.esp + 0x4Cu, uint8_t(0x3u));  // 0079520E mov byte ptr [esp+0x4C], 0x03
    if (c.eax == c.ebp) goto loc_007954D5;  // 00795215 jz 0x007954D5
    c.edi = 0u;  // 0079521B xor edi, edi
    c.ecx = c.ecx;  // 0079521D lea ecx, [ecx]
loc_00795220:
    if (R32(c.esp + 0x64u) == c.ebp) goto loc_0079527A;  // 00795224 jz 0x0079527A
    c.eax = c.esi - 0x1u;  // 00795226 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 0079522B jnb 0x00795235
        c.ecx = R32(c.esp + 0x2Cu);  // 0079522D mov ecx, [esp+0x2C]
        c.ecx = c.ecx + c.edi;  // 00795231 add ecx, edi
        goto loc_0079524A;  // 00795233 jmp 0x0079524A
    }
    c.edx = c.esi + 0x3u;  // 00795235 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00795238 push edx
    Push(c, c.esi);  // 00795239 push esi
    c.ecx = c.esp + 0x34u;  // 0079523A lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00795243);  // 0079523E call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 00795243 mov eax, [esp+0x2C]
    c.ecx = c.edi + c.eax * 1;  // 00795247 lea ecx, [edi+eax*1]
loc_0079524A:
    c.edx = c.esp + 0x14u;  // 0079524A lea edx, [esp+0x14]
    Push(c, c.edx);  // 0079524E push edx
    CallAt(c, 0x00119EF0, 0x00795254);  // 0079524F call 0x00119EF0
    c.ebx = R32(c.esp + 0x10u);  // 00795254 mov ebx, [esp+0x10]
    c.ecx = c.esp + 0x64u;  // 00795258 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 0079525C push ecx
    c.ebx = c.ebx | 0x1u;  // 0079525D or ebx, 0x01
    Push(c, c.eax);  // 00795260 push eax
    W8(c.esp + 0x54u, uint8_t(0x4u));  // 00795261 mov byte ptr [esp+0x54], 0x04
    W32(c.esp + 0x18u, c.ebx);  // 00795266 mov [esp+0x18], ebx
    CallAt(c, 0x0011D820, 0x0079526F);  // 0079526A call 0x0011D820
    c.esp = c.esp + 0x8u;  // 0079526F add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0079527A;  // 00795274 jz 0x0079527A
    SetLow8(c.ebx, 0x1u);  // 00795276 mov bl, 0x01
    goto loc_0079527C;  // 00795278 jmp 0x0079527C
loc_0079527A:
    SetLow8(c.ebx, 0u);  // 0079527A xor bl, bl
loc_0079527C:
    ua = uint32_t(R8(c.esp + 0x10u)); ub = 0x1u;
    W32(c.esp + 0x4Cu, 0x3u);  // 00795281 mov dword ptr [esp+0x4C], 0x03
    if ((ua & ub) != 0) {  // 00795289 jz 0x0079529F
        c.eax = R32(c.esp + 0x10u);  // 0079528B mov eax, [esp+0x10]
        c.eax = c.eax & 0xFFFFFFFEu;  // 0079528F and eax, 0xFFFFFFFE
        c.ecx = c.esp + 0x14u;  // 00795292 lea ecx, [esp+0x14]
        W32(c.esp + 0x10u, c.eax);  // 00795296 mov [esp+0x10], eax
        CallAt(c, 0x0011D640, 0x0079529F);  // 0079529A call 0x0011D640
    }
    if ((c.ebx & 0xFF) == 0) goto loc_00795346;  // 007952A1 jz 0x00795346
    c.eax = R32(c.esp + 0x34u);  // 007952A7 mov eax, [esp+0x34]
    c.ebx = c.esi - 0x1u;  // 007952AB lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 007952B0 jnb 0x007952BB
        c.edx = R32(c.esp + 0x2Cu);  // 007952B2 mov edx, [esp+0x2C]
        c.eax = c.edi + c.edx * 1;  // 007952B6 lea eax, [edi+edx*1]
        goto loc_007952D0;  // 007952B9 jmp 0x007952D0
    }
    c.eax = c.esi + 0x3u;  // 007952BB lea eax, [esi+0x03]
    Push(c, c.eax);  // 007952BE push eax
    Push(c, c.esi);  // 007952BF push esi
    c.ecx = c.esp + 0x34u;  // 007952C0 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x007952C9);  // 007952C4 call 0x00015A90
    c.ecx = R32(c.esp + 0x2Cu);  // 007952C9 mov ecx, [esp+0x2C]
    c.eax = c.edi + c.ecx * 1;  // 007952CD lea eax, [edi+ecx*1]
loc_007952D0:
    c.eax = R32(c.eax);  // 007952D0 mov eax, [eax]
    Push(c, c.eax);  // 007952D2 push eax
    CallAt(c, R32(0x922210u), 0x007952D9);  // 007952D3 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 007952D9 add esp, 0x04
    if (c.eax == 0) goto loc_007954B9;  // 007952DE jz 0x007954B9
    ua = c.ebx; ub = R32(c.esp + 0x34u);
    LoadSS(c, 0, R32(0x83EC9Cu));  // 007952E8 movss xmm0, dword ptr [0x0083EC9C]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 007952F0 movss [esp+0x18], xmm0
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 007952F6 mov byte ptr [esp+0x58], 0x01
    if (ua < ub) {  // 007952FB jnb 0x00795306
        c.edx = R32(c.esp + 0x2Cu);  // 007952FD mov edx, [esp+0x2C]
        c.eax = c.edi + c.edx * 1;  // 00795301 lea eax, [edi+edx*1]
        goto loc_0079531B;  // 00795304 jmp 0x0079531B
    }
    c.eax = c.esi + 0x3u;  // 00795306 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00795309 push eax
    Push(c, c.esi);  // 0079530A push esi
    c.ecx = c.esp + 0x34u;  // 0079530B lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00795314);  // 0079530F call 0x00015A90
    c.ecx = R32(c.esp + 0x2Cu);  // 00795314 mov ecx, [esp+0x2C]
    c.eax = c.edi + c.ecx * 1;  // 00795318 lea eax, [edi+ecx*1]
loc_0079531B:
    c.edx = c.esp + 0x18u;  // 0079531B lea edx, [esp+0x18]
    Push(c, c.edx);  // 0079531F push edx
    c.edx = R32(c.eax);  // 00795320 mov edx, [eax]
    c.ecx = c.esp + 0x5Cu;  // 00795322 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 00795326 push ecx
    Push(c, c.ecx);  // 00795327 push ecx
    c.ecx = c.esp;  // 00795328 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0079532A mov [esp+0x34], esp
    Push(c, 0x792AD0u);  // 0079532E push 0x792AD0
    Push(c, c.ebp);  // 00795333 push ebp
    Push(c, c.ebp);  // 00795334 push ebp
    Push(c, c.ebp);  // 00795335 push ebp
    Push(c, c.ebp);  // 00795336 push ebp
    W32(c.ecx, c.edx);  // 00795337 mov [ecx], edx
    CallAt(c, 0x004B0B70, 0x0079533E);  // 00795339 call 0x004B0B70
    c.esp = c.esp + 0x20u;  // 0079533E add esp, 0x20
    goto loc_007954B9;  // 00795341 jmp 0x007954B9
loc_00795346:
    if (R32(c.esp + 0x68u) != c.ebp) goto loc_00795395;  // 0079534A jnz 0x00795395
    c.eax = R32(c.esp + 0x34u);  // 0079534C mov eax, [esp+0x34]
    c.ebp = c.esi - 0x1u;  // 00795350 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 00795355 jnb 0x00795360
        c.eax = R32(c.esp + 0x2Cu);  // 00795357 mov eax, [esp+0x2C]
        c.ecx = c.edi + c.eax * 1;  // 0079535B lea ecx, [edi+eax*1]
        goto loc_00795375;  // 0079535E jmp 0x00795375
    }
    c.ecx = c.esi + 0x3u;  // 00795360 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00795363 push ecx
    Push(c, c.esi);  // 00795364 push esi
    c.ecx = c.esp + 0x34u;  // 00795365 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x0079536E);  // 00795369 call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 0079536E mov edx, [esp+0x2C]
    c.ecx = c.edi + c.edx * 1;  // 00795372 lea ecx, [edi+edx*1]
loc_00795375:
    c.eax = c.esp + 0x20u;  // 00795375 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00795379 push eax
    CallAt(c, 0x0011A030, 0x0079537F);  // 0079537A call 0x0011A030
    c.edx = R32(c.esp + 0x10u);  // 0079537F mov edx, [esp+0x10]
    c.ecx = R32(c.eax);  // 00795383 mov ecx, [eax]
    c.edx = c.edx | 0x2u;  // 00795385 or edx, 0x02
    ua = c.ecx;
    W8(c.esp + 0x4Cu, uint8_t(0x5u));  // 0079538A mov byte ptr [esp+0x4C], 0x05
    W32(c.esp + 0x10u, c.edx);  // 0079538F mov [esp+0x10], edx
    if (ua == 0) goto loc_007953F0;  // 00795393 jz 0x007953F0
loc_00795395:
    c.eax = R32(c.esp + 0x34u);  // 00795395 mov eax, [esp+0x34]
    c.ebp = c.esi - 0x1u;  // 00795399 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 0079539E jnb 0x007953A8
        c.ecx = R32(c.esp + 0x2Cu);  // 007953A0 mov ecx, [esp+0x2C]
        c.ecx = c.ecx + c.edi;  // 007953A4 add ecx, edi
        goto loc_007953BD;  // 007953A6 jmp 0x007953BD
    }
    c.edx = c.esi + 0x3u;  // 007953A8 lea edx, [esi+0x03]
    Push(c, c.edx);  // 007953AB push edx
    Push(c, c.esi);  // 007953AC push esi
    c.ecx = c.esp + 0x34u;  // 007953AD lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x007953B6);  // 007953B1 call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 007953B6 mov eax, [esp+0x2C]
    c.ecx = c.edi + c.eax * 1;  // 007953BA lea ecx, [edi+eax*1]
loc_007953BD:
    c.edx = c.esp + 0x1Cu;  // 007953BD lea edx, [esp+0x1C]
    Push(c, c.edx);  // 007953C1 push edx
    CallAt(c, 0x0011A030, 0x007953C7);  // 007953C2 call 0x0011A030
    c.ebx = R32(c.esp + 0x10u);  // 007953C7 mov ebx, [esp+0x10]
    c.ecx = c.esp + 0x68u;  // 007953CB lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 007953CF push ecx
    c.ebx = c.ebx | 0x4u;  // 007953D0 or ebx, 0x04
    Push(c, c.eax);  // 007953D3 push eax
    W32(c.esp + 0x54u, 0x6u);  // 007953D4 mov dword ptr [esp+0x54], 0x06
    W32(c.esp + 0x18u, c.ebx);  // 007953DC mov [esp+0x18], ebx
    CallAt(c, 0x0011D820, 0x007953E5);  // 007953E0 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 007953E5 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_007953F0;  // 007953EA jz 0x007953F0
    SetLow8(c.ebx, 0x1u);  // 007953EC mov bl, 0x01
    goto loc_007953F2;  // 007953EE jmp 0x007953F2
loc_007953F0:
    SetLow8(c.ebx, 0u);  // 007953F0 xor bl, bl
loc_007953F2:
    ua = uint32_t(R8(c.esp + 0x10u)); ub = 0x4u;
    W32(c.esp + 0x4Cu, 0x5u);  // 007953F7 mov dword ptr [esp+0x4C], 0x05
    if ((ua & ub) != 0) {  // 007953FF jz 0x00795415
        c.eax = R32(c.esp + 0x10u);  // 00795401 mov eax, [esp+0x10]
        c.eax = c.eax & 0xFFFFFFFBu;  // 00795405 and eax, 0xFFFFFFFB
        c.ecx = c.esp + 0x1Cu;  // 00795408 lea ecx, [esp+0x1C]
        W32(c.esp + 0x10u, c.eax);  // 0079540C mov [esp+0x10], eax
        CallAt(c, 0x0011D640, 0x00795415);  // 00795410 call 0x0011D640
    }
    ua = uint32_t(R8(c.esp + 0x10u)); ub = 0x2u;
    W32(c.esp + 0x4Cu, 0x3u);  // 0079541A mov dword ptr [esp+0x4C], 0x03
    if ((ua & ub) != 0) {  // 00795422 jz 0x00795438
        c.eax = R32(c.esp + 0x10u);  // 00795424 mov eax, [esp+0x10]
        c.eax = c.eax & 0xFFFFFFFDu;  // 00795428 and eax, 0xFFFFFFFD
        c.ecx = c.esp + 0x20u;  // 0079542B lea ecx, [esp+0x20]
        W32(c.esp + 0x10u, c.eax);  // 0079542F mov [esp+0x10], eax
        CallAt(c, 0x0011D640, 0x00795438);  // 00795433 call 0x0011D640
    }
    if ((c.ebx & 0xFF) == 0) goto loc_007954B7;  // 0079543A jz 0x007954B7
    if (c.ebp < R32(c.esp + 0x34u)) {  // 00795440 jnb 0x0079544B
        c.edx = R32(c.esp + 0x2Cu);  // 00795442 mov edx, [esp+0x2C]
        c.eax = c.edi + c.edx * 1;  // 00795446 lea eax, [edi+edx*1]
        goto loc_00795460;  // 00795449 jmp 0x00795460
    }
    c.eax = c.esi + 0x3u;  // 0079544B lea eax, [esi+0x03]
    Push(c, c.eax);  // 0079544E push eax
    Push(c, c.esi);  // 0079544F push esi
    c.ecx = c.esp + 0x34u;  // 00795450 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00795459);  // 00795454 call 0x00015A90
    c.ecx = R32(c.esp + 0x2Cu);  // 00795459 mov ecx, [esp+0x2C]
    c.eax = c.edi + c.ecx * 1;  // 0079545D lea eax, [edi+ecx*1]
loc_00795460:
    c.eax = R32(c.eax);  // 00795460 mov eax, [eax]
    Push(c, c.eax);  // 00795462 push eax
    CallAt(c, R32(0x922210u), 0x00795469);  // 00795463 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00795469 add esp, 0x04
    if (c.eax == 0) goto loc_007954B7;  // 0079546E jz 0x007954B7
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00795470 movss xmm0, dword ptr [0x0083EC9C]
    c.edx = c.esp + 0x24u;  // 00795478 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0079547C push edx
    c.eax = c.esp + 0x5Cu;  // 0079547D lea eax, [esp+0x5C]
    Push(c, c.eax);  // 00795481 push eax
    Push(c, c.ebp);  // 00795482 push ebp
    c.ecx = c.esp + 0x38u;  // 00795483 lea ecx, [esp+0x38]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00795487 movss [esp+0x30], xmm0
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 0079548D mov byte ptr [esp+0x64], 0x01
    CallAt(c, 0x0045CB70, 0x00795497);  // 00795492 call 0x0045CB70
    c.edx = R32(c.eax);  // 00795497 mov edx, [eax]
    Push(c, c.ecx);  // 00795499 push ecx
    c.ecx = c.esp;  // 0079549A mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0079549C mov [esp+0x34], esp
    Push(c, 0x792AD0u);  // 007954A0 push 0x792AD0
    Push(c, 0x0u);  // 007954A5 push 0x00
    Push(c, 0x0u);  // 007954A7 push 0x00
    Push(c, 0x0u);  // 007954A9 push 0x00
    Push(c, 0x0u);  // 007954AB push 0x00
    W32(c.ecx, c.edx);  // 007954AD mov [ecx], edx
    CallAt(c, 0x004B0B70, 0x007954B4);  // 007954AF call 0x004B0B70
    c.esp = c.esp + 0x20u;  // 007954B4 add esp, 0x20
loc_007954B7:
    c.ebp = 0u;  // 007954B7 xor ebp, ebp
loc_007954B9:
    c.ecx = R32(c.esp + 0x34u);  // 007954B9 mov ecx, [esp+0x34]
    c.esi = c.esi + 1u;  // 007954BD inc esi
    c.edx = 0u;  // 007954BE xor edx, edx
    c.eax = c.esi - 0x1u;  // 007954C0 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 007954C3 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 007954C8 setl dl
    c.eax = c.edx;  // 007954CB mov eax, edx
    if (c.eax != c.ebp) goto loc_00795220;  // 007954CF jnz 0x00795220
loc_007954D5:
    c.eax = R32(c.esp + 0x2Cu);  // 007954D5 mov eax, [esp+0x2C]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 007954DB mov byte ptr [esp+0x4C], 0x01
    if (ua == ub) goto loc_007954EB;  // 007954E0 jz 0x007954EB
    Push(c, c.eax);  // 007954E2 push eax
    CallAt(c, 0x002F5E10, 0x007954E8);  // 007954E3 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 007954E8 add esp, 0x04
loc_007954EB:
    c.edx = R32(c.esp + 0x5Cu);  // 007954EB mov edx, [esp+0x5C]
    c.eax = 0u;  // 007954EF xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebp)) ? 1u : 0u);  // 007954F3 setnle al
    if (c.eax == c.ebp) goto loc_00795520;  // 007954F8 jz 0x00795520
    c.eax = R32(0x9220D8u);  // 007954FA mov eax, [0x009220D8]
    if (int32_t(R32(c.eax + 0x84Cu)) > int32_t(c.ebp)) goto loc_00795520;  // 00795505 jnle 0x00795520
    c.ecx = c.esp + 0x5Cu;  // 00795507 lea ecx, [esp+0x5C]
    Push(c, 0x822594u);  // 0079550B push 0x822594
    Push(c, c.ecx);  // 00795510 push ecx
    CallAt(c, 0x0011D890, 0x00795516);  // 00795511 call 0x0011D890
    c.eax = R32(c.eax);  // 00795516 mov eax, [eax]
    c.edx = R32(c.esp + 0x5Cu);  // 00795518 mov edx, [esp+0x5C]
    Push(c, c.eax);  // 0079551C push eax
    Push(c, c.edx);  // 0079551D push edx
    goto loc_00795537;  // 0079551E jmp 0x00795537
loc_00795520:
    c.eax = c.esp + 0x5Cu;  // 00795520 lea eax, [esp+0x5C]
    Push(c, 0x822594u);  // 00795524 push 0x822594
    Push(c, c.eax);  // 00795529 push eax
    CallAt(c, 0x0011D890, 0x0079552F);  // 0079552A call 0x0011D890
    c.eax = R32(c.eax);  // 0079552F mov eax, [eax]
    c.ecx = R32(c.esp + 0x5Cu);  // 00795531 mov ecx, [esp+0x5C]
    Push(c, c.eax);  // 00795535 push eax
    Push(c, c.ecx);  // 00795536 push ecx
loc_00795537:
    CallAt(c, R32(0x9221A4u), 0x0079553D);  // 00795537 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0079553D add esp, 0x10
loc_00795540:
    c.ecx = c.esp + 0x64u;  // 00795540 lea ecx, [esp+0x64]
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 00795544 mov byte ptr [esp+0x4C], 0x00
    CallAt(c, 0x0011D640, 0x0079554E);  // 00795549 call 0x0011D640
    c.ecx = c.esp + 0x68u;  // 0079554E lea ecx, [esp+0x68]
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 00795552 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0079555F);  // 0079555A call 0x0011D640
    c.ecx = R32(c.esp + 0x44u);  // 0079555F mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 00795563 pop edi
    c.esi = Pop(c);  // 00795564 pop esi
    c.ebp = Pop(c);  // 00795565 pop ebp
    W32(c.fs_base, c.ecx);  // 00795566 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0079556D pop ebx
    c.esp = c.esp + 0x40u;  // 0079556E add esp, 0x40
    return Ret(c);  // 00795571 ret
}

// BroLvl_drageeth_GetAIAll_DynArray_Resize_all_are_dead (007980C0): calls the script interface's GScr_GetAIAll, DynArray_Resize, ScrCall_ScrEnt_GetTargetname, DynArray_Resize, ScrCall_ScrEnt_GetTargetname, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, ScrCall_ScrEnt_GetGroupname, DynArray_Resize, ScrCall_ScrEnt_GetGroupname, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize (2 times), Scr_Free, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, Scr_StartThread_ent_str_str_f_f_b_MONS1_73B060, ScrWait_NotifyName ("all_are_dead"), Scr_Free (2 times); sets to 1 the byte +0x44 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_drageeth_GetAIAll_DynArray_Resize_all_are_dead(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 007980C0 push 0xFFFFFFFF
    Push(c, 0x36A5B9u);  // 007980C2 push 0x36A5B9
    c.eax = R32(c.fs_base);  // 007980C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007980CD push eax
    W32(c.fs_base, c.esp);  // 007980CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 007980D5 sub esp, 0x2C
    Push(c, c.ebx);  // 007980D8 push ebx
    Push(c, c.ebp);  // 007980D9 push ebp
    Push(c, c.esi);  // 007980DA push esi
    c.ebx = 0u;  // 007980DB xor ebx, ebx
    Push(c, c.edi);  // 007980DD push edi
    W32(c.esp + 0x10u, c.ebx);  // 007980DE mov [esp+0x10], ebx
    W32(c.esp + 0x44u, c.ebx);  // 007980E2 mov [esp+0x44], ebx
    W32(c.esp + 0x24u, c.ebx);  // 007980E6 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 007980EA mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 007980EE mov [esp+0x2C], ebx
    c.eax = c.esp + 0x24u;  // 007980F2 lea eax, [esp+0x24]
    Push(c, c.eax);  // 007980F6 push eax
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 007980F7 mov byte ptr [esp+0x48], 0x02
    CallAt(c, R32(0x9223D4u), 0x00798102);  // 007980FC call [0x009223D4]
    c.edx = 0u;  // 00798102 xor edx, edx
    c.esp = c.esp + 0x4u;  // 00798104 add esp, 0x04
    W32(c.esp + 0x30u, c.edx);  // 00798107 mov [esp+0x30], edx
    W32(c.esp + 0x34u, c.ebx);  // 0079810B mov [esp+0x34], ebx
    W32(c.esp + 0x38u, c.ebx);  // 0079810F mov [esp+0x38], ebx
    c.ecx = R32(c.esp + 0x2Cu);  // 00798113 mov ecx, [esp+0x2C]
    c.eax = 0u;  // 00798117 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0079811B setnle al
    W8(c.esp + 0x44u, uint8_t(0x3u));  // 0079811E mov byte ptr [esp+0x44], 0x03
    if (c.eax == c.ebx) goto loc_007983A3;  // 00798125 jz 0x007983A3
    c.edi = 0u;  // 0079812B xor edi, edi
    c.esi = 0x1u;  // 0079812D mov esi, 0x01
loc_00798132:
    if (R32(c.esp + 0x50u) == c.ebx) goto loc_0079824B;  // 00798136 jz 0x0079824B
    c.ebp = c.esi - 0x1u;  // 0079813C lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 00798141 jnb 0x0079814B
        c.ecx = R32(c.esp + 0x24u);  // 00798143 mov ecx, [esp+0x24]
        c.ecx = c.ecx + c.edi;  // 00798147 add ecx, edi
        goto loc_00798160;  // 00798149 jmp 0x00798160
    }
    c.edx = c.esi + 0x3u;  // 0079814B lea edx, [esi+0x03]
    Push(c, c.edx);  // 0079814E push edx
    Push(c, c.esi);  // 0079814F push esi
    c.ecx = c.esp + 0x2Cu;  // 00798150 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00798159);  // 00798154 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 00798159 mov eax, [esp+0x24]
    c.ecx = c.edi + c.eax * 1;  // 0079815D lea ecx, [edi+eax*1]
loc_00798160:
    c.edx = c.esp + 0x14u;  // 00798160 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00798164 push edx
    CallAt(c, 0x00119EF0, 0x0079816A);  // 00798165 call 0x00119EF0
    ua = R32(c.eax); ub = c.ebx;
    c.ecx = c.esp + 0x14u;  // 0079816C lea ecx, [esp+0x14]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 00798170 setz bl
    CallAt(c, 0x0011D640, 0x00798178);  // 00798173 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_0079837B;  // 0079817A jnz 0x0079837B
    if (c.ebp < R32(c.esp + 0x2Cu)) {  // 00798184 jnb 0x0079818F
        c.eax = R32(c.esp + 0x24u);  // 00798186 mov eax, [esp+0x24]
        c.ecx = c.edi + c.eax * 1;  // 0079818A lea ecx, [edi+eax*1]
        goto loc_007981A4;  // 0079818D jmp 0x007981A4
    }
    c.ecx = c.esi + 0x3u;  // 0079818F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00798192 push ecx
    Push(c, c.esi);  // 00798193 push esi
    c.ecx = c.esp + 0x2Cu;  // 00798194 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0079819D);  // 00798198 call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 0079819D mov edx, [esp+0x24]
    c.ecx = c.edi + c.edx * 1;  // 007981A1 lea ecx, [edi+edx*1]
loc_007981A4:
    c.eax = c.esp + 0x18u;  // 007981A4 lea eax, [esp+0x18]
    Push(c, c.eax);  // 007981A8 push eax
    CallAt(c, 0x00119EF0, 0x007981AE);  // 007981A9 call 0x00119EF0
    c.ebx = R32(c.esp + 0x10u);  // 007981AE mov ebx, [esp+0x10]
    c.ecx = c.esp + 0x50u;  // 007981B2 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 007981B6 push ecx
    c.ebx = c.ebx | 0x1u;  // 007981B7 or ebx, 0x01
    Push(c, c.eax);  // 007981BA push eax
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 007981BB mov byte ptr [esp+0x4C], 0x04
    W32(c.esp + 0x18u, c.ebx);  // 007981C0 mov [esp+0x18], ebx
    CallAt(c, 0x0011D820, 0x007981C9);  // 007981C4 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 007981C9 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00798208;  // 007981CE jz 0x00798208
    if (c.ebp < R32(c.esp + 0x2Cu)) {  // 007981D4 jnb 0x007981DF
        c.edx = R32(c.esp + 0x24u);  // 007981D6 mov edx, [esp+0x24]
        c.eax = c.edi + c.edx * 1;  // 007981DA lea eax, [edi+edx*1]
        goto loc_007981F4;  // 007981DD jmp 0x007981F4
    }
    c.eax = c.esi + 0x3u;  // 007981DF lea eax, [esi+0x03]
    Push(c, c.eax);  // 007981E2 push eax
    Push(c, c.esi);  // 007981E3 push esi
    c.ecx = c.esp + 0x2Cu;  // 007981E4 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x007981ED);  // 007981E8 call 0x00015A90
    c.ecx = R32(c.esp + 0x24u);  // 007981ED mov ecx, [esp+0x24]
    c.eax = c.edi + c.ecx * 1;  // 007981F1 lea eax, [edi+ecx*1]
loc_007981F4:
    c.eax = R32(c.eax);  // 007981F4 mov eax, [eax]
    Push(c, c.eax);  // 007981F6 push eax
    CallAt(c, R32(0x922210u), 0x007981FD);  // 007981F7 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 007981FD add esp, 0x04
    if (c.eax == 0) goto loc_00798208;  // 00798202 jz 0x00798208
    SetLow8(c.ebx, 0x1u);  // 00798204 mov bl, 0x01
    goto loc_0079820A;  // 00798206 jmp 0x0079820A
loc_00798208:
    SetLow8(c.ebx, 0u);  // 00798208 xor bl, bl
loc_0079820A:
    ua = uint32_t(R8(c.esp + 0x10u)); ub = 0x1u;
    W32(c.esp + 0x44u, 0x3u);  // 0079820F mov dword ptr [esp+0x44], 0x03
    if ((ua & ub) == 0) goto loc_0079822D;  // 00798217 jz 0x0079822D
    c.eax = R32(c.esp + 0x10u);  // 00798219 mov eax, [esp+0x10]
    c.eax = c.eax & 0xFFFFFFFEu;  // 0079821D and eax, 0xFFFFFFFE
    c.ecx = c.esp + 0x18u;  // 00798220 lea ecx, [esp+0x18]
loc_00798224:
    W32(c.esp + 0x10u, c.eax);  // 00798224 mov [esp+0x10], eax
    CallAt(c, 0x0011D640, 0x0079822D);  // 00798228 call 0x0011D640
loc_0079822D:
    if ((c.ebx & 0xFF) == 0) goto loc_0079837B;  // 0079822F jz 0x0079837B
    if (c.ebp >= R32(c.esp + 0x2Cu)) goto loc_00798346;  // 00798239 jnb 0x00798346
    c.edx = R32(c.esp + 0x24u);  // 0079823F mov edx, [esp+0x24]
    c.ebx = c.edi + c.edx * 1;  // 00798243 lea ebx, [edi+edx*1]
    goto loc_0079835B;  // 00798246 jmp 0x0079835B
loc_0079824B:
    if (R32(c.esp + 0x54u) == c.ebx) goto loc_0079837B;  // 0079824F jz 0x0079837B
    c.ebp = c.esi - 0x1u;  // 00798255 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 0079825A jnb 0x00798265
        c.edx = R32(c.esp + 0x24u);  // 0079825C mov edx, [esp+0x24]
        c.ecx = c.edi + c.edx * 1;  // 00798260 lea ecx, [edi+edx*1]
        goto loc_00798279;  // 00798263 jmp 0x00798279
    }
    c.eax = c.esi + 0x3u;  // 00798265 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00798268 push eax
    Push(c, c.esi);  // 00798269 push esi
    c.ecx = c.esp + 0x2Cu;  // 0079826A lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00798273);  // 0079826E call 0x00015A90
    c.ecx = R32(c.esp + 0x24u);  // 00798273 mov ecx, [esp+0x24]
    c.ecx = c.ecx + c.edi;  // 00798277 add ecx, edi
loc_00798279:
    c.edx = c.esp + 0x1Cu;  // 00798279 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0079827D push edx
    CallAt(c, 0x0011A030, 0x00798283);  // 0079827E call 0x0011A030
    ua = R32(c.eax); ub = c.ebx;
    c.ecx = c.esp + 0x1Cu;  // 00798285 lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 00798289 setz bl
    CallAt(c, 0x0011D640, 0x00798291);  // 0079828C call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_0079837B;  // 00798293 jnz 0x0079837B
    if (c.ebp < R32(c.esp + 0x2Cu)) {  // 0079829D jnb 0x007982A8
        c.eax = R32(c.esp + 0x24u);  // 0079829F mov eax, [esp+0x24]
        c.ecx = c.edi + c.eax * 1;  // 007982A3 lea ecx, [edi+eax*1]
        goto loc_007982BD;  // 007982A6 jmp 0x007982BD
    }
    c.ecx = c.esi + 0x3u;  // 007982A8 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 007982AB push ecx
    Push(c, c.esi);  // 007982AC push esi
    c.ecx = c.esp + 0x2Cu;  // 007982AD lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x007982B6);  // 007982B1 call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 007982B6 mov edx, [esp+0x24]
    c.ecx = c.edi + c.edx * 1;  // 007982BA lea ecx, [edi+edx*1]
loc_007982BD:
    c.eax = c.esp + 0x20u;  // 007982BD lea eax, [esp+0x20]
    Push(c, c.eax);  // 007982C1 push eax
    CallAt(c, 0x0011A030, 0x007982C7);  // 007982C2 call 0x0011A030
    c.ebx = R32(c.esp + 0x10u);  // 007982C7 mov ebx, [esp+0x10]
    c.ecx = c.esp + 0x54u;  // 007982CB lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 007982CF push ecx
    c.ebx = c.ebx | 0x2u;  // 007982D0 or ebx, 0x02
    Push(c, c.eax);  // 007982D3 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x5u));  // 007982D4 mov byte ptr [esp+0x4C], 0x05
    W32(c.esp + 0x18u, c.ebx);  // 007982D9 mov [esp+0x18], ebx
    CallAt(c, 0x0011D820, 0x007982E2);  // 007982DD call 0x0011D820
    c.esp = c.esp + 0x8u;  // 007982E2 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00798321;  // 007982E7 jz 0x00798321
    if (c.ebp < R32(c.esp + 0x2Cu)) {  // 007982ED jnb 0x007982F8
        c.edx = R32(c.esp + 0x24u);  // 007982EF mov edx, [esp+0x24]
        c.eax = c.edi + c.edx * 1;  // 007982F3 lea eax, [edi+edx*1]
        goto loc_0079830D;  // 007982F6 jmp 0x0079830D
    }
    c.eax = c.esi + 0x3u;  // 007982F8 lea eax, [esi+0x03]
    Push(c, c.eax);  // 007982FB push eax
    Push(c, c.esi);  // 007982FC push esi
    c.ecx = c.esp + 0x2Cu;  // 007982FD lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00798306);  // 00798301 call 0x00015A90
    c.ecx = R32(c.esp + 0x24u);  // 00798306 mov ecx, [esp+0x24]
    c.eax = c.edi + c.ecx * 1;  // 0079830A lea eax, [edi+ecx*1]
loc_0079830D:
    c.eax = R32(c.eax);  // 0079830D mov eax, [eax]
    Push(c, c.eax);  // 0079830F push eax
    CallAt(c, R32(0x922210u), 0x00798316);  // 00798310 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00798316 add esp, 0x04
    if (c.eax == 0) goto loc_00798321;  // 0079831B jz 0x00798321
    SetLow8(c.ebx, 0x1u);  // 0079831D mov bl, 0x01
    goto loc_00798323;  // 0079831F jmp 0x00798323
loc_00798321:
    SetLow8(c.ebx, 0u);  // 00798321 xor bl, bl
loc_00798323:
    ua = uint32_t(R8(c.esp + 0x10u)); ub = 0x2u;
    W32(c.esp + 0x44u, 0x3u);  // 00798328 mov dword ptr [esp+0x44], 0x03
    if ((ua & ub) == 0) goto loc_0079822D;  // 00798330 jz 0x0079822D
    c.eax = R32(c.esp + 0x10u);  // 00798336 mov eax, [esp+0x10]
    c.eax = c.eax & 0xFFFFFFFDu;  // 0079833A and eax, 0xFFFFFFFD
    c.ecx = c.esp + 0x20u;  // 0079833D lea ecx, [esp+0x20]
    goto loc_00798224;  // 00798341 jmp 0x00798224
loc_00798346:
    c.eax = c.esi + 0x3u;  // 00798346 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00798349 push eax
    c.ecx = c.esp + 0x28u;  // 0079834A lea ecx, [esp+0x28]
    Push(c, c.esi);  // 0079834E push esi
    CallAt(c, 0x00015A90, 0x00798354);  // 0079834F call 0x00015A90
    c.ecx = R32(c.esp + 0x24u);  // 00798354 mov ecx, [esp+0x24]
    c.ebx = c.edi + c.ecx * 1;  // 00798358 lea ebx, [edi+ecx*1]
loc_0079835B:
    c.eax = R32(c.esp + 0x38u);  // 0079835B mov eax, [esp+0x38]
    c.ebp = R32(c.esp + 0x38u);  // 0079835F mov ebp, [esp+0x38]
    c.edx = c.eax + 0x4u;  // 00798363 lea edx, [eax+0x04]
    c.eax = c.eax + 1u;  // 00798366 inc eax
    Push(c, c.edx);  // 00798367 push edx
    c.ecx = c.esp + 0x34u;  // 00798368 lea ecx, [esp+0x34]
    Push(c, c.eax);  // 0079836C push eax
    CallAt(c, 0x00015A90, 0x00798372);  // 0079836D call 0x00015A90
    c.eax = R32(c.ebx);  // 00798372 mov eax, [ebx]
    c.ecx = R32(c.esp + 0x30u);  // 00798374 mov ecx, [esp+0x30]
    W32(c.ecx + c.ebp * 4, c.eax);  // 00798378 mov [ecx+ebp*4], eax
loc_0079837B:
    c.ecx = R32(c.esp + 0x2Cu);  // 0079837B mov ecx, [esp+0x2C]
    c.esi = c.esi + 1u;  // 0079837F inc esi
    c.eax = 0u;  // 00798380 xor eax, eax
    c.edi = c.edi + 0x4u;  // 00798382 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00798385 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0079838A setl al
    c.ebx = 0u;  // 0079838D xor ebx, ebx
    if (c.eax != c.ebx) goto loc_00798132;  // 00798391 jnz 0x00798132
    c.eax = R32(c.esp + 0x38u);  // 00798397 mov eax, [esp+0x38]
    if (int32_t(c.eax) > int32_t(c.ebx)) goto loc_007983C0;  // 0079839D jnle 0x007983C0
    c.edx = R32(c.esp + 0x30u);  // 0079839F mov edx, [esp+0x30]
loc_007983A3:
    ua = c.edx; ub = c.ebx;
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 007983A5 mov byte ptr [esp+0x44], 0x02
    if (ua != ub) {  // 007983AA jz 0x007983B5
        Push(c, c.edx);  // 007983AC push edx
        CallAt(c, 0x002F5E10, 0x007983B2);  // 007983AD call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 007983B2 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x24u);  // 007983B5 mov eax, [esp+0x24]
    zf = c.eax == c.ebx;  // 007983B9 cmp eax, ebx
    goto loc_007984E0;  // 007983BB jmp 0x007984E0
loc_007983C0:
    c.ecx = R32(0x9220D8u);  // 007983C0 mov ecx, [0x009220D8]
    c.edx = 0u;  // 007983C6 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 007983CA setnle dl
    W32(c.ecx + 0x84Cu, c.eax);  // 007983CD mov [ecx+0x84C], eax
    c.eax = c.edx;  // 007983D3 mov eax, edx
    if (c.eax == c.ebx) goto loc_0079849B;  // 007983D7 jz 0x0079849B
    c.esi = 0x1u;  // 007983DD mov esi, 0x01
loc_007983E2:
    c.ecx = R32(c.esp + 0x38u);  // 007983E2 mov ecx, [esp+0x38]
    c.eax = c.esi - 0x1u;  // 007983E6 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 007983EB jnb 0x007983F6
        c.eax = R32(c.esp + 0x30u);  // 007983ED mov eax, [esp+0x30]
        c.edi = c.ebx + c.eax * 1;  // 007983F1 lea edi, [ebx+eax*1]
        goto loc_0079840B;  // 007983F4 jmp 0x0079840B
    }
    c.ecx = c.esi + 0x3u;  // 007983F6 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 007983F9 push ecx
    Push(c, c.esi);  // 007983FA push esi
    c.ecx = c.esp + 0x38u;  // 007983FB lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x00798404);  // 007983FF call 0x00015A90
    c.edx = R32(c.esp + 0x30u);  // 00798404 mov edx, [esp+0x30]
    c.edi = c.ebx + c.edx * 1;  // 00798408 lea edi, [ebx+edx*1]
loc_0079840B:
    c.eax = R32(c.edi);  // 0079840B mov eax, [edi]
    Push(c, c.eax);  // 0079840D push eax
    CallAt(c, R32(0x922210u), 0x00798414);  // 0079840E call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00798414 add esp, 0x04
    if (c.eax == 0) goto loc_00798481;  // 00798419 jz 0x00798481
    c.eax = R32(0x9220D8u);  // 0079841B mov eax, [0x009220D8]
    if (c.eax != 0) {  // 00798422 jz 0x00798429
        c.ebp = c.eax + 0x4u;  // 00798424 lea ebp, [eax+0x04]
        goto loc_0079842B;  // 00798427 jmp 0x0079842B
    }
    c.ebp = 0u;  // 00798429 xor ebp, ebp
loc_0079842B:
    c.ecx = R32(c.esp + 0x38u);  // 0079842B mov ecx, [esp+0x38]
    c.eax = c.esi - 0x1u;  // 0079842F lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 00798434 jb 0x0079844B
        c.eax = c.esi + 0x3u;  // 00798436 lea eax, [esi+0x03]
        Push(c, c.eax);  // 00798439 push eax
        Push(c, c.esi);  // 0079843A push esi
        c.ecx = c.esp + 0x38u;  // 0079843B lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x00798444);  // 0079843F call 0x00015A90
        c.ecx = R32(c.esp + 0x30u);  // 00798444 mov ecx, [esp+0x30]
        c.edi = c.ebx + c.ecx * 1;  // 00798448 lea edi, [ebx+ecx*1]
    }
    c.edx = c.esp + 0x54u;  // 0079844B lea edx, [esp+0x54]
    Push(c, c.edx);  // 0079844F push edx
    c.eax = c.esp + 0x54u;  // 00798450 lea eax, [esp+0x54]
    Push(c, c.eax);  // 00798454 push eax
    c.ecx = c.esp + 0x64u;  // 00798455 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 00798459 push ecx
    c.edx = c.esp + 0x64u;  // 0079845A lea edx, [esp+0x64]
    Push(c, c.edx);  // 0079845E push edx
    Push(c, c.edi);  // 0079845F push edi
    Push(c, c.ecx);  // 00798460 push ecx
    c.ecx = R32(c.ebp);  // 00798461 mov ecx, [ebp]
    c.eax = c.esp;  // 00798464 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00798466 mov [esp+0x34], esp
    Push(c, 0x795150u);  // 0079846A push 0x795150
    Push(c, 0x0u);  // 0079846F push 0x00
    Push(c, 0x0u);  // 00798471 push 0x00
    Push(c, 0x0u);  // 00798473 push 0x00
    Push(c, 0x0u);  // 00798475 push 0x00
    W32(c.eax, c.ecx);  // 00798477 mov [eax], ecx
    CallAt(c, 0x0073B060, 0x0079847E);  // 00798479 call 0x0073B060
    c.esp = c.esp + 0x2Cu;  // 0079847E add esp, 0x2C
loc_00798481:
    c.edi = R32(c.esp + 0x38u);  // 00798481 mov edi, [esp+0x38]
    c.esi = c.esi + 1u;  // 00798485 inc esi
    c.eax = 0u;  // 00798486 xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 00798488 add ebx, 0x04
    c.edx = c.esi - 0x1u;  // 0079848B lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.edi)) ? 1u : 0u);  // 00798490 setl al
    if (c.eax != 0) goto loc_007983E2;  // 00798495 jnz 0x007983E2
loc_0079849B:
    c.ecx = R32(0x9220D8u);  // 0079849B mov ecx, [0x009220D8]
    if (c.ecx != 0) {  // 007984A3 jz 0x007984AA
        c.ecx = c.ecx + 0x4u;  // 007984A5 add ecx, 0x04
        goto loc_007984AC;  // 007984A8 jmp 0x007984AC
    }
    c.ecx = 0u;  // 007984AA xor ecx, ecx
loc_007984AC:
    Push(c, 0x822594u);  // 007984AC push 0x822594
    Push(c, c.ecx);  // 007984B1 push ecx
    c.ecx = R32(c.ecx);  // 007984B2 mov ecx, [ecx]
    c.eax = c.esp;  // 007984B4 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 007984B6 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 007984BA mov [eax], ecx
    CallAt(c, 0x0011E750, 0x007984C1);  // 007984BC call 0x0011E750
    c.eax = R32(c.esp + 0x38u);  // 007984C1 mov eax, [esp+0x38]
    c.esp = c.esp + 0x8u;  // 007984C5 add esp, 0x08
    ua = c.eax;
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 007984CA mov byte ptr [esp+0x44], 0x02
    if (ua != 0) {  // 007984CF jz 0x007984DA
        Push(c, c.eax);  // 007984D1 push eax
        CallAt(c, 0x002F5E10, 0x007984D7);  // 007984D2 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 007984D7 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x24u);  // 007984DA mov eax, [esp+0x24]
    zf = c.eax == 0;  // 007984DE test eax, eax
loc_007984E0:
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 007984E0 mov byte ptr [esp+0x44], 0x01
    if (!zf) {  // 007984E5 jz 0x007984F0
        Push(c, c.eax);  // 007984E7 push eax
        CallAt(c, 0x002F5E10, 0x007984ED);  // 007984E8 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 007984ED add esp, 0x04
    }
    c.ecx = c.esp + 0x50u;  // 007984F0 lea ecx, [esp+0x50]
    W8(c.esp + 0x44u, uint8_t(0x0u));  // 007984F4 mov byte ptr [esp+0x44], 0x00
    CallAt(c, 0x0011D640, 0x007984FE);  // 007984F9 call 0x0011D640
    c.ecx = c.esp + 0x54u;  // 007984FE lea ecx, [esp+0x54]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 00798502 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0079850F);  // 0079850A call 0x0011D640
    c.ecx = R32(c.esp + 0x3Cu);  // 0079850F mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 00798513 pop edi
    c.esi = Pop(c);  // 00798514 pop esi
    c.ebp = Pop(c);  // 00798515 pop ebp
    W32(c.fs_base, c.ecx);  // 00798516 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0079851D pop ebx
    c.esp = c.esp + 0x38u;  // 0079851E add esp, 0x38
    return Ret(c);  // 00798521 ret
}

// BroLvl_dragons_teeth_IntroIgc (0079A2C0): calls the script interface's ScrSentient_SetInt_30, BroLvl_drageeth_SetSightFlagsIfAlive, BroLvl_drageeth_SpawnOriginSound, BroScr_PlayLevelMusic, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("Intro_IGC_left"), the script interface's GScr_GetEntArray ("Intro_IGC_right"), BroLvl_drageeth_teeth_SetCutsceneModels_WaitOnObject_791A90, the script interface's GScr_PlayLoopSound, Scr_WaitTill, the script interface's GScr_PlayLoopSound, Scr_WaitTill, the script interface's G_CreateCodNote ("DragOpen"), Scr_WaitTill, the script interface's GScr_StopSound (2 times), the script interface's G_StartCodNote, Scr_WaitTill, BroLvl_drageeth_Wait_794DB0, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_drageeth_SetSightFlagsIfAliveB, Scr_Wait, the script interface's ScrSentient_SetInt_30, the script interface's GScr_SaveCheckpoint ("chk0"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroLvl_dragons_teeth_SetCharacterModels; in an SEH frame, its script strings released
void BroLvl_dragons_teeth_IntroIgc(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0079A2C0 push 0xFFFFFFFF
    Push(c, 0x36A7B7u);  // 0079A2C2 push 0x36A7B7
    c.eax = R32(c.fs_base);  // 0079A2C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079A2CD push eax
    W32(c.fs_base, c.esp);  // 0079A2CE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0079A2D5 push ecx
    c.eax = R32(0x9220ECu);  // 0079A2D6 mov eax, [0x009220EC]
    Push(c, c.ebx);  // 0079A2DB push ebx
    Push(c, c.ebp);  // 0079A2DC push ebp
    Push(c, c.esi);  // 0079A2DD push esi
    Push(c, c.edi);  // 0079A2DE push edi
    c.edi = 0x1u;  // 0079A2DF mov edi, 0x01
    Push(c, c.edi);  // 0079A2E4 push edi
    Push(c, c.eax);  // 0079A2E5 push eax
    CallAt(c, R32(0x922E0Cu), 0x0079A2EC);  // 0079A2E6 call [0x00922E0C]
    c.eax = R32(0x9220D8u);  // 0079A2EC mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 0079A2F1 add esp, 0x08
    if (c.eax != 0) {  // 0079A2F6 jz 0x0079A2FD
        c.ecx = c.eax + 0x4u;  // 0079A2F8 lea ecx, [eax+0x04]
        goto loc_0079A2FF;  // 0079A2FB jmp 0x0079A2FF
    }
    c.ecx = 0u;  // 0079A2FD xor ecx, ecx
loc_0079A2FF:
    Push(c, c.ecx);  // 0079A2FF push ecx
    c.ecx = R32(c.ecx);  // 0079A300 mov ecx, [ecx]
    c.eax = c.esp;  // 0079A302 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0079A304 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0079A308 mov [eax], ecx
    CallAt(c, 0x007920D0, 0x0079A30F);  // 0079A30A call 0x007920D0
    c.eax = R32(0x9220D8u);  // 0079A30F mov eax, [0x009220D8]
    c.esp = c.esp + 0x4u;  // 0079A314 add esp, 0x04
    if (c.eax != 0) {  // 0079A319 jz 0x0079A320
        c.ecx = c.eax + 0x4u;  // 0079A31B lea ecx, [eax+0x04]
        goto loc_0079A322;  // 0079A31E jmp 0x0079A322
    }
    c.ecx = 0u;  // 0079A320 xor ecx, ecx
loc_0079A322:
    c.xmm[0] = X86Xmm{};  // 0079A322 xorps xmm0, xmm0
    Push(c, c.ecx);  // 0079A325 push ecx
    c.eax = c.esp;  // 0079A326 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0079A328 mov [esp+0x14], esp
    W32(c.eax, c.xmm[0].u[0]);  // 0079A32C movss [eax], xmm0
    c.edx = R32(c.ecx);  // 0079A330 mov edx, [ecx]
    Push(c, c.ecx);  // 0079A332 push ecx
    c.eax = c.esp;  // 0079A333 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0079A335 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0079A339 mov [eax], edx
    CallAt(c, 0x00794CA0, 0x0079A340);  // 0079A33B call 0x00794CA0
    c.esp = c.esp + 0x4u;  // 0079A340 add esp, 0x04
    c.ecx = c.esp;  // 0079A343 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0079A345 mov [esp+0x14], esp
    Push(c, 0x822AC8u);  // 0079A349 push 0x822AC8
    CallAt(c, 0x0011EB50, 0x0079A353);  // 0079A34E call 0x0011EB50
    CallAt(c, 0x00182670, 0x0079A358);  // 0079A353 call 0x00182670
    c.eax = R32(0x9220D8u);  // 0079A358 mov eax, [0x009220D8]
    c.esp = c.esp + 0x4u;  // 0079A35D add esp, 0x04
    if (c.eax != 0) {  // 0079A362 jz 0x0079A369
        c.eax = c.eax + 0x4u;  // 0079A364 add eax, 0x04
        goto loc_0079A36B;  // 0079A367 jmp 0x0079A36B
    }
    c.eax = 0u;  // 0079A369 xor eax, eax
loc_0079A36B:
    c.esi = R32(c.eax);  // 0079A36B mov esi, [eax]
    Push(c, 0xCu);  // 0079A36D push 0x0C
    CallAt(c, R32(0x922928u), 0x0079A375);  // 0079A36F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0079A375 add esp, 0x04
    if (c.eax != 0) {  // 0079A37A jz 0x0079A38E
        W32(c.eax, 0x7F5BA0u);  // 0079A37C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x793950u);  // 0079A382 mov dword ptr [eax+0x04], 0x793950
        W32(c.eax + 0x8u, c.esi);  // 0079A389 mov [eax+0x08], esi
        goto loc_0079A390;  // 0079A38C jmp 0x0079A390
    }
    c.eax = 0u;  // 0079A38E xor eax, eax
loc_0079A390:
    Push(c, 0x0u);  // 0079A390 push 0x00
    Push(c, c.eax);  // 0079A392 push eax
    Push(c, c.esi);  // 0079A393 push esi
    Push(c, 0x0u);  // 0079A394 push 0x00
    Push(c, 0x0u);  // 0079A396 push 0x00
    Push(c, 0x0u);  // 0079A398 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0079A3A0);  // 0079A39A call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 0079A3A0 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 0079A3A5 add esp, 0x18
    Push(c, 0x822AB8u);  // 0079A3A8 push 0x822AB8
    c.ecx = c.esp + 0x14u;  // 0079A3AD lea ecx, [esp+0x14]
    W32(c.eax + 0x8E0u, c.edi);  // 0079A3B1 mov [eax+0x8E0], edi
    CallAt(c, 0x0011EB50, 0x0079A3BC);  // 0079A3B7 call 0x0011EB50
    Push(c, 0x0u);  // 0079A3BC push 0x00
    Push(c, 0x0u);  // 0079A3BE push 0x00
    Push(c, 0x0u);  // 0079A3C0 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0079A3C2 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0079A3C6 push 0xD786B4C
    Push(c, c.ecx);  // 0079A3CB push ecx
    W32(c.esp + 0x30u, 0x0u);  // 0079A3CC mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221C4u), 0x0079A3DA);  // 0079A3D4 call [0x009221C4]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0079A3DA or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0079A3DD add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0079A3E0 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0079A3E4 mov esi, eax
    W32(c.esp + 0x1Cu, c.ebp);  // 0079A3E6 mov [esp+0x1C], ebp
    CallAt(c, 0x0011D640, 0x0079A3EF);  // 0079A3EA call 0x0011D640
    Push(c, 0x822AA8u);  // 0079A3EF push 0x822AA8
    c.ecx = c.esp + 0x14u;  // 0079A3F4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0079A3FD);  // 0079A3F8 call 0x0011EB50
    Push(c, 0x0u);  // 0079A3FD push 0x00
    Push(c, 0x0u);  // 0079A3FF push 0x00
    Push(c, 0x0u);  // 0079A401 push 0x00
    c.edx = c.esp + 0x1Cu;  // 0079A403 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0079A407 push 0xD786B4C
    Push(c, c.edx);  // 0079A40C push edx
    W32(c.esp + 0x30u, c.edi);  // 0079A40D mov [esp+0x30], edi
    CallAt(c, R32(0x9221C4u), 0x0079A417);  // 0079A411 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0079A417 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0079A41A lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0079A41E mov edi, eax
    W32(c.esp + 0x1Cu, c.ebp);  // 0079A420 mov [esp+0x1C], ebp
    CallAt(c, 0x0011D640, 0x0079A429);  // 0079A424 call 0x0011D640
    c.eax = R32(0x9220D8u);  // 0079A429 mov eax, [0x009220D8]
    if (c.eax != 0) {  // 0079A430 jz 0x0079A437
        c.ecx = c.eax + 0x4u;  // 0079A432 lea ecx, [eax+0x04]
        goto loc_0079A439;  // 0079A435 jmp 0x0079A439
    }
    c.ecx = 0u;  // 0079A437 xor ecx, ecx
loc_0079A439:
    Push(c, c.ecx);  // 0079A439 push ecx
    c.ecx = R32(c.ecx);  // 0079A43A mov ecx, [ecx]
    c.eax = c.esp;  // 0079A43C mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0079A43E mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0079A442 mov [eax], ecx
    CallAt(c, 0x00791A90, 0x0079A449);  // 0079A444 call 0x00791A90
    c.esp = c.esp + 0x4u;  // 0079A449 add esp, 0x04
    Push(c, 0x822A9Cu);  // 0079A44C push 0x822A9C
    c.ecx = c.esp + 0x14u;  // 0079A451 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0079A45A);  // 0079A455 call 0x0011EB50
    Push(c, 0x0u);  // 0079A45A push 0x00
    Push(c, 0x0u);  // 0079A45C push 0x00
    Push(c, 0xAC6B7235u);  // 0079A45E push 0xAC6B7235
    c.edx = c.esp + 0x1Cu;  // 0079A463 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0079A467 push edx
    Push(c, c.esi);  // 0079A468 push esi
    W32(c.esp + 0x30u, 0x2u);  // 0079A469 mov dword ptr [esp+0x30], 0x02
    CallAt(c, R32(0x9221E4u), 0x0079A477);  // 0079A471 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 0079A477 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0079A47A lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 0079A47E mov ebx, eax
    W32(c.esp + 0x1Cu, c.ebp);  // 0079A480 mov [esp+0x1C], ebp
    CallAt(c, 0x0011D640, 0x0079A489);  // 0079A484 call 0x0011D640
    c.eax = 0xAC6B7235u;  // 0079A489 mov eax, 0xAC6B7235
    Push(c, c.eax);  // 0079A48E push eax
    Push(c, c.ecx);  // 0079A48F push ecx
    c.eax = c.esp;  // 0079A490 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0079A492 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 0079A496 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0079A49D);  // 0079A498 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0079A49D add esp, 0x08
    Push(c, 0x822A90u);  // 0079A4A0 push 0x822A90
    c.ecx = c.esp + 0x14u;  // 0079A4A5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0079A4AE);  // 0079A4A9 call 0x0011EB50
    Push(c, 0x0u);  // 0079A4AE push 0x00
    Push(c, 0x0u);  // 0079A4B0 push 0x00
    Push(c, 0xAC6B7236u);  // 0079A4B2 push 0xAC6B7236
    c.eax = c.esp + 0x1Cu;  // 0079A4B7 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0079A4BB push eax
    Push(c, c.edi);  // 0079A4BC push edi
    W32(c.esp + 0x30u, 0x3u);  // 0079A4BD mov dword ptr [esp+0x30], 0x03
    CallAt(c, R32(0x9221E4u), 0x0079A4CB);  // 0079A4C5 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 0079A4CB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0079A4CE lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0079A4D2 mov esi, eax
    W32(c.esp + 0x1Cu, c.ebp);  // 0079A4D4 mov [esp+0x1C], ebp
    CallAt(c, 0x0011D640, 0x0079A4DD);  // 0079A4D8 call 0x0011D640
    c.eax = 0xAC6B7236u;  // 0079A4DD mov eax, 0xAC6B7236
    Push(c, c.eax);  // 0079A4E2 push eax
    Push(c, c.ecx);  // 0079A4E3 push ecx
    c.eax = c.esp;  // 0079A4E4 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0079A4E6 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 0079A4EA mov [eax], edi
    CallAt(c, 0x0011E570, 0x0079A4F1);  // 0079A4EC call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0079A4F1 add esp, 0x08
    Push(c, 0x822A84u);  // 0079A4F4 push 0x822A84
    c.ecx = c.esp + 0x14u;  // 0079A4F9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0079A502);  // 0079A4FD call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 0079A502 mov eax, [esp+0x10]
    ua = c.eax;
    W32(c.esp + 0x1Cu, 0x4u);  // 0079A508 mov dword ptr [esp+0x1C], 0x04
    if (ua != 0) {  // 0079A510 jz 0x0079A517
        c.eax = c.eax + 0x6u;  // 0079A512 add eax, 0x06
        goto loc_0079A519;  // 0079A515 jmp 0x0079A519
    }
    c.eax = 0u;  // 0079A517 xor eax, eax
loc_0079A519:
    Push(c, 0x1u);  // 0079A519 push 0x01
    Push(c, 0x3F000000u);  // 0079A51B push 0x3F000000
    Push(c, 0x3F000000u);  // 0079A520 push 0x3F000000
    Push(c, 0x5B1AF321u);  // 0079A525 push 0x5B1AF321
    Push(c, c.eax);  // 0079A52A push eax
    CallAt(c, R32(0x922A30u), 0x0079A531);  // 0079A52B call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 0079A531 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0079A534 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0079A538 mov edi, eax
    W32(c.esp + 0x1Cu, c.ebp);  // 0079A53A mov [esp+0x1C], ebp
    CallAt(c, 0x0011D640, 0x0079A543);  // 0079A53E call 0x0011D640
    c.eax = R32(0x9220D8u);  // 0079A543 mov eax, [0x009220D8]
    if (c.eax != 0) {  // 0079A54A jz 0x0079A551
        c.ecx = c.eax + 0x4u;  // 0079A54C lea ecx, [eax+0x04]
        goto loc_0079A553;  // 0079A54F jmp 0x0079A553
    }
    c.ecx = 0u;  // 0079A551 xor ecx, ecx
loc_0079A553:
    c.eax = 0x5B1AF321u;  // 0079A553 mov eax, 0x5B1AF321
    Push(c, c.eax);  // 0079A558 push eax
    Push(c, c.ecx);  // 0079A559 push ecx
    c.ecx = R32(c.ecx);  // 0079A55A mov ecx, [ecx]
    c.eax = c.esp;  // 0079A55C mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0079A55E mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0079A562 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0079A569);  // 0079A564 call 0x0011E570
    Push(c, c.ebx);  // 0079A569 push ebx
    CallAt(c, R32(0x9221ECu), 0x0079A570);  // 0079A56A call [0x009221EC]
    Push(c, c.esi);  // 0079A570 push esi
    CallAt(c, R32(0x9221ECu), 0x0079A577);  // 0079A571 call [0x009221EC]
    Push(c, 0x0u);  // 0079A577 push 0x00
    Push(c, 0xF95C2FCFu);  // 0079A579 push 0xF95C2FCF
    Push(c, c.edi);  // 0079A57E push edi
    CallAt(c, R32(0x922A34u), 0x0079A585);  // 0079A57F call [0x00922A34]
    c.eax = R32(0x9220D8u);  // 0079A585 mov eax, [0x009220D8]
    c.esp = c.esp + 0x1Cu;  // 0079A58A add esp, 0x1C
    if (c.eax != 0) {  // 0079A58F jz 0x0079A596
        c.ecx = c.eax + 0x4u;  // 0079A591 lea ecx, [eax+0x04]
        goto loc_0079A598;  // 0079A594 jmp 0x0079A598
    }
    c.ecx = 0u;  // 0079A596 xor ecx, ecx
loc_0079A598:
    c.edx = R32(c.ecx);  // 0079A598 mov edx, [ecx]
    c.eax = 0xF95C2FCFu;  // 0079A59A mov eax, 0xF95C2FCF
    Push(c, c.eax);  // 0079A59F push eax
    Push(c, c.ecx);  // 0079A5A0 push ecx
    c.eax = c.esp;  // 0079A5A1 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0079A5A3 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0079A5A7 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0079A5AE);  // 0079A5A9 call 0x0011E570
    c.eax = R32(0x9220D8u);  // 0079A5AE mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 0079A5B3 add esp, 0x08
    if (c.eax != 0) {  // 0079A5B8 jz 0x0079A5BF
        c.ecx = c.eax + 0x4u;  // 0079A5BA lea ecx, [eax+0x04]
        goto loc_0079A5C1;  // 0079A5BD jmp 0x0079A5C1
    }
    c.ecx = 0u;  // 0079A5BF xor ecx, ecx
loc_0079A5C1:
    LoadSS(c, 0, R32(0x83EB24u));  // 0079A5C1 movss xmm0, dword ptr [0x0083EB24]
    Push(c, c.ecx);  // 0079A5C9 push ecx
    c.eax = c.esp;  // 0079A5CA mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0079A5CC mov [esp+0x14], esp
    Push(c, c.ecx);  // 0079A5D0 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 0079A5D1 movss [eax], xmm0
    c.ecx = R32(c.ecx);  // 0079A5D5 mov ecx, [ecx]
    c.eax = c.esp;  // 0079A5D7 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0079A5D9 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0079A5DD mov [eax], ecx
    CallAt(c, 0x00794DB0, 0x0079A5E4);  // 0079A5DF call 0x00794DB0
    c.eax = R32(0x9220D8u);  // 0079A5E4 mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 0079A5E9 add esp, 0x08
    if (c.eax != 0) {  // 0079A5EE jz 0x0079A5F5
        c.eax = c.eax + 0x4u;  // 0079A5F0 add eax, 0x04
        goto loc_0079A5F7;  // 0079A5F3 jmp 0x0079A5F7
    }
    c.eax = 0u;  // 0079A5F5 xor eax, eax
loc_0079A5F7:
    c.esi = R32(c.eax);  // 0079A5F7 mov esi, [eax]
    Push(c, 0xCu);  // 0079A5F9 push 0x0C
    CallAt(c, R32(0x922928u), 0x0079A601);  // 0079A5FB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0079A601 add esp, 0x04
    if (c.eax != 0) {  // 0079A606 jz 0x0079A61A
        W32(c.eax, 0x7F5BA0u);  // 0079A608 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x791C10u);  // 0079A60E mov dword ptr [eax+0x04], 0x791C10
        W32(c.eax + 0x8u, c.esi);  // 0079A615 mov [eax+0x08], esi
        goto loc_0079A61C;  // 0079A618 jmp 0x0079A61C
    }
    c.eax = 0u;  // 0079A61A xor eax, eax
loc_0079A61C:
    Push(c, 0x0u);  // 0079A61C push 0x00
    Push(c, c.eax);  // 0079A61E push eax
    Push(c, c.esi);  // 0079A61F push esi
    Push(c, 0x0u);  // 0079A620 push 0x00
    Push(c, 0x0u);  // 0079A622 push 0x00
    Push(c, 0x0u);  // 0079A624 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0079A62C);  // 0079A626 call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 0079A62C mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 0079A631 add esp, 0x18
    if (c.eax != 0) {  // 0079A636 jz 0x0079A63D
        c.ecx = c.eax + 0x4u;  // 0079A638 lea ecx, [eax+0x04]
        goto loc_0079A63F;  // 0079A63B jmp 0x0079A63F
    }
    c.ecx = 0u;  // 0079A63D xor ecx, ecx
loc_0079A63F:
    c.edx = R32(c.ecx);  // 0079A63F mov edx, [ecx]
    Push(c, c.ecx);  // 0079A641 push ecx
    c.eax = c.esp;  // 0079A642 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0079A644 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0079A648 mov [eax], edx
    CallAt(c, 0x007921B0, 0x0079A64F);  // 0079A64A call 0x007921B0
    Push(c, 0x3F000000u);  // 0079A64F push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0079A659);  // 0079A654 call 0x0011E4F0
    c.eax = R32(0x9220ECu);  // 0079A659 mov eax, [0x009220EC]
    Push(c, 0x0u);  // 0079A65E push 0x00
    Push(c, c.eax);  // 0079A660 push eax
    CallAt(c, R32(0x922E0Cu), 0x0079A667);  // 0079A661 call [0x00922E0C]
    c.esp = c.esp + 0x10u;  // 0079A667 add esp, 0x10
    Push(c, 0x80E390u);  // 0079A66A push 0x80E390
    c.ecx = c.esp + 0x14u;  // 0079A66F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0079A678);  // 0079A673 call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 0079A678 mov eax, [esp+0x10]
    ua = c.eax;
    W32(c.esp + 0x1Cu, 0x5u);  // 0079A67E mov dword ptr [esp+0x1C], 0x05
    if (ua != 0) {  // 0079A686 jz 0x0079A68D
        c.eax = c.eax + 0x6u;  // 0079A688 add eax, 0x06
        goto loc_0079A68F;  // 0079A68B jmp 0x0079A68F
    }
    c.eax = 0u;  // 0079A68D xor eax, eax
loc_0079A68F:
    Push(c, c.eax);  // 0079A68F push eax
    CallAt(c, R32(0x922320u), 0x0079A696);  // 0079A690 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 0079A696 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 0079A699 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.ebp);  // 0079A69D mov [esp+0x1C], ebp
    CallAt(c, 0x0011D640, 0x0079A6A6);  // 0079A6A1 call 0x0011D640
    c.eax = R32(0x9220D8u);  // 0079A6A6 mov eax, [0x009220D8]
    if (c.eax != 0) {  // 0079A6AD jz 0x0079A6B4
        c.eax = c.eax + 0x4u;  // 0079A6AF add eax, 0x04
        goto loc_0079A6B6;  // 0079A6B2 jmp 0x0079A6B6
    }
    c.eax = 0u;  // 0079A6B4 xor eax, eax
loc_0079A6B6:
    c.esi = R32(c.eax);  // 0079A6B6 mov esi, [eax]
    Push(c, 0xCu);  // 0079A6B8 push 0x0C
    CallAt(c, R32(0x922928u), 0x0079A6C0);  // 0079A6BA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0079A6C0 add esp, 0x04
    if (c.eax != 0) {  // 0079A6C5 jz 0x0079A6D9
        W32(c.eax, 0x7F5BA0u);  // 0079A6C7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x797960u);  // 0079A6CD mov dword ptr [eax+0x04], 0x797960
        W32(c.eax + 0x8u, c.esi);  // 0079A6D4 mov [eax+0x08], esi
        goto loc_0079A6DB;  // 0079A6D7 jmp 0x0079A6DB
    }
    c.eax = 0u;  // 0079A6D9 xor eax, eax
loc_0079A6DB:
    Push(c, 0x0u);  // 0079A6DB push 0x00
    Push(c, c.eax);  // 0079A6DD push eax
    Push(c, c.esi);  // 0079A6DE push esi
    Push(c, 0x0u);  // 0079A6DF push 0x00
    Push(c, 0x0u);  // 0079A6E1 push 0x00
    Push(c, 0x0u);  // 0079A6E3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0079A6EB);  // 0079A6E5 call [0x0092216C]
    c.ecx = R32(c.esp + 0x2Cu);  // 0079A6EB mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 0079A6EF add esp, 0x18
    c.edi = Pop(c);  // 0079A6F2 pop edi
    c.esi = Pop(c);  // 0079A6F3 pop esi
    c.ebp = Pop(c);  // 0079A6F4 pop ebp
    W32(c.fs_base, c.ecx);  // 0079A6F5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0079A6FC pop ebx
    c.esp = c.esp + 0x10u;  // 0079A6FD add esp, 0x10
    return Ret(c);  // 0079A700 ret
}

// BroLvl_drageeth_FlakDeath_79BB70 (0079BB70): calls the script interface's Scr_QueueNotify, Scr_WaitFrames, ScrField_5E241A2A_IsDefined_DRAGEETH, ScrIface_Jump9E8, ScriptKeyTable_GetArray, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's GScr_IsAlive, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's ScrSentient_SetInt_30, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's ScrEnt_SetHealth, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's GScr_Unlink, the script interface's ScrEnt_GetOrigin, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's ScrEnt_GetOrigin, the script interface's Scr_VectorNormalize, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, Mission_Call128430_Undef, the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage, the script interface's GScr_SetModel ("flak88_d1"), the script interface's GScr_PlaySound ("vehicle_explode"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake (notify hashes 0xFFFFFFFF, 0xA79D83C5, 0x5E241A2A, 0x44834000, 0x40400000, 0x3E800000); in an SEH frame, its script strings released (the same code as BroLvl_tunisia_FlakDeath, 0x004CADD0, of TUNISIA)
void BroLvl_drageeth_FlakDeath_79BB70(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0079BB70 push 0xFFFFFFFF
    Push(c, 0x36A936u);  // 0079BB72 push 0x36A936
    c.eax = R32(c.fs_base);  // 0079BB77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079BB7D push eax
    W32(c.fs_base, c.esp);  // 0079BB7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x6Cu;  // 0079BB85 sub esp, 0x6C
    Push(c, c.ebx);  // 0079BB88 push ebx
    c.ebx = R32(c.esp + 0x80u);  // 0079BB89 mov ebx, [esp+0x80]
    Push(c, c.ebp);  // 0079BB90 push ebp
    Push(c, c.esi);  // 0079BB91 push esi
    Push(c, c.edi);  // 0079BB92 push edi
    Push(c, 0xA79D83C5u);  // 0079BB93 push 0xA79D83C5
    Push(c, c.ebx);  // 0079BB98 push ebx
    CallAt(c, R32(0x9221A4u), 0x0079BB9F);  // 0079BB99 call [0x009221A4]
    Push(c, 0x0u);  // 0079BB9F push 0x00
    CallAt(c, 0x0011E540, 0x0079BBA6);  // 0079BBA1 call 0x0011E540
    c.esp = c.esp + 0x8u;  // 0079BBA6 add esp, 0x08
    c.eax = c.esp;  // 0079BBA9 mov eax, esp
    W32(c.esp + 0x90u, c.esp);  // 0079BBAB mov [esp+0x90], esp
    c.esi = c.esp + 0x90u;  // 0079BBB2 lea esi, [esp+0x90]
    W32(c.eax, c.ebx);  // 0079BBB9 mov [eax], ebx
    CallAt(c, 0x00798020, 0x0079BBC0);  // 0079BBBB call 0x00798020
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0079BBC0 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0079BBC2 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_0079BECA;  // 0079BBC7 jz 0x0079BECA
    LoadSS(c, 0, R32(0x922EB8u));  // 0079BBCD movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0079BBD5 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0079BBDB movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0079BBE1 movss [esp+0x18], xmm0
    c.ebp = 0u;  // 0079BBE7 xor ebp, ebp
    c.edi = 0x1u;  // 0079BBE9 mov edi, 0x01
    c.edi = c.edi;  // 0079BBEE mov edi, edi
loc_0079BBF0:
    Push(c, c.ebx);  // 0079BBF0 push ebx
    CallAt(c, 0x0011DB20, 0x0079BBF6);  // 0079BBF1 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0079BBF6 add esp, 0x04
    if (c.eax == 0) {  // 0079BBFB jnz 0x0079BC02
        c.eax = 0x922E94u;  // 0079BBFD mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 0079BC02 push 0x5E241A2A
    c.ecx = c.eax;  // 0079BC07 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0079BC0E);  // 0079BC09 call 0x0045CD50
    c.eax = R32(c.eax + 0x8u);  // 0079BC0E mov eax, [eax+0x08]
    c.edx = 0u;  // 0079BC11 xor edx, edx
    c.ecx = c.edi - 0x1u;  // 0079BC13 lea ecx, [edi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 0079BC18 setl dl
    c.eax = c.edx;  // 0079BC1B mov eax, edx
    if (c.eax == 0) goto loc_0079BECA;  // 0079BC1F jz 0x0079BECA
    Push(c, c.ebx);  // 0079BC25 push ebx
    CallAt(c, 0x0011DB20, 0x0079BC2B);  // 0079BC26 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0079BC2B add esp, 0x04
    if (c.eax == 0) {  // 0079BC30 jnz 0x0079BC37
        c.eax = 0x922E94u;  // 0079BC32 mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 0079BC37 push 0x5E241A2A
    c.ecx = c.eax;  // 0079BC3C mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0079BC43);  // 0079BC3E call 0x0045CD50
    c.esi = c.eax;  // 0079BC43 mov esi, eax
    c.ecx = R32(c.esi + 0x8u);  // 0079BC45 mov ecx, [esi+0x08]
    c.eax = c.edi - 0x1u;  // 0079BC48 lea eax, [edi-0x01]
    if (c.eax >= c.ecx) {  // 0079BC4D jb 0x0079BC5B
        c.eax = c.edi + 0x3u;  // 0079BC4F lea eax, [edi+0x03]
        Push(c, c.eax);  // 0079BC52 push eax
        Push(c, c.edi);  // 0079BC53 push edi
        c.ecx = c.esi;  // 0079BC54 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0079BC5B);  // 0079BC56 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0079BC5B mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 0079BC5D add eax, ebp
    c.eax = R32(c.eax);  // 0079BC5F mov eax, [eax]
    Push(c, c.eax);  // 0079BC61 push eax
    CallAt(c, R32(0x922210u), 0x0079BC68);  // 0079BC62 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0079BC68 add esp, 0x04
    if (c.eax != 0) {  // 0079BC6D jz 0x0079BEC1
        Push(c, c.ebx);  // 0079BC73 push ebx
        CallAt(c, 0x0011DB20, 0x0079BC79);  // 0079BC74 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0079BC79 add esp, 0x04
        if (c.eax == 0) {  // 0079BC7E jnz 0x0079BC85
            c.eax = 0x922E94u;  // 0079BC80 mov eax, 0x922E94
        }
        Push(c, 0x5E241A2Au);  // 0079BC85 push 0x5E241A2A
        c.ecx = c.eax;  // 0079BC8A mov ecx, eax
        CallAt(c, 0x0045CD50, 0x0079BC91);  // 0079BC8C call 0x0045CD50
        c.esi = c.eax;  // 0079BC91 mov esi, eax
        c.ecx = R32(c.esi + 0x8u);  // 0079BC93 mov ecx, [esi+0x08]
        c.eax = c.edi - 0x1u;  // 0079BC96 lea eax, [edi-0x01]
        if (c.eax >= c.ecx) {  // 0079BC9B jb 0x0079BCA9
            c.ecx = c.edi + 0x3u;  // 0079BC9D lea ecx, [edi+0x03]
            Push(c, c.ecx);  // 0079BCA0 push ecx
            Push(c, c.edi);  // 0079BCA1 push edi
            c.ecx = c.esi;  // 0079BCA2 mov ecx, esi
            CallAt(c, 0x00015A90, 0x0079BCA9);  // 0079BCA4 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 0079BCA9 mov eax, [esi]
        c.edx = R32(c.eax + c.ebp * 1);  // 0079BCAB mov edx, [eax+ebp*1]
        c.eax = c.eax + c.ebp;  // 0079BCAE add eax, ebp
        Push(c, 0x1u);  // 0079BCB0 push 0x01
        Push(c, c.edx);  // 0079BCB2 push edx
        CallAt(c, R32(0x922E0Cu), 0x0079BCB9);  // 0079BCB3 call [0x00922E0C]
        Push(c, c.ebx);  // 0079BCB9 push ebx
        CallAt(c, 0x0011DB20, 0x0079BCBF);  // 0079BCBA call 0x0011DB20
        c.esp = c.esp + 0xCu;  // 0079BCBF add esp, 0x0C
        if (c.eax == 0) {  // 0079BCC4 jnz 0x0079BCCB
            c.eax = 0x922E94u;  // 0079BCC6 mov eax, 0x922E94
        }
        Push(c, 0x5E241A2Au);  // 0079BCCB push 0x5E241A2A
        c.ecx = c.eax;  // 0079BCD0 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x0079BCD7);  // 0079BCD2 call 0x0045CD50
        c.esi = c.eax;  // 0079BCD7 mov esi, eax
        c.ecx = R32(c.esi + 0x8u);  // 0079BCD9 mov ecx, [esi+0x08]
        c.eax = c.edi - 0x1u;  // 0079BCDC lea eax, [edi-0x01]
        if (c.eax >= c.ecx) {  // 0079BCE1 jb 0x0079BCEF
            c.eax = c.edi + 0x3u;  // 0079BCE3 lea eax, [edi+0x03]
            Push(c, c.eax);  // 0079BCE6 push eax
            Push(c, c.edi);  // 0079BCE7 push edi
            c.ecx = c.esi;  // 0079BCE8 mov ecx, esi
            CallAt(c, 0x00015A90, 0x0079BCEF);  // 0079BCEA call 0x00015A90
        }
        c.eax = R32(c.esi);  // 0079BCEF mov eax, [esi]
        c.ecx = R32(c.eax + c.ebp * 1);  // 0079BCF1 mov ecx, [eax+ebp*1]
        c.eax = c.eax + c.ebp;  // 0079BCF4 add eax, ebp
        Push(c, 0x19u);  // 0079BCF6 push 0x19
        Push(c, c.ecx);  // 0079BCF8 push ecx
        CallAt(c, R32(0x922B94u), 0x0079BCFF);  // 0079BCF9 call [0x00922B94]
        Push(c, c.ebx);  // 0079BCFF push ebx
        CallAt(c, 0x0011DB20, 0x0079BD05);  // 0079BD00 call 0x0011DB20
        c.esp = c.esp + 0xCu;  // 0079BD05 add esp, 0x0C
        if (c.eax == 0) {  // 0079BD0A jnz 0x0079BD11
            c.eax = 0x922E94u;  // 0079BD0C mov eax, 0x922E94
        }
        Push(c, 0x5E241A2Au);  // 0079BD11 push 0x5E241A2A
        c.ecx = c.eax;  // 0079BD16 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x0079BD1D);  // 0079BD18 call 0x0045CD50
        c.esi = c.eax;  // 0079BD1D mov esi, eax
        c.ecx = R32(c.esi + 0x8u);  // 0079BD1F mov ecx, [esi+0x08]
        c.eax = c.edi - 0x1u;  // 0079BD22 lea eax, [edi-0x01]
        if (c.eax >= c.ecx) {  // 0079BD27 jb 0x0079BD35
            c.edx = c.edi + 0x3u;  // 0079BD29 lea edx, [edi+0x03]
            Push(c, c.edx);  // 0079BD2C push edx
            Push(c, c.edi);  // 0079BD2D push edi
            c.ecx = c.esi;  // 0079BD2E mov ecx, esi
            CallAt(c, 0x00015A90, 0x0079BD35);  // 0079BD30 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 0079BD35 mov eax, [esi]
        c.eax = c.eax + c.ebp;  // 0079BD37 add eax, ebp
        c.eax = R32(c.eax);  // 0079BD39 mov eax, [eax]
        Push(c, c.eax);  // 0079BD3B push eax
        CallAt(c, R32(0x92250Cu), 0x0079BD42);  // 0079BD3C call [0x0092250C]
        c.eax = c.esp + 0x5Cu;  // 0079BD42 lea eax, [esp+0x5C]
        Push(c, c.ebx);  // 0079BD46 push ebx
        Push(c, c.eax);  // 0079BD47 push eax
        CallAt(c, R32(0x922B20u), 0x0079BD4E);  // 0079BD48 call [0x00922B20]
        c.ecx = R32(c.eax);  // 0079BD4E mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 0079BD50 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 0079BD53 mov eax, [eax+0x08]
        Push(c, c.ebx);  // 0079BD56 push ebx
        W32(c.esp + 0x38u, c.ecx);  // 0079BD57 mov [esp+0x38], ecx
        W32(c.esp + 0x3Cu, c.edx);  // 0079BD5B mov [esp+0x3C], edx
        W32(c.esp + 0x40u, c.eax);  // 0079BD5F mov [esp+0x40], eax
        CallAt(c, 0x0011DB20, 0x0079BD68);  // 0079BD63 call 0x0011DB20
        c.esp = c.esp + 0x10u;  // 0079BD68 add esp, 0x10
        if (c.eax == 0) {  // 0079BD6D jnz 0x0079BD74
            c.eax = 0x922E94u;  // 0079BD6F mov eax, 0x922E94
        }
        Push(c, 0x5E241A2Au);  // 0079BD74 push 0x5E241A2A
        c.ecx = c.eax;  // 0079BD79 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x0079BD80);  // 0079BD7B call 0x0045CD50
        c.esi = c.eax;  // 0079BD80 mov esi, eax
        c.ecx = R32(c.esi + 0x8u);  // 0079BD82 mov ecx, [esi+0x08]
        c.eax = c.edi - 0x1u;  // 0079BD85 lea eax, [edi-0x01]
        if (c.eax >= c.ecx) {  // 0079BD8A jb 0x0079BD98
            c.ecx = c.edi + 0x3u;  // 0079BD8C lea ecx, [edi+0x03]
            Push(c, c.ecx);  // 0079BD8F push ecx
            Push(c, c.edi);  // 0079BD90 push edi
            c.ecx = c.esi;  // 0079BD91 mov ecx, esi
            CallAt(c, 0x00015A90, 0x0079BD98);  // 0079BD93 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 0079BD98 mov eax, [esi]
        c.edx = R32(c.eax + c.ebp * 1);  // 0079BD9A mov edx, [eax+ebp*1]
        c.eax = c.eax + c.ebp;  // 0079BD9D add eax, ebp
        Push(c, c.edx);  // 0079BD9F push edx
        c.eax = c.esp + 0x68u;  // 0079BDA0 lea eax, [esp+0x68]
        Push(c, c.eax);  // 0079BDA4 push eax
        CallAt(c, R32(0x922B20u), 0x0079BDAB);  // 0079BDA5 call [0x00922B20]
        c.ecx = R32(c.eax);  // 0079BDAB mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 0079BDAD mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 0079BDB0 mov eax, [eax+0x08]
        W32(c.esp + 0x24u, c.ecx);  // 0079BDB3 mov [esp+0x24], ecx
        LoadSS(c, 2, R32(c.esp + 0x24u));  // 0079BDB7 movss xmm2, dword ptr [esp+0x24]
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x30u);  // 0079BDBD subss xmm2, [esp+0x30]
        W32(c.esp + 0x28u, c.edx);  // 0079BDC3 mov [esp+0x28], edx
        LoadSS(c, 1, R32(c.esp + 0x28u));  // 0079BDC7 movss xmm1, dword ptr [esp+0x28]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x34u);  // 0079BDCD subss xmm1, [esp+0x34]
        W32(c.esp + 0x2Cu, c.eax);  // 0079BDD3 mov [esp+0x2C], eax
        LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 0079BDD7 movss xmm0, dword ptr [esp+0x2C]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x38u);  // 0079BDDD subss xmm0, [esp+0x38]
        W32(c.esp + 0x3Cu, c.xmm[2].u[0]);  // 0079BDE3 movss [esp+0x3C], xmm2
        c.ecx = R32(c.esp + 0x3Cu);  // 0079BDE9 mov ecx, [esp+0x3C]
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0079BDED movss [esp+0x44], xmm0
        c.eax = R32(c.esp + 0x44u);  // 0079BDF3 mov eax, [esp+0x44]
        c.xmm[0] = X86Xmm{};  // 0079BDF7 xorps xmm0, xmm0
        W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 0079BDFA movss [esp+0x40], xmm1
        c.edx = R32(c.esp + 0x40u);  // 0079BE00 mov edx, [esp+0x40]
        W32(c.esp + 0x18u, c.ecx);  // 0079BE04 mov [esp+0x18], ecx
        c.ecx = c.esp + 0x18u;  // 0079BE08 lea ecx, [esp+0x18]
        W32(c.esp + 0x1Cu, c.edx);  // 0079BE0C mov [esp+0x1C], edx
        W32(c.esp + 0x20u, c.eax);  // 0079BE10 mov [esp+0x20], eax
        Push(c, c.ecx);  // 0079BE14 push ecx
        c.edx = c.esp + 0x4Cu;  // 0079BE15 lea edx, [esp+0x4C]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0079BE19 movss [esp+0x24], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 0079BE1F movss xmm0, dword ptr [0x00922EB8]
        Push(c, c.edx);  // 0079BE27 push edx
        W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0079BE28 movss [esp+0x50], xmm0
        W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0079BE2E movss [esp+0x54], xmm0
        W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0079BE34 movss [esp+0x58], xmm0
        CallAt(c, R32(0x922280u), 0x0079BE40);  // 0079BE3A call [0x00922280]
        LoadSS(c, 0, R32(0x7F6180u));  // 0079BE40 movss xmm0, dword ptr [0x007F6180]
        c.esp = c.esp + 0xCu;  // 0079BE48 add esp, 0x0C
        c.eax = c.esp;  // 0079BE4B mov eax, esp
        W32(c.eax, c.xmm[0].u[0]);  // 0079BE4D movss [eax], xmm0
        c.ecx = R32(c.esp + 0x14u);  // 0079BE51 mov ecx, [esp+0x14]
        c.edx = R32(c.esp + 0x18u);  // 0079BE55 mov edx, [esp+0x18]
        W32(c.esp + 0x90u, c.esp);  // 0079BE59 mov [esp+0x90], esp
        c.esp = c.esp - 0xCu;  // 0079BE60 sub esp, 0x0C
        c.eax = c.esp;  // 0079BE63 mov eax, esp
        W32(c.eax, c.ecx);  // 0079BE65 mov [eax], ecx
        c.ecx = R32(c.esp + 0x28u);  // 0079BE67 mov ecx, [esp+0x28]
        W32(c.eax + 0x4u, c.edx);  // 0079BE6B mov [eax+0x04], edx
        Push(c, c.ebx);  // 0079BE6E push ebx
        W32(c.eax + 0x8u, c.ecx);  // 0079BE6F mov [eax+0x08], ecx
        CallAt(c, 0x0011DB20, 0x0079BE77);  // 0079BE72 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0079BE77 add esp, 0x04
        if (c.eax == 0) {  // 0079BE7C jnz 0x0079BE83
            c.eax = 0x922E94u;  // 0079BE7E mov eax, 0x922E94
        }
        Push(c, 0x5E241A2Au);  // 0079BE83 push 0x5E241A2A
        c.ecx = c.eax;  // 0079BE88 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x0079BE8F);  // 0079BE8A call 0x0045CD50
        c.esi = c.eax;  // 0079BE8F mov esi, eax
        c.ecx = R32(c.esi + 0x8u);  // 0079BE91 mov ecx, [esi+0x08]
        c.eax = c.edi - 0x1u;  // 0079BE94 lea eax, [edi-0x01]
        if (c.eax >= c.ecx) {  // 0079BE99 jb 0x0079BEA7
            c.edx = c.edi + 0x3u;  // 0079BE9B lea edx, [edi+0x03]
            Push(c, c.edx);  // 0079BE9E push edx
            Push(c, c.edi);  // 0079BE9F push edi
            c.ecx = c.esi;  // 0079BEA0 mov ecx, esi
            CallAt(c, 0x00015A90, 0x0079BEA7);  // 0079BEA2 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 0079BEA7 mov eax, [esi]
        Push(c, c.ecx);  // 0079BEA9 push ecx
        c.eax = c.eax + c.ebp;  // 0079BEAA add eax, ebp
        c.eax = R32(c.eax);  // 0079BEAC mov eax, [eax]
        c.ecx = c.esp;  // 0079BEAE mov ecx, esp
        W32(c.esp + 0xA0u, c.esp);  // 0079BEB0 mov [esp+0xA0], esp
        W32(c.ecx, c.eax);  // 0079BEB7 mov [ecx], eax
        CallAt(c, 0x00132B40, 0x0079BEBE);  // 0079BEB9 call 0x00132B40
        c.esp = c.esp + 0x14u;  // 0079BEBE add esp, 0x14
    }
    c.edi = c.edi + 1u;  // 0079BEC1 inc edi
    c.ebp = c.ebp + 0x4u;  // 0079BEC2 add ebp, 0x04
    goto loc_0079BBF0;  // 0079BEC5 jmp 0x0079BBF0
loc_0079BECA:
    c.ecx = c.esp + 0x64u;  // 0079BECA lea ecx, [esp+0x64]
    Push(c, c.ebx);  // 0079BECE push ebx
    Push(c, c.ecx);  // 0079BECF push ecx
    CallAt(c, R32(0x922B20u), 0x0079BED6);  // 0079BED0 call [0x00922B20]
    c.edx = R32(c.eax);  // 0079BED6 mov edx, [eax]
    W32(c.esp + 0x48u, c.edx);  // 0079BED8 mov [esp+0x48], edx
    c.ecx = R32(c.eax + 0x4u);  // 0079BEDC mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.ecx);  // 0079BEDF mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0079BEE3 mov edx, [eax+0x08]
    Push(c, c.ebx);  // 0079BEE6 push ebx
    W32(c.esp + 0x54u, c.edx);  // 0079BEE7 mov [esp+0x54], edx
    CallAt(c, R32(0x922B90u), 0x0079BEF1);  // 0079BEEB call [0x00922B90]
    c.eax = c.eax + 0x32u;  // 0079BEF1 add eax, 0x32
    W32(c.esp + 0x98u, c.eax);  // 0079BEF4 mov [esp+0x98], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x98u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0079BEFB fild [esp+0x98]
    c.eax = c.esp + 0x4Cu;  // 0079BF02 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 0079BF06 push eax
    FstpF(c, c.esp + 0x9Cu);  // 0079BF07 fstp [esp+0x9C]
    c.ecx = R32(c.esp + 0x9Cu);  // 0079BF0E mov ecx, [esp+0x9C]
    Push(c, c.ecx);  // 0079BF15 push ecx
    Push(c, c.ebx);  // 0079BF16 push ebx
    CallAt(c, R32(0x922558u), 0x0079BF1D);  // 0079BF17 call [0x00922558]
    c.esp = c.esp + 0x18u;  // 0079BF1D add esp, 0x18
    Push(c, 0x7FDE28u);  // 0079BF20 push 0x7FDE28
    c.ecx = c.esp + 0x90u;  // 0079BF25 lea ecx, [esp+0x90]
    CallAt(c, 0x0011EB50, 0x0079BF31);  // 0079BF2C call 0x0011EB50
    Push(c, 0x0u);  // 0079BF31 push 0x00
    c.edx = c.esp + 0x90u;  // 0079BF33 lea edx, [esp+0x90]
    Push(c, c.edx);  // 0079BF3A push edx
    Push(c, c.ebx);  // 0079BF3B push ebx
    W32(c.esp + 0x90u, 0x0u);  // 0079BF3C mov dword ptr [esp+0x90], 0x00
    CallAt(c, R32(0x922548u), 0x0079BF4D);  // 0079BF47 call [0x00922548]
    c.esi = c.esi | 0xFFFFFFFFu;  // 0079BF4D or esi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 0079BF50 add esp, 0x0C
    c.ecx = c.esp + 0x8Cu;  // 0079BF53 lea ecx, [esp+0x8C]
    W32(c.esp + 0x84u, c.esi);  // 0079BF5A mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x0079BF66);  // 0079BF61 call 0x0011D640
    Push(c, 0x7F4E40u);  // 0079BF66 push 0x7F4E40
    c.ecx = c.esp + 0x90u;  // 0079BF6B lea ecx, [esp+0x90]
    CallAt(c, 0x0011EB50, 0x0079BF77);  // 0079BF72 call 0x0011EB50
    Push(c, 0x0u);  // 0079BF77 push 0x00
    Push(c, 0x0u);  // 0079BF79 push 0x00
    Push(c, 0x0u);  // 0079BF7B push 0x00
    c.eax = c.esp + 0x98u;  // 0079BF7D lea eax, [esp+0x98]
    Push(c, c.eax);  // 0079BF84 push eax
    Push(c, c.ebx);  // 0079BF85 push ebx
    W32(c.esp + 0x98u, 0x1u);  // 0079BF86 mov dword ptr [esp+0x98], 0x01
    CallAt(c, R32(0x9221DCu), 0x0079BF97);  // 0079BF91 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0079BF97 add esp, 0x14
    c.ecx = c.esp + 0x8Cu;  // 0079BF9A lea ecx, [esp+0x8C]
    W32(c.esp + 0x84u, c.esi);  // 0079BFA1 mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x0079BFAD);  // 0079BFA8 call 0x0011D640
    c.ecx = c.esp + 0x70u;  // 0079BFAD lea ecx, [esp+0x70]
    Push(c, c.ebx);  // 0079BFB1 push ebx
    Push(c, c.ecx);  // 0079BFB2 push ecx
    CallAt(c, R32(0x922B20u), 0x0079BFB9);  // 0079BFB3 call [0x00922B20]
    c.edx = R32(c.eax);  // 0079BFB9 mov edx, [eax]
    W32(c.esp + 0x54u, c.edx);  // 0079BFBB mov [esp+0x54], edx
    c.ecx = R32(c.eax + 0x4u);  // 0079BFBF mov ecx, [eax+0x04]
    W32(c.esp + 0x58u, c.ecx);  // 0079BFC2 mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x8u);  // 0079BFC6 mov edx, [eax+0x08]
    Push(c, 0x44834000u);  // 0079BFC9 push 0x44834000
    c.eax = c.esp + 0x58u;  // 0079BFCE lea eax, [esp+0x58]
    Push(c, c.eax);  // 0079BFD2 push eax
    Push(c, 0x40400000u);  // 0079BFD3 push 0x40400000
    Push(c, 0x3E800000u);  // 0079BFD8 push 0x3E800000
    W32(c.esp + 0x6Cu, c.edx);  // 0079BFDD mov [esp+0x6C], edx
    CallAt(c, R32(0x922444u), 0x0079BFE7);  // 0079BFE1 call [0x00922444]
    c.ecx = R32(c.esp + 0x94u);  // 0079BFE7 mov ecx, [esp+0x94]
    c.esp = c.esp + 0x18u;  // 0079BFEE add esp, 0x18
    c.edi = Pop(c);  // 0079BFF1 pop edi
    c.esi = Pop(c);  // 0079BFF2 pop esi
    c.ebp = Pop(c);  // 0079BFF3 pop ebp
    W32(c.fs_base, c.ecx);  // 0079BFF4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0079BFFB pop ebx
    c.esp = c.esp + 0x78u;  // 0079BFFC add esp, 0x78
    return Ret(c);  // 0079BFFF ret
}

// BroLvl_drageeth_Start_StartThread_ent_DRAGEETH_Etc (007A5A60): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_drageeth_GetEntArrayFirst ("ShutDownDT"), the script interface's GScr_Delete, BroLvl_drageeth_GetEntArrayFirst ("bunker2_doortrig"), the script interface's GScr_Delete, BroLvl_drageeth_GetEntArrayFirst ("bunker1trig"), the script interface's GScr_Delete, BroLvl_drageeth_GetEntArrayFirst ("bunker2trig"), the script interface's GScr_Delete, BroLvl_drageeth_GetEntArrayFirst ("bunker3trig"), the script interface's GScr_Delete, BroLvl_drageeth_GetEntArrayFirst ("bunker4trig"), the script interface's GScr_Delete, BroLvl_drageeth_GetEntArrayFirst ("bunker5trig"), the script interface's GScr_Delete, BroLvl_drageeth_GetEntArrayFirst ("bunker6trig"), the script interface's GScr_Delete, BroLvl_drageeth_GetEntArrayFirst ("bunker7trig"), the script interface's GScr_Delete, BroLvl_drageeth_GetEntArrayFirst ("bunker8trig"), the script interface's GScr_Delete, BroLvl_drageeth_GetEntArrayFirst ("bunker9trig"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("chk1"), the script interface's GScr_Delete, BroLvl_drageeth_GetEntArrayFirst ("friendlychain11"), the script interface's GScr_Delete, BroLvl_drageeth_GetEntArrayFirst ("friendlychain12"), the script interface's GScr_Delete, BroLvl_drageeth_GetEntArrayFirst ("friendlychain13"), the script interface's GScr_Delete, BroLvl_drageeth_GetEntArrayFirst ("friendlychain14"), the script interface's GScr_Delete, BroLvl_drageeth_GetEntArrayFirst ("friendlychain15"), the script interface's GScr_Delete, BroLvl_drageeth_GetEntArrayFirst ("friendlychain16"), the script interface's GScr_Delete, BroLvl_drageeth_GetEntArrayFirst ("friendlychain17"), the script interface's GScr_Delete, BroLvl_drageeth_GetEntArrayFirst ("friendlychain18"), the script interface's GScr_Delete, BroScr_Exploder, BroLvl_drageeth_GetEntArrayFirst_CallThread_ent_i_i_KASSPASS ("bunker1_door"), BroLvl_drageeth_GetEntArrayFirst_CallThread_ent_i_i_KASSPASS ("bunker2_door"), BroScr_PlayLevelMusic ("BG_Drag_Snow_int2"), the script interface's GScr_SetCvar ("r_znear"), the script interface's GScr_SetFogDistances, the script interface's GScr_SetFogColor, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_drageeth_GetEntArrayFirst ("final_IGC_trig"), BroScr_TriggerOff; threads of Scr_StartThread_ent_DRAGEETH, BroLvl_dragons_teeth_BunkerBust; in an SEH frame, its script strings released
void BroLvl_drageeth_Start_StartThread_ent_DRAGEETH_Etc(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 007A5A60 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 007A5A66 push 0xFFFFFFFF
    Push(c, 0x36ADD8u);  // 007A5A68 push 0x36ADD8
    Push(c, c.eax);  // 007A5A6D push eax
    c.eax = R32(0x9220D8u);  // 007A5A6E mov eax, [0x009220D8]
    W32(c.fs_base, c.esp);  // 007A5A73 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 007A5A7A sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 007A5A7F push esi
    if (ua != 0) {  // 007A5A80 jz 0x007A5A87
        c.eax = c.eax + 0x4u;  // 007A5A82 add eax, 0x04
        goto loc_007A5A89;  // 007A5A85 jmp 0x007A5A89
    }
    c.eax = 0u;  // 007A5A87 xor eax, eax
loc_007A5A89:
    c.esi = R32(c.eax);  // 007A5A89 mov esi, [eax]
    Push(c, 0xCu);  // 007A5A8B push 0x0C
    CallAt(c, R32(0x922928u), 0x007A5A93);  // 007A5A8D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A5A93 add esp, 0x04
    if (c.eax != 0) {  // 007A5A98 jz 0x007A5AAC
        W32(c.eax, 0x7F5BA0u);  // 007A5A9A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7A3F40u);  // 007A5AA0 mov dword ptr [eax+0x04], 0x7A3F40
        W32(c.eax + 0x8u, c.esi);  // 007A5AA7 mov [eax+0x08], esi
        goto loc_007A5AAE;  // 007A5AAA jmp 0x007A5AAE
    }
    c.eax = 0u;  // 007A5AAC xor eax, eax
loc_007A5AAE:
    Push(c, 0x0u);  // 007A5AAE push 0x00
    Push(c, c.eax);  // 007A5AB0 push eax
    Push(c, c.esi);  // 007A5AB1 push esi
    Push(c, 0x0u);  // 007A5AB2 push 0x00
    Push(c, 0x0u);  // 007A5AB4 push 0x00
    Push(c, 0x0u);  // 007A5AB6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A5ABE);  // 007A5AB8 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 007A5ABE add esp, 0x14
    c.ecx = c.esp;  // 007A5AC1 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 007A5AC3 mov [esp+0x08], esp
    Push(c, 0x823304u);  // 007A5AC7 push 0x823304
    CallAt(c, 0x0011EB50, 0x007A5AD1);  // 007A5ACC call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 007A5AD1 lea eax, [esp+0x08]
    Push(c, c.eax);  // 007A5AD5 push eax
    CallAt(c, 0x007942F0, 0x007A5ADB);  // 007A5AD6 call 0x007942F0
    c.eax = R32(c.eax);  // 007A5ADB mov eax, [eax]
    Push(c, c.eax);  // 007A5ADD push eax
    CallAt(c, R32(0x922540u), 0x007A5AE4);  // 007A5ADE call [0x00922540]
    c.esp = c.esp + 0x8u;  // 007A5AE4 add esp, 0x08
    c.ecx = c.esp;  // 007A5AE7 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 007A5AE9 mov [esp+0x08], esp
    Push(c, 0x8232F0u);  // 007A5AED push 0x8232F0
    CallAt(c, 0x0011EB50, 0x007A5AF7);  // 007A5AF2 call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 007A5AF7 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 007A5AFB push ecx
    CallAt(c, 0x007942F0, 0x007A5B01);  // 007A5AFC call 0x007942F0
    c.eax = R32(c.eax);  // 007A5B01 mov eax, [eax]
    Push(c, c.eax);  // 007A5B03 push eax
    CallAt(c, R32(0x922540u), 0x007A5B0A);  // 007A5B04 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 007A5B0A add esp, 0x08
    c.ecx = c.esp;  // 007A5B0D mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 007A5B0F mov [esp+0x08], esp
    Push(c, 0x8232E4u);  // 007A5B13 push 0x8232E4
    CallAt(c, 0x0011EB50, 0x007A5B1D);  // 007A5B18 call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 007A5B1D lea edx, [esp+0x08]
    Push(c, c.edx);  // 007A5B21 push edx
    CallAt(c, 0x007942F0, 0x007A5B27);  // 007A5B22 call 0x007942F0
    c.eax = R32(c.eax);  // 007A5B27 mov eax, [eax]
    Push(c, c.eax);  // 007A5B29 push eax
    CallAt(c, R32(0x922540u), 0x007A5B30);  // 007A5B2A call [0x00922540]
    c.esp = c.esp + 0x8u;  // 007A5B30 add esp, 0x08
    c.ecx = c.esp;  // 007A5B33 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 007A5B35 mov [esp+0x08], esp
    Push(c, 0x8232D8u);  // 007A5B39 push 0x8232D8
    CallAt(c, 0x0011EB50, 0x007A5B43);  // 007A5B3E call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 007A5B43 lea eax, [esp+0x08]
    Push(c, c.eax);  // 007A5B47 push eax
    CallAt(c, 0x007942F0, 0x007A5B4D);  // 007A5B48 call 0x007942F0
    c.eax = R32(c.eax);  // 007A5B4D mov eax, [eax]
    Push(c, c.eax);  // 007A5B4F push eax
    CallAt(c, R32(0x922540u), 0x007A5B56);  // 007A5B50 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 007A5B56 add esp, 0x08
    c.ecx = c.esp;  // 007A5B59 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 007A5B5B mov [esp+0x08], esp
    Push(c, 0x8232CCu);  // 007A5B5F push 0x8232CC
    CallAt(c, 0x0011EB50, 0x007A5B69);  // 007A5B64 call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 007A5B69 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 007A5B6D push ecx
    CallAt(c, 0x007942F0, 0x007A5B73);  // 007A5B6E call 0x007942F0
    c.eax = R32(c.eax);  // 007A5B73 mov eax, [eax]
    Push(c, c.eax);  // 007A5B75 push eax
    CallAt(c, R32(0x922540u), 0x007A5B7C);  // 007A5B76 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 007A5B7C add esp, 0x08
    c.ecx = c.esp;  // 007A5B7F mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 007A5B81 mov [esp+0x08], esp
    Push(c, 0x8232C0u);  // 007A5B85 push 0x8232C0
    CallAt(c, 0x0011EB50, 0x007A5B8F);  // 007A5B8A call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 007A5B8F lea edx, [esp+0x08]
    Push(c, c.edx);  // 007A5B93 push edx
    CallAt(c, 0x007942F0, 0x007A5B99);  // 007A5B94 call 0x007942F0
    c.eax = R32(c.eax);  // 007A5B99 mov eax, [eax]
    Push(c, c.eax);  // 007A5B9B push eax
    CallAt(c, R32(0x922540u), 0x007A5BA2);  // 007A5B9C call [0x00922540]
    c.esp = c.esp + 0x8u;  // 007A5BA2 add esp, 0x08
    c.ecx = c.esp;  // 007A5BA5 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 007A5BA7 mov [esp+0x08], esp
    Push(c, 0x8232B4u);  // 007A5BAB push 0x8232B4
    CallAt(c, 0x0011EB50, 0x007A5BB5);  // 007A5BB0 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 007A5BB5 lea eax, [esp+0x08]
    Push(c, c.eax);  // 007A5BB9 push eax
    CallAt(c, 0x007942F0, 0x007A5BBF);  // 007A5BBA call 0x007942F0
    c.eax = R32(c.eax);  // 007A5BBF mov eax, [eax]
    Push(c, c.eax);  // 007A5BC1 push eax
    CallAt(c, R32(0x922540u), 0x007A5BC8);  // 007A5BC2 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 007A5BC8 add esp, 0x08
    c.ecx = c.esp;  // 007A5BCB mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 007A5BCD mov [esp+0x08], esp
    Push(c, 0x8232A8u);  // 007A5BD1 push 0x8232A8
    CallAt(c, 0x0011EB50, 0x007A5BDB);  // 007A5BD6 call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 007A5BDB lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 007A5BDF push ecx
    CallAt(c, 0x007942F0, 0x007A5BE5);  // 007A5BE0 call 0x007942F0
    c.eax = R32(c.eax);  // 007A5BE5 mov eax, [eax]
    Push(c, c.eax);  // 007A5BE7 push eax
    CallAt(c, R32(0x922540u), 0x007A5BEE);  // 007A5BE8 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 007A5BEE add esp, 0x08
    c.ecx = c.esp;  // 007A5BF1 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 007A5BF3 mov [esp+0x08], esp
    Push(c, 0x82329Cu);  // 007A5BF7 push 0x82329C
    CallAt(c, 0x0011EB50, 0x007A5C01);  // 007A5BFC call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 007A5C01 lea edx, [esp+0x08]
    Push(c, c.edx);  // 007A5C05 push edx
    CallAt(c, 0x007942F0, 0x007A5C0B);  // 007A5C06 call 0x007942F0
    c.eax = R32(c.eax);  // 007A5C0B mov eax, [eax]
    Push(c, c.eax);  // 007A5C0D push eax
    CallAt(c, R32(0x922540u), 0x007A5C14);  // 007A5C0E call [0x00922540]
    c.esp = c.esp + 0x8u;  // 007A5C14 add esp, 0x08
    c.ecx = c.esp;  // 007A5C17 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 007A5C19 mov [esp+0x08], esp
    Push(c, 0x823290u);  // 007A5C1D push 0x823290
    CallAt(c, 0x0011EB50, 0x007A5C27);  // 007A5C22 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 007A5C27 lea eax, [esp+0x08]
    Push(c, c.eax);  // 007A5C2B push eax
    CallAt(c, 0x007942F0, 0x007A5C31);  // 007A5C2C call 0x007942F0
    c.eax = R32(c.eax);  // 007A5C31 mov eax, [eax]
    Push(c, c.eax);  // 007A5C33 push eax
    CallAt(c, R32(0x922540u), 0x007A5C3A);  // 007A5C34 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 007A5C3A add esp, 0x08
    c.ecx = c.esp;  // 007A5C3D mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 007A5C3F mov [esp+0x08], esp
    Push(c, 0x823284u);  // 007A5C43 push 0x823284
    CallAt(c, 0x0011EB50, 0x007A5C4D);  // 007A5C48 call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 007A5C4D lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 007A5C51 push ecx
    CallAt(c, 0x007942F0, 0x007A5C57);  // 007A5C52 call 0x007942F0
    c.eax = R32(c.eax);  // 007A5C57 mov eax, [eax]
    Push(c, c.eax);  // 007A5C59 push eax
    CallAt(c, R32(0x922540u), 0x007A5C60);  // 007A5C5A call [0x00922540]
    c.esp = c.esp + 0xCu;  // 007A5C60 add esp, 0x0C
    Push(c, 0x801CF0u);  // 007A5C63 push 0x801CF0
    c.ecx = c.esp + 0x8u;  // 007A5C68 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x007A5C71);  // 007A5C6C call 0x0011EB50
    Push(c, 0x0u);  // 007A5C71 push 0x00
    Push(c, 0x0u);  // 007A5C73 push 0x00
    Push(c, 0x0u);  // 007A5C75 push 0x00
    c.edx = c.esp + 0x10u;  // 007A5C77 lea edx, [esp+0x10]
    Push(c, 0xEE2890D4u);  // 007A5C7B push 0xEE2890D4
    Push(c, c.edx);  // 007A5C80 push edx
    W32(c.esp + 0x28u, 0x0u);  // 007A5C81 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x007A5C8F);  // 007A5C89 call [0x009221C4]
    Push(c, c.eax);  // 007A5C8F push eax
    CallAt(c, R32(0x922540u), 0x007A5C96);  // 007A5C90 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 007A5C96 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 007A5C99 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 007A5C9D mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007A5CAA);  // 007A5CA5 call 0x0011D640
    Push(c, c.ecx);  // 007A5CAA push ecx
    c.ecx = c.esp;  // 007A5CAB mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 007A5CAD mov [esp+0x08], esp
    Push(c, 0x8233ECu);  // 007A5CB1 push 0x8233EC
    CallAt(c, 0x0011EB50, 0x007A5CBB);  // 007A5CB6 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 007A5CBB lea eax, [esp+0x08]
    Push(c, c.eax);  // 007A5CBF push eax
    CallAt(c, 0x007942F0, 0x007A5CC5);  // 007A5CC0 call 0x007942F0
    c.eax = R32(c.eax);  // 007A5CC5 mov eax, [eax]
    Push(c, c.eax);  // 007A5CC7 push eax
    CallAt(c, R32(0x922540u), 0x007A5CCE);  // 007A5CC8 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 007A5CCE add esp, 0x08
    c.ecx = c.esp;  // 007A5CD1 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 007A5CD3 mov [esp+0x08], esp
    Push(c, 0x8233DCu);  // 007A5CD7 push 0x8233DC
    CallAt(c, 0x0011EB50, 0x007A5CE1);  // 007A5CDC call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 007A5CE1 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 007A5CE5 push ecx
    CallAt(c, 0x007942F0, 0x007A5CEB);  // 007A5CE6 call 0x007942F0
    c.eax = R32(c.eax);  // 007A5CEB mov eax, [eax]
    Push(c, c.eax);  // 007A5CED push eax
    CallAt(c, R32(0x922540u), 0x007A5CF4);  // 007A5CEE call [0x00922540]
    c.esp = c.esp + 0x8u;  // 007A5CF4 add esp, 0x08
    c.ecx = c.esp;  // 007A5CF7 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 007A5CF9 mov [esp+0x08], esp
    Push(c, 0x8233CCu);  // 007A5CFD push 0x8233CC
    CallAt(c, 0x0011EB50, 0x007A5D07);  // 007A5D02 call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 007A5D07 lea edx, [esp+0x08]
    Push(c, c.edx);  // 007A5D0B push edx
    CallAt(c, 0x007942F0, 0x007A5D11);  // 007A5D0C call 0x007942F0
    c.eax = R32(c.eax);  // 007A5D11 mov eax, [eax]
    Push(c, c.eax);  // 007A5D13 push eax
    CallAt(c, R32(0x922540u), 0x007A5D1A);  // 007A5D14 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 007A5D1A add esp, 0x08
    c.ecx = c.esp;  // 007A5D1D mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 007A5D1F mov [esp+0x08], esp
    Push(c, 0x8233BCu);  // 007A5D23 push 0x8233BC
    CallAt(c, 0x0011EB50, 0x007A5D2D);  // 007A5D28 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 007A5D2D lea eax, [esp+0x08]
    Push(c, c.eax);  // 007A5D31 push eax
    CallAt(c, 0x007942F0, 0x007A5D37);  // 007A5D32 call 0x007942F0
    c.eax = R32(c.eax);  // 007A5D37 mov eax, [eax]
    Push(c, c.eax);  // 007A5D39 push eax
    CallAt(c, R32(0x922540u), 0x007A5D40);  // 007A5D3A call [0x00922540]
    c.esp = c.esp + 0x8u;  // 007A5D40 add esp, 0x08
    c.ecx = c.esp;  // 007A5D43 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 007A5D45 mov [esp+0x08], esp
    Push(c, 0x8233ACu);  // 007A5D49 push 0x8233AC
    CallAt(c, 0x0011EB50, 0x007A5D53);  // 007A5D4E call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 007A5D53 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 007A5D57 push ecx
    CallAt(c, 0x007942F0, 0x007A5D5D);  // 007A5D58 call 0x007942F0
    c.eax = R32(c.eax);  // 007A5D5D mov eax, [eax]
    Push(c, c.eax);  // 007A5D5F push eax
    CallAt(c, R32(0x922540u), 0x007A5D66);  // 007A5D60 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 007A5D66 add esp, 0x08
    c.ecx = c.esp;  // 007A5D69 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 007A5D6B mov [esp+0x08], esp
    Push(c, 0x82339Cu);  // 007A5D6F push 0x82339C
    CallAt(c, 0x0011EB50, 0x007A5D79);  // 007A5D74 call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 007A5D79 lea edx, [esp+0x08]
    Push(c, c.edx);  // 007A5D7D push edx
    CallAt(c, 0x007942F0, 0x007A5D83);  // 007A5D7E call 0x007942F0
    c.eax = R32(c.eax);  // 007A5D83 mov eax, [eax]
    Push(c, c.eax);  // 007A5D85 push eax
    CallAt(c, R32(0x922540u), 0x007A5D8C);  // 007A5D86 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 007A5D8C add esp, 0x08
    c.ecx = c.esp;  // 007A5D8F mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 007A5D91 mov [esp+0x08], esp
    Push(c, 0x82338Cu);  // 007A5D95 push 0x82338C
    CallAt(c, 0x0011EB50, 0x007A5D9F);  // 007A5D9A call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 007A5D9F lea eax, [esp+0x08]
    Push(c, c.eax);  // 007A5DA3 push eax
    CallAt(c, 0x007942F0, 0x007A5DA9);  // 007A5DA4 call 0x007942F0
    c.eax = R32(c.eax);  // 007A5DA9 mov eax, [eax]
    Push(c, c.eax);  // 007A5DAB push eax
    CallAt(c, R32(0x922540u), 0x007A5DB2);  // 007A5DAC call [0x00922540]
    c.esp = c.esp + 0x8u;  // 007A5DB2 add esp, 0x08
    c.ecx = c.esp;  // 007A5DB5 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 007A5DB7 mov [esp+0x08], esp
    Push(c, 0x82337Cu);  // 007A5DBB push 0x82337C
    CallAt(c, 0x0011EB50, 0x007A5DC5);  // 007A5DC0 call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 007A5DC5 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 007A5DC9 push ecx
    CallAt(c, 0x007942F0, 0x007A5DCF);  // 007A5DCA call 0x007942F0
    c.eax = R32(c.eax);  // 007A5DCF mov eax, [eax]
    Push(c, c.eax);  // 007A5DD1 push eax
    CallAt(c, R32(0x922540u), 0x007A5DD8);  // 007A5DD2 call [0x00922540]
    c.edx = R32(0x9220D8u);  // 007A5DD8 mov edx, [0x009220D8]
    W32(c.edx + 0x910u, 0x1u);  // 007A5DDE mov dword ptr [edx+0x910], 0x01
    c.eax = R32(0x9220D8u);  // 007A5DE8 mov eax, [0x009220D8]
    c.esp = c.esp + 0xCu;  // 007A5DED add esp, 0x0C
    if (c.eax != 0) {  // 007A5DF2 jz 0x007A5DF9
        c.ecx = c.eax + 0x4u;  // 007A5DF4 lea ecx, [eax+0x04]
        goto loc_007A5DFB;  // 007A5DF7 jmp 0x007A5DFB
    }
    c.ecx = 0u;  // 007A5DF9 xor ecx, ecx
loc_007A5DFB:
    Push(c, c.ecx);  // 007A5DFB push ecx
    c.eax = c.esp;  // 007A5DFC mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 007A5DFE mov [esp+0x08], esp
    Push(c, c.ecx);  // 007A5E02 push ecx
    W32(c.eax, 0x3u);  // 007A5E03 mov dword ptr [eax], 0x03
    c.ecx = R32(c.ecx);  // 007A5E09 mov ecx, [ecx]
    c.eax = c.esp;  // 007A5E0B mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 007A5E0D mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 007A5E11 mov [eax], ecx
    CallAt(c, 0x001A9BF0, 0x007A5E18);  // 007A5E13 call 0x001A9BF0
    c.esp = c.esp + 0x4u;  // 007A5E18 add esp, 0x04
    W32(c.esp + 0x8u, c.esp);  // 007A5E1B mov [esp+0x08], esp
    c.eax = c.esp;  // 007A5E1F mov eax, esp
    Push(c, c.ecx);  // 007A5E21 push ecx
    c.ecx = c.esp;  // 007A5E22 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 007A5E24 mov [esp+0x0C], esp
    Push(c, 0x822F08u);  // 007A5E28 push 0x822F08
    W32(c.eax, 0x1u);  // 007A5E2D mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x007A5E38);  // 007A5E33 call 0x0011EB50
    CallAt(c, 0x007950B0, 0x007A5E3D);  // 007A5E38 call 0x007950B0
    c.esp = c.esp + 0x4u;  // 007A5E3D add esp, 0x04
    W32(c.esp + 0x8u, c.esp);  // 007A5E40 mov [esp+0x08], esp
    c.eax = c.esp;  // 007A5E44 mov eax, esp
    Push(c, c.ecx);  // 007A5E46 push ecx
    c.ecx = c.esp;  // 007A5E47 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 007A5E49 mov [esp+0x0C], esp
    Push(c, 0x8226E0u);  // 007A5E4D push 0x8226E0
    W32(c.eax, 0x1u);  // 007A5E52 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x007A5E5D);  // 007A5E58 call 0x0011EB50
    CallAt(c, 0x007950B0, 0x007A5E62);  // 007A5E5D call 0x007950B0
    c.esp = c.esp + 0x4u;  // 007A5E62 add esp, 0x04
    c.ecx = c.esp;  // 007A5E65 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 007A5E67 mov [esp+0x08], esp
    Push(c, 0x822484u);  // 007A5E6B push 0x822484
    CallAt(c, 0x0011EB50, 0x007A5E75);  // 007A5E70 call 0x0011EB50
    CallAt(c, 0x00182670, 0x007A5E7A);  // 007A5E75 call 0x00182670
    Push(c, 0x823280u);  // 007A5E7A push 0x823280
    Push(c, 0x83C35Cu);  // 007A5E7F push 0x83C35C
    CallAt(c, R32(0x9222E4u), 0x007A5E8A);  // 007A5E84 call [0x009222E4]
    Push(c, 0x45FD2000u);  // 007A5E8A push 0x45FD2000
    Push(c, 0x44480000u);  // 007A5E8F push 0x44480000
    CallAt(c, R32(0x922A08u), 0x007A5E9A);  // 007A5E94 call [0x00922A08]
    Push(c, 0x3F0F9DB2u);  // 007A5E9A push 0x3F0F9DB2
    Push(c, 0x3F0D9168u);  // 007A5E9F push 0x3F0D9168
    Push(c, 0x3F0872B0u);  // 007A5EA4 push 0x3F0872B0
    CallAt(c, R32(0x922A10u), 0x007A5EAF);  // 007A5EA9 call [0x00922A10]
    c.eax = R32(0x9220D8u);  // 007A5EAF mov eax, [0x009220D8]
    c.esp = c.esp + 0x20u;  // 007A5EB4 add esp, 0x20
    if (c.eax != 0) {  // 007A5EB9 jz 0x007A5EC0
        c.eax = c.eax + 0x4u;  // 007A5EBB add eax, 0x04
        goto loc_007A5EC2;  // 007A5EBE jmp 0x007A5EC2
    }
    c.eax = 0u;  // 007A5EC0 xor eax, eax
loc_007A5EC2:
    c.esi = R32(c.eax);  // 007A5EC2 mov esi, [eax]
    Push(c, 0xCu);  // 007A5EC4 push 0x0C
    CallAt(c, R32(0x922928u), 0x007A5ECC);  // 007A5EC6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A5ECC add esp, 0x04
    if (c.eax != 0) {  // 007A5ED1 jz 0x007A5EE5
        W32(c.eax, 0x7F5BA0u);  // 007A5ED3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x798530u);  // 007A5ED9 mov dword ptr [eax+0x04], 0x798530
        W32(c.eax + 0x8u, c.esi);  // 007A5EE0 mov [eax+0x08], esi
        goto loc_007A5EE7;  // 007A5EE3 jmp 0x007A5EE7
    }
    c.eax = 0u;  // 007A5EE5 xor eax, eax
loc_007A5EE7:
    Push(c, 0x0u);  // 007A5EE7 push 0x00
    Push(c, c.eax);  // 007A5EE9 push eax
    Push(c, c.esi);  // 007A5EEA push esi
    Push(c, 0x0u);  // 007A5EEB push 0x00
    Push(c, 0x0u);  // 007A5EED push 0x00
    Push(c, 0x0u);  // 007A5EEF push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A5EF7);  // 007A5EF1 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 007A5EF7 add esp, 0x14
    c.ecx = c.esp;  // 007A5EFA mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 007A5EFC mov [esp+0x08], esp
    Push(c, 0x8227A4u);  // 007A5F00 push 0x8227A4
    CallAt(c, 0x0011EB50, 0x007A5F0A);  // 007A5F05 call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 007A5F0A lea edx, [esp+0x08]
    Push(c, c.edx);  // 007A5F0E push edx
    CallAt(c, 0x007942F0, 0x007A5F14);  // 007A5F0F call 0x007942F0
    c.ecx = R32(c.esp + 0xCu);  // 007A5F14 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 007A5F18 add esp, 0x04
    c.eax = c.esp;  // 007A5F1B mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 007A5F1D mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 007A5F21 mov [eax], ecx
    CallAt(c, 0x0019B830, 0x007A5F28);  // 007A5F23 call 0x0019B830
    c.ecx = R32(c.esp + 0x10u);  // 007A5F28 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 007A5F2C add esp, 0x04
    W32(c.fs_base, c.ecx);  // 007A5F2F mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007A5F36 pop esi
    c.esp = c.esp + 0x14u;  // 007A5F37 add esp, 0x14
    return Ret(c);  // 007A5F3A ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00795150) { decomp::BroLvl_drageeth_ScrWait_NotifyName_GetAIAll_death(ctx); }
DECOMP_FUNC(007980C0) { decomp::BroLvl_drageeth_GetAIAll_DynArray_Resize_all_are_dead(ctx); }
DECOMP_FUNC(0079A2C0) { decomp::BroLvl_dragons_teeth_IntroIgc(ctx); }
DECOMP_FUNC(0079BB70) { decomp::BroLvl_drageeth_FlakDeath_79BB70(ctx); }
DECOMP_FUNC(007A5A60) { decomp::BroLvl_drageeth_Start_StartThread_ent_DRAGEETH_Etc(ctx); }
