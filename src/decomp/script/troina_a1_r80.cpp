// script / TROINA mission section, agent 1 round 80: troina level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// BroLvl_troina_Wait_684E20 (00684E20): the texts flak_reload; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_Wait, ScrField_2E267BEB_IsDefined_TROINA, StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, ScriptString_FromText, ScriptString_Release; the script interface's 0x922188, 0x922214, 0x922238, 0x9228D4, 0x9225F0, 0x922BA0, 0x922B20, 0x9224C0, 0x922444, 0x922928, 0x92216C, 0x9221DC; an SEH frame
void BroLvl_troina_Wait_684E20(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00684E20 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00684E26 push 0xFFFFFFFF
    Push(c, 0x35AC51u);  // 00684E28 push 0x35AC51
    Push(c, c.eax);  // 00684E2D push eax
    W32(c.fs_base, c.esp);  // 00684E2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 00684E35 sub esp, 0x38
    Push(c, c.ebx);  // 00684E38 push ebx
    Push(c, c.esi);  // 00684E39 push esi
    Push(c, c.edi);  // 00684E3A push edi
    c.edi = R32(c.esp + 0x58u);  // 00684E3B mov edi, [esp+0x58]
    Push(c, 0x6730AE8u);  // 00684E3F push 0x6730AE8
    Push(c, c.edi);  // 00684E44 push edi
    CallAt(c, R32(0x922188u), 0x00684E4B);  // 00684E45 call [0x00922188]
    c.ebx = R32(c.esp + 0x64u);  // 00684E4B mov ebx, [esp+0x64]
    Push(c, c.ebx);  // 00684E4F push ebx
    CallAt(c, R32(0x922214u), 0x00684E56);  // 00684E50 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 00684E56 add esp, 0x0C
    if (c.eax != 0) {  // 00684E5B jz 0x00684E92
        Push(c, c.edi);  // 00684E5D push edi
        CallAt(c, 0x0011DB20, 0x00684E63);  // 00684E5E call 0x0011DB20
        c.esi = c.eax;  // 00684E63 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00684E65 add esp, 0x04
        if (c.esi == 0) {  // 00684E6A jnz 0x00684E71
            c.esi = 0x922E94u;  // 00684E6C mov esi, 0x922E94
        }
        Push(c, 0x2E267BEBu);  // 00684E71 push 0x2E267BEB
        c.ecx = c.esi;  // 00684E76 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00684E7D);  // 00684E78 call 0x0011DB70
        if (c.eax == 0) {  // 00684E7F jnz 0x00684E8E
            Push(c, c.eax);  // 00684E81 push eax
            Push(c, 0x2E267BEBu);  // 00684E82 push 0x2E267BEB
            c.ecx = c.esi;  // 00684E87 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00684E8E);  // 00684E89 call 0x0011EA10
        }
        W32(c.eax, c.ebx);  // 00684E8E mov [eax], ebx
        goto loc_00684EB1;  // 00684E90 jmp 0x00684EB1
    }
    Push(c, 0x40000000u);  // 00684E92 push 0x40000000
    Push(c, 0x3F000000u);  // 00684E97 push 0x3F000000
    CallAt(c, R32(0x922238u), 0x00684EA2);  // 00684E9C call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 00684EA2 fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 00684EA6 add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x00684EAE);  // 00684EA9 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00684EAE add esp, 0x04
loc_00684EB1:
    Push(c, c.ecx);  // 00684EB1 push ecx
    c.eax = c.esp;  // 00684EB2 mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 00684EB4 mov [esp+0x5C], esp
    c.esi = c.esp + 0x5Cu;  // 00684EB8 lea esi, [esp+0x5C]
    W32(c.eax, c.edi);  // 00684EBC mov [eax], edi
    CallAt(c, 0x00669F50, 0x00684EC3);  // 00684EBE call 0x00669F50
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00684EC3 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00684EC5 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_00685087;  // 00684ECA jz 0x00685087
    Push(c, c.edi);  // 00684ED0 push edi
    CallAt(c, R32(0x9228D4u), 0x00684ED7);  // 00684ED1 call [0x009228D4]
    c.ecx = R32(0x921F4Cu);  // 00684ED7 mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 00684EDD add esp, 0x04
    c.eax = c.esp + 0x58u;  // 00684EE0 lea eax, [esp+0x58]
    c.esi = 0x5E2412D7u;  // 00684EE4 mov esi, 0x5E2412D7
    Push(c, c.eax);  // 00684EE9 push eax
    c.ecx = c.ecx + 0x238u;  // 00684EEA add ecx, 0x238
    W32(c.esp + 0x5Cu, c.esi);  // 00684EF0 mov [esp+0x5C], esi
    CallAt(c, 0x00461120, 0x00684EF9);  // 00684EF4 call 0x00461120
    Push(c, c.eax);  // 00684EF9 push eax
    Push(c, c.edi);  // 00684EFA push edi
    CallAt(c, R32(0x9225F0u), 0x00684F01);  // 00684EFB call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 00684F01 add esp, 0x08
    c.ecx = c.esp + 0x58u;  // 00684F04 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 00684F08 push ecx
    c.ecx = R32(0x921F4Cu);  // 00684F09 mov ecx, [0x00921F4C]
    c.edx = c.esp + 0x14u;  // 00684F0F lea edx, [esp+0x14]
    c.ebx = 0x32AA25u;  // 00684F13 mov ebx, 0x32AA25
    Push(c, c.edx);  // 00684F18 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00684F19 add ecx, 0x19C
    W32(c.esp + 0x60u, c.ebx);  // 00684F1F mov [esp+0x60], ebx
    W32(c.esp + 0x18u, c.esi);  // 00684F23 mov [esp+0x18], esi
    CallAt(c, 0x004641E0, 0x00684F2C);  // 00684F27 call 0x004641E0
    c.ecx = c.eax;  // 00684F2C mov ecx, eax
    CallAt(c, 0x00461030, 0x00684F33);  // 00684F2E call 0x00461030
    c.esi = R32(c.eax);  // 00684F33 mov esi, [eax]
    c.eax = c.esp + 0x2Cu;  // 00684F35 lea eax, [esp+0x2C]
    Push(c, c.edi);  // 00684F39 push edi
    Push(c, c.eax);  // 00684F3A push eax
    CallAt(c, R32(0x922BA0u), 0x00684F41);  // 00684F3B call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00684F41 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 00684F43 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00684F47 mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 00684F4A mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 00684F4E mov eax, [eax+0x08]
    c.ecx = c.esp + 0x40u;  // 00684F51 lea ecx, [esp+0x40]
    Push(c, c.edi);  // 00684F55 push edi
    Push(c, c.ecx);  // 00684F56 push ecx
    W32(c.esp + 0x2Cu, c.eax);  // 00684F57 mov [esp+0x2C], eax
    CallAt(c, R32(0x922B20u), 0x00684F61);  // 00684F5B call [0x00922B20]
    c.edx = R32(c.eax);  // 00684F61 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 00684F63 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 00684F67 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 00684F6A mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 00684F6E mov edx, [eax+0x08]
    Push(c, c.esi);  // 00684F71 push esi
    c.eax = c.esp + 0x28u;  // 00684F72 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00684F76 push eax
    c.ecx = c.esp + 0x38u;  // 00684F77 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00684F7B push ecx
    Push(c, 0x54E3B2B6u);  // 00684F7C push 0x54E3B2B6
    Push(c, c.edi);  // 00684F81 push edi
    W32(c.esp + 0x4Cu, c.edx);  // 00684F82 mov [esp+0x4C], edx
    CallAt(c, R32(0x9224C0u), 0x00684F8C);  // 00684F86 call [0x009224C0]
    Push(c, 0x3EB33333u);  // 00684F8C push 0x3EB33333
    Push(c, 0x3E4CCCCDu);  // 00684F91 push 0x3E4CCCCD
    CallAt(c, R32(0x922238u), 0x00684F9C);  // 00684F96 call [0x00922238]
    c.edx = R32(0x921F4Cu);  // 00684F9C mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x7F8u);  // 00684FA2 mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 00684FA8 push eax
    c.ecx = c.esp + 0x68u;  // 00684FA9 lea ecx, [esp+0x68]
    FstpF(c, c.esp + 0x88u);  // 00684FAD fstp [esp+0x88]
    Push(c, c.ecx);  // 00684FB4 push ecx
    CallAt(c, R32(0x922B20u), 0x00684FBB);  // 00684FB5 call [0x00922B20]
    c.edx = R32(c.eax);  // 00684FBB mov edx, [eax]
    W32(c.esp + 0x54u, c.edx);  // 00684FBD mov [esp+0x54], edx
    c.ecx = R32(c.eax + 0x4u);  // 00684FC1 mov ecx, [eax+0x04]
    W32(c.esp + 0x58u, c.ecx);  // 00684FC4 mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x8u);  // 00684FC8 mov edx, [eax+0x08]
    c.ecx = R32(c.esp + 0x8Cu);  // 00684FCB mov ecx, [esp+0x8C]
    Push(c, 0x43FA0000u);  // 00684FD2 push 0x43FA0000
    c.eax = c.esp + 0x58u;  // 00684FD7 lea eax, [esp+0x58]
    Push(c, c.eax);  // 00684FDB push eax
    Push(c, 0x3FC00000u);  // 00684FDC push 0x3FC00000
    Push(c, c.ecx);  // 00684FE1 push ecx
    W32(c.esp + 0x6Cu, c.edx);  // 00684FE2 mov [esp+0x6C], edx
    CallAt(c, R32(0x922444u), 0x00684FEC);  // 00684FE6 call [0x00922444]
    c.esp = c.esp + 0x44u;  // 00684FEC add esp, 0x44
    Push(c, 0x10u);  // 00684FEF push 0x10
    CallAt(c, R32(0x922928u), 0x00684FF7);  // 00684FF1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00684FF7 add esp, 0x04
    if (c.eax != 0) {  // 00684FFC jz 0x00685013
        W32(c.eax, 0x7F4B00u);  // 00684FFE mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, 0x684470u);  // 00685004 mov dword ptr [eax+0x04], 0x684470
        W32(c.eax + 0x8u, c.edi);  // 0068500B mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebx);  // 0068500E mov [eax+0x0C], ebx
        goto loc_00685015;  // 00685011 jmp 0x00685015
    }
    c.eax = 0u;  // 00685013 xor eax, eax
loc_00685015:
    Push(c, 0x0u);  // 00685015 push 0x00
    Push(c, c.eax);  // 00685017 push eax
    Push(c, c.edi);  // 00685018 push edi
    Push(c, 0x0u);  // 00685019 push 0x00
    Push(c, 0x0u);  // 0068501B push 0x00
    Push(c, 0x0u);  // 0068501D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00685025);  // 0068501F call [0x0092216C]
    Push(c, 0x3F800000u);  // 00685025 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0068502F);  // 0068502A call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 0068502F add esp, 0x1C
    Push(c, 0x7FF3DCu);  // 00685032 push 0x7FF3DC
    c.ecx = c.esp + 0x10u;  // 00685037 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00685040);  // 0068503B call 0x0011EB50
    Push(c, 0x0u);  // 00685040 push 0x00
    Push(c, 0x0u);  // 00685042 push 0x00
    Push(c, 0x0u);  // 00685044 push 0x00
    c.edx = c.esp + 0x18u;  // 00685046 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0068504A push edx
    Push(c, c.edi);  // 0068504B push edi
    W32(c.esp + 0x60u, 0x0u);  // 0068504C mov dword ptr [esp+0x60], 0x00
    CallAt(c, R32(0x9221DCu), 0x0068505A);  // 00685054 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0068505A add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0068505D lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 00685061 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0068506E);  // 00685069 call 0x0011D640
    c.eax = R32(c.esp + 0x54u);  // 0068506E mov eax, [esp+0x54]
    W8(c.eax, uint8_t(0x1u));  // 00685072 mov byte ptr [eax], 0x01
    c.ecx = R32(c.esp + 0x44u);  // 00685075 mov ecx, [esp+0x44]
    W32(c.fs_base, c.ecx);  // 00685079 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 00685080 pop edi
    c.esi = Pop(c);  // 00685081 pop esi
    c.ebx = Pop(c);  // 00685082 pop ebx
    c.esp = c.esp + 0x44u;  // 00685083 add esp, 0x44
    return Ret(c);  // 00685086 ret
loc_00685087:
    c.eax = R32(c.esp + 0x54u);  // 00685087 mov eax, [esp+0x54]
    c.ecx = R32(c.esp + 0x44u);  // 0068508B mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 0068508F pop edi
    c.esi = Pop(c);  // 00685090 pop esi
    W8(c.eax, uint8_t(0x0u));  // 00685091 mov byte ptr [eax], 0x00
    W32(c.fs_base, c.ecx);  // 00685094 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0068509B pop ebx
    c.esp = c.esp + 0x44u;  // 0068509C add esp, 0x44
    return Ret(c);  // 0068509F ret
}

// BroLvl_troina_WaitFramesLoop_68514A (0068514A): a piece of FUN_00684e20 (+0x32A); the texts event6_flak88, script_origin, flak_targets; calls ScriptString_FromText, ScriptString_Release, Scr_WaitFrames, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, BroLvl_troina_FlakGunCrew, Scr_GetArgStrings, DynArray_Resize, BroLvl_troina_EndOn_EntFlagD4D42A1D, FUN_00684e20, Scr_Wait, BroLvl_troina_CoverDustFx; the script interface's 0x9221C4, 0x922214, 0x922B94, 0x9222F0, 0x922B24, 0x922928, 0x92216C, 0x922188, 0x922234, 0x922238; a loop; no return of its own (runs on or jumps on)
void BroLvl_troina_WaitFramesLoop_68514A(X86Context& c) {
    c.ebx = c.ebx;  // 0068514A lea ebx, [ebx]
loc_00685150:
    Push(c, 0x8154C4u);  // 00685150 push 0x8154C4
    c.ecx = c.esp + 0x18u;  // 00685155 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0068515E);  // 00685159 call 0x0011EB50
    Push(c, c.ebp);  // 0068515E push ebp
    Push(c, c.ebp);  // 0068515F push ebp
    Push(c, c.ebp);  // 00685160 push ebp
    c.eax = c.esp + 0x20u;  // 00685161 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00685165 push 0xD786B4C
    Push(c, c.eax);  // 0068516A push eax
    W32(c.esp + 0x50u, 0x1u);  // 0068516B mov dword ptr [esp+0x50], 0x01
    CallAt(c, R32(0x9221C4u), 0x00685179);  // 00685173 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00685179 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0068517C lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00685180 mov esi, eax
    W32(c.esp + 0x3Cu, c.ebx);  // 00685182 mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x0068518B);  // 00685186 call 0x0011D640
    Push(c, 0x1Eu);  // 0068518B push 0x1E
    CallAt(c, 0x0011E540, 0x00685192);  // 0068518D call 0x0011E540
    Push(c, c.esi);  // 00685192 push esi
    CallAt(c, R32(0x922214u), 0x00685199);  // 00685193 call [0x00922214]
    c.esp = c.esp + 0x8u;  // 00685199 add esp, 0x08
    if (c.eax == 0) goto loc_00685150;  // 0068519E jz 0x00685150
    c.ecx = R32(0x921F4Cu);  // 006851A0 mov ecx, [0x00921F4C]
    Push(c, 0x3E8u);  // 006851A6 push 0x3E8
    Push(c, c.esi);  // 006851AB push esi
    W32(c.ecx + 0x888u, c.esi);  // 006851AC mov [ecx+0x888], esi
    CallAt(c, R32(0x922B94u), 0x006851B8);  // 006851B2 call [0x00922B94]
    Push(c, c.esi);  // 006851B8 push esi
    CallAt(c, 0x0011DB20, 0x006851BE);  // 006851B9 call 0x0011DB20
    c.edi = c.eax;  // 006851BE mov edi, eax
    c.esp = c.esp + 0xCu;  // 006851C0 add esp, 0x0C
    if (c.edi == c.ebp) {  // 006851C5 jnz 0x006851CC
        c.edi = 0x922E94u;  // 006851C7 mov edi, 0x922E94
    }
    Push(c, 0xD4D42A1Du);  // 006851CC push 0xD4D42A1D
    c.ecx = c.edi;  // 006851D1 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x006851D8);  // 006851D3 call 0x0011DB70
    if (c.eax == c.ebp) {  // 006851DA jnz 0x006851F7
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 006851DC mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x14u, uint8_t((c.edx & 0xFF)));  // 006851E2 mov byte ptr [esp+0x14], dl
        c.eax = R32(c.esp + 0x14u);  // 006851E6 mov eax, [esp+0x14]
        Push(c, c.eax);  // 006851EA push eax
        Push(c, 0xD4D42A1Du);  // 006851EB push 0xD4D42A1D
        c.ecx = c.edi;  // 006851F0 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x006851F7);  // 006851F2 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 006851F7 mov byte ptr [eax], 0x00
    c.ecx = R32(0x922E88u);  // 006851FA mov ecx, [0x00922E88]
    Push(c, c.ecx);  // 00685200 push ecx
    Push(c, c.ecx);  // 00685201 push ecx
    c.eax = c.esp;  // 00685202 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00685204 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00685208 mov [eax], esi
    CallAt(c, 0x006841F0, 0x0068520F);  // 0068520A call 0x006841F0
    c.esp = c.esp + 0x8u;  // 0068520F add esp, 0x08
    Push(c, 0x83AB88u);  // 00685212 push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 00685217 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00685220);  // 0068521B call 0x0011EB50
    LoadSS(c, 0, R32(0x8154C0u));  // 00685220 movss xmm0, dword ptr [0x008154C0]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00685228 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x8154BCu));  // 0068522E movss xmm0, dword ptr [0x008154BC]
    Push(c, c.ebp);  // 00685236 push ebp
    c.edx = c.esp + 0x2Cu;  // 00685237 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0068523B push edx
    c.eax = c.esp + 0x1Cu;  // 0068523C lea eax, [esp+0x1C]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00685240 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7FA968u));  // 00685246 movss xmm0, dword ptr [0x007FA968]
    Push(c, c.eax);  // 0068524E push eax
    W32(c.esp + 0x48u, 0x2u);  // 0068524F mov dword ptr [esp+0x48], 0x02
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00685257 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x9222F0u), 0x00685263);  // 0068525D call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 00685263 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 00685266 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 0068526A mov edi, eax
    W32(c.esp + 0x3Cu, c.ebx);  // 0068526C mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x00685275);  // 00685270 call 0x0011D640
    LoadSS(c, 0, R32(0x8154C0u));  // 00685275 movss xmm0, dword ptr [0x008154C0]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0068527D movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x8154BCu));  // 00685283 movss xmm0, dword ptr [0x008154BC]
    c.edx = R32(c.esp + 0x28u);  // 0068528B mov edx, [esp+0x28]
    c.esp = c.esp - 0xCu;  // 0068528F sub esp, 0x0C
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00685292 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7FA968u));  // 00685298 movss xmm0, dword ptr [0x007FA968]
    c.eax = R32(c.esp + 0x38u);  // 006852A0 mov eax, [esp+0x38]
    c.ecx = c.esp;  // 006852A4 mov ecx, esp
    W32(c.ecx, c.edx);  // 006852A6 mov [ecx], edx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006852A8 movss [esp+0x3C], xmm0
    c.edx = R32(c.esp + 0x3Cu);  // 006852AE mov edx, [esp+0x3C]
    W32(c.ecx + 0x4u, c.eax);  // 006852B2 mov [ecx+0x04], eax
    Push(c, c.edi);  // 006852B5 push edi
    W32(c.ecx + 0x8u, c.edx);  // 006852B6 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x006852BF);  // 006852B9 call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 006852BF add esp, 0x10
    W32(c.esp + 0x1Cu, c.ebp);  // 006852C2 mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 006852C6 mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 006852CA mov [esp+0x24], ebp
    c.ebx = 0x3u;  // 006852CE mov ebx, 0x03
    Push(c, 0x8154ACu);  // 006852D3 push 0x8154AC
    c.ecx = c.esp + 0x18u;  // 006852D8 lea ecx, [esp+0x18]
    W32(c.esp + 0x40u, c.ebx);  // 006852DC mov [esp+0x40], ebx
    CallAt(c, 0x0011EB50, 0x006852E5);  // 006852E0 call 0x0011EB50
    Push(c, c.ebp);  // 006852E5 push ebp
    c.ecx = c.esp + 0x20u;  // 006852E6 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006852EA push ecx
    c.eax = 0x2D36ED4Eu;  // 006852EB mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006852F0 push eax
    c.edx = c.esp + 0x20u;  // 006852F1 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006852F5 push edx
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 006852F6 mov byte ptr [esp+0x4C], 0x04
    CallAt(c, 0x0011F5D0, 0x00685300);  // 006852FB call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00685300 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00685303 lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00685307 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x00685310);  // 0068530B call 0x0011D640
    Push(c, 0xCu);  // 00685310 push 0x0C
    CallAt(c, R32(0x922928u), 0x00685318);  // 00685312 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00685318 add esp, 0x04
    if (c.eax != c.ebp) {  // 0068531D jz 0x00685331
        W32(c.eax, 0x7F5BA0u);  // 0068531F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6787F0u);  // 00685325 mov dword ptr [eax+0x04], 0x6787F0
        W32(c.eax + 0x8u, c.esi);  // 0068532C mov [eax+0x08], esi
        goto loc_00685333;  // 0068532F jmp 0x00685333
    }
    c.eax = 0u;  // 00685331 xor eax, eax
loc_00685333:
    Push(c, c.ebp);  // 00685333 push ebp
    Push(c, c.eax);  // 00685334 push eax
    Push(c, c.esi);  // 00685335 push esi
    Push(c, c.ebp);  // 00685336 push ebp
    Push(c, c.ebp);  // 00685337 push ebp
    Push(c, c.ebp);  // 00685338 push ebp
    CallAt(c, R32(0x92216Cu), 0x0068533F);  // 00685339 call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 0068533F mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x888u);  // 00685344 mov eax, [eax+0x888]
    Push(c, 0x6730AE8u);  // 0068534A push 0x6730AE8
    Push(c, c.eax);  // 0068534F push eax
    CallAt(c, R32(0x922188u), 0x00685356);  // 00685350 call [0x00922188]
    c.esp = c.esp + 0x20u;  // 00685356 add esp, 0x20
    c.esp = c.esp;  // 00685359 lea esp, [esp]
loc_00685360:
    c.ecx = R32(c.esp + 0x24u);  // 00685360 mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 00685364 push ecx
    Push(c, c.ebp);  // 00685365 push ebp
    CallAt(c, R32(0x922234u), 0x0068536C);  // 00685366 call [0x00922234]
    c.edi = c.eax;  // 0068536C mov edi, eax
    c.eax = R32(c.esp + 0x2Cu);  // 0068536E mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 00685372 add esp, 0x08
    if (c.edi >= c.eax) {  // 00685377 jb 0x0068538A
        c.eax = c.edi + 0x4u;  // 00685379 lea eax, [edi+0x04]
        Push(c, c.eax);  // 0068537C push eax
        c.ecx = c.edi + 0x1u;  // 0068537D lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 00685380 push ecx
        c.ecx = c.esp + 0x24u;  // 00685381 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x0068538A);  // 00685385 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x1Cu);  // 0068538A mov edx, [esp+0x1C]
    Push(c, c.ecx);  // 0068538E push ecx
    c.eax = c.edx + c.edi * 4;  // 0068538F lea eax, [edx+edi*4]
    c.eax = R32(c.eax);  // 00685392 mov eax, [eax]
    c.ecx = c.esp;  // 00685394 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00685396 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 0068539A push ecx
    W32(c.ecx, c.eax);  // 0068539B mov [ecx], eax
    c.eax = c.esp;  // 0068539D mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0068539F mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 006853A3 mov [eax], esi
    CallAt(c, 0x0066DC40, 0x006853AA);  // 006853A5 call 0x0066DC40
    c.eax = R32(c.esp + 0x2Cu);  // 006853AA mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 006853AE add esp, 0x08
    if (c.eax <= c.ebp) {  // 006853B3 jnbe 0x006853C2
        Push(c, 0x4u);  // 006853B5 push 0x04
        Push(c, 0x1u);  // 006853B7 push 0x01
        c.ecx = c.esp + 0x24u;  // 006853B9 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x006853C2);  // 006853BD call 0x00015A90
    }
    Push(c, c.ecx);  // 006853C2 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 006853C3 mov ecx, [esp+0x20]
    c.edx = R32(c.ecx);  // 006853C7 mov edx, [ecx]
    c.eax = c.esp;  // 006853C9 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006853CB mov [esp+0x1C], esp
    Push(c, c.ecx);  // 006853CF push ecx
    W32(c.eax, c.edx);  // 006853D0 mov [eax], edx
    c.eax = c.esp;  // 006853D2 mov eax, esp
    W32(c.eax, c.esi);  // 006853D4 mov [eax], esi
    c.eax = c.esp + 0x1Bu;  // 006853D6 lea eax, [esp+0x1B]
    W32(c.esp + 0x20u, c.esp);  // 006853DA mov [esp+0x20], esp
    Push(c, c.eax);  // 006853DE push eax
    CallAt(c, 0x00684E20, 0x006853E4);  // 006853DF call 0x00684E20
    Push(c, 0x41000000u);  // 006853E4 push 0x41000000
    Push(c, 0x40800000u);  // 006853E9 push 0x40800000
    CallAt(c, R32(0x922238u), 0x006853F4);  // 006853EE call [0x00922238]
    FstpF(c, c.esp + 0x28u);  // 006853F4 fstp [esp+0x28]
    c.ecx = R32(c.esp + 0x28u);  // 006853F8 mov ecx, [esp+0x28]
    Push(c, c.ecx);  // 006853FC push ecx
    CallAt(c, 0x0011E4F0, 0x00685402);  // 006853FD call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 00685402 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 00685407 add esp, 0x18
    if (c.eax != c.ebp) {  // 0068540C jz 0x00685413
        c.eax = c.eax + 0x4u;  // 0068540E add eax, 0x04
        goto loc_00685415;  // 00685411 jmp 0x00685415
    }
    c.eax = 0u;  // 00685413 xor eax, eax
loc_00685415:
    c.edx = R32(c.eax);  // 00685415 mov edx, [eax]
    Push(c, c.ecx);  // 00685417 push ecx
    c.ecx = c.esp;  // 00685418 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0068541A mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 0068541E mov [ecx], edx
    CallAt(c, 0x00674710, 0x00685425);  // 00685420 call 0x00674710
    c.esp = c.esp + 0x4u;  // 00685425 add esp, 0x04
    goto loc_00685360;  // 00685428 jmp 0x00685360
}

// BroLvl_troina_BroScr_SetWheelSmokeFxCall_TROINA_2_RunOnLoop_683D20 (00683D20): a piece of BroScr_SetWheelSmokeFxCall_TUNISIA_2 (+0x2190); the texts end; calls ScrIface_Jump9E8, BroLvl_tunisia_GetHashMapKeyField, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScriptKeyTable_Find, KeyTable_Set, ScriptKeyTable_GetString, ScriptString_FromRep, BroLvl_oran_Scr_WaitTillOutputStr_ORAN_WaitTill_4B14F0, ScriptString_Equals, ScriptString_Release; the script interface's 0x922188, 0x922620, 0x92261C, 0x9224C0, 0x922D7C, 0x9221A4; a loop; an SEH frame (the same code as BroLvl_tunisia_BroScr_SetWheelSmokeFxCall_TUNISIA_2_RunOnLoop_4DBBD0, 0x004DBBD0, of TUNISIA)
void BroLvl_troina_BroScr_SetWheelSmokeFxCall_TROINA_2_RunOnLoop_683D20(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00683D20 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00683D26 push 0xFFFFFFFF
    Push(c, 0x35AC25u);  // 00683D28 push 0x35AC25
    Push(c, c.eax);  // 00683D2D push eax
    c.eax = R32(c.esp + 0x14u);  // 00683D2E mov eax, [esp+0x14]
    W32(c.fs_base, c.esp);  // 00683D32 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 00683D39 sub esp, 0x38
    Push(c, c.ebx);  // 00683D3C push ebx
    Push(c, c.esi);  // 00683D3D push esi
    Push(c, c.edi);  // 00683D3E push edi
    Push(c, 0xA79D83C5u);  // 00683D3F push 0xA79D83C5
    Push(c, c.eax);  // 00683D44 push eax
    CallAt(c, R32(0x922188u), 0x00683D4B);  // 00683D45 call [0x00922188]
    c.esi = R32(c.esp + 0x5Cu);  // 00683D4B mov esi, [esp+0x5C]
    Push(c, 0x6730AE8u);  // 00683D4F push 0x6730AE8
    Push(c, c.esi);  // 00683D54 push esi
    CallAt(c, R32(0x922188u), 0x00683D5B);  // 00683D55 call [0x00922188]
    Push(c, c.esi);  // 00683D5B push esi
    CallAt(c, 0x0011DB20, 0x00683D61);  // 00683D5C call 0x0011DB20
    c.esp = c.esp + 0x14u;  // 00683D61 add esp, 0x14
    if (c.eax == 0) {  // 00683D66 jnz 0x00683D6D
        c.eax = 0x922E94u;  // 00683D68 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 00683D6D push 0xCBA2ABE2
    c.ecx = c.eax;  // 00683D72 mov ecx, eax
    CallAt(c, 0x004E9B30, 0x00683D79);  // 00683D74 call 0x004E9B30
    c.ecx = c.esp + 0x5Cu;  // 00683D79 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 00683D7D push ecx
    c.edi = c.eax;  // 00683D7E mov edi, eax
    c.edx = c.esp + 0x58u;  // 00683D80 lea edx, [esp+0x58]
    Push(c, c.edx);  // 00683D84 push edx
    c.ecx = c.edi;  // 00683D85 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x00683D8C);  // 00683D87 call 0x0045E6D0
    c.eax = R32(c.edi + 0x8u);  // 00683D8C mov eax, [edi+0x08]
    c.ebx = R32(c.esp + 0x54u);  // 00683D8F mov ebx, [esp+0x54]
    if (c.ebx == c.eax) {  // 00683D95 jnz 0x00683DBA
        c.eax = R32(c.esp + 0x5Cu);  // 00683D97 mov eax, [esp+0x5C]
        c.ecx = c.esp + 0x10u;  // 00683D9B lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00683D9F push ecx
        c.edx = c.esp + 0x1Cu;  // 00683DA0 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 00683DA4 push edx
        c.ecx = c.edi;  // 00683DA5 mov ecx, edi
        W32(c.esp + 0x18u, c.eax);  // 00683DA7 mov [esp+0x18], eax
        W32(c.esp + 0x1Cu, 0x0u);  // 00683DAB mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x00683DB8);  // 00683DB3 call 0x004608A0
        c.ebx = R32(c.eax);  // 00683DB8 mov ebx, [eax]
    }
    Push(c, c.esi);  // 00683DBA push esi
    CallAt(c, 0x0011DB20, 0x00683DC0);  // 00683DBB call 0x0011DB20
    c.edi = c.eax;  // 00683DC0 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00683DC2 add esp, 0x04
    if (c.edi == 0) {  // 00683DC7 jnz 0x00683DCE
        c.edi = 0x922E94u;  // 00683DC9 mov edi, 0x922E94
    }
    Push(c, 0x9AF3E4C4u);  // 00683DCE push 0x9AF3E4C4
    c.ecx = c.edi;  // 00683DD3 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00683DDA);  // 00683DD5 call 0x0011DB70
    if (c.eax == 0) {  // 00683DDC jnz 0x00683DEB
        Push(c, c.eax);  // 00683DDE push eax
        Push(c, 0x9AF3E4C4u);  // 00683DDF push 0x9AF3E4C4
        c.ecx = c.edi;  // 00683DE4 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00683DEB);  // 00683DE6 call 0x0011EA10
    }
    c.ecx = R32(c.ebx + 0xCu);  // 00683DEB mov ecx, [ebx+0x0C]
    Push(c, c.esi);  // 00683DEE push esi
    W32(c.eax, c.ecx);  // 00683DEF mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x00683DF6);  // 00683DF1 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00683DF6 add esp, 0x04
    if (c.eax == 0) {  // 00683DFB jnz 0x00683E02
        c.eax = 0x922E94u;  // 00683DFD mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 00683E02 push 0x1B231515
    c.ecx = c.eax;  // 00683E07 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00683E0E);  // 00683E09 call 0x00458DA0
    LoadSS(c, 0, R32(0x922EB8u));  // 00683E0E movss xmm0, dword ptr [0x00922EB8]
    c.ebx = R32(c.esp + 0x58u);  // 00683E16 mov ebx, [esp+0x58]
    Push(c, c.eax);  // 00683E1A push eax
    c.edx = c.esp + 0x1Cu;  // 00683E1B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00683E1F push edx
    Push(c, c.ebx);  // 00683E20 push ebx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00683E21 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00683E27 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00683E2D movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922620u), 0x00683E39);  // 00683E33 call [0x00922620]
    c.eax = R32(c.esp + 0x24u);  // 00683E39 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x28u);  // 00683E3D mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x2Cu);  // 00683E41 mov edx, [esp+0x2C]
    Push(c, c.esi);  // 00683E45 push esi
    W32(c.esp + 0x3Cu, c.eax);  // 00683E46 mov [esp+0x3C], eax
    W32(c.esp + 0x40u, c.ecx);  // 00683E4A mov [esp+0x40], ecx
    W32(c.esp + 0x44u, c.edx);  // 00683E4E mov [esp+0x44], edx
    CallAt(c, 0x0011DB20, 0x00683E57);  // 00683E52 call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 00683E57 add esp, 0x10
    if (c.eax == 0) {  // 00683E5C jnz 0x00683E63
        c.eax = 0x922E94u;  // 00683E5E mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 00683E63 push 0x1B231515
    c.ecx = c.eax;  // 00683E68 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00683E6F);  // 00683E6A call 0x00458DA0
    LoadSS(c, 0, R32(0x922EB8u));  // 00683E6F movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 00683E77 push eax
    c.eax = c.esp + 0x1Cu;  // 00683E78 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00683E7C push eax
    Push(c, c.ebx);  // 00683E7D push ebx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00683E7E movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00683E84 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00683E8A movss [esp+0x2C], xmm0
    CallAt(c, R32(0x92261Cu), 0x00683E96);  // 00683E90 call [0x0092261C]
    c.ecx = R32(c.esp + 0x24u);  // 00683E96 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 00683E9A mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 00683E9E mov eax, [esp+0x2C]
    Push(c, c.esi);  // 00683EA2 push esi
    W32(c.esp + 0x48u, c.ecx);  // 00683EA3 mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 00683EA7 mov [esp+0x4C], edx
    W32(c.esp + 0x50u, c.eax);  // 00683EAB mov [esp+0x50], eax
    CallAt(c, 0x0011DB20, 0x00683EB4);  // 00683EAF call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 00683EB4 add esp, 0x10
    if (c.eax == 0) {  // 00683EB9 jnz 0x00683EC0
        c.eax = 0x922E94u;  // 00683EBB mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 00683EC0 push 0xCBA2ABE2
    c.ecx = c.eax;  // 00683EC5 mov ecx, eax
    CallAt(c, 0x004E9B30, 0x00683ECC);  // 00683EC7 call 0x004E9B30
    c.ecx = c.esp + 0x5Cu;  // 00683ECC lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 00683ED0 push ecx
    c.edi = c.eax;  // 00683ED1 mov edi, eax
    c.edx = c.esp + 0x5Cu;  // 00683ED3 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 00683ED7 push edx
    c.ecx = c.edi;  // 00683ED8 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x00683EDF);  // 00683EDA call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 00683EDF mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x58u);  // 00683EE2 mov eax, [esp+0x58]
    if (c.eax == c.ecx) {  // 00683EE8 jnz 0x00683F0D
        c.eax = R32(c.esp + 0x5Cu);  // 00683EEA mov eax, [esp+0x5C]
        c.ecx = c.esp + 0x10u;  // 00683EEE lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00683EF2 push ecx
        c.edx = c.esp + 0x28u;  // 00683EF3 lea edx, [esp+0x28]
        Push(c, c.edx);  // 00683EF7 push edx
        c.ecx = c.edi;  // 00683EF8 mov ecx, edi
        W32(c.esp + 0x18u, c.eax);  // 00683EFA mov [esp+0x18], eax
        W32(c.esp + 0x1Cu, 0x0u);  // 00683EFE mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x00683F0B);  // 00683F06 call 0x004608A0
        c.eax = R32(c.eax);  // 00683F0B mov eax, [eax]
    }
    c.eax = R32(c.eax + 0xCu);  // 00683F0D mov eax, [eax+0x0C]
    Push(c, c.eax);  // 00683F10 push eax
    c.eax = c.esp + 0x30u;  // 00683F11 lea eax, [esp+0x30]
    Push(c, c.eax);  // 00683F15 push eax
    c.ecx = c.esp + 0x40u;  // 00683F16 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00683F1A push ecx
    Push(c, 0x54E3B2B6u);  // 00683F1B push 0x54E3B2B6
    Push(c, c.esi);  // 00683F20 push esi
    CallAt(c, R32(0x9224C0u), 0x00683F27);  // 00683F21 call [0x009224C0]
    Push(c, 0x1u);  // 00683F27 push 0x01
    Push(c, c.esi);  // 00683F29 push esi
    CallAt(c, R32(0x922D7Cu), 0x00683F30);  // 00683F2A call [0x00922D7C]
    c.esp = c.esp + 0x1Cu;  // 00683F30 add esp, 0x1C
    Push(c, 0x0u);  // 00683F33 push 0x00
    c.ecx = c.esp + 0x10u;  // 00683F35 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D5D0, 0x00683F3E);  // 00683F39 call 0x0011D5D0
    W32(c.esp + 0x4Cu, 0x0u);  // 00683F3E mov dword ptr [esp+0x4C], 0x00
    c.edi = 0x54E3B2B6u;  // 00683F46 mov edi, 0x54E3B2B6
    goto loc_00683F50;  // 00683F4B jmp 0x00683F50
loc_00683F50:
    c.edx = c.esp + 0xCu;  // 00683F50 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00683F54 push edx
    Push(c, c.edi);  // 00683F55 push edi
    Push(c, c.ecx);  // 00683F56 push ecx
    c.eax = c.esp;  // 00683F57 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 00683F59 mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 00683F5D mov [eax], esi
    CallAt(c, 0x004B14F0, 0x00683F64);  // 00683F5F call 0x004B14F0
    c.eax = c.esp + 0x18u;  // 00683F64 lea eax, [esp+0x18]
    Push(c, 0x832B28u);  // 00683F68 push 0x832B28
    Push(c, c.eax);  // 00683F6D push eax
    CallAt(c, 0x0011D7C0, 0x00683F73);  // 00683F6E call 0x0011D7C0
    c.esp = c.esp + 0x14u;  // 00683F73 add esp, 0x14
    if ((c.eax & 0xFF) == 0) goto loc_00683F50;  // 00683F78 jz 0x00683F50
    Push(c, 0x6EE43305u);  // 00683F7A push 0x6EE43305
    Push(c, c.ebx);  // 00683F7F push ebx
    CallAt(c, R32(0x9221A4u), 0x00683F86);  // 00683F80 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00683F86 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00683F89 lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 00683F8D mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00683F9A);  // 00683F95 call 0x0011D640
    c.ecx = R32(c.esp + 0x44u);  // 00683F9A mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 00683F9E pop edi
    c.esi = Pop(c);  // 00683F9F pop esi
    W32(c.fs_base, c.ecx);  // 00683FA0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00683FA7 pop ebx
    c.esp = c.esp + 0x44u;  // 00683FA8 add esp, 0x44
    return Ret(c);  // 00683FAB ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00684E20) { decomp::BroLvl_troina_Wait_684E20(ctx); }
DECOMP_FUNC(0068514A) { decomp::BroLvl_troina_WaitFramesLoop_68514A(ctx); }
DECOMP_FUNC(00683D20) { decomp::BroLvl_troina_BroScr_SetWheelSmokeFxCall_TROINA_2_RunOnLoop_683D20(ctx); }
