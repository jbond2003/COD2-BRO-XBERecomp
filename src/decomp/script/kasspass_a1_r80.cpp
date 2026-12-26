// script / KASSPASS mission section, agent 1 round 80: kasspass level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// BroLvl_kasserine_pass_Wait_4F3B00 (004F3B00): a piece of FUN_004f39e0 (+0x120); the texts script_origin, script_model, tankdeadguys; calls Scr_Wait, Scr_StartThread_ent_vec_vec_f_PROLOGUE, ScriptString_FromText, ScriptString_Release; the script interface's 0x922B20, 0x922268, 0x922520, 0x9222F0, 0x922BA4, 0x9225F0, 0x9224C0, 0x922214, 0x922540; an SEH frame
void BroLvl_kasserine_pass_Wait_4F3B00(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.eax = R32(c.fs_base);  // 004F3B00 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004F3B06 push 0xFFFFFFFF
    Push(c, 0x3464DEu);  // 004F3B08 push 0x3464DE
    Push(c, c.eax);  // 004F3B0D push eax
    W32(c.fs_base, c.esp);  // 004F3B0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 004F3B15 sub esp, 0x1C
    Push(c, c.esi);  // 004F3B18 push esi
    c.esi = R32(c.esp + 0x88u);  // 004F3B19 mov esi, [esp+0x88]
    ua = c.esi; ub = 0x4u;
    Push(c, c.edi);  // 004F3B23 push edi
    if (ua < ub) {  // 004F3B24 jnb 0x004F3B2F
        c.eax = c.esi + c.esi * 4;  // 004F3B26 lea eax, [esi+esi*4]
        c.eax = c.esp + c.eax * 4 + 0x3Cu;  // 004F3B29 lea eax, [esp+eax*4+0x3C]
        goto loc_004F3B33;  // 004F3B2D jmp 0x004F3B33
    }
    c.eax = c.esp + 0x78u;  // 004F3B2F lea eax, [esp+0x78]
loc_004F3B33:
    c.eax = R32(c.eax + 0x10u);  // 004F3B33 mov eax, [eax+0x10]
    W32(c.esp + 0x8Cu, c.eax);  // 004F3B36 mov [esp+0x8C], eax
    LoadSS(c, 0, R32(c.esp + 0x8Cu));  // 004F3B3D movss xmm0, dword ptr [esp+0x8C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 004F3B4D lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004F3B7A;  // 004F3B51 jnp 0x004F3B7A
    if (c.esi < 0x4u) {  // 004F3B56 jnb 0x004F3B61
        c.eax = c.esi + c.esi * 4;  // 004F3B58 lea eax, [esi+esi*4]
        c.eax = c.esp + c.eax * 4 + 0x3Cu;  // 004F3B5B lea eax, [esp+eax*4+0x3C]
        goto loc_004F3B65;  // 004F3B5F jmp 0x004F3B65
    }
    c.eax = c.esp + 0x78u;  // 004F3B61 lea eax, [esp+0x78]
loc_004F3B65:
    c.ecx = R32(c.eax + 0x10u);  // 004F3B65 mov ecx, [eax+0x10]
    c.edx = c.ecx;  // 004F3B68 mov edx, ecx
    Push(c, c.edx);  // 004F3B6A push edx
    W32(c.esp + 0x90u, c.ecx);  // 004F3B6B mov [esp+0x90], ecx
    CallAt(c, 0x0011E4F0, 0x004F3B77);  // 004F3B72 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004F3B77 add esp, 0x04
loc_004F3B7A:
    if (c.esi < 0x4u) {  // 004F3B7D jnb 0x004F3B88
        c.eax = c.esi + c.esi * 4;  // 004F3B7F lea eax, [esi+esi*4]
        c.eax = c.esp + c.eax * 4 + 0x3Cu;  // 004F3B82 lea eax, [esp+eax*4+0x3C]
        goto loc_004F3B8C;  // 004F3B86 jmp 0x004F3B8C
    }
    c.eax = c.esp + 0x78u;  // 004F3B88 lea eax, [esp+0x78]
loc_004F3B8C:
    c.eax = R32(c.eax + 0xCu);  // 004F3B8C mov eax, [eax+0x0C]
    if (c.eax != 0) goto loc_004F3C69;  // 004F3B91 jnz 0x004F3C69
    c.eax = R32(0x921DD0u);  // 004F3B97 mov eax, [0x00921DD0]
    Push(c, c.eax);  // 004F3B9C push eax
    c.ecx = c.esp + 0x1Cu;  // 004F3B9D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004F3BA1 push ecx
    CallAt(c, R32(0x922B20u), 0x004F3BA8);  // 004F3BA2 call [0x00922B20]
    c.edx = R32(c.eax);  // 004F3BA8 mov edx, [eax]
    W32(c.esp + 0x14u, c.edx);  // 004F3BAA mov [esp+0x14], edx
    c.ecx = R32(c.eax + 0x4u);  // 004F3BAE mov ecx, [eax+0x04]
    W32(c.esp + 0x18u, c.ecx);  // 004F3BB1 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x8u);  // 004F3BB5 mov edx, [eax+0x08]
    c.eax = c.esp + 0x9Cu;  // 004F3BB8 lea eax, [esp+0x9C]
    Push(c, c.eax);  // 004F3BBF push eax
    c.ecx = c.esp + 0x18u;  // 004F3BC0 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004F3BC4 push ecx
    W32(c.esp + 0x24u, c.edx);  // 004F3BC5 mov [esp+0x24], edx
    CallAt(c, R32(0x922268u), 0x004F3BCF);  // 004F3BC9 call [0x00922268]
    x87_push(c, double(F(0x83F154u)));  // 004F3BCF fld [0x0083F154]
    c.esp = c.esp + 0x10u;  // 004F3BD5 add esp, 0x10
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004F3BD8 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004F3BDA fstp st0
    if (da > db) goto loc_004F3C69;  // 004F3BDC jnbe 0x004F3C69
    if (c.esi < 0x4u) {  // 004F3BE5 jnb 0x004F3BF0
        c.eax = c.esi + c.esi * 4;  // 004F3BE7 lea eax, [esi+esi*4]
        c.eax = c.esp + c.eax * 4 + 0x3Cu;  // 004F3BEA lea eax, [esp+eax*4+0x3C]
        goto loc_004F3BF4;  // 004F3BEE jmp 0x004F3BF4
    }
    c.eax = c.esp + 0x78u;  // 004F3BF0 lea eax, [esp+0x78]
loc_004F3BF4:
    c.eax = R32(c.eax);  // 004F3BF4 mov eax, [eax]
    Push(c, 0x0u);  // 004F3BF6 push 0x00
    Push(c, c.eax);  // 004F3BF8 push eax
    CallAt(c, R32(0x922520u), 0x004F3BFF);  // 004F3BF9 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 004F3BFF add esp, 0x08
    if (c.esi < 0x4u) {  // 004F3C05 jnb 0x004F3C10
        c.ecx = c.esi + c.esi * 4;  // 004F3C07 lea ecx, [esi+esi*4]
        c.ecx = c.esp + c.ecx * 4 + 0x3Cu;  // 004F3C0A lea ecx, [esp+ecx*4+0x3C]
        goto loc_004F3C14;  // 004F3C0E jmp 0x004F3C14
    }
    c.ecx = c.esp + 0x78u;  // 004F3C10 lea ecx, [esp+0x78]
loc_004F3C14:
    c.xmm[0].f[0] = float(int32_t(R32(c.ecx + 0x4u)));  // 004F3C14 cvtsi2ss xmm0, [ecx+0x04]
    c.edx = c.esp + 0x8Cu;  // 004F3C19 lea edx, [esp+0x8C]
    Push(c, c.edx);  // 004F3C20 push edx
    c.ecx = c.esp + 0xA4u;  // 004F3C21 lea ecx, [esp+0xA4]
    Push(c, c.ecx);  // 004F3C28 push ecx
    c.edx = c.esp + 0x9Cu;  // 004F3C29 lea edx, [esp+0x9C]
    Push(c, c.edx);  // 004F3C30 push edx
    Push(c, c.ecx);  // 004F3C31 push ecx
    c.ecx = c.esp;  // 004F3C32 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 004F3C34 mov [esp+0x18], esp
    Push(c, 0x4EDAE0u);  // 004F3C38 push 0x4EDAE0
    Push(c, 0x0u);  // 004F3C3D push 0x00
    Push(c, 0x0u);  // 004F3C3F push 0x00
    Push(c, 0x0u);  // 004F3C41 push 0x00
    Push(c, 0x0u);  // 004F3C43 push 0x00
    W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 004F3C45 movss [esp+0xB0], xmm0
    W32(c.ecx, c.eax);  // 004F3C4E mov [ecx], eax
    CallAt(c, 0x0045B670, 0x004F3C55);  // 004F3C50 call 0x0045B670
    c.esp = c.esp + 0x24u;  // 004F3C55 add esp, 0x24
    c.ecx = R32(c.esp + 0x24u);  // 004F3C58 mov ecx, [esp+0x24]
    W32(c.fs_base, c.ecx);  // 004F3C5C mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 004F3C63 pop edi
    c.esi = Pop(c);  // 004F3C64 pop esi
    c.esp = c.esp + 0x28u;  // 004F3C65 add esp, 0x28
    return Ret(c);  // 004F3C68 ret
loc_004F3C69:
    Push(c, 0x83AB88u);  // 004F3C69 push 0x83AB88
    c.ecx = c.esp + 0x90u;  // 004F3C6E lea ecx, [esp+0x90]
    CallAt(c, 0x0011EB50, 0x004F3C7A);  // 004F3C75 call 0x0011EB50
    Push(c, 0x0u);  // 004F3C7A push 0x00
    c.eax = c.esp + 0x98u;  // 004F3C7C lea eax, [esp+0x98]
    Push(c, c.eax);  // 004F3C83 push eax
    c.ecx = c.esp + 0x94u;  // 004F3C84 lea ecx, [esp+0x94]
    Push(c, c.ecx);  // 004F3C8B push ecx
    W32(c.esp + 0x38u, 0x0u);  // 004F3C8C mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x9222F0u), 0x004F3C9A);  // 004F3C94 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 004F3C9A add esp, 0x0C
    c.ecx = c.esp + 0x8Cu;  // 004F3C9D lea ecx, [esp+0x8C]
    c.edi = c.eax;  // 004F3CA4 mov edi, eax
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 004F3CA6 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F3CB3);  // 004F3CAE call 0x0011D640
    c.eax = R32(c.esp + 0xA0u);  // 004F3CB3 mov eax, [esp+0xA0]
    c.ecx = R32(c.esp + 0xA4u);  // 004F3CBA mov ecx, [esp+0xA4]
    c.esp = c.esp - 0xCu;  // 004F3CC1 sub esp, 0x0C
    c.edx = c.esp;  // 004F3CC4 mov edx, esp
    W32(c.edx, c.eax);  // 004F3CC6 mov [edx], eax
    c.eax = R32(c.esp + 0xB4u);  // 004F3CC8 mov eax, [esp+0xB4]
    W32(c.edx + 0x4u, c.ecx);  // 004F3CCF mov [edx+0x04], ecx
    Push(c, c.edi);  // 004F3CD2 push edi
    W32(c.edx + 0x8u, c.eax);  // 004F3CD3 mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x004F3CDC);  // 004F3CD6 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 004F3CDC add esp, 0x10
    Push(c, 0x83AB98u);  // 004F3CDF push 0x83AB98
    c.ecx = c.esp + 0x90u;  // 004F3CE4 lea ecx, [esp+0x90]
    CallAt(c, 0x0011EB50, 0x004F3CF0);  // 004F3CEB call 0x0011EB50
    LoadSS(c, 0, R32(c.esp + 0x9Cu));  // 004F3CF0 movss xmm0, dword ptr [esp+0x9C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBE8u);  // 004F3CF9 subss xmm0, [0x0083EBE8]
    LoadSS(c, 1, R32(c.esp + 0x98u));  // 004F3D01 movss xmm1, dword ptr [esp+0x98]
    LoadSS(c, 2, R32(c.esp + 0x94u));  // 004F3D0A movss xmm2, dword ptr [esp+0x94]
    Push(c, 0x0u);  // 004F3D13 push 0x00
    c.ecx = c.esp + 0x10u;  // 004F3D15 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004F3D19 push ecx
    c.edx = c.esp + 0x94u;  // 004F3D1A lea edx, [esp+0x94]
    Push(c, c.edx);  // 004F3D21 push edx
    W32(c.esp + 0x38u, 0x1u);  // 004F3D22 mov dword ptr [esp+0x38], 0x01
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 004F3D2A movss [esp+0x18], xmm2
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 004F3D30 movss [esp+0x1C], xmm1
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004F3D36 movss [esp+0x20], xmm0
    CallAt(c, R32(0x9222F0u), 0x004F3D42);  // 004F3D3C call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 004F3D42 add esp, 0x0C
    c.ecx = c.esp + 0x8Cu;  // 004F3D45 lea ecx, [esp+0x8C]
    c.edi = c.eax;  // 004F3D4C mov edi, eax
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 004F3D4E mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F3D5B);  // 004F3D56 call 0x0011D640
    c.ecx = R32(c.esp + 0xA0u);  // 004F3D5B mov ecx, [esp+0xA0]
    c.edx = R32(c.esp + 0xA4u);  // 004F3D62 mov edx, [esp+0xA4]
    c.esp = c.esp - 0xCu;  // 004F3D69 sub esp, 0x0C
    c.eax = c.esp;  // 004F3D6C mov eax, esp
    W32(c.eax, c.ecx);  // 004F3D6E mov [eax], ecx
    c.ecx = R32(c.esp + 0xB4u);  // 004F3D70 mov ecx, [esp+0xB4]
    W32(c.eax + 0x4u, c.edx);  // 004F3D77 mov [eax+0x04], edx
    Push(c, c.edi);  // 004F3D7A push edi
    W32(c.eax + 0x8u, c.ecx);  // 004F3D7B mov [eax+0x08], ecx
    CallAt(c, R32(0x922BA4u), 0x004F3D84);  // 004F3D7E call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 004F3D84 add esp, 0x10
    Push(c, 0x7F4960u);  // 004F3D87 push 0x7F4960
    c.ecx = c.esp + 0x90u;  // 004F3D8C lea ecx, [esp+0x90]
    CallAt(c, 0x0011EB50, 0x004F3D98);  // 004F3D93 call 0x0011EB50
    c.edx = c.esp + 0x8Cu;  // 004F3D98 lea edx, [esp+0x8C]
    Push(c, c.edx);  // 004F3D9F push edx
    Push(c, c.edi);  // 004F3DA0 push edi
    W32(c.esp + 0x34u, 0x2u);  // 004F3DA1 mov dword ptr [esp+0x34], 0x02
    CallAt(c, R32(0x9225F0u), 0x004F3DAF);  // 004F3DA9 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 004F3DAF add esp, 0x08
    c.ecx = c.esp + 0x8Cu;  // 004F3DB2 lea ecx, [esp+0x8C]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 004F3DB9 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F3DC6);  // 004F3DC1 call 0x0011D640
    c.eax = R32(0x8CD1ACu);  // 004F3DC6 mov eax, [0x008CD1AC]
    c.ecx = R32(0x8CD1A0u);  // 004F3DCB mov ecx, [0x008CD1A0]
    c.edx = R32(0x8CD194u);  // 004F3DD1 mov edx, [0x008CD194]
    W32(c.esp + 0x44u, c.eax);  // 004F3DD7 mov [esp+0x44], eax
    W32(c.esp + 0x58u, c.ecx);  // 004F3DDB mov [esp+0x58], ecx
    W32(c.esp + 0x6Cu, c.edx);  // 004F3DDF mov [esp+0x6C], edx
    if (c.esi < 0x4u) {  // 004F3DE6 jnb 0x004F3DF1
        c.eax = c.esi + c.esi * 4;  // 004F3DE8 lea eax, [esi+esi*4]
        c.eax = c.esp + c.eax * 4 + 0x3Cu;  // 004F3DEB lea eax, [esp+eax*4+0x3C]
        goto loc_004F3DF5;  // 004F3DEF jmp 0x004F3DF5
    }
    c.eax = c.esp + 0x78u;  // 004F3DF1 lea eax, [esp+0x78]
loc_004F3DF5:
    c.eax = R32(c.eax + 0x8u);  // 004F3DF5 mov eax, [eax+0x08]
    Push(c, c.eax);  // 004F3DF8 push eax
    c.ecx = c.esp + 0xA4u;  // 004F3DF9 lea ecx, [esp+0xA4]
    Push(c, c.ecx);  // 004F3E00 push ecx
    c.edx = c.esp + 0x9Cu;  // 004F3E01 lea edx, [esp+0x9C]
    Push(c, c.edx);  // 004F3E08 push edx
    Push(c, 0xE2EA7DCEu);  // 004F3E09 push 0xE2EA7DCE
    Push(c, c.edi);  // 004F3E0E push edi
    CallAt(c, R32(0x9224C0u), 0x004F3E15);  // 004F3E0F call [0x009224C0]
    Push(c, 0x41A00000u);  // 004F3E15 push 0x41A00000
    CallAt(c, 0x0011E4F0, 0x004F3E1F);  // 004F3E1A call 0x0011E4F0
    Push(c, c.edi);  // 004F3E1F push edi
    CallAt(c, R32(0x922214u), 0x004F3E26);  // 004F3E20 call [0x00922214]
    c.esp = c.esp + 0x1Cu;  // 004F3E26 add esp, 0x1C
    if (c.eax != 0) {  // 004F3E2B jz 0x004F3E37
        Push(c, c.edi);  // 004F3E2D push edi
        CallAt(c, R32(0x922540u), 0x004F3E34);  // 004F3E2E call [0x00922540]
        c.esp = c.esp + 0x4u;  // 004F3E34 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x24u);  // 004F3E37 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 004F3E3B pop edi
    W32(c.fs_base, c.ecx);  // 004F3E3C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004F3E43 pop esi
    c.esp = c.esp + 0x28u;  // 004F3E44 add esp, 0x28
    return Ret(c);  // 004F3E47 ret
}

// BroLvl_kasserine_pass_Event4SpawnHassler_WaitNotify_501B10 (00501B10): the texts e4_engineer_spawn, targetname, e4_hassler_start, finished spawning, Sgt. Hassler, e4_Engineer_1; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, ScriptString_Copy, DynArray_PushBack; the script interface's 0x9221C4, 0x9221CC, 0x922520, 0x922D2C, 0x922B54, 0x922688, 0x922928, 0x92216C, 0x922DF4; an SEH frame
void BroLvl_kasserine_pass_Event4SpawnHassler_WaitNotify_501B10(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00501B10 push 0xFFFFFFFF
    Push(c, 0x347238u);  // 00501B12 push 0x347238
    c.eax = R32(c.fs_base);  // 00501B17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00501B1D push eax
    W32(c.fs_base, c.esp);  // 00501B1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00501B25 sub esp, 0x0C
    Push(c, c.esi);  // 00501B28 push esi
    Push(c, c.edi);  // 00501B29 push edi
    Push(c, 0x800D60u);  // 00501B2A push 0x800D60
    c.ecx = c.esp + 0xCu;  // 00501B2F lea ecx, [esp+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 00501B33 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011EB50, 0x00501B40);  // 00501B3B call 0x0011EB50
    Push(c, 0x0u);  // 00501B40 push 0x00
    Push(c, 0x0u);  // 00501B42 push 0x00
    Push(c, 0x0u);  // 00501B44 push 0x00
    c.eax = c.esp + 0x14u;  // 00501B46 lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00501B4A push 0xD786B4C
    Push(c, c.eax);  // 00501B4F push eax
    W32(c.esp + 0x30u, 0x0u);  // 00501B50 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221C4u), 0x00501B5E);  // 00501B58 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00501B5E or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00501B61 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00501B64 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00501B68 mov esi, eax
    W32(c.esp + 0x1Cu, c.edi);  // 00501B6A mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x00501B73);  // 00501B6E call 0x0011D640
    Push(c, 0x82DDA8u);  // 00501B73 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00501B78 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00501B81);  // 00501B7C call 0x0011EB50
    Push(c, 0x800D4Cu);  // 00501B81 push 0x800D4C
    c.ecx = c.esp + 0xCu;  // 00501B86 lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, 0x1u);  // 00501B8A mov dword ptr [esp+0x20], 0x01
    CallAt(c, 0x0011EB50, 0x00501B97);  // 00501B92 call 0x0011EB50
    Push(c, 0x0u);  // 00501B97 push 0x00
    Push(c, 0x0u);  // 00501B99 push 0x00
    c.ecx = c.esp + 0x14u;  // 00501B9B lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00501B9F push ecx
    c.edx = c.esp + 0x14u;  // 00501BA0 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00501BA4 push edx
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 00501BA5 mov byte ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x9221CCu), 0x00501BB0);  // 00501BAA call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00501BB0 add esp, 0x10
    if (c.eax == c.edi) {  // 00501BB5 jnz 0x00501BB9
        c.eax = 0u;  // 00501BB7 xor eax, eax
    }
    c.ecx = c.esp + 0x8u;  // 00501BB9 lea ecx, [esp+0x08]
    W32(c.esp + 0x10u, c.eax);  // 00501BBD mov [esp+0x10], eax
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 00501BC1 mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D640, 0x00501BCB);  // 00501BC6 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00501BCB lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.edi);  // 00501BCF mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x00501BD8);  // 00501BD3 call 0x0011D640
    Push(c, 0x0u);  // 00501BD8 push 0x00
    Push(c, c.esi);  // 00501BDA push esi
    CallAt(c, R32(0x922520u), 0x00501BE1);  // 00501BDB call [0x00922520]
    c.ecx = R32(0x921DBCu);  // 00501BE1 mov ecx, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 00501BE7 add esp, 0x08
    W32(c.ecx + 0x848u, c.eax);  // 00501BEA mov [ecx+0x848], eax
    c.edx = R32(0x921DBCu);  // 00501BF0 mov edx, [0x00921DBC]
    Push(c, 0x7F6000u);  // 00501BF6 push 0x7F6000
    Push(c, c.ecx);  // 00501BFB push ecx
    c.ecx = R32(c.edx + 0x848u);  // 00501BFC mov ecx, [edx+0x848]
    c.eax = c.esp;  // 00501C02 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00501C04 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 00501C08 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00501C0F);  // 00501C0A call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00501C0F add esp, 0x08
    Push(c, 0x800D3Cu);  // 00501C12 push 0x800D3C
    c.ecx = c.esp + 0x10u;  // 00501C17 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00501C20);  // 00501C1B call 0x0011EB50
    c.esi = R32(0x921DBCu);  // 00501C20 mov esi, [0x00921DBC]
    Push(c, c.ecx);  // 00501C26 push ecx
    c.edx = c.esp + 0x10u;  // 00501C27 lea edx, [esp+0x10]
    c.ecx = c.esp;  // 00501C2B mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00501C2D mov [esp+0x0C], esp
    Push(c, c.edx);  // 00501C31 push edx
    W32(c.esp + 0x24u, 0x3u);  // 00501C32 mov dword ptr [esp+0x24], 0x03
    c.esi = c.esi + 0x848u;  // 00501C3A add esi, 0x848
    CallAt(c, 0x0011D5E0, 0x00501C45);  // 00501C40 call 0x0011D5E0
    c.eax = R32(c.esi);  // 00501C45 mov eax, [esi]
    Push(c, c.eax);  // 00501C47 push eax
    CallAt(c, R32(0x922D2Cu), 0x00501C4E);  // 00501C48 call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 00501C4E add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00501C51 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.edi);  // 00501C55 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x00501C5E);  // 00501C59 call 0x0011D640
    Push(c, 0x800D2Cu);  // 00501C5E push 0x800D2C
    c.ecx = c.esp + 0x10u;  // 00501C63 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00501C6C);  // 00501C67 call 0x0011EB50
    c.esi = R32(0x921DBCu);  // 00501C6C mov esi, [0x00921DBC]
    Push(c, c.ecx);  // 00501C72 push ecx
    c.edx = c.esp + 0x10u;  // 00501C73 lea edx, [esp+0x10]
    c.ecx = c.esp;  // 00501C77 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00501C79 mov [esp+0x0C], esp
    Push(c, c.edx);  // 00501C7D push edx
    W32(c.esp + 0x24u, 0x4u);  // 00501C7E mov dword ptr [esp+0x24], 0x04
    c.esi = c.esi + 0x848u;  // 00501C86 add esi, 0x848
    CallAt(c, 0x0011D5E0, 0x00501C91);  // 00501C8C call 0x0011D5E0
    c.eax = R32(c.esi);  // 00501C91 mov eax, [esi]
    Push(c, c.eax);  // 00501C93 push eax
    CallAt(c, R32(0x922B54u), 0x00501C9A);  // 00501C94 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00501C9A add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00501C9D lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.edi);  // 00501CA1 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x00501CAA);  // 00501CA5 call 0x0011D640
    c.edx = R32(0x921DBCu);  // 00501CAA mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x848u);  // 00501CB0 mov eax, [edx+0x848]
    c.ecx = c.esp + 0x10u;  // 00501CB6 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00501CBA push ecx
    Push(c, c.eax);  // 00501CBB push eax
    CallAt(c, R32(0x922688u), 0x00501CC2);  // 00501CBC call [0x00922688]
    c.ecx = R32(0x921DBCu);  // 00501CC2 mov ecx, [0x00921DBC]
    c.esi = R32(c.ecx + 0x848u);  // 00501CC8 mov esi, [ecx+0x848]
    Push(c, 0xCu);  // 00501CCE push 0x0C
    CallAt(c, R32(0x922928u), 0x00501CD6);  // 00501CD0 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00501CD6 add esp, 0x0C
    if (c.eax != 0) {  // 00501CDB jz 0x00501CEF
        W32(c.eax, 0x7F5BA0u);  // 00501CDD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EDE40u);  // 00501CE3 mov dword ptr [eax+0x04], 0x4EDE40
        W32(c.eax + 0x8u, c.esi);  // 00501CEA mov [eax+0x08], esi
        goto loc_00501CF1;  // 00501CED jmp 0x00501CF1
    }
    c.eax = 0u;  // 00501CEF xor eax, eax
loc_00501CF1:
    Push(c, 0x0u);  // 00501CF1 push 0x00
    Push(c, c.eax);  // 00501CF3 push eax
    Push(c, c.esi);  // 00501CF4 push esi
    Push(c, 0x0u);  // 00501CF5 push 0x00
    Push(c, 0x0u);  // 00501CF7 push 0x00
    Push(c, 0x0u);  // 00501CF9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00501D01);  // 00501CFB call [0x0092216C]
    c.edx = R32(0x921DBCu);  // 00501D01 mov edx, [0x00921DBC]
    c.esi = R32(c.edx + 0x848u);  // 00501D07 mov esi, [edx+0x848]
    Push(c, 0xCu);  // 00501D0D push 0x0C
    CallAt(c, R32(0x922928u), 0x00501D15);  // 00501D0F call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00501D15 add esp, 0x1C
    if (c.eax != 0) {  // 00501D1A jz 0x00501D2E
        W32(c.eax, 0x7F5BA0u);  // 00501D1C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 00501D22 mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.esi);  // 00501D29 mov [eax+0x08], esi
        goto loc_00501D30;  // 00501D2C jmp 0x00501D30
    }
    c.eax = 0u;  // 00501D2E xor eax, eax
loc_00501D30:
    Push(c, 0x0u);  // 00501D30 push 0x00
    Push(c, c.eax);  // 00501D32 push eax
    Push(c, c.esi);  // 00501D33 push esi
    Push(c, 0x0u);  // 00501D34 push 0x00
    Push(c, 0x0u);  // 00501D36 push 0x00
    Push(c, 0x0u);  // 00501D38 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00501D40);  // 00501D3A call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00501D40 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x848u);  // 00501D45 mov ecx, [eax+0x848]
    Push(c, 0x3F800000u);  // 00501D4B push 0x3F800000
    Push(c, c.ecx);  // 00501D50 push ecx
    CallAt(c, R32(0x922DF4u), 0x00501D57);  // 00501D51 call [0x00922DF4]
    c.eax = R32(0x921DBCu);  // 00501D57 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x20u;  // 00501D5C add esp, 0x20
    c.edx = c.eax + 0x848u;  // 00501D5F lea edx, [eax+0x848]
    Push(c, c.edx);  // 00501D65 push edx
    c.ecx = c.eax + 0x860u;  // 00501D66 lea ecx, [eax+0x860]
    CallAt(c, 0x00015B50, 0x00501D71);  // 00501D6C call 0x00015B50
    c.eax = R32(0x921DBCu);  // 00501D71 mov eax, [0x00921DBC]
    W32(c.eax + 0x8F4u, R32(c.eax + 0x8F4u) + 1u);  // 00501D76 inc [eax+0x8F4]
    c.eax = R32(0x921DBCu);  // 00501D7C mov eax, [0x00921DBC]
    c.esi = R32(c.eax + 0x848u);  // 00501D81 mov esi, [eax+0x848]
    Push(c, 0xCu);  // 00501D87 push 0x0C
    CallAt(c, R32(0x922928u), 0x00501D8F);  // 00501D89 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00501D8F add esp, 0x04
    if (c.eax != 0) {  // 00501D94 jz 0x00501DA8
        W32(c.eax, 0x7F5BA0u);  // 00501D96 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F0CC0u);  // 00501D9C mov dword ptr [eax+0x04], 0x4F0CC0
        W32(c.eax + 0x8u, c.esi);  // 00501DA3 mov [eax+0x08], esi
        goto loc_00501DAA;  // 00501DA6 jmp 0x00501DAA
    }
    c.eax = 0u;  // 00501DA8 xor eax, eax
loc_00501DAA:
    Push(c, 0x0u);  // 00501DAA push 0x00
    Push(c, c.eax);  // 00501DAC push eax
    Push(c, c.esi);  // 00501DAD push esi
    Push(c, 0x0u);  // 00501DAE push 0x00
    Push(c, 0x0u);  // 00501DB0 push 0x00
    Push(c, 0x0u);  // 00501DB2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00501DBA);  // 00501DB4 call [0x0092216C]
    c.ecx = R32(c.esp + 0x2Cu);  // 00501DBA mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 00501DBE add esp, 0x18
    c.edi = Pop(c);  // 00501DC1 pop edi
    W32(c.fs_base, c.ecx);  // 00501DC2 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00501DC9 pop esi
    c.esp = c.esp + 0x18u;  // 00501DCA add esp, 0x18
    return Ret(c);  // 00501DCD ret
}

// BroLvl_kasserine_pass_Event1MountHalftrack_WaitNotifyLoop_508B80 (00508B80): the texts e1_mount_halftrack, trigger, player_tank; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, DynArray_Resize; the script interface's 0x922928, 0x92216C, 0x9221C4, 0x9225C0, 0x922540, 0x9221A4, 0x922360, 0x92255C, 0x92252C, 0x92281C, 0x922E0C, 0x9228C0; a loop; an SEH frame
void BroLvl_kasserine_pass_Event1MountHalftrack_WaitNotifyLoop_508B80(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00508B80 push 0xFFFFFFFF
    Push(c, 0x3478F1u);  // 00508B82 push 0x3478F1
    c.eax = R32(c.fs_base);  // 00508B87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00508B8D push eax
    W32(c.fs_base, c.esp);  // 00508B8E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00508B95 push ecx
    c.eax = R32(0x921DBCu);  // 00508B96 mov eax, [0x00921DBC]
    Push(c, c.ebx);  // 00508B9B push ebx
    Push(c, c.ebp);  // 00508B9C push ebp
    Push(c, c.esi);  // 00508B9D push esi
    c.esi = R32(c.eax + 0x984u);  // 00508B9E mov esi, [eax+0x984]
    Push(c, c.edi);  // 00508BA4 push edi
    Push(c, 0xCu);  // 00508BA5 push 0x0C
    CallAt(c, R32(0x922928u), 0x00508BAD);  // 00508BA7 call [0x00922928]
    c.ebx = 0u;  // 00508BAD xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 00508BAF add esp, 0x04
    if (c.eax != c.ebx) {  // 00508BB4 jz 0x00508BC8
        W32(c.eax, 0x7F5BA0u);  // 00508BB6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5078B0u);  // 00508BBC mov dword ptr [eax+0x04], 0x5078B0
        W32(c.eax + 0x8u, c.esi);  // 00508BC3 mov [eax+0x08], esi
        goto loc_00508BCA;  // 00508BC6 jmp 0x00508BCA
    }
    c.eax = 0u;  // 00508BC8 xor eax, eax
loc_00508BCA:
    Push(c, c.ebx);  // 00508BCA push ebx
    Push(c, c.eax);  // 00508BCB push eax
    Push(c, c.esi);  // 00508BCC push esi
    Push(c, c.ebx);  // 00508BCD push ebx
    Push(c, c.ebx);  // 00508BCE push ebx
    Push(c, c.ebx);  // 00508BCF push ebx
    CallAt(c, R32(0x92216Cu), 0x00508BD6);  // 00508BD0 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00508BD6 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00508BDB add esp, 0x18
    if (c.eax != c.ebx) {  // 00508BE0 jz 0x00508BE7
        c.eax = c.eax + 0x4u;  // 00508BE2 add eax, 0x04
        goto loc_00508BE9;  // 00508BE5 jmp 0x00508BE9
    }
    c.eax = 0u;  // 00508BE7 xor eax, eax
loc_00508BE9:
    c.esi = R32(c.eax);  // 00508BE9 mov esi, [eax]
    Push(c, 0xCu);  // 00508BEB push 0x0C
    CallAt(c, R32(0x922928u), 0x00508BF3);  // 00508BED call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00508BF3 add esp, 0x04
    if (c.eax != c.ebx) {  // 00508BF8 jz 0x00508C0C
        W32(c.eax, 0x7F5BA0u);  // 00508BFA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EFFF0u);  // 00508C00 mov dword ptr [eax+0x04], 0x4EFFF0
        W32(c.eax + 0x8u, c.esi);  // 00508C07 mov [eax+0x08], esi
        goto loc_00508C0E;  // 00508C0A jmp 0x00508C0E
    }
    c.eax = 0u;  // 00508C0C xor eax, eax
loc_00508C0E:
    Push(c, c.ebx);  // 00508C0E push ebx
    Push(c, c.eax);  // 00508C0F push eax
    Push(c, c.esi);  // 00508C10 push esi
    Push(c, c.ebx);  // 00508C11 push ebx
    Push(c, c.ebx);  // 00508C12 push ebx
    Push(c, c.ebx);  // 00508C13 push ebx
    CallAt(c, R32(0x92216Cu), 0x00508C1A);  // 00508C14 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00508C1A add esp, 0x18
    Push(c, 0x80139Cu);  // 00508C1D push 0x80139C
    c.ecx = c.esp + 0x14u;  // 00508C22 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00508C2B);  // 00508C26 call 0x0011EB50
    Push(c, c.ebx);  // 00508C2B push ebx
    Push(c, c.ebx);  // 00508C2C push ebx
    Push(c, c.ebx);  // 00508C2D push ebx
    c.ecx = c.esp + 0x1Cu;  // 00508C2E lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00508C32 push 0xD786B4C
    Push(c, c.ecx);  // 00508C37 push ecx
    W32(c.esp + 0x30u, c.ebx);  // 00508C38 mov [esp+0x30], ebx
    CallAt(c, R32(0x9221C4u), 0x00508C42);  // 00508C3C call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00508C42 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00508C45 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00508C48 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00508C4C mov esi, eax
    W32(c.esp + 0x1Cu, c.edi);  // 00508C4E mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x00508C57);  // 00508C52 call 0x0011D640
    Push(c, 0xA4A951D3u);  // 00508C57 push 0xA4A951D3
    Push(c, c.esi);  // 00508C5C push esi
    CallAt(c, R32(0x9225C0u), 0x00508C63);  // 00508C5D call [0x009225C0]
    c.esp = c.esp + 0x8u;  // 00508C63 add esp, 0x08
    Push(c, 0x83AA58u);  // 00508C66 push 0x83AA58
    Push(c, c.ecx);  // 00508C6B push ecx
    c.eax = c.esp;  // 00508C6C mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00508C6E mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 00508C72 mov [eax], esi
    CallAt(c, 0x0011E750, 0x00508C79);  // 00508C74 call 0x0011E750
    Push(c, c.esi);  // 00508C79 push esi
    CallAt(c, R32(0x922540u), 0x00508C80);  // 00508C7A call [0x00922540]
    c.eax = R32(0x921DBCu);  // 00508C80 mov eax, [0x00921DBC]
    c.esp = c.esp + 0xCu;  // 00508C85 add esp, 0x0C
    if (c.eax != c.ebx) {  // 00508C8A jz 0x00508C91
        c.eax = c.eax + 0x4u;  // 00508C8C add eax, 0x04
        goto loc_00508C93;  // 00508C8F jmp 0x00508C93
    }
    c.eax = 0u;  // 00508C91 xor eax, eax
loc_00508C93:
    c.eax = R32(c.eax);  // 00508C93 mov eax, [eax]
    Push(c, 0x17A20E1u);  // 00508C95 push 0x17A20E1
    Push(c, c.eax);  // 00508C9A push eax
    CallAt(c, R32(0x9221A4u), 0x00508CA1);  // 00508C9B call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00508CA1 add esp, 0x08
    Push(c, 0x82DD9Cu);  // 00508CA4 push 0x82DD9C
    c.ecx = c.esp + 0x14u;  // 00508CA9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00508CB2);  // 00508CAD call 0x0011EB50
    Push(c, c.ebx);  // 00508CB2 push ebx
    Push(c, c.ebx);  // 00508CB3 push ebx
    Push(c, c.ebx);  // 00508CB4 push ebx
    c.edx = c.esp + 0x1Cu;  // 00508CB5 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00508CB9 push 0xD786B4C
    Push(c, c.edx);  // 00508CBE push edx
    W32(c.esp + 0x30u, 0x1u);  // 00508CBF mov dword ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221C4u), 0x00508CCD);  // 00508CC7 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00508CCD add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00508CD0 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00508CD4 mov esi, eax
    W32(c.esp + 0x1Cu, c.edi);  // 00508CD6 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x00508CDF);  // 00508CDA call 0x0011D640
    Push(c, 0x3u);  // 00508CDF push 0x03
    CallAt(c, R32(0x922360u), 0x00508CE7);  // 00508CE1 call [0x00922360]
    c.eax = R32(0x921DD0u);  // 00508CE7 mov eax, [0x00921DD0]
    Push(c, c.ebx);  // 00508CEC push ebx
    Push(c, c.eax);  // 00508CED push eax
    CallAt(c, R32(0x92255Cu), 0x00508CF4);  // 00508CEE call [0x0092255C]
    c.ecx = R32(0x921DD0u);  // 00508CF4 mov ecx, [0x00921DD0]
    Push(c, c.ecx);  // 00508CFA push ecx
    Push(c, c.esi);  // 00508CFB push esi
    CallAt(c, R32(0x92252Cu), 0x00508D02);  // 00508CFC call [0x0092252C]
    c.edx = R32(0x921DD0u);  // 00508D02 mov edx, [0x00921DD0]
    Push(c, c.ebx);  // 00508D08 push ebx
    Push(c, c.edx);  // 00508D09 push edx
    CallAt(c, R32(0x92281Cu), 0x00508D10);  // 00508D0A call [0x0092281C]
    c.eax = R32(0x921DD0u);  // 00508D10 mov eax, [0x00921DD0]
    Push(c, 0x1u);  // 00508D15 push 0x01
    Push(c, c.eax);  // 00508D17 push eax
    CallAt(c, R32(0x922E0Cu), 0x00508D1E);  // 00508D18 call [0x00922E0C]
    c.eax = R32(0x921DBCu);  // 00508D1E mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x890u);  // 00508D23 mov ecx, [eax+0x890]
    c.esp = c.esp + 0x24u;  // 00508D29 add esp, 0x24
    if (int32_t(c.ecx) <= int32_t(c.ebx)) goto loc_00508DE8;  // 00508D2E jle 0x00508DE8
    c.esi = 0x1u;  // 00508D34 mov esi, 0x01
    c.esp = c.esp;  // 00508D39 lea esp, [esp]
loc_00508D40:
    c.edi = c.eax + 0x888u;  // 00508D40 lea edi, [eax+0x888]
    c.eax = R32(c.edi + 0x8u);  // 00508D46 mov eax, [edi+0x08]
    c.ebp = c.esi - 0x1u;  // 00508D49 lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 00508D4E jb 0x00508D5C
        c.ecx = c.esi + 0x3u;  // 00508D50 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 00508D53 push ecx
        Push(c, c.esi);  // 00508D54 push esi
        c.ecx = c.edi;  // 00508D55 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00508D5C);  // 00508D57 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00508D5C mov eax, [edi]
    c.edx = R32(c.eax + c.ebx * 1);  // 00508D5E mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00508D61 add eax, ebx
    Push(c, 0x1u);  // 00508D63 push 0x01
    Push(c, c.edx);  // 00508D65 push edx
    CallAt(c, R32(0x9228C0u), 0x00508D6C);  // 00508D66 call [0x009228C0]
    c.edi = R32(0x921DBCu);  // 00508D6C mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x890u);  // 00508D72 mov eax, [edi+0x890]
    c.edi = c.edi + 0x888u;  // 00508D78 add edi, 0x888
    c.esp = c.esp + 0x8u;  // 00508D7E add esp, 0x08
    if (c.ebp >= c.eax) {  // 00508D83 jb 0x00508D91
        c.eax = c.esi + 0x3u;  // 00508D85 lea eax, [esi+0x03]
        Push(c, c.eax);  // 00508D88 push eax
        Push(c, c.esi);  // 00508D89 push esi
        c.ecx = c.edi;  // 00508D8A mov ecx, edi
        CallAt(c, 0x00015A90, 0x00508D91);  // 00508D8C call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00508D91 mov eax, [edi]
    c.edi = R32(c.eax + c.ebx * 1);  // 00508D93 mov edi, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00508D96 add eax, ebx
    Push(c, 0xCu);  // 00508D98 push 0x0C
    CallAt(c, R32(0x922928u), 0x00508DA0);  // 00508D9A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00508DA0 add esp, 0x04
    if (c.eax != 0) {  // 00508DA5 jz 0x00508DB9
        W32(c.eax, 0x7F5BA0u);  // 00508DA7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EDC10u);  // 00508DAD mov dword ptr [eax+0x04], 0x4EDC10
        W32(c.eax + 0x8u, c.edi);  // 00508DB4 mov [eax+0x08], edi
        goto loc_00508DBB;  // 00508DB7 jmp 0x00508DBB
    }
    c.eax = 0u;  // 00508DB9 xor eax, eax
loc_00508DBB:
    Push(c, 0x0u);  // 00508DBB push 0x00
    Push(c, c.eax);  // 00508DBD push eax
    Push(c, c.edi);  // 00508DBE push edi
    Push(c, 0x0u);  // 00508DBF push 0x00
    Push(c, 0x0u);  // 00508DC1 push 0x00
    Push(c, 0x0u);  // 00508DC3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00508DCB);  // 00508DC5 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00508DCB mov eax, [0x00921DBC]
    c.edx = R32(c.eax + 0x890u);  // 00508DD0 mov edx, [eax+0x890]
    c.esp = c.esp + 0x18u;  // 00508DD6 add esp, 0x18
    c.esi = c.esi + 1u;  // 00508DD9 inc esi
    c.ecx = c.esi - 0x1u;  // 00508DDA lea ecx, [esi-0x01]
    c.ebx = c.ebx + 0x4u;  // 00508DDD add ebx, 0x04
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_00508D40;  // 00508DE2 jl 0x00508D40
loc_00508DE8:
    c.esi = R32(c.eax + 0x4u);  // 00508DE8 mov esi, [eax+0x04]
    Push(c, 0xCu);  // 00508DEB push 0x0C
    CallAt(c, R32(0x922928u), 0x00508DF3);  // 00508DED call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00508DF3 add esp, 0x04
    if (c.eax != 0) {  // 00508DF8 jz 0x00508E0C
        W32(c.eax, 0x7F5BA0u);  // 00508DFA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F5090u);  // 00508E00 mov dword ptr [eax+0x04], 0x4F5090
        W32(c.eax + 0x8u, c.esi);  // 00508E07 mov [eax+0x08], esi
        goto loc_00508E0E;  // 00508E0A jmp 0x00508E0E
    }
    c.eax = 0u;  // 00508E0C xor eax, eax
loc_00508E0E:
    Push(c, 0x0u);  // 00508E0E push 0x00
    Push(c, c.eax);  // 00508E10 push eax
    Push(c, c.esi);  // 00508E11 push esi
    Push(c, 0x0u);  // 00508E12 push 0x00
    Push(c, 0x0u);  // 00508E14 push 0x00
    Push(c, 0x0u);  // 00508E16 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00508E1E);  // 00508E18 call [0x0092216C]
    c.ecx = R32(c.esp + 0x2Cu);  // 00508E1E mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 00508E22 add esp, 0x18
    c.edi = Pop(c);  // 00508E25 pop edi
    c.esi = Pop(c);  // 00508E26 pop esi
    c.ebp = Pop(c);  // 00508E27 pop ebp
    W32(c.fs_base, c.ecx);  // 00508E28 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00508E2F pop ebx
    c.esp = c.esp + 0x10u;  // 00508E30 add esp, 0x10
    return Ret(c);  // 00508E33 ret
}

// BroLvl_kasserine_pass_StuartPassengerDrive_WaitTillLoop_50F170 (0050F170): the texts end_drive, c_stuart_passenger0, _driving_idle, tag_origin; calls Scr_EndOnString, ScrString_AppendInt, ScriptString_ConcatText, ScriptString_Release, Scr_HashScriptString, ScrIface_Jump9E8, KasserinePass_Call52F900, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Dtor_PROLOGUE_2, ScriptString_FromText, Scr_WaitTill; the script interface's 0x9224F4, 0x92261C, 0x922620, 0x9224C0, 0x922540; a loop; an SEH frame
void BroLvl_kasserine_pass_StuartPassengerDrive_WaitTillLoop_50F170(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0050F170 push 0xFFFFFFFF
    Push(c, 0x347E47u);  // 0050F172 push 0x347E47
    c.eax = R32(c.fs_base);  // 0050F177 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0050F17D push eax
    W32(c.fs_base, c.esp);  // 0050F17E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8Cu;  // 0050F185 sub esp, 0x8C
    Push(c, c.ebp);  // 0050F18B push ebp
    Push(c, c.esi);  // 0050F18C push esi
    Push(c, c.edi);  // 0050F18D push edi
    c.edi = R32(c.esp + 0xA8u);  // 0050F18E mov edi, [esp+0xA8]
    Push(c, 0x801784u);  // 0050F195 push 0x801784
    Push(c, c.ecx);  // 0050F19A push ecx
    c.eax = c.esp;  // 0050F19B mov eax, esp
    W32(c.esp + 0xA8u, 0x0u);  // 0050F19D mov dword ptr [esp+0xA8], 0x00
    W32(c.esp + 0x34u, c.esp);  // 0050F1A8 mov [esp+0x34], esp
    W32(c.eax, c.edi);  // 0050F1AC mov [eax], edi
    CallAt(c, 0x0011D930, 0x0050F1B3);  // 0050F1AE call 0x0011D930
    c.eax = R32(c.esp + 0xB8u);  // 0050F1B3 mov eax, [esp+0xB8]
    Push(c, c.eax);  // 0050F1BA push eax
    c.ecx = c.esp + 0x38u;  // 0050F1BB lea ecx, [esp+0x38]
    Push(c, 0x801770u);  // 0050F1BF push 0x801770
    Push(c, c.ecx);  // 0050F1C4 push ecx
    CallAt(c, 0x0011A7D0, 0x0050F1CA);  // 0050F1C5 call 0x0011A7D0
    Push(c, 0x801760u);  // 0050F1CA push 0x801760
    Push(c, c.eax);  // 0050F1CF push eax
    c.edx = c.esp + 0x40u;  // 0050F1D0 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0050F1D4 push edx
    W8(c.esp + 0xC0u, uint8_t(0x1u));  // 0050F1D5 mov byte ptr [esp+0xC0], 0x01
    CallAt(c, 0x0011EEC0, 0x0050F1E2);  // 0050F1DD call 0x0011EEC0
    c.esp = c.esp + 0x20u;  // 0050F1E2 add esp, 0x20
    c.ecx = c.esp + 0x2Cu;  // 0050F1E5 lea ecx, [esp+0x2C]
    W8(c.esp + 0xA0u, uint8_t(0x3u));  // 0050F1E9 mov byte ptr [esp+0xA0], 0x03
    CallAt(c, 0x0011D640, 0x0050F1F6);  // 0050F1F1 call 0x0011D640
    c.eax = c.esp + 0x24u;  // 0050F1F6 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0050F1FA push eax
    c.ecx = c.esp + 0x2Cu;  // 0050F1FB lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0050F1FF push ecx
    CallAt(c, 0x0011D8B0, 0x0050F205);  // 0050F200 call 0x0011D8B0
    c.xmm[0] = X86Xmm{};  // 0050F205 xorps xmm0, xmm0
    c.esi = R32(c.esp + 0xB4u);  // 0050F208 mov esi, [esp+0xB4]
    Push(c, 0x0u);  // 0050F20F push 0x00
    c.edx = c.esp + 0x24u;  // 0050F211 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0050F215 push edx
    c.eax = c.esp + 0x1Cu;  // 0050F216 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0050F21A push eax
    c.ecx = c.esp + 0xC8u;  // 0050F21B lea ecx, [esp+0xC8]
    Push(c, c.ecx);  // 0050F222 push ecx
    Push(c, c.esi);  // 0050F223 push esi
    Push(c, c.edi);  // 0050F224 push edi
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0050F225 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0050F22B movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0050F231 movss [esp+0x40], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0050F237 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0050F23D movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0050F243 movss [esp+0x34], xmm0
    CallAt(c, R32(0x9224F4u), 0x0050F24F);  // 0050F249 call [0x009224F4]
    c.edx = R32(0x921DBCu);  // 0050F24F mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x4u);  // 0050F255 mov eax, [edx+0x04]
    Push(c, c.eax);  // 0050F258 push eax
    CallAt(c, 0x0011DB20, 0x0050F25E);  // 0050F259 call 0x0011DB20
    c.esp = c.esp + 0x24u;  // 0050F25E add esp, 0x24
    if (c.eax == 0) {  // 0050F263 jnz 0x0050F26A
        c.eax = 0x922E94u;  // 0050F265 mov eax, 0x922E94
    }
    c.ecx = c.esp + 0x70u;  // 0050F26A lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 0050F26E push ecx
    c.ecx = c.eax + 0x14u;  // 0050F26F lea ecx, [eax+0x14]
    CallAt(c, 0x0011BDC0, 0x0050F277);  // 0050F272 call 0x0011BDC0
    c.ebp = c.eax;  // 0050F277 mov ebp, eax
    c.edx = c.esp + 0x28u;  // 0050F279 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0050F27D push edx
    c.eax = c.esp + 0x34u;  // 0050F27E lea eax, [esp+0x34]
    Push(c, c.eax);  // 0050F282 push eax
    c.ecx = c.ebp;  // 0050F283 mov ecx, ebp
    W8(c.esp + 0xA8u, uint8_t(0x4u));  // 0050F285 mov byte ptr [esp+0xA8], 0x04
    CallAt(c, 0x0045E6D0, 0x0050F292);  // 0050F28D call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 0050F292 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x30u);  // 0050F295 mov eax, [esp+0x30]
    if (c.eax == c.ecx) {  // 0050F29B jnz 0x0050F2C0
        c.ecx = R32(c.esp + 0x28u);  // 0050F29D mov ecx, [esp+0x28]
        c.edx = c.esp + 0x50u;  // 0050F2A1 lea edx, [esp+0x50]
        Push(c, c.edx);  // 0050F2A5 push edx
        c.eax = c.esp + 0x34u;  // 0050F2A6 lea eax, [esp+0x34]
        W32(c.esp + 0x54u, c.ecx);  // 0050F2AA mov [esp+0x54], ecx
        Push(c, c.eax);  // 0050F2AE push eax
        c.ecx = c.ebp;  // 0050F2AF mov ecx, ebp
        W32(c.esp + 0x5Cu, 0x0u);  // 0050F2B1 mov dword ptr [esp+0x5C], 0x00
        CallAt(c, 0x004608A0, 0x0050F2BE);  // 0050F2B9 call 0x004608A0
        c.eax = R32(c.eax);  // 0050F2BE mov eax, [eax]
    }
    c.ebp = R32(c.eax + 0xCu);  // 0050F2C0 mov ebp, [eax+0x0C]
    c.ecx = c.esp + 0x70u;  // 0050F2C3 lea ecx, [esp+0x70]
    W8(c.esp + 0xA0u, uint8_t(0x3u));  // 0050F2C7 mov byte ptr [esp+0xA0], 0x03
    CallAt(c, 0x0045EC50, 0x0050F2D4);  // 0050F2CF call 0x0045EC50
    goto loc_0050F2E0;  // 0050F2D4 jmp 0x0050F2E0
loc_0050F2E0:
    Push(c, 0x832B04u);  // 0050F2E0 push 0x832B04
    c.ecx = c.esp + 0x34u;  // 0050F2E5 lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x0050F2EE);  // 0050F2E9 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0050F2EE movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x30u;  // 0050F2F6 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0050F2FA push ecx
    c.edx = c.esp + 0x3Cu;  // 0050F2FB lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0050F2FF push edx
    Push(c, c.esi);  // 0050F300 push esi
    W8(c.esp + 0xACu, uint8_t(0x5u));  // 0050F301 mov byte ptr [esp+0xAC], 0x05
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0050F309 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0050F30F movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0050F315 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x92261Cu), 0x0050F321);  // 0050F31B call [0x0092261C]
    c.ecx = R32(c.esp + 0x48u);  // 0050F321 mov ecx, [esp+0x48]
    c.eax = R32(c.esp + 0x44u);  // 0050F325 mov eax, [esp+0x44]
    c.edx = R32(c.esp + 0x4Cu);  // 0050F329 mov edx, [esp+0x4C]
    W32(c.esp + 0x28u, c.ecx);  // 0050F32D mov [esp+0x28], ecx
    c.esp = c.esp + 0xCu;  // 0050F331 add esp, 0x0C
    c.ecx = c.esp + 0x30u;  // 0050F334 lea ecx, [esp+0x30]
    W32(c.esp + 0x18u, c.eax);  // 0050F338 mov [esp+0x18], eax
    W32(c.esp + 0x20u, c.edx);  // 0050F33C mov [esp+0x20], edx
    W8(c.esp + 0xA0u, uint8_t(0x3u));  // 0050F340 mov byte ptr [esp+0xA0], 0x03
    CallAt(c, 0x0011D640, 0x0050F34D);  // 0050F348 call 0x0011D640
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0050F34D movss xmm1, dword ptr [esp+0x18]
    LoadSS(c, 0, R32(0x922EB8u));  // 0050F353 movss xmm0, dword ptr [0x00922EB8]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0050F35E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0050F386;  // 0050F362 jp 0x0050F386
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 0050F364 movss xmm1, dword ptr [esp+0x1C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0050F36D lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0050F386;  // 0050F371 jp 0x0050F386
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 0050F373 movss xmm1, dword ptr [esp+0x20]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0050F37C lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0050F44C;  // 0050F380 jnp 0x0050F44C
loc_0050F386:
    c.eax = c.esp + 0xB4u;  // 0050F386 lea eax, [esp+0xB4]
    Push(c, c.eax);  // 0050F38D push eax
    c.ecx = c.esp + 0x48u;  // 0050F38E lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0050F392 push ecx
    Push(c, c.esi);  // 0050F393 push esi
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0050F394 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0050F39A movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0050F3A0 movss [esp+0x58], xmm0
    CallAt(c, R32(0x922620u), 0x0050F3AC);  // 0050F3A6 call [0x00922620]
    c.edx = R32(c.esp + 0x50u);  // 0050F3AC mov edx, [esp+0x50]
    c.eax = R32(c.esp + 0x54u);  // 0050F3B0 mov eax, [esp+0x54]
    LoadSS(c, 0, R32(0x922EB8u));  // 0050F3B4 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x58u);  // 0050F3BC mov ecx, [esp+0x58]
    W32(c.esp + 0x64u, c.edx);  // 0050F3C0 mov [esp+0x64], edx
    c.edx = c.esp + 0xC0u;  // 0050F3C4 lea edx, [esp+0xC0]
    W32(c.esp + 0x68u, c.eax);  // 0050F3CB mov [esp+0x68], eax
    Push(c, c.edx);  // 0050F3CF push edx
    c.eax = c.esp + 0x1Cu;  // 0050F3D0 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0050F3D4 push eax
    Push(c, c.esi);  // 0050F3D5 push esi
    W32(c.esp + 0x78u, c.ecx);  // 0050F3D6 mov [esp+0x78], ecx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0050F3DA movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0050F3E0 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0050F3E6 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x92261Cu), 0x0050F3F2);  // 0050F3EC call [0x0092261C]
    c.ecx = R32(c.esp + 0x24u);  // 0050F3F2 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 0050F3F6 mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 0050F3FA mov eax, [esp+0x2C]
    Push(c, c.ebp);  // 0050F3FE push ebp
    W32(c.esp + 0x80u, c.ecx);  // 0050F3FF mov [esp+0x80], ecx
    c.ecx = c.esp + 0x74u;  // 0050F406 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 0050F40A push ecx
    W32(c.esp + 0x88u, c.edx);  // 0050F40B mov [esp+0x88], edx
    c.edx = c.esp + 0x84u;  // 0050F412 lea edx, [esp+0x84]
    Push(c, c.edx);  // 0050F419 push edx
    Push(c, 0x54E3B2B6u);  // 0050F41A push 0x54E3B2B6
    Push(c, c.edi);  // 0050F41F push edi
    W32(c.esp + 0x98u, c.eax);  // 0050F420 mov [esp+0x98], eax
    CallAt(c, R32(0x9224C0u), 0x0050F42D);  // 0050F427 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 0050F42D add esp, 0x2C
    c.eax = 0x54E3B2B6u;  // 0050F430 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0050F435 push eax
    Push(c, c.ecx);  // 0050F436 push ecx
    c.eax = c.esp;  // 0050F437 mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 0050F439 mov [esp+0x58], esp
    W32(c.eax, c.edi);  // 0050F43D mov [eax], edi
    CallAt(c, 0x0011E570, 0x0050F444);  // 0050F43F call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0050F444 add esp, 0x08
    goto loc_0050F2E0;  // 0050F447 jmp 0x0050F2E0
loc_0050F44C:
    Push(c, c.edi);  // 0050F44C push edi
    CallAt(c, R32(0x922540u), 0x0050F453);  // 0050F44D call [0x00922540]
    c.esp = c.esp + 0x4u;  // 0050F453 add esp, 0x04
    c.ecx = c.esp + 0x24u;  // 0050F456 lea ecx, [esp+0x24]
    W8(c.esp + 0xA0u, uint8_t(0x0u));  // 0050F45A mov byte ptr [esp+0xA0], 0x00
    CallAt(c, 0x0011D640, 0x0050F467);  // 0050F462 call 0x0011D640
    c.ecx = c.esp + 0xB4u;  // 0050F467 lea ecx, [esp+0xB4]
    W32(c.esp + 0xA0u, 0xFFFFFFFFu);  // 0050F46E mov dword ptr [esp+0xA0], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0050F47E);  // 0050F479 call 0x0011D640
    c.ecx = R32(c.esp + 0x98u);  // 0050F47E mov ecx, [esp+0x98]
    c.edi = Pop(c);  // 0050F485 pop edi
    c.esi = Pop(c);  // 0050F486 pop esi
    W32(c.fs_base, c.ecx);  // 0050F487 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 0050F48E pop ebp
    c.esp = c.esp + 0x98u;  // 0050F48F add esp, 0x98
    return Ret(c);  // 0050F495 ret
}

// BroLvl_kasserine_pass_Event7Demine_WaitLoop_520F50 (00520F50): the texts e7_demine_spawners, e7_demine_spawners_ai, SQD_DEN_ALC_06_Clear; calls DynArray_Resize, Scr_Wait, ScriptString_FromText, Mission_Call13BE00_Level, BroLvl_kasserine_pass_RunOn_5158C0, BroLvl_kasserine_pass_PlayDialogWithNotify_WaitTill_4F4900; the script interface's 0x922890, 0x922570, 0x922928, 0x92216C, 0x9221A4, 0x9228D0; a loop
void BroLvl_kasserine_pass_Event7Demine_WaitLoop_520F50(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00520F50 push ecx
    c.eax = R32(0x921DBCu);  // 00520F51 mov eax, [0x00921DBC]
    Push(c, c.ebx);  // 00520F56 push ebx
    W8(c.eax + 0x87Cu, uint8_t(0x0u));  // 00520F57 mov byte ptr [eax+0x87C], 0x00
    c.eax = R32(0x921DBCu);  // 00520F5E mov eax, [0x00921DBC]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x924u)));  // 00520F63 mov cl, byte ptr [eax+0x924]
    ua = (c.ecx & 0xFF);
    Push(c, c.ebp);  // 00520F6B push ebp
    Push(c, c.esi);  // 00520F6C push esi
    Push(c, c.edi);  // 00520F6D push edi
    if (ua != 0) goto loc_005211AA;  // 00520F6E jnz 0x005211AA
    W8(c.eax + 0x924u, uint8_t(0x1u));  // 00520F74 mov byte ptr [eax+0x924], 0x01
    c.edi = R32(0x921DBCu);  // 00520F7B mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x968u);  // 00520F81 mov eax, [edi+0x968]
    c.ecx = 0u;  // 00520F87 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00520F8B setnle cl
    c.eax = c.ecx;  // 00520F8E mov eax, ecx
    if (c.eax == 0) goto loc_00521036;  // 00520F92 jz 0x00521036
    c.ebx = 0u;  // 00520F98 xor ebx, ebx
    c.esi = 0x1u;  // 00520F9A mov esi, 0x01
loc_00520FA0:
    c.eax = R32(c.edi + 0x968u);  // 00520FA0 mov eax, [edi+0x968]
    c.edi = c.edi + 0x960u;  // 00520FA6 add edi, 0x960
    c.ebp = c.esi - 0x1u;  // 00520FAC lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 00520FB1 jb 0x00520FBF
        c.edx = c.esi + 0x3u;  // 00520FB3 lea edx, [esi+0x03]
        Push(c, c.edx);  // 00520FB6 push edx
        Push(c, c.esi);  // 00520FB7 push esi
        c.ecx = c.edi;  // 00520FB8 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00520FBF);  // 00520FBA call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00520FBF mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 00520FC1 add eax, ebx
    c.eax = R32(c.eax);  // 00520FC3 mov eax, [eax]
    Push(c, 0x40A00000u);  // 00520FC5 push 0x40A00000
    Push(c, 0x0u);  // 00520FCA push 0x00
    Push(c, c.eax);  // 00520FCC push eax
    CallAt(c, R32(0x922890u), 0x00520FD3);  // 00520FCD call [0x00922890]
    c.edi = R32(0x921DBCu);  // 00520FD3 mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x968u);  // 00520FD9 mov eax, [edi+0x968]
    c.edi = c.edi + 0x960u;  // 00520FDF add edi, 0x960
    c.esp = c.esp + 0xCu;  // 00520FE5 add esp, 0x0C
    if (c.ebp >= c.eax) {  // 00520FEA jb 0x00520FF8
        c.eax = c.esi + 0x3u;  // 00520FEC lea eax, [esi+0x03]
        Push(c, c.eax);  // 00520FEF push eax
        Push(c, c.esi);  // 00520FF0 push esi
        c.ecx = c.edi;  // 00520FF1 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00520FF8);  // 00520FF3 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00520FF8 mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 00520FFA add eax, ebx
    c.eax = R32(c.eax);  // 00520FFC mov eax, [eax]
    Push(c, c.eax);  // 00520FFE push eax
    CallAt(c, R32(0x922570u), 0x00521005);  // 00520FFF call [0x00922570]
    Push(c, 0x3FC00000u);  // 00521005 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x0052100F);  // 0052100A call 0x0011E4F0
    c.edi = R32(0x921DBCu);  // 0052100F mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x968u);  // 00521015 mov eax, [edi+0x968]
    c.esp = c.esp + 0x8u;  // 0052101B add esp, 0x08
    c.esi = c.esi + 1u;  // 0052101E inc esi
    c.edx = 0u;  // 0052101F xor edx, edx
    c.ebx = c.ebx + 0x4u;  // 00521021 add ebx, 0x04
    c.ecx = c.esi - 0x1u;  // 00521024 lea ecx, [esi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 00521029 setl dl
    c.eax = c.edx;  // 0052102C mov eax, edx
    if (c.eax != 0) goto loc_00520FA0;  // 00521030 jnz 0x00520FA0
loc_00521036:
    c.edi = R32(c.edi + 0x4u);  // 00521036 mov edi, [edi+0x04]
    Push(c, 0xCu);  // 00521039 push 0x0C
    CallAt(c, R32(0x922928u), 0x00521041);  // 0052103B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00521041 add esp, 0x04
    if (c.eax != 0) {  // 00521046 jz 0x0052105A
        W32(c.eax, 0x7F5BA0u);  // 00521048 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x520F00u);  // 0052104E mov dword ptr [eax+0x04], 0x520F00
        W32(c.eax + 0x8u, c.edi);  // 00521055 mov [eax+0x08], edi
        goto loc_0052105C;  // 00521058 jmp 0x0052105C
    }
    c.eax = 0u;  // 0052105A xor eax, eax
loc_0052105C:
    Push(c, 0x0u);  // 0052105C push 0x00
    Push(c, c.eax);  // 0052105E push eax
    Push(c, c.edi);  // 0052105F push edi
    Push(c, 0x0u);  // 00521060 push 0x00
    Push(c, 0x0u);  // 00521062 push 0x00
    Push(c, 0x0u);  // 00521064 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0052106C);  // 00521066 call [0x0092216C]
    Push(c, 0x40000000u);  // 0052106C push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00521076);  // 00521071 call 0x0011E4F0
    c.esp = c.esp + 0x18u;  // 00521076 add esp, 0x18
    c.ecx = c.esp;  // 00521079 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0052107B mov [esp+0x14], esp
    Push(c, 0x801694u);  // 0052107F push 0x801694
    CallAt(c, 0x0011EB50, 0x00521089);  // 00521084 call 0x0011EB50
    CallAt(c, 0x0013BFC0, 0x0052108E);  // 00521089 call 0x0013BFC0
    W32(c.esp + 0x14u, c.esp);  // 0052108E mov [esp+0x14], esp
    c.eax = c.esp;  // 00521092 mov eax, esp
    Push(c, c.ecx);  // 00521094 push ecx
    c.ecx = c.esp;  // 00521095 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00521097 mov [esp+0x18], esp
    Push(c, 0x801EA4u);  // 0052109B push 0x801EA4
    W32(c.eax, 0xAu);  // 005210A0 mov dword ptr [eax], 0x0A
    CallAt(c, 0x0011EB50, 0x005210AB);  // 005210A6 call 0x0011EB50
    Push(c, c.ecx);  // 005210AB push ecx
    c.ecx = R32(c.esp + 0x24u);  // 005210AC mov ecx, [esp+0x24]
    c.eax = c.esp;  // 005210B0 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005210B2 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005210B6 mov [eax], ecx
    CallAt(c, 0x005158C0, 0x005210BD);  // 005210B8 call 0x005158C0
    c.eax = R32(0x921DBCu);  // 005210BD mov eax, [0x00921DBC]
    c.esp = c.esp + 0xCu;  // 005210C2 add esp, 0x0C
    if (c.eax != 0) {  // 005210C7 jz 0x005210CE
        c.eax = c.eax + 0x4u;  // 005210C9 add eax, 0x04
        goto loc_005210D0;  // 005210CC jmp 0x005210D0
    }
    c.eax = 0u;  // 005210CE xor eax, eax
loc_005210D0:
    c.eax = R32(c.eax);  // 005210D0 mov eax, [eax]
    Push(c, 0x7BC1CB33u);  // 005210D2 push 0x7BC1CB33
    Push(c, c.eax);  // 005210D7 push eax
    CallAt(c, R32(0x9221A4u), 0x005210DE);  // 005210D8 call [0x009221A4]
    c.ecx = R32(0x921DBCu);  // 005210DE mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x980u);  // 005210E4 mov eax, [ecx+0x980]
    c.edx = 0u;  // 005210EA xor edx, edx
    c.esp = c.esp + 0x8u;  // 005210EC add esp, 0x08
    c.esi = 0u;  // 005210EF xor esi, esi
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 005210F3 setnle dl
    c.eax = c.edx;  // 005210F6 mov eax, edx
    if (c.eax == 0) goto loc_00521151;  // 005210FA jz 0x00521151
    c.esp = c.esp;  // 005210FC lea esp, [esp]
loc_00521100:
    c.eax = R32(c.ecx + 0x980u);  // 00521100 mov eax, [ecx+0x980]
    ua = c.esi; ub = c.eax;
    c.edi = c.ecx + 0x978u;  // 00521108 lea edi, [ecx+0x978]
    if (ua < ub) {  // 0052110E jnb 0x00521117
        c.eax = R32(c.edi);  // 00521110 mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 00521112 lea eax, [eax+esi*4]
        goto loc_0052112B;  // 00521115 jmp 0x0052112B
    }
    c.eax = c.esi + 0x1u;  // 00521117 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0052111A lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0052111D push ecx
    Push(c, c.eax);  // 0052111E push eax
    c.ecx = c.edi;  // 0052111F mov ecx, edi
    CallAt(c, 0x00015A90, 0x00521126);  // 00521121 call 0x00015A90
    c.edx = R32(c.edi);  // 00521126 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 00521128 lea eax, [edx+esi*4]
loc_0052112B:
    c.eax = R32(c.eax);  // 0052112B mov eax, [eax]
    Push(c, c.eax);  // 0052112D push eax
    CallAt(c, R32(0x9228D0u), 0x00521134);  // 0052112E call [0x009228D0]
    c.ecx = R32(0x921DBCu);  // 00521134 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x980u);  // 0052113A mov eax, [ecx+0x980]
    c.esp = c.esp + 0x4u;  // 00521140 add esp, 0x04
    c.edx = 0u;  // 00521143 xor edx, edx
    c.esi = c.esi + 1u;  // 00521145 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 00521148 setl dl
    c.eax = c.edx;  // 0052114B mov eax, edx
    if (c.eax != 0) goto loc_00521100;  // 0052114F jnz 0x00521100
loc_00521151:
    Push(c, c.ecx);  // 00521151 push ecx
    W32(c.esp + 0x14u, c.esp);  // 00521152 mov [esp+0x14], esp
    c.eax = c.esp;  // 00521156 mov eax, esp
    Push(c, c.ecx);  // 00521158 push ecx
    c.ecx = c.esp;  // 00521159 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0052115B mov [esp+0x18], esp
    Push(c, 0x801E8Cu);  // 0052115F push 0x801E8C
    W8(c.eax, uint8_t(0x0u));  // 00521164 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x0052116C);  // 00521167 call 0x0011EB50
    Push(c, c.ecx);  // 0052116C push ecx
    c.ecx = R32(0x921DBCu);  // 0052116D mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x974u);  // 00521173 mov edx, [ecx+0x974]
    c.eax = c.esp;  // 00521179 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0052117B mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 0052117F mov [eax], edx
    CallAt(c, 0x004F4900, 0x00521186);  // 00521181 call 0x004F4900
    c.eax = R32(0x921DBCu);  // 00521186 mov eax, [0x00921DBC]
    c.esp = c.esp + 0xCu;  // 0052118B add esp, 0x0C
    if (c.eax != 0) {  // 00521190 jz 0x00521197
        c.eax = c.eax + 0x4u;  // 00521192 add eax, 0x04
        goto loc_00521199;  // 00521195 jmp 0x00521199
    }
    c.eax = 0u;  // 00521197 xor eax, eax
loc_00521199:
    c.eax = R32(c.eax);  // 00521199 mov eax, [eax]
    Push(c, 0xE5ED8267u);  // 0052119B push 0xE5ED8267
    Push(c, c.eax);  // 005211A0 push eax
    CallAt(c, R32(0x9221A4u), 0x005211A7);  // 005211A1 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 005211A7 add esp, 0x08
loc_005211AA:
    c.edi = Pop(c);  // 005211AA pop edi
    c.esi = Pop(c);  // 005211AB pop esi
    c.ebp = Pop(c);  // 005211AC pop ebp
    c.ebx = Pop(c);  // 005211AD pop ebx
    c.ecx = Pop(c);  // 005211AE pop ecx
    return Ret(c);  // 005211AF ret
}

// BroLvl_kasserine_pass_Event9SdkCharge_WaitOnObject_523E50 (00523E50): the texts e9_sdk_charge_use, e9_sdk_charge, stop magic bullet shield; calls Scr_WaitOnObject, ScriptString_FromText, ScriptString_Release, Scr_WaitTill, Scr_HashName; the script interface's 0x92249C, 0x9221C4, 0x9225C0, 0x9221A4, 0x922540, 0x922544, 0x922928, 0x92216C, 0x922B94, 0x922B20, 0x922428; an SEH frame
void BroLvl_kasserine_pass_Event9SdkCharge_WaitOnObject_523E50(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00523E50 push 0xFFFFFFFF
    Push(c, 0x348B7Cu);  // 00523E52 push 0x348B7C
    c.eax = R32(c.fs_base);  // 00523E57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00523E5D push eax
    W32(c.fs_base, c.esp);  // 00523E5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 00523E65 sub esp, 0x28
    c.eax = R32(0x921DBCu);  // 00523E68 mov eax, [0x00921DBC]
    Push(c, c.esi);  // 00523E6D push esi
    Push(c, c.edi);  // 00523E6E push edi
    Push(c, 0xC2400000u);  // 00523E6F push 0xC2400000
    Push(c, 0x469F8000u);  // 00523E74 push 0x469F8000
    c.edi = 0x1u;  // 00523E79 mov edi, 0x01
    Push(c, 0x46034000u);  // 00523E7E push 0x46034000
    W32(c.eax + 0x9CCu, c.edi);  // 00523E83 mov [eax+0x9CC], edi
    CallAt(c, R32(0x92249Cu), 0x00523E8F);  // 00523E89 call [0x0092249C]
    Push(c, c.eax);  // 00523E8F push eax
    CallAt(c, 0x0011E780, 0x00523E95);  // 00523E90 call 0x0011E780
    c.esp = c.esp + 0x10u;  // 00523E95 add esp, 0x10
    Push(c, 0x802078u);  // 00523E98 push 0x802078
    c.ecx = c.esp + 0xCu;  // 00523E9D lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00523EA6);  // 00523EA1 call 0x0011EB50
    Push(c, 0x0u);  // 00523EA6 push 0x00
    Push(c, 0x0u);  // 00523EA8 push 0x00
    Push(c, 0x0u);  // 00523EAA push 0x00
    c.ecx = c.esp + 0x14u;  // 00523EAC lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00523EB0 push 0xD786B4C
    Push(c, c.ecx);  // 00523EB5 push ecx
    W32(c.esp + 0x4Cu, 0x0u);  // 00523EB6 mov dword ptr [esp+0x4C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00523EC4);  // 00523EBE call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00523EC4 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00523EC7 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00523ECB mov esi, eax
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00523ECD mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00523EDA);  // 00523ED5 call 0x0011D640
    Push(c, 0x802068u);  // 00523EDA push 0x802068
    c.ecx = c.esp + 0xCu;  // 00523EDF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00523EE8);  // 00523EE3 call 0x0011EB50
    Push(c, 0x0u);  // 00523EE8 push 0x00
    Push(c, 0x0u);  // 00523EEA push 0x00
    Push(c, 0x0u);  // 00523EEC push 0x00
    c.edx = c.esp + 0x14u;  // 00523EEE lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00523EF2 push 0xD786B4C
    Push(c, c.edx);  // 00523EF7 push edx
    W32(c.esp + 0x4Cu, c.edi);  // 00523EF8 mov [esp+0x4C], edi
    CallAt(c, R32(0x9221C4u), 0x00523F02);  // 00523EFC call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00523F02 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00523F05 lea ecx, [esp+0x08]
    c.edi = c.eax;  // 00523F09 mov edi, eax
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00523F0B mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00523F18);  // 00523F13 call 0x0011D640
    Push(c, 0xC3F7C293u);  // 00523F18 push 0xC3F7C293
    Push(c, c.esi);  // 00523F1D push esi
    CallAt(c, R32(0x9225C0u), 0x00523F24);  // 00523F1E call [0x009225C0]
    c.esp = c.esp + 0x8u;  // 00523F24 add esp, 0x08
    c.eax = 0xE2A210CFu;  // 00523F27 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00523F2C push eax
    Push(c, c.ecx);  // 00523F2D push ecx
    c.eax = c.esp;  // 00523F2E mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00523F30 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 00523F34 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00523F3B);  // 00523F36 call 0x0011E570
    c.eax = R32(0x921DBCu);  // 00523F3B mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 00523F40 add esp, 0x08
    if (c.eax != 0) {  // 00523F45 jz 0x00523F4C
        c.eax = c.eax + 0x4u;  // 00523F47 add eax, 0x04
        goto loc_00523F4E;  // 00523F4A jmp 0x00523F4E
    }
    c.eax = 0u;  // 00523F4C xor eax, eax
loc_00523F4E:
    c.eax = R32(c.eax);  // 00523F4E mov eax, [eax]
    Push(c, 0x9FC70364u);  // 00523F50 push 0x9FC70364
    Push(c, c.eax);  // 00523F55 push eax
    CallAt(c, R32(0x9221A4u), 0x00523F5C);  // 00523F56 call [0x009221A4]
    Push(c, c.esi);  // 00523F5C push esi
    CallAt(c, R32(0x922540u), 0x00523F63);  // 00523F5D call [0x00922540]
    Push(c, 0x0u);  // 00523F63 push 0x00
    Push(c, c.edi);  // 00523F65 push edi
    CallAt(c, R32(0x922544u), 0x00523F6C);  // 00523F66 call [0x00922544]
    c.eax = R32(0x921DBCu);  // 00523F6C mov eax, [0x00921DBC]
    c.esp = c.esp + 0x14u;  // 00523F71 add esp, 0x14
    if (c.eax != 0) {  // 00523F76 jz 0x00523F7D
        c.eax = c.eax + 0x4u;  // 00523F78 add eax, 0x04
        goto loc_00523F7F;  // 00523F7B jmp 0x00523F7F
    }
    c.eax = 0u;  // 00523F7D xor eax, eax
loc_00523F7F:
    LoadSS(c, 0, R32(0x83ECE8u));  // 00523F7F movss xmm0, dword ptr [0x0083ECE8]
    c.esi = R32(c.eax);  // 00523F87 mov esi, [eax]
    Push(c, 0x14u);  // 00523F89 push 0x14
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00523F8B movss [esp+0x0C], xmm0
    CallAt(c, R32(0x922928u), 0x00523F97);  // 00523F91 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00523F97 add esp, 0x04
    if (c.eax != 0) {  // 00523F9C jz 0x00523FBA
        c.ecx = R32(c.esp + 0x8u);  // 00523F9E mov ecx, [esp+0x08]
        W32(c.eax, 0x7F4BFCu);  // 00523FA2 mov dword ptr [eax], 0x7F4BFC
        W32(c.eax + 0x4u, 0x4EE480u);  // 00523FA8 mov dword ptr [eax+0x04], 0x4EE480
        W32(c.eax + 0x8u, c.esi);  // 00523FAF mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00523FB2 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edi);  // 00523FB5 mov [eax+0x10], edi
        goto loc_00523FBC;  // 00523FB8 jmp 0x00523FBC
    }
    c.eax = 0u;  // 00523FBA xor eax, eax
loc_00523FBC:
    Push(c, 0x0u);  // 00523FBC push 0x00
    Push(c, c.eax);  // 00523FBE push eax
    Push(c, c.esi);  // 00523FBF push esi
    Push(c, 0x0u);  // 00523FC0 push 0x00
    Push(c, 0x0u);  // 00523FC2 push 0x00
    Push(c, 0x0u);  // 00523FC4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00523FCC);  // 00523FC6 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00523FCC mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00523FD1 add esp, 0x18
    if (c.eax != 0) {  // 00523FD6 jz 0x00523FDD
        c.ecx = c.eax + 0x4u;  // 00523FD8 lea ecx, [eax+0x04]
        goto loc_00523FDF;  // 00523FDB jmp 0x00523FDF
    }
    c.ecx = 0u;  // 00523FDD xor ecx, ecx
loc_00523FDF:
    c.edx = R32(c.ecx);  // 00523FDF mov edx, [ecx]
    c.eax = 0x88CA23D0u;  // 00523FE1 mov eax, 0x88CA23D0
    Push(c, c.eax);  // 00523FE6 push eax
    Push(c, c.ecx);  // 00523FE7 push ecx
    c.eax = c.esp;  // 00523FE8 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00523FEA mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 00523FEE mov [eax], edx
    CallAt(c, 0x0011E570, 0x00523FF5);  // 00523FF0 call 0x0011E570
    c.esi = R32(0x921DBCu);  // 00523FF5 mov esi, [0x00921DBC]
    c.eax = c.esp + 0x10u;  // 00523FFB lea eax, [esp+0x10]
    Push(c, 0x7F64F4u);  // 00523FFF push 0x7F64F4
    Push(c, c.eax);  // 00524004 push eax
    c.esi = c.esi + 0x8BCu;  // 00524005 add esi, 0x8BC
    CallAt(c, 0x0011D890, 0x00524010);  // 0052400B call 0x0011D890
    c.ecx = R32(c.eax);  // 00524010 mov ecx, [eax]
    c.edx = R32(c.esi);  // 00524012 mov edx, [esi]
    Push(c, c.ecx);  // 00524014 push ecx
    Push(c, c.edx);  // 00524015 push edx
    CallAt(c, R32(0x9221A4u), 0x0052401C);  // 00524016 call [0x009221A4]
    c.eax = R32(0x921DBCu);  // 0052401C mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x8BCu);  // 00524021 mov ecx, [eax+0x8BC]
    Push(c, 0x1u);  // 00524027 push 0x01
    Push(c, c.ecx);  // 00524029 push ecx
    CallAt(c, R32(0x922B94u), 0x00524030);  // 0052402A call [0x00922B94]
    Push(c, c.edi);  // 00524030 push edi
    CallAt(c, R32(0x922540u), 0x00524037);  // 00524031 call [0x00922540]
    c.edx = R32(0x921DBCu);  // 00524037 mov edx, [0x00921DBC]
    W32(c.edx + 0x9CCu, 0x0u);  // 0052403D mov dword ptr [edx+0x9CC], 0x00
    c.eax = R32(0x921DBCu);  // 00524047 mov eax, [0x00921DBC]
    c.esi = R32(c.eax + 0x4u);  // 0052404C mov esi, [eax+0x04]
    Push(c, 0xCu);  // 0052404F push 0x0C
    CallAt(c, R32(0x922928u), 0x00524057);  // 00524051 call [0x00922928]
    c.esp = c.esp + 0x28u;  // 00524057 add esp, 0x28
    if (c.eax != 0) {  // 0052405C jz 0x00524070
        W32(c.eax, 0x7F5BA0u);  // 0052405E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x523C20u);  // 00524064 mov dword ptr [eax+0x04], 0x523C20
        W32(c.eax + 0x8u, c.esi);  // 0052406B mov [eax+0x08], esi
        goto loc_00524072;  // 0052406E jmp 0x00524072
    }
    c.eax = 0u;  // 00524070 xor eax, eax
loc_00524072:
    Push(c, 0x0u);  // 00524072 push 0x00
    Push(c, c.eax);  // 00524074 push eax
    Push(c, c.esi);  // 00524075 push esi
    Push(c, 0x0u);  // 00524076 push 0x00
    Push(c, 0x0u);  // 00524078 push 0x00
    Push(c, 0x0u);  // 0052407A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00524082);  // 0052407C call [0x0092216C]
    c.ecx = R32(0x921DBCu);  // 00524082 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x8BCu);  // 00524088 mov edx, [ecx+0x8BC]
    Push(c, c.edx);  // 0052408E push edx
    c.eax = c.esp + 0x40u;  // 0052408F lea eax, [esp+0x40]
    Push(c, c.eax);  // 00524093 push eax
    CallAt(c, R32(0x922B20u), 0x0052409A);  // 00524094 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0052409A mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0052409C mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0052409F mov eax, [eax+0x08]
    W32(c.esp + 0x2Cu, c.ecx);  // 005240A2 mov [esp+0x2C], ecx
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 005240A6 movss xmm0, dword ptr [esp+0x2C]
    Push(c, 0x41C80000u);  // 005240AC push 0x41C80000
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005240B1 movss [esp+0x3C], xmm0
    W32(c.esp + 0x34u, c.edx);  // 005240B7 mov [esp+0x34], edx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 005240BB movss xmm0, dword ptr [esp+0x34]
    Push(c, 0x43C80000u);  // 005240C1 push 0x43C80000
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005240C6 movss [esp+0x44], xmm0
    W32(c.esp + 0x3Cu, c.eax);  // 005240CC mov [esp+0x3C], eax
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 005240D0 movss xmm0, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB98u));  // 005240D6 addss xmm0, [0x0083EB98]
    c.ecx = c.esp + 0x40u;  // 005240DE lea ecx, [esp+0x40]
    Push(c, 0x43960000u);  // 005240E2 push 0x43960000
    Push(c, c.ecx);  // 005240E7 push ecx
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005240E8 movss [esp+0x50], xmm0
    CallAt(c, R32(0x922428u), 0x005240F4);  // 005240EE call [0x00922428]
    c.ecx = R32(c.esp + 0x60u);  // 005240F4 mov ecx, [esp+0x60]
    c.esp = c.esp + 0x30u;  // 005240F8 add esp, 0x30
    c.edi = Pop(c);  // 005240FB pop edi
    W32(c.fs_base, c.ecx);  // 005240FC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00524103 pop esi
    c.esp = c.esp + 0x34u;  // 00524104 add esp, 0x34
    return Ret(c);  // 00524107 ret
}

// BroLvl_kasserine_pass_WaitLoop_527AD5 (00527AD5): a piece of FUN_005279c0 (+0x115); calls DynArray_Resize, Scr_Wait; the script interface's 0x922210, 0x922DF4, 0x922D0C, 0x922D24, 0x922B94, 0x922928, 0x92216C; a loop
void BroLvl_kasserine_pass_WaitLoop_527AD5(X86Context& c) {
    c.esp = c.esp;  // 00527AD5 lea esp, [esp]
    c.esp = c.esp;  // 00527ADC lea esp, [esp]
loc_00527AE0:
    c.eax = R32(c.edi + 0x868u);  // 00527AE0 mov eax, [edi+0x868]
    c.edi = c.edi + 0x860u;  // 00527AE6 add edi, 0x860
    c.ebx = c.esi - 0x1u;  // 00527AEC lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 00527AF1 jb 0x00527AFF
        c.eax = c.esi + 0x3u;  // 00527AF3 lea eax, [esi+0x03]
        Push(c, c.eax);  // 00527AF6 push eax
        Push(c, c.esi);  // 00527AF7 push esi
        c.ecx = c.edi;  // 00527AF8 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00527AFF);  // 00527AFA call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00527AFF mov eax, [edi]
    c.eax = c.eax + c.ebp;  // 00527B01 add eax, ebp
    c.eax = R32(c.eax);  // 00527B03 mov eax, [eax]
    Push(c, c.eax);  // 00527B05 push eax
    CallAt(c, R32(0x922210u), 0x00527B0C);  // 00527B06 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00527B0C add esp, 0x04
    if (c.eax == 0) goto loc_00527D2E;  // 00527B11 jz 0x00527D2E
    c.edi = R32(0x921DBCu);  // 00527B17 mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x868u);  // 00527B1D mov eax, [edi+0x868]
    c.edi = c.edi + 0x860u;  // 00527B23 add edi, 0x860
    if (c.ebx >= c.eax) {  // 00527B2B jb 0x00527B39
        c.ecx = c.esi + 0x3u;  // 00527B2D lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 00527B30 push ecx
        Push(c, c.esi);  // 00527B31 push esi
        c.ecx = c.edi;  // 00527B32 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00527B39);  // 00527B34 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00527B39 mov eax, [edi]
    c.edx = R32(c.eax + c.ebp * 1);  // 00527B3B mov edx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 00527B3E add eax, ebp
    Push(c, 0x3F800000u);  // 00527B40 push 0x3F800000
    Push(c, c.edx);  // 00527B45 push edx
    CallAt(c, R32(0x922DF4u), 0x00527B4C);  // 00527B46 call [0x00922DF4]
    c.edi = R32(0x921DBCu);  // 00527B4C mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x868u);  // 00527B52 mov eax, [edi+0x868]
    c.edi = c.edi + 0x860u;  // 00527B58 add edi, 0x860
    c.esp = c.esp + 0x8u;  // 00527B5E add esp, 0x08
    if (c.ebx >= c.eax) {  // 00527B63 jb 0x00527B71
        c.eax = c.esi + 0x3u;  // 00527B65 lea eax, [esi+0x03]
        Push(c, c.eax);  // 00527B68 push eax
        Push(c, c.esi);  // 00527B69 push esi
        c.ecx = c.edi;  // 00527B6A mov ecx, edi
        CallAt(c, 0x00015A90, 0x00527B71);  // 00527B6C call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00527B71 mov eax, [edi]
    c.ecx = R32(c.eax + c.ebp * 1);  // 00527B73 mov ecx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 00527B76 add eax, ebp
    Push(c, 0x49742400u);  // 00527B78 push 0x49742400
    Push(c, c.ecx);  // 00527B7D push ecx
    CallAt(c, R32(0x922D0Cu), 0x00527B84);  // 00527B7E call [0x00922D0C]
    c.edi = R32(0x921DBCu);  // 00527B84 mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x868u);  // 00527B8A mov eax, [edi+0x868]
    c.edi = c.edi + 0x860u;  // 00527B90 add edi, 0x860
    c.esp = c.esp + 0x8u;  // 00527B96 add esp, 0x08
    if (c.ebx >= c.eax) {  // 00527B9B jb 0x00527BA9
        c.edx = c.esi + 0x3u;  // 00527B9D lea edx, [esi+0x03]
        Push(c, c.edx);  // 00527BA0 push edx
        Push(c, c.esi);  // 00527BA1 push esi
        c.ecx = c.edi;  // 00527BA2 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00527BA9);  // 00527BA4 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00527BA9 mov eax, [edi]
    c.eax = c.eax + c.ebp;  // 00527BAB add eax, ebp
    c.eax = R32(c.eax);  // 00527BAD mov eax, [eax]
    Push(c, 0x0u);  // 00527BAF push 0x00
    Push(c, c.eax);  // 00527BB1 push eax
    CallAt(c, R32(0x922D24u), 0x00527BB8);  // 00527BB2 call [0x00922D24]
    c.edi = R32(0x921DBCu);  // 00527BB8 mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x868u);  // 00527BBE mov eax, [edi+0x868]
    c.edi = c.edi + 0x860u;  // 00527BC4 add edi, 0x860
    c.esp = c.esp + 0x8u;  // 00527BCA add esp, 0x08
    if (c.ebx >= c.eax) {  // 00527BCF jb 0x00527BDD
        c.ecx = c.esi + 0x3u;  // 00527BD1 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 00527BD4 push ecx
        Push(c, c.esi);  // 00527BD5 push esi
        c.ecx = c.edi;  // 00527BD6 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00527BDD);  // 00527BD8 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00527BDD mov eax, [edi]
    c.edx = R32(c.eax + c.ebp * 1);  // 00527BDF mov edx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 00527BE2 add eax, ebp
    Push(c, 0x7D0u);  // 00527BE4 push 0x7D0
    Push(c, c.edx);  // 00527BE9 push edx
    CallAt(c, R32(0x922B94u), 0x00527BF0);  // 00527BEA call [0x00922B94]
    c.edi = R32(0x921DBCu);  // 00527BF0 mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x868u);  // 00527BF6 mov eax, [edi+0x868]
    c.edi = c.edi + 0x860u;  // 00527BFC add edi, 0x860
    c.esp = c.esp + 0x8u;  // 00527C02 add esp, 0x08
    if (c.ebx >= c.eax) {  // 00527C07 jb 0x00527C15
        c.eax = c.esi + 0x3u;  // 00527C09 lea eax, [esi+0x03]
        Push(c, c.eax);  // 00527C0C push eax
        Push(c, c.esi);  // 00527C0D push esi
        c.ecx = c.edi;  // 00527C0E mov ecx, edi
        CallAt(c, 0x00015A90, 0x00527C15);  // 00527C10 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00527C15 mov eax, [edi]
    c.edi = R32(c.eax + c.ebp * 1);  // 00527C17 mov edi, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 00527C1A add eax, ebp
    Push(c, 0xCu);  // 00527C1C push 0x0C
    CallAt(c, R32(0x922928u), 0x00527C24);  // 00527C1E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00527C24 add esp, 0x04
    if (c.eax != 0) {  // 00527C29 jz 0x00527C3D
        W32(c.eax, 0x7F5BA0u);  // 00527C2B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EDE40u);  // 00527C31 mov dword ptr [eax+0x04], 0x4EDE40
        W32(c.eax + 0x8u, c.edi);  // 00527C38 mov [eax+0x08], edi
        goto loc_00527C3F;  // 00527C3B jmp 0x00527C3F
    }
    c.eax = 0u;  // 00527C3D xor eax, eax
loc_00527C3F:
    Push(c, 0x0u);  // 00527C3F push 0x00
    Push(c, c.eax);  // 00527C41 push eax
    Push(c, c.edi);  // 00527C42 push edi
    Push(c, 0x0u);  // 00527C43 push 0x00
    Push(c, 0x0u);  // 00527C45 push 0x00
    Push(c, 0x0u);  // 00527C47 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00527C4F);  // 00527C49 call [0x0092216C]
    c.edi = R32(0x921DBCu);  // 00527C4F mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x868u);  // 00527C55 mov eax, [edi+0x868]
    c.edi = c.edi + 0x860u;  // 00527C5B add edi, 0x860
    c.esp = c.esp + 0x18u;  // 00527C61 add esp, 0x18
    if (c.ebx >= c.eax) {  // 00527C66 jb 0x00527C74
        c.ecx = c.esi + 0x3u;  // 00527C68 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 00527C6B push ecx
        Push(c, c.esi);  // 00527C6C push esi
        c.ecx = c.edi;  // 00527C6D mov ecx, edi
        CallAt(c, 0x00015A90, 0x00527C74);  // 00527C6F call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00527C74 mov eax, [edi]
    c.edi = R32(c.eax + c.ebp * 1);  // 00527C76 mov edi, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 00527C79 add eax, ebp
    Push(c, 0x10u);  // 00527C7B push 0x10
    CallAt(c, R32(0x922928u), 0x00527C83);  // 00527C7D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00527C83 add esp, 0x04
    if (c.eax != 0) {  // 00527C88 jz 0x00527C9F
        W32(c.eax, 0x7F4A1Cu);  // 00527C8A mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x5272D0u);  // 00527C90 mov dword ptr [eax+0x04], 0x5272D0
        W32(c.eax + 0x8u, c.edi);  // 00527C97 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 00527C9A mov [eax+0x0C], esi
        goto loc_00527CA1;  // 00527C9D jmp 0x00527CA1
    }
    c.eax = 0u;  // 00527C9F xor eax, eax
loc_00527CA1:
    Push(c, 0x0u);  // 00527CA1 push 0x00
    Push(c, c.eax);  // 00527CA3 push eax
    Push(c, c.edi);  // 00527CA4 push edi
    Push(c, 0x0u);  // 00527CA5 push 0x00
    Push(c, 0x0u);  // 00527CA7 push 0x00
    Push(c, 0x0u);  // 00527CA9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00527CB1);  // 00527CAB call [0x0092216C]
    Push(c, 0x3F800000u);  // 00527CB1 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00527CBB);  // 00527CB6 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 00527CBB mov eax, [0x00921DBC]
    c.esp = c.esp + 0x1Cu;  // 00527CC0 add esp, 0x1C
    if (c.eax != 0) {  // 00527CC5 jz 0x00527CCC
        c.ebx = c.eax + 0x4u;  // 00527CC7 lea ebx, [eax+0x04]
        goto loc_00527CCE;  // 00527CCA jmp 0x00527CCE
    }
    c.ebx = 0u;  // 00527CCC xor ebx, ebx
loc_00527CCE:
    c.ecx = R32(c.eax + 0x868u);  // 00527CCE mov ecx, [eax+0x868]
    c.edi = c.eax + 0x860u;  // 00527CD4 lea edi, [eax+0x860]
    c.eax = c.esi - 0x1u;  // 00527CDA lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 00527CDF jb 0x00527CED
        c.edx = c.esi + 0x3u;  // 00527CE1 lea edx, [esi+0x03]
        Push(c, c.edx);  // 00527CE4 push edx
        Push(c, c.esi);  // 00527CE5 push esi
        c.ecx = c.edi;  // 00527CE6 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00527CED);  // 00527CE8 call 0x00015A90
    }
    c.edi = R32(c.edi);  // 00527CED mov edi, [edi]
    c.ebx = R32(c.ebx);  // 00527CEF mov ebx, [ebx]
    Push(c, 0x10u);  // 00527CF1 push 0x10
    c.edi = c.edi + c.ebp;  // 00527CF3 add edi, ebp
    CallAt(c, R32(0x922928u), 0x00527CFB);  // 00527CF5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00527CFB add esp, 0x04
    if (c.eax != 0) {  // 00527D00 jz 0x00527D19
        W32(c.eax, 0x7F4A28u);  // 00527D02 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x4F2190u);  // 00527D08 mov dword ptr [eax+0x04], 0x4F2190
        W32(c.eax + 0x8u, c.ebx);  // 00527D0F mov [eax+0x08], ebx
        c.ecx = R32(c.edi);  // 00527D12 mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 00527D14 mov [eax+0x0C], ecx
        goto loc_00527D1B;  // 00527D17 jmp 0x00527D1B
    }
    c.eax = 0u;  // 00527D19 xor eax, eax
loc_00527D1B:
    Push(c, 0x0u);  // 00527D1B push 0x00
    Push(c, c.eax);  // 00527D1D push eax
    Push(c, c.ebx);  // 00527D1E push ebx
    Push(c, 0x0u);  // 00527D1F push 0x00
    Push(c, 0x0u);  // 00527D21 push 0x00
    Push(c, 0x0u);  // 00527D23 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00527D2B);  // 00527D25 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00527D2B add esp, 0x18
loc_00527D2E:
    c.edi = R32(0x921DBCu);  // 00527D2E mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x868u);  // 00527D34 mov eax, [edi+0x868]
    c.esi = c.esi + 1u;  // 00527D3A inc esi
    c.edx = c.esi - 0x1u;  // 00527D3B lea edx, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 00527D3E add ebp, 0x04
    if (int32_t(c.edx) < int32_t(c.eax)) goto loc_00527AE0;  // 00527D43 jl 0x00527AE0
    c.ecx = R32(c.esp + 0x18u);  // 00527D49 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 00527D4D pop edi
    c.esi = Pop(c);  // 00527D4E pop esi
    c.ebp = Pop(c);  // 00527D4F pop ebp
    W32(c.fs_base, c.ecx);  // 00527D50 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00527D57 pop ebx
    c.esp = c.esp + 0x14u;  // 00527D58 add esp, 0x14
    return Ret(c);  // 00527D5B ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004F3B00) { decomp::BroLvl_kasserine_pass_Wait_4F3B00(ctx); }
DECOMP_FUNC(00501B10) { decomp::BroLvl_kasserine_pass_Event4SpawnHassler_WaitNotify_501B10(ctx); }
DECOMP_FUNC(00508B80) { decomp::BroLvl_kasserine_pass_Event1MountHalftrack_WaitNotifyLoop_508B80(ctx); }
DECOMP_FUNC(0050F170) { decomp::BroLvl_kasserine_pass_StuartPassengerDrive_WaitTillLoop_50F170(ctx); }
DECOMP_FUNC(00520F50) { decomp::BroLvl_kasserine_pass_Event7Demine_WaitLoop_520F50(ctx); }
DECOMP_FUNC(00523E50) { decomp::BroLvl_kasserine_pass_Event9SdkCharge_WaitOnObject_523E50(ctx); }
DECOMP_FUNC(00527AD5) { decomp::BroLvl_kasserine_pass_WaitLoop_527AD5(ctx); }
