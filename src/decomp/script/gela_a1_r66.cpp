// script / GELA mission section, agent 1 round 66: gela functions whose code is the same, instruction for
// instruction, as a mission script function already decompiled (only the addresses differ: the section's own
// callees, globals, keys and return addresses), generated from that function's body with every address moved
// to the copy's own and checked against the copy's listing line by line.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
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

// BroLvl_gela_RemoveFromKeyArrays (005DD390): the tail of FUN_0043c390: the entity removed from three key table arrays (ScriptKeyTable_GetArray, PtrArray_RemoveValue) and deleted (0x922540) (the same code as BroLvl_prologue_RemoveFromKeyArrays, 0x0043D3A0, of PROLOGUE)
void BroLvl_gela_RemoveFromKeyArrays(X86Context& c) {
    Push(c, c.ebx);  // 005DD390 push ebx
    Push(c, c.ebp);  // 005DD391 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 005DD392 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 005DD396 push esi
    Push(c, c.edi);  // 005DD397 push edi
    c.ebx = 0u;  // 005DD398 xor ebx, ebx
    c.edi = 0x1u;  // 005DD39A mov edi, 0x01
loc_005DD3A0:
    Push(c, c.ebp);  // 005DD3A0 push ebp
    CallAt(c, 0x0011DB20, 0x005DD3A6);  // 005DD3A1 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005DD3A6 add esp, 0x04
    if (c.eax == 0) {  // 005DD3AB jnz 0x005DD3B2
        c.eax = 0x922E94u;  // 005DD3AD mov eax, 0x922E94
    }
    Push(c, 0xFE9BB316u);  // 005DD3B2 push 0xFE9BB316
    c.ecx = c.eax;  // 005DD3B7 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x005DD3BE);  // 005DD3B9 call 0x0045CD50
    c.ecx = R32(c.eax + 0x8u);  // 005DD3BE mov ecx, [eax+0x08]
    if (c.ecx != 0) {  // 005DD3C3 jz 0x005DD44D
        Push(c, c.ebp);  // 005DD3C9 push ebp
        CallAt(c, 0x0011DB20, 0x005DD3CF);  // 005DD3CA call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 005DD3CF add esp, 0x04
        if (c.eax == 0) {  // 005DD3D4 jnz 0x005DD3DB
            c.eax = 0x922E94u;  // 005DD3D6 mov eax, 0x922E94
        }
        Push(c, 0xFE9BB316u);  // 005DD3DB push 0xFE9BB316
        c.ecx = c.eax;  // 005DD3E0 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x005DD3E7);  // 005DD3E2 call 0x0045CD50
        c.esi = c.eax;  // 005DD3E7 mov esi, eax
        c.ecx = R32(c.esi + 0x8u);  // 005DD3E9 mov ecx, [esi+0x08]
        c.eax = c.edi - 0x1u;  // 005DD3EC lea eax, [edi-0x01]
        if (c.eax >= c.ecx) {  // 005DD3F1 jb 0x005DD3FF
            c.ecx = c.edi + 0x3u;  // 005DD3F3 lea ecx, [edi+0x03]
            Push(c, c.ecx);  // 005DD3F6 push ecx
            Push(c, c.edi);  // 005DD3F7 push edi
            c.ecx = c.esi;  // 005DD3F8 mov ecx, esi
            CallAt(c, 0x00015A90, 0x005DD3FF);  // 005DD3FA call 0x00015A90
        }
        c.eax = R32(c.esi);  // 005DD3FF mov eax, [esi]
        c.esi = R32(c.eax + c.ebx * 1);  // 005DD401 mov esi, [eax+ebx*1]
        c.eax = c.eax + c.ebx;  // 005DD404 add eax, ebx
        Push(c, c.ecx);  // 005DD406 push ecx
        c.eax = c.esp;  // 005DD407 mov eax, esp
        Push(c, c.ebp);  // 005DD409 push ebp
        W32(c.eax, c.esi);  // 005DD40A mov [eax], esi
        CallAt(c, 0x0011DB20, 0x005DD411);  // 005DD40C call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 005DD411 add esp, 0x04
        if (c.eax == 0) {  // 005DD416 jnz 0x005DD41D
            c.eax = 0x922E94u;  // 005DD418 mov eax, 0x922E94
        }
        Push(c, 0xFE9BB316u);  // 005DD41D push 0xFE9BB316
        c.ecx = c.eax;  // 005DD422 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x005DD429);  // 005DD424 call 0x0045CD50
        Push(c, c.eax);  // 005DD429 push eax
        CallAt(c, 0x0019BA60, 0x005DD42F);  // 005DD42A call 0x0019BA60
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x20u)));  // 005DD42F mov al, byte ptr [esp+0x20]
        c.esp = c.esp + 0x8u;  // 005DD433 add esp, 0x08
        if ((c.eax & 0xFF) != 0) {  // 005DD438 jz 0x005DD444
            Push(c, c.esi);  // 005DD43A push esi
            CallAt(c, R32(0x922540u), 0x005DD441);  // 005DD43B call [0x00922540]
            c.esp = c.esp + 0x4u;  // 005DD441 add esp, 0x04
        }
        c.edi = c.edi + 1u;  // 005DD444 inc edi
        c.ebx = c.ebx + 0x4u;  // 005DD445 add ebx, 0x04
        goto loc_005DD3A0;  // 005DD448 jmp 0x005DD3A0
    }
    c.edi = Pop(c);  // 005DD44D pop edi
    c.esi = Pop(c);  // 005DD44E pop esi
    c.ebp = Pop(c);  // 005DD44F pop ebp
    c.ebx = Pop(c);  // 005DD450 pop ebx
    return Ret(c);  // 005DD451 ret
}

// BroLvl_gela_AddToKeyArray (005E1DD0): (key, ent) the key table array of key found (ScriptKeyTable_Find) and the entity appended (DynArray_PushBack, ScriptKeyTable_SetArray) (the same code as BroLvl_prologue_AddToKeyArray, 0x0043FBD0, of PROLOGUE)
void BroLvl_gela_AddToKeyArray(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005E1DD0 push 0xFFFFFFFF
    Push(c, 0x3515E1u);  // 005E1DD2 push 0x3515E1
    c.eax = R32(c.fs_base);  // 005E1DD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005E1DDD push eax
    W32(c.fs_base, c.esp);  // 005E1DDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005E1DE5 sub esp, 0x10
    Push(c, c.ebx);  // 005E1DE8 push ebx
    Push(c, c.ebp);  // 005E1DE9 push ebp
    Push(c, c.esi);  // 005E1DEA push esi
    Push(c, c.edi);  // 005E1DEB push edi
    c.ebp = R32(c.esp + 0x3Cu);  // 005E1DEC mov ebp, [esp+0x3C]
    c.ebx = 0u;  // 005E1DF0 xor ebx, ebx
    c.eax = 0u;  // 005E1DF2 xor eax, eax
    c.esi = 0u;  // 005E1DF4 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ebp) > int32_t(c.ebx)) ? 1u : 0u);  // 005E1DF8 setnle al
    W32(c.esp + 0x28u, c.ebx);  // 005E1DFB mov [esp+0x28], ebx
    if (c.eax == c.ebx) goto loc_005E1EA2;  // 005E1E01 jz 0x005E1EA2
loc_005E1E07:
    if (c.esi < c.ebp) {  // 005E1E09 jnb 0x005E1E14
        c.eax = R32(c.esp + 0x34u);  // 005E1E0B mov eax, [esp+0x34]
        c.eax = c.eax + c.esi * 4;  // 005E1E0F lea eax, [eax+esi*4]
        goto loc_005E1E30;  // 005E1E12 jmp 0x005E1E30
    }
    c.eax = c.esi + 0x1u;  // 005E1E14 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005E1E17 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005E1E1A push ecx
    Push(c, c.eax);  // 005E1E1B push eax
    c.ecx = c.esp + 0x3Cu;  // 005E1E1C lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x005E1E25);  // 005E1E20 call 0x00015A90
    c.edx = R32(c.esp + 0x34u);  // 005E1E25 mov edx, [esp+0x34]
    c.ebp = R32(c.esp + 0x3Cu);  // 005E1E29 mov ebp, [esp+0x3C]
    c.eax = c.edx + c.esi * 4;  // 005E1E2D lea eax, [edx+esi*4]
loc_005E1E30:
    c.ecx = R32(c.esp + 0x30u);  // 005E1E30 mov ecx, [esp+0x30]
    c.eax = R32(c.eax);  // 005E1E34 mov eax, [eax]
    Push(c, c.ecx);  // 005E1E36 push ecx
    W32(c.esp + 0x14u, c.eax);  // 005E1E37 mov [esp+0x14], eax
    CallAt(c, 0x0011DB20, 0x005E1E40);  // 005E1E3B call 0x0011DB20
    c.edi = c.eax;  // 005E1E40 mov edi, eax
    c.esp = c.esp + 0x4u;  // 005E1E42 add esp, 0x04
    if (c.edi == c.ebx) {  // 005E1E47 jnz 0x005E1E4E
        c.edi = 0x922E94u;  // 005E1E49 mov edi, 0x922E94
    }
    Push(c, 0xFE9BB316u);  // 005E1E4E push 0xFE9BB316
    c.ecx = c.edi;  // 005E1E53 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005E1E5A);  // 005E1E55 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005E1E5C jnz 0x005E1E84
        W32(c.esp + 0x14u, c.ebx);  // 005E1E5E mov [esp+0x14], ebx
        W32(c.esp + 0x18u, c.ebx);  // 005E1E62 mov [esp+0x18], ebx
        W32(c.esp + 0x1Cu, c.ebx);  // 005E1E66 mov [esp+0x1C], ebx
        c.edx = c.esp + 0x14u;  // 005E1E6A lea edx, [esp+0x14]
        Push(c, c.edx);  // 005E1E6E push edx
        Push(c, 0xFE9BB316u);  // 005E1E6F push 0xFE9BB316
        c.ecx = c.edi;  // 005E1E74 mov ecx, edi
        W8(c.esp + 0x30u, uint8_t(0x1u));  // 005E1E76 mov byte ptr [esp+0x30], 0x01
        CallAt(c, 0x0045CC80, 0x005E1E80);  // 005E1E7B call 0x0045CC80
        W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 005E1E80 mov byte ptr [esp+0x28], bl
    }
    c.eax = R32(c.eax);  // 005E1E84 mov eax, [eax]
    c.ecx = c.esp + 0x10u;  // 005E1E86 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005E1E8A push ecx
    c.ecx = c.eax;  // 005E1E8B mov ecx, eax
    CallAt(c, 0x00015B50, 0x005E1E92);  // 005E1E8D call 0x00015B50
    c.esi = c.esi + 1u;  // 005E1E92 inc esi
    c.eax = 0u;  // 005E1E93 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebp)) ? 1u : 0u);  // 005E1E97 setl al
    if (c.eax != c.ebx) goto loc_005E1E07;  // 005E1E9C jnz 0x005E1E07
loc_005E1EA2:
    c.eax = R32(c.esp + 0x34u);  // 005E1EA2 mov eax, [esp+0x34]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 005E1EA8 mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua != ub) {  // 005E1EB0 jz 0x005E1EBB
        Push(c, c.eax);  // 005E1EB2 push eax
        CallAt(c, 0x002F5E10, 0x005E1EB8);  // 005E1EB3 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005E1EB8 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 005E1EBB mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 005E1EBF pop edi
    c.esi = Pop(c);  // 005E1EC0 pop esi
    c.ebp = Pop(c);  // 005E1EC1 pop ebp
    W32(c.fs_base, c.ecx);  // 005E1EC2 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005E1EC9 pop ebx
    c.esp = c.esp + 0x1Cu;  // 005E1ECA add esp, 0x1C
    return Ret(c);  // 005E1ECD ret
}

// LevelScript_gela_ModuleEntry (00601E40): the level module's entry: the engine's interface table (the second argument) called to register it, the script interface slots (0x922140) and the object callbacks set (Scr_SetObjectCallbacks), the level's functions stored in the table and the anim names (anim_main_*) registered (the same code as LevelScript_prologue_ModuleEntry, 0x004588D0, of PROLOGUE)
void LevelScript_gela_ModuleEntry(X86Context& c) {
    Push(c, c.esi);  // 00601E40 push esi
    c.esi = R32(c.esp + 0xCu);  // 00601E41 mov esi, [esp+0x0C]
    CallAt(c, R32(c.esi + 0x90u), 0x00601E4B);  // 00601E45 call [esi+0x90]
    c.eax = R32(c.esp + 0x8u);  // 00601E4B mov eax, [esp+0x08]
    Push(c, 0x9Cu);  // 00601E4F push 0x9C
    W32(c.eax, 0x922140u);  // 00601E54 mov dword ptr [eax], 0x922140
    Push(c, 0xD1Cu);  // 00601E5A push 0xD1C
    W8(0x922164u, uint8_t(0x0u));  // 00601E5F mov byte ptr [0x00922164], 0x00
    CallAt(c, R32(c.esi), 0x00601E68);  // 00601E66 call [esi]
    Push(c, c.esi);  // 00601E68 push esi
    W32(0x922E70u, 0x5E1ED0u);  // 00601E69 mov dword ptr [0x00922E70], 0x5E1ED0
    CallAt(c, 0x0011F180, 0x00601E78);  // 00601E73 call 0x0011F180
    Push(c, c.esi);  // 00601E78 push esi
    CallAt(c, 0x005FA8A0, 0x00601E7E);  // 00601E79 call 0x005FA8A0
    Push(c, 0x1DCCA0u);  // 00601E7E push 0x1DCCA0
    Push(c, 0x83A884u);  // 00601E83 push 0x83A884
    W32(c.esi + 0x74u, 0x5BC6B0u);  // 00601E88 mov dword ptr [esi+0x74], 0x5BC6B0
    W32(c.esi + 0x58u, 0x5BC920u);  // 00601E8F mov dword ptr [esi+0x58], 0x5BC920
    W32(c.esi + 0x5Cu, 0x5BC7A0u);  // 00601E96 mov dword ptr [esi+0x5C], 0x5BC7A0
    W32(c.esi + 0x60u, 0x5BC870u);  // 00601E9D mov dword ptr [esi+0x60], 0x5BC870
    W32(c.esi + 0x54u, 0x5BC7B0u);  // 00601EA4 mov dword ptr [esi+0x54], 0x5BC7B0
    W32(c.esi + 0x68u, 0x5BC950u);  // 00601EAB mov dword ptr [esi+0x68], 0x5BC950
    W32(c.esi + 0x64u, 0x5BC960u);  // 00601EB2 mov dword ptr [esi+0x64], 0x5BC960
    W32(c.esi + 0x6Cu, 0x5BC970u);  // 00601EB9 mov dword ptr [esi+0x6C], 0x5BC970
    W32(c.esi + 0x70u, 0x5BC790u);  // 00601EC0 mov dword ptr [esi+0x70], 0x5BC790
    W32(c.esi + 0x88u, 0x5BC9C0u);  // 00601EC7 mov dword ptr [esi+0x88], 0x5BC9C0
    W32(c.esi + 0x8Cu, 0x5FBFD0u);  // 00601ED1 mov dword ptr [esi+0x8C], 0x5FBFD0
    W32(c.esi + 0x84u, 0x1ACC10u);  // 00601EDB mov dword ptr [esi+0x84], 0x1ACC10
    W32(c.esi + 0x80u, 0x5C6BA0u);  // 00601EE5 mov dword ptr [esi+0x80], 0x5C6BA0
    CallAt(c, R32(c.esi + 0x94u), 0x00601EF5);  // 00601EEF call [esi+0x94]
    Push(c, 0x1DD850u);  // 00601EF5 push 0x1DD850
    Push(c, 0x83A870u);  // 00601EFA push 0x83A870
    CallAt(c, R32(c.esi + 0x94u), 0x00601F05);  // 00601EFF call [esi+0x94]
    Push(c, 0x1DCCD0u);  // 00601F05 push 0x1DCCD0
    Push(c, 0x83A850u);  // 00601F0A push 0x83A850
    CallAt(c, R32(c.esi + 0x94u), 0x00601F15);  // 00601F0F call [esi+0x94]
    Push(c, 0x1DE940u);  // 00601F15 push 0x1DE940
    Push(c, 0x83A834u);  // 00601F1A push 0x83A834
    CallAt(c, R32(c.esi + 0x94u), 0x00601F25);  // 00601F1F call [esi+0x94]
    Push(c, 0x1D96D0u);  // 00601F25 push 0x1D96D0
    Push(c, 0x83A818u);  // 00601F2A push 0x83A818
    CallAt(c, R32(c.esi + 0x94u), 0x00601F35);  // 00601F2F call [esi+0x94]
    Push(c, 0x1DCCF0u);  // 00601F35 push 0x1DCCF0
    Push(c, 0x83A800u);  // 00601F3A push 0x83A800
    CallAt(c, R32(c.esi + 0x94u), 0x00601F45);  // 00601F3F call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 00601F45 add esp, 0x40
    Push(c, 0x1DD870u);  // 00601F48 push 0x1DD870
    Push(c, 0x83A7E8u);  // 00601F4D push 0x83A7E8
    CallAt(c, R32(c.esi + 0x94u), 0x00601F58);  // 00601F52 call [esi+0x94]
    Push(c, 0x1DE960u);  // 00601F58 push 0x1DE960
    Push(c, 0x83A7D0u);  // 00601F5D push 0x83A7D0
    CallAt(c, R32(c.esi + 0x94u), 0x00601F68);  // 00601F62 call [esi+0x94]
    Push(c, 0x1DD890u);  // 00601F68 push 0x1DD890
    Push(c, 0x83A7B8u);  // 00601F6D push 0x83A7B8
    CallAt(c, R32(c.esi + 0x94u), 0x00601F78);  // 00601F72 call [esi+0x94]
    Push(c, 0x1DD8B0u);  // 00601F78 push 0x1DD8B0
    Push(c, 0x83A7A0u);  // 00601F7D push 0x83A7A0
    CallAt(c, R32(c.esi + 0x94u), 0x00601F88);  // 00601F82 call [esi+0x94]
    Push(c, 0x1D96F0u);  // 00601F88 push 0x1D96F0
    Push(c, 0x83A784u);  // 00601F8D push 0x83A784
    CallAt(c, R32(c.esi + 0x94u), 0x00601F98);  // 00601F92 call [esi+0x94]
    Push(c, 0x1D9710u);  // 00601F98 push 0x1D9710
    Push(c, 0x83A768u);  // 00601F9D push 0x83A768
    CallAt(c, R32(c.esi + 0x94u), 0x00601FA8);  // 00601FA2 call [esi+0x94]
    Push(c, 0x1D9730u);  // 00601FA8 push 0x1D9730
    Push(c, 0x83A758u);  // 00601FAD push 0x83A758
    CallAt(c, R32(c.esi + 0x94u), 0x00601FB8);  // 00601FB2 call [esi+0x94]
    Push(c, 0x1C79E0u);  // 00601FB8 push 0x1C79E0
    Push(c, 0x83A738u);  // 00601FBD push 0x83A738
    CallAt(c, R32(c.esi + 0x94u), 0x00601FC8);  // 00601FC2 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 00601FC8 add esp, 0x40
    Push(c, 0x1CDB10u);  // 00601FCB push 0x1CDB10
    Push(c, 0x83A728u);  // 00601FD0 push 0x83A728
    CallAt(c, R32(c.esi + 0x94u), 0x00601FDB);  // 00601FD5 call [esi+0x94]
    Push(c, 0x1E3DA0u);  // 00601FDB push 0x1E3DA0
    Push(c, 0x83A714u);  // 00601FE0 push 0x83A714
    CallAt(c, R32(c.esi + 0x94u), 0x00601FEB);  // 00601FE5 call [esi+0x94]
    Push(c, 0x1E3C60u);  // 00601FEB push 0x1E3C60
    Push(c, 0x83A704u);  // 00601FF0 push 0x83A704
    CallAt(c, R32(c.esi + 0x94u), 0x00601FFB);  // 00601FF5 call [esi+0x94]
    Push(c, 0x1DCD10u);  // 00601FFB push 0x1DCD10
    Push(c, 0x83A6F4u);  // 00602000 push 0x83A6F4
    CallAt(c, R32(c.esi + 0x94u), 0x0060200B);  // 00602005 call [esi+0x94]
    Push(c, 0x1CDB30u);  // 0060200B push 0x1CDB30
    Push(c, 0x83A6E0u);  // 00602010 push 0x83A6E0
    CallAt(c, R32(c.esi + 0x94u), 0x0060201B);  // 00602015 call [esi+0x94]
    Push(c, 0x1C25F0u);  // 0060201B push 0x1C25F0
    Push(c, 0x83A6C8u);  // 00602020 push 0x83A6C8
    CallAt(c, R32(c.esi + 0x94u), 0x0060202B);  // 00602025 call [esi+0x94]
    Push(c, 0x1ACAC0u);  // 0060202B push 0x1ACAC0
    Push(c, 0x83A6ACu);  // 00602030 push 0x83A6AC
    CallAt(c, R32(c.esi + 0x94u), 0x0060203B);  // 00602035 call [esi+0x94]
    Push(c, 0x1C7A00u);  // 0060203B push 0x1C7A00
    Push(c, 0x83A69Cu);  // 00602040 push 0x83A69C
    CallAt(c, R32(c.esi + 0x94u), 0x0060204B);  // 00602045 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 0060204B add esp, 0x40
    Push(c, 0x1C7A40u);  // 0060204E push 0x1C7A40
    Push(c, 0x7F8C78u);  // 00602053 push 0x7F8C78
    CallAt(c, R32(c.esi + 0x94u), 0x0060205E);  // 00602058 call [esi+0x94]
    Push(c, 0x1C7A70u);  // 0060205E push 0x1C7A70
    Push(c, 0x7F8C6Cu);  // 00602063 push 0x7F8C6C
    CallAt(c, R32(c.esi + 0x94u), 0x0060206E);  // 00602068 call [esi+0x94]
    Push(c, 0x1C2610u);  // 0060206E push 0x1C2610
    Push(c, 0x7F8C5Cu);  // 00602073 push 0x7F8C5C
    CallAt(c, R32(c.esi + 0x94u), 0x0060207E);  // 00602078 call [esi+0x94]
    Push(c, 0x1C2640u);  // 0060207E push 0x1C2640
    Push(c, 0x7F8C4Cu);  // 00602083 push 0x7F8C4C
    CallAt(c, R32(c.esi + 0x94u), 0x0060208E);  // 00602088 call [esi+0x94]
    Push(c, 0x1C7AA0u);  // 0060208E push 0x1C7AA0
    Push(c, 0x7F8C3Cu);  // 00602093 push 0x7F8C3C
    CallAt(c, R32(c.esi + 0x94u), 0x0060209E);  // 00602098 call [esi+0x94]
    Push(c, 0x1836A0u);  // 0060209E push 0x1836A0
    Push(c, 0x83A5F0u);  // 006020A3 push 0x83A5F0
    CallAt(c, R32(c.esi + 0x94u), 0x006020AE);  // 006020A8 call [esi+0x94]
    Push(c, 0x1836C0u);  // 006020AE push 0x1836C0
    Push(c, 0x83A5C0u);  // 006020B3 push 0x83A5C0
    CallAt(c, R32(c.esi + 0x94u), 0x006020BE);  // 006020B8 call [esi+0x94]
    Push(c, 0x1836E0u);  // 006020BE push 0x1836E0
    Push(c, 0x83A4FCu);  // 006020C3 push 0x83A4FC
    CallAt(c, R32(c.esi + 0x94u), 0x006020CE);  // 006020C8 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 006020CE add esp, 0x40
    Push(c, 0x1B8D80u);  // 006020D1 push 0x1B8D80
    Push(c, 0x7F8C30u);  // 006020D6 push 0x7F8C30
    CallAt(c, R32(c.esi + 0x94u), 0x006020E1);  // 006020DB call [esi+0x94]
    Push(c, 0x1B8D60u);  // 006020E1 push 0x1B8D60
    Push(c, 0x7F8C24u);  // 006020E6 push 0x7F8C24
    CallAt(c, R32(c.esi + 0x94u), 0x006020F1);  // 006020EB call [esi+0x94]
    Push(c, 0x1B8C80u);  // 006020F1 push 0x1B8C80
    Push(c, 0x7F8C18u);  // 006020F6 push 0x7F8C18
    CallAt(c, R32(c.esi + 0x94u), 0x00602101);  // 006020FB call [esi+0x94]
    Push(c, 0x1B8CA0u);  // 00602101 push 0x1B8CA0
    Push(c, 0x7F8C08u);  // 00602106 push 0x7F8C08
    CallAt(c, R32(c.esi + 0x94u), 0x00602111);  // 0060210B call [esi+0x94]
    Push(c, 0x1B8D00u);  // 00602111 push 0x1B8D00
    Push(c, 0x7F8BFCu);  // 00602116 push 0x7F8BFC
    CallAt(c, R32(c.esi + 0x94u), 0x00602121);  // 0060211B call [esi+0x94]
    Push(c, 0x1B8D00u);  // 00602121 push 0x1B8D00
    Push(c, 0x7F8BECu);  // 00602126 push 0x7F8BEC
    CallAt(c, R32(c.esi + 0x94u), 0x00602131);  // 0060212B call [esi+0x94]
    Push(c, 0x1B8D20u);  // 00602131 push 0x1B8D20
    Push(c, 0x7F8BDCu);  // 00602136 push 0x7F8BDC
    CallAt(c, R32(c.esi + 0x94u), 0x00602141);  // 0060213B call [esi+0x94]
    Push(c, 0x1B8D40u);  // 00602141 push 0x1B8D40
    Push(c, 0x7F8BC8u);  // 00602146 push 0x7F8BC8
    CallAt(c, R32(c.esi + 0x94u), 0x00602151);  // 0060214B call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 00602151 add esp, 0x40
    Push(c, 0x1B8E00u);  // 00602154 push 0x1B8E00
    Push(c, 0x7F8BBCu);  // 00602159 push 0x7F8BBC
    CallAt(c, R32(c.esi + 0x94u), 0x00602164);  // 0060215E call [esi+0x94]
    Push(c, 0x1B8C60u);  // 00602164 push 0x1B8C60
    Push(c, 0x7F8BACu);  // 00602169 push 0x7F8BAC
    CallAt(c, R32(c.esi + 0x94u), 0x00602174);  // 0060216E call [esi+0x94]
    Push(c, 0x1B8E80u);  // 00602174 push 0x1B8E80
    Push(c, 0x7F8BA0u);  // 00602179 push 0x7F8BA0
    CallAt(c, R32(c.esi + 0x94u), 0x00602184);  // 0060217E call [esi+0x94]
    Push(c, 0x1B8CC0u);  // 00602184 push 0x1B8CC0
    Push(c, 0x7F8B90u);  // 00602189 push 0x7F8B90
    CallAt(c, R32(c.esi + 0x94u), 0x00602194);  // 0060218E call [esi+0x94]
    Push(c, 0x1B8CE0u);  // 00602194 push 0x1B8CE0
    Push(c, 0x7F8B80u);  // 00602199 push 0x7F8B80
    CallAt(c, R32(c.esi + 0x94u), 0x006021A4);  // 0060219E call [esi+0x94]
    Push(c, 0x1B8DC0u);  // 006021A4 push 0x1B8DC0
    Push(c, 0x7F8B74u);  // 006021A9 push 0x7F8B74
    CallAt(c, R32(c.esi + 0x94u), 0x006021B4);  // 006021AE call [esi+0x94]
    Push(c, 0x1B8DE0u);  // 006021B4 push 0x1B8DE0
    Push(c, 0x7F8B68u);  // 006021B9 push 0x7F8B68
    CallAt(c, R32(c.esi + 0x94u), 0x006021C4);  // 006021BE call [esi+0x94]
    Push(c, 0x1B8E60u);  // 006021C4 push 0x1B8E60
    Push(c, 0x7F8B5Cu);  // 006021C9 push 0x7F8B5C
    CallAt(c, R32(c.esi + 0x94u), 0x006021D4);  // 006021CE call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 006021D4 add esp, 0x40
    Push(c, 0x1B8E20u);  // 006021D7 push 0x1B8E20
    Push(c, 0x7F8B54u);  // 006021DC push 0x7F8B54
    CallAt(c, R32(c.esi + 0x94u), 0x006021E7);  // 006021E1 call [esi+0x94]
    Push(c, 0x1B8DA0u);  // 006021E7 push 0x1B8DA0
    Push(c, 0x7F8B44u);  // 006021EC push 0x7F8B44
    CallAt(c, R32(c.esi + 0x94u), 0x006021F7);  // 006021F1 call [esi+0x94]
    Push(c, 0x1B8E40u);  // 006021F7 push 0x1B8E40
    Push(c, 0x7F8B38u);  // 006021FC push 0x7F8B38
    CallAt(c, R32(c.esi + 0x94u), 0x00602207);  // 00602201 call [esi+0x94]
    Push(c, 0x1B8EA0u);  // 00602207 push 0x1B8EA0
    Push(c, 0x7F8B2Cu);  // 0060220C push 0x7F8B2C
    CallAt(c, R32(c.esi + 0x94u), 0x00602217);  // 00602211 call [esi+0x94]
    c.esp = c.esp + 0x20u;  // 00602217 add esp, 0x20
    c.eax = 0x601D00u;  // 0060221A mov eax, 0x601D00
    c.esi = Pop(c);  // 0060221F pop esi
    return Ret(c);  // 00602220 ret
}

// ScrCall_SendGameMessageBoldCStr_GELA (006025B0): calls ScriptString_FromRep, ScriptString_SetText, ScriptString_Release; the script interface's 0x92214C; an SEH frame (the same code as ScrCall_SendGameMessageBoldCStr_KASSPASS, 0x0052CD50, of KASSPASS)
void ScrCall_SendGameMessageBoldCStr_GELA(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006025B0 push 0xFFFFFFFF
    Push(c, 0x352EB8u);  // 006025B2 push 0x352EB8
    c.eax = R32(c.fs_base);  // 006025B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006025BD push eax
    W32(c.fs_base, c.esp);  // 006025BE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006025C5 push ecx
    Push(c, 0x0u);  // 006025C6 push 0x00
    c.ecx = c.esp + 0x4u;  // 006025C8 lea ecx, [esp+0x04]
    CallAt(c, 0x0011D5D0, 0x006025D1);  // 006025CC call 0x0011D5D0
    c.eax = R32(c.esp + 0x14u);  // 006025D1 mov eax, [esp+0x14]
    Push(c, c.eax);  // 006025D5 push eax
    c.ecx = c.esp + 0x4u;  // 006025D6 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0x0u);  // 006025DA mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011DD20, 0x006025E7);  // 006025E2 call 0x0011DD20
    c.eax = R32(c.esp);  // 006025E7 mov eax, [esp]
    if (c.eax != 0) {  // 006025EC jz 0x006025F3
        c.eax = c.eax + 0x6u;  // 006025EE add eax, 0x06
        goto loc_006025F5;  // 006025F1 jmp 0x006025F5
    }
    c.eax = 0u;  // 006025F3 xor eax, eax
loc_006025F5:
    Push(c, c.eax);  // 006025F5 push eax
    CallAt(c, R32(0x92214Cu), 0x006025FC);  // 006025F6 call [0x0092214C]
    c.esp = c.esp + 0x4u;  // 006025FC add esp, 0x04
    c.ecx = c.esp;  // 006025FF lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00602602 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060260F);  // 0060260A call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0060260F mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00602613 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0060261A add esp, 0x10
    return Ret(c);  // 0060261D ret
}

// Scr_StartThread_ent_arrent_f_f_str_hash_GELA (00602BD0): calls AeThreadFunctor6_ent_arrent_f_f_str_hash_GELA_Ctor; the script interface's 0x922928, 0x92216C; an SEH frame (the same code as Scr_StartThread_ent_arrent_f_f_str_hash_GELA, 0x00602AA0, of GELA)
void Scr_StartThread_ent_arrent_f_f_str_hash_GELA(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00602BD0 push 0xFFFFFFFF
    Push(c, 0x352E9Bu);  // 00602BD2 push 0x352E9B
    c.eax = R32(c.fs_base);  // 00602BD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00602BDD push eax
    W32(c.fs_base, c.esp);  // 00602BDE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00602BE5 push ecx
    Push(c, 0x28u);  // 00602BE6 push 0x28
    CallAt(c, R32(0x922928u), 0x00602BEE);  // 00602BE8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00602BEE add esp, 0x04
    W32(c.esp, c.eax);  // 00602BF1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 00602BF6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 00602BFE jz 0x00602C2C
        c.ecx = R32(c.esp + 0x3Cu);  // 00602C00 mov ecx, [esp+0x3C]
        c.edx = R32(c.esp + 0x38u);  // 00602C04 mov edx, [esp+0x38]
        Push(c, c.ecx);  // 00602C08 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 00602C09 mov ecx, [esp+0x38]
        Push(c, c.edx);  // 00602C0D push edx
        c.edx = R32(c.esp + 0x38u);  // 00602C0E mov edx, [esp+0x38]
        Push(c, c.ecx);  // 00602C12 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 00602C13 mov ecx, [esp+0x38]
        Push(c, c.edx);  // 00602C17 push edx
        Push(c, c.ecx);  // 00602C18 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 00602C19 mov ecx, [esp+0x38]
        c.edx = c.esp + 0x3Cu;  // 00602C1D lea edx, [esp+0x3C]
        Push(c, c.edx);  // 00602C21 push edx
        Push(c, c.ecx);  // 00602C22 push ecx
        c.ecx = c.eax;  // 00602C23 mov ecx, eax
        CallAt(c, 0x006027D0, 0x00602C2A);  // 00602C25 call 0x006027D0
        goto loc_00602C2E;  // 00602C2A jmp 0x00602C2E
    }
    c.eax = 0u;  // 00602C2C xor eax, eax
loc_00602C2E:
    c.edx = R32(c.esp + 0x14u);  // 00602C2E mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 00602C32 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 00602C36 push edx
    c.edx = R32(c.esp + 0x20u);  // 00602C37 mov edx, [esp+0x20]
    Push(c, c.eax);  // 00602C3B push eax
    c.eax = R32(c.esp + 0x30u);  // 00602C3C mov eax, [esp+0x30]
    Push(c, c.eax);  // 00602C40 push eax
    c.eax = R32(c.esp + 0x24u);  // 00602C41 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 00602C45 push ecx
    Push(c, c.edx);  // 00602C46 push edx
    Push(c, c.eax);  // 00602C47 push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00602C48 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x00602C56);  // 00602C50 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 00602C56 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 00602C5A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 00602C61 add esp, 0x28
    return Ret(c);  // 00602C64 ret
}

// LevelScript_kasserine_pass_AnimHandles_gela_walk_drones (005BBC50): (key in ecx, out* in eax, value in edx) the kasspass_walk_drones anim handle table (the same code as LevelScript_kasserine_pass_AnimHandles_kasspass_walk_drones, 0x004ECF40, of KASSPASS)
void LevelScript_kasserine_pass_AnimHandles_gela_walk_drones(X86Context& c) {
    if (c.ecx <= 0x5A241BE7u) {  // 005BBC56 jnbe 0x005BBCBB
        if (c.ecx != 0x5A241BE7u) {  // 005BBC58 jz 0x005BBCA0
            if (c.ecx != 0x38B194u) {  // 005BBC60 jz 0x005BBC85
                if (c.ecx != 0x508DFAF3u) goto loc_005BBCCB;  // 005BBC68 jnz 0x005BBCCB
                if (c.eax != 0) {  // 005BBC6C jz 0x005BBC7C
                    c.ecx = R32(0x8C9614u);  // 005BBC6E mov ecx, [0x008C9614]
                    W32(c.eax, c.ecx);  // 005BBC74 mov [eax], ecx
                    c.eax = R32(0x8C9614u);  // 005BBC76 mov eax, [0x008C9614]
                    return Ret(c);  // 005BBC7B ret
                }
                W32(0x8C9614u, c.edx);  // 005BBC7C mov [0x008C9614], edx
                c.eax = c.edx;  // 005BBC82 mov eax, edx
                return Ret(c);  // 005BBC84 ret
            }
            if (c.eax != 0) {  // 005BBC87 jz 0x005BBC97
                c.edx = R32(0x8C95F0u);  // 005BBC89 mov edx, [0x008C95F0]
                W32(c.eax, c.edx);  // 005BBC8F mov [eax], edx
                c.eax = R32(0x8C95F0u);  // 005BBC91 mov eax, [0x008C95F0]
                return Ret(c);  // 005BBC96 ret
            }
            W32(0x8C95F0u, c.edx);  // 005BBC97 mov [0x008C95F0], edx
            c.eax = c.edx;  // 005BBC9D mov eax, edx
            return Ret(c);  // 005BBC9F ret
        }
        if (c.eax != 0) {  // 005BBCA2 jz 0x005BBCB2
            c.ecx = R32(0x8C9608u);  // 005BBCA4 mov ecx, [0x008C9608]
            W32(c.eax, c.ecx);  // 005BBCAA mov [eax], ecx
            c.eax = R32(0x8C9608u);  // 005BBCAC mov eax, [0x008C9608]
            return Ret(c);  // 005BBCB1 ret
        }
        W32(0x8C9608u, c.edx);  // 005BBCB2 mov [0x008C9608], edx
        c.eax = c.edx;  // 005BBCB8 mov eax, edx
        return Ret(c);  // 005BBCBA ret
    }
    if (c.ecx == 0x74EEA5EDu) goto loc_005BBCE9;  // 005BBCC1 jz 0x005BBCE9
    if (c.ecx == 0x9AC3C281u) goto loc_005BBCCE;  // 005BBCC9 jz 0x005BBCCE
loc_005BBCCB:
    c.eax = 0u;  // 005BBCCB xor eax, eax
    return Ret(c);  // 005BBCCD ret
loc_005BBCCE:
    if (c.eax != 0) {  // 005BBCD0 jz 0x005BBCE0
        c.edx = R32(0x8C95E4u);  // 005BBCD2 mov edx, [0x008C95E4]
        W32(c.eax, c.edx);  // 005BBCD8 mov [eax], edx
        c.eax = R32(0x8C95E4u);  // 005BBCDA mov eax, [0x008C95E4]
        return Ret(c);  // 005BBCDF ret
    }
    W32(0x8C95E4u, c.edx);  // 005BBCE0 mov [0x008C95E4], edx
    c.eax = c.edx;  // 005BBCE6 mov eax, edx
    return Ret(c);  // 005BBCE8 ret
loc_005BBCE9:
    if (c.eax != 0) {  // 005BBCEB jz 0x005BBCFB
        c.ecx = R32(0x8C95FCu);  // 005BBCED mov ecx, [0x008C95FC]
        W32(c.eax, c.ecx);  // 005BBCF3 mov [eax], ecx
        c.eax = R32(0x8C95FCu);  // 005BBCF5 mov eax, [0x008C95FC]
        return Ret(c);  // 005BBCFA ret
    }
    W32(0x8C95FCu, c.edx);  // 005BBCFB mov [0x008C95FC], edx
    c.eax = c.edx;  // 005BBD01 mov eax, edx
    return Ret(c);  // 005BBD03 ret
}

// LevelScript_kasserine_pass_AnimHandles_gela_walk_drones_5BBFF0 (005BBFF0): (key in ecx, out* in eax, value in edx) the kasspass_walk_drones anim handle table (the same code as LevelScript_kasserine_pass_AnimHandles_kasspass_walk_drones, 0x004ECF40, of KASSPASS)
void LevelScript_kasserine_pass_AnimHandles_gela_walk_drones_5BBFF0(X86Context& c) {
    if (c.ecx <= 0xC5686EA8u) {  // 005BBFF6 jnbe 0x005BC05B
        if (c.ecx != 0xC5686EA8u) {  // 005BBFF8 jz 0x005BC040
            if (c.ecx != 0x38B194u) {  // 005BC000 jz 0x005BC025
                if (c.ecx != 0x6F485E11u) goto loc_005BC06B;  // 005BC008 jnz 0x005BC06B
                if (c.eax != 0) {  // 005BC00C jz 0x005BC01C
                    c.ecx = R32(0x8C9734u);  // 005BC00E mov ecx, [0x008C9734]
                    W32(c.eax, c.ecx);  // 005BC014 mov [eax], ecx
                    c.eax = R32(0x8C9734u);  // 005BC016 mov eax, [0x008C9734]
                    return Ret(c);  // 005BC01B ret
                }
                W32(0x8C9734u, c.edx);  // 005BC01C mov [0x008C9734], edx
                c.eax = c.edx;  // 005BC022 mov eax, edx
                return Ret(c);  // 005BC024 ret
            }
            if (c.eax != 0) {  // 005BC027 jz 0x005BC037
                c.edx = R32(0x8C9740u);  // 005BC029 mov edx, [0x008C9740]
                W32(c.eax, c.edx);  // 005BC02F mov [eax], edx
                c.eax = R32(0x8C9740u);  // 005BC031 mov eax, [0x008C9740]
                return Ret(c);  // 005BC036 ret
            }
            W32(0x8C9740u, c.edx);  // 005BC037 mov [0x008C9740], edx
            c.eax = c.edx;  // 005BC03D mov eax, edx
            return Ret(c);  // 005BC03F ret
        }
        if (c.eax != 0) {  // 005BC042 jz 0x005BC052
            c.ecx = R32(0x8C971Cu);  // 005BC044 mov ecx, [0x008C971C]
            W32(c.eax, c.ecx);  // 005BC04A mov [eax], ecx
            c.eax = R32(0x8C971Cu);  // 005BC04C mov eax, [0x008C971C]
            return Ret(c);  // 005BC051 ret
        }
        W32(0x8C971Cu, c.edx);  // 005BC052 mov [0x008C971C], edx
        c.eax = c.edx;  // 005BC058 mov eax, edx
        return Ret(c);  // 005BC05A ret
    }
    if (c.ecx == 0xDC49456Eu) goto loc_005BC089;  // 005BC061 jz 0x005BC089
    if (c.ecx == 0xF295161Bu) goto loc_005BC06E;  // 005BC069 jz 0x005BC06E
loc_005BC06B:
    c.eax = 0u;  // 005BC06B xor eax, eax
    return Ret(c);  // 005BC06D ret
loc_005BC06E:
    if (c.eax != 0) {  // 005BC070 jz 0x005BC080
        c.edx = R32(0x8C9710u);  // 005BC072 mov edx, [0x008C9710]
        W32(c.eax, c.edx);  // 005BC078 mov [eax], edx
        c.eax = R32(0x8C9710u);  // 005BC07A mov eax, [0x008C9710]
        return Ret(c);  // 005BC07F ret
    }
    W32(0x8C9710u, c.edx);  // 005BC080 mov [0x008C9710], edx
    c.eax = c.edx;  // 005BC086 mov eax, edx
    return Ret(c);  // 005BC088 ret
loc_005BC089:
    if (c.eax != 0) {  // 005BC08B jz 0x005BC09B
        c.ecx = R32(0x8C9728u);  // 005BC08D mov ecx, [0x008C9728]
        W32(c.eax, c.ecx);  // 005BC093 mov [eax], ecx
        c.eax = R32(0x8C9728u);  // 005BC095 mov eax, [0x008C9728]
        return Ret(c);  // 005BC09A ret
    }
    W32(0x8C9728u, c.edx);  // 005BC09B mov [0x008C9728], edx
    c.eax = c.edx;  // 005BC0A1 mov eax, edx
    return Ret(c);  // 005BC0A3 ret
}

// LevelScript_gela_AnimHandles_oran_halftrack_gunner (005BC640): (key in ecx, out* in eax, value in edx) the oran_halftrack_gunner anim handle table of tunisia (the same code as LevelScript_tunisia_AnimHandles_oran_halftrack_gunner, 0x004B94D0, of TUNISIA)
void LevelScript_gela_AnimHandles_oran_halftrack_gunner(X86Context& c) {
    if (c.ecx != 0x38B194u) {  // 005BC646 jz 0x005BC691
        if (c.ecx != 0x2A192F65u) {  // 005BC64E jz 0x005BC676
            if (c.ecx != 0x7250528Bu) {  // 005BC656 jz 0x005BC65B
                c.eax = 0u;  // 005BC658 xor eax, eax
                return Ret(c);  // 005BC65A ret
            }
            if (c.eax != 0) {  // 005BC65D jz 0x005BC66D
                c.ecx = R32(0x8C9920u);  // 005BC65F mov ecx, [0x008C9920]
                W32(c.eax, c.ecx);  // 005BC665 mov [eax], ecx
                c.eax = R32(0x8C9920u);  // 005BC667 mov eax, [0x008C9920]
                return Ret(c);  // 005BC66C ret
            }
            W32(0x8C9920u, c.edx);  // 005BC66D mov [0x008C9920], edx
            c.eax = c.edx;  // 005BC673 mov eax, edx
            return Ret(c);  // 005BC675 ret
        }
        if (c.eax != 0) {  // 005BC678 jz 0x005BC688
            c.edx = R32(0x8C992Cu);  // 005BC67A mov edx, [0x008C992C]
            W32(c.eax, c.edx);  // 005BC680 mov [eax], edx
            c.eax = R32(0x8C992Cu);  // 005BC682 mov eax, [0x008C992C]
            return Ret(c);  // 005BC687 ret
        }
        W32(0x8C992Cu, c.edx);  // 005BC688 mov [0x008C992C], edx
        c.eax = c.edx;  // 005BC68E mov eax, edx
        return Ret(c);  // 005BC690 ret
    }
    if (c.eax != 0) {  // 005BC693 jz 0x005BC6A3
        c.ecx = R32(0x8C9914u);  // 005BC695 mov ecx, [0x008C9914]
        W32(c.eax, c.ecx);  // 005BC69B mov [eax], ecx
        c.eax = R32(0x8C9914u);  // 005BC69D mov eax, [0x008C9914]
        return Ret(c);  // 005BC6A2 ret
    }
    W32(0x8C9914u, c.edx);  // 005BC6A3 mov [0x008C9914], edx
    c.eax = c.edx;  // 005BC6A9 mov eax, edx
    return Ret(c);  // 005BC6AB ret
}

// BroLvl_gela_AnimCallByNames (005BC970): (a, b) both names hashed (Scr_HashName) and passed with 0 to BroLvl_prologue_AnimCallByType; the result made a mask (-1 when it is not 0) and anded with the first hash (the same code as BroLvl_prologue_AnimCallByNames, 0x0041BA00, of PROLOGUE)
void BroLvl_gela_AnimCallByNames(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 005BC970 sub esp, 0x08
    c.eax = R32(c.esp + 0xCu);  // 005BC973 mov eax, [esp+0x0C]
    Push(c, c.esi);  // 005BC977 push esi
    Push(c, c.eax);  // 005BC978 push eax
    c.ecx = c.esp + 0xCu;  // 005BC979 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005BC97D push ecx
    W32(c.esp + 0xCu, 0x0u);  // 005BC97E mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D890, 0x005BC98B);  // 005BC986 call 0x0011D890
    c.edx = R32(c.esp + 0x1Cu);  // 005BC98B mov edx, [esp+0x1C]
    c.esi = R32(c.eax);  // 005BC98F mov esi, [eax]
    Push(c, c.edx);  // 005BC991 push edx
    c.eax = c.esp + 0x14u;  // 005BC992 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005BC996 push eax
    CallAt(c, 0x0011D890, 0x005BC99C);  // 005BC997 call 0x0011D890
    c.eax = R32(c.eax);  // 005BC99C mov eax, [eax]
    Push(c, 0x0u);  // 005BC99E push 0x00
    c.ecx = c.esp + 0x18u;  // 005BC9A0 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005BC9A4 push ecx
    Push(c, c.eax);  // 005BC9A5 push eax
    Push(c, c.esi);  // 005BC9A6 push esi
    CallAt(c, 0x005BC6C0, 0x005BC9AC);  // 005BC9A7 call 0x005BC6C0
    c.ecx = R32(c.esp + 0x24u);  // 005BC9AC mov ecx, [esp+0x24]
    c.esp = c.esp + 0x20u;  // 005BC9B0 add esp, 0x20
    c.eax = 0u - c.eax;  // 005BC9B3 neg eax
    c.eax = c.eax != 0 ? 0xFFFFFFFFu : 0u;  // 005BC9B5 sbb eax, eax (the carry of the neg: the value was not 0)
    c.eax = c.eax & c.ecx;  // 005BC9B7 and eax, ecx
    c.esi = Pop(c);  // 005BC9B9 pop esi
    c.esp = c.esp + 0x8u;  // 005BC9BA add esp, 0x08
    return Ret(c);  // 005BC9BD ret
}

// BroLvl_gela_Event3MgHideTrigger (005E70F0): the event3_mg_hidetrigger entities read (Scr_GetArgStrings) and a thread started on each (0x922928, 0x92216C) (the same code as BroLvl_prologue_Event3MgHideTrigger, 0x0042D1A0, of PROLOGUE)
void BroLvl_gela_Event3MgHideTrigger(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005E70F0 push 0xFFFFFFFF
    Push(c, 0x351A26u);  // 005E70F2 push 0x351A26
    c.eax = R32(c.fs_base);  // 005E70F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005E70FD push eax
    W32(c.fs_base, c.esp);  // 005E70FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005E7105 sub esp, 0x10
    Push(c, c.ebx);  // 005E7108 push ebx
    c.ebx = 0u;  // 005E7109 xor ebx, ebx
    Push(c, c.esi);  // 005E710B push esi
    W32(c.esp + 0xCu, c.ebx);  // 005E710C mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 005E7110 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 005E7114 mov [esp+0x14], ebx
    Push(c, 0x80CB84u);  // 005E7118 push 0x80CB84
    c.ecx = c.esp + 0xCu;  // 005E711D lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.ebx);  // 005E7121 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x005E712A);  // 005E7125 call 0x0011EB50
    Push(c, c.ebx);  // 005E712A push ebx
    c.ecx = c.esp + 0x10u;  // 005E712B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005E712F push ecx
    c.eax = 0xD786B4Cu;  // 005E7130 mov eax, 0xD786B4C
    Push(c, c.eax);  // 005E7135 push eax
    c.edx = c.esp + 0x14u;  // 005E7136 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005E713A push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 005E713B mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x005E7145);  // 005E7140 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005E7145 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005E7148 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 005E714C mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x005E7155);  // 005E7150 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 005E7155 mov ecx, [esp+0x14]
    c.eax = 0u;  // 005E7159 xor eax, eax
    c.esi = 0u;  // 005E715B xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 005E715F setnle al
    if (c.eax == c.ebx) goto loc_005E71D1;  // 005E7164 jz 0x005E71D1
    Push(c, c.edi);  // 005E7166 push edi
loc_005E7167:
    if (c.esi < c.ecx) {  // 005E7169 jnb 0x005E7174
        c.eax = R32(c.esp + 0x10u);  // 005E716B mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 005E716F lea eax, [eax+esi*4]
        goto loc_005E718C;  // 005E7172 jmp 0x005E718C
    }
    c.eax = c.esi + 0x1u;  // 005E7174 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005E7177 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005E717A push ecx
    Push(c, c.eax);  // 005E717B push eax
    c.ecx = c.esp + 0x18u;  // 005E717C lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x005E7185);  // 005E7180 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 005E7185 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 005E7189 lea eax, [edx+esi*4]
loc_005E718C:
    c.edi = R32(c.eax);  // 005E718C mov edi, [eax]
    Push(c, 0xCu);  // 005E718E push 0x0C
    CallAt(c, R32(0x922928u), 0x005E7196);  // 005E7190 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E7196 add esp, 0x04
    if (c.eax != c.ebx) {  // 005E719B jz 0x005E71AF
        W32(c.eax, 0x7F5BA0u);  // 005E719D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5E39B0u);  // 005E71A3 mov dword ptr [eax+0x04], 0x5E39B0
        W32(c.eax + 0x8u, c.edi);  // 005E71AA mov [eax+0x08], edi
        goto loc_005E71B1;  // 005E71AD jmp 0x005E71B1
    }
    c.eax = 0u;  // 005E71AF xor eax, eax
loc_005E71B1:
    Push(c, c.ebx);  // 005E71B1 push ebx
    Push(c, c.eax);  // 005E71B2 push eax
    Push(c, c.edi);  // 005E71B3 push edi
    Push(c, c.ebx);  // 005E71B4 push ebx
    Push(c, c.ebx);  // 005E71B5 push ebx
    Push(c, c.ebx);  // 005E71B6 push ebx
    CallAt(c, R32(0x92216Cu), 0x005E71BD);  // 005E71B7 call [0x0092216C]
    c.ecx = R32(c.esp + 0x30u);  // 005E71BD mov ecx, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 005E71C1 add esp, 0x18
    c.esi = c.esi + 1u;  // 005E71C4 inc esi
    c.eax = 0u;  // 005E71C5 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005E71C9 setl al
    if (c.eax != c.ebx) goto loc_005E7167;  // 005E71CE jnz 0x005E7167
    c.edi = Pop(c);  // 005E71D0 pop edi
loc_005E71D1:
    c.eax = R32(c.esp + 0xCu);  // 005E71D1 mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 005E71D5 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 005E71D8 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 005E71E0 pop ebx
    if (ua != ub) {  // 005E71E1 jz 0x005E71EC
        Push(c, c.eax);  // 005E71E3 push eax
        CallAt(c, 0x002F5E10, 0x005E71E9);  // 005E71E4 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005E71E9 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 005E71EC mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 005E71F0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 005E71F7 add esp, 0x1C
    return Ret(c);  // 005E71FA ret
}

// BroLvl_gela_Event0WaterMortars (005E7D80): the texts artillery_water, pos_event00_mortar, stop mortars; calls HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, StringMap_Index_PROLOGUE_461120, ScriptString_SetText, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, Scr_StartThread_ent_arrent_f_f_str_hash_GELA, Scr_Free; an SEH frame (the same code as BroLvl_gela_Event0WaterMortars, 0x005E7720, of GELA)
void BroLvl_gela_Event0WaterMortars(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005E7D80 push 0xFFFFFFFF
    Push(c, 0x351AF1u);  // 005E7D82 push 0x351AF1
    c.eax = R32(c.fs_base);  // 005E7D87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005E7D8D push eax
    W32(c.fs_base, c.esp);  // 005E7D8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 005E7D95 sub esp, 0x24
    Push(c, c.ebx);  // 005E7D98 push ebx
    Push(c, c.esi);  // 005E7D99 push esi
    Push(c, c.edi);  // 005E7D9A push edi
    c.edi = R32(0x921EBCu);  // 005E7D9B mov edi, [0x00921EBC]
    c.eax = c.esp + 0xCu;  // 005E7DA1 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 005E7DA5 push eax
    c.ecx = c.esp + 0x14u;  // 005E7DA6 lea ecx, [esp+0x14]
    c.edi = c.edi + 0x690u;  // 005E7DAA add edi, 0x690
    Push(c, c.ecx);  // 005E7DB0 push ecx
    c.esi = 0x2C509C05u;  // 005E7DB1 mov esi, 0x2C509C05
    c.ecx = c.edi;  // 005E7DB6 mov ecx, edi
    W32(c.esp + 0x14u, c.esi);  // 005E7DB8 mov [esp+0x14], esi
    CallAt(c, 0x004B19E0, 0x005E7DC1);  // 005E7DBC call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 005E7DC1 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 005E7DC4 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 005E7DCA jnz 0x005E7DF9
        LoadSS(c, 0, R32(0x922EACu));  // 005E7DCC movss xmm0, dword ptr [0x00922EAC]
        c.eax = c.esp + 0x14u;  // 005E7DD4 lea eax, [esp+0x14]
        Push(c, c.eax);  // 005E7DD8 push eax
        c.ecx = c.esp + 0x20u;  // 005E7DD9 lea ecx, [esp+0x20]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005E7DDD movss [esp+0x14], xmm0
        c.edx = R32(c.esp + 0x14u);  // 005E7DE3 mov edx, [esp+0x14]
        Push(c, c.ecx);  // 005E7DE7 push ecx
        c.ecx = c.edi;  // 005E7DE8 mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 005E7DEA mov [esp+0x1C], esi
        W32(c.esp + 0x20u, c.edx);  // 005E7DEE mov [esp+0x20], edx
        CallAt(c, 0x004B2620, 0x005E7DF7);  // 005E7DF2 call 0x004B2620
        c.eax = R32(c.eax);  // 005E7DF7 mov eax, [eax]
    }
    c.xmm[0] = X86Xmm{};  // 005E7DF9 xorps xmm0, xmm0
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 005E7DFC movss [eax+0x0C], xmm0
    c.edi = R32(0x921EBCu);  // 005E7E01 mov edi, [0x00921EBC]
    c.edx = c.esp + 0x10u;  // 005E7E07 lea edx, [esp+0x10]
    Push(c, c.edx);  // 005E7E0B push edx
    c.eax = c.esp + 0x10u;  // 005E7E0C lea eax, [esp+0x10]
    c.edi = c.edi + 0x7A0u;  // 005E7E10 add edi, 0x7A0
    Push(c, c.eax);  // 005E7E16 push eax
    c.ecx = c.edi;  // 005E7E17 mov ecx, edi
    W32(c.esp + 0x18u, c.esi);  // 005E7E19 mov [esp+0x18], esi
    CallAt(c, 0x004B19E0, 0x005E7E22);  // 005E7E1D call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 005E7E22 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 005E7E25 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 005E7E2B jnz 0x005E7E5A
        LoadSS(c, 0, R32(0x922EACu));  // 005E7E2D movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 005E7E35 movss [esp+0x10], xmm0
        c.ecx = R32(c.esp + 0x10u);  // 005E7E3B mov ecx, [esp+0x10]
        c.edx = c.esp + 0x14u;  // 005E7E3F lea edx, [esp+0x14]
        Push(c, c.edx);  // 005E7E43 push edx
        c.eax = c.esp + 0x20u;  // 005E7E44 lea eax, [esp+0x20]
        W32(c.esp + 0x1Cu, c.ecx);  // 005E7E48 mov [esp+0x1C], ecx
        Push(c, c.eax);  // 005E7E4C push eax
        c.ecx = c.edi;  // 005E7E4D mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 005E7E4F mov [esp+0x1C], esi
        CallAt(c, 0x004B2620, 0x005E7E58);  // 005E7E53 call 0x004B2620
        c.eax = R32(c.eax);  // 005E7E58 mov eax, [eax]
    }
    c.xmm[0] = X86Xmm{};  // 005E7E5A xorps xmm0, xmm0
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 005E7E5D movss [eax+0x0C], xmm0
    c.edi = R32(0x921EBCu);  // 005E7E62 mov edi, [0x00921EBC]
    c.ecx = c.esp + 0x10u;  // 005E7E68 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005E7E6C push ecx
    c.edx = c.esp + 0x10u;  // 005E7E6D lea edx, [esp+0x10]
    c.edi = c.edi + 0x2E8u;  // 005E7E71 add edi, 0x2E8
    Push(c, c.edx);  // 005E7E77 push edx
    c.ecx = c.edi;  // 005E7E78 mov ecx, edi
    W32(c.esp + 0x18u, c.esi);  // 005E7E7A mov [esp+0x18], esi
    CallAt(c, 0x0045E6D0, 0x005E7E83);  // 005E7E7E call 0x0045E6D0
    c.eax = R32(c.edi + 0x8u);  // 005E7E83 mov eax, [edi+0x08]
    c.ecx = R32(c.esp + 0xCu);  // 005E7E86 mov ecx, [esp+0x0C]
    if (c.ecx == c.eax) {  // 005E7E8C jnz 0x005E7EAE
        c.eax = R32(0x922EC0u);  // 005E7E8E mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x14u;  // 005E7E93 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 005E7E97 push ecx
        c.edx = c.esp + 0x20u;  // 005E7E98 lea edx, [esp+0x20]
        Push(c, c.edx);  // 005E7E9C push edx
        c.ecx = c.edi;  // 005E7E9D mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 005E7E9F mov [esp+0x1C], esi
        W32(c.esp + 0x20u, c.eax);  // 005E7EA3 mov [esp+0x20], eax
        CallAt(c, 0x004608A0, 0x005E7EAC);  // 005E7EA7 call 0x004608A0
        c.ecx = R32(c.eax);  // 005E7EAC mov ecx, [eax]
    }
    c.eax = R32(c.esp + 0x40u);  // 005E7EAE mov eax, [esp+0x40]
    W32(c.esp + 0x40u, c.eax);  // 005E7EB2 mov [esp+0x40], eax
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 005E7EB6 movss xmm0, dword ptr [esp+0x40]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 005E7EC3 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 005E7EC7 jnp 0x005E7ED2
        c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 005E7EC9 cvttss2si edx, xmm0
        W32(c.ecx + 0xCu, c.edx);  // 005E7ECD mov [ecx+0x0C], edx
        goto loc_005E7EDA;  // 005E7ED0 jmp 0x005E7EDA
    }
    c.eax = R32(0x922EC0u);  // 005E7ED2 mov eax, [0x00922EC0]
    W32(c.ecx + 0xCu, c.eax);  // 005E7ED7 mov [ecx+0x0C], eax
loc_005E7EDA:
    c.edi = R32(0x921EBCu);  // 005E7EDA mov edi, [0x00921EBC]
    c.ecx = c.esp + 0x40u;  // 005E7EE0 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 005E7EE4 push ecx
    c.edx = c.esp + 0x14u;  // 005E7EE5 lea edx, [esp+0x14]
    c.edi = c.edi + 0x208u;  // 005E7EE9 add edi, 0x208
    Push(c, c.edx);  // 005E7EEF push edx
    c.ecx = c.edi;  // 005E7EF0 mov ecx, edi
    W32(c.esp + 0x48u, c.esi);  // 005E7EF2 mov [esp+0x48], esi
    CallAt(c, 0x0045E6D0, 0x005E7EFB);  // 005E7EF6 call 0x0045E6D0
    c.eax = R32(c.edi + 0x8u);  // 005E7EFB mov eax, [edi+0x08]
    c.ecx = R32(c.esp + 0x10u);  // 005E7EFE mov ecx, [esp+0x10]
    if (c.ecx == c.eax) {  // 005E7F04 jnz 0x005E7F26
        c.eax = R32(0x922EC0u);  // 005E7F06 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x14u;  // 005E7F0B lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 005E7F0F push ecx
        c.edx = c.esp + 0x20u;  // 005E7F10 lea edx, [esp+0x20]
        Push(c, c.edx);  // 005E7F14 push edx
        c.ecx = c.edi;  // 005E7F15 mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 005E7F17 mov [esp+0x1C], esi
        W32(c.esp + 0x20u, c.eax);  // 005E7F1B mov [esp+0x20], eax
        CallAt(c, 0x004608A0, 0x005E7F24);  // 005E7F1F call 0x004608A0
        c.ecx = R32(c.eax);  // 005E7F24 mov ecx, [eax]
    }
    c.eax = R32(c.esp + 0x44u);  // 005E7F26 mov eax, [esp+0x44]
    W32(c.esp + 0x40u, c.eax);  // 005E7F2A mov [esp+0x40], eax
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 005E7F2E movss xmm0, dword ptr [esp+0x40]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 005E7F3B lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 005E7F3F jnp 0x005E7F4A
        c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 005E7F41 cvttss2si edx, xmm0
        W32(c.ecx + 0xCu, c.edx);  // 005E7F45 mov [ecx+0x0C], edx
        goto loc_005E7F52;  // 005E7F48 jmp 0x005E7F52
    }
    c.eax = R32(0x922EC0u);  // 005E7F4A mov eax, [0x00922EC0]
    W32(c.ecx + 0xCu, c.eax);  // 005E7F4F mov [ecx+0x0C], eax
loc_005E7F52:
    c.edi = R32(0x921EBCu);  // 005E7F52 mov edi, [0x00921EBC]
    c.ecx = c.esp + 0x40u;  // 005E7F58 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 005E7F5C push ecx
    c.edx = c.esp + 0x48u;  // 005E7F5D lea edx, [esp+0x48]
    c.edi = c.edi + 0x71Cu;  // 005E7F61 add edi, 0x71C
    Push(c, c.edx);  // 005E7F67 push edx
    c.ecx = c.edi;  // 005E7F68 mov ecx, edi
    W32(c.esp + 0x48u, c.esi);  // 005E7F6A mov [esp+0x48], esi
    CallAt(c, 0x0045E6D0, 0x005E7F73);  // 005E7F6E call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 005E7F73 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x44u);  // 005E7F76 mov eax, [esp+0x44]
    if (c.eax == c.ecx) {  // 005E7F7C jnz 0x005E7F9E
        c.eax = R32(0x922EC0u);  // 005E7F7E mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x14u;  // 005E7F83 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 005E7F87 push ecx
        c.edx = c.esp + 0x20u;  // 005E7F88 lea edx, [esp+0x20]
        Push(c, c.edx);  // 005E7F8C push edx
        c.ecx = c.edi;  // 005E7F8D mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 005E7F8F mov [esp+0x1C], esi
        W32(c.esp + 0x20u, c.eax);  // 005E7F93 mov [esp+0x20], eax
        CallAt(c, 0x004608A0, 0x005E7F9C);  // 005E7F97 call 0x004608A0
        c.eax = R32(c.eax);  // 005E7F9C mov eax, [eax]
    }
    c.ebx = 0u;  // 005E7F9E xor ebx, ebx
    W32(c.eax + 0xCu, c.ebx);  // 005E7FA0 mov [eax+0x0C], ebx
    c.ecx = R32(0x921EBCu);  // 005E7FA3 mov ecx, [0x00921EBC]
    Push(c, 0x80A850u);  // 005E7FA9 push 0x80A850
    c.eax = c.esp + 0x44u;  // 005E7FAE lea eax, [esp+0x44]
    Push(c, c.eax);  // 005E7FB2 push eax
    c.ecx = c.ecx + 0x488u;  // 005E7FB3 add ecx, 0x488
    W32(c.esp + 0x48u, c.esi);  // 005E7FB9 mov [esp+0x48], esi
    CallAt(c, 0x00461120, 0x005E7FC2);  // 005E7FBD call 0x00461120
    c.ecx = c.eax;  // 005E7FC2 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005E7FC9);  // 005E7FC4 call 0x0011DD20
    W32(c.esp + 0x24u, c.ebx);  // 005E7FC9 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 005E7FCD mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 005E7FD1 mov [esp+0x2C], ebx
    Push(c, 0x80CBFCu);  // 005E7FD5 push 0x80CBFC
    c.ecx = c.esp + 0x44u;  // 005E7FDA lea ecx, [esp+0x44]
    W32(c.esp + 0x3Cu, c.ebx);  // 005E7FDE mov [esp+0x3C], ebx
    CallAt(c, 0x0011EB50, 0x005E7FE7);  // 005E7FE2 call 0x0011EB50
    Push(c, c.ebx);  // 005E7FE7 push ebx
    c.ecx = c.esp + 0x28u;  // 005E7FE8 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005E7FEC push ecx
    c.eax = 0x2D36ED4Eu;  // 005E7FED mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005E7FF2 push eax
    c.edx = c.esp + 0x4Cu;  // 005E7FF3 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 005E7FF7 push edx
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 005E7FF8 mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011F5D0, 0x005E8002);  // 005E7FFD call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005E8002 add esp, 0x10
    c.ecx = c.esp + 0x40u;  // 005E8005 lea ecx, [esp+0x40]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 005E8009 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x005E8012);  // 005E800D call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005E8012 mov eax, [0x00921EBC]
    if (c.eax != c.ebx) {  // 005E8019 jz 0x005E8020
        c.edi = c.eax + 0x4u;  // 005E801B lea edi, [eax+0x04]
        goto loc_005E8022;  // 005E801E jmp 0x005E8022
    }
    c.edi = 0u;  // 005E8020 xor edi, edi
loc_005E8022:
    Push(c, 0x808EE4u);  // 005E8022 push 0x808EE4
    c.ecx = c.esp + 0x10u;  // 005E8027 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005E8030);  // 005E802B call 0x0011EB50
    LoadSS(c, 0, R32(0x83EDB0u));  // 005E8030 movss xmm0, dword ptr [0x0083EDB0]
    c.ecx = c.esp + 0x40u;  // 005E8038 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 005E803C push ecx
    Push(c, c.eax);  // 005E803D push eax
    c.edx = c.esp + 0x4Cu;  // 005E803E lea edx, [esp+0x4C]
    Push(c, c.edx);  // 005E8042 push edx
    c.edx = R32(c.edi);  // 005E8043 mov edx, [edi]
    c.eax = c.esp + 0x1Cu;  // 005E8045 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005E8049 push eax
    c.ecx = c.esp + 0x34u;  // 005E804A lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 005E804E push ecx
    Push(c, c.ecx);  // 005E804F push ecx
    c.eax = c.esp;  // 005E8050 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005E8052 mov [esp+0x2C], esp
    Push(c, 0x173B80u);  // 005E8056 push 0x173B80
    Push(c, c.ebx);  // 005E805B push ebx
    Push(c, c.ebx);  // 005E805C push ebx
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 005E805D movss [esp+0x68], xmm0
    LoadSS(c, 0, R32(0x83EB98u));  // 005E8063 movss xmm0, dword ptr [0x0083EB98]
    Push(c, c.ebx);  // 005E806B push ebx
    Push(c, c.ebx);  // 005E806C push ebx
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 005E806D mov byte ptr [esp+0x64], 0x02
    W32(c.esp + 0x6Cu, c.esi);  // 005E8072 mov [esp+0x6C], esi
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005E8076 movss [esp+0x3C], xmm0
    W32(c.eax, c.edx);  // 005E807C mov [eax], edx
    CallAt(c, 0x00602AA0, 0x005E8083);  // 005E807E call 0x00602AA0
    c.esp = c.esp + 0x2Cu;  // 005E8083 add esp, 0x2C
    c.ecx = c.esp + 0xCu;  // 005E8086 lea ecx, [esp+0x0C]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 005E808A mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x005E8093);  // 005E808E call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 005E8093 mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 005E8099 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != ub) {  // 005E80A1 jz 0x005E80AC
        Push(c, c.eax);  // 005E80A3 push eax
        CallAt(c, 0x002F5E10, 0x005E80A9);  // 005E80A4 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005E80A9 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 005E80AC mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 005E80B0 pop edi
    c.esi = Pop(c);  // 005E80B1 pop esi
    W32(c.fs_base, c.ecx);  // 005E80B2 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005E80B9 pop ebx
    c.esp = c.esp + 0x30u;  // 005E80BA add esp, 0x30
    return Ret(c);  // 005E80BD ret
}

// BroLvl_gela_RegisterFourKeys (005EBD80): four keys of the level's map (HashMap_Index_PROLOGUE_4641E0) each found or inserted (HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2) (the same code as BroLvl_prologue_RegisterFourKeys, 0x0044FC20, of PROLOGUE)
void BroLvl_gela_RegisterFourKeys(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 005EBD80 sub esp, 0x10
    c.ecx = R32(0x921EBCu);  // 005EBD83 mov ecx, [0x00921EBC]
    Push(c, c.ebp);  // 005EBD89 push ebp
    Push(c, c.esi);  // 005EBD8A push esi
    Push(c, c.edi);  // 005EBD8B push edi
    c.eax = c.esp + 0xCu;  // 005EBD8C lea eax, [esp+0x0C]
    c.edi = 0x69888A9Fu;  // 005EBD90 mov edi, 0x69888A9F
    Push(c, c.eax);  // 005EBD95 push eax
    c.ecx = c.ecx + 0x19Cu;  // 005EBD96 add ecx, 0x19C
    W32(c.esp + 0x18u, c.edi);  // 005EBD9C mov [esp+0x18], edi
    W32(c.esp + 0x10u, 0xEE178CEAu);  // 005EBDA0 mov dword ptr [esp+0x10], 0xEE178CEA
    CallAt(c, 0x004641E0, 0x005EBDAD);  // 005EBDA8 call 0x004641E0
    c.ecx = c.esp + 0x14u;  // 005EBDAD lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005EBDB1 push ecx
    c.esi = c.eax;  // 005EBDB2 mov esi, eax
    c.edx = c.esp + 0x10u;  // 005EBDB4 lea edx, [esp+0x10]
    Push(c, c.edx);  // 005EBDB8 push edx
    c.ecx = c.esi;  // 005EBDB9 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005EBDC0);  // 005EBDBB call 0x0045E6D0
    c.eax = R32(c.esp + 0xCu);  // 005EBDC0 mov eax, [esp+0x0C]
    c.ecx = R32(c.esi + 0x8u);  // 005EBDC4 mov ecx, [esi+0x08]
    c.ebp = 0u;  // 005EBDC7 xor ebp, ebp
    if (c.eax == c.ecx) {  // 005EBDCB jnz 0x005EBDE8
        c.eax = c.esp + 0x14u;  // 005EBDCD lea eax, [esp+0x14]
        Push(c, c.eax);  // 005EBDD1 push eax
        c.ecx = c.esp + 0x10u;  // 005EBDD2 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 005EBDD6 push ecx
        c.ecx = c.esi;  // 005EBDD7 mov ecx, esi
        W32(c.esp + 0x1Cu, c.edi);  // 005EBDD9 mov [esp+0x1C], edi
        W32(c.esp + 0x20u, c.ebp);  // 005EBDDD mov [esp+0x20], ebp
        CallAt(c, 0x004608A0, 0x005EBDE6);  // 005EBDE1 call 0x004608A0
        c.eax = R32(c.eax);  // 005EBDE6 mov eax, [eax]
    }
    c.edx = R32(0x8C989Cu);  // 005EBDE8 mov edx, [0x008C989C]
    W32(c.eax + 0xCu, c.edx);  // 005EBDEE mov [eax+0x0C], edx
    c.ecx = R32(0x921EBCu);  // 005EBDF1 mov ecx, [0x00921EBC]
    c.eax = c.esp + 0x14u;  // 005EBDF7 lea eax, [esp+0x14]
    c.edi = 0x698F3D5Fu;  // 005EBDFB mov edi, 0x698F3D5F
    Push(c, c.eax);  // 005EBE00 push eax
    c.ecx = c.ecx + 0x19Cu;  // 005EBE01 add ecx, 0x19C
    W32(c.esp + 0x10u, c.edi);  // 005EBE07 mov [esp+0x10], edi
    W32(c.esp + 0x18u, 0xEE178CEAu);  // 005EBE0B mov dword ptr [esp+0x18], 0xEE178CEA
    CallAt(c, 0x004641E0, 0x005EBE18);  // 005EBE13 call 0x004641E0
    c.ecx = c.esp + 0xCu;  // 005EBE18 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005EBE1C push ecx
    c.esi = c.eax;  // 005EBE1D mov esi, eax
    c.edx = c.esp + 0x18u;  // 005EBE1F lea edx, [esp+0x18]
    Push(c, c.edx);  // 005EBE23 push edx
    c.ecx = c.esi;  // 005EBE24 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005EBE2B);  // 005EBE26 call 0x0045E6D0
    c.eax = R32(c.esp + 0x14u);  // 005EBE2B mov eax, [esp+0x14]
    if (c.eax == R32(c.esi + 0x8u)) {  // 005EBE32 jnz 0x005EBE4F
        c.eax = c.esp + 0x14u;  // 005EBE34 lea eax, [esp+0x14]
        Push(c, c.eax);  // 005EBE38 push eax
        c.ecx = c.esp + 0x10u;  // 005EBE39 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 005EBE3D push ecx
        c.ecx = c.esi;  // 005EBE3E mov ecx, esi
        W32(c.esp + 0x1Cu, c.edi);  // 005EBE40 mov [esp+0x1C], edi
        W32(c.esp + 0x20u, c.ebp);  // 005EBE44 mov [esp+0x20], ebp
        CallAt(c, 0x004608A0, 0x005EBE4D);  // 005EBE48 call 0x004608A0
        c.eax = R32(c.eax);  // 005EBE4D mov eax, [eax]
    }
    c.edx = R32(0x8C9890u);  // 005EBE4F mov edx, [0x008C9890]
    W32(c.eax + 0xCu, c.edx);  // 005EBE55 mov [eax+0x0C], edx
    c.ecx = R32(0x921EBCu);  // 005EBE58 mov ecx, [0x00921EBC]
    c.eax = c.esp + 0x14u;  // 005EBE5E lea eax, [esp+0x14]
    c.edi = 0xBFF89FDAu;  // 005EBE62 mov edi, 0xBFF89FDA
    Push(c, c.eax);  // 005EBE67 push eax
    c.ecx = c.ecx + 0x19Cu;  // 005EBE68 add ecx, 0x19C
    W32(c.esp + 0x10u, c.edi);  // 005EBE6E mov [esp+0x10], edi
    W32(c.esp + 0x18u, 0xF887FE53u);  // 005EBE72 mov dword ptr [esp+0x18], 0xF887FE53
    CallAt(c, 0x004641E0, 0x005EBE7F);  // 005EBE7A call 0x004641E0
    c.ecx = c.esp + 0xCu;  // 005EBE7F lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005EBE83 push ecx
    c.esi = c.eax;  // 005EBE84 mov esi, eax
    c.edx = c.esp + 0x18u;  // 005EBE86 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005EBE8A push edx
    c.ecx = c.esi;  // 005EBE8B mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005EBE92);  // 005EBE8D call 0x0045E6D0
    c.eax = R32(c.esp + 0x14u);  // 005EBE92 mov eax, [esp+0x14]
    if (c.eax == R32(c.esi + 0x8u)) {  // 005EBE99 jnz 0x005EBEB6
        c.eax = c.esp + 0x14u;  // 005EBE9B lea eax, [esp+0x14]
        Push(c, c.eax);  // 005EBE9F push eax
        c.ecx = c.esp + 0x10u;  // 005EBEA0 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 005EBEA4 push ecx
        c.ecx = c.esi;  // 005EBEA5 mov ecx, esi
        W32(c.esp + 0x1Cu, c.edi);  // 005EBEA7 mov [esp+0x1C], edi
        W32(c.esp + 0x20u, c.ebp);  // 005EBEAB mov [esp+0x20], ebp
        CallAt(c, 0x004608A0, 0x005EBEB4);  // 005EBEAF call 0x004608A0
        c.eax = R32(c.eax);  // 005EBEB4 mov eax, [eax]
    }
    c.edx = R32(0x8C986Cu);  // 005EBEB6 mov edx, [0x008C986C]
    W32(c.eax + 0xCu, c.edx);  // 005EBEBC mov [eax+0x0C], edx
    c.ecx = R32(0x921EBCu);  // 005EBEBF mov ecx, [0x00921EBC]
    c.eax = c.esp + 0x14u;  // 005EBEC5 lea eax, [esp+0x14]
    c.edi = 0xBFFF281Au;  // 005EBEC9 mov edi, 0xBFFF281A
    Push(c, c.eax);  // 005EBECE push eax
    c.ecx = c.ecx + 0x19Cu;  // 005EBECF add ecx, 0x19C
    W32(c.esp + 0x10u, c.edi);  // 005EBED5 mov [esp+0x10], edi
    W32(c.esp + 0x18u, 0xF887FE53u);  // 005EBED9 mov dword ptr [esp+0x18], 0xF887FE53
    CallAt(c, 0x004641E0, 0x005EBEE6);  // 005EBEE1 call 0x004641E0
    c.ecx = c.esp + 0xCu;  // 005EBEE6 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005EBEEA push ecx
    c.esi = c.eax;  // 005EBEEB mov esi, eax
    c.edx = c.esp + 0x18u;  // 005EBEED lea edx, [esp+0x18]
    Push(c, c.edx);  // 005EBEF1 push edx
    c.ecx = c.esi;  // 005EBEF2 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005EBEF9);  // 005EBEF4 call 0x0045E6D0
    c.eax = R32(c.esp + 0x14u);  // 005EBEF9 mov eax, [esp+0x14]
    if (c.eax == R32(c.esi + 0x8u)) {  // 005EBF00 jnz 0x005EBF2D
        c.eax = c.esp + 0x14u;  // 005EBF02 lea eax, [esp+0x14]
        Push(c, c.eax);  // 005EBF06 push eax
        c.ecx = c.esp + 0x10u;  // 005EBF07 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 005EBF0B push ecx
        c.ecx = c.esi;  // 005EBF0C mov ecx, esi
        W32(c.esp + 0x1Cu, c.edi);  // 005EBF0E mov [esp+0x1C], edi
        W32(c.esp + 0x20u, c.ebp);  // 005EBF12 mov [esp+0x20], ebp
        CallAt(c, 0x004608A0, 0x005EBF1B);  // 005EBF16 call 0x004608A0
        c.eax = R32(c.eax);  // 005EBF1B mov eax, [eax]
        c.edx = R32(0x8C9860u);  // 005EBF1D mov edx, [0x008C9860]
        c.edi = Pop(c);  // 005EBF23 pop edi
        c.esi = Pop(c);  // 005EBF24 pop esi
        W32(c.eax + 0xCu, c.edx);  // 005EBF25 mov [eax+0x0C], edx
        c.ebp = Pop(c);  // 005EBF28 pop ebp
        c.esp = c.esp + 0x10u;  // 005EBF29 add esp, 0x10
        return Ret(c);  // 005EBF2C ret
    }
    c.ecx = R32(0x8C9860u);  // 005EBF2D mov ecx, [0x008C9860]
    c.edi = Pop(c);  // 005EBF33 pop edi
    c.esi = Pop(c);  // 005EBF34 pop esi
    W32(c.eax + 0xCu, c.ecx);  // 005EBF35 mov [eax+0x0C], ecx
    c.ebp = Pop(c);  // 005EBF38 pop ebp
    c.esp = c.esp + 0x10u;  // 005EBF39 add esp, 0x10
    return Ret(c);  // 005EBF3C ret
}

// BroLvl_kasserine_RegisterKey5EC640_GELA (005EC640): keys of the level's map found or inserted; calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2 (the same code as BroLvl_kasserine_RegisterKey551380, 0x00551380, of KASSRINE)
void BroLvl_kasserine_RegisterKey5EC640_GELA(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 005EC640 sub esp, 0x10
    c.ecx = R32(0x921EBCu);  // 005EC643 mov ecx, [0x00921EBC]
    Push(c, c.esi);  // 005EC649 push esi
    Push(c, c.edi);  // 005EC64A push edi
    c.eax = c.esp + 0x8u;  // 005EC64B lea eax, [esp+0x08]
    c.edi = 0x7DAD15F6u;  // 005EC64F mov edi, 0x7DAD15F6
    Push(c, c.eax);  // 005EC654 push eax
    c.ecx = c.ecx + 0x19Cu;  // 005EC655 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 005EC65B mov [esp+0x14], edi
    W32(c.esp + 0xCu, 0x8F87C7Du);  // 005EC65F mov dword ptr [esp+0x0C], 0x8F87C7D
    CallAt(c, 0x004641E0, 0x005EC66C);  // 005EC667 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 005EC66C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005EC670 push ecx
    c.esi = c.eax;  // 005EC671 mov esi, eax
    c.edx = c.esp + 0xCu;  // 005EC673 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005EC677 push edx
    c.ecx = c.esi;  // 005EC678 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005EC67F);  // 005EC67A call 0x0045E6D0
    c.eax = R32(c.esp + 0x8u);  // 005EC67F mov eax, [esp+0x08]
    if (c.eax == R32(c.esi + 0x8u)) {  // 005EC686 jnz 0x005EC6A7
        c.eax = c.esp + 0x10u;  // 005EC688 lea eax, [esp+0x10]
        Push(c, c.eax);  // 005EC68C push eax
        c.ecx = c.esp + 0xCu;  // 005EC68D lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 005EC691 push ecx
        c.ecx = c.esi;  // 005EC692 mov ecx, esi
        W32(c.esp + 0x18u, c.edi);  // 005EC694 mov [esp+0x18], edi
        W32(c.esp + 0x1Cu, 0x0u);  // 005EC698 mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x005EC6A5);  // 005EC6A0 call 0x004608A0
        c.eax = R32(c.eax);  // 005EC6A5 mov eax, [eax]
    }
    c.edx = R32(0x8C9770u);  // 005EC6A7 mov edx, [0x008C9770]
    W32(c.eax + 0xCu, c.edx);  // 005EC6AD mov [eax+0x0C], edx
    c.ecx = R32(0x921EBCu);  // 005EC6B0 mov ecx, [0x00921EBC]
    c.eax = c.esp + 0x10u;  // 005EC6B6 lea eax, [esp+0x10]
    c.edi = 0xF3EE4001u;  // 005EC6BA mov edi, 0xF3EE4001
    Push(c, c.eax);  // 005EC6BF push eax
    c.ecx = c.ecx + 0x19Cu;  // 005EC6C0 add ecx, 0x19C
    W32(c.esp + 0xCu, c.edi);  // 005EC6C6 mov [esp+0x0C], edi
    W32(c.esp + 0x14u, 0x8F87C7Du);  // 005EC6CA mov dword ptr [esp+0x14], 0x8F87C7D
    CallAt(c, 0x004641E0, 0x005EC6D7);  // 005EC6D2 call 0x004641E0
    c.ecx = c.esp + 0x8u;  // 005EC6D7 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005EC6DB push ecx
    c.esi = c.eax;  // 005EC6DC mov esi, eax
    c.edx = c.esp + 0x14u;  // 005EC6DE lea edx, [esp+0x14]
    Push(c, c.edx);  // 005EC6E2 push edx
    c.ecx = c.esi;  // 005EC6E3 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005EC6EA);  // 005EC6E5 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 005EC6EA mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x8u)) {  // 005EC6F1 jnz 0x005EC712
        c.eax = c.esp + 0x10u;  // 005EC6F3 lea eax, [esp+0x10]
        Push(c, c.eax);  // 005EC6F7 push eax
        c.ecx = c.esp + 0xCu;  // 005EC6F8 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 005EC6FC push ecx
        c.ecx = c.esi;  // 005EC6FD mov ecx, esi
        W32(c.esp + 0x18u, c.edi);  // 005EC6FF mov [esp+0x18], edi
        W32(c.esp + 0x1Cu, 0x0u);  // 005EC703 mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x005EC710);  // 005EC70B call 0x004608A0
        c.eax = R32(c.eax);  // 005EC710 mov eax, [eax]
    }
    c.edx = R32(0x8C9764u);  // 005EC712 mov edx, [0x008C9764]
    W32(c.eax + 0xCu, c.edx);  // 005EC718 mov [eax+0x0C], edx
    c.ecx = R32(0x921EBCu);  // 005EC71B mov ecx, [0x00921EBC]
    c.eax = c.esp + 0x10u;  // 005EC721 lea eax, [esp+0x10]
    c.edi = 0x7D7DA3DFu;  // 005EC725 mov edi, 0x7D7DA3DF
    Push(c, c.eax);  // 005EC72A push eax
    c.ecx = c.ecx + 0x19Cu;  // 005EC72B add ecx, 0x19C
    W32(c.esp + 0xCu, c.edi);  // 005EC731 mov [esp+0x0C], edi
    W32(c.esp + 0x14u, 0x8F87C7Du);  // 005EC735 mov dword ptr [esp+0x14], 0x8F87C7D
    CallAt(c, 0x004641E0, 0x005EC742);  // 005EC73D call 0x004641E0
    c.ecx = c.esp + 0x8u;  // 005EC742 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005EC746 push ecx
    c.esi = c.eax;  // 005EC747 mov esi, eax
    c.edx = c.esp + 0x14u;  // 005EC749 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005EC74D push edx
    c.ecx = c.esi;  // 005EC74E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005EC755);  // 005EC750 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 005EC755 mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x8u)) {  // 005EC75C jnz 0x005EC78C
        c.eax = c.esp + 0x10u;  // 005EC75E lea eax, [esp+0x10]
        Push(c, c.eax);  // 005EC762 push eax
        c.ecx = c.esp + 0xCu;  // 005EC763 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 005EC767 push ecx
        c.ecx = c.esi;  // 005EC768 mov ecx, esi
        W32(c.esp + 0x18u, c.edi);  // 005EC76A mov [esp+0x18], edi
        W32(c.esp + 0x1Cu, 0x0u);  // 005EC76E mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x005EC77B);  // 005EC776 call 0x004608A0
        c.eax = R32(c.eax);  // 005EC77B mov eax, [eax]
        c.edx = R32(0x8C977Cu);  // 005EC77D mov edx, [0x008C977C]
        c.edi = Pop(c);  // 005EC783 pop edi
        W32(c.eax + 0xCu, c.edx);  // 005EC784 mov [eax+0x0C], edx
        c.esi = Pop(c);  // 005EC787 pop esi
        c.esp = c.esp + 0x10u;  // 005EC788 add esp, 0x10
        return Ret(c);  // 005EC78B ret
    }
    c.ecx = R32(0x8C977Cu);  // 005EC78C mov ecx, [0x008C977C]
    c.edi = Pop(c);  // 005EC792 pop edi
    W32(c.eax + 0xCu, c.ecx);  // 005EC793 mov [eax+0x0C], ecx
    c.esi = Pop(c);  // 005EC796 pop esi
    c.esp = c.esp + 0x10u;  // 005EC797 add esp, 0x10
    return Ret(c);  // 005EC79A ret
}

// BroLvl_kasserine_RegisterKey5EC7A0_GELA (005EC7A0): keys of the level's map found or inserted; calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2 (the same code as BroLvl_kasserine_RegisterKey551380, 0x00551380, of KASSRINE)
void BroLvl_kasserine_RegisterKey5EC7A0_GELA(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 005EC7A0 sub esp, 0x10
    c.ecx = R32(0x921EBCu);  // 005EC7A3 mov ecx, [0x00921EBC]
    Push(c, c.esi);  // 005EC7A9 push esi
    Push(c, c.edi);  // 005EC7AA push edi
    c.eax = c.esp + 0x8u;  // 005EC7AB lea eax, [esp+0x08]
    c.edi = 0x36C91AC2u;  // 005EC7AF mov edi, 0x36C91AC2
    Push(c, c.eax);  // 005EC7B4 push eax
    c.ecx = c.ecx + 0x19Cu;  // 005EC7B5 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 005EC7BB mov [esp+0x14], edi
    W32(c.esp + 0xCu, 0x86206119u);  // 005EC7BF mov dword ptr [esp+0x0C], 0x86206119
    CallAt(c, 0x004641E0, 0x005EC7CC);  // 005EC7C7 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 005EC7CC lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005EC7D0 push ecx
    c.esi = c.eax;  // 005EC7D1 mov esi, eax
    c.edx = c.esp + 0xCu;  // 005EC7D3 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005EC7D7 push edx
    c.ecx = c.esi;  // 005EC7D8 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005EC7DF);  // 005EC7DA call 0x0045E6D0
    c.eax = R32(c.esp + 0x8u);  // 005EC7DF mov eax, [esp+0x08]
    if (c.eax == R32(c.esi + 0x8u)) {  // 005EC7E6 jnz 0x005EC807
        c.eax = c.esp + 0x10u;  // 005EC7E8 lea eax, [esp+0x10]
        Push(c, c.eax);  // 005EC7EC push eax
        c.ecx = c.esp + 0xCu;  // 005EC7ED lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 005EC7F1 push ecx
        c.ecx = c.esi;  // 005EC7F2 mov ecx, esi
        W32(c.esp + 0x18u, c.edi);  // 005EC7F4 mov [esp+0x18], edi
        W32(c.esp + 0x1Cu, 0x0u);  // 005EC7F8 mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x005EC805);  // 005EC800 call 0x004608A0
        c.eax = R32(c.eax);  // 005EC805 mov eax, [eax]
    }
    c.edx = R32(0x8C9788u);  // 005EC807 mov edx, [0x008C9788]
    W32(c.eax + 0xCu, c.edx);  // 005EC80D mov [eax+0x0C], edx
    c.ecx = R32(0x921EBCu);  // 005EC810 mov ecx, [0x00921EBC]
    c.eax = c.esp + 0x10u;  // 005EC816 lea eax, [esp+0x10]
    c.edi = 0xD933DA87u;  // 005EC81A mov edi, 0xD933DA87
    Push(c, c.eax);  // 005EC81F push eax
    c.ecx = c.ecx + 0x19Cu;  // 005EC820 add ecx, 0x19C
    W32(c.esp + 0xCu, c.edi);  // 005EC826 mov [esp+0x0C], edi
    W32(c.esp + 0x14u, 0x86206119u);  // 005EC82A mov dword ptr [esp+0x14], 0x86206119
    CallAt(c, 0x004641E0, 0x005EC837);  // 005EC832 call 0x004641E0
    c.ecx = c.esp + 0x8u;  // 005EC837 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005EC83B push ecx
    c.esi = c.eax;  // 005EC83C mov esi, eax
    c.edx = c.esp + 0x14u;  // 005EC83E lea edx, [esp+0x14]
    Push(c, c.edx);  // 005EC842 push edx
    c.ecx = c.esi;  // 005EC843 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005EC84A);  // 005EC845 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 005EC84A mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x8u)) {  // 005EC851 jnz 0x005EC872
        c.eax = c.esp + 0x10u;  // 005EC853 lea eax, [esp+0x10]
        Push(c, c.eax);  // 005EC857 push eax
        c.ecx = c.esp + 0xCu;  // 005EC858 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 005EC85C push ecx
        c.ecx = c.esi;  // 005EC85D mov ecx, esi
        W32(c.esp + 0x18u, c.edi);  // 005EC85F mov [esp+0x18], edi
        W32(c.esp + 0x1Cu, 0x0u);  // 005EC863 mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x005EC870);  // 005EC86B call 0x004608A0
        c.eax = R32(c.eax);  // 005EC870 mov eax, [eax]
    }
    c.edx = R32(0x8C9794u);  // 005EC872 mov edx, [0x008C9794]
    W32(c.eax + 0xCu, c.edx);  // 005EC878 mov [eax+0x0C], edx
    c.ecx = R32(0x921EBCu);  // 005EC87B mov ecx, [0x00921EBC]
    c.eax = c.esp + 0x10u;  // 005EC881 lea eax, [esp+0x10]
    c.edi = 0x2D70ABC2u;  // 005EC885 mov edi, 0x2D70ABC2
    Push(c, c.eax);  // 005EC88A push eax
    c.ecx = c.ecx + 0x19Cu;  // 005EC88B add ecx, 0x19C
    W32(c.esp + 0xCu, c.edi);  // 005EC891 mov [esp+0x0C], edi
    W32(c.esp + 0x14u, 0x86206119u);  // 005EC895 mov dword ptr [esp+0x14], 0x86206119
    CallAt(c, 0x004641E0, 0x005EC8A2);  // 005EC89D call 0x004641E0
    c.ecx = c.esp + 0x8u;  // 005EC8A2 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005EC8A6 push ecx
    c.esi = c.eax;  // 005EC8A7 mov esi, eax
    c.edx = c.esp + 0x14u;  // 005EC8A9 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005EC8AD push edx
    c.ecx = c.esi;  // 005EC8AE mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005EC8B5);  // 005EC8B0 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 005EC8B5 mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x8u)) {  // 005EC8BC jnz 0x005EC8EC
        c.eax = c.esp + 0x10u;  // 005EC8BE lea eax, [esp+0x10]
        Push(c, c.eax);  // 005EC8C2 push eax
        c.ecx = c.esp + 0xCu;  // 005EC8C3 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 005EC8C7 push ecx
        c.ecx = c.esi;  // 005EC8C8 mov ecx, esi
        W32(c.esp + 0x18u, c.edi);  // 005EC8CA mov [esp+0x18], edi
        W32(c.esp + 0x1Cu, 0x0u);  // 005EC8CE mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x005EC8DB);  // 005EC8D6 call 0x004608A0
        c.eax = R32(c.eax);  // 005EC8DB mov eax, [eax]
        c.edx = R32(0x8C97A0u);  // 005EC8DD mov edx, [0x008C97A0]
        c.edi = Pop(c);  // 005EC8E3 pop edi
        W32(c.eax + 0xCu, c.edx);  // 005EC8E4 mov [eax+0x0C], edx
        c.esi = Pop(c);  // 005EC8E7 pop esi
        c.esp = c.esp + 0x10u;  // 005EC8E8 add esp, 0x10
        return Ret(c);  // 005EC8EB ret
    }
    c.ecx = R32(0x8C97A0u);  // 005EC8EC mov ecx, [0x008C97A0]
    c.edi = Pop(c);  // 005EC8F2 pop edi
    W32(c.eax + 0xCu, c.ecx);  // 005EC8F3 mov [eax+0x0C], ecx
    c.esi = Pop(c);  // 005EC8F6 pop esi
    c.esp = c.esp + 0x10u;  // 005EC8F7 add esp, 0x10
    return Ret(c);  // 005EC8FA ret
}

// BroLvl_kasserine_RegisterKey5EC900_GELA (005EC900): keys of the level's map found or inserted; calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2 (the same code as BroLvl_kasserine_RegisterKey551380, 0x00551380, of KASSRINE)
void BroLvl_kasserine_RegisterKey5EC900_GELA(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 005EC900 sub esp, 0x10
    c.ecx = R32(0x921EBCu);  // 005EC903 mov ecx, [0x00921EBC]
    Push(c, c.esi);  // 005EC909 push esi
    Push(c, c.edi);  // 005EC90A push edi
    c.eax = c.esp + 0x8u;  // 005EC90B lea eax, [esp+0x08]
    c.edi = 0x38F9FCCBu;  // 005EC90F mov edi, 0x38F9FCCB
    Push(c, c.eax);  // 005EC914 push eax
    c.ecx = c.ecx + 0x19Cu;  // 005EC915 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 005EC91B mov [esp+0x14], edi
    W32(c.esp + 0xCu, 0x8620611Au);  // 005EC91F mov dword ptr [esp+0x0C], 0x8620611A
    CallAt(c, 0x004641E0, 0x005EC92C);  // 005EC927 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 005EC92C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005EC930 push ecx
    c.esi = c.eax;  // 005EC931 mov esi, eax
    c.edx = c.esp + 0xCu;  // 005EC933 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005EC937 push edx
    c.ecx = c.esi;  // 005EC938 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005EC93F);  // 005EC93A call 0x0045E6D0
    c.eax = R32(c.esp + 0x8u);  // 005EC93F mov eax, [esp+0x08]
    if (c.eax == R32(c.esi + 0x8u)) {  // 005EC946 jnz 0x005EC967
        c.eax = c.esp + 0x10u;  // 005EC948 lea eax, [esp+0x10]
        Push(c, c.eax);  // 005EC94C push eax
        c.ecx = c.esp + 0xCu;  // 005EC94D lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 005EC951 push ecx
        c.ecx = c.esi;  // 005EC952 mov ecx, esi
        W32(c.esp + 0x18u, c.edi);  // 005EC954 mov [esp+0x18], edi
        W32(c.esp + 0x1Cu, 0x0u);  // 005EC958 mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x005EC965);  // 005EC960 call 0x004608A0
        c.eax = R32(c.eax);  // 005EC965 mov eax, [eax]
    }
    c.edx = R32(0x8C97ACu);  // 005EC967 mov edx, [0x008C97AC]
    W32(c.eax + 0xCu, c.edx);  // 005EC96D mov [eax+0x0C], edx
    c.ecx = R32(0x921EBCu);  // 005EC970 mov ecx, [0x00921EBC]
    c.eax = c.esp + 0x10u;  // 005EC976 lea eax, [esp+0x10]
    c.edi = 0x1933DA87u;  // 005EC97A mov edi, 0x1933DA87
    Push(c, c.eax);  // 005EC97F push eax
    c.ecx = c.ecx + 0x19Cu;  // 005EC980 add ecx, 0x19C
    W32(c.esp + 0xCu, c.edi);  // 005EC986 mov [esp+0x0C], edi
    W32(c.esp + 0x14u, 0x8620611Au);  // 005EC98A mov dword ptr [esp+0x14], 0x8620611A
    CallAt(c, 0x004641E0, 0x005EC997);  // 005EC992 call 0x004641E0
    c.ecx = c.esp + 0x8u;  // 005EC997 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005EC99B push ecx
    c.esi = c.eax;  // 005EC99C mov esi, eax
    c.edx = c.esp + 0x14u;  // 005EC99E lea edx, [esp+0x14]
    Push(c, c.edx);  // 005EC9A2 push edx
    c.ecx = c.esi;  // 005EC9A3 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005EC9AA);  // 005EC9A5 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 005EC9AA mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x8u)) {  // 005EC9B1 jnz 0x005EC9D2
        c.eax = c.esp + 0x10u;  // 005EC9B3 lea eax, [esp+0x10]
        Push(c, c.eax);  // 005EC9B7 push eax
        c.ecx = c.esp + 0xCu;  // 005EC9B8 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 005EC9BC push ecx
        c.ecx = c.esi;  // 005EC9BD mov ecx, esi
        W32(c.esp + 0x18u, c.edi);  // 005EC9BF mov [esp+0x18], edi
        W32(c.esp + 0x1Cu, 0x0u);  // 005EC9C3 mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x005EC9D0);  // 005EC9CB call 0x004608A0
        c.eax = R32(c.eax);  // 005EC9D0 mov eax, [eax]
    }
    c.edx = R32(0x8C97B8u);  // 005EC9D2 mov edx, [0x008C97B8]
    W32(c.eax + 0xCu, c.edx);  // 005EC9D8 mov [eax+0x0C], edx
    c.ecx = R32(0x921EBCu);  // 005EC9DB mov ecx, [0x00921EBC]
    c.eax = c.esp + 0x10u;  // 005EC9E1 lea eax, [esp+0x10]
    c.edi = 0x2D70A8C2u;  // 005EC9E5 mov edi, 0x2D70A8C2
    Push(c, c.eax);  // 005EC9EA push eax
    c.ecx = c.ecx + 0x19Cu;  // 005EC9EB add ecx, 0x19C
    W32(c.esp + 0xCu, c.edi);  // 005EC9F1 mov [esp+0x0C], edi
    W32(c.esp + 0x14u, 0x8620611Au);  // 005EC9F5 mov dword ptr [esp+0x14], 0x8620611A
    CallAt(c, 0x004641E0, 0x005ECA02);  // 005EC9FD call 0x004641E0
    c.ecx = c.esp + 0x8u;  // 005ECA02 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005ECA06 push ecx
    c.esi = c.eax;  // 005ECA07 mov esi, eax
    c.edx = c.esp + 0x14u;  // 005ECA09 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005ECA0D push edx
    c.ecx = c.esi;  // 005ECA0E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005ECA15);  // 005ECA10 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 005ECA15 mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x8u)) {  // 005ECA1C jnz 0x005ECA4C
        c.eax = c.esp + 0x10u;  // 005ECA1E lea eax, [esp+0x10]
        Push(c, c.eax);  // 005ECA22 push eax
        c.ecx = c.esp + 0xCu;  // 005ECA23 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 005ECA27 push ecx
        c.ecx = c.esi;  // 005ECA28 mov ecx, esi
        W32(c.esp + 0x18u, c.edi);  // 005ECA2A mov [esp+0x18], edi
        W32(c.esp + 0x1Cu, 0x0u);  // 005ECA2E mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x005ECA3B);  // 005ECA36 call 0x004608A0
        c.eax = R32(c.eax);  // 005ECA3B mov eax, [eax]
        c.edx = R32(0x8C97C4u);  // 005ECA3D mov edx, [0x008C97C4]
        c.edi = Pop(c);  // 005ECA43 pop edi
        W32(c.eax + 0xCu, c.edx);  // 005ECA44 mov [eax+0x0C], edx
        c.esi = Pop(c);  // 005ECA47 pop esi
        c.esp = c.esp + 0x10u;  // 005ECA48 add esp, 0x10
        return Ret(c);  // 005ECA4B ret
    }
    c.ecx = R32(0x8C97C4u);  // 005ECA4C mov ecx, [0x008C97C4]
    c.edi = Pop(c);  // 005ECA52 pop edi
    W32(c.eax + 0xCu, c.ecx);  // 005ECA53 mov [eax+0x0C], ecx
    c.esi = Pop(c);  // 005ECA56 pop esi
    c.esp = c.esp + 0x10u;  // 005ECA57 add esp, 0x10
    return Ret(c);  // 005ECA5A ret
}

// BroLvl_kasserine_RegisterKey5ECA60_GELA (005ECA60): keys of the level's map found or inserted; calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2 (the same code as BroLvl_kasserine_RegisterKey551380, 0x00551380, of KASSRINE)
void BroLvl_kasserine_RegisterKey5ECA60_GELA(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 005ECA60 sub esp, 0x10
    c.ecx = R32(0x921EBCu);  // 005ECA63 mov ecx, [0x00921EBC]
    Push(c, c.esi);  // 005ECA69 push esi
    Push(c, c.edi);  // 005ECA6A push edi
    c.eax = c.esp + 0x8u;  // 005ECA6B lea eax, [esp+0x08]
    c.edi = 0x38F9FCC3u;  // 005ECA6F mov edi, 0x38F9FCC3
    Push(c, c.eax);  // 005ECA74 push eax
    c.ecx = c.ecx + 0x19Cu;  // 005ECA75 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 005ECA7B mov [esp+0x14], edi
    W32(c.esp + 0xCu, 0x8620611Bu);  // 005ECA7F mov dword ptr [esp+0x0C], 0x8620611B
    CallAt(c, 0x004641E0, 0x005ECA8C);  // 005ECA87 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 005ECA8C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005ECA90 push ecx
    c.esi = c.eax;  // 005ECA91 mov esi, eax
    c.edx = c.esp + 0xCu;  // 005ECA93 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005ECA97 push edx
    c.ecx = c.esi;  // 005ECA98 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005ECA9F);  // 005ECA9A call 0x0045E6D0
    c.eax = R32(c.esp + 0x8u);  // 005ECA9F mov eax, [esp+0x08]
    if (c.eax == R32(c.esi + 0x8u)) {  // 005ECAA6 jnz 0x005ECAC7
        c.eax = c.esp + 0x10u;  // 005ECAA8 lea eax, [esp+0x10]
        Push(c, c.eax);  // 005ECAAC push eax
        c.ecx = c.esp + 0xCu;  // 005ECAAD lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 005ECAB1 push ecx
        c.ecx = c.esi;  // 005ECAB2 mov ecx, esi
        W32(c.esp + 0x18u, c.edi);  // 005ECAB4 mov [esp+0x18], edi
        W32(c.esp + 0x1Cu, 0x0u);  // 005ECAB8 mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x005ECAC5);  // 005ECAC0 call 0x004608A0
        c.eax = R32(c.eax);  // 005ECAC5 mov eax, [eax]
    }
    c.edx = R32(0x8C97D0u);  // 005ECAC7 mov edx, [0x008C97D0]
    W32(c.eax + 0xCu, c.edx);  // 005ECACD mov [eax+0x0C], edx
    c.ecx = R32(0x921EBCu);  // 005ECAD0 mov ecx, [0x00921EBC]
    c.eax = c.esp + 0x10u;  // 005ECAD6 lea eax, [esp+0x10]
    c.edi = 0x5933DA87u;  // 005ECADA mov edi, 0x5933DA87
    Push(c, c.eax);  // 005ECADF push eax
    c.ecx = c.ecx + 0x19Cu;  // 005ECAE0 add ecx, 0x19C
    W32(c.esp + 0xCu, c.edi);  // 005ECAE6 mov [esp+0x0C], edi
    W32(c.esp + 0x14u, 0x8620611Bu);  // 005ECAEA mov dword ptr [esp+0x14], 0x8620611B
    CallAt(c, 0x004641E0, 0x005ECAF7);  // 005ECAF2 call 0x004641E0
    c.ecx = c.esp + 0x8u;  // 005ECAF7 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005ECAFB push ecx
    c.esi = c.eax;  // 005ECAFC mov esi, eax
    c.edx = c.esp + 0x14u;  // 005ECAFE lea edx, [esp+0x14]
    Push(c, c.edx);  // 005ECB02 push edx
    c.ecx = c.esi;  // 005ECB03 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005ECB0A);  // 005ECB05 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 005ECB0A mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x8u)) {  // 005ECB11 jnz 0x005ECB32
        c.eax = c.esp + 0x10u;  // 005ECB13 lea eax, [esp+0x10]
        Push(c, c.eax);  // 005ECB17 push eax
        c.ecx = c.esp + 0xCu;  // 005ECB18 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 005ECB1C push ecx
        c.ecx = c.esi;  // 005ECB1D mov ecx, esi
        W32(c.esp + 0x18u, c.edi);  // 005ECB1F mov [esp+0x18], edi
        W32(c.esp + 0x1Cu, 0x0u);  // 005ECB23 mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x005ECB30);  // 005ECB2B call 0x004608A0
        c.eax = R32(c.eax);  // 005ECB30 mov eax, [eax]
    }
    c.edx = R32(0x8C97DCu);  // 005ECB32 mov edx, [0x008C97DC]
    W32(c.eax + 0xCu, c.edx);  // 005ECB38 mov [eax+0x0C], edx
    c.ecx = R32(0x921EBCu);  // 005ECB3B mov ecx, [0x00921EBC]
    c.eax = c.esp + 0x10u;  // 005ECB41 lea eax, [esp+0x10]
    c.edi = 0x2D70A9C2u;  // 005ECB45 mov edi, 0x2D70A9C2
    Push(c, c.eax);  // 005ECB4A push eax
    c.ecx = c.ecx + 0x19Cu;  // 005ECB4B add ecx, 0x19C
    W32(c.esp + 0xCu, c.edi);  // 005ECB51 mov [esp+0x0C], edi
    W32(c.esp + 0x14u, 0x8620611Bu);  // 005ECB55 mov dword ptr [esp+0x14], 0x8620611B
    CallAt(c, 0x004641E0, 0x005ECB62);  // 005ECB5D call 0x004641E0
    c.ecx = c.esp + 0x8u;  // 005ECB62 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005ECB66 push ecx
    c.esi = c.eax;  // 005ECB67 mov esi, eax
    c.edx = c.esp + 0x14u;  // 005ECB69 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005ECB6D push edx
    c.ecx = c.esi;  // 005ECB6E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005ECB75);  // 005ECB70 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 005ECB75 mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x8u)) {  // 005ECB7C jnz 0x005ECBAC
        c.eax = c.esp + 0x10u;  // 005ECB7E lea eax, [esp+0x10]
        Push(c, c.eax);  // 005ECB82 push eax
        c.ecx = c.esp + 0xCu;  // 005ECB83 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 005ECB87 push ecx
        c.ecx = c.esi;  // 005ECB88 mov ecx, esi
        W32(c.esp + 0x18u, c.edi);  // 005ECB8A mov [esp+0x18], edi
        W32(c.esp + 0x1Cu, 0x0u);  // 005ECB8E mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x005ECB9B);  // 005ECB96 call 0x004608A0
        c.eax = R32(c.eax);  // 005ECB9B mov eax, [eax]
        c.edx = R32(0x8C97E8u);  // 005ECB9D mov edx, [0x008C97E8]
        c.edi = Pop(c);  // 005ECBA3 pop edi
        W32(c.eax + 0xCu, c.edx);  // 005ECBA4 mov [eax+0x0C], edx
        c.esi = Pop(c);  // 005ECBA7 pop esi
        c.esp = c.esp + 0x10u;  // 005ECBA8 add esp, 0x10
        return Ret(c);  // 005ECBAB ret
    }
    c.ecx = R32(0x8C97E8u);  // 005ECBAC mov ecx, [0x008C97E8]
    c.edi = Pop(c);  // 005ECBB2 pop edi
    W32(c.eax + 0xCu, c.ecx);  // 005ECBB3 mov [eax+0x0C], ecx
    c.esi = Pop(c);  // 005ECBB6 pop esi
    c.esp = c.esp + 0x10u;  // 005ECBB7 add esp, 0x10
    return Ret(c);  // 005ECBBA ret
}

// BroLvl_kasserine_RegisterKey5ECBC0_GELA (005ECBC0): keys of the level's map found or inserted; calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2 (the same code as BroLvl_kasserine_RegisterKey551380, 0x00551380, of KASSRINE)
void BroLvl_kasserine_RegisterKey5ECBC0_GELA(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 005ECBC0 sub esp, 0x10
    c.ecx = R32(0x921EBCu);  // 005ECBC3 mov ecx, [0x00921EBC]
    Push(c, c.esi);  // 005ECBC9 push esi
    Push(c, c.edi);  // 005ECBCA push edi
    c.eax = c.esp + 0x8u;  // 005ECBCB lea eax, [esp+0x08]
    c.edi = 0x38F9FCFBu;  // 005ECBCF mov edi, 0x38F9FCFB
    Push(c, c.eax);  // 005ECBD4 push eax
    c.ecx = c.ecx + 0x19Cu;  // 005ECBD5 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 005ECBDB mov [esp+0x14], edi
    W32(c.esp + 0xCu, 0x8620611Cu);  // 005ECBDF mov dword ptr [esp+0x0C], 0x8620611C
    CallAt(c, 0x004641E0, 0x005ECBEC);  // 005ECBE7 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 005ECBEC lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005ECBF0 push ecx
    c.esi = c.eax;  // 005ECBF1 mov esi, eax
    c.edx = c.esp + 0xCu;  // 005ECBF3 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005ECBF7 push edx
    c.ecx = c.esi;  // 005ECBF8 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005ECBFF);  // 005ECBFA call 0x0045E6D0
    c.eax = R32(c.esp + 0x8u);  // 005ECBFF mov eax, [esp+0x08]
    if (c.eax == R32(c.esi + 0x8u)) {  // 005ECC06 jnz 0x005ECC27
        c.eax = c.esp + 0x10u;  // 005ECC08 lea eax, [esp+0x10]
        Push(c, c.eax);  // 005ECC0C push eax
        c.ecx = c.esp + 0xCu;  // 005ECC0D lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 005ECC11 push ecx
        c.ecx = c.esi;  // 005ECC12 mov ecx, esi
        W32(c.esp + 0x18u, c.edi);  // 005ECC14 mov [esp+0x18], edi
        W32(c.esp + 0x1Cu, 0x0u);  // 005ECC18 mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x005ECC25);  // 005ECC20 call 0x004608A0
        c.eax = R32(c.eax);  // 005ECC25 mov eax, [eax]
    }
    c.edx = R32(0x8C97F4u);  // 005ECC27 mov edx, [0x008C97F4]
    W32(c.eax + 0xCu, c.edx);  // 005ECC2D mov [eax+0x0C], edx
    c.ecx = R32(0x921EBCu);  // 005ECC30 mov ecx, [0x00921EBC]
    c.eax = c.esp + 0x10u;  // 005ECC36 lea eax, [esp+0x10]
    c.edi = 0x9933DA86u;  // 005ECC3A mov edi, 0x9933DA86
    Push(c, c.eax);  // 005ECC3F push eax
    c.ecx = c.ecx + 0x19Cu;  // 005ECC40 add ecx, 0x19C
    W32(c.esp + 0xCu, c.edi);  // 005ECC46 mov [esp+0x0C], edi
    W32(c.esp + 0x14u, 0x8620611Cu);  // 005ECC4A mov dword ptr [esp+0x14], 0x8620611C
    CallAt(c, 0x004641E0, 0x005ECC57);  // 005ECC52 call 0x004641E0
    c.ecx = c.esp + 0x8u;  // 005ECC57 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005ECC5B push ecx
    c.esi = c.eax;  // 005ECC5C mov esi, eax
    c.edx = c.esp + 0x14u;  // 005ECC5E lea edx, [esp+0x14]
    Push(c, c.edx);  // 005ECC62 push edx
    c.ecx = c.esi;  // 005ECC63 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005ECC6A);  // 005ECC65 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 005ECC6A mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x8u)) {  // 005ECC71 jnz 0x005ECC92
        c.eax = c.esp + 0x10u;  // 005ECC73 lea eax, [esp+0x10]
        Push(c, c.eax);  // 005ECC77 push eax
        c.ecx = c.esp + 0xCu;  // 005ECC78 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 005ECC7C push ecx
        c.ecx = c.esi;  // 005ECC7D mov ecx, esi
        W32(c.esp + 0x18u, c.edi);  // 005ECC7F mov [esp+0x18], edi
        W32(c.esp + 0x1Cu, 0x0u);  // 005ECC83 mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x005ECC90);  // 005ECC8B call 0x004608A0
        c.eax = R32(c.eax);  // 005ECC90 mov eax, [eax]
    }
    c.edx = R32(0x8C9800u);  // 005ECC92 mov edx, [0x008C9800]
    W32(c.eax + 0xCu, c.edx);  // 005ECC98 mov [eax+0x0C], edx
    c.ecx = R32(0x921EBCu);  // 005ECC9B mov ecx, [0x00921EBC]
    c.eax = c.esp + 0x10u;  // 005ECCA1 lea eax, [esp+0x10]
    c.edi = 0x2D70AEC2u;  // 005ECCA5 mov edi, 0x2D70AEC2
    Push(c, c.eax);  // 005ECCAA push eax
    c.ecx = c.ecx + 0x19Cu;  // 005ECCAB add ecx, 0x19C
    W32(c.esp + 0xCu, c.edi);  // 005ECCB1 mov [esp+0x0C], edi
    W32(c.esp + 0x14u, 0x8620611Cu);  // 005ECCB5 mov dword ptr [esp+0x14], 0x8620611C
    CallAt(c, 0x004641E0, 0x005ECCC2);  // 005ECCBD call 0x004641E0
    c.ecx = c.esp + 0x8u;  // 005ECCC2 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005ECCC6 push ecx
    c.esi = c.eax;  // 005ECCC7 mov esi, eax
    c.edx = c.esp + 0x14u;  // 005ECCC9 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005ECCCD push edx
    c.ecx = c.esi;  // 005ECCCE mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005ECCD5);  // 005ECCD0 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 005ECCD5 mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x8u)) {  // 005ECCDC jnz 0x005ECD0C
        c.eax = c.esp + 0x10u;  // 005ECCDE lea eax, [esp+0x10]
        Push(c, c.eax);  // 005ECCE2 push eax
        c.ecx = c.esp + 0xCu;  // 005ECCE3 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 005ECCE7 push ecx
        c.ecx = c.esi;  // 005ECCE8 mov ecx, esi
        W32(c.esp + 0x18u, c.edi);  // 005ECCEA mov [esp+0x18], edi
        W32(c.esp + 0x1Cu, 0x0u);  // 005ECCEE mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x005ECCFB);  // 005ECCF6 call 0x004608A0
        c.eax = R32(c.eax);  // 005ECCFB mov eax, [eax]
        c.edx = R32(0x8C980Cu);  // 005ECCFD mov edx, [0x008C980C]
        c.edi = Pop(c);  // 005ECD03 pop edi
        W32(c.eax + 0xCu, c.edx);  // 005ECD04 mov [eax+0x0C], edx
        c.esi = Pop(c);  // 005ECD07 pop esi
        c.esp = c.esp + 0x10u;  // 005ECD08 add esp, 0x10
        return Ret(c);  // 005ECD0B ret
    }
    c.ecx = R32(0x8C980Cu);  // 005ECD0C mov ecx, [0x008C980C]
    c.edi = Pop(c);  // 005ECD12 pop edi
    W32(c.eax + 0xCu, c.ecx);  // 005ECD13 mov [eax+0x0C], ecx
    c.esi = Pop(c);  // 005ECD16 pop esi
    c.esp = c.esp + 0x10u;  // 005ECD17 add esp, 0x10
    return Ret(c);  // 005ECD1A ret
}

// BroLvl_gela_SetKeyField_BEE60 (005C2840): a piece of FUN_004bed20 (+0x140); a key table field of the entity set (ScriptKeyTable_Find, KeyTable_Set); calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set (the same code as BroLvl_tunisia_SetKeyField_BEE60, 0x004BEE60, of TUNISIA)
void BroLvl_gela_SetKeyField_BEE60(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 005C2840 mov eax, [esp+0x04]
    Push(c, c.esi);  // 005C2844 push esi
    Push(c, c.eax);  // 005C2845 push eax
    CallAt(c, 0x0011DB20, 0x005C284B);  // 005C2846 call 0x0011DB20
    c.esi = c.eax;  // 005C284B mov esi, eax
    c.esp = c.esp + 0x4u;  // 005C284D add esp, 0x04
    if (c.esi == 0) {  // 005C2852 jnz 0x005C2859
        c.esi = 0x922E94u;  // 005C2854 mov esi, 0x922E94
    }
    Push(c, 0x4F6B3C6u);  // 005C2859 push 0x4F6B3C6
    c.ecx = c.esi;  // 005C285E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005C2865);  // 005C2860 call 0x0011DB70
    if (c.eax == 0) {  // 005C2867 jnz 0x005C2876
        Push(c, c.eax);  // 005C2869 push eax
        Push(c, 0x4F6B3C6u);  // 005C286A push 0x4F6B3C6
        c.ecx = c.esi;  // 005C286F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005C2876);  // 005C2871 call 0x0011EA10
    }
    c.esi = Pop(c);  // 005C2876 pop esi
    return Ret(c);  // 005C2877 ret
}

// BroLvl_gela_SetKeyField_BEE60_5C2880 (005C2880): a piece of FUN_004bed20 (+0x140); a key table field of the entity set (ScriptKeyTable_Find, KeyTable_Set); calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set (the same code as BroLvl_tunisia_SetKeyField_BEE60, 0x004BEE60, of TUNISIA)
void BroLvl_gela_SetKeyField_BEE60_5C2880(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 005C2880 mov eax, [esp+0x04]
    Push(c, c.esi);  // 005C2884 push esi
    Push(c, c.eax);  // 005C2885 push eax
    CallAt(c, 0x0011DB20, 0x005C288B);  // 005C2886 call 0x0011DB20
    c.esi = c.eax;  // 005C288B mov esi, eax
    c.esp = c.esp + 0x4u;  // 005C288D add esp, 0x04
    if (c.esi == 0) {  // 005C2892 jnz 0x005C2899
        c.esi = 0x922E94u;  // 005C2894 mov esi, 0x922E94
    }
    Push(c, 0xCF5A61C0u);  // 005C2899 push 0xCF5A61C0
    c.ecx = c.esi;  // 005C289E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005C28A5);  // 005C28A0 call 0x0011DB70
    if (c.eax == 0) {  // 005C28A7 jnz 0x005C28B6
        Push(c, c.eax);  // 005C28A9 push eax
        Push(c, 0xCF5A61C0u);  // 005C28AA push 0xCF5A61C0
        c.ecx = c.esi;  // 005C28AF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005C28B6);  // 005C28B1 call 0x0011EA10
    }
    c.esi = Pop(c);  // 005C28B6 pop esi
    return Ret(c);  // 005C28B7 ret
}

// LevelScript_liberator_CallFunctionByHash_GELA (005C6BA0): calls Scr_AddThreadImport, Scr_StartThread_ent_ent_i_PROLOGUE, Scr_StartThread_ent_i_ent_PROLOGUE, Scr_StartThread_ent_ent_PROLOGUE (the same code as LevelScript_liberator_CallFunctionByHash, 0x00574850, of LIBEATOR)
void LevelScript_liberator_CallFunctionByHash_GELA(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 005C6BA0 mov eax, [esp+0x04]
    if (c.eax <= 0x75B21E35u) {  // 005C6BA9 jnbe 0x005C6D49
        if (c.eax != 0x75B21E35u) {  // 005C6BAF jz 0x005C6D28
            if (c.eax <= 0x37332270u) {  // 005C6BBA jnbe 0x005C6CA1
                if (c.eax != 0x37332270u) {  // 005C6BC0 jz 0x005C6C94
                    if (c.eax <= 0x515C11Cu) {  // 005C6BCB jnbe 0x005C6C26
                        if (c.eax != 0x515C11Cu) {  // 005C6BCD jz 0x005C6C05
                            if (c.eax != 0x24380Au) {  // 005C6BD4 jz 0x005C6BF3
                                if (c.eax != 0x3305D88u) goto loc_005C6E9B;  // 005C6BDB jnz 0x005C6E9B
                                c.eax = c.esp + 0xCu;  // 005C6BE1 lea eax, [esp+0x0C]
                                Push(c, c.eax);  // 005C6BE5 push eax
                                Push(c, c.ecx);  // 005C6BE6 push ecx
                                c.eax = c.esp;  // 005C6BE7 mov eax, esp
                                Push(c, 0x1288E0u);  // 005C6BE9 push 0x1288E0
                                goto loc_005C6E5A;  // 005C6BEE jmp 0x005C6E5A
                            }
                            c.edx = c.esp + 0xCu;  // 005C6BF3 lea edx, [esp+0x0C]
                            Push(c, c.edx);  // 005C6BF7 push edx
                            Push(c, c.ecx);  // 005C6BF8 push ecx
                            c.eax = c.esp;  // 005C6BF9 mov eax, esp
                            Push(c, 0x19B6B0u);  // 005C6BFB push 0x19B6B0
                            goto loc_005C6E5A;  // 005C6C00 jmp 0x005C6E5A
                        }
                        c.edx = R32(c.esp + 0x8u);  // 005C6C05 mov edx, [esp+0x08]
                        Push(c, c.ecx);  // 005C6C09 push ecx
                        c.eax = c.esp;  // 005C6C0A mov eax, esp
                        Push(c, 0x14F560u);  // 005C6C0C push 0x14F560
                        Push(c, 0x0u);  // 005C6C11 push 0x00
                        Push(c, 0x0u);  // 005C6C13 push 0x00
                        Push(c, 0x0u);  // 005C6C15 push 0x00
                        Push(c, 0x0u);  // 005C6C17 push 0x00
                        W32(c.eax, c.edx);  // 005C6C19 mov [eax], edx
                        CallAt(c, 0x0011A910, 0x005C6C20);  // 005C6C1B call 0x0011A910
                        c.esp = c.esp + 0x18u;  // 005C6C20 add esp, 0x18
                        SetLow8(c.eax, 0x1u);  // 005C6C23 mov al, 0x01
                        return Ret(c);  // 005C6C25 ret
                    }
                    if (c.eax != 0xBC95135u) {  // 005C6C2B jz 0x005C6C6D
                        if (c.eax != 0x3628E4EBu) goto loc_005C6E9B;  // 005C6C32 jnz 0x005C6E9B
                        c.eax = uint32_t(sse_cvtt(F(c.esp + 0x14u)));  // 005C6C38 cvttss2si eax, [esp+0x14]
                        c.ecx = c.esp + 0x4u;  // 005C6C3E lea ecx, [esp+0x04]
                        Push(c, c.ecx);  // 005C6C42 push ecx
                        c.edx = c.esp + 0x10u;  // 005C6C43 lea edx, [esp+0x10]
                        Push(c, c.edx);  // 005C6C47 push edx
                        Push(c, c.ecx);  // 005C6C48 push ecx
                        c.ecx = R32(c.esp + 0x14u);  // 005C6C49 mov ecx, [esp+0x14]
                        W32(c.esp + 0x10u, c.eax);  // 005C6C4D mov [esp+0x10], eax
                        c.eax = c.esp;  // 005C6C51 mov eax, esp
                        Push(c, 0x123C00u);  // 005C6C53 push 0x123C00
                        Push(c, 0x0u);  // 005C6C58 push 0x00
                        Push(c, 0x0u);  // 005C6C5A push 0x00
                        Push(c, 0x0u);  // 005C6C5C push 0x00
                        Push(c, 0x0u);  // 005C6C5E push 0x00
                        W32(c.eax, c.ecx);  // 005C6C60 mov [eax], ecx
                        CallAt(c, 0x0045AD90, 0x005C6C67);  // 005C6C62 call 0x0045AD90
                        c.esp = c.esp + 0x20u;  // 005C6C67 add esp, 0x20
                        SetLow8(c.eax, 0x1u);  // 005C6C6A mov al, 0x01
                        return Ret(c);  // 005C6C6C ret
                    }
                    c.edx = uint32_t(sse_cvtt(F(c.esp + 0x14u)));  // 005C6C6D cvttss2si edx, [esp+0x14]
                    c.eax = c.esp + 0xCu;  // 005C6C73 lea eax, [esp+0x0C]
                    Push(c, c.eax);  // 005C6C77 push eax
                    c.ecx = c.esp + 0x8u;  // 005C6C78 lea ecx, [esp+0x08]
                    Push(c, c.ecx);  // 005C6C7C push ecx
                    Push(c, c.ecx);  // 005C6C7D push ecx
                    W32(c.esp + 0x10u, c.edx);  // 005C6C7E mov [esp+0x10], edx
                    c.edx = R32(c.esp + 0x14u);  // 005C6C82 mov edx, [esp+0x14]
                    c.eax = c.esp;  // 005C6C86 mov eax, esp
                    W32(c.eax, c.edx);  // 005C6C88 mov [eax], edx
                    Push(c, 0x19B540u);  // 005C6C8A push 0x19B540
                    goto loc_005C6DE9;  // 005C6C8F jmp 0x005C6DE9
                }
                Push(c, c.ecx);  // 005C6C94 push ecx
                c.eax = c.esp;  // 005C6C95 mov eax, esp
                Push(c, 0x128FF0u);  // 005C6C97 push 0x128FF0
                goto loc_005C6EA6;  // 005C6C9C jmp 0x005C6EA6
            }
            if (c.eax <= 0x526D4537u) {  // 005C6CA6 jnbe 0x005C6D10
                if (c.eax != 0x526D4537u) {  // 005C6CA8 jz 0x005C6CEF
                    if (c.eax != 0x3A523A33u) {  // 005C6CAF jz 0x005C6CDD
                        if (c.eax != 0x4D100B0Fu) goto loc_005C6E9B;  // 005C6CB6 jnz 0x005C6E9B
                        c.edx = R32(c.esp + 0x8u);  // 005C6CBC mov edx, [esp+0x08]
                        Push(c, c.ecx);  // 005C6CC0 push ecx
                        c.eax = c.esp;  // 005C6CC1 mov eax, esp
                        Push(c, 0x130B50u);  // 005C6CC3 push 0x130B50
                        Push(c, 0x0u);  // 005C6CC8 push 0x00
                        Push(c, 0x0u);  // 005C6CCA push 0x00
                        Push(c, 0x0u);  // 005C6CCC push 0x00
                        Push(c, 0x0u);  // 005C6CCE push 0x00
                        W32(c.eax, c.edx);  // 005C6CD0 mov [eax], edx
                        CallAt(c, 0x0011A910, 0x005C6CD7);  // 005C6CD2 call 0x0011A910
                        c.esp = c.esp + 0x18u;  // 005C6CD7 add esp, 0x18
                        SetLow8(c.eax, 0x1u);  // 005C6CDA mov al, 0x01
                        return Ret(c);  // 005C6CDC ret
                    }
                    c.eax = c.esp + 0xCu;  // 005C6CDD lea eax, [esp+0x0C]
                    Push(c, c.eax);  // 005C6CE1 push eax
                    Push(c, c.ecx);  // 005C6CE2 push ecx
                    c.eax = c.esp;  // 005C6CE3 mov eax, esp
                    Push(c, 0x19B440u);  // 005C6CE5 push 0x19B440
                    goto loc_005C6E5A;  // 005C6CEA jmp 0x005C6E5A
                }
                c.edx = R32(c.esp + 0x8u);  // 005C6CEF mov edx, [esp+0x08]
                Push(c, c.ecx);  // 005C6CF3 push ecx
                c.eax = c.esp;  // 005C6CF4 mov eax, esp
                Push(c, 0x18C190u);  // 005C6CF6 push 0x18C190
                Push(c, 0x0u);  // 005C6CFB push 0x00
                Push(c, 0x0u);  // 005C6CFD push 0x00
                Push(c, 0x0u);  // 005C6CFF push 0x00
                Push(c, 0x0u);  // 005C6D01 push 0x00
                W32(c.eax, c.edx);  // 005C6D03 mov [eax], edx
                CallAt(c, 0x0011A910, 0x005C6D0A);  // 005C6D05 call 0x0011A910
                c.esp = c.esp + 0x18u;  // 005C6D0A add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 005C6D0D mov al, 0x01
                return Ret(c);  // 005C6D0F ret
            }
            if (c.eax != 0x6E3830C1u) goto loc_005C6E9B;  // 005C6D15 jnz 0x005C6E9B
            Push(c, c.ecx);  // 005C6D1B push ecx
            c.eax = c.esp;  // 005C6D1C mov eax, esp
            Push(c, 0x154990u);  // 005C6D1E push 0x154990
            goto loc_005C6EA6;  // 005C6D23 jmp 0x005C6EA6
        }
        c.edx = R32(c.esp + 0x8u);  // 005C6D28 mov edx, [esp+0x08]
        Push(c, c.ecx);  // 005C6D2C push ecx
        c.eax = c.esp;  // 005C6D2D mov eax, esp
        Push(c, 0x137D60u);  // 005C6D2F push 0x137D60
        Push(c, 0x0u);  // 005C6D34 push 0x00
        Push(c, 0x0u);  // 005C6D36 push 0x00
        Push(c, 0x0u);  // 005C6D38 push 0x00
        Push(c, 0x0u);  // 005C6D3A push 0x00
        W32(c.eax, c.edx);  // 005C6D3C mov [eax], edx
        CallAt(c, 0x0011A910, 0x005C6D43);  // 005C6D3E call 0x0011A910
        c.esp = c.esp + 0x18u;  // 005C6D43 add esp, 0x18
        SetLow8(c.eax, 0x1u);  // 005C6D46 mov al, 0x01
        return Ret(c);  // 005C6D48 ret
    }
    if (c.eax > 0x9EECE3FEu) goto loc_005C6E27;  // 005C6D4E jnbe 0x005C6E27
    if (c.eax == 0x9EECE3FEu) goto loc_005C6E1D;  // 005C6D54 jz 0x005C6E1D
    if (c.eax <= 0x82A4A831u) {  // 005C6D5F jnbe 0x005C6DB5
        if (c.eax != 0x82A4A831u) {  // 005C6D61 jz 0x005C6D94
            if (c.eax != 0x7803136Cu) {  // 005C6D68 jz 0x005C6D82
                if (c.eax != 0x7BDB8BFDu) goto loc_005C6E9B;  // 005C6D6F jnz 0x005C6E9B
                Push(c, c.ecx);  // 005C6D75 push ecx
                c.eax = c.esp;  // 005C6D76 mov eax, esp
                Push(c, 0x138BA0u);  // 005C6D78 push 0x138BA0
                goto loc_005C6EA6;  // 005C6D7D jmp 0x005C6EA6
            }
            c.edx = c.esp + 0xCu;  // 005C6D82 lea edx, [esp+0x0C]
            Push(c, c.edx);  // 005C6D86 push edx
            Push(c, c.ecx);  // 005C6D87 push ecx
            c.eax = c.esp;  // 005C6D88 mov eax, esp
            Push(c, 0x19B760u);  // 005C6D8A push 0x19B760
            goto loc_005C6E5A;  // 005C6D8F jmp 0x005C6E5A
        }
        c.edx = R32(c.esp + 0x8u);  // 005C6D94 mov edx, [esp+0x08]
        Push(c, c.ecx);  // 005C6D98 push ecx
        c.eax = c.esp;  // 005C6D99 mov eax, esp
        Push(c, 0x1BE170u);  // 005C6D9B push 0x1BE170
        Push(c, 0x0u);  // 005C6DA0 push 0x00
        Push(c, 0x0u);  // 005C6DA2 push 0x00
        Push(c, 0x0u);  // 005C6DA4 push 0x00
        Push(c, 0x0u);  // 005C6DA6 push 0x00
        W32(c.eax, c.edx);  // 005C6DA8 mov [eax], edx
        CallAt(c, 0x0011A910, 0x005C6DAF);  // 005C6DAA call 0x0011A910
        c.esp = c.esp + 0x18u;  // 005C6DAF add esp, 0x18
        SetLow8(c.eax, 0x1u);  // 005C6DB2 mov al, 0x01
        return Ret(c);  // 005C6DB4 ret
    }
    if (c.eax == 0x9537FF97u) goto loc_005C6DFC;  // 005C6DBA jz 0x005C6DFC
    if (c.eax != 0x9AF90F54u) goto loc_005C6E9B;  // 005C6DC1 jnz 0x005C6E9B
    c.eax = uint32_t(sse_cvtt(F(c.esp + 0x14u)));  // 005C6DC7 cvttss2si eax, [esp+0x14]
    c.ecx = c.esp + 0xCu;  // 005C6DCD lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005C6DD1 push ecx
    c.edx = c.esp + 0x8u;  // 005C6DD2 lea edx, [esp+0x08]
    Push(c, c.edx);  // 005C6DD6 push edx
    Push(c, c.ecx);  // 005C6DD7 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 005C6DD8 mov ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 005C6DDC mov [esp+0x10], eax
    c.eax = c.esp;  // 005C6DE0 mov eax, esp
    W32(c.eax, c.ecx);  // 005C6DE2 mov [eax], ecx
    Push(c, 0x19B390u);  // 005C6DE4 push 0x19B390
loc_005C6DE9:
    Push(c, 0x0u);  // 005C6DE9 push 0x00
    Push(c, 0x0u);  // 005C6DEB push 0x00
    Push(c, 0x0u);  // 005C6DED push 0x00
    Push(c, 0x0u);  // 005C6DEF push 0x00
    CallAt(c, 0x0045BBB0, 0x005C6DF6);  // 005C6DF1 call 0x0045BBB0
    c.esp = c.esp + 0x20u;  // 005C6DF6 add esp, 0x20
    SetLow8(c.eax, 0x1u);  // 005C6DF9 mov al, 0x01
    return Ret(c);  // 005C6DFB ret
loc_005C6DFC:
    c.edx = R32(c.esp + 0x8u);  // 005C6DFC mov edx, [esp+0x08]
    Push(c, c.ecx);  // 005C6E00 push ecx
    c.eax = c.esp;  // 005C6E01 mov eax, esp
    Push(c, 0x120E40u);  // 005C6E03 push 0x120E40
    Push(c, 0x0u);  // 005C6E08 push 0x00
    Push(c, 0x0u);  // 005C6E0A push 0x00
    Push(c, 0x0u);  // 005C6E0C push 0x00
    Push(c, 0x0u);  // 005C6E0E push 0x00
    W32(c.eax, c.edx);  // 005C6E10 mov [eax], edx
    CallAt(c, 0x0011A910, 0x005C6E17);  // 005C6E12 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005C6E17 add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 005C6E1A mov al, 0x01
    return Ret(c);  // 005C6E1C ret
loc_005C6E1D:
    Push(c, c.ecx);  // 005C6E1D push ecx
    c.eax = c.esp;  // 005C6E1E mov eax, esp
    Push(c, 0x14F000u);  // 005C6E20 push 0x14F000
    goto loc_005C6EA6;  // 005C6E25 jmp 0x005C6EA6
loc_005C6E27:
    if (c.eax > 0xFEB3A855u) goto loc_005C6E94;  // 005C6E2C jnbe 0x005C6E94
    if (c.eax == 0xFEB3A855u) goto loc_005C6E73;  // 005C6E2E jz 0x005C6E73
    if (c.eax != 0xADBE0D94u) {  // 005C6E35 jz 0x005C6E4D
        if (c.eax != 0xC3A3968Au) goto loc_005C6E9B;  // 005C6E3C jnz 0x005C6E9B
        c.edx = c.esp + 0xCu;  // 005C6E3E lea edx, [esp+0x0C]
        Push(c, c.edx);  // 005C6E42 push edx
        Push(c, c.ecx);  // 005C6E43 push ecx
        c.eax = c.esp;  // 005C6E44 mov eax, esp
        Push(c, 0x18C0B0u);  // 005C6E46 push 0x18C0B0
        goto loc_005C6E5A;  // 005C6E4B jmp 0x005C6E5A
    }
    c.edx = c.esp + 0xCu;  // 005C6E4D lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005C6E51 push edx
    Push(c, c.ecx);  // 005C6E52 push ecx
    c.eax = c.esp;  // 005C6E53 mov eax, esp
    Push(c, 0x181CF0u);  // 005C6E55 push 0x181CF0
loc_005C6E5A:
    c.ecx = R32(c.esp + 0x14u);  // 005C6E5A mov ecx, [esp+0x14]
    Push(c, 0x0u);  // 005C6E5E push 0x00
    Push(c, 0x0u);  // 005C6E60 push 0x00
    Push(c, 0x0u);  // 005C6E62 push 0x00
    Push(c, 0x0u);  // 005C6E64 push 0x00
    W32(c.eax, c.ecx);  // 005C6E66 mov [eax], ecx
    CallAt(c, 0x0045A6D0, 0x005C6E6D);  // 005C6E68 call 0x0045A6D0
    c.esp = c.esp + 0x1Cu;  // 005C6E6D add esp, 0x1C
    SetLow8(c.eax, 0x1u);  // 005C6E70 mov al, 0x01
    return Ret(c);  // 005C6E72 ret
loc_005C6E73:
    c.edx = R32(c.esp + 0x8u);  // 005C6E73 mov edx, [esp+0x08]
    Push(c, c.ecx);  // 005C6E77 push ecx
    c.eax = c.esp;  // 005C6E78 mov eax, esp
    Push(c, 0x120B00u);  // 005C6E7A push 0x120B00
    Push(c, 0x0u);  // 005C6E7F push 0x00
    Push(c, 0x0u);  // 005C6E81 push 0x00
    Push(c, 0x0u);  // 005C6E83 push 0x00
    Push(c, 0x0u);  // 005C6E85 push 0x00
    W32(c.eax, c.edx);  // 005C6E87 mov [eax], edx
    CallAt(c, 0x0011A910, 0x005C6E8E);  // 005C6E89 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005C6E8E add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 005C6E91 mov al, 0x01
    return Ret(c);  // 005C6E93 ret
loc_005C6E94:
    if (c.eax == 0xFF04651Eu) goto loc_005C6E9E;  // 005C6E99 jz 0x005C6E9E
loc_005C6E9B:
    SetLow8(c.eax, 0u);  // 005C6E9B xor al, al
    return Ret(c);  // 005C6E9D ret
loc_005C6E9E:
    Push(c, c.ecx);  // 005C6E9E push ecx
    c.eax = c.esp;  // 005C6E9F mov eax, esp
    Push(c, 0x122CF0u);  // 005C6EA1 push 0x122CF0
loc_005C6EA6:
    c.ecx = R32(c.esp + 0x10u);  // 005C6EA6 mov ecx, [esp+0x10]
    Push(c, 0x0u);  // 005C6EAA push 0x00
    Push(c, 0x0u);  // 005C6EAC push 0x00
    Push(c, 0x0u);  // 005C6EAE push 0x00
    Push(c, 0x0u);  // 005C6EB0 push 0x00
    W32(c.eax, c.ecx);  // 005C6EB2 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x005C6EB9);  // 005C6EB4 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005C6EB9 add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 005C6EBC mov al, 0x01
    return Ret(c);  // 005C6EBE ret
}

// BroLvl_gela_SetKeyField_BEE60_5C6EC0 (005C6EC0): a piece of FUN_004bed20 (+0x140); a key table field of the entity set (ScriptKeyTable_Find, KeyTable_Set); calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set (the same code as BroLvl_tunisia_SetKeyField_BEE60, 0x004BEE60, of TUNISIA)
void BroLvl_gela_SetKeyField_BEE60_5C6EC0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 005C6EC0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 005C6EC4 push esi
    Push(c, c.eax);  // 005C6EC5 push eax
    CallAt(c, 0x0011DB20, 0x005C6ECB);  // 005C6EC6 call 0x0011DB20
    c.esi = c.eax;  // 005C6ECB mov esi, eax
    c.esp = c.esp + 0x4u;  // 005C6ECD add esp, 0x04
    if (c.esi == 0) {  // 005C6ED2 jnz 0x005C6ED9
        c.esi = 0x922E94u;  // 005C6ED4 mov esi, 0x922E94
    }
    Push(c, 0x2CD7FBD6u);  // 005C6ED9 push 0x2CD7FBD6
    c.ecx = c.esi;  // 005C6EDE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005C6EE5);  // 005C6EE0 call 0x0011DB70
    if (c.eax == 0) {  // 005C6EE7 jnz 0x005C6EF6
        Push(c, c.eax);  // 005C6EE9 push eax
        Push(c, 0x2CD7FBD6u);  // 005C6EEA push 0x2CD7FBD6
        c.ecx = c.esi;  // 005C6EEF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005C6EF6);  // 005C6EF1 call 0x0011EA10
    }
    c.esi = Pop(c);  // 005C6EF6 pop esi
    return Ret(c);  // 005C6EF7 ret
}

// Scr_StartThread_ent_GELA_2 (005C8EF0): calls Scr_GetArgStrings, DynArray_Resize, Scr_Free, ScriptString_Release; the script interface's 0x922928, 0x92216C; a loop; an SEH frame (the same code as Scr_StartThread_ent_KASSPASS_2, 0x00509EE0, of KASSPASS)
void Scr_StartThread_ent_GELA_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005C8EF0 push 0xFFFFFFFF
    Push(c, 0x34FACDu);  // 005C8EF2 push 0x34FACD
    c.eax = R32(c.fs_base);  // 005C8EF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C8EFD push eax
    W32(c.fs_base, c.esp);  // 005C8EFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 005C8F05 sub esp, 0x0C
    Push(c, c.ebx);  // 005C8F08 push ebx
    Push(c, c.esi);  // 005C8F09 push esi
    c.ebx = 0u;  // 005C8F0A xor ebx, ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 005C8F0C mov [esp+0x1C], ebx
    W32(c.esp + 0x8u, c.ebx);  // 005C8F10 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 005C8F14 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 005C8F18 mov [esp+0x10], ebx
    Push(c, c.ebx);  // 005C8F1C push ebx
    c.ecx = c.esp + 0xCu;  // 005C8F1D lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005C8F21 push ecx
    c.eax = 0x2D36ED4Eu;  // 005C8F22 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005C8F27 push eax
    c.edx = c.esp + 0x30u;  // 005C8F28 lea edx, [esp+0x30]
    Push(c, c.edx);  // 005C8F2C push edx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 005C8F2D mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011F5D0, 0x005C8F37);  // 005C8F32 call 0x0011F5D0
    c.ecx = R32(c.esp + 0x20u);  // 005C8F37 mov ecx, [esp+0x20]
    c.eax = 0u;  // 005C8F3B xor eax, eax
    c.esp = c.esp + 0x10u;  // 005C8F3D add esp, 0x10
    c.esi = 0u;  // 005C8F40 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 005C8F44 setnle al
    if (c.eax == c.ebx) goto loc_005C8FBA;  // 005C8F49 jz 0x005C8FBA
    Push(c, c.edi);  // 005C8F4B push edi
    c.esp = c.esp;  // 005C8F4C lea esp, [esp]
loc_005C8F50:
    if (c.esi < c.ecx) {  // 005C8F52 jnb 0x005C8F5D
        c.eax = R32(c.esp + 0xCu);  // 005C8F54 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 005C8F58 lea eax, [eax+esi*4]
        goto loc_005C8F75;  // 005C8F5B jmp 0x005C8F75
    }
    c.eax = c.esi + 0x1u;  // 005C8F5D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005C8F60 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005C8F63 push ecx
    Push(c, c.eax);  // 005C8F64 push eax
    c.ecx = c.esp + 0x14u;  // 005C8F65 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x005C8F6E);  // 005C8F69 call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 005C8F6E mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 005C8F72 lea eax, [edx+esi*4]
loc_005C8F75:
    c.edi = R32(c.eax);  // 005C8F75 mov edi, [eax]
    Push(c, 0xCu);  // 005C8F77 push 0x0C
    CallAt(c, R32(0x922928u), 0x005C8F7F);  // 005C8F79 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005C8F7F add esp, 0x04
    if (c.eax != c.ebx) {  // 005C8F84 jz 0x005C8F98
        W32(c.eax, 0x7F5BA0u);  // 005C8F86 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BE4C0u);  // 005C8F8C mov dword ptr [eax+0x04], 0x5BE4C0
        W32(c.eax + 0x8u, c.edi);  // 005C8F93 mov [eax+0x08], edi
        goto loc_005C8F9A;  // 005C8F96 jmp 0x005C8F9A
    }
    c.eax = 0u;  // 005C8F98 xor eax, eax
loc_005C8F9A:
    Push(c, c.ebx);  // 005C8F9A push ebx
    Push(c, c.eax);  // 005C8F9B push eax
    Push(c, c.edi);  // 005C8F9C push edi
    Push(c, c.ebx);  // 005C8F9D push ebx
    Push(c, c.ebx);  // 005C8F9E push ebx
    Push(c, c.ebx);  // 005C8F9F push ebx
    CallAt(c, R32(0x92216Cu), 0x005C8FA6);  // 005C8FA0 call [0x0092216C]
    c.ecx = R32(c.esp + 0x2Cu);  // 005C8FA6 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 005C8FAA add esp, 0x18
    c.esi = c.esi + 1u;  // 005C8FAD inc esi
    c.eax = 0u;  // 005C8FAE xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005C8FB2 setl al
    if (c.eax != c.ebx) goto loc_005C8F50;  // 005C8FB7 jnz 0x005C8F50
    c.edi = Pop(c);  // 005C8FB9 pop edi
loc_005C8FBA:
    c.eax = R32(c.esp + 0x8u);  // 005C8FBA mov eax, [esp+0x08]
    c.esi = Pop(c);  // 005C8FBE pop esi
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 005C8FBF mov byte ptr [esp+0x18], bl
    ua = c.eax; ub = c.ebx;
    c.ebx = Pop(c);  // 005C8FC5 pop ebx
    if (ua != ub) {  // 005C8FC6 jz 0x005C8FD1
        Push(c, c.eax);  // 005C8FC8 push eax
        CallAt(c, 0x002F5E10, 0x005C8FCE);  // 005C8FC9 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005C8FCE add esp, 0x04
    }
    c.ecx = c.esp + 0x1Cu;  // 005C8FD1 lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005C8FD5 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C8FE2);  // 005C8FDD call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 005C8FE2 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 005C8FE6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 005C8FED add esp, 0x18
    return Ret(c);  // 005C8FF0 ret
}

// BroLvl_gela_Event3MgHideTrigger_5C9AF0 (005C9AF0): the event3_mg_hidetrigger entities read (Scr_GetArgStrings) and a thread started on each (0x922928, 0x92216C) (the same code as BroLvl_prologue_Event3MgHideTrigger, 0x0042D1A0, of PROLOGUE)
void BroLvl_gela_Event3MgHideTrigger_5C9AF0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005C9AF0 push 0xFFFFFFFF
    Push(c, 0x34FBB7u);  // 005C9AF2 push 0x34FBB7
    c.eax = R32(c.fs_base);  // 005C9AF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C9AFD push eax
    W32(c.fs_base, c.esp);  // 005C9AFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005C9B05 sub esp, 0x10
    Push(c, c.ebx);  // 005C9B08 push ebx
    c.ebx = 0u;  // 005C9B09 xor ebx, ebx
    Push(c, c.esi);  // 005C9B0B push esi
    W32(c.esp + 0xCu, c.ebx);  // 005C9B0C mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 005C9B10 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 005C9B14 mov [esp+0x14], ebx
    Push(c, 0x80A518u);  // 005C9B18 push 0x80A518
    c.ecx = c.esp + 0xCu;  // 005C9B1D lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.ebx);  // 005C9B21 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x005C9B2A);  // 005C9B25 call 0x0011EB50
    Push(c, c.ebx);  // 005C9B2A push ebx
    c.ecx = c.esp + 0x10u;  // 005C9B2B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005C9B2F push ecx
    c.eax = 0x2D36ED4Eu;  // 005C9B30 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005C9B35 push eax
    c.edx = c.esp + 0x14u;  // 005C9B36 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005C9B3A push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 005C9B3B mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x005C9B45);  // 005C9B40 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005C9B45 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005C9B48 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 005C9B4C mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x005C9B55);  // 005C9B50 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 005C9B55 mov ecx, [esp+0x14]
    c.eax = 0u;  // 005C9B59 xor eax, eax
    c.esi = 0u;  // 005C9B5B xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 005C9B5F setnle al
    if (c.eax == c.ebx) goto loc_005C9BD1;  // 005C9B64 jz 0x005C9BD1
    Push(c, c.edi);  // 005C9B66 push edi
loc_005C9B67:
    if (c.esi < c.ecx) {  // 005C9B69 jnb 0x005C9B74
        c.eax = R32(c.esp + 0x10u);  // 005C9B6B mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 005C9B6F lea eax, [eax+esi*4]
        goto loc_005C9B8C;  // 005C9B72 jmp 0x005C9B8C
    }
    c.eax = c.esi + 0x1u;  // 005C9B74 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005C9B77 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005C9B7A push ecx
    Push(c, c.eax);  // 005C9B7B push eax
    c.ecx = c.esp + 0x18u;  // 005C9B7C lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x005C9B85);  // 005C9B80 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 005C9B85 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 005C9B89 lea eax, [edx+esi*4]
loc_005C9B8C:
    c.edi = R32(c.eax);  // 005C9B8C mov edi, [eax]
    Push(c, 0xCu);  // 005C9B8E push 0x0C
    CallAt(c, R32(0x922928u), 0x005C9B96);  // 005C9B90 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005C9B96 add esp, 0x04
    if (c.eax != c.ebx) {  // 005C9B9B jz 0x005C9BAF
        W32(c.eax, 0x7F5BA0u);  // 005C9B9D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BED80u);  // 005C9BA3 mov dword ptr [eax+0x04], 0x5BED80
        W32(c.eax + 0x8u, c.edi);  // 005C9BAA mov [eax+0x08], edi
        goto loc_005C9BB1;  // 005C9BAD jmp 0x005C9BB1
    }
    c.eax = 0u;  // 005C9BAF xor eax, eax
loc_005C9BB1:
    Push(c, c.ebx);  // 005C9BB1 push ebx
    Push(c, c.eax);  // 005C9BB2 push eax
    Push(c, c.edi);  // 005C9BB3 push edi
    Push(c, c.ebx);  // 005C9BB4 push ebx
    Push(c, c.ebx);  // 005C9BB5 push ebx
    Push(c, c.ebx);  // 005C9BB6 push ebx
    CallAt(c, R32(0x92216Cu), 0x005C9BBD);  // 005C9BB7 call [0x0092216C]
    c.ecx = R32(c.esp + 0x30u);  // 005C9BBD mov ecx, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 005C9BC1 add esp, 0x18
    c.esi = c.esi + 1u;  // 005C9BC4 inc esi
    c.eax = 0u;  // 005C9BC5 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005C9BC9 setl al
    if (c.eax != c.ebx) goto loc_005C9B67;  // 005C9BCE jnz 0x005C9B67
    c.edi = Pop(c);  // 005C9BD0 pop edi
loc_005C9BD1:
    c.eax = R32(c.esp + 0xCu);  // 005C9BD1 mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 005C9BD5 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 005C9BD8 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 005C9BE0 pop ebx
    if (ua != ub) {  // 005C9BE1 jz 0x005C9BEC
        Push(c, c.eax);  // 005C9BE3 push eax
        CallAt(c, 0x002F5E10, 0x005C9BE9);  // 005C9BE4 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005C9BE9 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 005C9BEC mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 005C9BF0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 005C9BF7 add esp, 0x1C
    return Ret(c);  // 005C9BFA ret
}

// BroLvl_gela_Event3MgHideTrigger_5C9DA0 (005C9DA0): the event3_mg_hidetrigger entities read (Scr_GetArgStrings) and a thread started on each (0x922928, 0x92216C) (the same code as BroLvl_prologue_Event3MgHideTrigger, 0x0042D1A0, of PROLOGUE)
void BroLvl_gela_Event3MgHideTrigger_5C9DA0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005C9DA0 push 0xFFFFFFFF
    Push(c, 0x34FC03u);  // 005C9DA2 push 0x34FC03
    c.eax = R32(c.fs_base);  // 005C9DA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C9DAD push eax
    W32(c.fs_base, c.esp);  // 005C9DAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005C9DB5 sub esp, 0x10
    Push(c, c.ebx);  // 005C9DB8 push ebx
    c.ebx = 0u;  // 005C9DB9 xor ebx, ebx
    Push(c, c.esi);  // 005C9DBB push esi
    W32(c.esp + 0xCu, c.ebx);  // 005C9DBC mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 005C9DC0 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 005C9DC4 mov [esp+0x14], ebx
    Push(c, 0x80A550u);  // 005C9DC8 push 0x80A550
    c.ecx = c.esp + 0xCu;  // 005C9DCD lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.ebx);  // 005C9DD1 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x005C9DDA);  // 005C9DD5 call 0x0011EB50
    Push(c, c.ebx);  // 005C9DDA push ebx
    c.ecx = c.esp + 0x10u;  // 005C9DDB lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005C9DDF push ecx
    c.eax = 0x2D36ED4Eu;  // 005C9DE0 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005C9DE5 push eax
    c.edx = c.esp + 0x14u;  // 005C9DE6 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005C9DEA push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 005C9DEB mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x005C9DF5);  // 005C9DF0 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005C9DF5 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005C9DF8 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 005C9DFC mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x005C9E05);  // 005C9E00 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 005C9E05 mov ecx, [esp+0x14]
    c.eax = 0u;  // 005C9E09 xor eax, eax
    c.esi = 0u;  // 005C9E0B xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 005C9E0F setnle al
    if (c.eax == c.ebx) goto loc_005C9E81;  // 005C9E14 jz 0x005C9E81
    Push(c, c.edi);  // 005C9E16 push edi
loc_005C9E17:
    if (c.esi < c.ecx) {  // 005C9E19 jnb 0x005C9E24
        c.eax = R32(c.esp + 0x10u);  // 005C9E1B mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 005C9E1F lea eax, [eax+esi*4]
        goto loc_005C9E3C;  // 005C9E22 jmp 0x005C9E3C
    }
    c.eax = c.esi + 0x1u;  // 005C9E24 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005C9E27 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005C9E2A push ecx
    Push(c, c.eax);  // 005C9E2B push eax
    c.ecx = c.esp + 0x18u;  // 005C9E2C lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x005C9E35);  // 005C9E30 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 005C9E35 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 005C9E39 lea eax, [edx+esi*4]
loc_005C9E3C:
    c.edi = R32(c.eax);  // 005C9E3C mov edi, [eax]
    Push(c, 0xCu);  // 005C9E3E push 0x0C
    CallAt(c, R32(0x922928u), 0x005C9E46);  // 005C9E40 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005C9E46 add esp, 0x04
    if (c.eax != c.ebx) {  // 005C9E4B jz 0x005C9E5F
        W32(c.eax, 0x7F5BA0u);  // 005C9E4D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BEE60u);  // 005C9E53 mov dword ptr [eax+0x04], 0x5BEE60
        W32(c.eax + 0x8u, c.edi);  // 005C9E5A mov [eax+0x08], edi
        goto loc_005C9E61;  // 005C9E5D jmp 0x005C9E61
    }
    c.eax = 0u;  // 005C9E5F xor eax, eax
loc_005C9E61:
    Push(c, c.ebx);  // 005C9E61 push ebx
    Push(c, c.eax);  // 005C9E62 push eax
    Push(c, c.edi);  // 005C9E63 push edi
    Push(c, c.ebx);  // 005C9E64 push ebx
    Push(c, c.ebx);  // 005C9E65 push ebx
    Push(c, c.ebx);  // 005C9E66 push ebx
    CallAt(c, R32(0x92216Cu), 0x005C9E6D);  // 005C9E67 call [0x0092216C]
    c.ecx = R32(c.esp + 0x30u);  // 005C9E6D mov ecx, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 005C9E71 add esp, 0x18
    c.esi = c.esi + 1u;  // 005C9E74 inc esi
    c.eax = 0u;  // 005C9E75 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005C9E79 setl al
    if (c.eax != c.ebx) goto loc_005C9E17;  // 005C9E7E jnz 0x005C9E17
    c.edi = Pop(c);  // 005C9E80 pop edi
loc_005C9E81:
    c.eax = R32(c.esp + 0xCu);  // 005C9E81 mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 005C9E85 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 005C9E88 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 005C9E90 pop ebx
    if (ua != ub) {  // 005C9E91 jz 0x005C9E9C
        Push(c, c.eax);  // 005C9E93 push eax
        CallAt(c, 0x002F5E10, 0x005C9E99);  // 005C9E94 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005C9E99 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 005C9E9C mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 005C9EA0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 005C9EA7 add esp, 0x1C
    return Ret(c);  // 005C9EAA ret
}

// BroLvl_gela_Event3MgHideTrigger_5D4E60 (005D4E60): the event3_mg_hidetrigger entities read (Scr_GetArgStrings) and a thread started on each (0x922928, 0x92216C) (the same code as BroLvl_prologue_Event3MgHideTrigger, 0x0042D1A0, of PROLOGUE)
void BroLvl_gela_Event3MgHideTrigger_5D4E60(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005D4E60 push 0xFFFFFFFF
    Push(c, 0x3508C1u);  // 005D4E62 push 0x3508C1
    c.eax = R32(c.fs_base);  // 005D4E67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D4E6D push eax
    W32(c.fs_base, c.esp);  // 005D4E6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005D4E75 sub esp, 0x10
    Push(c, c.ebx);  // 005D4E78 push ebx
    c.ebx = 0u;  // 005D4E79 xor ebx, ebx
    Push(c, c.esi);  // 005D4E7B push esi
    W32(c.esp + 0xCu, c.ebx);  // 005D4E7C mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 005D4E80 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 005D4E84 mov [esp+0x14], ebx
    Push(c, 0x80B66Cu);  // 005D4E88 push 0x80B66C
    c.ecx = c.esp + 0xCu;  // 005D4E8D lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.ebx);  // 005D4E91 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x005D4E9A);  // 005D4E95 call 0x0011EB50
    Push(c, c.ebx);  // 005D4E9A push ebx
    c.ecx = c.esp + 0x10u;  // 005D4E9B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005D4E9F push ecx
    c.eax = 0x2D36ED4Eu;  // 005D4EA0 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005D4EA5 push eax
    c.edx = c.esp + 0x14u;  // 005D4EA6 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005D4EAA push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 005D4EAB mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x005D4EB5);  // 005D4EB0 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005D4EB5 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005D4EB8 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 005D4EBC mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x005D4EC5);  // 005D4EC0 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 005D4EC5 mov ecx, [esp+0x14]
    c.eax = 0u;  // 005D4EC9 xor eax, eax
    c.esi = 0u;  // 005D4ECB xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 005D4ECF setnle al
    if (c.eax == c.ebx) goto loc_005D4F41;  // 005D4ED4 jz 0x005D4F41
    Push(c, c.edi);  // 005D4ED6 push edi
loc_005D4ED7:
    if (c.esi < c.ecx) {  // 005D4ED9 jnb 0x005D4EE4
        c.eax = R32(c.esp + 0x10u);  // 005D4EDB mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 005D4EDF lea eax, [eax+esi*4]
        goto loc_005D4EFC;  // 005D4EE2 jmp 0x005D4EFC
    }
    c.eax = c.esi + 0x1u;  // 005D4EE4 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005D4EE7 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005D4EEA push ecx
    Push(c, c.eax);  // 005D4EEB push eax
    c.ecx = c.esp + 0x18u;  // 005D4EEC lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x005D4EF5);  // 005D4EF0 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 005D4EF5 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 005D4EF9 lea eax, [edx+esi*4]
loc_005D4EFC:
    c.edi = R32(c.eax);  // 005D4EFC mov edi, [eax]
    Push(c, 0xCu);  // 005D4EFE push 0x0C
    CallAt(c, R32(0x922928u), 0x005D4F06);  // 005D4F00 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D4F06 add esp, 0x04
    if (c.eax != c.ebx) {  // 005D4F0B jz 0x005D4F1F
        W32(c.eax, 0x7F5BA0u);  // 005D4F0D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BB1D0u);  // 005D4F13 mov dword ptr [eax+0x04], 0x5BB1D0
        W32(c.eax + 0x8u, c.edi);  // 005D4F1A mov [eax+0x08], edi
        goto loc_005D4F21;  // 005D4F1D jmp 0x005D4F21
    }
    c.eax = 0u;  // 005D4F1F xor eax, eax
loc_005D4F21:
    Push(c, c.ebx);  // 005D4F21 push ebx
    Push(c, c.eax);  // 005D4F22 push eax
    Push(c, c.edi);  // 005D4F23 push edi
    Push(c, c.ebx);  // 005D4F24 push ebx
    Push(c, c.ebx);  // 005D4F25 push ebx
    Push(c, c.ebx);  // 005D4F26 push ebx
    CallAt(c, R32(0x92216Cu), 0x005D4F2D);  // 005D4F27 call [0x0092216C]
    c.ecx = R32(c.esp + 0x30u);  // 005D4F2D mov ecx, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 005D4F31 add esp, 0x18
    c.esi = c.esi + 1u;  // 005D4F34 inc esi
    c.eax = 0u;  // 005D4F35 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005D4F39 setl al
    if (c.eax != c.ebx) goto loc_005D4ED7;  // 005D4F3E jnz 0x005D4ED7
    c.edi = Pop(c);  // 005D4F40 pop edi
loc_005D4F41:
    c.eax = R32(c.esp + 0xCu);  // 005D4F41 mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 005D4F45 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 005D4F48 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 005D4F50 pop ebx
    if (ua != ub) {  // 005D4F51 jz 0x005D4F5C
        Push(c, c.eax);  // 005D4F53 push eax
        CallAt(c, 0x002F5E10, 0x005D4F59);  // 005D4F54 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D4F59 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 005D4F5C mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 005D4F60 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 005D4F67 add esp, 0x1C
    return Ret(c);  // 005D4F6A ret
}

// BroLvl_gela_Event3MgHideTrigger_5D1380 (005D1380): the event3_mg_hidetrigger entities read (Scr_GetArgStrings) and a thread started on each (0x922928, 0x92216C) (the same code as BroLvl_prologue_Event3MgHideTrigger, 0x0042D1A0, of PROLOGUE)
void BroLvl_gela_Event3MgHideTrigger_5D1380(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005D1380 push 0xFFFFFFFF
    Push(c, 0x35050Bu);  // 005D1382 push 0x35050B
    c.eax = R32(c.fs_base);  // 005D1387 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D138D push eax
    W32(c.fs_base, c.esp);  // 005D138E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005D1395 sub esp, 0x10
    Push(c, c.ebx);  // 005D1398 push ebx
    c.ebx = 0u;  // 005D1399 xor ebx, ebx
    Push(c, c.esi);  // 005D139B push esi
    W32(c.esp + 0xCu, c.ebx);  // 005D139C mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 005D13A0 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 005D13A4 mov [esp+0x14], ebx
    Push(c, 0x80B268u);  // 005D13A8 push 0x80B268
    c.ecx = c.esp + 0xCu;  // 005D13AD lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.ebx);  // 005D13B1 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x005D13BA);  // 005D13B5 call 0x0011EB50
    Push(c, c.ebx);  // 005D13BA push ebx
    c.ecx = c.esp + 0x10u;  // 005D13BB lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005D13BF push ecx
    c.eax = 0x2D36ED4Eu;  // 005D13C0 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005D13C5 push eax
    c.edx = c.esp + 0x14u;  // 005D13C6 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005D13CA push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 005D13CB mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x005D13D5);  // 005D13D0 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005D13D5 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005D13D8 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 005D13DC mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x005D13E5);  // 005D13E0 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 005D13E5 mov ecx, [esp+0x14]
    c.eax = 0u;  // 005D13E9 xor eax, eax
    c.esi = 0u;  // 005D13EB xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 005D13EF setnle al
    if (c.eax == c.ebx) goto loc_005D1461;  // 005D13F4 jz 0x005D1461
    Push(c, c.edi);  // 005D13F6 push edi
loc_005D13F7:
    if (c.esi < c.ecx) {  // 005D13F9 jnb 0x005D1404
        c.eax = R32(c.esp + 0x10u);  // 005D13FB mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 005D13FF lea eax, [eax+esi*4]
        goto loc_005D141C;  // 005D1402 jmp 0x005D141C
    }
    c.eax = c.esi + 0x1u;  // 005D1404 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005D1407 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005D140A push ecx
    Push(c, c.eax);  // 005D140B push eax
    c.ecx = c.esp + 0x18u;  // 005D140C lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x005D1415);  // 005D1410 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 005D1415 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 005D1419 lea eax, [edx+esi*4]
loc_005D141C:
    c.edi = R32(c.eax);  // 005D141C mov edi, [eax]
    Push(c, 0xCu);  // 005D141E push 0x0C
    CallAt(c, R32(0x922928u), 0x005D1426);  // 005D1420 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D1426 add esp, 0x04
    if (c.eax != c.ebx) {  // 005D142B jz 0x005D143F
        W32(c.eax, 0x7F5BA0u);  // 005D142D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C0F50u);  // 005D1433 mov dword ptr [eax+0x04], 0x5C0F50
        W32(c.eax + 0x8u, c.edi);  // 005D143A mov [eax+0x08], edi
        goto loc_005D1441;  // 005D143D jmp 0x005D1441
    }
    c.eax = 0u;  // 005D143F xor eax, eax
loc_005D1441:
    Push(c, c.ebx);  // 005D1441 push ebx
    Push(c, c.eax);  // 005D1442 push eax
    Push(c, c.edi);  // 005D1443 push edi
    Push(c, c.ebx);  // 005D1444 push ebx
    Push(c, c.ebx);  // 005D1445 push ebx
    Push(c, c.ebx);  // 005D1446 push ebx
    CallAt(c, R32(0x92216Cu), 0x005D144D);  // 005D1447 call [0x0092216C]
    c.ecx = R32(c.esp + 0x30u);  // 005D144D mov ecx, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 005D1451 add esp, 0x18
    c.esi = c.esi + 1u;  // 005D1454 inc esi
    c.eax = 0u;  // 005D1455 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005D1459 setl al
    if (c.eax != c.ebx) goto loc_005D13F7;  // 005D145E jnz 0x005D13F7
    c.edi = Pop(c);  // 005D1460 pop edi
loc_005D1461:
    c.eax = R32(c.esp + 0xCu);  // 005D1461 mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 005D1465 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 005D1468 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 005D1470 pop ebx
    if (ua != ub) {  // 005D1471 jz 0x005D147C
        Push(c, c.eax);  // 005D1473 push eax
        CallAt(c, 0x002F5E10, 0x005D1479);  // 005D1474 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D1479 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 005D147C mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 005D1480 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 005D1487 add esp, 0x1C
    return Ret(c);  // 005D148A ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005DD390) { decomp::BroLvl_gela_RemoveFromKeyArrays(ctx); }
DECOMP_FUNC(005E1DD0) { decomp::BroLvl_gela_AddToKeyArray(ctx); }
DECOMP_FUNC(00601E40) { decomp::LevelScript_gela_ModuleEntry(ctx); }
DECOMP_FUNC(006025B0) { decomp::ScrCall_SendGameMessageBoldCStr_GELA(ctx); }
DECOMP_FUNC(00602BD0) { decomp::Scr_StartThread_ent_arrent_f_f_str_hash_GELA(ctx); }
DECOMP_FUNC(005BBC50) { decomp::LevelScript_kasserine_pass_AnimHandles_gela_walk_drones(ctx); }
DECOMP_FUNC(005BBFF0) { decomp::LevelScript_kasserine_pass_AnimHandles_gela_walk_drones_5BBFF0(ctx); }
DECOMP_FUNC(005BC640) { decomp::LevelScript_gela_AnimHandles_oran_halftrack_gunner(ctx); }
DECOMP_FUNC(005BC970) { decomp::BroLvl_gela_AnimCallByNames(ctx); }
DECOMP_FUNC(005E70F0) { decomp::BroLvl_gela_Event3MgHideTrigger(ctx); }
DECOMP_FUNC(005E7D80) { decomp::BroLvl_gela_Event0WaterMortars(ctx); }
DECOMP_FUNC(005EBD80) { decomp::BroLvl_gela_RegisterFourKeys(ctx); }
DECOMP_FUNC(005EC640) { decomp::BroLvl_kasserine_RegisterKey5EC640_GELA(ctx); }
DECOMP_FUNC(005EC7A0) { decomp::BroLvl_kasserine_RegisterKey5EC7A0_GELA(ctx); }
DECOMP_FUNC(005EC900) { decomp::BroLvl_kasserine_RegisterKey5EC900_GELA(ctx); }
DECOMP_FUNC(005ECA60) { decomp::BroLvl_kasserine_RegisterKey5ECA60_GELA(ctx); }
DECOMP_FUNC(005ECBC0) { decomp::BroLvl_kasserine_RegisterKey5ECBC0_GELA(ctx); }
DECOMP_FUNC(005C2840) { decomp::BroLvl_gela_SetKeyField_BEE60(ctx); }
DECOMP_FUNC(005C2880) { decomp::BroLvl_gela_SetKeyField_BEE60_5C2880(ctx); }
DECOMP_FUNC(005C6BA0) { decomp::LevelScript_liberator_CallFunctionByHash_GELA(ctx); }
DECOMP_FUNC(005C6EC0) { decomp::BroLvl_gela_SetKeyField_BEE60_5C6EC0(ctx); }
DECOMP_FUNC(005C8EF0) { decomp::Scr_StartThread_ent_GELA_2(ctx); }
DECOMP_FUNC(005C9AF0) { decomp::BroLvl_gela_Event3MgHideTrigger_5C9AF0(ctx); }
DECOMP_FUNC(005C9DA0) { decomp::BroLvl_gela_Event3MgHideTrigger_5C9DA0(ctx); }
DECOMP_FUNC(005D4E60) { decomp::BroLvl_gela_Event3MgHideTrigger_5D4E60(ctx); }
DECOMP_FUNC(005D1380) { decomp::BroLvl_gela_Event3MgHideTrigger_5D1380(ctx); }
