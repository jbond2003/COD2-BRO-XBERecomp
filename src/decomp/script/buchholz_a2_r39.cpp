// script / BUCHHOLZ mission section, agent 2 round 39: buchholz level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_buchholz_EndOn_Wait_targetname (00767BB0): calls the script interface's Scr_EndOn, Scr_Wait, the script interface's Scr_QueueNotify (2 times), ScrCall_ScrPathNode_GetTarget, ScrCall_ScrPathNode_GetTarget ("targetname"), the script interface's GScr_GetNode, BroLvl_buchholz_SetSightFlagsAndFloat18, the script interface's GScr_ConnectPaths (2 times), the script interface's Ent_RotateYaw (2 times), the script interface's GScr_PlaySound ("Door_Kick_wood") (2 times), the script interface's Scr_QueueNotify (2 times), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set (notify hashes 0xFFFFFFFF, 0x40400000, 0xF35AC459, 0x7FEBB9C1, 0x3F800000, 0xC2B40000, 0x42B40000, 0x144597B5, 0xE3C64F9B, 0x4C202FDE); sets to 1 the byte +0x2C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_buchholz_EndOn_Wait_targetname(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00767BB0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00767BB6 push 0xFFFFFFFF
    Push(c, 0x367FFEu);  // 00767BB8 push 0x367FFE
    Push(c, c.eax);  // 00767BBD push eax
    W32(c.fs_base, c.esp);  // 00767BBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00767BC5 sub esp, 0x08
    Push(c, c.ebx);  // 00767BC8 push ebx
    Push(c, c.esi);  // 00767BC9 push esi
    Push(c, c.edi);  // 00767BCA push edi
    c.edi = R32(c.esp + 0x24u);  // 00767BCB mov edi, [esp+0x24]
    Push(c, 0x32304Cu);  // 00767BCF push 0x32304C
    Push(c, c.edi);  // 00767BD4 push edi
    CallAt(c, R32(0x922188u), 0x00767BDB);  // 00767BD5 call [0x00922188]
    Push(c, 0x40400000u);  // 00767BDB push 0x40400000
    CallAt(c, 0x0011E4F0, 0x00767BE5);  // 00767BE0 call 0x0011E4F0
    c.eax = R32(c.esp + 0x34u);  // 00767BE5 mov eax, [esp+0x34]
    Push(c, 0xF35AC459u);  // 00767BE9 push 0xF35AC459
    Push(c, c.eax);  // 00767BEE push eax
    CallAt(c, R32(0x9221A4u), 0x00767BF5);  // 00767BEF call [0x009221A4]
    c.eax = R32(0x922078u);  // 00767BF5 mov eax, [0x00922078]
    c.esp = c.esp + 0x14u;  // 00767BFA add esp, 0x14
    if (c.eax != 0) {  // 00767BFF jz 0x00767C06
        c.eax = c.eax + 0x4u;  // 00767C01 add eax, 0x04
        goto loc_00767C08;  // 00767C04 jmp 0x00767C08
    }
    c.eax = 0u;  // 00767C06 xor eax, eax
loc_00767C08:
    c.eax = R32(c.eax);  // 00767C08 mov eax, [eax]
    Push(c, 0x7FEBB9C1u);  // 00767C0A push 0x7FEBB9C1
    Push(c, c.eax);  // 00767C0F push eax
    CallAt(c, R32(0x9221A4u), 0x00767C16);  // 00767C10 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00767C16 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00767C19 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00767C1D push ecx
    c.ecx = c.esp + 0x38u;  // 00767C1E lea ecx, [esp+0x38]
    CallAt(c, 0x00119A80, 0x00767C27);  // 00767C22 call 0x00119A80
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0xCu;  // 00767C2A lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00767C2E setnz bl
    CallAt(c, 0x0011D640, 0x00767C36);  // 00767C31 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00767CB9;  // 00767C38 jz 0x00767CB9
    Push(c, 0x82DDA8u);  // 00767C3A push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00767C3F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00767C48);  // 00767C43 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 00767C48 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00767C4C push edx
    c.ecx = c.esp + 0x38u;  // 00767C4D lea ecx, [esp+0x38]
    W32(c.esp + 0x20u, 0x0u);  // 00767C51 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x00119A80, 0x00767C5E);  // 00767C59 call 0x00119A80
    Push(c, 0x0u);  // 00767C5E push 0x00
    Push(c, 0x0u);  // 00767C60 push 0x00
    c.ecx = c.esp + 0x14u;  // 00767C62 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00767C66 push ecx
    Push(c, c.eax);  // 00767C67 push eax
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 00767C68 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221CCu), 0x00767C73);  // 00767C6D call [0x009221CC]
    c.esi = c.eax;  // 00767C73 mov esi, eax
    c.esp = c.esp + 0x10u;  // 00767C75 add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) {  // 00767C7B jnz 0x00767C7F
        c.esi = 0u;  // 00767C7D xor esi, esi
    }
    c.ecx = c.esp + 0x10u;  // 00767C7F lea ecx, [esp+0x10]
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 00767C83 mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D640, 0x00767C8D);  // 00767C88 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00767C8D lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00767C91 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00767C9E);  // 00767C99 call 0x0011D640
    if (c.esi == 0) goto loc_00767CB9;  // 00767CA0 jz 0x00767CB9
    if (c.esi == 0xFFFFFFFFu) goto loc_00767CB9;  // 00767CA5 jz 0x00767CB9
    Push(c, c.esi);  // 00767CA7 push esi
    Push(c, c.ecx);  // 00767CA8 push ecx
    c.eax = c.esp;  // 00767CA9 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00767CAB mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 00767CAF mov [eax], edi
    CallAt(c, 0x00766BA0, 0x00767CB6);  // 00767CB1 call 0x00766BA0
    c.esp = c.esp + 0x8u;  // 00767CB6 add esp, 0x08
loc_00767CB9:
    c.esi = R32(c.esp + 0x2Cu);  // 00767CB9 mov esi, [esp+0x2C]
    Push(c, c.esi);  // 00767CBD push esi
    CallAt(c, R32(0x922574u), 0x00767CC4);  // 00767CBE call [0x00922574]
    c.edi = R32(c.esp + 0x34u);  // 00767CC4 mov edi, [esp+0x34]
    Push(c, c.edi);  // 00767CC8 push edi
    CallAt(c, R32(0x922574u), 0x00767CCF);  // 00767CC9 call [0x00922574]
    Push(c, 0x0u);  // 00767CCF push 0x00
    Push(c, 0x0u);  // 00767CD1 push 0x00
    Push(c, 0x3F800000u);  // 00767CD3 push 0x3F800000
    Push(c, 0xC2B40000u);  // 00767CD8 push 0xC2B40000
    Push(c, c.esi);  // 00767CDD push esi
    CallAt(c, R32(0x9227B0u), 0x00767CE4);  // 00767CDE call [0x009227B0]
    Push(c, 0x0u);  // 00767CE4 push 0x00
    Push(c, 0x0u);  // 00767CE6 push 0x00
    Push(c, 0x3F800000u);  // 00767CE8 push 0x3F800000
    Push(c, 0x42B40000u);  // 00767CED push 0x42B40000
    Push(c, c.edi);  // 00767CF2 push edi
    CallAt(c, R32(0x9227B0u), 0x00767CF9);  // 00767CF3 call [0x009227B0]
    c.esp = c.esp + 0x30u;  // 00767CF9 add esp, 0x30
    Push(c, 0x7F62BCu);  // 00767CFC push 0x7F62BC
    c.ecx = c.esp + 0x10u;  // 00767D01 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00767D0A);  // 00767D05 call 0x0011EB50
    Push(c, 0x0u);  // 00767D0A push 0x00
    Push(c, 0x0u);  // 00767D0C push 0x00
    Push(c, 0x0u);  // 00767D0E push 0x00
    c.edx = c.esp + 0x18u;  // 00767D10 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00767D14 push edx
    Push(c, c.esi);  // 00767D15 push esi
    W32(c.esp + 0x30u, 0x2u);  // 00767D16 mov dword ptr [esp+0x30], 0x02
    CallAt(c, R32(0x9221DCu), 0x00767D24);  // 00767D1E call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00767D24 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00767D27 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00767D2B mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00767D38);  // 00767D33 call 0x0011D640
    Push(c, 0x7F62BCu);  // 00767D38 push 0x7F62BC
    c.ecx = c.esp + 0x10u;  // 00767D3D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00767D46);  // 00767D41 call 0x0011EB50
    Push(c, 0x0u);  // 00767D46 push 0x00
    Push(c, 0x0u);  // 00767D48 push 0x00
    Push(c, 0x0u);  // 00767D4A push 0x00
    c.eax = c.esp + 0x18u;  // 00767D4C lea eax, [esp+0x18]
    Push(c, c.eax);  // 00767D50 push eax
    Push(c, c.edi);  // 00767D51 push edi
    W32(c.esp + 0x30u, 0x3u);  // 00767D52 mov dword ptr [esp+0x30], 0x03
    CallAt(c, R32(0x9221DCu), 0x00767D60);  // 00767D5A call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00767D60 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00767D63 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00767D67 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00767D74);  // 00767D6F call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 00767D74 mov ecx, [esp+0x28]
    Push(c, 0x144597B5u);  // 00767D78 push 0x144597B5
    Push(c, c.ecx);  // 00767D7D push ecx
    CallAt(c, R32(0x9221A4u), 0x00767D84);  // 00767D7E call [0x009221A4]
    c.eax = R32(0x922078u);  // 00767D84 mov eax, [0x00922078]
    c.esp = c.esp + 0x8u;  // 00767D89 add esp, 0x08
    if (c.eax != 0) {  // 00767D8E jz 0x00767D95
        c.eax = c.eax + 0x4u;  // 00767D90 add eax, 0x04
        goto loc_00767D97;  // 00767D93 jmp 0x00767D97
    }
    c.eax = 0u;  // 00767D95 xor eax, eax
loc_00767D97:
    c.edx = R32(c.eax);  // 00767D97 mov edx, [eax]
    Push(c, 0xE3C64F9Bu);  // 00767D99 push 0xE3C64F9B
    Push(c, c.edx);  // 00767D9E push edx
    CallAt(c, R32(0x9221A4u), 0x00767DA5);  // 00767D9F call [0x009221A4]
    c.eax = R32(c.esp + 0x2Cu);  // 00767DA5 mov eax, [esp+0x2C]
    Push(c, c.eax);  // 00767DA9 push eax
    CallAt(c, 0x0011DB20, 0x00767DAF);  // 00767DAA call 0x0011DB20
    c.esi = c.eax;  // 00767DAF mov esi, eax
    c.esp = c.esp + 0xCu;  // 00767DB1 add esp, 0x0C
    if (c.esi == 0) {  // 00767DB6 jnz 0x00767DBD
        c.esi = 0x922E94u;  // 00767DB8 mov esi, 0x922E94
    }
    Push(c, 0x4C202FDEu);  // 00767DBD push 0x4C202FDE
    c.ecx = c.esi;  // 00767DC2 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00767DC9);  // 00767DC4 call 0x0011DB70
    if (c.eax == 0) {  // 00767DCB jnz 0x00767DE8
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00767DCD mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x24u, uint8_t((c.ecx & 0xFF)));  // 00767DD3 mov byte ptr [esp+0x24], cl
        c.edx = R32(c.esp + 0x24u);  // 00767DD7 mov edx, [esp+0x24]
        Push(c, c.edx);  // 00767DDB push edx
        Push(c, 0x4C202FDEu);  // 00767DDC push 0x4C202FDE
        c.ecx = c.esi;  // 00767DE1 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00767DE8);  // 00767DE3 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x14u);  // 00767DE8 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 00767DEC pop edi
    c.esi = Pop(c);  // 00767DED pop esi
    W8(c.eax, uint8_t(0x0u));  // 00767DEE mov byte ptr [eax], 0x00
    W32(c.fs_base, c.ecx);  // 00767DF1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00767DF8 pop ebx
    c.esp = c.esp + 0x14u;  // 00767DF9 add esp, 0x14
    return Ret(c);  // 00767DFC ret
}

// BroLvl_buchholz_DynArray_Resize_StartThread_ent_vec_vec_f_TROINA (00769CD0): calls DynArray_Resize, Scr_StartThread_ent_vec_vec_f_TROINA, 0x764C30, Scr_Free, DynArray_Resize, Scr_StartThread_ent_vec_vec_f_TROINA; in an SEH frame, its script strings released
void BroLvl_buchholz_DynArray_Resize_StartThread_ent_vec_vec_f_TROINA(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00769CD0 push 0xFFFFFFFF
    Push(c, 0x368120u);  // 00769CD2 push 0x368120
    c.eax = R32(c.fs_base);  // 00769CD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00769CDD push eax
    W32(c.fs_base, c.esp);  // 00769CDE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00769CE5 push ecx
    Push(c, c.ebx);  // 00769CE6 push ebx
    Push(c, c.esi);  // 00769CE7 push esi
    Push(c, c.edi);  // 00769CE8 push edi
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x3Cu)));  // 00769CE9 mov al, byte ptr [esp+0x3C]
    ua = (c.eax & 0xFF); ub = uint32_t(R8(0x922ED0u));
    W32(c.esp + 0x18u, 0x0u);  // 00769CF3 mov dword ptr [esp+0x18], 0x00
    if (ua != ub) goto loc_00769DA1;  // 00769CFB jnz 0x00769DA1
    c.eax = R32(c.esp + 0x44u);  // 00769D01 mov eax, [esp+0x44]
    c.esi = 0u;  // 00769D05 xor esi, esi
    ua = c.eax;
    W32(c.esp + 0x3Cu, c.esi);  // 00769D09 mov [esp+0x3C], esi
    if (ua != 0) goto loc_00769E22;  // 00769D0D jnz 0x00769E22
    c.ecx = R32(0x922078u);  // 00769D13 mov ecx, [0x00922078]
    c.eax = R32(c.ecx + 0x924u);  // 00769D19 mov eax, [ecx+0x924]
    c.edx = 0u;  // 00769D1F xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00769D23 setnle dl
    c.eax = c.edx;  // 00769D26 mov eax, edx
    if (c.eax == 0) goto loc_00769DA1;  // 00769D2A jz 0x00769DA1
    c.esp = c.esp;  // 00769D2C lea esp, [esp]
loc_00769D30:
    c.eax = R32(c.ecx + 0x924u);  // 00769D30 mov eax, [ecx+0x924]
    ua = c.esi; ub = c.eax;
    c.edi = c.ecx + 0x91Cu;  // 00769D38 lea edi, [ecx+0x91C]
    if (ua >= ub) {  // 00769D3E jb 0x00769D4F
        c.ecx = c.esi + 0x4u;  // 00769D40 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00769D43 push ecx
        c.edx = c.esi + 0x1u;  // 00769D44 lea edx, [esi+0x01]
        Push(c, c.edx);  // 00769D47 push edx
        c.ecx = c.edi;  // 00769D48 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00769D4F);  // 00769D4A call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00769D4F mov eax, [edi]
    c.ecx = c.eax + c.esi * 4;  // 00769D51 lea ecx, [eax+esi*4]
    c.edx = c.esp + 0x3Cu;  // 00769D54 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 00769D58 push edx
    c.eax = c.esp + 0x34u;  // 00769D59 lea eax, [esp+0x34]
    Push(c, c.eax);  // 00769D5D push eax
    c.edx = c.esp + 0x2Cu;  // 00769D5E lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00769D62 push edx
    Push(c, c.ecx);  // 00769D63 push ecx
    c.ecx = R32(c.ecx);  // 00769D64 mov ecx, [ecx]
    c.eax = c.esp;  // 00769D66 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00769D68 mov [esp+0x1C], esp
    Push(c, 0x764C30u);  // 00769D6C push 0x764C30
    Push(c, 0x0u);  // 00769D71 push 0x00
    Push(c, 0x0u);  // 00769D73 push 0x00
    Push(c, 0x0u);  // 00769D75 push 0x00
    Push(c, 0x0u);  // 00769D77 push 0x00
    W32(c.eax, c.ecx);  // 00769D79 mov [eax], ecx
    CallAt(c, 0x00690B90, 0x00769D80);  // 00769D7B call 0x00690B90
    c.ecx = R32(0x922078u);  // 00769D80 mov ecx, [0x00922078]
    c.eax = R32(c.ecx + 0x924u);  // 00769D86 mov eax, [ecx+0x924]
    c.esp = c.esp + 0x24u;  // 00769D8C add esp, 0x24
    c.esi = c.esi + 1u;  // 00769D8F inc esi
    c.edx = 0u;  // 00769D90 xor edx, edx
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 00769D94 setl dl
    W32(c.esp + 0x3Cu, c.esi);  // 00769D97 mov [esp+0x3C], esi
    c.eax = c.edx;  // 00769D9B mov eax, edx
    if (c.eax != 0) goto loc_00769D30;  // 00769D9F jnz 0x00769D30
loc_00769DA1:
    c.ebx = R32(c.esp + 0x40u);  // 00769DA1 mov ebx, [esp+0x40]
loc_00769DA5:
    c.edx = R32(c.esp + 0x34u);  // 00769DA5 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 00769DA9 push ecx
    c.ecx = R32(c.esp + 0x34u);  // 00769DAA mov ecx, [esp+0x34]
    c.eax = c.esp;  // 00769DAE mov eax, esp
    W32(c.eax, 0x0u);  // 00769DB0 mov dword ptr [eax], 0x00
    W32(c.esp + 0x40u, c.esp);  // 00769DB6 mov [esp+0x40], esp
    c.esp = c.esp - 0xCu;  // 00769DBA sub esp, 0x0C
    c.eax = c.esp;  // 00769DBD mov eax, esp
    W32(c.eax, c.ecx);  // 00769DBF mov [eax], ecx
    c.ecx = R32(c.esp + 0x48u);  // 00769DC1 mov ecx, [esp+0x48]
    W32(c.eax + 0x4u, c.edx);  // 00769DC5 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 00769DC8 mov [eax+0x08], ecx
    c.eax = R32(c.esp + 0x34u);  // 00769DCB mov eax, [esp+0x34]
    c.ecx = R32(c.esp + 0x38u);  // 00769DCF mov ecx, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 00769DD3 sub esp, 0x0C
    c.edx = c.esp;  // 00769DD6 mov edx, esp
    W32(c.edx, c.eax);  // 00769DD8 mov [edx], eax
    c.eax = R32(c.esp + 0x48u);  // 00769DDA mov eax, [esp+0x48]
    W32(c.edx + 0x4u, c.ecx);  // 00769DDE mov [edx+0x04], ecx
    Push(c, c.ecx);  // 00769DE1 push ecx
    c.ecx = R32(0x92208Cu);  // 00769DE2 mov ecx, [0x0092208C]
    W32(c.edx + 0x8u, c.eax);  // 00769DE8 mov [edx+0x08], eax
    c.eax = c.esp;  // 00769DEB mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 00769DED mov [esp+0x5C], esp
    W32(c.eax, c.ecx);  // 00769DF1 mov [eax], ecx
    CallAt(c, 0x00764C30, 0x00769DF8);  // 00769DF3 call 0x00764C30
    c.esp = c.esp + 0x20u;  // 00769DF8 add esp, 0x20
    ua = c.ebx;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00769DFD mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 00769E05 jz 0x00769E10
        Push(c, c.ebx);  // 00769E07 push ebx
        CallAt(c, 0x002F5E10, 0x00769E0D);  // 00769E08 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00769E0D add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 00769E10 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 00769E14 pop edi
    c.esi = Pop(c);  // 00769E15 pop esi
    W32(c.fs_base, c.ecx);  // 00769E16 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00769E1D pop ebx
    c.esp = c.esp + 0x10u;  // 00769E1E add esp, 0x10
    return Ret(c);  // 00769E21 ret
loc_00769E22:
    c.edi = R32(c.esp + 0x48u);  // 00769E22 mov edi, [esp+0x48]
    c.eax = 0u;  // 00769E26 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) > 0) ? 1u : 0u);  // 00769E2A setnle al
    if (c.eax == 0) goto loc_00769DA1;  // 00769E2F jz 0x00769DA1
    c.ebx = R32(c.esp + 0x40u);  // 00769E35 mov ebx, [esp+0x40]
    c.esp = c.esp;  // 00769E39 lea esp, [esp]
loc_00769E40:
    if (c.esi >= c.edi) {  // 00769E42 jb 0x00769E5D
        c.eax = c.esi + 0x4u;  // 00769E44 lea eax, [esi+0x04]
        Push(c, c.eax);  // 00769E47 push eax
        c.ecx = c.esi + 0x1u;  // 00769E48 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00769E4B push ecx
        c.ecx = c.esp + 0x48u;  // 00769E4C lea ecx, [esp+0x48]
        CallAt(c, 0x00015A90, 0x00769E55);  // 00769E50 call 0x00015A90
        c.ebx = R32(c.esp + 0x40u);  // 00769E55 mov ebx, [esp+0x40]
        c.edi = R32(c.esp + 0x48u);  // 00769E59 mov edi, [esp+0x48]
    }
    c.edx = c.esp + 0x3Cu;  // 00769E5D lea edx, [esp+0x3C]
    Push(c, c.edx);  // 00769E61 push edx
    c.edx = R32(c.ebx + c.esi * 4);  // 00769E62 mov edx, [ebx+esi*4]
    c.eax = c.esp + 0x34u;  // 00769E65 lea eax, [esp+0x34]
    Push(c, c.eax);  // 00769E69 push eax
    c.ecx = c.esp + 0x2Cu;  // 00769E6A lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00769E6E push ecx
    Push(c, c.ecx);  // 00769E6F push ecx
    c.eax = c.esp;  // 00769E70 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00769E72 mov [esp+0x1C], esp
    Push(c, 0x764C30u);  // 00769E76 push 0x764C30
    Push(c, 0x0u);  // 00769E7B push 0x00
    Push(c, 0x0u);  // 00769E7D push 0x00
    Push(c, 0x0u);  // 00769E7F push 0x00
    Push(c, 0x0u);  // 00769E81 push 0x00
    W32(c.eax, c.edx);  // 00769E83 mov [eax], edx
    CallAt(c, 0x00690B90, 0x00769E8A);  // 00769E85 call 0x00690B90
    c.esp = c.esp + 0x24u;  // 00769E8A add esp, 0x24
    c.esi = c.esi + 1u;  // 00769E8D inc esi
    c.eax = 0u;  // 00769E8E xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 00769E92 setl al
    W32(c.esp + 0x3Cu, c.esi);  // 00769E95 mov [esp+0x3C], esi
    if (c.eax != 0) goto loc_00769E40;  // 00769E9B jnz 0x00769E40
    goto loc_00769DA5;  // 00769E9D jmp 0x00769DA5
}

// BroLvl_buchholz_EndOn_GetNodeByTargetname (0076AF00): calls the script interface's Scr_EndOn, BroLvl_buchholz_GetNodeByTargetname, BroLvl_buchholz_SetSightFlagsAndFloat18, Scr_WaitTill, ScrCall_ScrPathNode_GetTarget, BroScr_NodeHasScriptWaittill, ScrPathNodeField_script_waittill, Scr_HashScriptString, Scr_WaitTill (2 times), ScrCall_ScrPathNode_GetTarget, BroLvl_buchholz_GetNodeByTargetname, the script interface's Ent_SetSightFlags, the script interface's ScrSentient_SetFloat_18, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThreadWait, the script interface's GScr_SetGoalPosFromNode, the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x3F800000, 0x591CBC64); sets to 1 the byte +0x44 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_buchholz_EndOn_GetNodeByTargetname(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0076AF00 push 0xFFFFFFFF
    Push(c, 0x368238u);  // 0076AF02 push 0x368238
    c.eax = R32(c.fs_base);  // 0076AF07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076AF0D push eax
    W32(c.fs_base, c.esp);  // 0076AF0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 0076AF15 sub esp, 0x1C
    Push(c, c.ebx);  // 0076AF18 push ebx
    Push(c, c.ebp);  // 0076AF19 push ebp
    Push(c, c.esi);  // 0076AF1A push esi
    Push(c, c.edi);  // 0076AF1B push edi
    c.esi = R32(c.esp + 0x3Cu);  // 0076AF1C mov esi, [esp+0x3C]
    Push(c, 0x6730AE8u);  // 0076AF20 push 0x6730AE8
    Push(c, c.esi);  // 0076AF25 push esi
    W32(c.esp + 0x3Cu, 0x0u);  // 0076AF26 mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x922188u), 0x0076AF34);  // 0076AF2E call [0x00922188]
    c.esp = c.esp + 0x4u;  // 0076AF34 add esp, 0x04
    c.eax = c.esp + 0x44u;  // 0076AF37 lea eax, [esp+0x44]
    c.ecx = c.esp;  // 0076AF3B mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 0076AF3D mov [esp+0x40], esp
    Push(c, c.eax);  // 0076AF41 push eax
    CallAt(c, 0x0011D5E0, 0x0076AF47);  // 0076AF42 call 0x0011D5E0
    c.ecx = c.esp + 0x14u;  // 0076AF47 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0076AF4B push ecx
    CallAt(c, 0x00764EB0, 0x0076AF51);  // 0076AF4C call 0x00764EB0
    c.edi = R32(c.esp + 0x18u);  // 0076AF51 mov edi, [esp+0x18]
    c.esp = c.esp + 0x8u;  // 0076AF55 add esp, 0x08
    if (c.edi == 0) goto loc_0076B0C4;  // 0076AF5A jz 0x0076B0C4
    if (c.edi == 0xFFFFFFFFu) goto loc_0076B0C4;  // 0076AF63 jz 0x0076B0C4
    Push(c, c.edi);  // 0076AF69 push edi
    Push(c, c.ecx);  // 0076AF6A push ecx
    c.eax = c.esp;  // 0076AF6B mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0076AF6D mov [esp+0x44], esp
    W32(c.eax, c.esi);  // 0076AF71 mov [eax], esi
    CallAt(c, 0x00766BA0, 0x0076AF78);  // 0076AF73 call 0x00766BA0
    c.esp = c.esp + 0x8u;  // 0076AF78 add esp, 0x08
    c.ebp = 0x32304Cu;  // 0076AF7B mov ebp, 0x32304C
loc_0076AF80:
    Push(c, c.ebp);  // 0076AF80 push ebp
    Push(c, c.ecx);  // 0076AF81 push ecx
    c.eax = c.esp;  // 0076AF82 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0076AF84 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 0076AF88 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0076AF8F);  // 0076AF8A call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0076AF8F add esp, 0x08
    c.edx = c.esp + 0x14u;  // 0076AF92 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0076AF96 push edx
    c.ecx = c.esp + 0x14u;  // 0076AF97 lea ecx, [esp+0x14]
    CallAt(c, 0x00119A80, 0x0076AFA0);  // 0076AF9B call 0x00119A80
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x14u;  // 0076AFA3 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0076AFA7 setnz bl
    CallAt(c, 0x0011D640, 0x0076AFAF);  // 0076AFAA call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0076B0B5;  // 0076AFB1 jz 0x0076B0B5
    c.eax = c.esp + 0x3Cu;  // 0076AFB7 lea eax, [esp+0x3C]
    Push(c, c.edi);  // 0076AFBB push edi
    Push(c, c.eax);  // 0076AFBC push eax
    CallAt(c, 0x00198B60, 0x0076AFC2);  // 0076AFBD call 0x00198B60
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0076AFC2 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0076AFC4 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 0076AFC9 jz 0x0076B00D
        c.ecx = c.esp + 0x18u;  // 0076AFCB lea ecx, [esp+0x18]
        Push(c, c.edi);  // 0076AFCF push edi
        Push(c, c.ecx);  // 0076AFD0 push ecx
        CallAt(c, 0x0018B360, 0x0076AFD6);  // 0076AFD1 call 0x0018B360
        Push(c, c.eax);  // 0076AFD6 push eax
        c.edx = c.esp + 0x30u;  // 0076AFD7 lea edx, [esp+0x30]
        Push(c, c.edx);  // 0076AFDB push edx
        W8(c.esp + 0x44u, uint8_t(0x1u));  // 0076AFDC mov byte ptr [esp+0x44], 0x01
        CallAt(c, 0x0011D8B0, 0x0076AFE6);  // 0076AFE1 call 0x0011D8B0
        c.eax = R32(c.eax);  // 0076AFE6 mov eax, [eax]
        c.esp = c.esp + 0x10u;  // 0076AFE8 add esp, 0x10
        Push(c, c.eax);  // 0076AFEB push eax
        Push(c, c.ecx);  // 0076AFEC push ecx
        c.eax = c.esp;  // 0076AFED mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 0076AFEF mov [esp+0x28], esp
        W32(c.eax, c.esi);  // 0076AFF3 mov [eax], esi
        CallAt(c, 0x0011E570, 0x0076AFFA);  // 0076AFF5 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0076AFFA add esp, 0x08
        c.ecx = c.esp + 0x18u;  // 0076AFFD lea ecx, [esp+0x18]
        W8(c.esp + 0x34u, uint8_t(0x0u));  // 0076B001 mov byte ptr [esp+0x34], 0x00
        CallAt(c, 0x0011D640, 0x0076B00B);  // 0076B006 call 0x0011D640
        goto loc_0076B02C;  // 0076B00B jmp 0x0076B02C
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x44u)));  // 0076B00D mov al, byte ptr [esp+0x44]
    if ((c.eax & 0xFF) == 0) goto loc_0076B02C;  // 0076B013 jz 0x0076B02C
    c.eax = 0xEDC6DDD3u;  // 0076B015 mov eax, 0xEDC6DDD3
    Push(c, c.eax);  // 0076B01A push eax
    Push(c, c.ecx);  // 0076B01B push ecx
    c.eax = c.esp;  // 0076B01C mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0076B01E mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 0076B022 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0076B029);  // 0076B024 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0076B029 add esp, 0x08
loc_0076B02C:
    Push(c, c.ecx);  // 0076B02C push ecx
    c.ecx = c.esp;  // 0076B02D mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0076B02F mov [esp+0x24], esp
    Push(c, c.ecx);  // 0076B033 push ecx
    c.ecx = c.esp + 0x18u;  // 0076B034 lea ecx, [esp+0x18]
    CallAt(c, 0x00119A80, 0x0076B03D);  // 0076B038 call 0x00119A80
    c.edx = c.esp + 0x2Cu;  // 0076B03D lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0076B041 push edx
    CallAt(c, 0x00764EB0, 0x0076B047);  // 0076B042 call 0x00764EB0
    c.edi = R32(c.eax);  // 0076B047 mov edi, [eax]
    Push(c, 0x0u);  // 0076B049 push 0x00
    Push(c, 0x1u);  // 0076B04B push 0x01
    Push(c, 0x1u);  // 0076B04D push 0x01
    Push(c, c.esi);  // 0076B04F push esi
    W32(c.esp + 0x28u, c.edi);  // 0076B050 mov [esp+0x28], edi
    W32(c.esp + 0x34u, c.edi);  // 0076B054 mov [esp+0x34], edi
    CallAt(c, R32(0x9223A0u), 0x0076B05E);  // 0076B058 call [0x009223A0]
    Push(c, 0x3F800000u);  // 0076B05E push 0x3F800000
    Push(c, c.esi);  // 0076B063 push esi
    CallAt(c, R32(0x922DF4u), 0x0076B06A);  // 0076B064 call [0x00922DF4]
    Push(c, 0xCu);  // 0076B06A push 0x0C
    CallAt(c, R32(0x922928u), 0x0076B072);  // 0076B06C call [0x00922928]
    c.esp = c.esp + 0x24u;  // 0076B072 add esp, 0x24
    if (c.eax != 0) {  // 0076B077 jz 0x0076B08B
        W32(c.eax, 0x7F5BA0u);  // 0076B079 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7606F0u);  // 0076B07F mov dword ptr [eax+0x04], 0x7606F0
        W32(c.eax + 0x8u, c.esi);  // 0076B086 mov [eax+0x08], esi
        goto loc_0076B08D;  // 0076B089 jmp 0x0076B08D
    }
    c.eax = 0u;  // 0076B08B xor eax, eax
loc_0076B08D:
    Push(c, c.eax);  // 0076B08D push eax
    Push(c, 0x32304Cu);  // 0076B08E push 0x32304C
    Push(c, c.esi);  // 0076B093 push esi
    Push(c, c.esi);  // 0076B094 push esi
    Push(c, 0x0u);  // 0076B095 push 0x00
    Push(c, 0x0u);  // 0076B097 push 0x00
    Push(c, 0x0u);  // 0076B099 push 0x00
    CallAt(c, R32(0x922170u), 0x0076B0A1);  // 0076B09B call [0x00922170]
    c.eax = c.esp + 0x38u;  // 0076B0A1 lea eax, [esp+0x38]
    Push(c, c.eax);  // 0076B0A5 push eax
    Push(c, c.esi);  // 0076B0A6 push esi
    CallAt(c, R32(0x922688u), 0x0076B0AD);  // 0076B0A7 call [0x00922688]
    c.esp = c.esp + 0x24u;  // 0076B0AD add esp, 0x24
    goto loc_0076AF80;  // 0076B0B0 jmp 0x0076AF80
loc_0076B0B5:
    Push(c, 0x591CBC64u);  // 0076B0B5 push 0x591CBC64
    Push(c, c.esi);  // 0076B0BA push esi
    CallAt(c, R32(0x9221A4u), 0x0076B0C1);  // 0076B0BB call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0076B0C1 add esp, 0x08
loc_0076B0C4:
    c.ecx = c.esp + 0x40u;  // 0076B0C4 lea ecx, [esp+0x40]
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 0076B0C8 mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0076B0D5);  // 0076B0D0 call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 0076B0D5 mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 0076B0D9 pop edi
    c.esi = Pop(c);  // 0076B0DA pop esi
    c.ebp = Pop(c);  // 0076B0DB pop ebp
    W32(c.fs_base, c.ecx);  // 0076B0DC mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0076B0E3 pop ebx
    c.esp = c.esp + 0x28u;  // 0076B0E4 add esp, 0x28
    return Ret(c);  // 0076B0E7 ret
}

// BroLvl_buchholz_DynArray_Resize_GetFloat_d4 (0076C2DD): calls DynArray_Resize (2 times), the script interface's ScrActor_GetFloat_d4, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, the script interface's ScrActor_SetFloat_d4, DynArray_Resize (3 times), Mission_Call158AA0_Level
void BroLvl_buchholz_DynArray_Resize_GetFloat_d4(X86Context& c) {
    c.ecx = c.ecx;  // 0076C2DD lea ecx, [ecx]
loc_0076C2E0:
    c.ebx = c.eax + 0x91Cu;  // 0076C2E0 lea ebx, [eax+0x91C]
    c.eax = R32(c.ebx + 0x8u);  // 0076C2E6 mov eax, [ebx+0x08]
    c.ebp = c.esi - 0x1u;  // 0076C2E9 lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 0076C2EE jb 0x0076C2FC
        c.eax = c.esi + 0x3u;  // 0076C2F0 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0076C2F3 push eax
        Push(c, c.esi);  // 0076C2F4 push esi
        c.ecx = c.ebx;  // 0076C2F5 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0076C2FC);  // 0076C2F7 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 0076C2FC mov eax, [ebx]
    c.ecx = R32(c.eax + c.edi * 1);  // 0076C2FE mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 0076C301 add eax, edi
    Push(c, c.ecx);  // 0076C303 push ecx
    CallAt(c, R32(0x922214u), 0x0076C30A);  // 0076C304 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0076C30A add esp, 0x04
    if (c.eax == 0) goto loc_0076C49F;  // 0076C30F jz 0x0076C49F
    c.ebx = R32(0x922078u);  // 0076C315 mov ebx, [0x00922078]
    c.eax = R32(c.ebx + 0x924u);  // 0076C31B mov eax, [ebx+0x924]
    c.ebx = c.ebx + 0x91Cu;  // 0076C321 add ebx, 0x91C
    if (c.ebp >= c.eax) {  // 0076C329 jb 0x0076C337
        c.edx = c.esi + 0x3u;  // 0076C32B lea edx, [esi+0x03]
        Push(c, c.edx);  // 0076C32E push edx
        Push(c, c.esi);  // 0076C32F push esi
        c.ecx = c.ebx;  // 0076C330 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0076C337);  // 0076C332 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 0076C337 mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 0076C339 add eax, edi
    c.eax = R32(c.eax);  // 0076C33B mov eax, [eax]
    Push(c, c.eax);  // 0076C33D push eax
    CallAt(c, R32(0x922C58u), 0x0076C344);  // 0076C33E call [0x00922C58]
    FstpF(c, c.esp + 0x20u);  // 0076C344 fstp [esp+0x20]
    c.ebx = R32(0x922078u);  // 0076C348 mov ebx, [0x00922078]
    c.eax = R32(c.ebx + 0x924u);  // 0076C34E mov eax, [ebx+0x924]
    c.ebx = c.ebx + 0x91Cu;  // 0076C354 add ebx, 0x91C
    c.esp = c.esp + 0x4u;  // 0076C35A add esp, 0x04
    if (c.ebp >= c.eax) {  // 0076C35F jb 0x0076C36D
        c.ecx = c.esi + 0x3u;  // 0076C361 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 0076C364 push ecx
        Push(c, c.esi);  // 0076C365 push esi
        c.ecx = c.ebx;  // 0076C366 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0076C36D);  // 0076C368 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 0076C36D mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 0076C36F add eax, edi
    c.eax = R32(c.eax);  // 0076C371 mov eax, [eax]
    Push(c, c.eax);  // 0076C373 push eax
    CallAt(c, 0x0011DB20, 0x0076C379);  // 0076C374 call 0x0011DB20
    c.ebx = c.eax;  // 0076C379 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 0076C37B add esp, 0x04
    if (c.ebx == 0) {  // 0076C380 jnz 0x0076C387
        c.ebx = 0x922E94u;  // 0076C382 mov ebx, 0x922E94
    }
    Push(c, 0xD83409u);  // 0076C387 push 0xD83409
    c.ecx = c.ebx;  // 0076C38C mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x0076C393);  // 0076C38E call 0x0011DB70
    if (c.eax == 0) {  // 0076C395 jnz 0x0076C3B6
        LoadSS(c, 0, R32(0x922EACu));  // 0076C397 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0076C39F movss [esp+0x18], xmm0
        c.edx = R32(c.esp + 0x18u);  // 0076C3A5 mov edx, [esp+0x18]
        Push(c, c.edx);  // 0076C3A9 push edx
        Push(c, 0xD83409u);  // 0076C3AA push 0xD83409
        c.ecx = c.ebx;  // 0076C3AF mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x0076C3B6);  // 0076C3B1 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 0076C3B6 mov ecx, [esp+0x1C]
    W32(c.eax, c.ecx);  // 0076C3BA mov [eax], ecx
    c.ebx = R32(0x922078u);  // 0076C3BC mov ebx, [0x00922078]
    c.eax = R32(c.ebx + 0x924u);  // 0076C3C2 mov eax, [ebx+0x924]
    c.ebx = c.ebx + 0x91Cu;  // 0076C3C8 add ebx, 0x91C
    if (c.ebp >= c.eax) {  // 0076C3D0 jb 0x0076C3DE
        c.edx = c.esi + 0x3u;  // 0076C3D2 lea edx, [esi+0x03]
        Push(c, c.edx);  // 0076C3D5 push edx
        Push(c, c.esi);  // 0076C3D6 push esi
        c.ecx = c.ebx;  // 0076C3D7 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0076C3DE);  // 0076C3D9 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 0076C3DE mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 0076C3E0 add eax, edi
    c.eax = R32(c.eax);  // 0076C3E2 mov eax, [eax]
    Push(c, 0x3F800000u);  // 0076C3E4 push 0x3F800000
    Push(c, c.eax);  // 0076C3E9 push eax
    CallAt(c, R32(0x922C5Cu), 0x0076C3F0);  // 0076C3EA call [0x00922C5C]
    c.eax = R32(0x922078u);  // 0076C3F0 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x924u);  // 0076C3F5 mov ecx, [eax+0x924]
    c.ebx = c.eax + 0x91Cu;  // 0076C3FB lea ebx, [eax+0x91C]
    c.esp = c.esp + 0x8u;  // 0076C401 add esp, 0x08
    if (c.ebp >= c.ecx) {  // 0076C406 jb 0x0076C419
        c.ecx = c.esi + 0x3u;  // 0076C408 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 0076C40B push ecx
        Push(c, c.esi);  // 0076C40C push esi
        c.ecx = c.ebx;  // 0076C40D mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0076C414);  // 0076C40F call 0x00015A90
        c.eax = R32(0x922078u);  // 0076C414 mov eax, [0x00922078]
    }
    c.ecx = R32(c.ebx);  // 0076C419 mov ecx, [ebx]
    c.edx = R32(c.eax + 0x870u);  // 0076C41B mov edx, [eax+0x870]
    c.ecx = c.ecx + c.edi;  // 0076C421 add ecx, edi
    c.ecx = R32(c.ecx);  // 0076C423 mov ecx, [ecx]
    if (c.ecx == c.edx) goto loc_0076C4A4;  // 0076C427 jz 0x0076C4A4
    c.edx = c.esi - 0x1u;  // 0076C429 lea edx, [esi-0x01]
    c.edx = c.edx & 0x80000001u;  // 0076C42C and edx, 0x80000001
    if (int32_t(c.edx) < 0) {  // 0076C432 jns 0x0076C439
        c.edx = c.edx - 1u;  // 0076C434 dec edx
        c.edx = c.edx | 0xFFFFFFFEu;  // 0076C435 or edx, 0xFFFFFFFE
        c.edx = c.edx + 1u;  // 0076C438 inc edx
    }
    c.ebx = c.eax + 0x91Cu;  // 0076C439 lea ebx, [eax+0x91C]
    c.eax = R32(c.ebx + 0x8u);  // 0076C43F mov eax, [ebx+0x08]
    if (c.edx == 0) goto loc_0076C46B;  // 0076C442 jz 0x0076C46B (the zero flag of 0076C42C and, or of 0076C438 inc: edx as it ends)
    if (c.ebp >= c.eax) {  // 0076C446 jb 0x0076C454
        c.eax = c.esi + 0x3u;  // 0076C448 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0076C44B push eax
        Push(c, c.esi);  // 0076C44C push esi
        c.ecx = c.ebx;  // 0076C44D mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0076C454);  // 0076C44F call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 0076C454 mov eax, [ebx]
    c.edx = R32(c.eax + c.edi * 1);  // 0076C456 mov edx, [eax+edi*1]
    Push(c, c.ecx);  // 0076C459 push ecx
    c.eax = c.eax + c.edi;  // 0076C45A add eax, edi
    c.ecx = c.esp;  // 0076C45C mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0076C45E mov [esp+0x24], esp
    W32(c.ecx, c.edx);  // 0076C462 mov [ecx], edx
    Push(c, c.ecx);  // 0076C464 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0076C465 mov ecx, [esp+0x18]
    goto loc_0076C48F;  // 0076C469 jmp 0x0076C48F
loc_0076C46B:
    if (c.ebp >= c.eax) {  // 0076C46D jb 0x0076C47B
        c.edx = c.esi + 0x3u;  // 0076C46F lea edx, [esi+0x03]
        Push(c, c.edx);  // 0076C472 push edx
        Push(c, c.esi);  // 0076C473 push esi
        c.ecx = c.ebx;  // 0076C474 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0076C47B);  // 0076C476 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 0076C47B mov eax, [ebx]
    Push(c, c.ecx);  // 0076C47D push ecx
    c.eax = c.eax + c.edi;  // 0076C47E add eax, edi
    c.eax = R32(c.eax);  // 0076C480 mov eax, [eax]
    c.ecx = c.esp;  // 0076C482 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0076C484 mov [esp+0x24], esp
    W32(c.ecx, c.eax);  // 0076C488 mov [ecx], eax
    Push(c, c.ecx);  // 0076C48A push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0076C48B mov ecx, [esp+0x1C]
loc_0076C48F:
    c.eax = c.esp;  // 0076C48F mov eax, esp
    W32(c.eax, c.ecx);  // 0076C491 mov [eax], ecx
    W32(c.esp + 0x28u, c.esp);  // 0076C493 mov [esp+0x28], esp
    CallAt(c, 0x0015AA50, 0x0076C49C);  // 0076C497 call 0x0015AA50
    c.esp = c.esp + 0x8u;  // 0076C49C add esp, 0x08
loc_0076C49F:
    c.eax = R32(0x922078u);  // 0076C49F mov eax, [0x00922078]
loc_0076C4A4:
    c.ecx = R32(c.eax + 0x924u);  // 0076C4A4 mov ecx, [eax+0x924]
    c.esi = c.esi + 1u;  // 0076C4AA inc esi
    c.edx = c.esi - 0x1u;  // 0076C4AB lea edx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 0076C4AE add edi, 0x04
    if (int32_t(c.edx) < int32_t(c.ecx)) goto loc_0076C2E0;  // 0076C4B3 jl 0x0076C2E0
    c.edi = Pop(c);  // 0076C4B9 pop edi
    c.esi = Pop(c);  // 0076C4BA pop esi
    c.ebp = Pop(c);  // 0076C4BB pop ebp
    c.ebx = Pop(c);  // 0076C4BC pop ebx
    c.esp = c.esp + 0x14u;  // 0076C4BD add esp, 0x14
    return Ret(c);  // 0076C4C0 ret
}

// BroLvl_buchholz_DynArray_Resize_IsAlive_nogravity (0076C58D): calls DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, ScrField_deathanim, DynArray_Resize ("nogravity"), the script interface's Actor_SetPose, DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, Scr_Wait, the script interface's GScr_Vehicle_SetSpeed, Scr_Free; sets to 1 the byte +0x38 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_buchholz_DynArray_Resize_IsAlive_nogravity(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 0076C58D lea ecx, [ecx]
loc_0076C590:
    c.ebp = c.esi - 0x1u;  // 0076C590 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 0076C595 jnb 0x0076C5A0
        c.edx = R32(c.esp + 0x18u);  // 0076C597 mov edx, [esp+0x18]
        c.eax = c.edi + c.edx * 1;  // 0076C59B lea eax, [edi+edx*1]
        goto loc_0076C5B5;  // 0076C59E jmp 0x0076C5B5
    }
    c.eax = c.esi + 0x3u;  // 0076C5A0 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0076C5A3 push eax
    Push(c, c.esi);  // 0076C5A4 push esi
    c.ecx = c.esp + 0x20u;  // 0076C5A5 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0076C5AE);  // 0076C5A9 call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 0076C5AE mov ecx, [esp+0x18]
    c.eax = c.edi + c.ecx * 1;  // 0076C5B2 lea eax, [edi+ecx*1]
loc_0076C5B5:
    c.eax = R32(c.eax);  // 0076C5B5 mov eax, [eax]
    Push(c, c.eax);  // 0076C5B7 push eax
    CallAt(c, R32(0x922210u), 0x0076C5BE);  // 0076C5B8 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0076C5BE add esp, 0x04
    if (c.eax == 0) goto loc_0076C6EE;  // 0076C5C3 jz 0x0076C6EE
    if (c.ebp < R32(c.esp + 0x20u)) {  // 0076C5CD jnb 0x0076C5D8
        c.edx = R32(c.esp + 0x18u);  // 0076C5CF mov edx, [esp+0x18]
        c.eax = c.edi + c.edx * 1;  // 0076C5D3 lea eax, [edi+edx*1]
        goto loc_0076C5ED;  // 0076C5D6 jmp 0x0076C5ED
    }
    c.eax = c.esi + 0x3u;  // 0076C5D8 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0076C5DB push eax
    Push(c, c.esi);  // 0076C5DC push esi
    c.ecx = c.esp + 0x20u;  // 0076C5DD lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0076C5E6);  // 0076C5E1 call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 0076C5E6 mov ecx, [esp+0x18]
    c.eax = c.edi + c.ecx * 1;  // 0076C5EA lea eax, [edi+ecx*1]
loc_0076C5ED:
    c.edx = R32(c.eax);  // 0076C5ED mov edx, [eax]
    Push(c, c.ecx);  // 0076C5EF push ecx
    c.ecx = c.esp;  // 0076C5F0 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0076C5F2 mov [esp+0x18], esp
    W32(c.ecx, c.edx);  // 0076C5F6 mov [ecx], edx
    CallAt(c, 0x001A3ED0, 0x0076C5FD);  // 0076C5F8 call 0x001A3ED0
    c.ecx = R32(0x8CE7B4u);  // 0076C5FD mov ecx, [0x008CE7B4]
    c.esp = c.esp + 0x4u;  // 0076C603 add esp, 0x04
    W32(c.eax, c.ecx);  // 0076C606 mov [eax], ecx
    Push(c, 0x83AC50u);  // 0076C608 push 0x83AC50
    c.ecx = c.esp + 0x14u;  // 0076C60D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0076C616);  // 0076C611 call 0x0011EB50
    ua = c.ebp; ub = R32(c.esp + 0x20u);
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 0076C61A mov byte ptr [esp+0x38], 0x01
    if (ua < ub) {  // 0076C61F jnb 0x0076C62A
        c.edx = R32(c.esp + 0x18u);  // 0076C621 mov edx, [esp+0x18]
        c.eax = c.edi + c.edx * 1;  // 0076C625 lea eax, [edi+edx*1]
        goto loc_0076C63F;  // 0076C628 jmp 0x0076C63F
    }
    c.eax = c.esi + 0x3u;  // 0076C62A lea eax, [esi+0x03]
    Push(c, c.eax);  // 0076C62D push eax
    Push(c, c.esi);  // 0076C62E push esi
    c.ecx = c.esp + 0x20u;  // 0076C62F lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0076C638);  // 0076C633 call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 0076C638 mov ecx, [esp+0x18]
    c.eax = c.edi + c.ecx * 1;  // 0076C63C lea eax, [edi+ecx*1]
loc_0076C63F:
    c.eax = R32(c.eax);  // 0076C63F mov eax, [eax]
    c.edx = c.esp + 0x10u;  // 0076C641 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0076C645 push edx
    Push(c, c.eax);  // 0076C646 push eax
    CallAt(c, R32(0x92273Cu), 0x0076C64D);  // 0076C647 call [0x0092273C]
    c.esp = c.esp + 0x8u;  // 0076C64D add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0076C650 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 0076C654 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x0076C65E);  // 0076C659 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 0076C65E xorps xmm0, xmm0
    ua = c.ebp; ub = R32(c.esp + 0x20u);
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0076C665 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0076C66B movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0076C671 movss [esp+0x2C], xmm0
    if (ua < ub) {  // 0076C677 jnb 0x0076C681
        c.eax = R32(c.esp + 0x18u);  // 0076C679 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 0076C67D add eax, edi
        goto loc_0076C696;  // 0076C67F jmp 0x0076C696
    }
    c.ecx = c.esi + 0x3u;  // 0076C681 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0076C684 push ecx
    Push(c, c.esi);  // 0076C685 push esi
    c.ecx = c.esp + 0x20u;  // 0076C686 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0076C68F);  // 0076C68A call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 0076C68F mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 0076C693 lea eax, [edi+edx*1]
loc_0076C696:
    c.eax = R32(c.eax);  // 0076C696 mov eax, [eax]
    Push(c, c.eax);  // 0076C698 push eax
    CallAt(c, R32(0x922B90u), 0x0076C69F);  // 0076C699 call [0x00922B90]
    c.ebx = c.eax;  // 0076C69F mov ebx, eax
    c.eax = R32(c.esp + 0x24u);  // 0076C6A1 mov eax, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 0076C6A5 add esp, 0x04
    if (c.ebp < c.eax) {  // 0076C6AA jnb 0x0076C6B5
        c.ecx = R32(c.esp + 0x18u);  // 0076C6AC mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 0076C6B0 lea eax, [edi+ecx*1]
        goto loc_0076C6C9;  // 0076C6B3 jmp 0x0076C6C9
    }
    c.edx = c.esi + 0x3u;  // 0076C6B5 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0076C6B8 push edx
    Push(c, c.esi);  // 0076C6B9 push esi
    c.ecx = c.esp + 0x20u;  // 0076C6BA lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0076C6C3);  // 0076C6BE call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 0076C6C3 mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 0076C6C7 add eax, edi
loc_0076C6C9:
    c.eax = R32(c.eax);  // 0076C6C9 mov eax, [eax]
    c.ecx = c.ebx + c.ebx * 1;  // 0076C6CB lea ecx, [ebx+ebx*1]
    W32(c.esp + 0x14u, c.ecx);  // 0076C6CE mov [esp+0x14], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0076C6D2 fild [esp+0x14]
    c.edx = c.esp + 0x24u;  // 0076C6D6 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0076C6DA push edx
    FstpF(c, c.esp + 0x18u);  // 0076C6DB fstp [esp+0x18]
    c.ecx = R32(c.esp + 0x18u);  // 0076C6DF mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 0076C6E3 push ecx
    Push(c, c.eax);  // 0076C6E4 push eax
    CallAt(c, R32(0x922558u), 0x0076C6EB);  // 0076C6E5 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 0076C6EB add esp, 0x0C
loc_0076C6EE:
    c.eax = R32(c.esp + 0x20u);  // 0076C6EE mov eax, [esp+0x20]
    c.esi = c.esi + 1u;  // 0076C6F2 inc esi
    c.ecx = 0u;  // 0076C6F3 xor ecx, ecx
    c.edi = c.edi + 0x4u;  // 0076C6F5 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 0076C6F8 lea edx, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 0076C6FD setl cl
    if (c.ecx != 0) goto loc_0076C590;  // 0076C702 jnz 0x0076C590
    Push(c, 0x3DCCCCCDu);  // 0076C708 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0076C712);  // 0076C70D call 0x0011E4F0
    c.eax = R32(0x922078u);  // 0076C712 mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x878u);  // 0076C717 mov eax, [eax+0x878]
    Push(c, 0x40400000u);  // 0076C71D push 0x40400000
    Push(c, 0x40400000u);  // 0076C722 push 0x40400000
    Push(c, c.eax);  // 0076C727 push eax
    CallAt(c, R32(0x922890u), 0x0076C72E);  // 0076C728 call [0x00922890]
    c.eax = R32(c.esp + 0x28u);  // 0076C72E mov eax, [esp+0x28]
    c.esi = R32(c.esp + 0x50u);  // 0076C732 mov esi, [esp+0x50]
    c.esp = c.esp + 0x10u;  // 0076C736 add esp, 0x10
    ua = c.eax;
    W32(c.esi, 0x0u);  // 0076C73B mov dword ptr [esi], 0x00
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0076C741 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != 0) {  // 0076C749 jz 0x0076C754
        Push(c, c.eax);  // 0076C74B push eax
        CallAt(c, 0x002F5E10, 0x0076C751);  // 0076C74C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0076C751 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 0076C754 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 0076C758 pop edi
    c.eax = c.esi;  // 0076C759 mov eax, esi
    c.esi = Pop(c);  // 0076C75B pop esi
    c.ebp = Pop(c);  // 0076C75C pop ebp
    W32(c.fs_base, c.ecx);  // 0076C75D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0076C764 pop ebx
    c.esp = c.esp + 0x2Cu;  // 0076C765 add esp, 0x2C
    return Ret(c);  // 0076C768 ret
}

// BroLvl_buchholz_EndOn_GetEntArrayFirst_barnes237 (0077BB20): calls the script interface's Scr_EndOn, BroLvl_buchholz_GetEntArrayFirst ("barnes237"), the script interface's GScr_PlaySound ("mortar_fire"), Scr_Wait, the script interface's GScr_PlaySound, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, the script interface's ScrEnt_GetOrigin, the script interface's GScr_RadiusDamage, ScrCall_ScrEnt_GetScriptNoteworthy, Scr_HashScriptString, HashMap_Index_BUCHHOLZ_78E350, HashMap_Find_BUCHHOLZ, HashMap_Insert_BUCHHOLZ, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrCall_ScrEnt_GetTarget (2 times), BroLvl_buchholz_GetEntArrayFirst; in an SEH frame, its script strings released
void BroLvl_buchholz_EndOn_GetEntArrayFirst_barnes237(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0077BB20 push 0xFFFFFFFF
    Push(c, 0x368D28u);  // 0077BB22 push 0x368D28
    c.eax = R32(c.fs_base);  // 0077BB27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0077BB2D push eax
    W32(c.fs_base, c.esp);  // 0077BB2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x60u;  // 0077BB35 sub esp, 0x60
    Push(c, c.ebx);  // 0077BB38 push ebx
    Push(c, c.ebp);  // 0077BB39 push ebp
    Push(c, c.esi);  // 0077BB3A push esi
    c.esi = R32(c.esp + 0x7Cu);  // 0077BB3B mov esi, [esp+0x7C]
    Push(c, c.edi);  // 0077BB3F push edi
    Push(c, 0x8FF39E89u);  // 0077BB40 push 0x8FF39E89
    Push(c, c.esi);  // 0077BB45 push esi
    CallAt(c, R32(0x922188u), 0x0077BB4C);  // 0077BB46 call [0x00922188]
    c.esp = c.esp + 0x4u;  // 0077BB4C add esp, 0x04
    c.ecx = c.esp;  // 0077BB4F mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0077BB51 mov [esp+0x28], esp
    Push(c, 0x821208u);  // 0077BB55 push 0x821208
    CallAt(c, 0x0011EB50, 0x0077BB5F);  // 0077BB5A call 0x0011EB50
    c.eax = c.esp + 0x20u;  // 0077BB5F lea eax, [esp+0x20]
    Push(c, c.eax);  // 0077BB63 push eax
    CallAt(c, 0x00764E40, 0x0077BB69);  // 0077BB64 call 0x00764E40
    c.ebp = R32(c.esp + 0x24u);  // 0077BB69 mov ebp, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 0077BB6D add esp, 0x08
    c.ebx = 0u;  // 0077BB70 xor ebx, ebx
loc_0077BB72:
    Push(c, 0x80CFA8u);  // 0077BB72 push 0x80CFA8
    c.ecx = c.esp + 0x18u;  // 0077BB77 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0077BB80);  // 0077BB7B call 0x0011EB50
    Push(c, c.ebx);  // 0077BB80 push ebx
    Push(c, c.ebx);  // 0077BB81 push ebx
    Push(c, c.ebx);  // 0077BB82 push ebx
    c.ecx = c.esp + 0x20u;  // 0077BB83 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0077BB87 push ecx
    Push(c, c.ebp);  // 0077BB88 push ebp
    W32(c.esp + 0x8Cu, c.ebx);  // 0077BB89 mov [esp+0x8C], ebx
    CallAt(c, R32(0x9221DCu), 0x0077BB96);  // 0077BB90 call [0x009221DC]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0077BB96 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0077BB99 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0077BB9C lea ecx, [esp+0x14]
    W32(c.esp + 0x78u, c.edi);  // 0077BBA0 mov [esp+0x78], edi
    CallAt(c, 0x0011D640, 0x0077BBA9);  // 0077BBA4 call 0x0011D640
    Push(c, 0x3FC00000u);  // 0077BBA9 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x0077BBB3);  // 0077BBAE call 0x0011E4F0
    c.eax = R32(0x922078u);  // 0077BBB3 mov eax, [0x00922078]
    Push(c, c.ebx);  // 0077BBB8 push ebx
    Push(c, c.ebx);  // 0077BBB9 push ebx
    c.eax = c.eax + 0x6E8u;  // 0077BBBA add eax, 0x6E8
    Push(c, c.ebx);  // 0077BBBF push ebx
    Push(c, c.eax);  // 0077BBC0 push eax
    Push(c, c.esi);  // 0077BBC1 push esi
    CallAt(c, R32(0x9221DCu), 0x0077BBC8);  // 0077BBC2 call [0x009221DC]
    c.edx = c.esp + 0x70u;  // 0077BBC8 lea edx, [esp+0x70]
    Push(c, c.esi);  // 0077BBCC push esi
    Push(c, c.edx);  // 0077BBCD push edx
    CallAt(c, R32(0x922B20u), 0x0077BBD4);  // 0077BBCE call [0x00922B20]
    c.ecx = R32(c.eax);  // 0077BBD4 mov ecx, [eax]
    W32(c.esp + 0x60u, c.ecx);  // 0077BBD6 mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x4u);  // 0077BBDA mov edx, [eax+0x04]
    Push(c, 0x44BB8000u);  // 0077BBDD push 0x44BB8000
    c.ecx = c.esp + 0x64u;  // 0077BBE2 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 0077BBE6 push ecx
    W32(c.esp + 0x6Cu, c.edx);  // 0077BBE7 mov [esp+0x6C], edx
    c.eax = R32(c.eax + 0x8u);  // 0077BBEB mov eax, [eax+0x08]
    Push(c, 0x40400000u);  // 0077BBEE push 0x40400000
    Push(c, 0x3ECCCCCDu);  // 0077BBF3 push 0x3ECCCCCD
    W32(c.esp + 0x78u, c.eax);  // 0077BBF8 mov [esp+0x78], eax
    CallAt(c, R32(0x922444u), 0x0077BC02);  // 0077BBFC call [0x00922444]
    c.edx = c.esp + 0x94u;  // 0077BC02 lea edx, [esp+0x94]
    Push(c, c.esi);  // 0077BC09 push esi
    Push(c, c.edx);  // 0077BC0A push edx
    CallAt(c, R32(0x922B20u), 0x0077BC11);  // 0077BC0B call [0x00922B20]
    c.ecx = R32(c.eax);  // 0077BC11 mov ecx, [eax]
    W32(c.esp + 0x84u, c.ecx);  // 0077BC13 mov [esp+0x84], ecx
    c.edx = R32(c.eax + 0x4u);  // 0077BC1A mov edx, [eax+0x04]
    Push(c, 0x3F800000u);  // 0077BC1D push 0x3F800000
    Push(c, 0x43480000u);  // 0077BC22 push 0x43480000
    W32(c.esp + 0x90u, c.edx);  // 0077BC27 mov [esp+0x90], edx
    c.eax = R32(c.eax + 0x8u);  // 0077BC2E mov eax, [eax+0x08]
    c.ecx = c.esp + 0x8Cu;  // 0077BC31 lea ecx, [esp+0x8C]
    Push(c, 0x43C00000u);  // 0077BC38 push 0x43C00000
    Push(c, c.ecx);  // 0077BC3D push ecx
    W32(c.esp + 0x9Cu, c.eax);  // 0077BC3E mov [esp+0x9C], eax
    CallAt(c, R32(0x922428u), 0x0077BC4B);  // 0077BC45 call [0x00922428]
    c.esp = c.esp + 0x48u;  // 0077BC4B add esp, 0x48
    c.edx = c.esp + 0x20u;  // 0077BC4E lea edx, [esp+0x20]
    Push(c, c.edx);  // 0077BC52 push edx
    c.ecx = c.esp + 0x84u;  // 0077BC53 lea ecx, [esp+0x84]
    CallAt(c, 0x0011A0D0, 0x0077BC5F);  // 0077BC5A call 0x0011A0D0
    Push(c, c.eax);  // 0077BC5F push eax
    c.eax = c.esp + 0x1Cu;  // 0077BC60 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0077BC64 push eax
    W32(c.esp + 0x80u, 0x1u);  // 0077BC65 mov dword ptr [esp+0x80], 0x01
    CallAt(c, 0x0011D8B0, 0x0077BC75);  // 0077BC70 call 0x0011D8B0
    c.esp = c.esp + 0x8u;  // 0077BC75 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 0077BC78 lea ecx, [esp+0x20]
    W32(c.esp + 0x78u, c.edi);  // 0077BC7C mov [esp+0x78], edi
    CallAt(c, 0x0011D640, 0x0077BC85);  // 0077BC80 call 0x0011D640
    c.ecx = c.esp + 0x84u;  // 0077BC85 lea ecx, [esp+0x84]
    Push(c, c.ecx);  // 0077BC8C push ecx
    c.ecx = R32(0x922078u);  // 0077BC8D mov ecx, [0x00922078]
    c.ecx = c.ecx + 0x968u;  // 0077BC93 add ecx, 0x968
    CallAt(c, 0x0078E350, 0x0077BC9E);  // 0077BC99 call 0x0078E350
    c.esi = c.eax;  // 0077BC9E mov esi, eax
    c.edx = c.esp + 0x18u;  // 0077BCA0 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0077BCA4 push edx
    c.eax = c.esp + 0x20u;  // 0077BCA5 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0077BCA9 push eax
    c.ecx = c.esi;  // 0077BCAA mov ecx, esi
    CallAt(c, 0x0078B600, 0x0077BCB1);  // 0077BCAC call 0x0078B600
    c.eax = R32(c.esp + 0x1Cu);  // 0077BCB1 mov eax, [esp+0x1C]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0077BCB8 jnz 0x0077BCDD
        c.ecx = R32(c.esp + 0x18u);  // 0077BCBA mov ecx, [esp+0x18]
        c.edx = c.esp + 0x30u;  // 0077BCBE lea edx, [esp+0x30]
        Push(c, c.edx);  // 0077BCC2 push edx
        c.eax = c.esp + 0x3Cu;  // 0077BCC3 lea eax, [esp+0x3C]
        W32(c.esp + 0x34u, c.ecx);  // 0077BCC7 mov [esp+0x34], ecx
        Push(c, c.eax);  // 0077BCCB push eax
        c.ecx = c.esi;  // 0077BCCC mov ecx, esi
        W32(c.esp + 0x3Cu, c.ebx);  // 0077BCCE mov [esp+0x3C], ebx
        CallAt(c, 0x0078CBA0, 0x0077BCD7);  // 0077BCD2 call 0x0078CBA0
        c.eax = R32(c.eax);  // 0077BCD7 mov eax, [eax]
        W32(c.esp + 0x1Cu, c.eax);  // 0077BCD9 mov [esp+0x1C], eax
    }
    c.edi = R32(c.eax + 0xCu);  // 0077BCDD mov edi, [eax+0x0C]
    if (c.edi == c.ebx) goto loc_0077BD24;  // 0077BCE2 jz 0x0077BD24
    c.eax = R32(0x922078u);  // 0077BCE4 mov eax, [0x00922078]
    if (c.eax != c.ebx) {  // 0077BCEB jz 0x0077BCF2
        c.eax = c.eax + 0x4u;  // 0077BCED add eax, 0x04
        goto loc_0077BCF4;  // 0077BCF0 jmp 0x0077BCF4
    }
    c.eax = 0u;  // 0077BCF2 xor eax, eax
loc_0077BCF4:
    c.esi = R32(c.eax);  // 0077BCF4 mov esi, [eax]
    Push(c, 0xCu);  // 0077BCF6 push 0x0C
    CallAt(c, R32(0x922928u), 0x0077BCFE);  // 0077BCF8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0077BCFE add esp, 0x04
    if (c.eax != c.ebx) {  // 0077BD03 jz 0x0077BD13
        W32(c.eax, 0x7F5BA0u);  // 0077BD05 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 0077BD0B mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0077BD0E mov [eax+0x08], esi
        goto loc_0077BD15;  // 0077BD11 jmp 0x0077BD15
    }
    c.eax = 0u;  // 0077BD13 xor eax, eax
loc_0077BD15:
    Push(c, c.ebx);  // 0077BD15 push ebx
    Push(c, c.eax);  // 0077BD16 push eax
    Push(c, c.esi);  // 0077BD17 push esi
    Push(c, c.ebx);  // 0077BD18 push ebx
    Push(c, c.ebx);  // 0077BD19 push ebx
    Push(c, c.ebx);  // 0077BD1A push ebx
    CallAt(c, R32(0x92216Cu), 0x0077BD21);  // 0077BD1B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0077BD21 add esp, 0x18
loc_0077BD24:
    c.ecx = c.esp + 0x24u;  // 0077BD24 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0077BD28 push ecx
    c.ecx = c.esp + 0x84u;  // 0077BD29 lea ecx, [esp+0x84]
    CallAt(c, 0x00119E50, 0x0077BD35);  // 0077BD30 call 0x00119E50
    ua = R32(c.eax); ub = c.ebx;
    c.ecx = c.esp + 0x24u;  // 0077BD37 lea ecx, [esp+0x24]
    W8(c.esp + 0x13u, uint8_t((ua != ub) ? 1u : 0u));  // 0077BD3B setnz byte ptr [esp+0x13]
    CallAt(c, 0x0011D640, 0x0077BD45);  // 0077BD40 call 0x0011D640
    if (uint32_t(R8(c.esp + 0x13u)) != (c.ebx & 0xFF)) {  // 0077BD49 jz 0x0077BD7A
        Push(c, c.ecx);  // 0077BD4B push ecx
        c.edx = c.esp;  // 0077BD4C mov edx, esp
        W32(c.esp + 0x2Cu, c.esp);  // 0077BD4E mov [esp+0x2C], esp
        Push(c, c.edx);  // 0077BD52 push edx
        c.ecx = c.esp + 0x88u;  // 0077BD53 lea ecx, [esp+0x88]
        CallAt(c, 0x00119E50, 0x0077BD5F);  // 0077BD5A call 0x00119E50
        c.eax = c.esp + 0x30u;  // 0077BD5F lea eax, [esp+0x30]
        Push(c, c.eax);  // 0077BD63 push eax
        CallAt(c, 0x00764E40, 0x0077BD69);  // 0077BD64 call 0x00764E40
        c.esi = R32(c.eax);  // 0077BD69 mov esi, [eax]
        c.esp = c.esp + 0x8u;  // 0077BD6B add esp, 0x08
        W32(c.esp + 0x80u, c.esi);  // 0077BD6E mov [esp+0x80], esi
        goto loc_0077BB72;  // 0077BD75 jmp 0x0077BB72
    }
    c.ecx = R32(c.esp + 0x70u);  // 0077BD7A mov ecx, [esp+0x70]
    c.edi = Pop(c);  // 0077BD7E pop edi
    c.esi = Pop(c);  // 0077BD7F pop esi
    c.ebp = Pop(c);  // 0077BD80 pop ebp
    W32(c.fs_base, c.ecx);  // 0077BD81 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0077BD88 pop ebx
    c.esp = c.esp + 0x6Cu;  // 0077BD89 add esp, 0x6C
    return Ret(c);  // 0077BD8C ret
}

// BroLvl_buchholz_GetNodeByTargetname_SetSightFlagsAndFloat18_ev2_clear_barn2_node_delaney (0077DFF0): calls BroLvl_buchholz_GetNodeByTargetname ("ev2_clear_barn2_node_delaney"), BroLvl_buchholz_SetSightFlagsAndFloat18, BroLvl_buchholz_GetNodeByTargetname ("ev2_clear_barn2_node_bloomfield"), Scr_WaitTill, BroLvl_buchholz_GetNodeByTargetname ("ev2_clear_barn2_node_delaney"), BroLvl_buchholz_SetSightFlagsAndFloat18, BroLvl_buchholz_GetNodeByTargetname ("ev2_clear_barn2_node_bloomfield"), BroLvl_buchholz_SetSightFlagsAndFloat18, Scr_WaitTill, BroLvl_buchholz_GetEntArrayFirst ("ev2_objective_d"), the script interface's ScrEnt_GetOrigin, BroLvl_buchholz_ReplaceObjective, BroLvl_buchholz_HashMapAssignString, the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hash 0x80FD56D5)
void BroLvl_buchholz_GetNodeByTargetname_SetSightFlagsAndFloat18_ev2_clear_barn2_node_delaney(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(0x922078u);  // 0077DFF0 mov ecx, [0x00922078]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x911u)));  // 0077DFF6 mov al, byte ptr [ecx+0x911]
    c.esp = c.esp - 0x14u;  // 0077DFFC sub esp, 0x14
    ua = (c.eax & 0xFF);
    Push(c, c.esi);  // 0077E001 push esi
    if (ua != 0) goto loc_0077E144;  // 0077E002 jnz 0x0077E144
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x90Cu)));  // 0077E008 mov al, byte ptr [ecx+0x90C]
    if ((c.eax & 0xFF) != 0) {  // 0077E010 jz 0x0077E086
        Push(c, c.ecx);  // 0077E012 push ecx
        c.ecx = c.esp;  // 0077E013 mov ecx, esp
        W32(c.esp + 0x8u, c.esp);  // 0077E015 mov [esp+0x08], esp
        Push(c, 0x821644u);  // 0077E019 push 0x821644
        CallAt(c, 0x0011EB50, 0x0077E023);  // 0077E01E call 0x0011EB50
        c.eax = c.esp + 0x8u;  // 0077E023 lea eax, [esp+0x08]
        Push(c, c.eax);  // 0077E027 push eax
        CallAt(c, 0x00764EB0, 0x0077E02D);  // 0077E028 call 0x00764EB0
        c.ecx = R32(c.eax);  // 0077E02D mov ecx, [eax]
        c.edx = R32(0x922078u);  // 0077E02F mov edx, [0x00922078]
        c.esp = c.esp + 0x8u;  // 0077E035 add esp, 0x08
        Push(c, c.ecx);  // 0077E038 push ecx
        Push(c, c.ecx);  // 0077E039 push ecx
        c.ecx = R32(c.edx + 0x870u);  // 0077E03A mov ecx, [edx+0x870]
        c.eax = c.esp;  // 0077E040 mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 0077E042 mov [esp+0x10], esp
        W32(c.eax, c.ecx);  // 0077E046 mov [eax], ecx
        CallAt(c, 0x00766BA0, 0x0077E04D);  // 0077E048 call 0x00766BA0
        c.esp = c.esp + 0x4u;  // 0077E04D add esp, 0x04
        c.ecx = c.esp;  // 0077E050 mov ecx, esp
        W32(c.esp + 0xCu, c.esp);  // 0077E052 mov [esp+0x0C], esp
        Push(c, 0x821624u);  // 0077E056 push 0x821624
        CallAt(c, 0x0011EB50, 0x0077E060);  // 0077E05B call 0x0011EB50
        c.edx = c.esp + 0xCu;  // 0077E060 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 0077E064 push edx
        CallAt(c, 0x00764EB0, 0x0077E06A);  // 0077E065 call 0x00764EB0
        c.eax = R32(c.eax);  // 0077E06A mov eax, [eax]
        c.esp = c.esp + 0x8u;  // 0077E06C add esp, 0x08
        Push(c, c.eax);  // 0077E06F push eax
        Push(c, c.ecx);  // 0077E070 push ecx
        c.ecx = R32(0x922078u);  // 0077E071 mov ecx, [0x00922078]
        c.edx = R32(c.ecx + 0x874u);  // 0077E077 mov edx, [ecx+0x874]
        c.eax = c.esp;  // 0077E07D mov eax, esp
        W32(c.eax, c.edx);  // 0077E07F mov [eax], edx
        goto loc_0077E10E;  // 0077E081 jmp 0x0077E10E
    }
    c.eax = 0x9BB5A808u;  // 0077E086 mov eax, 0x9BB5A808
    Push(c, c.eax);  // 0077E08B push eax
    Push(c, c.ecx);  // 0077E08C push ecx
    c.ecx = R32(c.ecx + 0x4u);  // 0077E08D mov ecx, [ecx+0x04]
    c.eax = c.esp;  // 0077E090 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0077E092 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0077E096 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0077E09D);  // 0077E098 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 0077E09D add esp, 0x04
    c.ecx = c.esp;  // 0077E0A0 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0077E0A2 mov [esp+0x0C], esp
    Push(c, 0x821644u);  // 0077E0A6 push 0x821644
    CallAt(c, 0x0011EB50, 0x0077E0B0);  // 0077E0AB call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 0077E0B0 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0077E0B4 push edx
    CallAt(c, 0x00764EB0, 0x0077E0BA);  // 0077E0B5 call 0x00764EB0
    c.eax = R32(c.eax);  // 0077E0BA mov eax, [eax]
    c.esp = c.esp + 0x8u;  // 0077E0BC add esp, 0x08
    Push(c, c.eax);  // 0077E0BF push eax
    Push(c, c.ecx);  // 0077E0C0 push ecx
    c.ecx = R32(0x922078u);  // 0077E0C1 mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x870u);  // 0077E0C7 mov edx, [ecx+0x870]
    c.eax = c.esp;  // 0077E0CD mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0077E0CF mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0077E0D3 mov [eax], edx
    CallAt(c, 0x00766BA0, 0x0077E0DA);  // 0077E0D5 call 0x00766BA0
    c.esp = c.esp + 0x4u;  // 0077E0DA add esp, 0x04
    c.ecx = c.esp;  // 0077E0DD mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0077E0DF mov [esp+0x0C], esp
    Push(c, 0x821624u);  // 0077E0E3 push 0x821624
    CallAt(c, 0x0011EB50, 0x0077E0ED);  // 0077E0E8 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 0077E0ED lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0077E0F1 push eax
    CallAt(c, 0x00764EB0, 0x0077E0F7);  // 0077E0F2 call 0x00764EB0
    c.ecx = R32(c.eax);  // 0077E0F7 mov ecx, [eax]
    c.edx = R32(0x922078u);  // 0077E0F9 mov edx, [0x00922078]
    c.esp = c.esp + 0x8u;  // 0077E0FF add esp, 0x08
    Push(c, c.ecx);  // 0077E102 push ecx
    Push(c, c.ecx);  // 0077E103 push ecx
    c.ecx = R32(c.edx + 0x874u);  // 0077E104 mov ecx, [edx+0x874]
    c.eax = c.esp;  // 0077E10A mov eax, esp
    W32(c.eax, c.ecx);  // 0077E10C mov [eax], ecx
loc_0077E10E:
    W32(c.esp + 0xCu, c.esp);  // 0077E10E mov [esp+0x0C], esp
    CallAt(c, 0x00766BA0, 0x0077E117);  // 0077E112 call 0x00766BA0
    c.ecx = R32(0x922078u);  // 0077E117 mov ecx, [0x00922078]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x911u)));  // 0077E11D mov al, byte ptr [ecx+0x911]
    c.esp = c.esp + 0x8u;  // 0077E123 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0077E144;  // 0077E128 jnz 0x0077E144
    c.edx = R32(c.ecx + 0x4u);  // 0077E12A mov edx, [ecx+0x04]
    c.eax = 0xF3860EC9u;  // 0077E12D mov eax, 0xF3860EC9
    Push(c, c.eax);  // 0077E132 push eax
    Push(c, c.ecx);  // 0077E133 push ecx
    c.eax = c.esp;  // 0077E134 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0077E136 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 0077E13A mov [eax], edx
    CallAt(c, 0x0011E570, 0x0077E141);  // 0077E13C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0077E141 add esp, 0x08
loc_0077E144:
    Push(c, c.ecx);  // 0077E144 push ecx
    c.ecx = c.esp;  // 0077E145 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0077E147 mov [esp+0x0C], esp
    Push(c, 0x821614u);  // 0077E14B push 0x821614
    CallAt(c, 0x0011EB50, 0x0077E155);  // 0077E150 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 0077E155 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0077E159 push eax
    CallAt(c, 0x00764E40, 0x0077E15F);  // 0077E15A call 0x00764E40
    c.ecx = R32(c.eax);  // 0077E15F mov ecx, [eax]
    Push(c, c.ecx);  // 0077E161 push ecx
    c.edx = c.esp + 0x18u;  // 0077E162 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0077E166 push edx
    CallAt(c, R32(0x922B20u), 0x0077E16D);  // 0077E167 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0077E16D mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0077E16F mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0077E172 mov eax, [eax+0x08]
    c.esp = c.esp + 0xCu;  // 0077E175 add esp, 0x0C
    c.esi = c.esp;  // 0077E178 mov esi, esp
    W8(c.esi, uint8_t(0x1u));  // 0077E17A mov byte ptr [esi], 0x01
    c.esp = c.esp - 0xCu;  // 0077E17D sub esp, 0x0C
    c.esi = c.esp;  // 0077E180 mov esi, esp
    W32(c.esi, c.ecx);  // 0077E182 mov [esi], ecx
    W32(c.esi + 0x4u, c.edx);  // 0077E184 mov [esi+0x04], edx
    W32(c.esi + 0x8u, c.eax);  // 0077E187 mov [esi+0x08], eax
    CallAt(c, 0x007749F0, 0x0077E18F);  // 0077E18A call 0x007749F0
    c.eax = 0xE3C75D90u;  // 0077E18F mov eax, 0xE3C75D90
    c.ecx = 0x1C593687u;  // 0077E194 mov ecx, 0x1C593687
    Push(c, c.eax);  // 0077E199 push eax
    Push(c, c.ecx);  // 0077E19A push ecx
    CallAt(c, 0x0077CB10, 0x0077E1A0);  // 0077E19B call 0x0077CB10
    c.eax = R32(0x922078u);  // 0077E1A0 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x918u);  // 0077E1A5 mov ecx, [eax+0x918]
    Push(c, 0x80FD56D5u);  // 0077E1AB push 0x80FD56D5
    Push(c, c.ecx);  // 0077E1B0 push ecx
    CallAt(c, R32(0x9221A4u), 0x0077E1B7);  // 0077E1B1 call [0x009221A4]
    c.eax = R32(0x922078u);  // 0077E1B7 mov eax, [0x00922078]
    c.esp = c.esp + 0x20u;  // 0077E1BC add esp, 0x20
    if (c.eax != 0) {  // 0077E1C1 jz 0x0077E1C8
        c.eax = c.eax + 0x4u;  // 0077E1C3 add eax, 0x04
        goto loc_0077E1CA;  // 0077E1C6 jmp 0x0077E1CA
    }
    c.eax = 0u;  // 0077E1C8 xor eax, eax
loc_0077E1CA:
    c.esi = R32(c.eax);  // 0077E1CA mov esi, [eax]
    Push(c, 0xCu);  // 0077E1CC push 0x0C
    CallAt(c, R32(0x922928u), 0x0077E1D4);  // 0077E1CE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0077E1D4 add esp, 0x04
    if (c.eax != 0) {  // 0077E1D9 jz 0x0077E1ED
        W32(c.eax, 0x7F5BA0u);  // 0077E1DB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x774880u);  // 0077E1E1 mov dword ptr [eax+0x04], 0x774880
        W32(c.eax + 0x8u, c.esi);  // 0077E1E8 mov [eax+0x08], esi
        goto loc_0077E1EF;  // 0077E1EB jmp 0x0077E1EF
    }
    c.eax = 0u;  // 0077E1ED xor eax, eax
loc_0077E1EF:
    Push(c, 0x0u);  // 0077E1EF push 0x00
    Push(c, c.eax);  // 0077E1F1 push eax
    Push(c, c.esi);  // 0077E1F2 push esi
    Push(c, 0x0u);  // 0077E1F3 push 0x00
    Push(c, 0x0u);  // 0077E1F5 push 0x00
    Push(c, 0x0u);  // 0077E1F7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0077E1FF);  // 0077E1F9 call [0x0092216C]
    c.eax = R32(c.esp + 0x34u);  // 0077E1FF mov eax, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 0077E203 add esp, 0x18
    W32(c.eax, 0x0u);  // 0077E206 mov dword ptr [eax], 0x00
    c.esi = Pop(c);  // 0077E20C pop esi
    c.esp = c.esp + 0x14u;  // 0077E20D add esp, 0x14
    return Ret(c);  // 0077E210 ret
}

// Bro_buchholz_event9__SpawnPathFollowers (0077F430): calls Scr_HashName ("buchholz_event9::SpawnPathFollowers"), the script interface's GScr_GetEntVar, ScrCall_ScrEnt_GetScriptNoteworthy (2 times), BroLvl_buchholz_SpawnPathFollowers, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThreadWait, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThreadWait, Scr_Free, the script interface's GScr_Delete; in an SEH frame, its script strings released
void Bro_buchholz_event9__SpawnPathFollowers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0077F430 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0077F436 push 0xFFFFFFFF
    Push(c, 0x368F46u);  // 0077F438 push 0x368F46
    Push(c, c.eax);  // 0077F43D push eax
    W32(c.fs_base, c.esp);  // 0077F43E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0077F445 sub esp, 0x10
    Push(c, c.ebx);  // 0077F448 push ebx
    Push(c, c.ebp);  // 0077F449 push ebp
    Push(c, c.esi);  // 0077F44A push esi
    Push(c, c.edi);  // 0077F44B push edi
    c.eax = c.esp + 0x10u;  // 0077F44C lea eax, [esp+0x10]
    Push(c, 0x8217C8u);  // 0077F450 push 0x8217C8
    Push(c, c.eax);  // 0077F455 push eax
    CallAt(c, 0x0011D890, 0x0077F45B);  // 0077F456 call 0x0011D890
    c.eax = R32(c.eax);  // 0077F45B mov eax, [eax]
    c.ecx = R32(c.esp + 0x38u);  // 0077F45D mov ecx, [esp+0x38]
    Push(c, c.eax);  // 0077F461 push eax
    Push(c, 0xE2A210CFu);  // 0077F462 push 0xE2A210CF
    Push(c, c.ecx);  // 0077F467 push ecx
    CallAt(c, R32(0x9221C0u), 0x0077F46E);  // 0077F468 call [0x009221C0]
    c.esp = c.esp + 0x14u;  // 0077F46E add esp, 0x14
    c.edx = c.esp + 0x10u;  // 0077F471 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0077F475 push edx
    c.ecx = c.esp + 0x34u;  // 0077F476 lea ecx, [esp+0x34]
    CallAt(c, 0x0011A0D0, 0x0077F47F);  // 0077F47A call 0x0011A0D0
    c.ecx = R32(c.eax);  // 0077F47F mov ecx, [eax]
    c.edi = 0u;  // 0077F481 xor edi, edi
    ua = c.ecx; ub = c.edi;
    c.ecx = c.esp + 0x10u;  // 0077F485 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0077F489 setnz bl
    CallAt(c, 0x0011D640, 0x0077F491);  // 0077F48C call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0077F628;  // 0077F493 jz 0x0077F628
    LoadSS(c, 0, R32(0x83EB68u));  // 0077F499 movss xmm0, dword ptr [0x0083EB68]
    Push(c, c.ecx);  // 0077F4A1 push ecx
    c.eax = c.esp;  // 0077F4A2 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0077F4A4 mov [esp+0x14], esp
    Push(c, c.ecx);  // 0077F4A8 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 0077F4A9 movss [eax], xmm0
    c.eax = c.esp;  // 0077F4AD mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0077F4AF mov [esp+0x18], esp
    Push(c, c.ecx);  // 0077F4B3 push ecx
    W32(c.eax, 0x28u);  // 0077F4B4 mov dword ptr [eax], 0x28
    c.eax = c.esp;  // 0077F4BA mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0077F4BC mov [esp+0x1C], esp
    Push(c, c.eax);  // 0077F4C0 push eax
    c.ecx = c.esp + 0x40u;  // 0077F4C1 lea ecx, [esp+0x40]
    CallAt(c, 0x0011A0D0, 0x0077F4CA);  // 0077F4C5 call 0x0011A0D0
    c.ecx = c.esp + 0x20u;  // 0077F4CA lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0077F4CE push ecx
    CallAt(c, 0x0077E8F0, 0x0077F4D4);  // 0077F4CF call 0x0077E8F0
    c.esp = c.esp + 0x10u;  // 0077F4D4 add esp, 0x10
    c.ecx = R32(c.esp + 0x1Cu);  // 0077F4D7 mov ecx, [esp+0x1C]
    c.eax = 0u;  // 0077F4DB xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 0077F4DF setnle al
    W32(c.esp + 0x28u, c.edi);  // 0077F4E2 mov [esp+0x28], edi
    if (c.eax == c.edi) goto loc_0077F60F;  // 0077F4E8 jz 0x0077F60F
    c.esi = 0x1u;  // 0077F4EE mov esi, 0x01
loc_0077F4F3:
    c.ebp = c.esi - 0x1u;  // 0077F4F3 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 0077F4F8 jnb 0x0077F503
        c.edx = R32(c.esp + 0x14u);  // 0077F4FA mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 0077F4FE lea eax, [edi+edx*1]
        goto loc_0077F51C;  // 0077F501 jmp 0x0077F51C
    }
    c.eax = c.esi + 0x3u;  // 0077F503 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0077F506 push eax
    Push(c, c.esi);  // 0077F507 push esi
    c.ecx = c.esp + 0x1Cu;  // 0077F508 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0077F511);  // 0077F50C call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 0077F511 mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 0077F515 lea eax, [edi+ecx*1]
    c.ecx = R32(c.esp + 0x1Cu);  // 0077F518 mov ecx, [esp+0x1C]
loc_0077F51C:
    ua = c.ebp; ub = c.ecx;
    c.ebx = R32(c.eax);  // 0077F51E mov ebx, [eax]
    if (ua >= ub) {  // 0077F520 jb 0x0077F536
        c.edx = c.esi + 0x3u;  // 0077F522 lea edx, [esi+0x03]
        Push(c, c.edx);  // 0077F525 push edx
        Push(c, c.esi);  // 0077F526 push esi
        c.ecx = c.esp + 0x1Cu;  // 0077F527 lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x0077F530);  // 0077F52B call 0x00015A90
        c.eax = R32(c.esp + 0x14u);  // 0077F530 mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 0077F534 add eax, edi
    }
    c.ebp = R32(c.eax);  // 0077F536 mov ebp, [eax]
    Push(c, 0xCu);  // 0077F538 push 0x0C
    CallAt(c, R32(0x922928u), 0x0077F540);  // 0077F53A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0077F540 add esp, 0x04
    if (c.eax != 0) {  // 0077F545 jz 0x0077F559
        W32(c.eax, 0x7F5BA0u);  // 0077F547 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x778710u);  // 0077F54D mov dword ptr [eax+0x04], 0x778710
        W32(c.eax + 0x8u, c.ebx);  // 0077F554 mov [eax+0x08], ebx
        goto loc_0077F55B;  // 0077F557 jmp 0x0077F55B
    }
    c.eax = 0u;  // 0077F559 xor eax, eax
loc_0077F55B:
    Push(c, c.eax);  // 0077F55B push eax
    Push(c, 0x32304Cu);  // 0077F55C push 0x32304C
    Push(c, c.ebp);  // 0077F561 push ebp
    Push(c, c.ebx);  // 0077F562 push ebx
    Push(c, 0x0u);  // 0077F563 push 0x00
    Push(c, 0x0u);  // 0077F565 push 0x00
    Push(c, 0x0u);  // 0077F567 push 0x00
    CallAt(c, R32(0x922170u), 0x0077F56F);  // 0077F569 call [0x00922170]
    c.eax = R32(c.esp + 0x38u);  // 0077F56F mov eax, [esp+0x38]
    c.ebp = c.esi - 0x1u;  // 0077F573 lea ebp, [esi-0x01]
    c.esp = c.esp + 0x1Cu;  // 0077F576 add esp, 0x1C
    if (c.ebp < c.eax) {  // 0077F57B jnb 0x0077F586
        c.ecx = R32(c.esp + 0x14u);  // 0077F57D mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 0077F581 lea eax, [edi+ecx*1]
        goto loc_0077F59A;  // 0077F584 jmp 0x0077F59A
    }
    c.edx = c.esi + 0x3u;  // 0077F586 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0077F589 push edx
    Push(c, c.esi);  // 0077F58A push esi
    c.ecx = c.esp + 0x1Cu;  // 0077F58B lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0077F594);  // 0077F58F call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 0077F594 mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 0077F598 add eax, edi
loc_0077F59A:
    ua = c.ebp; ub = R32(c.esp + 0x1Cu);
    c.ebx = R32(c.eax);  // 0077F59E mov ebx, [eax]
    if (ua >= ub) {  // 0077F5A0 jb 0x0077F5B7
        c.ecx = c.esi + 0x3u;  // 0077F5A2 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 0077F5A5 push ecx
        Push(c, c.esi);  // 0077F5A6 push esi
        c.ecx = c.esp + 0x1Cu;  // 0077F5A7 lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x0077F5B0);  // 0077F5AB call 0x00015A90
        c.edx = R32(c.esp + 0x14u);  // 0077F5B0 mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 0077F5B4 lea eax, [edi+edx*1]
    }
    c.ebp = R32(c.eax);  // 0077F5B7 mov ebp, [eax]
    Push(c, 0xCu);  // 0077F5B9 push 0x0C
    CallAt(c, R32(0x922928u), 0x0077F5C1);  // 0077F5BB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0077F5C1 add esp, 0x04
    if (c.eax != 0) {  // 0077F5C6 jz 0x0077F5DA
        W32(c.eax, 0x7F5BA0u);  // 0077F5C8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7613F0u);  // 0077F5CE mov dword ptr [eax+0x04], 0x7613F0
        W32(c.eax + 0x8u, c.ebx);  // 0077F5D5 mov [eax+0x08], ebx
        goto loc_0077F5DC;  // 0077F5D8 jmp 0x0077F5DC
    }
    c.eax = 0u;  // 0077F5DA xor eax, eax
loc_0077F5DC:
    Push(c, c.eax);  // 0077F5DC push eax
    Push(c, 0x591CBC64u);  // 0077F5DD push 0x591CBC64
    Push(c, c.ebp);  // 0077F5E2 push ebp
    Push(c, c.ebx);  // 0077F5E3 push ebx
    Push(c, 0x0u);  // 0077F5E4 push 0x00
    Push(c, 0x0u);  // 0077F5E6 push 0x00
    Push(c, 0x0u);  // 0077F5E8 push 0x00
    CallAt(c, R32(0x922170u), 0x0077F5F0);  // 0077F5EA call [0x00922170]
    c.ecx = R32(c.esp + 0x38u);  // 0077F5F0 mov ecx, [esp+0x38]
    c.esp = c.esp + 0x1Cu;  // 0077F5F4 add esp, 0x1C
    c.esi = c.esi + 1u;  // 0077F5F7 inc esi
    c.edx = 0u;  // 0077F5F8 xor edx, edx
    c.eax = c.esi - 0x1u;  // 0077F5FA lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 0077F5FD add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 0077F602 setl dl
    c.eax = c.edx;  // 0077F605 mov eax, edx
    if (c.eax != 0) goto loc_0077F4F3;  // 0077F609 jnz 0x0077F4F3
loc_0077F60F:
    c.eax = R32(c.esp + 0x14u);  // 0077F60F mov eax, [esp+0x14]
    ua = c.eax;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0077F615 mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua == 0) goto loc_0077F628;  // 0077F61D jz 0x0077F628
    Push(c, c.eax);  // 0077F61F push eax
    CallAt(c, 0x002F5E10, 0x0077F625);  // 0077F620 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0077F625 add esp, 0x04
loc_0077F628:
    c.eax = R32(c.esp + 0x30u);  // 0077F628 mov eax, [esp+0x30]
    Push(c, c.eax);  // 0077F62C push eax
    CallAt(c, R32(0x922540u), 0x0077F633);  // 0077F62D call [0x00922540]
    c.ecx = R32(c.esp + 0x24u);  // 0077F633 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 0077F637 add esp, 0x04
    c.edi = Pop(c);  // 0077F63A pop edi
    c.esi = Pop(c);  // 0077F63B pop esi
    c.ebp = Pop(c);  // 0077F63C pop ebp
    W32(c.fs_base, c.ecx);  // 0077F63D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0077F644 pop ebx
    c.esp = c.esp + 0x1Cu;  // 0077F645 add esp, 0x1C
    return Ret(c);  // 0077F648 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00767BB0) { decomp::BroLvl_buchholz_EndOn_Wait_targetname(ctx); }
DECOMP_FUNC(00769CD0) { decomp::BroLvl_buchholz_DynArray_Resize_StartThread_ent_vec_vec_f_TROINA(ctx); }
DECOMP_FUNC(0076AF00) { decomp::BroLvl_buchholz_EndOn_GetNodeByTargetname(ctx); }
DECOMP_FUNC(0076C2DD) { decomp::BroLvl_buchholz_DynArray_Resize_GetFloat_d4(ctx); }
DECOMP_FUNC(0076C58D) { decomp::BroLvl_buchholz_DynArray_Resize_IsAlive_nogravity(ctx); }
DECOMP_FUNC(0077BB20) { decomp::BroLvl_buchholz_EndOn_GetEntArrayFirst_barnes237(ctx); }
DECOMP_FUNC(0077DFF0) { decomp::BroLvl_buchholz_GetNodeByTargetname_SetSightFlagsAndFloat18_ev2_clear_barn2_node_delaney(ctx); }
DECOMP_FUNC(0077F430) { decomp::Bro_buchholz_event9__SpawnPathFollowers(ctx); }
