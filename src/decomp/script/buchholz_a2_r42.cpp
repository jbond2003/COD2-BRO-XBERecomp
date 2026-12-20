// script / BUCHHOLZ mission section, agent 2 round 42: buchholz level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_buchholz_HashScriptString_EndOn_kill_kill (0077B1E0): calls Scr_HashScriptString ("kill_kill_"), the script interface's Scr_EndOn, Scr_Wait, BroLvl_buchholz_SpawnedEntsLoop, BroLvl_buchholz_GetSpawnedEnts, the script interface's Scr_RandomIntRange, DynArray_Resize, the script interface's GScr_IsAlive, the script interface's Scr_RandomFloatRange, Scr_Wait, DynArray_Resize, the script interface's Ent_Set29C, DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, DynArray_Resize, the script interface's GScr_IsAlive, the script interface's Scr_RandomFloatRange, Scr_Wait, DynArray_Resize, the script interface's Ent_Set29C, DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, Scr_StartThread_ent_str_PROLOGUE, Scr_Free; sets to 1 the bytes +0x48, +0x48 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_buchholz_HashScriptString_EndOn_kill_kill(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0077B1E0 push 0xFFFFFFFF
    Push(c, 0x368D0Eu);  // 0077B1E2 push 0x368D0E
    c.eax = R32(c.fs_base);  // 0077B1E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0077B1ED push eax
    W32(c.fs_base, c.esp);  // 0077B1EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 0077B1F5 sub esp, 0x30
    Push(c, c.ebx);  // 0077B1F8 push ebx
    Push(c, c.ebp);  // 0077B1F9 push ebp
    Push(c, c.esi);  // 0077B1FA push esi
    Push(c, c.edi);  // 0077B1FB push edi
    c.edi = 0u;  // 0077B1FC xor edi, edi
    Push(c, 0x8211FCu);  // 0077B1FE push 0x8211FC
    c.ecx = c.esp + 0x14u;  // 0077B203 lea ecx, [esp+0x14]
    W32(c.esp + 0x4Cu, c.edi);  // 0077B207 mov [esp+0x4C], edi
    CallAt(c, 0x0011EB50, 0x0077B210);  // 0077B20B call 0x0011EB50
    c.esi = R32(0x922078u);  // 0077B210 mov esi, [0x00922078]
    ua = c.esi; ub = c.edi;
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 0077B218 mov byte ptr [esp+0x48], 0x01
    if (ua != ub) {  // 0077B21D jz 0x0077B224
        c.esi = c.esi + 0x4u;  // 0077B21F add esi, 0x04
        goto loc_0077B226;  // 0077B222 jmp 0x0077B226
    }
    c.esi = 0u;  // 0077B224 xor esi, esi
loc_0077B226:
    c.eax = c.esp + 0x54u;  // 0077B226 lea eax, [esp+0x54]
    Push(c, c.eax);  // 0077B22A push eax
    c.ecx = c.esp + 0x14u;  // 0077B22B lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0077B22F push ecx
    c.edx = c.esp + 0x1Cu;  // 0077B230 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0077B234 push edx
    CallAt(c, 0x0011E340, 0x0077B23A);  // 0077B235 call 0x0011E340
    c.esi = R32(c.esi);  // 0077B23A mov esi, [esi]
    Push(c, c.eax);  // 0077B23C push eax
    c.eax = c.esp + 0x28u;  // 0077B23D lea eax, [esp+0x28]
    Push(c, c.eax);  // 0077B241 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 0077B242 mov byte ptr [esp+0x5C], 0x02
    CallAt(c, 0x0011D8B0, 0x0077B24C);  // 0077B247 call 0x0011D8B0
    c.eax = R32(c.eax);  // 0077B24C mov eax, [eax]
    Push(c, c.eax);  // 0077B24E push eax
    Push(c, c.esi);  // 0077B24F push esi
    CallAt(c, R32(0x922188u), 0x0077B256);  // 0077B250 call [0x00922188]
    c.esp = c.esp + 0x1Cu;  // 0077B256 add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 0077B259 lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 0077B25D mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011D640, 0x0077B267);  // 0077B262 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0077B267 lea ecx, [esp+0x10]
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 0077B26B mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x0011D640, 0x0077B275);  // 0077B270 call 0x0011D640
    c.ecx = R32(c.esp + 0x58u);  // 0077B275 mov ecx, [esp+0x58]
    Push(c, c.ecx);  // 0077B279 push ecx
    CallAt(c, 0x0011E4F0, 0x0077B27F);  // 0077B27A call 0x0011E4F0
    c.edx = c.esp + 0x58u;  // 0077B27F lea edx, [esp+0x58]
    c.ecx = c.esp;  // 0077B283 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0077B285 mov [esp+0x1C], esp
    Push(c, c.edx);  // 0077B289 push edx
    CallAt(c, 0x0011D5E0, 0x0077B28F);  // 0077B28A call 0x0011D5E0
    CallAt(c, 0x0076DCC0, 0x0077B294);  // 0077B28F call 0x0076DCC0
    c.eax = c.esp + 0x58u;  // 0077B294 lea eax, [esp+0x58]
    c.ecx = c.esp;  // 0077B298 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0077B29A mov [esp+0x1C], esp
    Push(c, c.eax);  // 0077B29E push eax
    CallAt(c, 0x0011D5E0, 0x0077B2A4);  // 0077B29F call 0x0011D5E0
    c.ecx = c.esp + 0x20u;  // 0077B2A4 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0077B2A8 push ecx
    CallAt(c, 0x0076B780, 0x0077B2AE);  // 0077B2A9 call 0x0076B780
    c.esp = c.esp + 0x8u;  // 0077B2AE add esp, 0x08
    c.eax = R32(c.esp + 0x24u);  // 0077B2B1 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x5Cu);  // 0077B2B5 mov ecx, [esp+0x5C]
    ua = c.ecx; ub = R32(0x922EC0u);
    c.ebx = c.eax;  // 0077B2BF mov ebx, eax
    W8(c.esp + 0x48u, uint8_t(0x3u));  // 0077B2C1 mov byte ptr [esp+0x48], 0x03
    W32(c.esp + 0x18u, c.ebx);  // 0077B2C6 mov [esp+0x18], ebx
    if (ua == ub) goto loc_0077B480;  // 0077B2CA jz 0x0077B480
    c.ebp = 0u;  // 0077B2D0 xor ebp, ebp
    c.eax = 0u;  // 0077B2D2 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 0077B2D6 setnle al
    W32(c.esp + 0x10u, c.edi);  // 0077B2D9 mov [esp+0x10], edi
    W32(c.esp + 0x14u, c.ebp);  // 0077B2DD mov [esp+0x14], ebp
    if (c.eax == c.edi) goto loc_0077B640;  // 0077B2E3 jz 0x0077B640
    c.esp = c.esp;  // 0077B2E9 lea esp, [esp]
loc_0077B2F0:
    Push(c, c.ebx);  // 0077B2F0 push ebx
    Push(c, 0x0u);  // 0077B2F1 push 0x00
    CallAt(c, R32(0x922234u), 0x0077B2F9);  // 0077B2F3 call [0x00922234]
    c.esi = c.eax;  // 0077B2F9 mov esi, eax
    c.eax = R32(c.esp + 0x2Cu);  // 0077B2FB mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 0077B2FF add esp, 0x08
    if (c.esi >= c.eax) {  // 0077B304 jb 0x0077B317
        c.eax = c.esi + 0x4u;  // 0077B306 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0077B309 push eax
        c.ecx = c.esi + 0x1u;  // 0077B30A lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0077B30D push ecx
        c.ecx = c.esp + 0x24u;  // 0077B30E lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x0077B317);  // 0077B312 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x1Cu);  // 0077B317 mov edx, [esp+0x1C]
    c.edi = c.esi * 4;  // 0077B31B lea edi, [esi*4]
    c.eax = c.edi + c.edx * 1;  // 0077B322 lea eax, [edi+edx*1]
    c.eax = R32(c.eax);  // 0077B325 mov eax, [eax]
    Push(c, c.eax);  // 0077B327 push eax
    CallAt(c, R32(0x922210u), 0x0077B32E);  // 0077B328 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0077B32E add esp, 0x04
    if (c.eax == 0) goto loc_0077B44C;  // 0077B333 jz 0x0077B44C
    Push(c, 0x40400000u);  // 0077B339 push 0x40400000
    Push(c, 0x3F800000u);  // 0077B33E push 0x3F800000
    CallAt(c, R32(0x922238u), 0x0077B349);  // 0077B343 call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 0077B349 fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 0077B34D add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x0077B355);  // 0077B350 call 0x0011E4F0
    c.eax = R32(c.esp + 0x28u);  // 0077B355 mov eax, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 0077B359 add esp, 0x04
    if (c.esi >= c.eax) {  // 0077B35E jb 0x0077B371
        c.ecx = c.esi + 0x4u;  // 0077B360 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0077B363 push ecx
        c.edx = c.esi + 0x1u;  // 0077B364 lea edx, [esi+0x01]
        Push(c, c.edx);  // 0077B367 push edx
        c.ecx = c.esp + 0x24u;  // 0077B368 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x0077B371);  // 0077B36C call 0x00015A90
    }
    c.eax = R32(c.esp + 0x1Cu);  // 0077B371 mov eax, [esp+0x1C]
    c.eax = c.eax + c.edi;  // 0077B375 add eax, edi
    c.eax = R32(c.eax);  // 0077B377 mov eax, [eax]
    Push(c, 0x1u);  // 0077B379 push 0x01
    Push(c, c.eax);  // 0077B37B push eax
    CallAt(c, R32(0x92255Cu), 0x0077B382);  // 0077B37C call [0x0092255C]
    c.eax = R32(c.esp + 0x2Cu);  // 0077B382 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 0077B386 add esp, 0x08
    if (c.esi >= c.eax) {  // 0077B38B jb 0x0077B39E
        c.edx = c.esi + 0x4u;  // 0077B38D lea edx, [esi+0x04]
        Push(c, c.edx);  // 0077B390 push edx
        c.eax = c.esi + 0x1u;  // 0077B391 lea eax, [esi+0x01]
        Push(c, c.eax);  // 0077B394 push eax
        c.ecx = c.esp + 0x24u;  // 0077B395 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x0077B39E);  // 0077B399 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 0077B39E mov ecx, [esp+0x1C]
    c.edx = R32(c.edi + c.ecx * 1);  // 0077B3A2 mov edx, [edi+ecx*1]
    c.eax = c.edi + c.ecx * 1;  // 0077B3A5 lea eax, [edi+ecx*1]
    Push(c, c.edx);  // 0077B3A8 push edx
    c.eax = c.esp + 0x38u;  // 0077B3A9 lea eax, [esp+0x38]
    Push(c, c.eax);  // 0077B3AD push eax
    CallAt(c, R32(0x922B20u), 0x0077B3B4);  // 0077B3AE call [0x00922B20]
    c.ecx = R32(c.eax);  // 0077B3B4 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 0077B3B6 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 0077B3BA mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 0077B3BD mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 0077B3C1 mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.eax);  // 0077B3C4 mov [esp+0x38], eax
    c.eax = R32(c.esp + 0x2Cu);  // 0077B3C8 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 0077B3CC add esp, 0x08
    if (c.esi >= c.eax) {  // 0077B3D1 jb 0x0077B3E4
        c.edx = c.esi + 0x4u;  // 0077B3D3 lea edx, [esi+0x04]
        Push(c, c.edx);  // 0077B3D6 push edx
        c.eax = c.esi + 0x1u;  // 0077B3D7 lea eax, [esi+0x01]
        Push(c, c.eax);  // 0077B3DA push eax
        c.ecx = c.esp + 0x24u;  // 0077B3DB lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x0077B3E4);  // 0077B3DF call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 0077B3E4 mov ecx, [esp+0x1C]
    c.edx = R32(c.edi + c.ecx * 1);  // 0077B3E8 mov edx, [edi+ecx*1]
    c.eax = c.edi + c.ecx * 1;  // 0077B3EB lea eax, [edi+ecx*1]
    Push(c, c.edx);  // 0077B3EE push edx
    CallAt(c, R32(0x922B90u), 0x0077B3F5);  // 0077B3EF call [0x00922B90]
    c.ebp = c.eax;  // 0077B3F5 mov ebp, eax
    c.eax = R32(c.esp + 0x28u);  // 0077B3F7 mov eax, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 0077B3FB add esp, 0x04
    if (c.esi < c.eax) {  // 0077B400 jnb 0x0077B40A
        c.eax = R32(c.esp + 0x1Cu);  // 0077B402 mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 0077B406 add eax, edi
        goto loc_0077B420;  // 0077B408 jmp 0x0077B420
    }
    c.ecx = c.esi + 0x4u;  // 0077B40A lea ecx, [esi+0x04]
    Push(c, c.ecx);  // 0077B40D push ecx
    c.esi = c.esi + 1u;  // 0077B40E inc esi
    Push(c, c.esi);  // 0077B40F push esi
    c.ecx = c.esp + 0x24u;  // 0077B410 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x0077B419);  // 0077B414 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 0077B419 mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 0077B41D lea eax, [edi+edx*1]
loc_0077B420:
    c.eax = R32(c.eax);  // 0077B420 mov eax, [eax]
    c.ecx = c.ebp + c.ebp * 1;  // 0077B422 lea ecx, [ebp+ebp*1]
    W32(c.esp + 0x18u, c.ecx);  // 0077B426 mov [esp+0x18], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0077B42A fild [esp+0x18]
    c.edx = c.esp + 0x28u;  // 0077B42E lea edx, [esp+0x28]
    Push(c, c.edx);  // 0077B432 push edx
    FstpF(c, c.esp + 0x1Cu);  // 0077B433 fstp [esp+0x1C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0077B437 mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0077B43B push ecx
    Push(c, c.eax);  // 0077B43C push eax
    CallAt(c, R32(0x922558u), 0x0077B443);  // 0077B43D call [0x00922558]
    c.ebp = R32(c.esp + 0x20u);  // 0077B443 mov ebp, [esp+0x20]
    c.esp = c.esp + 0xCu;  // 0077B447 add esp, 0x0C
    goto loc_0077B463;  // 0077B44A jmp 0x0077B463
loc_0077B44C:
    c.eax = R32(c.esp + 0x10u);  // 0077B44C mov eax, [esp+0x10]
    c.eax = c.eax + 1u;  // 0077B450 inc eax
    c.edx = 0u;  // 0077B451 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ebx)) ? 1u : 0u);  // 0077B455 setl dl
    W32(c.esp + 0x10u, c.eax);  // 0077B458 mov [esp+0x10], eax
    c.eax = c.edx;  // 0077B45C mov eax, edx
    if (c.eax == 0) goto loc_0077B463;  // 0077B460 jz 0x0077B463
    c.ebp = c.ebp - 1u;  // 0077B462 dec ebp
loc_0077B463:
    c.edx = R32(c.esp + 0x5Cu);  // 0077B463 mov edx, [esp+0x5C]
    c.ebp = c.ebp + 1u;  // 0077B467 inc ebp
    c.eax = 0u;  // 0077B468 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) < int32_t(c.edx)) ? 1u : 0u);  // 0077B46C setl al
    W32(c.esp + 0x14u, c.ebp);  // 0077B46F mov [esp+0x14], ebp
    if (c.eax != 0) goto loc_0077B2F0;  // 0077B475 jnz 0x0077B2F0
    goto loc_0077B640;  // 0077B47B jmp 0x0077B640
loc_0077B480:
    c.ecx = 0u;  // 0077B480 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 0077B484 setnle cl
    if (c.ecx == c.edi) goto loc_0077B60B;  // 0077B489 jz 0x0077B60B
    c.esi = 0x1u;  // 0077B48F mov esi, 0x01
    goto loc_0077B4A0;  // 0077B494 jmp 0x0077B4A0
loc_0077B496:
    c.eax = R32(c.esp + 0x24u);  // 0077B496 mov eax, [esp+0x24]
    c.ebx = c.ebx;  // 0077B49A lea ebx, [ebx]
loc_0077B4A0:
    c.ebp = c.esi - 0x1u;  // 0077B4A0 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 0077B4A5 jnb 0x0077B4AF
        c.eax = R32(c.esp + 0x1Cu);  // 0077B4A7 mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 0077B4AB add eax, edi
        goto loc_0077B4C4;  // 0077B4AD jmp 0x0077B4C4
    }
    c.ecx = c.esi + 0x3u;  // 0077B4AF lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0077B4B2 push ecx
    Push(c, c.esi);  // 0077B4B3 push esi
    c.ecx = c.esp + 0x24u;  // 0077B4B4 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x0077B4BD);  // 0077B4B8 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 0077B4BD mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 0077B4C1 lea eax, [edi+edx*1]
loc_0077B4C4:
    c.eax = R32(c.eax);  // 0077B4C4 mov eax, [eax]
    Push(c, c.eax);  // 0077B4C6 push eax
    CallAt(c, R32(0x922210u), 0x0077B4CD);  // 0077B4C7 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0077B4CD add esp, 0x04
    if (c.eax == 0) goto loc_0077B5F5;  // 0077B4D2 jz 0x0077B5F5
    Push(c, 0x40400000u);  // 0077B4D8 push 0x40400000
    Push(c, 0x3F800000u);  // 0077B4DD push 0x3F800000
    CallAt(c, R32(0x922238u), 0x0077B4E8);  // 0077B4E2 call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 0077B4E8 fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 0077B4EC add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x0077B4F4);  // 0077B4EF call 0x0011E4F0
    c.eax = R32(c.esp + 0x28u);  // 0077B4F4 mov eax, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 0077B4F8 add esp, 0x04
    if (c.ebp < c.eax) {  // 0077B4FD jnb 0x0077B507
        c.eax = R32(c.esp + 0x1Cu);  // 0077B4FF mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 0077B503 add eax, edi
        goto loc_0077B51C;  // 0077B505 jmp 0x0077B51C
    }
    c.ecx = c.esi + 0x3u;  // 0077B507 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0077B50A push ecx
    Push(c, c.esi);  // 0077B50B push esi
    c.ecx = c.esp + 0x24u;  // 0077B50C lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x0077B515);  // 0077B510 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 0077B515 mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 0077B519 lea eax, [edi+edx*1]
loc_0077B51C:
    c.eax = R32(c.eax);  // 0077B51C mov eax, [eax]
    Push(c, 0x1u);  // 0077B51E push 0x01
    Push(c, c.eax);  // 0077B520 push eax
    CallAt(c, R32(0x92255Cu), 0x0077B527);  // 0077B521 call [0x0092255C]
    c.eax = R32(c.esp + 0x2Cu);  // 0077B527 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 0077B52B add esp, 0x08
    if (c.ebp < c.eax) {  // 0077B530 jnb 0x0077B53A
        c.eax = R32(c.esp + 0x1Cu);  // 0077B532 mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 0077B536 add eax, edi
        goto loc_0077B54F;  // 0077B538 jmp 0x0077B54F
    }
    c.ecx = c.esi + 0x3u;  // 0077B53A lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0077B53D push ecx
    Push(c, c.esi);  // 0077B53E push esi
    c.ecx = c.esp + 0x24u;  // 0077B53F lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x0077B548);  // 0077B543 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 0077B548 mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 0077B54C lea eax, [edi+edx*1]
loc_0077B54F:
    c.eax = R32(c.eax);  // 0077B54F mov eax, [eax]
    Push(c, c.eax);  // 0077B551 push eax
    c.ecx = c.esp + 0x38u;  // 0077B552 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0077B556 push ecx
    CallAt(c, R32(0x922B20u), 0x0077B55D);  // 0077B557 call [0x00922B20]
    c.edx = R32(c.eax);  // 0077B55D mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 0077B55F mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 0077B563 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 0077B566 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 0077B56A mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x2Cu);  // 0077B56D mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 0077B571 add esp, 0x08
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x30u, c.edx);  // 0077B576 mov [esp+0x30], edx
    if (ua < ub) {  // 0077B57A jnb 0x0077B584
        c.eax = R32(c.esp + 0x1Cu);  // 0077B57C mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 0077B580 add eax, edi
        goto loc_0077B599;  // 0077B582 jmp 0x0077B599
    }
    c.ecx = c.esi + 0x3u;  // 0077B584 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0077B587 push ecx
    Push(c, c.esi);  // 0077B588 push esi
    c.ecx = c.esp + 0x24u;  // 0077B589 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x0077B592);  // 0077B58D call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 0077B592 mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 0077B596 lea eax, [edi+edx*1]
loc_0077B599:
    c.eax = R32(c.eax);  // 0077B599 mov eax, [eax]
    Push(c, c.eax);  // 0077B59B push eax
    CallAt(c, R32(0x922B90u), 0x0077B5A2);  // 0077B59C call [0x00922B90]
    c.ebx = c.eax;  // 0077B5A2 mov ebx, eax
    c.eax = R32(c.esp + 0x28u);  // 0077B5A4 mov eax, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 0077B5A8 add esp, 0x04
    if (c.ebp < c.eax) {  // 0077B5AD jnb 0x0077B5B8
        c.ecx = R32(c.esp + 0x1Cu);  // 0077B5AF mov ecx, [esp+0x1C]
        c.eax = c.edi + c.ecx * 1;  // 0077B5B3 lea eax, [edi+ecx*1]
        goto loc_0077B5CC;  // 0077B5B6 jmp 0x0077B5CC
    }
    c.edx = c.esi + 0x3u;  // 0077B5B8 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0077B5BB push edx
    Push(c, c.esi);  // 0077B5BC push esi
    c.ecx = c.esp + 0x24u;  // 0077B5BD lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x0077B5C6);  // 0077B5C1 call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 0077B5C6 mov eax, [esp+0x1C]
    c.eax = c.eax + c.edi;  // 0077B5CA add eax, edi
loc_0077B5CC:
    c.eax = R32(c.eax);  // 0077B5CC mov eax, [eax]
    c.ecx = c.ebx + c.ebx * 1;  // 0077B5CE lea ecx, [ebx+ebx*1]
    W32(c.esp + 0x5Cu, c.ecx);  // 0077B5D1 mov [esp+0x5C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x5Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0077B5D5 fild [esp+0x5C]
    c.edx = c.esp + 0x28u;  // 0077B5D9 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0077B5DD push edx
    FstpF(c, c.esp + 0x60u);  // 0077B5DE fstp [esp+0x60]
    c.ecx = R32(c.esp + 0x60u);  // 0077B5E2 mov ecx, [esp+0x60]
    Push(c, c.ecx);  // 0077B5E6 push ecx
    Push(c, c.eax);  // 0077B5E7 push eax
    CallAt(c, R32(0x922558u), 0x0077B5EE);  // 0077B5E8 call [0x00922558]
    c.ebx = R32(c.esp + 0x24u);  // 0077B5EE mov ebx, [esp+0x24]
    c.esp = c.esp + 0xCu;  // 0077B5F2 add esp, 0x0C
loc_0077B5F5:
    c.esi = c.esi + 1u;  // 0077B5F5 inc esi
    c.eax = 0u;  // 0077B5F6 xor eax, eax
    c.edi = c.edi + 0x4u;  // 0077B5F8 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 0077B5FB lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ebx)) ? 1u : 0u);  // 0077B600 setl al
    if (c.eax != 0) goto loc_0077B496;  // 0077B605 jnz 0x0077B496
loc_0077B60B:
    c.eax = R32(0x922078u);  // 0077B60B mov eax, [0x00922078]
    if (c.eax != 0) {  // 0077B612 jz 0x0077B619
        c.eax = c.eax + 0x4u;  // 0077B614 add eax, 0x04
        goto loc_0077B61B;  // 0077B617 jmp 0x0077B61B
    }
    c.eax = 0u;  // 0077B619 xor eax, eax
loc_0077B61B:
    c.edx = R32(c.eax);  // 0077B61B mov edx, [eax]
    c.ecx = c.esp + 0x54u;  // 0077B61D lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 0077B621 push ecx
    Push(c, c.ecx);  // 0077B622 push ecx
    c.ecx = c.esp;  // 0077B623 mov ecx, esp
    W32(c.esp + 0x64u, c.esp);  // 0077B625 mov [esp+0x64], esp
    Push(c, 0x77B060u);  // 0077B629 push 0x77B060
    Push(c, 0x0u);  // 0077B62E push 0x00
    Push(c, 0x0u);  // 0077B630 push 0x00
    Push(c, 0x0u);  // 0077B632 push 0x00
    Push(c, 0x0u);  // 0077B634 push 0x00
    W32(c.ecx, c.edx);  // 0077B636 mov [ecx], edx
    CallAt(c, 0x0045A7C0, 0x0077B63D);  // 0077B638 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0077B63D add esp, 0x1C
loc_0077B640:
    c.eax = R32(c.esp + 0x1Cu);  // 0077B640 mov eax, [esp+0x1C]
    ua = c.eax;
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 0077B646 mov byte ptr [esp+0x48], 0x00
    if (ua != 0) {  // 0077B64B jz 0x0077B656
        Push(c, c.eax);  // 0077B64D push eax
        CallAt(c, 0x002F5E10, 0x0077B653);  // 0077B64E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0077B653 add esp, 0x04
    }
    c.ecx = c.esp + 0x54u;  // 0077B656 lea ecx, [esp+0x54]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 0077B65A mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0077B667);  // 0077B662 call 0x0011D640
    c.ecx = R32(c.esp + 0x40u);  // 0077B667 mov ecx, [esp+0x40]
    c.edi = Pop(c);  // 0077B66B pop edi
    c.esi = Pop(c);  // 0077B66C pop esi
    c.ebp = Pop(c);  // 0077B66D pop ebp
    W32(c.fs_base, c.ecx);  // 0077B66E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0077B675 pop ebx
    c.esp = c.esp + 0x3Cu;  // 0077B676 add esp, 0x3C
    return Ret(c);  // 0077B679 ret
}

// BroLvl_buchholz_EndOn_ScrIface_Jump9E8_targetname (0077CD50): calls the script interface's Scr_EndOn (2 times), ScrIface_Jump9E8 ("targetname"), ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_ScrVehNode_GetTarget, the script interface's GScr_GetVehicleNode, BroLvl_buchholz_HashMapFindOrCtor, BroLvl_buchholz_HashMapCopyCtorB, ScrCall_ScrVehNode_GetScriptNoteworthy (2 times), Scr_HashScriptString, ScrVehNodeField_script_uniquename, Scr_HashScriptString, BroLvl_liberator_AssignVec3Array_BUCHHOLZ, ScrCall_ScrVehNode_GetTarget, ScrCall_ScrVehNode_GetTarget ("targetname"), the script interface's GScr_GetVehicleNode, BroLvl_buchholz_FreeBlocks (3 times), the script interface's GScr_Vehicle_SetWaitNode, Scr_WaitTill, BroLvl_buchholz_FreeBlocks, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, HashMap_Index_BUCHHOLZ_13, Scr_StartThreadFunctor1, BroLvl_buchholz_WaitTill_763F50, Scr_WaitTill, the script interface's GScr_DisconnectPaths, Scr_Free, HashMap_Dtor_BUCHHOLZ; sets to 1 the byte +0x90 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_buchholz_EndOn_ScrIface_Jump9E8_targetname(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0077CD50 push 0xFFFFFFFF
    Push(c, 0x368D84u);  // 0077CD52 push 0x368D84
    c.eax = R32(c.fs_base);  // 0077CD57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0077CD5D push eax
    W32(c.fs_base, c.esp);  // 0077CD5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x68u;  // 0077CD65 sub esp, 0x68
    Push(c, c.ebx);  // 0077CD68 push ebx
    Push(c, c.ebp);  // 0077CD69 push ebp
    Push(c, c.esi);  // 0077CD6A push esi
    Push(c, c.edi);  // 0077CD6B push edi
    c.edi = R32(c.esp + 0x88u);  // 0077CD6C mov edi, [esp+0x88]
    Push(c, 0x6730AE8u);  // 0077CD73 push 0x6730AE8
    Push(c, c.edi);  // 0077CD78 push edi
    CallAt(c, R32(0x922188u), 0x0077CD7F);  // 0077CD79 call [0x00922188]
    Push(c, 0x383DBF58u);  // 0077CD7F push 0x383DBF58
    Push(c, c.edi);  // 0077CD84 push edi
    CallAt(c, R32(0x922188u), 0x0077CD8B);  // 0077CD85 call [0x00922188]
    c.esp = c.esp + 0x10u;  // 0077CD8B add esp, 0x10
    Push(c, 0x82DDA8u);  // 0077CD8E push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0077CD93 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0077CD9C);  // 0077CD97 call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 0077CD9C lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0077CDA0 push eax
    Push(c, c.edi);  // 0077CDA1 push edi
    W32(c.esp + 0x88u, 0x0u);  // 0077CDA2 mov dword ptr [esp+0x88], 0x00
    CallAt(c, 0x0011DB20, 0x0077CDB2);  // 0077CDAD call 0x0011DB20
    c.esi = c.eax;  // 0077CDB2 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0077CDB4 add esp, 0x04
    if (c.esi == 0) {  // 0077CDB9 jnz 0x0077CDC0
        c.esi = 0x922E94u;  // 0077CDBB mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 0077CDC0 push 0xFD2768EA
    c.ecx = c.esi;  // 0077CDC5 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0077CDCC);  // 0077CDC7 call 0x0011DB70
    if (c.eax == 0) {  // 0077CDCE jnz 0x0077CDDE
        Push(c, 0xFFFFFFFFu);  // 0077CDD0 push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 0077CDD2 push 0xFD2768EA
        c.ecx = c.esi;  // 0077CDD7 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0077CDDE);  // 0077CDD9 call 0x0011EA10
    }
    c.ecx = c.eax;  // 0077CDDE mov ecx, eax
    CallAt(c, 0x00119BE0, 0x0077CDE5);  // 0077CDE0 call 0x00119BE0
    Push(c, 0x0u);  // 0077CDE5 push 0x00
    Push(c, 0x0u);  // 0077CDE7 push 0x00
    c.ecx = c.esp + 0x20u;  // 0077CDE9 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0077CDED push ecx
    Push(c, c.eax);  // 0077CDEE push eax
    W8(c.esp + 0x90u, uint8_t(0x1u));  // 0077CDEF mov byte ptr [esp+0x90], 0x01
    CallAt(c, R32(0x9221D0u), 0x0077CDFD);  // 0077CDF7 call [0x009221D0]
    c.esi = c.eax;  // 0077CDFD mov esi, eax
    c.esp = c.esp + 0x10u;  // 0077CDFF add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 0077CE02 lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, c.esi);  // 0077CE06 mov [esp+0x14], esi
    W8(c.esp + 0x80u, uint8_t(0x0u));  // 0077CE0A mov byte ptr [esp+0x80], 0x00
    CallAt(c, 0x0011D640, 0x0077CE17);  // 0077CE12 call 0x0011D640
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0077CE17 or ebp, 0xFFFFFFFF
    c.ecx = c.esp + 0x18u;  // 0077CE1A lea ecx, [esp+0x18]
    W32(c.esp + 0x80u, c.ebp);  // 0077CE1E mov [esp+0x80], ebp
    CallAt(c, 0x0011D640, 0x0077CE2A);  // 0077CE25 call 0x0011D640
    if (c.esi == c.ebp) goto loc_0077D1D9;  // 0077CE2C jz 0x0077D1D9
    c.ecx = R32(0x922078u);  // 0077CE32 mov ecx, [0x00922078]
    c.edx = c.esp + 0x8Cu;  // 0077CE38 lea edx, [esp+0x8C]
    Push(c, c.edx);  // 0077CE3F push edx
    c.ecx = c.ecx + 0x840u;  // 0077CE40 add ecx, 0x840
    CallAt(c, 0x0078ECC0, 0x0077CE4B);  // 0077CE46 call 0x0078ECC0
    Push(c, c.eax);  // 0077CE4B push eax
    c.ecx = c.esp + 0x48u;  // 0077CE4C lea ecx, [esp+0x48]
    CallAt(c, 0x0078D5C0, 0x0077CE55);  // 0077CE50 call 0x0078D5C0
    c.eax = R32(0x922EB4u);  // 0077CE55 mov eax, [0x00922EB4]
    c.ebx = 0x2u;  // 0077CE5A mov ebx, 0x02
    W32(c.esp + 0x80u, c.ebx);  // 0077CE5F mov [esp+0x80], ebx
    W32(c.esp + 0x38u, c.ebp);  // 0077CE66 mov [esp+0x38], ebp
    W32(c.esp + 0x3Cu, c.eax);  // 0077CE6A mov [esp+0x3C], eax
    W32(c.esp + 0x40u, c.eax);  // 0077CE6E mov [esp+0x40], eax
loc_0077CE72:
    c.eax = c.esp + 0x1Cu;  // 0077CE72 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0077CE76 push eax
    c.ecx = c.esp + 0x18u;  // 0077CE77 lea ecx, [esp+0x18]
    CallAt(c, 0x00119C90, 0x0077CE80);  // 0077CE7B call 0x00119C90
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x1Cu;  // 0077CE83 lea ecx, [esp+0x1C]
    W8(c.esp + 0x13u, uint8_t((ua != ub) ? 1u : 0u));  // 0077CE87 setnz byte ptr [esp+0x13]
    CallAt(c, 0x0011D640, 0x0077CE91);  // 0077CE8C call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 0077CE91 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) != 0) {  // 0077CE97 jz 0x0077CF20
        c.ecx = c.esp + 0x20u;  // 0077CE9D lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 0077CEA1 push ecx
        c.ecx = c.esp + 0x18u;  // 0077CEA2 lea ecx, [esp+0x18]
        W32(c.esp + 0x3Cu, c.esi);  // 0077CEA6 mov [esp+0x3C], esi
        CallAt(c, 0x00119C90, 0x0077CEAF);  // 0077CEAA call 0x00119C90
        Push(c, c.eax);  // 0077CEAF push eax
        c.edx = c.esp + 0x34u;  // 0077CEB0 lea edx, [esp+0x34]
        Push(c, c.edx);  // 0077CEB4 push edx
        W8(c.esp + 0x88u, uint8_t(0x3u));  // 0077CEB5 mov byte ptr [esp+0x88], 0x03
        CallAt(c, 0x0011D8B0, 0x0077CEC2);  // 0077CEBD call 0x0011D8B0
        c.eax = R32(c.eax);  // 0077CEC2 mov eax, [eax]
        c.esp = c.esp + 0x8u;  // 0077CEC4 add esp, 0x08
        c.ecx = c.esp + 0x20u;  // 0077CEC7 lea ecx, [esp+0x20]
        W32(c.esp + 0x3Cu, c.eax);  // 0077CECB mov [esp+0x3C], eax
        W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 0077CECF mov byte ptr [esp+0x80], bl
        CallAt(c, 0x0011D640, 0x0077CEDB);  // 0077CED6 call 0x0011D640
        c.ecx = c.esp + 0x24u;  // 0077CEDB lea ecx, [esp+0x24]
        Push(c, c.esi);  // 0077CEDF push esi
        Push(c, c.ecx);  // 0077CEE0 push ecx
        CallAt(c, 0x0018B650, 0x0077CEE6);  // 0077CEE1 call 0x0018B650
        Push(c, c.eax);  // 0077CEE6 push eax
        c.edx = c.esp + 0x40u;  // 0077CEE7 lea edx, [esp+0x40]
        Push(c, c.edx);  // 0077CEEB push edx
        W8(c.esp + 0x90u, uint8_t(0x4u));  // 0077CEEC mov byte ptr [esp+0x90], 0x04
        CallAt(c, 0x0011D8B0, 0x0077CEF9);  // 0077CEF4 call 0x0011D8B0
        c.eax = R32(c.eax);  // 0077CEF9 mov eax, [eax]
        c.esp = c.esp + 0x10u;  // 0077CEFB add esp, 0x10
        c.ecx = c.esp + 0x24u;  // 0077CEFE lea ecx, [esp+0x24]
        W32(c.esp + 0x40u, c.eax);  // 0077CF02 mov [esp+0x40], eax
        W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 0077CF06 mov byte ptr [esp+0x80], bl
        CallAt(c, 0x0011D640, 0x0077CF12);  // 0077CF0D call 0x0011D640
        c.ecx = c.esp + 0x38u;  // 0077CF12 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 0077CF16 push ecx
        c.ecx = c.esp + 0x70u;  // 0077CF17 lea ecx, [esp+0x70]
        CallAt(c, 0x0078B000, 0x0077CF20);  // 0077CF1B call 0x0078B000
    }
    c.edx = c.esp + 0x28u;  // 0077CF20 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0077CF24 push edx
    c.ecx = c.esp + 0x18u;  // 0077CF25 lea ecx, [esp+0x18]
    CallAt(c, 0x00119BE0, 0x0077CF2E);  // 0077CF29 call 0x00119BE0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x28u;  // 0077CF31 lea ecx, [esp+0x28]
    W8(c.esp + 0x13u, uint8_t((ua != ub) ? 1u : 0u));  // 0077CF35 setnz byte ptr [esp+0x13]
    CallAt(c, 0x0011D640, 0x0077CF3F);  // 0077CF3A call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 0077CF3F mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) != 0) {  // 0077CF45 jz 0x0077CFB5
        Push(c, 0x82DDA8u);  // 0077CF47 push 0x82DDA8
        c.ecx = c.esp + 0x1Cu;  // 0077CF4C lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x0077CF55);  // 0077CF50 call 0x0011EB50
        c.eax = c.esp + 0x2Cu;  // 0077CF55 lea eax, [esp+0x2C]
        Push(c, c.eax);  // 0077CF59 push eax
        c.ecx = c.esp + 0x18u;  // 0077CF5A lea ecx, [esp+0x18]
        W8(c.esp + 0x84u, uint8_t(0x5u));  // 0077CF5E mov byte ptr [esp+0x84], 0x05
        CallAt(c, 0x00119BE0, 0x0077CF6B);  // 0077CF66 call 0x00119BE0
        Push(c, 0x0u);  // 0077CF6B push 0x00
        Push(c, 0x0u);  // 0077CF6D push 0x00
        c.ecx = c.esp + 0x20u;  // 0077CF6F lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 0077CF73 push ecx
        Push(c, c.eax);  // 0077CF74 push eax
        W8(c.esp + 0x90u, uint8_t(0x6u));  // 0077CF75 mov byte ptr [esp+0x90], 0x06
        CallAt(c, R32(0x9221D0u), 0x0077CF83);  // 0077CF7D call [0x009221D0]
        c.esi = c.eax;  // 0077CF83 mov esi, eax
        c.esp = c.esp + 0x10u;  // 0077CF85 add esp, 0x10
        c.ecx = c.esp + 0x2Cu;  // 0077CF88 lea ecx, [esp+0x2C]
        W32(c.esp + 0x14u, c.esi);  // 0077CF8C mov [esp+0x14], esi
        W8(c.esp + 0x80u, uint8_t(0x5u));  // 0077CF90 mov byte ptr [esp+0x80], 0x05
        CallAt(c, 0x0011D640, 0x0077CF9D);  // 0077CF98 call 0x0011D640
        c.ecx = c.esp + 0x18u;  // 0077CF9D lea ecx, [esp+0x18]
        W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 0077CFA1 mov byte ptr [esp+0x80], bl
        CallAt(c, 0x0011D640, 0x0077CFAD);  // 0077CFA8 call 0x0011D640
        if (c.esi != c.ebp) goto loc_0077CE72;  // 0077CFAF jnz 0x0077CE72
    }
    c.ecx = R32(c.esp + 0x74u);  // 0077CFB5 mov ecx, [esp+0x74]
    c.eax = 0u;  // 0077CFB9 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 0077CFBD setnle al
    W32(c.esp + 0x28u, c.ecx);  // 0077CFC0 mov [esp+0x28], ecx
    if (c.eax == 0) goto loc_0077D188;  // 0077CFC6 jz 0x0077D188
    c.ebp = 0u;  // 0077CFCC xor ebp, ebp
    c.esi = 0x1u;  // 0077CFCE mov esi, 0x01
    goto loc_0077CFE0;  // 0077CFD3 jmp 0x0077CFE0
loc_0077CFD5:
    c.ecx = R32(c.esp + 0x74u);  // 0077CFD5 mov ecx, [esp+0x74]
    c.esp = c.esp;  // 0077CFD9 lea esp, [esp]
loc_0077CFE0:
    c.edi = c.esi - 0x1u;  // 0077CFE0 lea edi, [esi-0x01]
    if (c.edi < c.ecx) {  // 0077CFE5 jnb 0x0077CFF0
        c.edx = R32(c.esp + 0x6Cu);  // 0077CFE7 mov edx, [esp+0x6C]
        c.eax = c.edx + c.ebp * 1;  // 0077CFEB lea eax, [edx+ebp*1]
        goto loc_0077D009;  // 0077CFEE jmp 0x0077D009
    }
    c.eax = c.esi + 0x3u;  // 0077CFF0 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0077CFF3 push eax
    Push(c, c.esi);  // 0077CFF4 push esi
    c.ecx = c.esp + 0x74u;  // 0077CFF5 lea ecx, [esp+0x74]
    CallAt(c, 0x0078AF30, 0x0077CFFE);  // 0077CFF9 call 0x0078AF30
    c.ecx = R32(c.esp + 0x6Cu);  // 0077CFFE mov ecx, [esp+0x6C]
    c.eax = c.ecx + c.ebp * 1;  // 0077D002 lea eax, [ecx+ebp*1]
    c.ecx = R32(c.esp + 0x74u);  // 0077D005 mov ecx, [esp+0x74]
loc_0077D009:
    ua = c.edi; ub = c.ecx;
    c.edx = R32(c.eax + 0x4u);  // 0077D00B mov edx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 0077D00E mov [esp+0x18], edx
    if (ua >= ub) {  // 0077D012 jb 0x0077D02D
        c.eax = c.esi + 0x3u;  // 0077D014 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0077D017 push eax
        Push(c, c.esi);  // 0077D018 push esi
        c.ecx = c.esp + 0x74u;  // 0077D019 lea ecx, [esp+0x74]
        CallAt(c, 0x0078AF30, 0x0077D022);  // 0077D01D call 0x0078AF30
        c.ecx = R32(c.esp + 0x6Cu);  // 0077D022 mov ecx, [esp+0x6C]
        c.eax = c.ecx + c.ebp * 1;  // 0077D026 lea eax, [ecx+ebp*1]
        c.ecx = R32(c.esp + 0x74u);  // 0077D029 mov ecx, [esp+0x74]
    }
    ua = c.edi; ub = c.ecx;
    c.edx = R32(c.eax + 0x8u);  // 0077D02F mov edx, [eax+0x08]
    W32(c.esp + 0x14u, c.edx);  // 0077D032 mov [esp+0x14], edx
    if (ua >= ub) {  // 0077D036 jb 0x0077D04D
        c.eax = c.esi + 0x3u;  // 0077D038 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0077D03B push eax
        Push(c, c.esi);  // 0077D03C push esi
        c.ecx = c.esp + 0x74u;  // 0077D03D lea ecx, [esp+0x74]
        CallAt(c, 0x0078AF30, 0x0077D046);  // 0077D041 call 0x0078AF30
        c.ecx = R32(c.esp + 0x6Cu);  // 0077D046 mov ecx, [esp+0x6C]
        c.eax = c.ecx + c.ebp * 1;  // 0077D04A lea eax, [ecx+ebp*1]
    }
    c.edx = R32(c.eax);  // 0077D04D mov edx, [eax]
    c.ebx = R32(c.esp + 0x88u);  // 0077D04F mov ebx, [esp+0x88]
    c.eax = c.esp + 0x2Cu;  // 0077D056 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0077D05A push eax
    Push(c, c.ebx);  // 0077D05B push ebx
    W32(c.esp + 0x34u, c.edx);  // 0077D05C mov [esp+0x34], edx
    CallAt(c, R32(0x922888u), 0x0077D066);  // 0077D060 call [0x00922888]
    c.esp = c.esp + 0x8u;  // 0077D066 add esp, 0x08
    c.eax = 0x1EAC1477u;  // 0077D069 mov eax, 0x1EAC1477
    Push(c, c.eax);  // 0077D06E push eax
    Push(c, c.ecx);  // 0077D06F push ecx
    c.eax = c.esp;  // 0077D070 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0077D072 mov [esp+0x3C], esp
    W32(c.eax, c.ebx);  // 0077D076 mov [eax], ebx
    CallAt(c, 0x0011E570, 0x0077D07D);  // 0077D078 call 0x0011E570
    c.eax = R32(c.esp + 0x7Cu);  // 0077D07D mov eax, [esp+0x7C]
    c.esp = c.esp + 0x8u;  // 0077D081 add esp, 0x08
    if (c.edi < c.eax) {  // 0077D086 jnb 0x0077D091
        c.ecx = R32(c.esp + 0x6Cu);  // 0077D088 mov ecx, [esp+0x6C]
        c.eax = c.ecx + c.ebp * 1;  // 0077D08C lea eax, [ecx+ebp*1]
        goto loc_0077D0A5;  // 0077D08F jmp 0x0077D0A5
    }
    c.edx = c.esi + 0x3u;  // 0077D091 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0077D094 push edx
    Push(c, c.esi);  // 0077D095 push esi
    c.ecx = c.esp + 0x74u;  // 0077D096 lea ecx, [esp+0x74]
    CallAt(c, 0x0078AF30, 0x0077D09F);  // 0077D09A call 0x0078AF30
    c.eax = R32(c.esp + 0x6Cu);  // 0077D09F mov eax, [esp+0x6C]
    c.eax = c.eax + c.ebp;  // 0077D0A3 add eax, ebp
loc_0077D0A5:
    c.ecx = R32(c.esp + 0x88u);  // 0077D0A5 mov ecx, [esp+0x88]
    c.ebx = R32(c.eax);  // 0077D0AC mov ebx, [eax]
    Push(c, c.ecx);  // 0077D0AE push ecx
    CallAt(c, 0x0011DB20, 0x0077D0B4);  // 0077D0AF call 0x0011DB20
    c.edi = c.eax;  // 0077D0B4 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0077D0B6 add esp, 0x04
    if (c.edi == 0) {  // 0077D0BB jnz 0x0077D0C2
        c.edi = 0x922E94u;  // 0077D0BD mov edi, 0x922E94
    }
    Push(c, 0xB210968Eu);  // 0077D0C2 push 0xB210968E
    c.ecx = c.edi;  // 0077D0C7 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0077D0CE);  // 0077D0C9 call 0x0011DB70
    if (c.eax == 0) {  // 0077D0D0 jnz 0x0077D0E0
        Push(c, 0xFFFFFFFFu);  // 0077D0D2 push 0xFFFFFFFF
        Push(c, 0xB210968Eu);  // 0077D0D4 push 0xB210968E
        c.ecx = c.edi;  // 0077D0D9 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0077D0E0);  // 0077D0DB call 0x0011EA10
    }
    W32(c.eax, c.ebx);  // 0077D0E0 mov [eax], ebx
    c.eax = R32(c.esp + 0x18u);  // 0077D0E2 mov eax, [esp+0x18]
    if (c.eax == 0xADC6C4F7u) {  // 0077D0EB jnz 0x0077D100
        c.edx = R32(c.esp + 0x14u);  // 0077D0ED mov edx, [esp+0x14]
        Push(c, c.edx);  // 0077D0F1 push edx
        Push(c, c.ecx);  // 0077D0F2 push ecx
        c.ecx = R32(c.esp + 0x90u);  // 0077D0F3 mov ecx, [esp+0x90]
        c.eax = c.esp;  // 0077D0FA mov eax, esp
        W32(c.eax, c.ecx);  // 0077D0FC mov [eax], ecx
        goto loc_0077D159;  // 0077D0FE jmp 0x0077D159
    }
    if (c.eax == 0) goto loc_0077D165;  // 0077D102 jz 0x0077D165
    c.edx = c.esp + 0x18u;  // 0077D104 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0077D108 push edx
    c.ecx = c.esp + 0x48u;  // 0077D109 lea ecx, [esp+0x48]
    CallAt(c, 0x0078D300, 0x0077D112);  // 0077D10D call 0x0078D300
    c.edx = R32(c.eax);  // 0077D112 mov edx, [eax]
    if (c.edx == 0) goto loc_0077D144;  // 0077D116 jz 0x0077D144
    c.eax = R32(0x922078u);  // 0077D118 mov eax, [0x00922078]
    if (c.eax != 0) {  // 0077D11F jz 0x0077D126
        c.ecx = c.eax + 0x4u;  // 0077D121 lea ecx, [eax+0x04]
        goto loc_0077D128;  // 0077D124 jmp 0x0077D128
    }
    c.ecx = 0u;  // 0077D126 xor ecx, ecx
loc_0077D128:
    Push(c, c.ecx);  // 0077D128 push ecx
    c.ecx = R32(c.ecx);  // 0077D129 mov ecx, [ecx]
    c.eax = c.esp;  // 0077D12B mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0077D12D mov [esp+0x38], esp
    Push(c, c.edx);  // 0077D131 push edx
    Push(c, 0x0u);  // 0077D132 push 0x00
    Push(c, 0x0u);  // 0077D134 push 0x00
    Push(c, 0x0u);  // 0077D136 push 0x00
    Push(c, 0x0u);  // 0077D138 push 0x00
    W32(c.eax, c.ecx);  // 0077D13A mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0077D141);  // 0077D13C call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0077D141 add esp, 0x18
loc_0077D144:
    c.eax = R32(c.esp + 0x14u);  // 0077D144 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0077D165;  // 0077D14A jz 0x0077D165
    c.edx = R32(c.esp + 0x88u);  // 0077D14C mov edx, [esp+0x88]
    Push(c, c.eax);  // 0077D153 push eax
    Push(c, c.ecx);  // 0077D154 push ecx
    c.eax = c.esp;  // 0077D155 mov eax, esp
    W32(c.eax, c.edx);  // 0077D157 mov [eax], edx
loc_0077D159:
    W32(c.esp + 0x3Cu, c.esp);  // 0077D159 mov [esp+0x3C], esp
    CallAt(c, 0x00763F50, 0x0077D162);  // 0077D15D call 0x00763F50
    c.esp = c.esp + 0x8u;  // 0077D162 add esp, 0x08
loc_0077D165:
    c.edx = R32(c.esp + 0x28u);  // 0077D165 mov edx, [esp+0x28]
    c.esi = c.esi + 1u;  // 0077D169 inc esi
    c.ecx = 0u;  // 0077D16A xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 0077D16C lea eax, [esi-0x01]
    c.ebp = c.ebp + 0xCu;  // 0077D16F add ebp, 0x0C
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 0077D174 setl cl
    c.eax = c.ecx;  // 0077D177 mov eax, ecx
    if (c.eax != 0) goto loc_0077CFD5;  // 0077D17B jnz 0x0077CFD5
    c.edi = R32(c.esp + 0x88u);  // 0077D181 mov edi, [esp+0x88]
loc_0077D188:
    c.eax = 0x485DE552u;  // 0077D188 mov eax, 0x485DE552
    Push(c, c.eax);  // 0077D18D push eax
    Push(c, c.ecx);  // 0077D18E push ecx
    c.eax = c.esp;  // 0077D18F mov eax, esp
    W32(c.esp + 0x90u, c.esp);  // 0077D191 mov [esp+0x90], esp
    W32(c.eax, c.edi);  // 0077D198 mov [eax], edi
    CallAt(c, 0x0011E570, 0x0077D19F);  // 0077D19A call 0x0011E570
    Push(c, c.edi);  // 0077D19F push edi
    CallAt(c, R32(0x922570u), 0x0077D1A6);  // 0077D1A0 call [0x00922570]
    c.esp = c.esp + 0xCu;  // 0077D1A6 add esp, 0x0C
    c.eax = R32(c.esp + 0x6Cu);  // 0077D1A9 mov eax, [esp+0x6C]
    ua = c.eax;
    W32(c.esp + 0x80u, 0x7u);  // 0077D1AF mov dword ptr [esp+0x80], 0x07
    if (ua != 0) {  // 0077D1BA jz 0x0077D1C5
        Push(c, c.eax);  // 0077D1BC push eax
        CallAt(c, 0x002F5E10, 0x0077D1C2);  // 0077D1BD call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0077D1C2 add esp, 0x04
    }
    c.ecx = c.esp + 0x44u;  // 0077D1C5 lea ecx, [esp+0x44]
    W32(c.esp + 0x80u, 0xFFFFFFFFu);  // 0077D1C9 mov dword ptr [esp+0x80], 0xFFFFFFFF
    CallAt(c, 0x0078B9D0, 0x0077D1D9);  // 0077D1D4 call 0x0078B9D0
loc_0077D1D9:
    c.ecx = R32(c.esp + 0x78u);  // 0077D1D9 mov ecx, [esp+0x78]
    c.edi = Pop(c);  // 0077D1DD pop edi
    c.esi = Pop(c);  // 0077D1DE pop esi
    c.ebp = Pop(c);  // 0077D1DF pop ebp
    W32(c.fs_base, c.ecx);  // 0077D1E0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0077D1E7 pop ebx
    c.esp = c.esp + 0x74u;  // 0077D1E8 add esp, 0x74
    return Ret(c);  // 0077D1EB ret
}

// BroLvl_buchholz_Ev4PanzerGuys (007826C0): calls the script interface's GScr_FindZone ("buchholz_zone05"), Scr_WaitOnObject, the script interface's ScrSentient_SetInt_30, BroLvl_buchholz_HashString_SpawnPathFollowersCall_1 ("ev4_panzerguys"), DynArray_Resize, the script interface's ScrSentient_SetInt_30, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_buchholz_GetEntArrayFirst ("ev4_panzerguys_target1"), DynArray_Resize ("Pschreck_Fire"), the script interface's GScr_PlaySound, Scr_Wait, the script interface's GScr_PlaySound ("rocket_generic"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("BUC_E04L02_BLO_Panzerfaus"), Scr_Wait, the script interface's Scr_QueueNotify, Scr_Wait, BroLvl_buchholz_GetEntArrayFirst ("ev4_panzerguys_target2"), DynArray_Resize ("Pschreck_Fire"), the script interface's GScr_PlaySound, Scr_Wait, the script interface's GScr_PlaySound ("rocket_generic"), PtrVector_Assign_PROLOGUE_45C270, BroLvl_buchholz_NotifyLoop, DynArray_Resize, the script interface's ScrSentient_SetInt_30 (2 times), BroLvl_buchholz_GetEntArrayFirst ("ev4_trigger_first_player_ahead"), Scr_HashName ("buchholz_event4::PlayerAhead"), the script interface's GScr_GetEntVar, the script interface's Scr_QueueNotify, BroLvl_buchholz_AddObjective, BroLvl_buchholz_SetSightFlagsLoop ("event4_chain5"), Scr_Free (notify hashes 0xFFFFFFFF, 0x3FC00000, 0x3F800000, 0xF7458E42, 0x80FD56D5, 0x40400000, 0xE2A210CF, 0x268352CF); in an SEH frame, its script strings released
void BroLvl_buchholz_Ev4PanzerGuys(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 007826C0 push 0xFFFFFFFF
    Push(c, 0x3691C9u);  // 007826C2 push 0x3691C9
    c.eax = R32(c.fs_base);  // 007826C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007826CD push eax
    W32(c.fs_base, c.esp);  // 007826CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 007826D5 sub esp, 0x20
    Push(c, c.ebx);  // 007826D8 push ebx
    Push(c, c.ebp);  // 007826D9 push ebp
    Push(c, c.esi);  // 007826DA push esi
    Push(c, c.edi);  // 007826DB push edi
    Push(c, 0x820ED8u);  // 007826DC push 0x820ED8
    c.ecx = c.esp + 0x14u;  // 007826E1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007826EA);  // 007826E5 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 007826EA lea eax, [esp+0x10]
    c.ebp = 0u;  // 007826EE xor ebp, ebp
    Push(c, c.eax);  // 007826F0 push eax
    W32(c.esp + 0x3Cu, c.ebp);  // 007826F1 mov [esp+0x3C], ebp
    CallAt(c, R32(0x922494u), 0x007826FB);  // 007826F5 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 007826FB add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 007826FE lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00782702 mov esi, eax
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00782704 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00782711);  // 0078270C call 0x0011D640
    Push(c, c.esi);  // 00782711 push esi
    CallAt(c, 0x0011E780, 0x00782717);  // 00782712 call 0x0011E780
    c.ecx = R32(0x92208Cu);  // 00782717 mov ecx, [0x0092208C]
    c.ebx = 0x1u;  // 0078271D mov ebx, 0x01
    Push(c, c.ebx);  // 00782722 push ebx
    Push(c, c.ecx);  // 00782723 push ecx
    CallAt(c, R32(0x922E0Cu), 0x0078272A);  // 00782724 call [0x00922E0C]
    c.esp = c.esp + 0x8u;  // 0078272A add esp, 0x08
    c.ecx = c.esp;  // 0078272D mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0078272F mov [esp+0x18], esp
    Push(c, 0x8219E8u);  // 00782733 push 0x8219E8
    CallAt(c, 0x0011EB50, 0x0078273D);  // 00782738 call 0x0011EB50
    c.edx = c.esp + 0x1Cu;  // 0078273D lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00782741 push edx
    CallAt(c, 0x007812B0, 0x00782747);  // 00782742 call 0x007812B0
    c.esp = c.esp + 0x8u;  // 00782747 add esp, 0x08
    c.ecx = R32(c.esp + 0x20u);  // 0078274A mov ecx, [esp+0x20]
    c.eax = 0u;  // 0078274E xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 00782752 setnle al
    W32(c.esp + 0x38u, c.ebx);  // 00782755 mov [esp+0x38], ebx
    if (c.eax == c.ebp) goto loc_0078280D;  // 0078275B jz 0x0078280D
    c.esi = c.ebx;  // 00782761 mov esi, ebx
loc_00782763:
    c.edi = c.esi - 0x1u;  // 00782763 lea edi, [esi-0x01]
    if (c.edi < c.ecx) {  // 00782768 jnb 0x00782772
        c.eax = R32(c.esp + 0x18u);  // 0078276A mov eax, [esp+0x18]
        c.eax = c.eax + c.ebp;  // 0078276E add eax, ebp
        goto loc_00782787;  // 00782770 jmp 0x00782787
    }
    c.ecx = c.esi + 0x3u;  // 00782772 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00782775 push ecx
    Push(c, c.esi);  // 00782776 push esi
    c.ecx = c.esp + 0x20u;  // 00782777 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00782780);  // 0078277B call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 00782780 mov edx, [esp+0x18]
    c.eax = c.edx + c.ebp * 1;  // 00782784 lea eax, [edx+ebp*1]
loc_00782787:
    c.eax = R32(c.eax);  // 00782787 mov eax, [eax]
    Push(c, c.ebx);  // 00782789 push ebx
    Push(c, c.eax);  // 0078278A push eax
    CallAt(c, R32(0x922E0Cu), 0x00782791);  // 0078278B call [0x00922E0C]
    c.eax = R32(c.esp + 0x28u);  // 00782791 mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 00782795 add esp, 0x08
    if (c.edi < c.eax) {  // 0078279A jnb 0x007827A5
        c.ecx = R32(c.esp + 0x18u);  // 0078279C mov ecx, [esp+0x18]
        c.eax = c.ecx + c.ebp * 1;  // 007827A0 lea eax, [ecx+ebp*1]
        goto loc_007827B9;  // 007827A3 jmp 0x007827B9
    }
    c.edx = c.esi + 0x3u;  // 007827A5 lea edx, [esi+0x03]
    Push(c, c.edx);  // 007827A8 push edx
    Push(c, c.esi);  // 007827A9 push esi
    c.ecx = c.esp + 0x20u;  // 007827AA lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x007827B3);  // 007827AE call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 007827B3 mov eax, [esp+0x18]
    c.eax = c.eax + c.ebp;  // 007827B7 add eax, ebp
loc_007827B9:
    c.edi = R32(c.eax);  // 007827B9 mov edi, [eax]
    Push(c, 0xCu);  // 007827BB push 0x0C
    CallAt(c, R32(0x922928u), 0x007827C3);  // 007827BD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007827C3 add esp, 0x04
    if (c.eax != 0) {  // 007827C8 jz 0x007827DC
        W32(c.eax, 0x7F5BA0u);  // 007827CA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x766FA0u);  // 007827D0 mov dword ptr [eax+0x04], 0x766FA0
        W32(c.eax + 0x8u, c.edi);  // 007827D7 mov [eax+0x08], edi
        goto loc_007827DE;  // 007827DA jmp 0x007827DE
    }
    c.eax = 0u;  // 007827DC xor eax, eax
loc_007827DE:
    Push(c, 0x0u);  // 007827DE push 0x00
    Push(c, c.eax);  // 007827E0 push eax
    Push(c, c.edi);  // 007827E1 push edi
    Push(c, 0x0u);  // 007827E2 push 0x00
    Push(c, 0x0u);  // 007827E4 push 0x00
    Push(c, 0x0u);  // 007827E6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007827EE);  // 007827E8 call [0x0092216C]
    c.ecx = R32(c.esp + 0x38u);  // 007827EE mov ecx, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 007827F2 add esp, 0x18
    c.esi = c.esi + 1u;  // 007827F5 inc esi
    c.eax = 0u;  // 007827F6 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 007827F8 add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 007827FB lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00782800 setl al
    if (c.eax != 0) goto loc_00782763;  // 00782805 jnz 0x00782763
    c.ebp = 0u;  // 0078280B xor ebp, ebp
loc_0078280D:
    Push(c, c.ecx);  // 0078280D push ecx
    c.ecx = c.esp;  // 0078280E mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00782810 mov [esp+0x18], esp
    Push(c, 0x821BF4u);  // 00782814 push 0x821BF4
    CallAt(c, 0x0011EB50, 0x0078281E);  // 00782819 call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 0078281E lea eax, [esp+0x18]
    Push(c, c.eax);  // 00782822 push eax
    CallAt(c, 0x00764E40, 0x00782828);  // 00782823 call 0x00764E40
    c.esp = c.esp + 0x8u;  // 00782828 add esp, 0x08
    Push(c, 0x8219C4u);  // 0078282B push 0x8219C4
    c.ecx = c.esp + 0x14u;  // 00782830 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00782839);  // 00782834 call 0x0011EB50
    ua = R32(c.esp + 0x20u); ub = c.ebp;
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 0078283D mov byte ptr [esp+0x38], 0x02
    if (ua <= ub) {  // 00782842 jnbe 0x00782850
        Push(c, 0x4u);  // 00782844 push 0x04
        Push(c, c.ebx);  // 00782846 push ebx
        c.ecx = c.esp + 0x20u;  // 00782847 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x00782850);  // 0078284B call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x18u);  // 00782850 mov ecx, [esp+0x18]
    c.eax = R32(c.ecx);  // 00782854 mov eax, [ecx]
    Push(c, c.ebp);  // 00782856 push ebp
    Push(c, c.ebp);  // 00782857 push ebp
    Push(c, c.ebp);  // 00782858 push ebp
    c.edx = c.esp + 0x1Cu;  // 00782859 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0078285D push edx
    Push(c, c.eax);  // 0078285E push eax
    CallAt(c, R32(0x9221DCu), 0x00782865);  // 0078285F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00782865 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00782868 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0078286C mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00782875);  // 00782870 call 0x0011D640
    Push(c, 0x3FC00000u);  // 00782875 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x0078287F);  // 0078287A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0078287F add esp, 0x04
    Push(c, 0x815DC0u);  // 00782882 push 0x815DC0
    c.ecx = c.esp + 0x14u;  // 00782887 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00782890);  // 0078288B call 0x0011EB50
    c.ecx = R32(c.esp + 0x14u);  // 00782890 mov ecx, [esp+0x14]
    Push(c, c.ebp);  // 00782894 push ebp
    Push(c, c.ebp);  // 00782895 push ebp
    Push(c, c.ebp);  // 00782896 push ebp
    c.eax = c.esp + 0x1Cu;  // 00782897 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0078289B push eax
    Push(c, c.ecx);  // 0078289C push ecx
    W8(c.esp + 0x4Cu, uint8_t(0x3u));  // 0078289D mov byte ptr [esp+0x4C], 0x03
    CallAt(c, R32(0x9221DCu), 0x007828A8);  // 007828A2 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 007828A8 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 007828AB lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 007828AF mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x007828B8);  // 007828B3 call 0x0011D640
    Push(c, 0x3F800000u);  // 007828B8 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x007828C2);  // 007828BD call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 007828C2 add esp, 0x04
    Push(c, 0x821BD8u);  // 007828C5 push 0x821BD8
    c.ecx = c.esp + 0x14u;  // 007828CA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007828D3);  // 007828CE call 0x0011EB50
    c.eax = R32(0x92208Cu);  // 007828D3 mov eax, [0x0092208C]
    Push(c, c.ebp);  // 007828D8 push ebp
    Push(c, 0xF7458E42u);  // 007828D9 push 0xF7458E42
    c.edx = c.esp + 0x18u;  // 007828DE lea edx, [esp+0x18]
    Push(c, c.edx);  // 007828E2 push edx
    Push(c, c.eax);  // 007828E3 push eax
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 007828E4 mov byte ptr [esp+0x48], 0x04
    CallAt(c, R32(0x92220Cu), 0x007828EF);  // 007828E9 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 007828EF add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 007828F2 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 007828F6 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x007828FF);  // 007828FA call 0x0011D640
    Push(c, 0x3F800000u);  // 007828FF push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00782909);  // 00782904 call 0x0011E4F0
    c.ecx = R32(0x922078u);  // 00782909 mov ecx, [0x00922078]
    c.eax = R32(c.ecx + 0x878u);  // 0078290F mov eax, [ecx+0x878]
    Push(c, 0x80FD56D5u);  // 00782915 push 0x80FD56D5
    Push(c, c.eax);  // 0078291A push eax
    CallAt(c, R32(0x9221A4u), 0x00782921);  // 0078291B call [0x009221A4]
    Push(c, 0x40400000u);  // 00782921 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0078292B);  // 00782926 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0078292B add esp, 0x0C
    c.ecx = c.esp;  // 0078292E mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00782930 mov [esp+0x18], esp
    Push(c, 0x821BC0u);  // 00782934 push 0x821BC0
    CallAt(c, 0x0011EB50, 0x0078293E);  // 00782939 call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 0078293E lea edx, [esp+0x18]
    Push(c, c.edx);  // 00782942 push edx
    CallAt(c, 0x00764E40, 0x00782948);  // 00782943 call 0x00764E40
    c.esp = c.esp + 0x8u;  // 00782948 add esp, 0x08
    Push(c, 0x8219C4u);  // 0078294B push 0x8219C4
    c.ecx = c.esp + 0x14u;  // 00782950 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00782959);  // 00782954 call 0x0011EB50
    ua = R32(c.esp + 0x20u); ub = c.ebp;
    W8(c.esp + 0x38u, uint8_t(0x5u));  // 0078295D mov byte ptr [esp+0x38], 0x05
    if (ua <= ub) {  // 00782962 jnbe 0x00782970
        Push(c, 0x4u);  // 00782964 push 0x04
        Push(c, c.ebx);  // 00782966 push ebx
        c.ecx = c.esp + 0x20u;  // 00782967 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x00782970);  // 0078296B call 0x00015A90
    }
    c.eax = R32(c.esp + 0x18u);  // 00782970 mov eax, [esp+0x18]
    c.eax = R32(c.eax);  // 00782974 mov eax, [eax]
    Push(c, c.ebp);  // 00782976 push ebp
    Push(c, c.ebp);  // 00782977 push ebp
    Push(c, c.ebp);  // 00782978 push ebp
    c.ecx = c.esp + 0x1Cu;  // 00782979 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0078297D push ecx
    Push(c, c.eax);  // 0078297E push eax
    CallAt(c, R32(0x9221DCu), 0x00782985);  // 0078297F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00782985 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00782988 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0078298C mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00782995);  // 00782990 call 0x0011D640
    Push(c, 0x3FC00000u);  // 00782995 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x0078299F);  // 0078299A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0078299F add esp, 0x04
    Push(c, 0x815DC0u);  // 007829A2 push 0x815DC0
    c.ecx = c.esp + 0x14u;  // 007829A7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007829B0);  // 007829AB call 0x0011EB50
    c.eax = R32(c.esp + 0x14u);  // 007829B0 mov eax, [esp+0x14]
    Push(c, c.ebp);  // 007829B4 push ebp
    Push(c, c.ebp);  // 007829B5 push ebp
    Push(c, c.ebp);  // 007829B6 push ebp
    c.edx = c.esp + 0x1Cu;  // 007829B7 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 007829BB push edx
    Push(c, c.eax);  // 007829BC push eax
    W8(c.esp + 0x4Cu, uint8_t(0x6u));  // 007829BD mov byte ptr [esp+0x4C], 0x06
    CallAt(c, R32(0x9221DCu), 0x007829C8);  // 007829C2 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 007829C8 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 007829CB lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 007829CF mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x007829D8);  // 007829D3 call 0x0011D640
    c.eax = 0x7CFBE451u;  // 007829D8 mov eax, 0x7CFBE451
    Push(c, c.eax);  // 007829DD push eax
    c.esp = c.esp - 0xCu;  // 007829DE sub esp, 0x0C
    c.ecx = c.esp;  // 007829E1 mov ecx, esp
    c.edx = c.esp + 0x28u;  // 007829E3 lea edx, [esp+0x28]
    W32(c.esp + 0x24u, c.esp);  // 007829E7 mov [esp+0x24], esp
    Push(c, c.edx);  // 007829EB push edx
    W32(c.ecx, c.ebp);  // 007829EC mov [ecx], ebp
    W32(c.ecx + 0x4u, c.ebp);  // 007829EE mov [ecx+0x04], ebp
    W32(c.ecx + 0x8u, c.ebp);  // 007829F1 mov [ecx+0x08], ebp
    CallAt(c, 0x0045C270, 0x007829F9);  // 007829F4 call 0x0045C270
    CallAt(c, 0x0076AC60, 0x007829FE);  // 007829F9 call 0x0076AC60
    c.eax = R32(c.esp + 0x30u);  // 007829FE mov eax, [esp+0x30]
    c.ecx = 0u;  // 00782A02 xor ecx, ecx
    c.esp = c.esp + 0x10u;  // 00782A04 add esp, 0x10
    c.esi = 0u;  // 00782A07 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 00782A0B setnle cl
    if (c.ecx == c.ebp) goto loc_00782A54;  // 00782A10 jz 0x00782A54
loc_00782A12:
    if (c.esi < c.eax) {  // 00782A14 jnb 0x00782A1F
        c.eax = R32(c.esp + 0x18u);  // 00782A16 mov eax, [esp+0x18]
        c.eax = c.eax + c.esi * 4;  // 00782A1A lea eax, [eax+esi*4]
        goto loc_00782A37;  // 00782A1D jmp 0x00782A37
    }
    c.eax = c.esi + 0x1u;  // 00782A1F lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00782A22 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00782A25 push ecx
    Push(c, c.eax);  // 00782A26 push eax
    c.ecx = c.esp + 0x20u;  // 00782A27 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00782A30);  // 00782A2B call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 00782A30 mov edx, [esp+0x18]
    c.eax = c.edx + c.esi * 4;  // 00782A34 lea eax, [edx+esi*4]
loc_00782A37:
    c.eax = R32(c.eax);  // 00782A37 mov eax, [eax]
    Push(c, c.ebp);  // 00782A39 push ebp
    Push(c, c.eax);  // 00782A3A push eax
    CallAt(c, R32(0x922E0Cu), 0x00782A41);  // 00782A3B call [0x00922E0C]
    c.eax = R32(c.esp + 0x28u);  // 00782A41 mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 00782A45 add esp, 0x08
    c.esi = c.esi + 1u;  // 00782A48 inc esi
    c.ecx = 0u;  // 00782A49 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 00782A4D setl cl
    if (c.ecx != c.ebp) goto loc_00782A12;  // 00782A52 jnz 0x00782A12
loc_00782A54:
    c.ecx = R32(0x92208Cu);  // 00782A54 mov ecx, [0x0092208C]
    Push(c, c.ebp);  // 00782A5A push ebp
    Push(c, c.ecx);  // 00782A5B push ecx
    CallAt(c, R32(0x922E0Cu), 0x00782A62);  // 00782A5C call [0x00922E0C]
    c.esp = c.esp + 0x4u;  // 00782A62 add esp, 0x04
    c.ecx = c.esp;  // 00782A65 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00782A67 mov [esp+0x18], esp
    Push(c, 0x821BA0u);  // 00782A6B push 0x821BA0
    CallAt(c, 0x0011EB50, 0x00782A75);  // 00782A70 call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 00782A75 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00782A79 push edx
    CallAt(c, 0x00764E40, 0x00782A7F);  // 00782A7A call 0x00764E40
    c.esi = c.eax;  // 00782A7F mov esi, eax
    c.eax = c.esp + 0x18u;  // 00782A81 lea eax, [esp+0x18]
    Push(c, 0x8219F8u);  // 00782A85 push 0x8219F8
    Push(c, c.eax);  // 00782A8A push eax
    CallAt(c, 0x0011D890, 0x00782A90);  // 00782A8B call 0x0011D890
    c.eax = R32(c.eax);  // 00782A90 mov eax, [eax]
    c.esi = R32(c.esi);  // 00782A92 mov esi, [esi]
    Push(c, c.eax);  // 00782A94 push eax
    Push(c, 0xE2A210CFu);  // 00782A95 push 0xE2A210CF
    Push(c, c.esi);  // 00782A9A push esi
    CallAt(c, R32(0x9221C0u), 0x00782AA1);  // 00782A9B call [0x009221C0]
    c.eax = R32(0x922078u);  // 00782AA1 mov eax, [0x00922078]
    c.esp = c.esp + 0x1Cu;  // 00782AA6 add esp, 0x1C
    if (c.eax != c.ebp) {  // 00782AAB jz 0x00782AB2
        c.eax = c.eax + 0x4u;  // 00782AAD add eax, 0x04
        goto loc_00782AB4;  // 00782AB0 jmp 0x00782AB4
    }
    c.eax = 0u;  // 00782AB2 xor eax, eax
loc_00782AB4:
    c.eax = R32(c.eax);  // 00782AB4 mov eax, [eax]
    Push(c, 0x268352CFu);  // 00782AB6 push 0x268352CF
    Push(c, c.eax);  // 00782ABB push eax
    CallAt(c, R32(0x9221A4u), 0x00782AC2);  // 00782ABC call [0x009221A4]
    LoadSS(c, 0, R32(0x7F66DCu));  // 00782AC2 movss xmm0, dword ptr [0x007F66DC]
    Push(c, c.ecx);  // 00782ACA push ecx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00782ACB movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x821B9Cu));  // 00782AD1 movss xmm0, dword ptr [0x00821B9C]
    c.edx = R32(c.esp + 0x30u);  // 00782AD9 mov edx, [esp+0x30]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00782ADD movss [esp+0x34], xmm0
    c.eax = R32(c.esp + 0x34u);  // 00782AE3 mov eax, [esp+0x34]
    LoadSS(c, 0, R32(0x7F8040u));  // 00782AE7 movss xmm0, dword ptr [0x007F8040]
    c.ecx = c.esp;  // 00782AEF mov ecx, esp
    W32(c.ecx, c.edx);  // 00782AF1 mov [ecx], edx
    W32(c.ecx + 0x4u, c.eax);  // 00782AF3 mov [ecx+0x04], eax
    Push(c, c.ecx);  // 00782AF6 push ecx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00782AF7 movss [esp+0x3C], xmm0
    c.edx = R32(c.esp + 0x3Cu);  // 00782AFD mov edx, [esp+0x3C]
    c.eax = c.esp;  // 00782B01 mov eax, esp
    W32(c.ecx + 0x8u, c.edx);  // 00782B03 mov [ecx+0x08], edx
    W32(c.esp + 0x24u, c.esp);  // 00782B06 mov [esp+0x24], esp
    W32(c.eax, 0x5u);  // 00782B0A mov dword ptr [eax], 0x05
    CallAt(c, 0x007748B0, 0x00782B15);  // 00782B10 call 0x007748B0
    c.esp = c.esp + 0xCu;  // 00782B15 add esp, 0x0C
    c.ecx = c.esp;  // 00782B18 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00782B1A mov [esp+0x18], esp
    Push(c, 0x821B8Cu);  // 00782B1E push 0x821B8C
    CallAt(c, 0x0011EB50, 0x00782B28);  // 00782B23 call 0x0011EB50
    CallAt(c, 0x007669E0, 0x00782B2D);  // 00782B28 call 0x007669E0
    c.eax = R32(c.esp + 0x1Cu);  // 00782B2D mov eax, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 00782B31 add esp, 0x04
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00782B36 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != ub) {  // 00782B3E jz 0x00782B49
        Push(c, c.eax);  // 00782B40 push eax
        CallAt(c, 0x002F5E10, 0x00782B46);  // 00782B41 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00782B46 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 00782B49 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 00782B4D pop edi
    c.esi = Pop(c);  // 00782B4E pop esi
    c.ebp = Pop(c);  // 00782B4F pop ebp
    W32(c.fs_base, c.ecx);  // 00782B50 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00782B57 pop ebx
    c.esp = c.esp + 0x2Cu;  // 00782B58 add esp, 0x2C
    return Ret(c);  // 00782B5B ret
}

// BroLvl_buchholz_GetAI_DynArray_Resize_axis (00784A60): calls the script interface's GScr_GetAI ("axis"), DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, Scr_HashScriptString ("ev5_barn_group"), BroLvl_buchholz_HashMapFindOrInsertB, Scr_HashScriptString ("ev5_barn_group"), BroLvl_buchholz_HashMapFindOrInsertA, BroLvl_buchholz_SpawnPathFollowersCall_1 ("ev5_barn_group"), BroLvl_buchholz_GetEntArrayFirst ("ev5_barn_door1_right"), Scr_StartThread_ent_ptrvec_ORAN, PtrVector_Assign_PROLOGUE_45C270, BroLvl_buchholz_SetFloat18Loop, DynArray_Resize, ScrField_hce29c482, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, BroLvl_buchholz_GetEntArrayFirst ("ev5_barn_door1_right"), the script interface's ScrEnt_GetOrigin, BroLvl_buchholz_DirectionBetween, Scr_Wait, the script interface's Scr_QueueNotify (5 times), BroLvl_buchholz_OpenBarnDoorsForTank, Scr_Wait, BroLvl_buchholz_Ev5BarnShutterLeftThread, Scr_Free (2 times) (notify hashes 0xFFFFFFFF, 0x3F000000, 0xEDC6DDD3); sets to 1 the byte +0x50 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_buchholz_GetAI_DynArray_Resize_axis(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00784A60 push 0xFFFFFFFF
    Push(c, 0x3692D9u);  // 00784A62 push 0x3692D9
    c.eax = R32(c.fs_base);  // 00784A67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00784A6D push eax
    W32(c.fs_base, c.esp);  // 00784A6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 00784A75 sub esp, 0x30
    Push(c, c.ebx);  // 00784A78 push ebx
    Push(c, c.ebp);  // 00784A79 push ebp
    c.ebx = 0u;  // 00784A7A xor ebx, ebx
    Push(c, c.esi);  // 00784A7C push esi
    Push(c, c.edi);  // 00784A7D push edi
    W32(c.esp + 0x1Cu, c.ebx);  // 00784A7E mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 00784A82 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 00784A86 mov [esp+0x24], ebx
    Push(c, 0x83208Cu);  // 00784A8A push 0x83208C
    c.ecx = c.esp + 0x18u;  // 00784A8F lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, c.ebx);  // 00784A93 mov [esp+0x4C], ebx
    CallAt(c, 0x0011EB50, 0x00784A9C);  // 00784A97 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 00784A9C lea eax, [esp+0x14]
    Push(c, c.eax);  // 00784AA0 push eax
    c.ecx = c.esp + 0x20u;  // 00784AA1 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00784AA5 push ecx
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 00784AA6 mov byte ptr [esp+0x50], 0x01
    CallAt(c, R32(0x9223D0u), 0x00784AB1);  // 00784AAB call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 00784AB1 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00784AB4 lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 00784AB8 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x00784AC1);  // 00784ABC call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 00784AC1 mov ecx, [esp+0x24]
    c.eax = 0u;  // 00784AC5 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00784AC9 setnle al
    if (c.eax == c.ebx) goto loc_00784B94;  // 00784ACE jz 0x00784B94
    c.edi = 0u;  // 00784AD4 xor edi, edi
    c.esi = 0x1u;  // 00784AD6 mov esi, 0x01
    goto loc_00784AE0;  // 00784ADB jmp 0x00784AE0
loc_00784AE0:
    LoadSS(c, 0, R32(0x922EB8u));  // 00784AE0 movss xmm0, dword ptr [0x00922EB8]
    c.ebx = c.esi - 0x1u;  // 00784AE8 lea ebx, [esi-0x01]
    ua = c.ebx; ub = c.ecx;
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00784AED movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00784AF3 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00784AF9 movss [esp+0x3C], xmm0
    if (ua < ub) {  // 00784AFF jnb 0x00784B0A
        c.edx = R32(c.esp + 0x1Cu);  // 00784B01 mov edx, [esp+0x1C]
        c.eax = c.edi + c.edx * 1;  // 00784B05 lea eax, [edi+edx*1]
        goto loc_00784B1F;  // 00784B08 jmp 0x00784B1F
    }
    c.eax = c.esi + 0x3u;  // 00784B0A lea eax, [esi+0x03]
    Push(c, c.eax);  // 00784B0D push eax
    Push(c, c.esi);  // 00784B0E push esi
    c.ecx = c.esp + 0x24u;  // 00784B0F lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00784B18);  // 00784B13 call 0x00015A90
    c.ecx = R32(c.esp + 0x1Cu);  // 00784B18 mov ecx, [esp+0x1C]
    c.eax = c.edi + c.ecx * 1;  // 00784B1C lea eax, [edi+ecx*1]
loc_00784B1F:
    c.edx = R32(c.eax);  // 00784B1F mov edx, [eax]
    Push(c, c.edx);  // 00784B21 push edx
    CallAt(c, R32(0x922B90u), 0x00784B28);  // 00784B22 call [0x00922B90]
    c.ebp = c.eax;  // 00784B28 mov ebp, eax
    c.eax = R32(c.esp + 0x28u);  // 00784B2A mov eax, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 00784B2E add esp, 0x04
    if (c.ebx < c.eax) {  // 00784B33 jnb 0x00784B3D
        c.eax = R32(c.esp + 0x1Cu);  // 00784B35 mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 00784B39 add eax, edi
        goto loc_00784B52;  // 00784B3B jmp 0x00784B52
    }
    c.ecx = c.esi + 0x3u;  // 00784B3D lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00784B40 push ecx
    Push(c, c.esi);  // 00784B41 push esi
    c.ecx = c.esp + 0x24u;  // 00784B42 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00784B4B);  // 00784B46 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 00784B4B mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 00784B4F lea eax, [edi+edx*1]
loc_00784B52:
    c.eax = R32(c.eax);  // 00784B52 mov eax, [eax]
    c.ecx = c.ebp + c.ebp * 1;  // 00784B54 lea ecx, [ebp+ebp*1]
    W32(c.esp + 0x14u, c.ecx);  // 00784B58 mov [esp+0x14], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00784B5C fild [esp+0x14]
    c.edx = c.esp + 0x34u;  // 00784B60 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00784B64 push edx
    FstpF(c, c.esp + 0x18u);  // 00784B65 fstp [esp+0x18]
    c.ecx = R32(c.esp + 0x18u);  // 00784B69 mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 00784B6D push ecx
    Push(c, c.eax);  // 00784B6E push eax
    CallAt(c, R32(0x922558u), 0x00784B75);  // 00784B6F call [0x00922558]
    c.ecx = R32(c.esp + 0x30u);  // 00784B75 mov ecx, [esp+0x30]
    c.esp = c.esp + 0xCu;  // 00784B79 add esp, 0x0C
    c.esi = c.esi + 1u;  // 00784B7C inc esi
    c.eax = 0u;  // 00784B7D xor eax, eax
    c.edi = c.edi + 0x4u;  // 00784B7F add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00784B82 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00784B87 setl al
    if (c.eax != 0) goto loc_00784AE0;  // 00784B8C jnz 0x00784AE0
    c.ebx = 0u;  // 00784B92 xor ebx, ebx
loc_00784B94:
    Push(c, 0x821E0Cu);  // 00784B94 push 0x821E0C
    c.ecx = c.esp + 0x18u;  // 00784B99 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00784BA2);  // 00784B9D call 0x0011EB50
    c.esi = 0xB9E1265Cu;  // 00784BA2 mov esi, 0xB9E1265C
    c.eax = c.esp + 0x14u;  // 00784BA7 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00784BAB push eax
    c.ecx = c.esp + 0x1Cu;  // 00784BAC lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00784BB0 push ecx
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 00784BB1 mov byte ptr [esp+0x50], 0x02
    CallAt(c, 0x0011D8B0, 0x00784BBB);  // 00784BB6 call 0x0011D8B0
    c.edx = R32(c.eax);  // 00784BBB mov edx, [eax]
    Push(c, 0x784A20u);  // 00784BBD push 0x784A20
    Push(c, c.esi);  // 00784BC2 push esi
    Push(c, c.edx);  // 00784BC3 push edx
    CallAt(c, 0x0077ADA0, 0x00784BC9);  // 00784BC4 call 0x0077ADA0
    c.esp = c.esp + 0x14u;  // 00784BC9 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00784BCC lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 00784BD0 mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x0011D640, 0x00784BDA);  // 00784BD5 call 0x0011D640
    Push(c, 0x821E0Cu);  // 00784BDA push 0x821E0C
    c.ecx = c.esp + 0x18u;  // 00784BDF lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00784BE8);  // 00784BE3 call 0x0011EB50
    c.esi = 0xF8736681u;  // 00784BE8 mov esi, 0xF8736681
    c.eax = c.esp + 0x14u;  // 00784BED lea eax, [esp+0x14]
    Push(c, c.eax);  // 00784BF1 push eax
    c.ecx = c.esp + 0x1Cu;  // 00784BF2 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00784BF6 push ecx
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 00784BF7 mov byte ptr [esp+0x50], 0x03
    CallAt(c, 0x0011D8B0, 0x00784C01);  // 00784BFC call 0x0011D8B0
    c.edx = R32(c.eax);  // 00784C01 mov edx, [eax]
    Push(c, 0x76E9B0u);  // 00784C03 push 0x76E9B0
    Push(c, c.esi);  // 00784C08 push esi
    Push(c, c.edx);  // 00784C09 push edx
    CallAt(c, 0x0077AD20, 0x00784C0F);  // 00784C0A call 0x0077AD20
    c.esp = c.esp + 0x14u;  // 00784C0F add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00784C12 lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 00784C16 mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x0011D640, 0x00784C20);  // 00784C1B call 0x0011D640
    Push(c, c.ecx);  // 00784C20 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 00784C21 mov [esp+0x1C], esp
    c.eax = c.esp;  // 00784C25 mov eax, esp
    Push(c, c.ecx);  // 00784C27 push ecx
    c.ecx = c.esp;  // 00784C28 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00784C2A mov [esp+0x20], esp
    Push(c, 0x821E0Cu);  // 00784C2E push 0x821E0C
    W32(c.eax, 0x20u);  // 00784C33 mov dword ptr [eax], 0x20
    CallAt(c, 0x0011EB50, 0x00784C3E);  // 00784C39 call 0x0011EB50
    c.eax = c.esp + 0x30u;  // 00784C3E lea eax, [esp+0x30]
    Push(c, c.eax);  // 00784C42 push eax
    CallAt(c, 0x0077F700, 0x00784C48);  // 00784C43 call 0x0077F700
    c.esp = c.esp + 0x8u;  // 00784C48 add esp, 0x08
    c.ecx = c.esp;  // 00784C4B mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00784C4D mov [esp+0x1C], esp
    Push(c, 0x820B48u);  // 00784C51 push 0x820B48
    W8(c.esp + 0x50u, uint8_t(0x4u));  // 00784C56 mov byte ptr [esp+0x50], 0x04
    CallAt(c, 0x0011EB50, 0x00784C60);  // 00784C5B call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 00784C60 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00784C64 push ecx
    CallAt(c, 0x00764E40, 0x00784C6A);  // 00784C65 call 0x00764E40
    c.esp = c.esp + 0x8u;  // 00784C6A add esp, 0x08
    c.edx = c.esp + 0x28u;  // 00784C6D lea edx, [esp+0x28]
    Push(c, c.edx);  // 00784C71 push edx
    Push(c, c.ecx);  // 00784C72 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00784C73 mov ecx, [esp+0x1C]
    c.eax = c.esp;  // 00784C77 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00784C79 mov [esp+0x20], esp
    Push(c, 0x7753C0u);  // 00784C7D push 0x7753C0
    Push(c, c.ebx);  // 00784C82 push ebx
    Push(c, c.ebx);  // 00784C83 push ebx
    Push(c, c.ebx);  // 00784C84 push ebx
    Push(c, c.ebx);  // 00784C85 push ebx
    W32(c.eax, c.ecx);  // 00784C86 mov [eax], ecx
    CallAt(c, 0x004B1850, 0x00784C8D);  // 00784C88 call 0x004B1850
    LoadSS(c, 0, R32(0x83EF10u));  // 00784C8D movss xmm0, dword ptr [0x0083EF10]
    c.esp = c.esp + 0x18u;  // 00784C95 add esp, 0x18
    c.eax = c.esp;  // 00784C98 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00784C9A mov [esp+0x1C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 00784C9E movss [eax], xmm0
    c.esp = c.esp - 0xCu;  // 00784CA2 sub esp, 0x0C
    c.ecx = c.esp;  // 00784CA5 mov ecx, esp
    c.edx = c.esp + 0x38u;  // 00784CA7 lea edx, [esp+0x38]
    W32(c.esp + 0x28u, c.esp);  // 00784CAB mov [esp+0x28], esp
    Push(c, c.edx);  // 00784CAF push edx
    W32(c.ecx, c.ebx);  // 00784CB0 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 00784CB2 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 00784CB5 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x00784CBD);  // 00784CB8 call 0x0045C270
    CallAt(c, 0x0076AE60, 0x00784CC2);  // 00784CBD call 0x0076AE60
    c.ecx = R32(c.esp + 0x40u);  // 00784CC2 mov ecx, [esp+0x40]
    c.eax = 0u;  // 00784CC6 xor eax, eax
    c.esp = c.esp + 0x10u;  // 00784CC8 add esp, 0x10
    c.ebp = 0u;  // 00784CCB xor ebp, ebp
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00784CCF setnle al
    if (c.eax == c.ebx) goto loc_00784D5C;  // 00784CD4 jz 0x00784D5C
    c.edi = 0u;  // 00784CDA xor edi, edi
    c.esi = 0x1u;  // 00784CDC mov esi, 0x01
loc_00784CE1:
    c.ebx = c.esi - 0x1u;  // 00784CE1 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 00784CE6 jnb 0x00784CF0
        c.eax = R32(c.esp + 0x28u);  // 00784CE8 mov eax, [esp+0x28]
        c.eax = c.eax + c.edi;  // 00784CEC add eax, edi
        goto loc_00784D05;  // 00784CEE jmp 0x00784D05
    }
    c.ecx = c.esi + 0x3u;  // 00784CF0 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00784CF3 push ecx
    Push(c, c.esi);  // 00784CF4 push esi
    c.ecx = c.esp + 0x30u;  // 00784CF5 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x00784CFE);  // 00784CF9 call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 00784CFE mov edx, [esp+0x28]
    c.eax = c.edi + c.edx * 1;  // 00784D02 lea eax, [edi+edx*1]
loc_00784D05:
    c.eax = R32(c.eax);  // 00784D05 mov eax, [eax]
    Push(c, c.ecx);  // 00784D07 push ecx
    c.ecx = c.esp;  // 00784D08 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00784D0A mov [esp+0x1C], esp
    W32(c.ecx, c.eax);  // 00784D0E mov [ecx], eax
    CallAt(c, 0x0018F890, 0x00784D15);  // 00784D10 call 0x0018F890
    c.ecx = R32(c.eax);  // 00784D15 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00784D17 add esp, 0x04
    if (c.ecx != 0x1u) goto loc_00784D44;  // 00784D1D jnz 0x00784D44
    if (c.ebx < R32(c.esp + 0x30u)) {  // 00784D23 jnb 0x00784D2E
        c.ecx = R32(c.esp + 0x28u);  // 00784D25 mov ecx, [esp+0x28]
        c.eax = c.edi + c.ecx * 1;  // 00784D29 lea eax, [edi+ecx*1]
        goto loc_00784D42;  // 00784D2C jmp 0x00784D42
    }
    c.edx = c.esi + 0x3u;  // 00784D2E lea edx, [esi+0x03]
    Push(c, c.edx);  // 00784D31 push edx
    Push(c, c.esi);  // 00784D32 push esi
    c.ecx = c.esp + 0x30u;  // 00784D33 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x00784D3C);  // 00784D37 call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 00784D3C mov eax, [esp+0x28]
    c.eax = c.eax + c.edi;  // 00784D40 add eax, edi
loc_00784D42:
    c.ebp = R32(c.eax);  // 00784D42 mov ebp, [eax]
loc_00784D44:
    c.ecx = R32(c.esp + 0x30u);  // 00784D44 mov ecx, [esp+0x30]
    c.esi = c.esi + 1u;  // 00784D48 inc esi
    c.eax = 0u;  // 00784D49 xor eax, eax
    c.edi = c.edi + 0x4u;  // 00784D4B add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00784D4E lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00784D53 setl al
    if (c.eax != 0) goto loc_00784CE1;  // 00784D58 jnz 0x00784CE1
    c.ebx = 0u;  // 00784D5A xor ebx, ebx
loc_00784D5C:
    c.eax = R32(0x922078u);  // 00784D5C mov eax, [0x00922078]
    Push(c, 0xCu);  // 00784D61 push 0x0C
    W32(c.eax + 0x900u, c.ebp);  // 00784D63 mov [eax+0x900], ebp
    CallAt(c, R32(0x922928u), 0x00784D6F);  // 00784D69 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00784D6F add esp, 0x04
    if (c.eax != c.ebx) {  // 00784D74 jz 0x00784D88
        W32(c.eax, 0x7F5BA0u);  // 00784D76 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x76E5D0u);  // 00784D7C mov dword ptr [eax+0x04], 0x76E5D0
        W32(c.eax + 0x8u, c.ebp);  // 00784D83 mov [eax+0x08], ebp
        goto loc_00784D8A;  // 00784D86 jmp 0x00784D8A
    }
    c.eax = 0u;  // 00784D88 xor eax, eax
loc_00784D8A:
    Push(c, c.ebx);  // 00784D8A push ebx
    Push(c, c.eax);  // 00784D8B push eax
    Push(c, c.ebp);  // 00784D8C push ebp
    Push(c, c.ebx);  // 00784D8D push ebx
    Push(c, c.ebx);  // 00784D8E push ebx
    Push(c, c.ebx);  // 00784D8F push ebx
    CallAt(c, R32(0x92216Cu), 0x00784D96);  // 00784D90 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00784D96 add esp, 0x18
    c.eax = 0x3AA3972Du;  // 00784D99 mov eax, 0x3AA3972D
    Push(c, c.eax);  // 00784D9E push eax
    Push(c, c.ecx);  // 00784D9F push ecx
    c.eax = c.esp;  // 00784DA0 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00784DA2 mov [esp+0x20], esp
    W32(c.eax, c.ebp);  // 00784DA6 mov [eax], ebp
    CallAt(c, 0x0011E570, 0x00784DAD);  // 00784DA8 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 00784DAD add esp, 0x04
    c.ecx = c.esp;  // 00784DB0 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00784DB2 mov [esp+0x1C], esp
    Push(c, 0x820B48u);  // 00784DB6 push 0x820B48
    CallAt(c, 0x0011EB50, 0x00784DC0);  // 00784DBB call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 00784DC0 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00784DC4 push ecx
    CallAt(c, 0x00764E40, 0x00784DCA);  // 00784DC5 call 0x00764E40
    c.xmm[0] = X86Xmm{};  // 00784DCA xorps xmm0, xmm0
    c.edi = R32(c.esp + 0x1Cu);  // 00784DCD mov edi, [esp+0x1C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00784DD1 movss [esp+0x20], xmm0
    c.ebp = R32(c.esp + 0x20u);  // 00784DD7 mov ebp, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 00784DDB add esp, 0x08
    c.edi = c.edi;  // 00784DDE mov edi, edi
loc_00784DE0:
    c.esi = R32(0x92208Cu);  // 00784DE0 mov esi, [0x0092208C]
    c.edx = c.esp + 0x34u;  // 00784DE6 lea edx, [esp+0x34]
    Push(c, c.edi);  // 00784DEA push edi
    Push(c, c.edx);  // 00784DEB push edx
    CallAt(c, R32(0x922B20u), 0x00784DF2);  // 00784DEC call [0x00922B20]
    c.edx = R32(c.eax);  // 00784DF2 mov edx, [eax]
    c.esp = c.esp + 0x8u;  // 00784DF4 add esp, 0x08
    Push(c, c.ebp);  // 00784DF7 push ebp
    c.esp = c.esp - 0xCu;  // 00784DF8 sub esp, 0x0C
    c.ecx = c.esp;  // 00784DFB mov ecx, esp
    W32(c.ecx, c.edx);  // 00784DFD mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00784DFF mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00784E02 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 00784E05 mov [ecx+0x04], edx
    Push(c, c.ecx);  // 00784E08 push ecx
    W32(c.ecx + 0x8u, c.eax);  // 00784E09 mov [ecx+0x08], eax
    c.eax = c.esp;  // 00784E0C mov eax, esp
    c.ecx = c.esp + 0x27u;  // 00784E0E lea ecx, [esp+0x27]
    Push(c, c.ecx);  // 00784E12 push ecx
    W32(c.eax, c.esi);  // 00784E13 mov [eax], esi
    CallAt(c, 0x00762650, 0x00784E1A);  // 00784E15 call 0x00762650
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x2Bu)));  // 00784E1A mov al, byte ptr [esp+0x2B]
    c.esp = c.esp + 0x18u;  // 00784E1E add esp, 0x18
    if ((c.eax & 0xFF) == 0) {  // 00784E23 jnz 0x00784E34
        Push(c, 0x3F000000u);  // 00784E25 push 0x3F000000
        CallAt(c, 0x0011E4F0, 0x00784E2F);  // 00784E2A call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00784E2F add esp, 0x04
        goto loc_00784DE0;  // 00784E32 jmp 0x00784DE0
    }
    c.edx = R32(0x922078u);  // 00784E34 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x868u);  // 00784E3A mov eax, [edx+0x868]
    Push(c, 0xEDC6DDD3u);  // 00784E40 push 0xEDC6DDD3
    Push(c, c.eax);  // 00784E45 push eax
    CallAt(c, R32(0x9221A4u), 0x00784E4C);  // 00784E46 call [0x009221A4]
    c.eax = R32(0x922078u);  // 00784E4C mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x930u);  // 00784E51 mov eax, [eax+0x930]
    Push(c, 0xEDC6DDD3u);  // 00784E57 push 0xEDC6DDD3
    Push(c, c.eax);  // 00784E5C push eax
    CallAt(c, R32(0x9221A4u), 0x00784E63);  // 00784E5D call [0x009221A4]
    c.ecx = R32(0x922078u);  // 00784E63 mov ecx, [0x00922078]
    c.eax = R32(c.ecx + 0x8D0u);  // 00784E69 mov eax, [ecx+0x8D0]
    Push(c, 0xEDC6DDD3u);  // 00784E6F push 0xEDC6DDD3
    Push(c, c.eax);  // 00784E74 push eax
    CallAt(c, R32(0x9221A4u), 0x00784E7B);  // 00784E75 call [0x009221A4]
    c.edx = R32(0x922078u);  // 00784E7B mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x870u);  // 00784E81 mov eax, [edx+0x870]
    Push(c, 0xEDC6DDD3u);  // 00784E87 push 0xEDC6DDD3
    Push(c, c.eax);  // 00784E8C push eax
    CallAt(c, R32(0x9221A4u), 0x00784E93);  // 00784E8D call [0x009221A4]
    c.eax = R32(0x922078u);  // 00784E93 mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x874u);  // 00784E98 mov eax, [eax+0x874]
    Push(c, 0xEDC6DDD3u);  // 00784E9E push 0xEDC6DDD3
    Push(c, c.eax);  // 00784EA3 push eax
    CallAt(c, R32(0x9221A4u), 0x00784EAA);  // 00784EA4 call [0x009221A4]
    c.esp = c.esp + 0x24u;  // 00784EAA add esp, 0x24
    c.eax = c.esp;  // 00784EAD mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 00784EAF mov byte ptr [eax], 0x01
    CallAt(c, 0x00769390, 0x00784EB7);  // 00784EB2 call 0x00769390
    Push(c, 0x3F000000u);  // 00784EB7 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00784EC1);  // 00784EBC call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 00784EC1 add esp, 0x08
    CallAt(c, 0x0076CD50, 0x00784EC9);  // 00784EC4 call 0x0076CD50
    c.eax = R32(c.esp + 0x28u);  // 00784EC9 mov eax, [esp+0x28]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 00784ECF mov byte ptr [esp+0x48], 0x00
    if (ua != ub) {  // 00784ED4 jz 0x00784EDF
        Push(c, c.eax);  // 00784ED6 push eax
        CallAt(c, 0x002F5E10, 0x00784EDC);  // 00784ED7 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00784EDC add esp, 0x04
    }
    c.eax = R32(c.esp + 0x1Cu);  // 00784EDF mov eax, [esp+0x1C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 00784EE5 mov dword ptr [esp+0x48], 0xFFFFFFFF
    if (ua != ub) {  // 00784EED jz 0x00784EF8
        Push(c, c.eax);  // 00784EEF push eax
        CallAt(c, 0x002F5E10, 0x00784EF5);  // 00784EF0 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00784EF5 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x40u);  // 00784EF8 mov ecx, [esp+0x40]
    c.edi = Pop(c);  // 00784EFC pop edi
    c.esi = Pop(c);  // 00784EFD pop esi
    c.ebp = Pop(c);  // 00784EFE pop ebp
    W32(c.fs_base, c.ecx);  // 00784EFF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00784F06 pop ebx
    c.esp = c.esp + 0x3Cu;  // 00784F07 add esp, 0x3C
    return Ret(c);  // 00784F0A ret
}

// BroLvl_buchholz_DynArray_Resize_GetHealth_ev5_barn_group (00784ADD): calls DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, Scr_HashScriptString ("ev5_barn_group"), BroLvl_buchholz_HashMapFindOrInsertB, Scr_HashScriptString ("ev5_barn_group"), BroLvl_buchholz_HashMapFindOrInsertA, BroLvl_buchholz_SpawnPathFollowersCall_1 ("ev5_barn_group"), BroLvl_buchholz_GetEntArrayFirst ("ev5_barn_door1_right"), Scr_StartThread_ent_ptrvec_ORAN, PtrVector_Assign_PROLOGUE_45C270, BroLvl_buchholz_SetFloat18Loop, DynArray_Resize, ScrField_hce29c482, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, BroLvl_buchholz_GetEntArrayFirst ("ev5_barn_door1_right"), the script interface's ScrEnt_GetOrigin, BroLvl_buchholz_DirectionBetween, Scr_Wait, the script interface's Scr_QueueNotify (5 times), BroLvl_buchholz_OpenBarnDoorsForTank, Scr_Wait, BroLvl_buchholz_Ev5BarnShutterLeftThread, Scr_Free (2 times) (notify hashes 0x3F000000, 0xEDC6DDD3, 0xFFFFFFFF); in an SEH frame, its script strings released
void BroLvl_buchholz_DynArray_Resize_GetHealth_ev5_barn_group(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 00784ADD lea ecx, [ecx]
loc_00784AE0:
    LoadSS(c, 0, R32(0x922EB8u));  // 00784AE0 movss xmm0, dword ptr [0x00922EB8]
    c.ebx = c.esi - 0x1u;  // 00784AE8 lea ebx, [esi-0x01]
    ua = c.ebx; ub = c.ecx;
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00784AED movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00784AF3 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00784AF9 movss [esp+0x3C], xmm0
    if (ua < ub) {  // 00784AFF jnb 0x00784B0A
        c.edx = R32(c.esp + 0x1Cu);  // 00784B01 mov edx, [esp+0x1C]
        c.eax = c.edi + c.edx * 1;  // 00784B05 lea eax, [edi+edx*1]
        goto loc_00784B1F;  // 00784B08 jmp 0x00784B1F
    }
    c.eax = c.esi + 0x3u;  // 00784B0A lea eax, [esi+0x03]
    Push(c, c.eax);  // 00784B0D push eax
    Push(c, c.esi);  // 00784B0E push esi
    c.ecx = c.esp + 0x24u;  // 00784B0F lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00784B18);  // 00784B13 call 0x00015A90
    c.ecx = R32(c.esp + 0x1Cu);  // 00784B18 mov ecx, [esp+0x1C]
    c.eax = c.edi + c.ecx * 1;  // 00784B1C lea eax, [edi+ecx*1]
loc_00784B1F:
    c.edx = R32(c.eax);  // 00784B1F mov edx, [eax]
    Push(c, c.edx);  // 00784B21 push edx
    CallAt(c, R32(0x922B90u), 0x00784B28);  // 00784B22 call [0x00922B90]
    c.ebp = c.eax;  // 00784B28 mov ebp, eax
    c.eax = R32(c.esp + 0x28u);  // 00784B2A mov eax, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 00784B2E add esp, 0x04
    if (c.ebx < c.eax) {  // 00784B33 jnb 0x00784B3D
        c.eax = R32(c.esp + 0x1Cu);  // 00784B35 mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 00784B39 add eax, edi
        goto loc_00784B52;  // 00784B3B jmp 0x00784B52
    }
    c.ecx = c.esi + 0x3u;  // 00784B3D lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00784B40 push ecx
    Push(c, c.esi);  // 00784B41 push esi
    c.ecx = c.esp + 0x24u;  // 00784B42 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00784B4B);  // 00784B46 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 00784B4B mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 00784B4F lea eax, [edi+edx*1]
loc_00784B52:
    c.eax = R32(c.eax);  // 00784B52 mov eax, [eax]
    c.ecx = c.ebp + c.ebp * 1;  // 00784B54 lea ecx, [ebp+ebp*1]
    W32(c.esp + 0x14u, c.ecx);  // 00784B58 mov [esp+0x14], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00784B5C fild [esp+0x14]
    c.edx = c.esp + 0x34u;  // 00784B60 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00784B64 push edx
    FstpF(c, c.esp + 0x18u);  // 00784B65 fstp [esp+0x18]
    c.ecx = R32(c.esp + 0x18u);  // 00784B69 mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 00784B6D push ecx
    Push(c, c.eax);  // 00784B6E push eax
    CallAt(c, R32(0x922558u), 0x00784B75);  // 00784B6F call [0x00922558]
    c.ecx = R32(c.esp + 0x30u);  // 00784B75 mov ecx, [esp+0x30]
    c.esp = c.esp + 0xCu;  // 00784B79 add esp, 0x0C
    c.esi = c.esi + 1u;  // 00784B7C inc esi
    c.eax = 0u;  // 00784B7D xor eax, eax
    c.edi = c.edi + 0x4u;  // 00784B7F add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00784B82 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00784B87 setl al
    if (c.eax != 0) goto loc_00784AE0;  // 00784B8C jnz 0x00784AE0
    c.ebx = 0u;  // 00784B92 xor ebx, ebx
    Push(c, 0x821E0Cu);  // 00784B94 push 0x821E0C
    c.ecx = c.esp + 0x18u;  // 00784B99 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00784BA2);  // 00784B9D call 0x0011EB50
    c.esi = 0xB9E1265Cu;  // 00784BA2 mov esi, 0xB9E1265C
    c.eax = c.esp + 0x14u;  // 00784BA7 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00784BAB push eax
    c.ecx = c.esp + 0x1Cu;  // 00784BAC lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00784BB0 push ecx
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 00784BB1 mov byte ptr [esp+0x50], 0x02
    CallAt(c, 0x0011D8B0, 0x00784BBB);  // 00784BB6 call 0x0011D8B0
    c.edx = R32(c.eax);  // 00784BBB mov edx, [eax]
    Push(c, 0x784A20u);  // 00784BBD push 0x784A20
    Push(c, c.esi);  // 00784BC2 push esi
    Push(c, c.edx);  // 00784BC3 push edx
    CallAt(c, 0x0077ADA0, 0x00784BC9);  // 00784BC4 call 0x0077ADA0
    c.esp = c.esp + 0x14u;  // 00784BC9 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00784BCC lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 00784BD0 mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x0011D640, 0x00784BDA);  // 00784BD5 call 0x0011D640
    Push(c, 0x821E0Cu);  // 00784BDA push 0x821E0C
    c.ecx = c.esp + 0x18u;  // 00784BDF lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00784BE8);  // 00784BE3 call 0x0011EB50
    c.esi = 0xF8736681u;  // 00784BE8 mov esi, 0xF8736681
    c.eax = c.esp + 0x14u;  // 00784BED lea eax, [esp+0x14]
    Push(c, c.eax);  // 00784BF1 push eax
    c.ecx = c.esp + 0x1Cu;  // 00784BF2 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00784BF6 push ecx
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 00784BF7 mov byte ptr [esp+0x50], 0x03
    CallAt(c, 0x0011D8B0, 0x00784C01);  // 00784BFC call 0x0011D8B0
    c.edx = R32(c.eax);  // 00784C01 mov edx, [eax]
    Push(c, 0x76E9B0u);  // 00784C03 push 0x76E9B0
    Push(c, c.esi);  // 00784C08 push esi
    Push(c, c.edx);  // 00784C09 push edx
    CallAt(c, 0x0077AD20, 0x00784C0F);  // 00784C0A call 0x0077AD20
    c.esp = c.esp + 0x14u;  // 00784C0F add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00784C12 lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 00784C16 mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x0011D640, 0x00784C20);  // 00784C1B call 0x0011D640
    Push(c, c.ecx);  // 00784C20 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 00784C21 mov [esp+0x1C], esp
    c.eax = c.esp;  // 00784C25 mov eax, esp
    Push(c, c.ecx);  // 00784C27 push ecx
    c.ecx = c.esp;  // 00784C28 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00784C2A mov [esp+0x20], esp
    Push(c, 0x821E0Cu);  // 00784C2E push 0x821E0C
    W32(c.eax, 0x20u);  // 00784C33 mov dword ptr [eax], 0x20
    CallAt(c, 0x0011EB50, 0x00784C3E);  // 00784C39 call 0x0011EB50
    c.eax = c.esp + 0x30u;  // 00784C3E lea eax, [esp+0x30]
    Push(c, c.eax);  // 00784C42 push eax
    CallAt(c, 0x0077F700, 0x00784C48);  // 00784C43 call 0x0077F700
    c.esp = c.esp + 0x8u;  // 00784C48 add esp, 0x08
    c.ecx = c.esp;  // 00784C4B mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00784C4D mov [esp+0x1C], esp
    Push(c, 0x820B48u);  // 00784C51 push 0x820B48
    W8(c.esp + 0x50u, uint8_t(0x4u));  // 00784C56 mov byte ptr [esp+0x50], 0x04
    CallAt(c, 0x0011EB50, 0x00784C60);  // 00784C5B call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 00784C60 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00784C64 push ecx
    CallAt(c, 0x00764E40, 0x00784C6A);  // 00784C65 call 0x00764E40
    c.esp = c.esp + 0x8u;  // 00784C6A add esp, 0x08
    c.edx = c.esp + 0x28u;  // 00784C6D lea edx, [esp+0x28]
    Push(c, c.edx);  // 00784C71 push edx
    Push(c, c.ecx);  // 00784C72 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00784C73 mov ecx, [esp+0x1C]
    c.eax = c.esp;  // 00784C77 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00784C79 mov [esp+0x20], esp
    Push(c, 0x7753C0u);  // 00784C7D push 0x7753C0
    Push(c, c.ebx);  // 00784C82 push ebx
    Push(c, c.ebx);  // 00784C83 push ebx
    Push(c, c.ebx);  // 00784C84 push ebx
    Push(c, c.ebx);  // 00784C85 push ebx
    W32(c.eax, c.ecx);  // 00784C86 mov [eax], ecx
    CallAt(c, 0x004B1850, 0x00784C8D);  // 00784C88 call 0x004B1850
    LoadSS(c, 0, R32(0x83EF10u));  // 00784C8D movss xmm0, dword ptr [0x0083EF10]
    c.esp = c.esp + 0x18u;  // 00784C95 add esp, 0x18
    c.eax = c.esp;  // 00784C98 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00784C9A mov [esp+0x1C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 00784C9E movss [eax], xmm0
    c.esp = c.esp - 0xCu;  // 00784CA2 sub esp, 0x0C
    c.ecx = c.esp;  // 00784CA5 mov ecx, esp
    c.edx = c.esp + 0x38u;  // 00784CA7 lea edx, [esp+0x38]
    W32(c.esp + 0x28u, c.esp);  // 00784CAB mov [esp+0x28], esp
    Push(c, c.edx);  // 00784CAF push edx
    W32(c.ecx, c.ebx);  // 00784CB0 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 00784CB2 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 00784CB5 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x00784CBD);  // 00784CB8 call 0x0045C270
    CallAt(c, 0x0076AE60, 0x00784CC2);  // 00784CBD call 0x0076AE60
    c.ecx = R32(c.esp + 0x40u);  // 00784CC2 mov ecx, [esp+0x40]
    c.eax = 0u;  // 00784CC6 xor eax, eax
    c.esp = c.esp + 0x10u;  // 00784CC8 add esp, 0x10
    c.ebp = 0u;  // 00784CCB xor ebp, ebp
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00784CCF setnle al
    if (c.eax == c.ebx) goto loc_00784D5C;  // 00784CD4 jz 0x00784D5C
    c.edi = 0u;  // 00784CDA xor edi, edi
    c.esi = 0x1u;  // 00784CDC mov esi, 0x01
loc_00784CE1:
    c.ebx = c.esi - 0x1u;  // 00784CE1 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 00784CE6 jnb 0x00784CF0
        c.eax = R32(c.esp + 0x28u);  // 00784CE8 mov eax, [esp+0x28]
        c.eax = c.eax + c.edi;  // 00784CEC add eax, edi
        goto loc_00784D05;  // 00784CEE jmp 0x00784D05
    }
    c.ecx = c.esi + 0x3u;  // 00784CF0 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00784CF3 push ecx
    Push(c, c.esi);  // 00784CF4 push esi
    c.ecx = c.esp + 0x30u;  // 00784CF5 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x00784CFE);  // 00784CF9 call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 00784CFE mov edx, [esp+0x28]
    c.eax = c.edi + c.edx * 1;  // 00784D02 lea eax, [edi+edx*1]
loc_00784D05:
    c.eax = R32(c.eax);  // 00784D05 mov eax, [eax]
    Push(c, c.ecx);  // 00784D07 push ecx
    c.ecx = c.esp;  // 00784D08 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00784D0A mov [esp+0x1C], esp
    W32(c.ecx, c.eax);  // 00784D0E mov [ecx], eax
    CallAt(c, 0x0018F890, 0x00784D15);  // 00784D10 call 0x0018F890
    c.ecx = R32(c.eax);  // 00784D15 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00784D17 add esp, 0x04
    if (c.ecx != 0x1u) goto loc_00784D44;  // 00784D1D jnz 0x00784D44
    if (c.ebx < R32(c.esp + 0x30u)) {  // 00784D23 jnb 0x00784D2E
        c.ecx = R32(c.esp + 0x28u);  // 00784D25 mov ecx, [esp+0x28]
        c.eax = c.edi + c.ecx * 1;  // 00784D29 lea eax, [edi+ecx*1]
        goto loc_00784D42;  // 00784D2C jmp 0x00784D42
    }
    c.edx = c.esi + 0x3u;  // 00784D2E lea edx, [esi+0x03]
    Push(c, c.edx);  // 00784D31 push edx
    Push(c, c.esi);  // 00784D32 push esi
    c.ecx = c.esp + 0x30u;  // 00784D33 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x00784D3C);  // 00784D37 call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 00784D3C mov eax, [esp+0x28]
    c.eax = c.eax + c.edi;  // 00784D40 add eax, edi
loc_00784D42:
    c.ebp = R32(c.eax);  // 00784D42 mov ebp, [eax]
loc_00784D44:
    c.ecx = R32(c.esp + 0x30u);  // 00784D44 mov ecx, [esp+0x30]
    c.esi = c.esi + 1u;  // 00784D48 inc esi
    c.eax = 0u;  // 00784D49 xor eax, eax
    c.edi = c.edi + 0x4u;  // 00784D4B add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00784D4E lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00784D53 setl al
    if (c.eax != 0) goto loc_00784CE1;  // 00784D58 jnz 0x00784CE1
    c.ebx = 0u;  // 00784D5A xor ebx, ebx
loc_00784D5C:
    c.eax = R32(0x922078u);  // 00784D5C mov eax, [0x00922078]
    Push(c, 0xCu);  // 00784D61 push 0x0C
    W32(c.eax + 0x900u, c.ebp);  // 00784D63 mov [eax+0x900], ebp
    CallAt(c, R32(0x922928u), 0x00784D6F);  // 00784D69 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00784D6F add esp, 0x04
    if (c.eax != c.ebx) {  // 00784D74 jz 0x00784D88
        W32(c.eax, 0x7F5BA0u);  // 00784D76 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x76E5D0u);  // 00784D7C mov dword ptr [eax+0x04], 0x76E5D0
        W32(c.eax + 0x8u, c.ebp);  // 00784D83 mov [eax+0x08], ebp
        goto loc_00784D8A;  // 00784D86 jmp 0x00784D8A
    }
    c.eax = 0u;  // 00784D88 xor eax, eax
loc_00784D8A:
    Push(c, c.ebx);  // 00784D8A push ebx
    Push(c, c.eax);  // 00784D8B push eax
    Push(c, c.ebp);  // 00784D8C push ebp
    Push(c, c.ebx);  // 00784D8D push ebx
    Push(c, c.ebx);  // 00784D8E push ebx
    Push(c, c.ebx);  // 00784D8F push ebx
    CallAt(c, R32(0x92216Cu), 0x00784D96);  // 00784D90 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00784D96 add esp, 0x18
    c.eax = 0x3AA3972Du;  // 00784D99 mov eax, 0x3AA3972D
    Push(c, c.eax);  // 00784D9E push eax
    Push(c, c.ecx);  // 00784D9F push ecx
    c.eax = c.esp;  // 00784DA0 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00784DA2 mov [esp+0x20], esp
    W32(c.eax, c.ebp);  // 00784DA6 mov [eax], ebp
    CallAt(c, 0x0011E570, 0x00784DAD);  // 00784DA8 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 00784DAD add esp, 0x04
    c.ecx = c.esp;  // 00784DB0 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00784DB2 mov [esp+0x1C], esp
    Push(c, 0x820B48u);  // 00784DB6 push 0x820B48
    CallAt(c, 0x0011EB50, 0x00784DC0);  // 00784DBB call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 00784DC0 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00784DC4 push ecx
    CallAt(c, 0x00764E40, 0x00784DCA);  // 00784DC5 call 0x00764E40
    c.xmm[0] = X86Xmm{};  // 00784DCA xorps xmm0, xmm0
    c.edi = R32(c.esp + 0x1Cu);  // 00784DCD mov edi, [esp+0x1C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00784DD1 movss [esp+0x20], xmm0
    c.ebp = R32(c.esp + 0x20u);  // 00784DD7 mov ebp, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 00784DDB add esp, 0x08
    c.edi = c.edi;  // 00784DDE mov edi, edi
loc_00784DE0:
    c.esi = R32(0x92208Cu);  // 00784DE0 mov esi, [0x0092208C]
    c.edx = c.esp + 0x34u;  // 00784DE6 lea edx, [esp+0x34]
    Push(c, c.edi);  // 00784DEA push edi
    Push(c, c.edx);  // 00784DEB push edx
    CallAt(c, R32(0x922B20u), 0x00784DF2);  // 00784DEC call [0x00922B20]
    c.edx = R32(c.eax);  // 00784DF2 mov edx, [eax]
    c.esp = c.esp + 0x8u;  // 00784DF4 add esp, 0x08
    Push(c, c.ebp);  // 00784DF7 push ebp
    c.esp = c.esp - 0xCu;  // 00784DF8 sub esp, 0x0C
    c.ecx = c.esp;  // 00784DFB mov ecx, esp
    W32(c.ecx, c.edx);  // 00784DFD mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00784DFF mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00784E02 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 00784E05 mov [ecx+0x04], edx
    Push(c, c.ecx);  // 00784E08 push ecx
    W32(c.ecx + 0x8u, c.eax);  // 00784E09 mov [ecx+0x08], eax
    c.eax = c.esp;  // 00784E0C mov eax, esp
    c.ecx = c.esp + 0x27u;  // 00784E0E lea ecx, [esp+0x27]
    Push(c, c.ecx);  // 00784E12 push ecx
    W32(c.eax, c.esi);  // 00784E13 mov [eax], esi
    CallAt(c, 0x00762650, 0x00784E1A);  // 00784E15 call 0x00762650
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x2Bu)));  // 00784E1A mov al, byte ptr [esp+0x2B]
    c.esp = c.esp + 0x18u;  // 00784E1E add esp, 0x18
    if ((c.eax & 0xFF) == 0) {  // 00784E23 jnz 0x00784E34
        Push(c, 0x3F000000u);  // 00784E25 push 0x3F000000
        CallAt(c, 0x0011E4F0, 0x00784E2F);  // 00784E2A call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00784E2F add esp, 0x04
        goto loc_00784DE0;  // 00784E32 jmp 0x00784DE0
    }
    c.edx = R32(0x922078u);  // 00784E34 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x868u);  // 00784E3A mov eax, [edx+0x868]
    Push(c, 0xEDC6DDD3u);  // 00784E40 push 0xEDC6DDD3
    Push(c, c.eax);  // 00784E45 push eax
    CallAt(c, R32(0x9221A4u), 0x00784E4C);  // 00784E46 call [0x009221A4]
    c.eax = R32(0x922078u);  // 00784E4C mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x930u);  // 00784E51 mov eax, [eax+0x930]
    Push(c, 0xEDC6DDD3u);  // 00784E57 push 0xEDC6DDD3
    Push(c, c.eax);  // 00784E5C push eax
    CallAt(c, R32(0x9221A4u), 0x00784E63);  // 00784E5D call [0x009221A4]
    c.ecx = R32(0x922078u);  // 00784E63 mov ecx, [0x00922078]
    c.eax = R32(c.ecx + 0x8D0u);  // 00784E69 mov eax, [ecx+0x8D0]
    Push(c, 0xEDC6DDD3u);  // 00784E6F push 0xEDC6DDD3
    Push(c, c.eax);  // 00784E74 push eax
    CallAt(c, R32(0x9221A4u), 0x00784E7B);  // 00784E75 call [0x009221A4]
    c.edx = R32(0x922078u);  // 00784E7B mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x870u);  // 00784E81 mov eax, [edx+0x870]
    Push(c, 0xEDC6DDD3u);  // 00784E87 push 0xEDC6DDD3
    Push(c, c.eax);  // 00784E8C push eax
    CallAt(c, R32(0x9221A4u), 0x00784E93);  // 00784E8D call [0x009221A4]
    c.eax = R32(0x922078u);  // 00784E93 mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x874u);  // 00784E98 mov eax, [eax+0x874]
    Push(c, 0xEDC6DDD3u);  // 00784E9E push 0xEDC6DDD3
    Push(c, c.eax);  // 00784EA3 push eax
    CallAt(c, R32(0x9221A4u), 0x00784EAA);  // 00784EA4 call [0x009221A4]
    c.esp = c.esp + 0x24u;  // 00784EAA add esp, 0x24
    c.eax = c.esp;  // 00784EAD mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 00784EAF mov byte ptr [eax], 0x01
    CallAt(c, 0x00769390, 0x00784EB7);  // 00784EB2 call 0x00769390
    Push(c, 0x3F000000u);  // 00784EB7 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00784EC1);  // 00784EBC call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 00784EC1 add esp, 0x08
    CallAt(c, 0x0076CD50, 0x00784EC9);  // 00784EC4 call 0x0076CD50
    c.eax = R32(c.esp + 0x28u);  // 00784EC9 mov eax, [esp+0x28]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 00784ECF mov byte ptr [esp+0x48], 0x00
    if (ua != ub) {  // 00784ED4 jz 0x00784EDF
        Push(c, c.eax);  // 00784ED6 push eax
        CallAt(c, 0x002F5E10, 0x00784EDC);  // 00784ED7 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00784EDC add esp, 0x04
    }
    c.eax = R32(c.esp + 0x1Cu);  // 00784EDF mov eax, [esp+0x1C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 00784EE5 mov dword ptr [esp+0x48], 0xFFFFFFFF
    if (ua != ub) {  // 00784EED jz 0x00784EF8
        Push(c, c.eax);  // 00784EEF push eax
        CallAt(c, 0x002F5E10, 0x00784EF5);  // 00784EF0 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00784EF5 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x40u);  // 00784EF8 mov ecx, [esp+0x40]
    c.edi = Pop(c);  // 00784EFC pop edi
    c.esi = Pop(c);  // 00784EFD pop esi
    c.ebp = Pop(c);  // 00784EFE pop ebp
    W32(c.fs_base, c.ecx);  // 00784EFF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00784F06 pop ebx
    c.esp = c.esp + 0x3Cu;  // 00784F07 add esp, 0x3C
    return Ret(c);  // 00784F0A ret
}

// BroLvl_buchholz_Event3Flak1 (007861E0): calls the script interface's GScr_FindZone ("buchholz_zone04"), Scr_WaitOnObject, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetVehicleNode ("targetname", "md_325"), the script interface's GScr_GetVehicleNode ("targetname", "md_205"), BroLvl_buchholz_SpawnSherman, Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_buchholz_GetEntArray ("barnes636"), BroLvl_buchholz_GetEntArrayFirst ("event3_flak1"), the script interface's GScr_SetModel ("flak88_d1"), the script interface's GScr_PlaySound ("fire_nosmk_plume_sm_a"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's Scr_QueueNotify, the script interface's GScr_SetModel ("v_sherman_snow_d1"), the script interface's GScr_PlaySound ("fire_nosmk_plume_sm_a"), BroLvl_buchholz_AddObjectiveC, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0xAA24D8BA); sets to 1 the bytes +0x1C, +0x1C of an object it holds (the level object for a notify); threads of BroLvl_buchholz_Ev4TankPushCars, BroLvl_buchholz_Ev3HouseCrash; in an SEH frame, its script strings released
void BroLvl_buchholz_Event3Flak1(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007861E0 push 0xFFFFFFFF
    Push(c, 0x3693C3u);  // 007861E2 push 0x3693C3
    c.eax = R32(c.fs_base);  // 007861E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007861ED push eax
    W32(c.fs_base, c.esp);  // 007861EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 007861F5 sub esp, 0x08
    Push(c, c.ebp);  // 007861F8 push ebp
    Push(c, c.esi);  // 007861F9 push esi
    Push(c, c.edi);  // 007861FA push edi
    Push(c, 0x820CD8u);  // 007861FB push 0x820CD8
    c.ecx = c.esp + 0x10u;  // 00786200 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00786209);  // 00786204 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 00786209 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0078620D push eax
    W32(c.esp + 0x20u, 0x0u);  // 0078620E mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x922494u), 0x0078621C);  // 00786216 call [0x00922494]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0078621C or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 0078621F add esp, 0x04
    c.ecx = c.esp + 0xCu;  // 00786222 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 00786226 mov esi, eax
    W32(c.esp + 0x1Cu, c.ebp);  // 00786228 mov [esp+0x1C], ebp
    CallAt(c, 0x0011D640, 0x00786231);  // 0078622C call 0x0011D640
    Push(c, c.esi);  // 00786231 push esi
    CallAt(c, 0x0011E780, 0x00786237);  // 00786232 call 0x0011E780
    c.eax = R32(0x922078u);  // 00786237 mov eax, [0x00922078]
    c.esp = c.esp + 0x4u;  // 0078623C add esp, 0x04
    if (c.eax != 0) {  // 00786241 jz 0x00786248
        c.eax = c.eax + 0x4u;  // 00786243 add eax, 0x04
        goto loc_0078624A;  // 00786246 jmp 0x0078624A
    }
    c.eax = 0u;  // 00786248 xor eax, eax
loc_0078624A:
    c.esi = R32(c.eax);  // 0078624A mov esi, [eax]
    Push(c, 0xCu);  // 0078624C push 0x0C
    CallAt(c, R32(0x922928u), 0x00786254);  // 0078624E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00786254 add esp, 0x04
    if (c.eax != 0) {  // 00786259 jz 0x0078626D
        W32(c.eax, 0x7F5BA0u);  // 0078625B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x76C770u);  // 00786261 mov dword ptr [eax+0x04], 0x76C770
        W32(c.eax + 0x8u, c.esi);  // 00786268 mov [eax+0x08], esi
        goto loc_0078626F;  // 0078626B jmp 0x0078626F
    }
    c.eax = 0u;  // 0078626D xor eax, eax
loc_0078626F:
    Push(c, 0x0u);  // 0078626F push 0x00
    Push(c, c.eax);  // 00786271 push eax
    Push(c, c.esi);  // 00786272 push esi
    Push(c, 0x0u);  // 00786273 push 0x00
    Push(c, 0x0u);  // 00786275 push 0x00
    Push(c, 0x0u);  // 00786277 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0078627F);  // 00786279 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0078627F add esp, 0x18
    Push(c, 0x82DDA8u);  // 00786282 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00786287 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00786290);  // 0078628B call 0x0011EB50
    Push(c, 0x821F78u);  // 00786290 push 0x821F78
    c.ecx = c.esp + 0x10u;  // 00786295 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, 0x1u);  // 00786299 mov dword ptr [esp+0x20], 0x01
    CallAt(c, 0x0011EB50, 0x007862A6);  // 007862A1 call 0x0011EB50
    Push(c, 0x0u);  // 007862A6 push 0x00
    Push(c, 0x0u);  // 007862A8 push 0x00
    c.ecx = c.esp + 0x18u;  // 007862AA lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 007862AE push ecx
    c.edx = c.esp + 0x18u;  // 007862AF lea edx, [esp+0x18]
    Push(c, c.edx);  // 007862B3 push edx
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 007862B4 mov byte ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x9221D0u), 0x007862BF);  // 007862B9 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 007862BF add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 007862C2 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 007862C6 mov esi, eax
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 007862C8 mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D640, 0x007862D2);  // 007862CD call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 007862D2 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.ebp);  // 007862D6 mov [esp+0x1C], ebp
    CallAt(c, 0x0011D640, 0x007862DF);  // 007862DA call 0x0011D640
    Push(c, 0x82DDA8u);  // 007862DF push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 007862E4 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007862ED);  // 007862E8 call 0x0011EB50
    Push(c, 0x821F70u);  // 007862ED push 0x821F70
    c.ecx = c.esp + 0x14u;  // 007862F2 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, 0x3u);  // 007862F6 mov dword ptr [esp+0x20], 0x03
    CallAt(c, 0x0011EB50, 0x00786303);  // 007862FE call 0x0011EB50
    Push(c, 0x0u);  // 00786303 push 0x00
    Push(c, 0x0u);  // 00786305 push 0x00
    c.eax = c.esp + 0x14u;  // 00786307 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0078630B push eax
    c.ecx = c.esp + 0x1Cu;  // 0078630C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00786310 push ecx
    W8(c.esp + 0x2Cu, uint8_t(0x4u));  // 00786311 mov byte ptr [esp+0x2C], 0x04
    CallAt(c, R32(0x9221D0u), 0x0078631C);  // 00786316 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0078631C add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0078631F lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00786323 mov edi, eax
    W8(c.esp + 0x1Cu, uint8_t(0x3u));  // 00786325 mov byte ptr [esp+0x1C], 0x03
    CallAt(c, 0x0011D640, 0x0078632F);  // 0078632A call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0078632F lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.ebp);  // 00786333 mov [esp+0x1C], ebp
    CallAt(c, 0x0011D640, 0x0078633C);  // 00786337 call 0x0011D640
    c.eax = R32(0x922078u);  // 0078633C mov eax, [0x00922078]
    if (c.eax != 0) {  // 00786343 jz 0x0078634A
        c.ecx = c.eax + 0x4u;  // 00786345 lea ecx, [eax+0x04]
        goto loc_0078634C;  // 00786348 jmp 0x0078634C
    }
    c.ecx = 0u;  // 0078634A xor ecx, ecx
loc_0078634C:
    Push(c, c.ecx);  // 0078634C push ecx
    c.eax = c.esp;  // 0078634D mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0078634F mov [esp+0x14], esp
    Push(c, c.esi);  // 00786353 push esi
    W8(c.eax, uint8_t(0x0u));  // 00786354 mov byte ptr [eax], 0x00
    c.edx = R32(c.ecx);  // 00786357 mov edx, [ecx]
    Push(c, c.edi);  // 00786359 push edi
    Push(c, c.ecx);  // 0078635A push ecx
    c.eax = c.esp;  // 0078635B mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0078635D mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 00786361 mov [eax], edx
    CallAt(c, 0x00785C20, 0x00786368);  // 00786363 call 0x00785C20
    c.ecx = R32(0x922078u);  // 00786368 mov ecx, [0x00922078]
    c.esp = c.esp + 0x10u;  // 0078636E add esp, 0x10
    if (c.ecx != 0) {  // 00786373 jz 0x0078637A
        c.ecx = c.ecx + 0x4u;  // 00786375 add ecx, 0x04
        goto loc_0078637C;  // 00786378 jmp 0x0078637C
    }
    c.ecx = 0u;  // 0078637A xor ecx, ecx
loc_0078637C:
    c.eax = 0x4E286D9u;  // 0078637C mov eax, 0x4E286D9
    Push(c, c.eax);  // 00786381 push eax
    Push(c, c.ecx);  // 00786382 push ecx
    c.ecx = R32(c.ecx);  // 00786383 mov ecx, [ecx]
    c.eax = c.esp;  // 00786385 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00786387 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0078638B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00786392);  // 0078638D call 0x0011E570
    c.edx = R32(0x922078u);  // 00786392 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x878u);  // 00786398 mov eax, [edx+0x878]
    Push(c, c.eax);  // 0078639E push eax
    CallAt(c, 0x0011DB20, 0x007863A4);  // 0078639F call 0x0011DB20
    c.esi = c.eax;  // 007863A4 mov esi, eax
    c.esp = c.esp + 0xCu;  // 007863A6 add esp, 0x0C
    if (c.esi == 0) {  // 007863AB jnz 0x007863B2
        c.esi = 0x922E94u;  // 007863AD mov esi, 0x922E94
    }
    Push(c, 0xAA24D8BAu);  // 007863B2 push 0xAA24D8BA
    c.ecx = c.esi;  // 007863B7 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x007863BE);  // 007863B9 call 0x0011DB70
    if (c.eax == 0) {  // 007863C0 jnz 0x007863D4
        c.eax = R32(0x922EC0u);  // 007863C2 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 007863C7 push eax
        Push(c, 0xAA24D8BAu);  // 007863C8 push 0xAA24D8BA
        c.ecx = c.esi;  // 007863CD mov ecx, esi
        CallAt(c, 0x0011EA10, 0x007863D4);  // 007863CF call 0x0011EA10
    }
    W32(c.eax, 0x5u);  // 007863D4 mov dword ptr [eax], 0x05
    c.eax = R32(0x922078u);  // 007863DA mov eax, [0x00922078]
    c.esi = R32(c.eax + 0x878u);  // 007863DF mov esi, [eax+0x878]
    Push(c, 0x10u);  // 007863E5 push 0x10
    CallAt(c, R32(0x922928u), 0x007863ED);  // 007863E7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007863ED add esp, 0x04
    if (c.eax != 0) {  // 007863F2 jz 0x0078640D
        W32(c.eax, 0x7F4B00u);  // 007863F4 mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, 0x77CD50u);  // 007863FA mov dword ptr [eax+0x04], 0x77CD50
        W32(c.eax + 0x8u, c.esi);  // 00786401 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xCD170A70u);  // 00786404 mov dword ptr [eax+0x0C], 0xCD170A70
        goto loc_0078640F;  // 0078640B jmp 0x0078640F
    }
    c.eax = 0u;  // 0078640D xor eax, eax
loc_0078640F:
    Push(c, 0x0u);  // 0078640F push 0x00
    Push(c, c.eax);  // 00786411 push eax
    Push(c, c.esi);  // 00786412 push esi
    Push(c, 0x0u);  // 00786413 push 0x00
    Push(c, 0x0u);  // 00786415 push 0x00
    Push(c, 0x0u);  // 00786417 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0078641F);  // 00786419 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0078641F add esp, 0x18
    c.eax = 0xEE2890D4u;  // 00786422 mov eax, 0xEE2890D4
    Push(c, c.eax);  // 00786427 push eax
    Push(c, c.ecx);  // 00786428 push ecx
    c.ecx = c.esp;  // 00786429 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0078642B mov [esp+0x18], esp
    Push(c, 0x821F64u);  // 0078642F push 0x821F64
    CallAt(c, 0x0011EB50, 0x00786439);  // 00786434 call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 00786439 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0078643D push ecx
    CallAt(c, 0x00761B90, 0x00786443);  // 0078643E call 0x00761B90
    c.edx = R32(c.eax);  // 00786443 mov edx, [eax]
    c.eax = R32(0x922078u);  // 00786445 mov eax, [0x00922078]
    c.esp = c.esp + 0x8u;  // 0078644A add esp, 0x08
    W32(c.eax + 0x1D0u, c.edx);  // 0078644D mov [eax+0x1D0], edx
    c.ecx = c.esp;  // 00786453 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00786455 mov [esp+0x14], esp
    Push(c, 0x7FF624u);  // 00786459 push 0x7FF624
    CallAt(c, 0x0011EB50, 0x00786463);  // 0078645E call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 00786463 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00786467 push ecx
    CallAt(c, 0x00764E40, 0x0078646D);  // 00786468 call 0x00764E40
    c.esp = c.esp + 0x8u;  // 0078646D add esp, 0x08
    Push(c, 0x7FDE28u);  // 00786470 push 0x7FDE28
    c.ecx = c.esp + 0x14u;  // 00786475 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0078647E);  // 00786479 call 0x0011EB50
    c.esi = R32(c.esp + 0xCu);  // 0078647E mov esi, [esp+0x0C]
    Push(c, 0x0u);  // 00786482 push 0x00
    c.edx = c.esp + 0x14u;  // 00786484 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00786488 push edx
    Push(c, c.esi);  // 00786489 push esi
    W32(c.esp + 0x28u, 0x5u);  // 0078648A mov dword ptr [esp+0x28], 0x05
    CallAt(c, R32(0x922548u), 0x00786498);  // 00786492 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00786498 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0078649B lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.ebp);  // 0078649F mov [esp+0x1C], ebp
    CallAt(c, 0x0011D640, 0x007864A8);  // 007864A3 call 0x0011D640
    Push(c, 0x814A9Cu);  // 007864A8 push 0x814A9C
    c.ecx = c.esp + 0x14u;  // 007864AD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007864B6);  // 007864B1 call 0x0011EB50
    Push(c, 0x0u);  // 007864B6 push 0x00
    Push(c, 0x0u);  // 007864B8 push 0x00
    Push(c, 0x0u);  // 007864BA push 0x00
    c.eax = c.esp + 0x1Cu;  // 007864BC lea eax, [esp+0x1C]
    Push(c, c.eax);  // 007864C0 push eax
    Push(c, c.esi);  // 007864C1 push esi
    W32(c.esp + 0x30u, 0x6u);  // 007864C2 mov dword ptr [esp+0x30], 0x06
    CallAt(c, R32(0x9221DCu), 0x007864D0);  // 007864CA call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 007864D0 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 007864D3 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.ebp);  // 007864D7 mov [esp+0x1C], ebp
    CallAt(c, 0x0011D640, 0x007864E0);  // 007864DB call 0x0011D640
    c.eax = R32(0x922078u);  // 007864E0 mov eax, [0x00922078]
    if (c.eax != 0) {  // 007864E7 jz 0x007864EE
        c.eax = c.eax + 0x4u;  // 007864E9 add eax, 0x04
        goto loc_007864F0;  // 007864EC jmp 0x007864F0
    }
    c.eax = 0u;  // 007864EE xor eax, eax
loc_007864F0:
    c.esi = R32(c.eax);  // 007864F0 mov esi, [eax]
    Push(c, 0x10u);  // 007864F2 push 0x10
    CallAt(c, R32(0x922928u), 0x007864FA);  // 007864F4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007864FA add esp, 0x04
    if (c.eax != 0) {  // 007864FF jz 0x00786517
        W32(c.eax, 0x7F4ADCu);  // 00786501 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x7744A0u);  // 00786507 mov dword ptr [eax+0x04], 0x7744A0
        W32(c.eax + 0x8u, c.esi);  // 0078650E mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 00786511 mov byte ptr [eax+0x0C], 0x00
        goto loc_00786519;  // 00786515 jmp 0x00786519
    }
    c.eax = 0u;  // 00786517 xor eax, eax
loc_00786519:
    Push(c, 0x0u);  // 00786519 push 0x00
    Push(c, c.eax);  // 0078651B push eax
    Push(c, c.esi);  // 0078651C push esi
    Push(c, 0x0u);  // 0078651D push 0x00
    Push(c, 0x0u);  // 0078651F push 0x00
    Push(c, 0x0u);  // 00786521 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00786529);  // 00786523 call [0x0092216C]
    c.eax = R32(0x922078u);  // 00786529 mov eax, [0x00922078]
    c.esp = c.esp + 0x18u;  // 0078652E add esp, 0x18
    if (c.eax != 0) {  // 00786533 jz 0x0078653A
        c.ecx = c.eax + 0x4u;  // 00786535 lea ecx, [eax+0x04]
        goto loc_0078653C;  // 00786538 jmp 0x0078653C
    }
    c.ecx = 0u;  // 0078653A xor ecx, ecx
loc_0078653C:
    c.eax = 0xE72ED1FEu;  // 0078653C mov eax, 0xE72ED1FE
    Push(c, c.eax);  // 00786541 push eax
    Push(c, c.ecx);  // 00786542 push ecx
    c.ecx = R32(c.ecx);  // 00786543 mov ecx, [ecx]
    c.eax = c.esp;  // 00786545 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00786547 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0078654B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00786552);  // 0078654D call 0x0011E570
    c.eax = R32(0x922078u);  // 00786552 mov eax, [0x00922078]
    c.esp = c.esp + 0x8u;  // 00786557 add esp, 0x08
    if (c.eax != 0) {  // 0078655C jz 0x00786563
        c.eax = c.eax + 0x4u;  // 0078655E add eax, 0x04
        goto loc_00786565;  // 00786561 jmp 0x00786565
    }
    c.eax = 0u;  // 00786563 xor eax, eax
loc_00786565:
    c.eax = R32(c.eax);  // 00786565 mov eax, [eax]
    Push(c, 0x4675ADu);  // 00786567 push 0x4675AD
    Push(c, c.eax);  // 0078656C push eax
    CallAt(c, R32(0x9221A4u), 0x00786573);  // 0078656D call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00786573 add esp, 0x08
    Push(c, 0x821F50u);  // 00786576 push 0x821F50
    c.ecx = c.esp + 0x14u;  // 0078657B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00786584);  // 0078657F call 0x0011EB50
    c.edx = R32(0x922078u);  // 00786584 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x918u);  // 0078658A mov eax, [edx+0x918]
    Push(c, 0x0u);  // 00786590 push 0x00
    c.ecx = c.esp + 0x14u;  // 00786592 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00786596 push ecx
    Push(c, c.eax);  // 00786597 push eax
    W32(c.esp + 0x28u, 0x7u);  // 00786598 mov dword ptr [esp+0x28], 0x07
    CallAt(c, R32(0x922548u), 0x007865A6);  // 007865A0 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 007865A6 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 007865A9 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.ebp);  // 007865AD mov [esp+0x1C], ebp
    CallAt(c, 0x0011D640, 0x007865B6);  // 007865B1 call 0x0011D640
    Push(c, 0x814A9Cu);  // 007865B6 push 0x814A9C
    c.ecx = c.esp + 0x14u;  // 007865BB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007865C4);  // 007865BF call 0x0011EB50
    c.edx = R32(0x922078u);  // 007865C4 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x918u);  // 007865CA mov eax, [edx+0x918]
    Push(c, 0x0u);  // 007865D0 push 0x00
    Push(c, 0x0u);  // 007865D2 push 0x00
    Push(c, 0x0u);  // 007865D4 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 007865D6 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 007865DA push ecx
    Push(c, c.eax);  // 007865DB push eax
    W32(c.esp + 0x30u, 0x8u);  // 007865DC mov dword ptr [esp+0x30], 0x08
    CallAt(c, R32(0x9221DCu), 0x007865EA);  // 007865E4 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 007865EA add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 007865ED lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.ebp);  // 007865F1 mov [esp+0x1C], ebp
    CallAt(c, 0x0011D640, 0x007865FA);  // 007865F5 call 0x0011D640
    c.ecx = R32(0x922EC4u);  // 007865FA mov ecx, [0x00922EC4]
    c.esp = c.esp - 0xCu;  // 00786600 sub esp, 0x0C
    c.edx = c.esp;  // 00786603 mov edx, esp
    W32(c.edx, c.ecx);  // 00786605 mov [edx], ecx
    c.ecx = R32(0x922EC8u);  // 00786607 mov ecx, [0x00922EC8]
    W32(c.edx + 0x4u, c.ecx);  // 0078660D mov [edx+0x04], ecx
    c.ecx = R32(0x922ECCu);  // 00786610 mov ecx, [0x00922ECC]
    W32(c.edx + 0x8u, c.ecx);  // 00786616 mov [edx+0x08], ecx
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 00786619 mov byte ptr [esp+0x1C], 0x01
    c.edx = R32(c.esp + 0x1Cu);  // 0078661E mov edx, [esp+0x1C]
    c.eax = 0x4u;  // 00786622 mov eax, 0x04
    Push(c, c.edx);  // 00786627 push edx
    Push(c, c.eax);  // 00786628 push eax
    CallAt(c, 0x007792A0, 0x0078662E);  // 00786629 call 0x007792A0
    c.eax = R32(0x922078u);  // 0078662E mov eax, [0x00922078]
    c.esp = c.esp + 0x14u;  // 00786633 add esp, 0x14
    if (c.eax != 0) {  // 00786638 jz 0x0078663F
        c.eax = c.eax + 0x4u;  // 0078663A add eax, 0x04
        goto loc_00786641;  // 0078663D jmp 0x00786641
    }
    c.eax = 0u;  // 0078663F xor eax, eax
loc_00786641:
    c.esi = R32(c.eax);  // 00786641 mov esi, [eax]
    Push(c, 0xCu);  // 00786643 push 0x0C
    CallAt(c, R32(0x922928u), 0x0078664B);  // 00786645 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0078664B add esp, 0x04
    if (c.eax != 0) {  // 00786650 jz 0x00786664
        W32(c.eax, 0x7F5BA0u);  // 00786652 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x760FB0u);  // 00786658 mov dword ptr [eax+0x04], 0x760FB0
        W32(c.eax + 0x8u, c.esi);  // 0078665F mov [eax+0x08], esi
        goto loc_00786666;  // 00786662 jmp 0x00786666
    }
    c.eax = 0u;  // 00786664 xor eax, eax
loc_00786666:
    Push(c, 0x0u);  // 00786666 push 0x00
    Push(c, c.eax);  // 00786668 push eax
    Push(c, c.esi);  // 00786669 push esi
    Push(c, 0x0u);  // 0078666A push 0x00
    Push(c, 0x0u);  // 0078666C push 0x00
    Push(c, 0x0u);  // 0078666E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00786676);  // 00786670 call [0x0092216C]
    c.ecx = R32(c.esp + 0x2Cu);  // 00786676 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 0078667A add esp, 0x18
    c.edi = Pop(c);  // 0078667D pop edi
    c.esi = Pop(c);  // 0078667E pop esi
    W32(c.fs_base, c.ecx);  // 0078667F mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 00786686 pop ebp
    c.esp = c.esp + 0x14u;  // 00786687 add esp, 0x14
    return Ret(c);  // 0078668A ret
}

// BroLvl_buchholz_Barnes556 (00788DE0): calls BroLvl_buchholz_AddObjectiveC, the script interface's GScr_GetVehicleNode ("targetname", "barnes556"), the script interface's GScr_GetVehicleNode ("targetname", "md_206"), BroLvl_buchholz_SpawnSherman, Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_Vehicle_StartPath (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_buchholz_SentientsInArray, BroLvl_buchholz_DynArray_Resize_StartThread_ent_vec_vec_f_TROINA, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the bytes +0x40, +0x0C, +0x10 of an object it holds (the level object for a notify); threads of BroLvl_buchholz_Event3Flak1Bomb; in an SEH frame, its script strings released
void BroLvl_buchholz_Barnes556(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00788DE0 push 0xFFFFFFFF
    Push(c, 0x369567u);  // 00788DE2 push 0x369567
    c.eax = R32(c.fs_base);  // 00788DE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00788DED push eax
    W32(c.fs_base, c.esp);  // 00788DEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00788DF5 sub esp, 0x20
    c.edx = R32(0x922EC4u);  // 00788DF8 mov edx, [0x00922EC4]
    Push(c, c.esi);  // 00788DFE push esi
    Push(c, c.edi);  // 00788DFF push edi
    c.esp = c.esp - 0xCu;  // 00788E00 sub esp, 0x0C
    c.ecx = c.esp;  // 00788E03 mov ecx, esp
    W32(c.ecx, c.edx);  // 00788E05 mov [ecx], edx
    c.edx = R32(0x922EC8u);  // 00788E07 mov edx, [0x00922EC8]
    W32(c.ecx + 0x4u, c.edx);  // 00788E0D mov [ecx+0x04], edx
    c.edx = R32(0x922ECCu);  // 00788E10 mov edx, [0x00922ECC]
    Push(c, c.ecx);  // 00788E16 push ecx
    c.eax = 0x1u;  // 00788E17 mov eax, 0x01
    W32(c.ecx + 0x8u, c.edx);  // 00788E1C mov [ecx+0x08], edx
    c.ecx = c.esp;  // 00788E1F mov ecx, esp
    Push(c, c.eax);  // 00788E21 push eax
    W8(c.ecx, uint8_t((c.eax & 0xFF)));  // 00788E22 mov byte ptr [ecx], al
    CallAt(c, 0x007792A0, 0x00788E29);  // 00788E24 call 0x007792A0
    c.esp = c.esp + 0x14u;  // 00788E29 add esp, 0x14
    Push(c, 0x82DDA8u);  // 00788E2C push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00788E31 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00788E3A);  // 00788E35 call 0x0011EB50
    Push(c, 0x8221A0u);  // 00788E3A push 0x8221A0
    c.ecx = c.esp + 0xCu;  // 00788E3F lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, 0x0u);  // 00788E43 mov dword ptr [esp+0x34], 0x00
    CallAt(c, 0x0011EB50, 0x00788E50);  // 00788E4B call 0x0011EB50
    Push(c, 0x0u);  // 00788E50 push 0x00
    Push(c, 0x0u);  // 00788E52 push 0x00
    c.eax = c.esp + 0x14u;  // 00788E54 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00788E58 push eax
    c.ecx = c.esp + 0x14u;  // 00788E59 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00788E5D push ecx
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 00788E5E mov byte ptr [esp+0x40], 0x01
    CallAt(c, R32(0x9221D0u), 0x00788E69);  // 00788E63 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00788E69 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00788E6C lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00788E70 mov esi, eax
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 00788E72 mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x00788E7C);  // 00788E77 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00788E7C lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 00788E80 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00788E8D);  // 00788E88 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00788E8D push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 00788E92 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00788E9B);  // 00788E96 call 0x0011EB50
    Push(c, 0x822198u);  // 00788E9B push 0x822198
    c.ecx = c.esp + 0x10u;  // 00788EA0 lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, 0x2u);  // 00788EA4 mov dword ptr [esp+0x34], 0x02
    CallAt(c, 0x0011EB50, 0x00788EB1);  // 00788EAC call 0x0011EB50
    Push(c, 0x0u);  // 00788EB1 push 0x00
    Push(c, 0x0u);  // 00788EB3 push 0x00
    c.edx = c.esp + 0x10u;  // 00788EB5 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00788EB9 push edx
    c.eax = c.esp + 0x18u;  // 00788EBA lea eax, [esp+0x18]
    Push(c, c.eax);  // 00788EBE push eax
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 00788EBF mov byte ptr [esp+0x40], 0x03
    CallAt(c, R32(0x9221D0u), 0x00788ECA);  // 00788EC4 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00788ECA add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00788ECD lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00788ED1 mov edi, eax
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 00788ED3 mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011D640, 0x00788EDD);  // 00788ED8 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 00788EDD lea ecx, [esp+0x08]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 00788EE1 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00788EEE);  // 00788EE9 call 0x0011D640
    c.eax = R32(0x922078u);  // 00788EEE mov eax, [0x00922078]
    if (c.eax != 0) {  // 00788EF5 jz 0x00788EFC
        c.eax = c.eax + 0x4u;  // 00788EF7 add eax, 0x04
        goto loc_00788EFE;  // 00788EFA jmp 0x00788EFE
    }
    c.eax = 0u;  // 00788EFC xor eax, eax
loc_00788EFE:
    c.eax = R32(c.eax);  // 00788EFE mov eax, [eax]
    Push(c, c.ecx);  // 00788F00 push ecx
    c.ecx = c.esp;  // 00788F01 mov ecx, esp
    Push(c, c.edi);  // 00788F03 push edi
    Push(c, c.esi);  // 00788F04 push esi
    W8(c.ecx, uint8_t(0x1u));  // 00788F05 mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 00788F08 push ecx
    c.ecx = c.esp;  // 00788F09 mov ecx, esp
    W32(c.ecx, c.eax);  // 00788F0B mov [ecx], eax
    CallAt(c, 0x00785C20, 0x00788F12);  // 00788F0D call 0x00785C20
    c.eax = R32(0x922078u);  // 00788F12 mov eax, [0x00922078]
    c.esp = c.esp + 0x10u;  // 00788F17 add esp, 0x10
    if (c.eax != 0) {  // 00788F1C jz 0x00788F23
        c.ecx = c.eax + 0x4u;  // 00788F1E lea ecx, [eax+0x04]
        goto loc_00788F25;  // 00788F21 jmp 0x00788F25
    }
    c.ecx = 0u;  // 00788F23 xor ecx, ecx
loc_00788F25:
    c.eax = 0x4E286D9u;  // 00788F25 mov eax, 0x4E286D9
    Push(c, c.eax);  // 00788F2A push eax
    Push(c, c.ecx);  // 00788F2B push ecx
    c.ecx = R32(c.ecx);  // 00788F2C mov ecx, [ecx]
    c.eax = c.esp;  // 00788F2E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00788F30 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 00788F34 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00788F3B);  // 00788F36 call 0x0011E570
    c.edx = R32(0x922078u);  // 00788F3B mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x918u);  // 00788F41 mov eax, [edx+0x918]
    Push(c, c.eax);  // 00788F47 push eax
    CallAt(c, 0x0011DB20, 0x00788F4D);  // 00788F48 call 0x0011DB20
    c.esi = c.eax;  // 00788F4D mov esi, eax
    c.esp = c.esp + 0xCu;  // 00788F4F add esp, 0x0C
    if (c.esi == 0) {  // 00788F54 jnz 0x00788F5B
        c.esi = 0x922E94u;  // 00788F56 mov esi, 0x922E94
    }
    Push(c, 0xAA24D8BAu);  // 00788F5B push 0xAA24D8BA
    c.ecx = c.esi;  // 00788F60 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00788F67);  // 00788F62 call 0x0011DB70
    if (c.eax == 0) {  // 00788F69 jnz 0x00788F7D
        c.eax = R32(0x922EC0u);  // 00788F6B mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00788F70 push eax
        Push(c, 0xAA24D8BAu);  // 00788F71 push 0xAA24D8BA
        c.ecx = c.esi;  // 00788F76 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00788F7D);  // 00788F78 call 0x0011EA10
    }
    W32(c.eax, 0x5u);  // 00788F7D mov dword ptr [eax], 0x05
    c.eax = R32(0x922078u);  // 00788F83 mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x878u);  // 00788F88 mov eax, [eax+0x878]
    Push(c, c.eax);  // 00788F8E push eax
    CallAt(c, 0x0011DB20, 0x00788F94);  // 00788F8F call 0x0011DB20
    c.esi = c.eax;  // 00788F94 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00788F96 add esp, 0x04
    if (c.esi == 0) {  // 00788F9B jnz 0x00788FA2
        c.esi = 0x922E94u;  // 00788F9D mov esi, 0x922E94
    }
    Push(c, 0xAA24D8BAu);  // 00788FA2 push 0xAA24D8BA
    c.ecx = c.esi;  // 00788FA7 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00788FAE);  // 00788FA9 call 0x0011DB70
    if (c.eax == 0) {  // 00788FB0 jnz 0x00788FC4
        c.eax = R32(0x922EC0u);  // 00788FB2 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00788FB7 push eax
        Push(c, 0xAA24D8BAu);  // 00788FB8 push 0xAA24D8BA
        c.ecx = c.esi;  // 00788FBD mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00788FC4);  // 00788FBF call 0x0011EA10
    }
    W32(c.eax, 0x5u);  // 00788FC4 mov dword ptr [eax], 0x05
    c.ecx = R32(0x922078u);  // 00788FCA mov ecx, [0x00922078]
    c.eax = R32(c.ecx + 0x918u);  // 00788FD0 mov eax, [ecx+0x918]
    Push(c, c.eax);  // 00788FD6 push eax
    CallAt(c, R32(0x922880u), 0x00788FDD);  // 00788FD7 call [0x00922880]
    c.edx = R32(0x922078u);  // 00788FDD mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x878u);  // 00788FE3 mov eax, [edx+0x878]
    Push(c, c.eax);  // 00788FE9 push eax
    CallAt(c, R32(0x922880u), 0x00788FF0);  // 00788FEA call [0x00922880]
    c.eax = R32(0x922078u);  // 00788FF0 mov eax, [0x00922078]
    c.esi = R32(c.eax + 0x918u);  // 00788FF5 mov esi, [eax+0x918]
    Push(c, 0x10u);  // 00788FFB push 0x10
    CallAt(c, R32(0x922928u), 0x00789003);  // 00788FFD call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00789003 add esp, 0x0C
    ua = c.eax;
    c.edi = 0x77CD50u;  // 00789008 mov edi, 0x77CD50
    if (ua != 0) {  // 0078900D jz 0x00789024
        W32(c.eax, 0x7F4B00u);  // 0078900F mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, c.edi);  // 00789015 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00789018 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xCD170A73u);  // 0078901B mov dword ptr [eax+0x0C], 0xCD170A73
        goto loc_00789026;  // 00789022 jmp 0x00789026
    }
    c.eax = 0u;  // 00789024 xor eax, eax
loc_00789026:
    Push(c, 0x0u);  // 00789026 push 0x00
    Push(c, c.eax);  // 00789028 push eax
    Push(c, c.esi);  // 00789029 push esi
    Push(c, 0x0u);  // 0078902A push 0x00
    Push(c, 0x0u);  // 0078902C push 0x00
    Push(c, 0x0u);  // 0078902E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00789036);  // 00789030 call [0x0092216C]
    c.ecx = R32(0x922078u);  // 00789036 mov ecx, [0x00922078]
    c.esi = R32(c.ecx + 0x878u);  // 0078903C mov esi, [ecx+0x878]
    Push(c, 0x10u);  // 00789042 push 0x10
    CallAt(c, R32(0x922928u), 0x0078904A);  // 00789044 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0078904A add esp, 0x1C
    if (c.eax != 0) {  // 0078904F jz 0x00789066
        W32(c.eax, 0x7F4B00u);  // 00789051 mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, c.edi);  // 00789057 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0078905A mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xCD170A70u);  // 0078905D mov dword ptr [eax+0x0C], 0xCD170A70
        goto loc_00789068;  // 00789064 jmp 0x00789068
    }
    c.eax = 0u;  // 00789066 xor eax, eax
loc_00789068:
    Push(c, 0x0u);  // 00789068 push 0x00
    Push(c, c.eax);  // 0078906A push eax
    Push(c, c.esi);  // 0078906B push esi
    Push(c, 0x0u);  // 0078906C push 0x00
    Push(c, 0x0u);  // 0078906E push 0x00
    Push(c, 0x0u);  // 00789070 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00789078);  // 00789072 call [0x0092216C]
    Push(c, 0x3F800000u);  // 00789078 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00789082);  // 0078907D call 0x0011E4F0
    c.edx = R32(0x922078u);  // 00789082 mov edx, [0x00922078]
    c.esi = R32(c.edx + 0x918u);  // 00789088 mov esi, [edx+0x918]
    Push(c, 0x10u);  // 0078908E push 0x10
    CallAt(c, R32(0x922928u), 0x00789096);  // 00789090 call [0x00922928]
    c.esp = c.esp + 0x20u;  // 00789096 add esp, 0x20
    if (c.eax != 0) {  // 0078909B jz 0x007890B3
        W32(c.eax, 0x7F4ADCu);  // 0078909D mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x7685C0u);  // 007890A3 mov dword ptr [eax+0x04], 0x7685C0
        W32(c.eax + 0x8u, c.esi);  // 007890AA mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t(0x1u));  // 007890AD mov byte ptr [eax+0x0C], 0x01
        goto loc_007890B5;  // 007890B1 jmp 0x007890B5
    }
    c.eax = 0u;  // 007890B3 xor eax, eax
loc_007890B5:
    Push(c, 0x0u);  // 007890B5 push 0x00
    Push(c, c.eax);  // 007890B7 push eax
    Push(c, c.esi);  // 007890B8 push esi
    Push(c, 0x0u);  // 007890B9 push 0x00
    Push(c, 0x0u);  // 007890BB push 0x00
    Push(c, 0x0u);  // 007890BD push 0x00
    CallAt(c, R32(0x92216Cu), 0x007890C5);  // 007890BF call [0x0092216C]
    c.eax = R32(0x922078u);  // 007890C5 mov eax, [0x00922078]
    c.esi = R32(c.eax + 0x878u);  // 007890CA mov esi, [eax+0x878]
    Push(c, 0x14u);  // 007890D0 push 0x14
    c.edi = c.eax + 0x918u;  // 007890D2 lea edi, [eax+0x918]
    CallAt(c, R32(0x922928u), 0x007890DE);  // 007890D8 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 007890DE add esp, 0x1C
    if (c.eax != 0) {  // 007890E3 jz 0x00789100
        W32(c.eax, 0x802434u);  // 007890E5 mov dword ptr [eax], 0x802434
        W32(c.eax + 0x4u, 0x7683E0u);  // 007890EB mov dword ptr [eax+0x04], 0x7683E0
        W32(c.eax + 0x8u, c.esi);  // 007890F2 mov [eax+0x08], esi
        c.ecx = R32(c.edi);  // 007890F5 mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 007890F7 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x1u));  // 007890FA mov byte ptr [eax+0x10], 0x01
        goto loc_00789102;  // 007890FE jmp 0x00789102
    }
    c.eax = 0u;  // 00789100 xor eax, eax
loc_00789102:
    Push(c, 0x0u);  // 00789102 push 0x00
    Push(c, c.eax);  // 00789104 push eax
    Push(c, c.esi);  // 00789105 push esi
    Push(c, 0x0u);  // 00789106 push 0x00
    Push(c, 0x0u);  // 00789108 push 0x00
    Push(c, 0x0u);  // 0078910A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00789112);  // 0078910C call [0x0092216C]
    LoadSS(c, 0, R32(0x822194u));  // 00789112 movss xmm0, dword ptr [0x00822194]
    c.edx = R32(0x92208Cu);  // 0078911A mov edx, [0x0092208C]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00789120 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x83EB9Cu));  // 00789126 movss xmm0, dword ptr [0x0083EB9C]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0078912E movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83F17Cu));  // 00789134 movss xmm0, dword ptr [0x0083F17C]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0078913C movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x7F6A08u));  // 00789142 movss xmm0, dword ptr [0x007F6A08]
    c.esp = c.esp + 0x14u;  // 0078914A add esp, 0x14
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0078914D movss [esp+0x14], xmm0
    c.xmm[0] = X86Xmm{};  // 00789153 xorps xmm0, xmm0
    c.eax = c.esp;  // 00789156 mov eax, esp
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00789158 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0078915E movss [esp+0x1C], xmm0
    W32(c.esp + 0x10u, c.esp);  // 00789164 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 00789168 mov [eax], edx
    CallAt(c, 0x00767300, 0x0078916F);  // 0078916A call 0x00767300
    c.eax = R32(0x922078u);  // 0078916F mov eax, [0x00922078]
    c.esp = c.esp + 0x4u;  // 00789174 add esp, 0x04
    if (c.eax != 0) {  // 00789179 jz 0x00789180
        c.ecx = c.eax + 0x4u;  // 0078917B lea ecx, [eax+0x04]
        goto loc_00789182;  // 0078917E jmp 0x00789182
    }
    c.ecx = 0u;  // 00789180 xor ecx, ecx
loc_00789182:
    c.esp = c.esp - 0xCu;  // 00789182 sub esp, 0x0C
    c.eax = c.esp;  // 00789185 mov eax, esp
    W32(c.eax, 0x0u);  // 00789187 mov dword ptr [eax], 0x00
    W32(c.eax + 0x4u, 0x0u);  // 0078918D mov dword ptr [eax+0x04], 0x00
    W32(c.eax + 0x8u, 0x0u);  // 00789194 mov dword ptr [eax+0x08], 0x00
    c.eax = 0u;  // 0078919B xor eax, eax
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0078919D mov al, byte ptr [0x00922ED0]
    W32(c.esp + 0x18u, c.esp);  // 007891A2 mov [esp+0x18], esp
    Push(c, c.eax);  // 007891A6 push eax
    c.eax = R32(c.esp + 0x20u);  // 007891A7 mov eax, [esp+0x20]
    c.esp = c.esp - 0xCu;  // 007891AB sub esp, 0x0C
    c.edx = c.esp;  // 007891AE mov edx, esp
    W32(c.edx, c.eax);  // 007891B0 mov [edx], eax
    c.eax = R32(c.esp + 0x30u);  // 007891B2 mov eax, [esp+0x30]
    W32(c.edx + 0x4u, c.eax);  // 007891B6 mov [edx+0x04], eax
    c.eax = R32(c.esp + 0x34u);  // 007891B9 mov eax, [esp+0x34]
    W32(c.edx + 0x8u, c.eax);  // 007891BD mov [edx+0x08], eax
    c.eax = R32(c.esp + 0x38u);  // 007891C0 mov eax, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 007891C4 sub esp, 0x0C
    c.edx = c.esp;  // 007891C7 mov edx, esp
    W32(c.edx, c.eax);  // 007891C9 mov [edx], eax
    c.eax = R32(c.esp + 0x48u);  // 007891CB mov eax, [esp+0x48]
    W32(c.edx + 0x4u, c.eax);  // 007891CF mov [edx+0x04], eax
    c.eax = R32(c.esp + 0x4Cu);  // 007891D2 mov eax, [esp+0x4C]
    Push(c, c.ecx);  // 007891D6 push ecx
    c.ecx = R32(c.ecx);  // 007891D7 mov ecx, [ecx]
    W32(c.edx + 0x8u, c.eax);  // 007891D9 mov [edx+0x08], eax
    c.eax = c.esp;  // 007891DC mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 007891DE mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 007891E2 mov [eax], ecx
    CallAt(c, 0x00769CD0, 0x007891E9);  // 007891E4 call 0x00769CD0
    c.eax = R32(0x922078u);  // 007891E9 mov eax, [0x00922078]
    c.esp = c.esp + 0x2Cu;  // 007891EE add esp, 0x2C
    if (c.eax != 0) {  // 007891F3 jz 0x007891FA
        c.eax = c.eax + 0x4u;  // 007891F5 add eax, 0x04
        goto loc_007891FC;  // 007891F8 jmp 0x007891FC
    }
    c.eax = 0u;  // 007891FA xor eax, eax
loc_007891FC:
    c.esi = R32(c.eax);  // 007891FC mov esi, [eax]
    Push(c, 0xCu);  // 007891FE push 0x0C
    CallAt(c, R32(0x922928u), 0x00789206);  // 00789200 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00789206 add esp, 0x04
    if (c.eax != 0) {  // 0078920B jz 0x0078921F
        W32(c.eax, 0x7F5BA0u);  // 0078920D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x782EE0u);  // 00789213 mov dword ptr [eax+0x04], 0x782EE0
        W32(c.eax + 0x8u, c.esi);  // 0078921A mov [eax+0x08], esi
        goto loc_00789221;  // 0078921D jmp 0x00789221
    }
    c.eax = 0u;  // 0078921F xor eax, eax
loc_00789221:
    Push(c, 0x0u);  // 00789221 push 0x00
    Push(c, c.eax);  // 00789223 push eax
    Push(c, c.esi);  // 00789224 push esi
    Push(c, 0x0u);  // 00789225 push 0x00
    Push(c, 0x0u);  // 00789227 push 0x00
    Push(c, 0x0u);  // 00789229 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00789231);  // 0078922B call [0x0092216C]
    c.eax = R32(0x922078u);  // 00789231 mov eax, [0x00922078]
    c.esp = c.esp + 0x18u;  // 00789236 add esp, 0x18
    if (c.eax != 0) {  // 0078923B jz 0x00789242
        c.eax = c.eax + 0x4u;  // 0078923D add eax, 0x04
        goto loc_00789244;  // 00789240 jmp 0x00789244
    }
    c.eax = 0u;  // 00789242 xor eax, eax
loc_00789244:
    c.esi = R32(c.eax);  // 00789244 mov esi, [eax]
    Push(c, 0xCu);  // 00789246 push 0x0C
    CallAt(c, R32(0x922928u), 0x0078924E);  // 00789248 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0078924E add esp, 0x04
    if (c.eax != 0) {  // 00789253 jz 0x00789267
        W32(c.eax, 0x7F5BA0u);  // 00789255 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x774880u);  // 0078925B mov dword ptr [eax+0x04], 0x774880
        W32(c.eax + 0x8u, c.esi);  // 00789262 mov [eax+0x08], esi
        goto loc_00789269;  // 00789265 jmp 0x00789269
    }
    c.eax = 0u;  // 00789267 xor eax, eax
loc_00789269:
    Push(c, 0x0u);  // 00789269 push 0x00
    Push(c, c.eax);  // 0078926B push eax
    Push(c, c.esi);  // 0078926C push esi
    Push(c, 0x0u);  // 0078926D push 0x00
    Push(c, 0x0u);  // 0078926F push 0x00
    Push(c, 0x0u);  // 00789271 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00789279);  // 00789273 call [0x0092216C]
    c.ecx = R32(c.esp + 0x40u);  // 00789279 mov ecx, [esp+0x40]
    c.esp = c.esp + 0x18u;  // 0078927D add esp, 0x18
    c.edi = Pop(c);  // 00789280 pop edi
    W32(c.fs_base, c.ecx);  // 00789281 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00789288 pop esi
    c.esp = c.esp + 0x2Cu;  // 00789289 add esp, 0x2C
    return Ret(c);  // 0078928C ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0077B1E0) { decomp::BroLvl_buchholz_HashScriptString_EndOn_kill_kill(ctx); }
DECOMP_FUNC(0077CD50) { decomp::BroLvl_buchholz_EndOn_ScrIface_Jump9E8_targetname(ctx); }
DECOMP_FUNC(007826C0) { decomp::BroLvl_buchholz_Ev4PanzerGuys(ctx); }
DECOMP_FUNC(00784A60) { decomp::BroLvl_buchholz_GetAI_DynArray_Resize_axis(ctx); }
DECOMP_FUNC(00784ADD) { decomp::BroLvl_buchholz_DynArray_Resize_GetHealth_ev5_barn_group(ctx); }
DECOMP_FUNC(007861E0) { decomp::BroLvl_buchholz_Event3Flak1(ctx); }
DECOMP_FUNC(00788DE0) { decomp::BroLvl_buchholz_Barnes556(ctx); }
