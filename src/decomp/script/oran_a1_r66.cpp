// script / ORAN mission section, agent 1 round 66: oran functions whose code is the same, instruction for
// instruction, as a mission script function already decompiled (only the addresses differ: the section's own
// callees, globals, keys and return addresses), generated from that function's body with every address moved
// to the copy's own and checked against the copy's listing line by line.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_oran_RegisterFourKeys (004960D0): four keys of the level's map (HashMap_Index_PROLOGUE_4641E0) each found or inserted (HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2) (the same code as BroLvl_oran_RegisterFourKeys, 0x00495F10, of ORAN)
void BroLvl_oran_RegisterFourKeys(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 004960D0 sub esp, 0x10
    c.ecx = R32(0x921D04u);  // 004960D3 mov ecx, [0x00921D04]
    Push(c, c.ebx);  // 004960D9 push ebx
    Push(c, c.ebp);  // 004960DA push ebp
    Push(c, c.esi);  // 004960DB push esi
    Push(c, c.edi);  // 004960DC push edi
    c.eax = c.esp + 0x10u;  // 004960DD lea eax, [esp+0x10]
    c.edi = 0x79066636u;  // 004960E1 mov edi, 0x79066636
    c.ebx = 0x1C593687u;  // 004960E6 mov ebx, 0x1C593687
    Push(c, c.eax);  // 004960EB push eax
    c.ecx = c.ecx + 0x19Cu;  // 004960EC add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.edi);  // 004960F2 mov [esp+0x1C], edi
    W32(c.esp + 0x14u, c.ebx);  // 004960F6 mov [esp+0x14], ebx
    CallAt(c, 0x004641E0, 0x004960FF);  // 004960FA call 0x004641E0
    c.ecx = c.esp + 0x18u;  // 004960FF lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00496103 push ecx
    c.esi = c.eax;  // 00496104 mov esi, eax
    c.edx = c.esp + 0x14u;  // 00496106 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0049610A push edx
    c.ecx = c.esi;  // 0049610B mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00496112);  // 0049610D call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 00496112 mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 00496116 mov ecx, [esi+0x08]
    c.ebp = 0u;  // 00496119 xor ebp, ebp
    if (c.eax == c.ecx) {  // 0049611D jnz 0x0049613A
        c.eax = c.esp + 0x18u;  // 0049611F lea eax, [esp+0x18]
        Push(c, c.eax);  // 00496123 push eax
        c.ecx = c.esp + 0x14u;  // 00496124 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00496128 push ecx
        c.ecx = c.esi;  // 00496129 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 0049612B mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebp);  // 0049612F mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00496138);  // 00496133 call 0x004608A0
        c.eax = R32(c.eax);  // 00496138 mov eax, [eax]
    }
    c.edx = R32(0x8C69F4u);  // 0049613A mov edx, [0x008C69F4]
    W32(c.eax + 0xCu, c.edx);  // 00496140 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00496143 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00496149 lea eax, [esp+0x18]
    c.edi = 0x13C7DEF0u;  // 0049614D mov edi, 0x13C7DEF0
    Push(c, c.eax);  // 00496152 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00496153 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 00496159 mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.ebx);  // 0049615D mov [esp+0x1C], ebx
    CallAt(c, 0x004641E0, 0x00496166);  // 00496161 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00496166 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0049616A push ecx
    c.esi = c.eax;  // 0049616B mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0049616D lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00496171 push edx
    c.ecx = c.esi;  // 00496172 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00496179);  // 00496174 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00496179 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00496180 jnz 0x0049619D
        c.eax = c.esp + 0x18u;  // 00496182 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00496186 push eax
        c.ecx = c.esp + 0x14u;  // 00496187 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0049618B push ecx
        c.ecx = c.esi;  // 0049618C mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 0049618E mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebp);  // 00496192 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049619B);  // 00496196 call 0x004608A0
        c.eax = R32(c.eax);  // 0049619B mov eax, [eax]
    }
    c.edx = R32(0x8C69DCu);  // 0049619D mov edx, [0x008C69DC]
    W32(c.eax + 0xCu, c.edx);  // 004961A3 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 004961A6 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 004961AC lea eax, [esp+0x18]
    c.edi = 0x13C3DEC5u;  // 004961B0 mov edi, 0x13C3DEC5
    Push(c, c.eax);  // 004961B5 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004961B6 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 004961BC mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.ebx);  // 004961C0 mov [esp+0x1C], ebx
    CallAt(c, 0x004641E0, 0x004961C9);  // 004961C4 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004961C9 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004961CD push ecx
    c.esi = c.eax;  // 004961CE mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004961D0 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004961D4 push edx
    c.ecx = c.esi;  // 004961D5 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004961DC);  // 004961D7 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004961DC mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004961E3 jnz 0x00496200
        c.eax = c.esp + 0x18u;  // 004961E5 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004961E9 push eax
        c.ecx = c.esp + 0x14u;  // 004961EA lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004961EE push ecx
        c.ecx = c.esi;  // 004961EF mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 004961F1 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebp);  // 004961F5 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004961FE);  // 004961F9 call 0x004608A0
        c.eax = R32(c.eax);  // 004961FE mov eax, [eax]
    }
    c.edx = R32(0x8C69E8u);  // 00496200 mov edx, [0x008C69E8]
    W32(c.eax + 0xCu, c.edx);  // 00496206 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00496209 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 0049620F lea eax, [esp+0x18]
    c.edi = 0x5BCA272Cu;  // 00496213 mov edi, 0x5BCA272C
    Push(c, c.eax);  // 00496218 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00496219 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 0049621F mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.ebx);  // 00496223 mov [esp+0x1C], ebx
    CallAt(c, 0x004641E0, 0x0049622C);  // 00496227 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0049622C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00496230 push ecx
    c.esi = c.eax;  // 00496231 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00496233 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00496237 push edx
    c.ecx = c.esi;  // 00496238 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049623F);  // 0049623A call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049623F mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00496246 jnz 0x00496274
        c.eax = c.esp + 0x18u;  // 00496248 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0049624C push eax
        c.ecx = c.esp + 0x14u;  // 0049624D lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00496251 push ecx
        c.ecx = c.esi;  // 00496252 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 00496254 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebp);  // 00496258 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00496261);  // 0049625C call 0x004608A0
        c.eax = R32(c.eax);  // 00496261 mov eax, [eax]
        c.edx = R32(0x8C6988u);  // 00496263 mov edx, [0x008C6988]
        c.edi = Pop(c);  // 00496269 pop edi
        c.esi = Pop(c);  // 0049626A pop esi
        c.ebp = Pop(c);  // 0049626B pop ebp
        W32(c.eax + 0xCu, c.edx);  // 0049626C mov [eax+0x0C], edx
        c.ebx = Pop(c);  // 0049626F pop ebx
        c.esp = c.esp + 0x10u;  // 00496270 add esp, 0x10
        return Ret(c);  // 00496273 ret
    }
    c.ecx = R32(0x8C6988u);  // 00496274 mov ecx, [0x008C6988]
    c.edi = Pop(c);  // 0049627A pop edi
    c.esi = Pop(c);  // 0049627B pop esi
    c.ebp = Pop(c);  // 0049627C pop ebp
    W32(c.eax + 0xCu, c.ecx);  // 0049627D mov [eax+0x0C], ecx
    c.ebx = Pop(c);  // 00496280 pop ebx
    c.esp = c.esp + 0x10u;  // 00496281 add esp, 0x10
    return Ret(c);  // 00496284 ret
}

// BroLvl_oran_RegisterKey496320 (00496320): one key of the level's map (HashMap_Index_PROLOGUE_4641E0) found or inserted (HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2) (the same code as BroLvl_oran_RegisterKey496290, 0x00496290, of ORAN)
void BroLvl_oran_RegisterKey496320(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00496320 sub esp, 0x10
    c.ecx = R32(0x921D04u);  // 00496323 mov ecx, [0x00921D04]
    Push(c, c.esi);  // 00496329 push esi
    c.eax = c.esp + 0x4u;  // 0049632A lea eax, [esp+0x04]
    Push(c, c.eax);  // 0049632E push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049632F add ecx, 0x19C
    W32(c.esp + 0x10u, 0x5BCA272Cu);  // 00496335 mov dword ptr [esp+0x10], 0x5BCA272C
    W32(c.esp + 0x8u, 0xCE66BCD9u);  // 0049633D mov dword ptr [esp+0x08], 0xCE66BCD9
    CallAt(c, 0x004641E0, 0x0049634A);  // 00496345 call 0x004641E0
    c.ecx = c.esp + 0xCu;  // 0049634A lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0049634E push ecx
    c.esi = c.eax;  // 0049634F mov esi, eax
    c.edx = c.esp + 0x8u;  // 00496351 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00496355 push edx
    c.ecx = c.esi;  // 00496356 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049635D);  // 00496358 call 0x0045E6D0
    c.eax = R32(c.esp + 0x4u);  // 0049635D mov eax, [esp+0x04]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00496364 jnz 0x00496397
        c.eax = c.esp + 0xCu;  // 00496366 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0049636A push eax
        c.ecx = c.esp + 0x8u;  // 0049636B lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 0049636F push ecx
        c.ecx = c.esi;  // 00496370 mov ecx, esi
        W32(c.esp + 0x14u, 0x5BCA272Cu);  // 00496372 mov dword ptr [esp+0x14], 0x5BCA272C
        W32(c.esp + 0x18u, 0x0u);  // 0049637A mov dword ptr [esp+0x18], 0x00
        CallAt(c, 0x004608A0, 0x00496387);  // 00496382 call 0x004608A0
        c.eax = R32(c.eax);  // 00496387 mov eax, [eax]
        c.edx = R32(0x8C6994u);  // 00496389 mov edx, [0x008C6994]
        W32(c.eax + 0xCu, c.edx);  // 0049638F mov [eax+0x0C], edx
        c.esi = Pop(c);  // 00496392 pop esi
        c.esp = c.esp + 0x10u;  // 00496393 add esp, 0x10
        return Ret(c);  // 00496396 ret
    }
    c.ecx = R32(0x8C6994u);  // 00496397 mov ecx, [0x008C6994]
    W32(c.eax + 0xCu, c.ecx);  // 0049639D mov [eax+0x0C], ecx
    c.esi = Pop(c);  // 004963A0 pop esi
    c.esp = c.esp + 0x10u;  // 004963A1 add esp, 0x10
    return Ret(c);  // 004963A4 ret
}

// std_vector_InsertN4_ORAN (004B1EB0): (ecx vector of words, where, n, value*; ret 0xC) n copies of the value inserted at where, the block regrown when needed (std_vector_Xlen_PROLOGUE past the maximum) (the same code as std_vector_InsertN4_PROLOGUE, 0x0045ECC0, of PROLOGUE)
void std_vector_InsertN4_ORAN(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 004B1EB0 push ebp
    c.ebp = c.esp;  // 004B1EB1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 004B1EB3 push 0xFFFFFFFF
    Push(c, 0x343260u);  // 004B1EB5 push 0x343260
    c.eax = R32(c.fs_base);  // 004B1EBA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B1EC0 push eax
    W32(c.fs_base, c.esp);  // 004B1EC1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 004B1EC8 sub esp, 0x0C
    c.eax = R32(c.ebp + 0x10u);  // 004B1ECB mov eax, [ebp+0x10]
    Push(c, c.ebx);  // 004B1ECE push ebx
    Push(c, c.esi);  // 004B1ECF push esi
    c.esi = c.ecx;  // 004B1ED0 mov esi, ecx
    c.edx = R32(c.esi + 0x4u);  // 004B1ED2 mov edx, [esi+0x04]
    ua = c.edx;
    c.ecx = R32(c.eax);  // 004B1ED7 mov ecx, [eax]
    Push(c, c.edi);  // 004B1ED9 push edi
    W32(c.ebp - 0x10u, c.esp);  // 004B1EDA mov [ebp-0x10], esp
    W32(c.ebp + 0x10u, c.ecx);  // 004B1EDD mov [ebp+0x10], ecx
    if (ua == 0) {  // 004B1EE0 jnz 0x004B1EE6
        c.eax = 0u;  // 004B1EE2 xor eax, eax
        goto loc_004B1EEE;  // 004B1EE4 jmp 0x004B1EEE
    }
    c.eax = R32(c.esi + 0xCu);  // 004B1EE6 mov eax, [esi+0x0C]
    c.eax = c.eax - c.edx;  // 004B1EE9 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 004B1EEB sar eax, 0x02
loc_004B1EEE:
    c.ebx = R32(c.ebp + 0xCu);  // 004B1EEE mov ebx, [ebp+0x0C]
    if (c.ebx == 0) goto loc_004B20E3;  // 004B1EF3 jz 0x004B20E3
    if (c.edx == 0) {  // 004B1EFB jnz 0x004B1F01
        c.ecx = 0u;  // 004B1EFD xor ecx, ecx
        goto loc_004B1F09;  // 004B1EFF jmp 0x004B1F09
    }
    c.ecx = R32(c.esi + 0x8u);  // 004B1F01 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 004B1F04 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 004B1F06 sar ecx, 0x02
loc_004B1F09:
    c.edi = 0x3FFFFFFFu;  // 004B1F09 mov edi, 0x3FFFFFFF
    c.edi = c.edi - c.ecx;  // 004B1F0E sub edi, ecx
    if (c.edi < c.ebx) {  // 004B1F12 jnb 0x004B1F1B
        c.ecx = c.esi;  // 004B1F14 mov ecx, esi
        CallAt(c, 0x0045EB70, 0x004B1F1B);  // 004B1F16 call 0x0045EB70
    }
    if (c.edx == 0) {  // 004B1F1D jnz 0x004B1F23
        c.ecx = 0u;  // 004B1F1F xor ecx, ecx
        goto loc_004B1F2B;  // 004B1F21 jmp 0x004B1F2B
    }
    c.ecx = R32(c.esi + 0x8u);  // 004B1F23 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 004B1F26 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 004B1F28 sar ecx, 0x02
loc_004B1F2B:
    c.ecx = c.ecx + c.ebx;  // 004B1F2B add ecx, ebx
    if (c.eax >= c.ecx) goto loc_004B2036;  // 004B1F2F jnb 0x004B2036
    c.ecx = c.eax;  // 004B1F35 mov ecx, eax
    c.ecx = c.ecx >> 1u;  // 004B1F37 shr ecx, 0x01
    c.edi = 0x3FFFFFFFu;  // 004B1F39 mov edi, 0x3FFFFFFF
    c.edi = c.edi - c.ecx;  // 004B1F3E sub edi, ecx
    if (c.edi < c.eax) {  // 004B1F42 jnb 0x004B1F48
        c.eax = 0u;  // 004B1F44 xor eax, eax
        goto loc_004B1F4A;  // 004B1F46 jmp 0x004B1F4A
    }
    c.eax = c.eax + c.ecx;  // 004B1F48 add eax, ecx
loc_004B1F4A:
    if (c.edx == 0) {  // 004B1F4C jnz 0x004B1F52
        c.ecx = 0u;  // 004B1F4E xor ecx, ecx
        goto loc_004B1F5A;  // 004B1F50 jmp 0x004B1F5A
    }
    c.ecx = R32(c.esi + 0x8u);  // 004B1F52 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 004B1F55 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 004B1F57 sar ecx, 0x02
loc_004B1F5A:
    c.ecx = c.ecx + c.ebx;  // 004B1F5A add ecx, ebx
    if (c.eax >= c.ecx) goto loc_004B1F72;  // 004B1F5E jnb 0x004B1F72
    if (c.edx == 0) {  // 004B1F62 jnz 0x004B1F68
        c.eax = 0u;  // 004B1F64 xor eax, eax
        goto loc_004B1F70;  // 004B1F66 jmp 0x004B1F70
    }
    c.eax = R32(c.esi + 0x8u);  // 004B1F68 mov eax, [esi+0x08]
    c.eax = c.eax - c.edx;  // 004B1F6B sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 004B1F6D sar eax, 0x02
loc_004B1F70:
    c.eax = c.eax + c.ebx;  // 004B1F70 add eax, ebx
loc_004B1F72:
    c.eax = c.eax << 2u;  // 004B1F72 shl eax, 0x02
    Push(c, 0x4u);  // 004B1F75 push 0x04
    Push(c, c.eax);  // 004B1F77 push eax
    W32(c.ebp - 0x14u, c.eax);  // 004B1F78 mov [ebp-0x14], eax
    CallAt(c, 0x002FB3D0, 0x004B1F80);  // 004B1F7B call 0x002FB3D0
    c.edx = R32(c.ebp + 0x8u);  // 004B1F80 mov edx, [ebp+0x08]
    c.ecx = R32(c.ebp + 0x8u);  // 004B1F83 mov ecx, [ebp+0x08]
    Push(c, c.edx);  // 004B1F86 push edx
    c.edi = c.eax;  // 004B1F87 mov edi, eax
    c.eax = R32(c.esi + 0x4u);  // 004B1F89 mov eax, [esi+0x04]
    Push(c, c.esi);  // 004B1F8C push esi
    Push(c, c.edi);  // 004B1F8D push edi
    Push(c, c.ecx);  // 004B1F8E push ecx
    Push(c, c.eax);  // 004B1F8F push eax
    W32(c.ebp - 0x18u, c.edi);  // 004B1F90 mov [ebp-0x18], edi
    W32(c.ebp - 0x4u, 0x0u);  // 004B1F93 mov dword ptr [ebp-0x04], 0x00
    CallAt(c, 0x004B1230, 0x004B1F9F);  // 004B1F9A call 0x004B1230
    c.edx = R32(c.ebp + 0x8u);  // 004B1F9F mov edx, [ebp+0x08]
    c.esp = c.esp + 0x1Cu;  // 004B1FA2 add esp, 0x1C
    Push(c, c.edx);  // 004B1FA5 push edx
    Push(c, c.esi);  // 004B1FA6 push esi
    c.ecx = c.ebp + 0x10u;  // 004B1FA7 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 004B1FAA push ecx
    Push(c, c.ebx);  // 004B1FAB push ebx
    Push(c, c.eax);  // 004B1FAC push eax
    W32(c.ebp + 0xCu, c.eax);  // 004B1FAD mov [ebp+0x0C], eax
    CallAt(c, 0x0045D6E0, 0x004B1FB5);  // 004B1FB0 call 0x0045D6E0
    c.edx = R32(c.ebp + 0xCu);  // 004B1FB5 mov edx, [ebp+0x0C]
    c.ecx = R32(c.esi + 0x8u);  // 004B1FB8 mov ecx, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 004B1FBB add esp, 0x14
    c.eax = c.edx + c.ebx * 4;  // 004B1FBE lea eax, [edx+ebx*4]
    c.edx = R32(c.ebp + 0x8u);  // 004B1FC1 mov edx, [ebp+0x08]
    Push(c, c.edx);  // 004B1FC4 push edx
    Push(c, c.esi);  // 004B1FC5 push esi
    Push(c, c.eax);  // 004B1FC6 push eax
    c.eax = R32(c.ebp + 0x8u);  // 004B1FC7 mov eax, [ebp+0x08]
    Push(c, c.ecx);  // 004B1FCA push ecx
    Push(c, c.eax);  // 004B1FCB push eax
    CallAt(c, 0x004B1230, 0x004B1FD1);  // 004B1FCC call 0x004B1230
    c.ecx = R32(c.esi + 0x4u);  // 004B1FD1 mov ecx, [esi+0x04]
    c.esp = c.esp + 0x14u;  // 004B1FD4 add esp, 0x14
    ua = c.ecx;
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 004B1FD9 mov dword ptr [ebp-0x04], 0xFFFFFFFF
    if (ua == 0) {  // 004B1FE0 jnz 0x004B1FE6
        c.eax = 0u;  // 004B1FE2 xor eax, eax
        goto loc_004B1FEE;  // 004B1FE4 jmp 0x004B1FEE
    }
    c.eax = R32(c.esi + 0x8u);  // 004B1FE6 mov eax, [esi+0x08]
    c.eax = c.eax - c.ecx;  // 004B1FE9 sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 004B1FEB sar eax, 0x02
loc_004B1FEE:
    c.ebx = c.ebx + c.eax;  // 004B1FEE add ebx, eax
    if (c.ecx != 0) {  // 004B1FF2 jz 0x004B1FFD
        Push(c, c.ecx);  // 004B1FF4 push ecx
        CallAt(c, 0x002F5E10, 0x004B1FFA);  // 004B1FF5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004B1FFA add esp, 0x04
    }
    c.ecx = R32(c.ebp - 0x14u);  // 004B1FFD mov ecx, [ebp-0x14]
    c.ecx = c.ecx + c.edi;  // 004B2000 add ecx, edi
    c.edx = c.edi + c.ebx * 4;  // 004B2002 lea edx, [edi+ebx*4]
    W32(c.esi + 0xCu, c.ecx);  // 004B2005 mov [esi+0x0C], ecx
    W32(c.esi + 0x8u, c.edx);  // 004B2008 mov [esi+0x08], edx
    W32(c.esi + 0x4u, c.edi);  // 004B200B mov [esi+0x04], edi
    c.ecx = R32(c.ebp - 0xCu);  // 004B200E mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 004B2011 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 004B2018 pop edi
    c.esi = Pop(c);  // 004B2019 pop esi
    c.ebx = Pop(c);  // 004B201A pop ebx
    c.esp = c.ebp;  // 004B201B mov esp, ebp
    c.ebp = Pop(c);  // 004B201D pop ebp
    return Ret(c, 0xC);  // 004B201E ret 0x0C
loc_004B2036:
    c.eax = R32(c.esi + 0x8u);  // 004B2036 mov eax, [esi+0x08]
    c.edi = R32(c.ebp + 0x8u);  // 004B2039 mov edi, [ebp+0x08]
    c.ecx = c.eax;  // 004B203C mov ecx, eax
    c.ecx = c.ecx - c.edi;  // 004B203E sub ecx, edi
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 004B2040 sar ecx, 0x02
    ua = c.ecx; ub = c.ebx;
    c.ecx = c.ebx * 4;  // 004B2045 lea ecx, [ebx*4]
    W32(c.ebp + 0x8u, c.ecx);  // 004B204C mov [ebp+0x08], ecx
    c.edx = R32(c.ebp + 0x8u);  // 004B204F mov edx, [ebp+0x08]
    Push(c, c.edx);  // 004B2052 push edx
    W32(c.ebp + 0xCu, c.eax);  // 004B2053 mov [ebp+0x0C], eax
    Push(c, c.esi);  // 004B2056 push esi
    if (ua < ub) {  // 004B2057 jnb 0x004B20B6
        c.ecx = c.ecx + c.edi;  // 004B2059 add ecx, edi
        Push(c, c.ecx);  // 004B205B push ecx
        Push(c, c.eax);  // 004B205C push eax
        Push(c, c.edi);  // 004B205D push edi
        CallAt(c, 0x004B1230, 0x004B2063);  // 004B205E call 0x004B1230
        c.eax = R32(c.esi + 0x8u);  // 004B2063 mov eax, [esi+0x08]
        c.edx = c.eax;  // 004B2066 mov edx, eax
        c.esp = c.esp + 0x14u;  // 004B2068 add esp, 0x14
        c.edx = c.edx - c.edi;  // 004B206B sub edx, edi
        c.ecx = c.ebp + 0x10u;  // 004B206D lea ecx, [ebp+0x10]
        Push(c, c.ecx);  // 004B2070 push ecx
        c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 004B2071 sar edx, 0x02
        c.ebx = c.ebx - c.edx;  // 004B2074 sub ebx, edx
        Push(c, c.ebx);  // 004B2076 push ebx
        Push(c, c.eax);  // 004B2077 push eax
        c.ecx = c.esi;  // 004B2078 mov ecx, esi
        W32(c.ebp - 0x4u, 0x2u);  // 004B207A mov dword ptr [ebp-0x04], 0x02
        CallAt(c, 0x0045E5D0, 0x004B2086);  // 004B2081 call 0x0045E5D0
        c.ebx = R32(c.esi + 0x8u);  // 004B2086 mov ebx, [esi+0x08]
        c.eax = R32(c.ebp + 0x8u);  // 004B2089 mov eax, [ebp+0x08]
        c.ebx = c.ebx + c.eax;  // 004B208C add ebx, eax
        W32(c.esi + 0x8u, c.ebx);  // 004B208E mov [esi+0x08], ebx
        c.ecx = c.ebp + 0x10u;  // 004B2091 lea ecx, [ebp+0x10]
        c.esi = c.ebx;  // 004B2094 mov esi, ebx
        Push(c, c.ecx);  // 004B2096 push ecx
        c.esi = c.esi - c.eax;  // 004B2097 sub esi, eax
        Push(c, c.esi);  // 004B2099 push esi
        Push(c, c.edi);  // 004B209A push edi
        CallAt(c, 0x004AFBA0, 0x004B20A0);  // 004B209B call 0x004AFBA0
        c.esp = c.esp + 0xCu;  // 004B20A0 add esp, 0x0C
        c.ecx = R32(c.ebp - 0xCu);  // 004B20A3 mov ecx, [ebp-0x0C]
        W32(c.fs_base, c.ecx);  // 004B20A6 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 004B20AD pop edi
        c.esi = Pop(c);  // 004B20AE pop esi
        c.ebx = Pop(c);  // 004B20AF pop ebx
        c.esp = c.ebp;  // 004B20B0 mov esp, ebp
        c.ebp = Pop(c);  // 004B20B2 pop ebp
        return Ret(c, 0xC);  // 004B20B3 ret 0x0C
    }
    Push(c, c.eax);  // 004B20B6 push eax
    c.ebx = c.eax;  // 004B20B7 mov ebx, eax
    c.ebx = c.ebx - c.ecx;  // 004B20B9 sub ebx, ecx
    Push(c, c.eax);  // 004B20BB push eax
    Push(c, c.ebx);  // 004B20BC push ebx
    CallAt(c, 0x004B1230, 0x004B20C2);  // 004B20BD call 0x004B1230
    W32(c.esi + 0x8u, c.eax);  // 004B20C2 mov [esi+0x08], eax
    c.eax = R32(c.ebp + 0xCu);  // 004B20C5 mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 004B20C8 push eax
    Push(c, c.ebx);  // 004B20C9 push ebx
    Push(c, c.edi);  // 004B20CA push edi
    CallAt(c, 0x004B0DC0, 0x004B20D0);  // 004B20CB call 0x004B0DC0
    c.edx = R32(c.ebp + 0x8u);  // 004B20D0 mov edx, [ebp+0x08]
    c.ecx = c.ebp + 0x10u;  // 004B20D3 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 004B20D6 push ecx
    c.edx = c.edx + c.edi;  // 004B20D7 add edx, edi
    Push(c, c.edx);  // 004B20D9 push edx
    Push(c, c.edi);  // 004B20DA push edi
    CallAt(c, 0x004AFBA0, 0x004B20E0);  // 004B20DB call 0x004AFBA0
    c.esp = c.esp + 0x2Cu;  // 004B20E0 add esp, 0x2C
loc_004B20E3:
    c.ecx = R32(c.ebp - 0xCu);  // 004B20E3 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 004B20E6 pop edi
    c.esi = Pop(c);  // 004B20E7 pop esi
    W32(c.fs_base, c.ecx);  // 004B20E8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004B20EF pop ebx
    c.esp = c.ebp;  // 004B20F0 mov esp, ebp
    c.ebp = Pop(c);  // 004B20F2 pop ebp
    return Ret(c, 0xC);  // 004B20F3 ret 0x0C
}

// std_vector_InsertN4_Catch_ORAN (004B2021): a catch block of std_vector_InsertN4_PROLOGUE: the new block freed (Scr_Free) (the same code as std_vector_InsertN4_Catch, 0x0045EE31, of PROLOGUE)
void std_vector_InsertN4_Catch_ORAN(X86Context& c) {
    c.eax = R32(c.ebp - 0x18u);  // 004B2021 mov eax, [ebp-0x18]
    Push(c, c.eax);  // 004B2024 push eax
    CallAt(c, 0x002F5E10, 0x004B202A);  // 004B2025 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 004B202A add esp, 0x04
    return Jump(c, 0x004B202D);  // 004B202A runs on into 004B202D
}

// std_vector_InsertN4_ORAN_InPlace (004B202D): the part of std_vector_InsertN4_PROLOGUE that inserts within the capacity: the tail moved (std_copy_backward_u32, std_uninitialized_copy_u32) and the gap filled (std_fill_u32, BroLvl_prologue_UninitFillN); ret 0xC (the same code as std_vector_InsertN4_PROLOGUE_InPlace, 0x0045EE3D, of PROLOGUE)
void std_vector_InsertN4_ORAN_InPlace(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 004B202D push 0x00
    Push(c, 0x0u);  // 004B202F push 0x00
    CallAt(c, 0x001F2302, 0x004B2036);  // 004B2031 call 0x001F2302
    c.eax = R32(c.esi + 0x8u);  // 004B2036 mov eax, [esi+0x08]
    c.edi = R32(c.ebp + 0x8u);  // 004B2039 mov edi, [ebp+0x08]
    c.ecx = c.eax;  // 004B203C mov ecx, eax
    c.ecx = c.ecx - c.edi;  // 004B203E sub ecx, edi
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 004B2040 sar ecx, 0x02
    ua = c.ecx; ub = c.ebx;
    c.ecx = c.ebx * 4;  // 004B2045 lea ecx, [ebx*4]
    W32(c.ebp + 0x8u, c.ecx);  // 004B204C mov [ebp+0x08], ecx
    c.edx = R32(c.ebp + 0x8u);  // 004B204F mov edx, [ebp+0x08]
    Push(c, c.edx);  // 004B2052 push edx
    W32(c.ebp + 0xCu, c.eax);  // 004B2053 mov [ebp+0x0C], eax
    Push(c, c.esi);  // 004B2056 push esi
    if (ua < ub) {  // 004B2057 jnb 0x004B20B6
        c.ecx = c.ecx + c.edi;  // 004B2059 add ecx, edi
        Push(c, c.ecx);  // 004B205B push ecx
        Push(c, c.eax);  // 004B205C push eax
        Push(c, c.edi);  // 004B205D push edi
        CallAt(c, 0x004B1230, 0x004B2063);  // 004B205E call 0x004B1230
        c.eax = R32(c.esi + 0x8u);  // 004B2063 mov eax, [esi+0x08]
        c.edx = c.eax;  // 004B2066 mov edx, eax
        c.esp = c.esp + 0x14u;  // 004B2068 add esp, 0x14
        c.edx = c.edx - c.edi;  // 004B206B sub edx, edi
        c.ecx = c.ebp + 0x10u;  // 004B206D lea ecx, [ebp+0x10]
        Push(c, c.ecx);  // 004B2070 push ecx
        c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 004B2071 sar edx, 0x02
        c.ebx = c.ebx - c.edx;  // 004B2074 sub ebx, edx
        Push(c, c.ebx);  // 004B2076 push ebx
        Push(c, c.eax);  // 004B2077 push eax
        c.ecx = c.esi;  // 004B2078 mov ecx, esi
        W32(c.ebp - 0x4u, 0x2u);  // 004B207A mov dword ptr [ebp-0x04], 0x02
        CallAt(c, 0x0045E5D0, 0x004B2086);  // 004B2081 call 0x0045E5D0
        c.ebx = R32(c.esi + 0x8u);  // 004B2086 mov ebx, [esi+0x08]
        c.eax = R32(c.ebp + 0x8u);  // 004B2089 mov eax, [ebp+0x08]
        c.ebx = c.ebx + c.eax;  // 004B208C add ebx, eax
        W32(c.esi + 0x8u, c.ebx);  // 004B208E mov [esi+0x08], ebx
        c.ecx = c.ebp + 0x10u;  // 004B2091 lea ecx, [ebp+0x10]
        c.esi = c.ebx;  // 004B2094 mov esi, ebx
        Push(c, c.ecx);  // 004B2096 push ecx
        c.esi = c.esi - c.eax;  // 004B2097 sub esi, eax
        Push(c, c.esi);  // 004B2099 push esi
        Push(c, c.edi);  // 004B209A push edi
        CallAt(c, 0x004AFBA0, 0x004B20A0);  // 004B209B call 0x004AFBA0
        c.esp = c.esp + 0xCu;  // 004B20A0 add esp, 0x0C
        c.ecx = R32(c.ebp - 0xCu);  // 004B20A3 mov ecx, [ebp-0x0C]
        W32(c.fs_base, c.ecx);  // 004B20A6 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 004B20AD pop edi
        c.esi = Pop(c);  // 004B20AE pop esi
        c.ebx = Pop(c);  // 004B20AF pop ebx
        c.esp = c.ebp;  // 004B20B0 mov esp, ebp
        c.ebp = Pop(c);  // 004B20B2 pop ebp
        return Ret(c, 0xC);  // 004B20B3 ret 0x0C
    }
    Push(c, c.eax);  // 004B20B6 push eax
    c.ebx = c.eax;  // 004B20B7 mov ebx, eax
    c.ebx = c.ebx - c.ecx;  // 004B20B9 sub ebx, ecx
    Push(c, c.eax);  // 004B20BB push eax
    Push(c, c.ebx);  // 004B20BC push ebx
    CallAt(c, 0x004B1230, 0x004B20C2);  // 004B20BD call 0x004B1230
    W32(c.esi + 0x8u, c.eax);  // 004B20C2 mov [esi+0x08], eax
    c.eax = R32(c.ebp + 0xCu);  // 004B20C5 mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 004B20C8 push eax
    Push(c, c.ebx);  // 004B20C9 push ebx
    Push(c, c.edi);  // 004B20CA push edi
    CallAt(c, 0x004B0DC0, 0x004B20D0);  // 004B20CB call 0x004B0DC0
    c.edx = R32(c.ebp + 0x8u);  // 004B20D0 mov edx, [ebp+0x08]
    c.ecx = c.ebp + 0x10u;  // 004B20D3 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 004B20D6 push ecx
    c.edx = c.edx + c.edi;  // 004B20D7 add edx, edi
    Push(c, c.edx);  // 004B20D9 push edx
    Push(c, c.edi);  // 004B20DA push edi
    CallAt(c, 0x004AFBA0, 0x004B20E0);  // 004B20DB call 0x004AFBA0
    c.esp = c.esp + 0x2Cu;  // 004B20E0 add esp, 0x2C
    c.ecx = R32(c.ebp - 0xCu);  // 004B20E3 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 004B20E6 pop edi
    c.esi = Pop(c);  // 004B20E7 pop esi
    W32(c.fs_base, c.ecx);  // 004B20E8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004B20EF pop ebx
    c.esp = c.ebp;  // 004B20F0 mov esp, ebp
    c.ebp = Pop(c);  // 004B20F2 pop ebp
    return Ret(c, 0xC);  // 004B20F3 ret 0x0C
}

// std_vector_InsertN4_ORAN_4B21A0 (004B21A0): (ecx vector of words, where, n, value*; ret 0xC) n copies of the value inserted at where, the block regrown when needed (std_vector_Xlen_PROLOGUE past the maximum) (the same code as std_vector_InsertN4_PROLOGUE, 0x0045ECC0, of PROLOGUE)
void std_vector_InsertN4_ORAN_4B21A0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 004B21A0 push ebp
    c.ebp = c.esp;  // 004B21A1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 004B21A3 push 0xFFFFFFFF
    Push(c, 0x343270u);  // 004B21A5 push 0x343270
    c.eax = R32(c.fs_base);  // 004B21AA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B21B0 push eax
    W32(c.fs_base, c.esp);  // 004B21B1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 004B21B8 sub esp, 0x0C
    c.eax = R32(c.ebp + 0x10u);  // 004B21BB mov eax, [ebp+0x10]
    Push(c, c.ebx);  // 004B21BE push ebx
    Push(c, c.esi);  // 004B21BF push esi
    c.esi = c.ecx;  // 004B21C0 mov esi, ecx
    c.edx = R32(c.esi + 0x4u);  // 004B21C2 mov edx, [esi+0x04]
    ua = c.edx;
    c.ecx = R32(c.eax);  // 004B21C7 mov ecx, [eax]
    Push(c, c.edi);  // 004B21C9 push edi
    W32(c.ebp - 0x10u, c.esp);  // 004B21CA mov [ebp-0x10], esp
    W32(c.ebp + 0x10u, c.ecx);  // 004B21CD mov [ebp+0x10], ecx
    if (ua == 0) {  // 004B21D0 jnz 0x004B21D6
        c.eax = 0u;  // 004B21D2 xor eax, eax
        goto loc_004B21DE;  // 004B21D4 jmp 0x004B21DE
    }
    c.eax = R32(c.esi + 0xCu);  // 004B21D6 mov eax, [esi+0x0C]
    c.eax = c.eax - c.edx;  // 004B21D9 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 004B21DB sar eax, 0x02
loc_004B21DE:
    c.ebx = R32(c.ebp + 0xCu);  // 004B21DE mov ebx, [ebp+0x0C]
    if (c.ebx == 0) goto loc_004B23D3;  // 004B21E3 jz 0x004B23D3
    if (c.edx == 0) {  // 004B21EB jnz 0x004B21F1
        c.ecx = 0u;  // 004B21ED xor ecx, ecx
        goto loc_004B21F9;  // 004B21EF jmp 0x004B21F9
    }
    c.ecx = R32(c.esi + 0x8u);  // 004B21F1 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 004B21F4 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 004B21F6 sar ecx, 0x02
loc_004B21F9:
    c.edi = 0x3FFFFFFFu;  // 004B21F9 mov edi, 0x3FFFFFFF
    c.edi = c.edi - c.ecx;  // 004B21FE sub edi, ecx
    if (c.edi < c.ebx) {  // 004B2202 jnb 0x004B220B
        c.ecx = c.esi;  // 004B2204 mov ecx, esi
        CallAt(c, 0x004B1D30, 0x004B220B);  // 004B2206 call 0x004B1D30
    }
    if (c.edx == 0) {  // 004B220D jnz 0x004B2213
        c.ecx = 0u;  // 004B220F xor ecx, ecx
        goto loc_004B221B;  // 004B2211 jmp 0x004B221B
    }
    c.ecx = R32(c.esi + 0x8u);  // 004B2213 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 004B2216 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 004B2218 sar ecx, 0x02
loc_004B221B:
    c.ecx = c.ecx + c.ebx;  // 004B221B add ecx, ebx
    if (c.eax >= c.ecx) goto loc_004B2326;  // 004B221F jnb 0x004B2326
    c.ecx = c.eax;  // 004B2225 mov ecx, eax
    c.ecx = c.ecx >> 1u;  // 004B2227 shr ecx, 0x01
    c.edi = 0x3FFFFFFFu;  // 004B2229 mov edi, 0x3FFFFFFF
    c.edi = c.edi - c.ecx;  // 004B222E sub edi, ecx
    if (c.edi < c.eax) {  // 004B2232 jnb 0x004B2238
        c.eax = 0u;  // 004B2234 xor eax, eax
        goto loc_004B223A;  // 004B2236 jmp 0x004B223A
    }
    c.eax = c.eax + c.ecx;  // 004B2238 add eax, ecx
loc_004B223A:
    if (c.edx == 0) {  // 004B223C jnz 0x004B2242
        c.ecx = 0u;  // 004B223E xor ecx, ecx
        goto loc_004B224A;  // 004B2240 jmp 0x004B224A
    }
    c.ecx = R32(c.esi + 0x8u);  // 004B2242 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 004B2245 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 004B2247 sar ecx, 0x02
loc_004B224A:
    c.ecx = c.ecx + c.ebx;  // 004B224A add ecx, ebx
    if (c.eax >= c.ecx) goto loc_004B2262;  // 004B224E jnb 0x004B2262
    if (c.edx == 0) {  // 004B2252 jnz 0x004B2258
        c.eax = 0u;  // 004B2254 xor eax, eax
        goto loc_004B2260;  // 004B2256 jmp 0x004B2260
    }
    c.eax = R32(c.esi + 0x8u);  // 004B2258 mov eax, [esi+0x08]
    c.eax = c.eax - c.edx;  // 004B225B sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 004B225D sar eax, 0x02
loc_004B2260:
    c.eax = c.eax + c.ebx;  // 004B2260 add eax, ebx
loc_004B2262:
    c.eax = c.eax << 2u;  // 004B2262 shl eax, 0x02
    Push(c, 0x4u);  // 004B2265 push 0x04
    Push(c, c.eax);  // 004B2267 push eax
    W32(c.ebp - 0x14u, c.eax);  // 004B2268 mov [ebp-0x14], eax
    CallAt(c, 0x002FB3D0, 0x004B2270);  // 004B226B call 0x002FB3D0
    c.edx = R32(c.ebp + 0x8u);  // 004B2270 mov edx, [ebp+0x08]
    c.ecx = R32(c.ebp + 0x8u);  // 004B2273 mov ecx, [ebp+0x08]
    Push(c, c.edx);  // 004B2276 push edx
    c.edi = c.eax;  // 004B2277 mov edi, eax
    c.eax = R32(c.esi + 0x4u);  // 004B2279 mov eax, [esi+0x04]
    Push(c, c.esi);  // 004B227C push esi
    Push(c, c.edi);  // 004B227D push edi
    Push(c, c.ecx);  // 004B227E push ecx
    Push(c, c.eax);  // 004B227F push eax
    W32(c.ebp - 0x18u, c.edi);  // 004B2280 mov [ebp-0x18], edi
    W32(c.ebp - 0x4u, 0x0u);  // 004B2283 mov dword ptr [ebp-0x04], 0x00
    CallAt(c, 0x004B1230, 0x004B228F);  // 004B228A call 0x004B1230
    c.edx = R32(c.ebp + 0x8u);  // 004B228F mov edx, [ebp+0x08]
    c.esp = c.esp + 0x1Cu;  // 004B2292 add esp, 0x1C
    Push(c, c.edx);  // 004B2295 push edx
    Push(c, c.esi);  // 004B2296 push esi
    c.ecx = c.ebp + 0x10u;  // 004B2297 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 004B229A push ecx
    Push(c, c.ebx);  // 004B229B push ebx
    Push(c, c.eax);  // 004B229C push eax
    W32(c.ebp + 0xCu, c.eax);  // 004B229D mov [ebp+0x0C], eax
    CallAt(c, 0x004B1750, 0x004B22A5);  // 004B22A0 call 0x004B1750
    c.edx = R32(c.ebp + 0xCu);  // 004B22A5 mov edx, [ebp+0x0C]
    c.ecx = R32(c.esi + 0x8u);  // 004B22A8 mov ecx, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 004B22AB add esp, 0x14
    c.eax = c.edx + c.ebx * 4;  // 004B22AE lea eax, [edx+ebx*4]
    c.edx = R32(c.ebp + 0x8u);  // 004B22B1 mov edx, [ebp+0x08]
    Push(c, c.edx);  // 004B22B4 push edx
    Push(c, c.esi);  // 004B22B5 push esi
    Push(c, c.eax);  // 004B22B6 push eax
    c.eax = R32(c.ebp + 0x8u);  // 004B22B7 mov eax, [ebp+0x08]
    Push(c, c.ecx);  // 004B22BA push ecx
    Push(c, c.eax);  // 004B22BB push eax
    CallAt(c, 0x004B1230, 0x004B22C1);  // 004B22BC call 0x004B1230
    c.ecx = R32(c.esi + 0x4u);  // 004B22C1 mov ecx, [esi+0x04]
    c.esp = c.esp + 0x14u;  // 004B22C4 add esp, 0x14
    ua = c.ecx;
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 004B22C9 mov dword ptr [ebp-0x04], 0xFFFFFFFF
    if (ua == 0) {  // 004B22D0 jnz 0x004B22D6
        c.eax = 0u;  // 004B22D2 xor eax, eax
        goto loc_004B22DE;  // 004B22D4 jmp 0x004B22DE
    }
    c.eax = R32(c.esi + 0x8u);  // 004B22D6 mov eax, [esi+0x08]
    c.eax = c.eax - c.ecx;  // 004B22D9 sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 004B22DB sar eax, 0x02
loc_004B22DE:
    c.ebx = c.ebx + c.eax;  // 004B22DE add ebx, eax
    if (c.ecx != 0) {  // 004B22E2 jz 0x004B22ED
        Push(c, c.ecx);  // 004B22E4 push ecx
        CallAt(c, 0x002F5E10, 0x004B22EA);  // 004B22E5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004B22EA add esp, 0x04
    }
    c.ecx = R32(c.ebp - 0x14u);  // 004B22ED mov ecx, [ebp-0x14]
    c.ecx = c.ecx + c.edi;  // 004B22F0 add ecx, edi
    c.edx = c.edi + c.ebx * 4;  // 004B22F2 lea edx, [edi+ebx*4]
    W32(c.esi + 0xCu, c.ecx);  // 004B22F5 mov [esi+0x0C], ecx
    W32(c.esi + 0x8u, c.edx);  // 004B22F8 mov [esi+0x08], edx
    W32(c.esi + 0x4u, c.edi);  // 004B22FB mov [esi+0x04], edi
    c.ecx = R32(c.ebp - 0xCu);  // 004B22FE mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 004B2301 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 004B2308 pop edi
    c.esi = Pop(c);  // 004B2309 pop esi
    c.ebx = Pop(c);  // 004B230A pop ebx
    c.esp = c.ebp;  // 004B230B mov esp, ebp
    c.ebp = Pop(c);  // 004B230D pop ebp
    return Ret(c, 0xC);  // 004B230E ret 0x0C
loc_004B2326:
    c.eax = R32(c.esi + 0x8u);  // 004B2326 mov eax, [esi+0x08]
    c.edi = R32(c.ebp + 0x8u);  // 004B2329 mov edi, [ebp+0x08]
    c.ecx = c.eax;  // 004B232C mov ecx, eax
    c.ecx = c.ecx - c.edi;  // 004B232E sub ecx, edi
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 004B2330 sar ecx, 0x02
    ua = c.ecx; ub = c.ebx;
    c.ecx = c.ebx * 4;  // 004B2335 lea ecx, [ebx*4]
    W32(c.ebp + 0x8u, c.ecx);  // 004B233C mov [ebp+0x08], ecx
    c.edx = R32(c.ebp + 0x8u);  // 004B233F mov edx, [ebp+0x08]
    Push(c, c.edx);  // 004B2342 push edx
    W32(c.ebp + 0xCu, c.eax);  // 004B2343 mov [ebp+0x0C], eax
    Push(c, c.esi);  // 004B2346 push esi
    if (ua < ub) {  // 004B2347 jnb 0x004B23A6
        c.ecx = c.ecx + c.edi;  // 004B2349 add ecx, edi
        Push(c, c.ecx);  // 004B234B push ecx
        Push(c, c.eax);  // 004B234C push eax
        Push(c, c.edi);  // 004B234D push edi
        CallAt(c, 0x004B1230, 0x004B2353);  // 004B234E call 0x004B1230
        c.eax = R32(c.esi + 0x8u);  // 004B2353 mov eax, [esi+0x08]
        c.edx = c.eax;  // 004B2356 mov edx, eax
        c.esp = c.esp + 0x14u;  // 004B2358 add esp, 0x14
        c.edx = c.edx - c.edi;  // 004B235B sub edx, edi
        c.ecx = c.ebp + 0x10u;  // 004B235D lea ecx, [ebp+0x10]
        Push(c, c.ecx);  // 004B2360 push ecx
        c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 004B2361 sar edx, 0x02
        c.ebx = c.ebx - c.edx;  // 004B2364 sub ebx, edx
        Push(c, c.ebx);  // 004B2366 push ebx
        Push(c, c.eax);  // 004B2367 push eax
        c.ecx = c.esi;  // 004B2368 mov ecx, esi
        W32(c.ebp - 0x4u, 0x2u);  // 004B236A mov dword ptr [ebp-0x04], 0x02
        CallAt(c, 0x004B1AA0, 0x004B2376);  // 004B2371 call 0x004B1AA0
        c.ebx = R32(c.esi + 0x8u);  // 004B2376 mov ebx, [esi+0x08]
        c.eax = R32(c.ebp + 0x8u);  // 004B2379 mov eax, [ebp+0x08]
        c.ebx = c.ebx + c.eax;  // 004B237C add ebx, eax
        W32(c.esi + 0x8u, c.ebx);  // 004B237E mov [esi+0x08], ebx
        c.ecx = c.ebp + 0x10u;  // 004B2381 lea ecx, [ebp+0x10]
        c.esi = c.ebx;  // 004B2384 mov esi, ebx
        Push(c, c.ecx);  // 004B2386 push ecx
        c.esi = c.esi - c.eax;  // 004B2387 sub esi, eax
        Push(c, c.esi);  // 004B2389 push esi
        Push(c, c.edi);  // 004B238A push edi
        CallAt(c, 0x004AFBA0, 0x004B2390);  // 004B238B call 0x004AFBA0
        c.esp = c.esp + 0xCu;  // 004B2390 add esp, 0x0C
        c.ecx = R32(c.ebp - 0xCu);  // 004B2393 mov ecx, [ebp-0x0C]
        W32(c.fs_base, c.ecx);  // 004B2396 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 004B239D pop edi
        c.esi = Pop(c);  // 004B239E pop esi
        c.ebx = Pop(c);  // 004B239F pop ebx
        c.esp = c.ebp;  // 004B23A0 mov esp, ebp
        c.ebp = Pop(c);  // 004B23A2 pop ebp
        return Ret(c, 0xC);  // 004B23A3 ret 0x0C
    }
    Push(c, c.eax);  // 004B23A6 push eax
    c.ebx = c.eax;  // 004B23A7 mov ebx, eax
    c.ebx = c.ebx - c.ecx;  // 004B23A9 sub ebx, ecx
    Push(c, c.eax);  // 004B23AB push eax
    Push(c, c.ebx);  // 004B23AC push ebx
    CallAt(c, 0x004B1230, 0x004B23B2);  // 004B23AD call 0x004B1230
    W32(c.esi + 0x8u, c.eax);  // 004B23B2 mov [esi+0x08], eax
    c.eax = R32(c.ebp + 0xCu);  // 004B23B5 mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 004B23B8 push eax
    Push(c, c.ebx);  // 004B23B9 push ebx
    Push(c, c.edi);  // 004B23BA push edi
    CallAt(c, 0x004B0DC0, 0x004B23C0);  // 004B23BB call 0x004B0DC0
    c.edx = R32(c.ebp + 0x8u);  // 004B23C0 mov edx, [ebp+0x08]
    c.ecx = c.ebp + 0x10u;  // 004B23C3 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 004B23C6 push ecx
    c.edx = c.edx + c.edi;  // 004B23C7 add edx, edi
    Push(c, c.edx);  // 004B23C9 push edx
    Push(c, c.edi);  // 004B23CA push edi
    CallAt(c, 0x004AFBA0, 0x004B23D0);  // 004B23CB call 0x004AFBA0
    c.esp = c.esp + 0x2Cu;  // 004B23D0 add esp, 0x2C
loc_004B23D3:
    c.ecx = R32(c.ebp - 0xCu);  // 004B23D3 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 004B23D6 pop edi
    c.esi = Pop(c);  // 004B23D7 pop esi
    W32(c.fs_base, c.ecx);  // 004B23D8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004B23DF pop ebx
    c.esp = c.ebp;  // 004B23E0 mov esp, ebp
    c.ebp = Pop(c);  // 004B23E2 pop ebp
    return Ret(c, 0xC);  // 004B23E3 ret 0x0C
}

// std_vector_InsertN4_Catch_ORAN_4B2311 (004B2311): a catch block of std_vector_InsertN4_PROLOGUE: the new block freed (Scr_Free) (the same code as std_vector_InsertN4_Catch, 0x0045EE31, of PROLOGUE)
void std_vector_InsertN4_Catch_ORAN_4B2311(X86Context& c) {
    c.eax = R32(c.ebp - 0x18u);  // 004B2311 mov eax, [ebp-0x18]
    Push(c, c.eax);  // 004B2314 push eax
    CallAt(c, 0x002F5E10, 0x004B231A);  // 004B2315 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 004B231A add esp, 0x04
    return Jump(c, 0x004B231D);  // 004B231A runs on into 004B231D
}

// std_vector_InsertN4_ORAN_InPlace_4B231D (004B231D): the part of std_vector_InsertN4_PROLOGUE that inserts within the capacity: the tail moved (std_copy_backward_u32, std_uninitialized_copy_u32) and the gap filled (std_fill_u32, BroLvl_prologue_UninitFillN); ret 0xC (the same code as std_vector_InsertN4_PROLOGUE_InPlace, 0x0045EE3D, of PROLOGUE)
void std_vector_InsertN4_ORAN_InPlace_4B231D(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 004B231D push 0x00
    Push(c, 0x0u);  // 004B231F push 0x00
    CallAt(c, 0x001F2302, 0x004B2326);  // 004B2321 call 0x001F2302
    c.eax = R32(c.esi + 0x8u);  // 004B2326 mov eax, [esi+0x08]
    c.edi = R32(c.ebp + 0x8u);  // 004B2329 mov edi, [ebp+0x08]
    c.ecx = c.eax;  // 004B232C mov ecx, eax
    c.ecx = c.ecx - c.edi;  // 004B232E sub ecx, edi
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 004B2330 sar ecx, 0x02
    ua = c.ecx; ub = c.ebx;
    c.ecx = c.ebx * 4;  // 004B2335 lea ecx, [ebx*4]
    W32(c.ebp + 0x8u, c.ecx);  // 004B233C mov [ebp+0x08], ecx
    c.edx = R32(c.ebp + 0x8u);  // 004B233F mov edx, [ebp+0x08]
    Push(c, c.edx);  // 004B2342 push edx
    W32(c.ebp + 0xCu, c.eax);  // 004B2343 mov [ebp+0x0C], eax
    Push(c, c.esi);  // 004B2346 push esi
    if (ua < ub) {  // 004B2347 jnb 0x004B23A6
        c.ecx = c.ecx + c.edi;  // 004B2349 add ecx, edi
        Push(c, c.ecx);  // 004B234B push ecx
        Push(c, c.eax);  // 004B234C push eax
        Push(c, c.edi);  // 004B234D push edi
        CallAt(c, 0x004B1230, 0x004B2353);  // 004B234E call 0x004B1230
        c.eax = R32(c.esi + 0x8u);  // 004B2353 mov eax, [esi+0x08]
        c.edx = c.eax;  // 004B2356 mov edx, eax
        c.esp = c.esp + 0x14u;  // 004B2358 add esp, 0x14
        c.edx = c.edx - c.edi;  // 004B235B sub edx, edi
        c.ecx = c.ebp + 0x10u;  // 004B235D lea ecx, [ebp+0x10]
        Push(c, c.ecx);  // 004B2360 push ecx
        c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 004B2361 sar edx, 0x02
        c.ebx = c.ebx - c.edx;  // 004B2364 sub ebx, edx
        Push(c, c.ebx);  // 004B2366 push ebx
        Push(c, c.eax);  // 004B2367 push eax
        c.ecx = c.esi;  // 004B2368 mov ecx, esi
        W32(c.ebp - 0x4u, 0x2u);  // 004B236A mov dword ptr [ebp-0x04], 0x02
        CallAt(c, 0x004B1AA0, 0x004B2376);  // 004B2371 call 0x004B1AA0
        c.ebx = R32(c.esi + 0x8u);  // 004B2376 mov ebx, [esi+0x08]
        c.eax = R32(c.ebp + 0x8u);  // 004B2379 mov eax, [ebp+0x08]
        c.ebx = c.ebx + c.eax;  // 004B237C add ebx, eax
        W32(c.esi + 0x8u, c.ebx);  // 004B237E mov [esi+0x08], ebx
        c.ecx = c.ebp + 0x10u;  // 004B2381 lea ecx, [ebp+0x10]
        c.esi = c.ebx;  // 004B2384 mov esi, ebx
        Push(c, c.ecx);  // 004B2386 push ecx
        c.esi = c.esi - c.eax;  // 004B2387 sub esi, eax
        Push(c, c.esi);  // 004B2389 push esi
        Push(c, c.edi);  // 004B238A push edi
        CallAt(c, 0x004AFBA0, 0x004B2390);  // 004B238B call 0x004AFBA0
        c.esp = c.esp + 0xCu;  // 004B2390 add esp, 0x0C
        c.ecx = R32(c.ebp - 0xCu);  // 004B2393 mov ecx, [ebp-0x0C]
        W32(c.fs_base, c.ecx);  // 004B2396 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 004B239D pop edi
        c.esi = Pop(c);  // 004B239E pop esi
        c.ebx = Pop(c);  // 004B239F pop ebx
        c.esp = c.ebp;  // 004B23A0 mov esp, ebp
        c.ebp = Pop(c);  // 004B23A2 pop ebp
        return Ret(c, 0xC);  // 004B23A3 ret 0x0C
    }
    Push(c, c.eax);  // 004B23A6 push eax
    c.ebx = c.eax;  // 004B23A7 mov ebx, eax
    c.ebx = c.ebx - c.ecx;  // 004B23A9 sub ebx, ecx
    Push(c, c.eax);  // 004B23AB push eax
    Push(c, c.ebx);  // 004B23AC push ebx
    CallAt(c, 0x004B1230, 0x004B23B2);  // 004B23AD call 0x004B1230
    W32(c.esi + 0x8u, c.eax);  // 004B23B2 mov [esi+0x08], eax
    c.eax = R32(c.ebp + 0xCu);  // 004B23B5 mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 004B23B8 push eax
    Push(c, c.ebx);  // 004B23B9 push ebx
    Push(c, c.edi);  // 004B23BA push edi
    CallAt(c, 0x004B0DC0, 0x004B23C0);  // 004B23BB call 0x004B0DC0
    c.edx = R32(c.ebp + 0x8u);  // 004B23C0 mov edx, [ebp+0x08]
    c.ecx = c.ebp + 0x10u;  // 004B23C3 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 004B23C6 push ecx
    c.edx = c.edx + c.edi;  // 004B23C7 add edx, edi
    Push(c, c.edx);  // 004B23C9 push edx
    Push(c, c.edi);  // 004B23CA push edi
    CallAt(c, 0x004AFBA0, 0x004B23D0);  // 004B23CB call 0x004AFBA0
    c.esp = c.esp + 0x2Cu;  // 004B23D0 add esp, 0x2C
    c.ecx = R32(c.ebp - 0xCu);  // 004B23D3 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 004B23D6 pop edi
    c.esi = Pop(c);  // 004B23D7 pop esi
    W32(c.fs_base, c.ecx);  // 004B23D8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004B23DF pop ebx
    c.esp = c.ebp;  // 004B23E0 mov esp, ebp
    c.ebp = Pop(c);  // 004B23E2 pop ebp
    return Ret(c, 0xC);  // 004B23E3 ret 0x0C
}

// std_vector_ConstructN4_Catch_ORAN (004B2589): a catch block of std_vector_ConstructN4_PROLOGUE: the vector cleared (BroLvl_prologue_DynArray_Clear) and the exception thrown on (the same code as std_vector_ConstructN4_Catch, 0x0045F329, of PROLOGUE)
void std_vector_ConstructN4_Catch_ORAN(X86Context& c) {
    c.ecx = R32(c.ebp - 0x14u);  // 004B2589 mov ecx, [ebp-0x14]
    CallAt(c, 0x004B1C80, 0x004B2591);  // 004B258C call 0x004B1C80
    Push(c, 0x0u);  // 004B2591 push 0x00
    Push(c, 0x0u);  // 004B2593 push 0x00
    CallAt(c, 0x001F2302, 0x004B259A);  // 004B2595 call 0x001F2302
    x86_trap(c, 0x4B259A, "int3");  // 004B259A int3
}

// HashMap_Insert_ORAN (004B2870): (ecx map, out, value; ret 8) the value's key looked up in its bucket and a node inserted when absent (std_list_BuyNodeScrString_PROLOGUE, std_list_IncSize_PROLOGUE), the buckets grown (WordVector_Resize_PROLOGUE) past the load; out = {node, inserted} (the same code as HashMap_Insert_PROLOGUE, 0x00460400, of PROLOGUE)
void HashMap_Insert_ORAN(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 004B2870 push ecx
    Push(c, c.ebx);  // 004B2871 push ebx
    Push(c, c.ebp);  // 004B2872 push ebp
    Push(c, c.esi);  // 004B2873 push esi
    c.esi = c.ecx;  // 004B2874 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 004B2876 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 004B2879 push edi
    c.edi = R32(c.esi + 0x24u);  // 004B287A mov edi, [esi+0x24]
    c.eax = c.eax >> 2u;  // 004B287D shr eax, 0x02
    if (c.edi > c.eax) goto loc_004B29D9;  // 004B2882 jnbe 0x004B29D9
    c.edx = R32(c.esi + 0x14u);  // 004B2888 mov edx, [esi+0x14]
    ua = c.edx;
    c.ecx = c.esi + 0x10u;  // 004B288D lea ecx, [esi+0x10]
    if (ua == 0) {  // 004B2890 jnz 0x004B2896
        c.eax = 0u;  // 004B2892 xor eax, eax
        goto loc_004B289E;  // 004B2894 jmp 0x004B289E
    }
    c.eax = R32(c.ecx + 0x8u);  // 004B2896 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 004B2899 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 004B289B sar eax, 0x02
loc_004B289E:
    c.eax = c.eax - 1u;  // 004B289E dec eax
    if (c.eax > c.edi) goto loc_004B28CC;  // 004B28A1 jnbe 0x004B28CC
    c.edx = R32(c.ecx + 0x4u);  // 004B28A3 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 004B28A8 jnz 0x004B28AE
        c.eax = 0u;  // 004B28AA xor eax, eax
        goto loc_004B28B6;  // 004B28AC jmp 0x004B28B6
    }
    c.eax = R32(c.ecx + 0x8u);  // 004B28AE mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 004B28B1 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 004B28B3 sar eax, 0x02
loc_004B28B6:
    c.edx = R32(c.esi + 0x8u);  // 004B28B6 mov edx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 004B28B9 lea eax, [eax+eax*1-0x03]
    W32(c.esi + 0x20u, c.eax);  // 004B28BD mov [esi+0x20], eax
    Push(c, c.edx);  // 004B28C0 push edx
    c.eax = c.eax + 0x2u;  // 004B28C1 add eax, 0x02
    Push(c, c.eax);  // 004B28C4 push eax
    CallAt(c, 0x004B24B0, 0x004B28CA);  // 004B28C5 call 0x004B24B0
    goto loc_004B28DA;  // 004B28CA jmp 0x004B28DA
loc_004B28CC:
    c.eax = R32(c.esi + 0x20u);  // 004B28CC mov eax, [esi+0x20]
    if (c.eax >= c.edi) goto loc_004B28DA;  // 004B28D1 jnb 0x004B28DA
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 004B28D3 lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 004B28D7 mov [esi+0x20], ecx
loc_004B28DA:
    c.eax = R32(c.esi + 0x20u);  // 004B28DA mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 004B28DD mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 004B28E0 mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 004B28E3 shr eax, 0x01
    c.edx = c.edx - c.eax;  // 004B28E5 sub edx, eax
    c.edx = c.edx - 1u;  // 004B28E7 dec edx
    c.ebx = c.edx * 4;  // 004B28E8 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 004B28EF mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 004B28F2 lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edx);  // 004B28F8 mov [esp+0x10], edx
    if (ua == ub) goto loc_004B29D6;  // 004B28FC jz 0x004B29D6
loc_004B2902:
    c.eax = R32(c.edi + 0x8u);  // 004B2902 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 004B2905 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 004B2908 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 004B290D and eax, ebp
    if (c.eax == c.edx) {  // 004B2911 jnz 0x004B291A
        c.edi = R32(c.edi);  // 004B2913 mov edi, [edi]
        goto loc_004B29BC;  // 004B2915 jmp 0x004B29BC
    }
    c.ebp = R32(c.edi);  // 004B291A mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_004B2992;  // 004B291F jz 0x004B2992
    c.ecx = R32(c.esi + 0x14u);  // 004B2921 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 004B2924 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 004B2928 mov eax, edx
    if (ua != ub) goto loc_004B294A;  // 004B292A jnz 0x004B294A
    c.esp = c.esp;  // 004B292C lea esp, [esp]
loc_004B2930:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 004B2932 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 004B2935 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 004B2938 mov [ecx], ebp
    if (ua == 0) goto loc_004B294A;  // 004B293A jz 0x004B294A
    c.ecx = R32(c.esi + 0x14u);  // 004B293C mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 004B293F dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 004B2940 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 004B2945 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_004B2930;  // 004B2948 jz 0x004B2930
loc_004B294A:
    c.ebx = R32(c.esi + 0x8u);  // 004B294A mov ebx, [esi+0x08]
    c.ecx = c.esi + 0x4u;  // 004B294D lea ecx, [esi+0x04]
    if (c.ecx != c.ecx) {  // 004B2952 jz 0x004B295F
        Push(c, 0x0u);  // 004B2954 push 0x00
        CallAt(c, 0x004B2100, 0x004B295B);  // 004B2956 call 0x004B2100
        c.edx = R32(c.esp + 0x10u);  // 004B295B mov edx, [esp+0x10]
    }
    c.eax = R32(c.edi + 0x4u);  // 004B295F mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 004B2962 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 004B2964 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 004B2967 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 004B2969 mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 004B296C mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 004B296E mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 004B2971 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 004B2974 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 004B2977 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 004B297A mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 004B297D mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 004B2980 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 004B2983 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 004B2986 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 004B2989 mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 004B298C lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 004B2990 mov [ecx], eax
loc_004B2992:
    c.eax = R32(c.esi + 0x24u);  // 004B2992 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_004B29B5;  // 004B2997 jnb 0x004B29B5
    c.esp = c.esp;  // 004B2999 lea esp, [esp]
loc_004B29A0:
    c.ecx = R32(c.esi + 0x14u);  // 004B29A0 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 004B29A3 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 004B29A9 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_004B29B5;  // 004B29AC jnz 0x004B29B5
    c.eax = c.eax - 1u;  // 004B29AE dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 004B29B1 mov [ecx], edi
    if (ua < ub) goto loc_004B29A0;  // 004B29B3 jb 0x004B29A0
loc_004B29B5:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_004B29D6;  // 004B29B8 jz 0x004B29D6
    c.edi = c.ebp;  // 004B29BA mov edi, ebp
loc_004B29BC:
    c.eax = R32(c.esi + 0x14u);  // 004B29BC mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 004B29BF lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 004B29C6 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 004B29CC lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_004B2902;  // 004B29D0 jnz 0x004B2902
loc_004B29D6:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 004B29D6 inc [esi+0x24]
loc_004B29D9:
    c.ebp = R32(c.esp + 0x1Cu);  // 004B29D9 mov ebp, [esp+0x1C]
    c.edx = R32(c.ebp);  // 004B29DD mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 004B29E0 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 004B29E3 mov edi, [esi+0x24]
    c.eax = c.edx;  // 004B29E6 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 004B29E8 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 004B29ED and eax, ecx
    if (c.edi <= c.eax) {  // 004B29F1 jnbe 0x004B29FC
        c.ecx = c.ecx >> 1u;  // 004B29F3 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 004B29F5 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 004B29F8 sub edi, ecx
        c.eax = c.eax + c.edi;  // 004B29FA add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 004B29FC mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 004B29FF lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 004B2A06 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 004B2A0A mov [esp+0x1C], eax
    c.eax = c.ecx + c.ebx * 1;  // 004B2A0E lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_004B2A29;  // 004B2A13 jz 0x004B2A29
loc_004B2A15:
    c.edi = R32(c.edi + 0x4u);  // 004B2A15 mov edi, [edi+0x04]
    if (R32(c.edi + 0x8u) <= c.edx) goto loc_004B2A99;  // 004B2A1B jbe 0x004B2A99
    c.eax = R32(c.esi + 0x14u);  // 004B2A1D mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 004B2A20 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 004B2A23 add eax, ebx
    if (c.edi != c.ecx) goto loc_004B2A15;  // 004B2A27 jnz 0x004B2A15
loc_004B2A29:
    c.edx = R32(c.edi + 0x4u);  // 004B2A29 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 004B2A2C push ebp
    Push(c, c.edx);  // 004B2A2D push edx
    c.ecx = c.esi + 0x4u;  // 004B2A2E lea ecx, [esi+0x04]
    Push(c, c.edi);  // 004B2A31 push edi
    CallAt(c, 0x004B1330, 0x004B2A37);  // 004B2A32 call 0x004B1330
    Push(c, 0x1u);  // 004B2A37 push 0x01
    c.ecx = c.esi + 0x4u;  // 004B2A39 lea ecx, [esi+0x04]
    c.ebp = c.eax;  // 004B2A3C mov ebp, eax
    CallAt(c, 0x004B2100, 0x004B2A43);  // 004B2A3E call 0x004B2100
    W32(c.edi + 0x4u, c.ebp);  // 004B2A43 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 004B2A46 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 004B2A49 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 004B2A4B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 004B2A4E mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 004B2A51 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 004B2A54 add eax, ebx
    if (c.edi != c.edx) goto loc_004B2A87;  // 004B2A58 jnz 0x004B2A87
    c.ebx = c.ebx;  // 004B2A5A lea ebx, [ebx]
loc_004B2A60:
    c.eax = R32(c.esi + 0x14u);  // 004B2A60 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 004B2A63 add eax, ebx
    W32(c.eax, c.ecx);  // 004B2A65 mov [eax], ecx
    c.eax = R32(c.esp + 0x1Cu);  // 004B2A67 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_004B2A87;  // 004B2A6D jz 0x004B2A87
    c.eax = c.eax - 1u;  // 004B2A6F dec eax
    W32(c.esp + 0x1Cu, c.eax);  // 004B2A70 mov [esp+0x1C], eax
    c.ebx = c.eax * 4;  // 004B2A74 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 004B2A7B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 004B2A7E mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 004B2A81 add eax, ebx
    if (c.edi == c.edx) goto loc_004B2A60;  // 004B2A85 jz 0x004B2A60
loc_004B2A87:
    c.eax = R32(c.esp + 0x18u);  // 004B2A87 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 004B2A8B pop edi
    c.esi = Pop(c);  // 004B2A8C pop esi
    c.ebp = Pop(c);  // 004B2A8D pop ebp
    W32(c.eax, c.ecx);  // 004B2A8E mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 004B2A90 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 004B2A94 pop ebx
    c.ecx = Pop(c);  // 004B2A95 pop ecx
    return Ret(c, 0x8);  // 004B2A96 ret 0x08
loc_004B2A99:
    if (R32(c.edi+0x08u) >= c.edx) goto loc_004B2A9F;  // 004B2A99 jnb 0x004B2A9F (reached only from 004B2A1B jbe 0x004B2A99 after cmp [edi+0x08], edx)
    c.edi = R32(c.edi);  // 004B2A9B mov edi, [edi]
    goto loc_004B2A29;  // 004B2A9D jmp 0x004B2A29
loc_004B2A9F:
    c.eax = R32(c.esp + 0x18u);  // 004B2A9F mov eax, [esp+0x18]
    W32(c.eax, c.edi);  // 004B2AA3 mov [eax], edi
    c.edi = Pop(c);  // 004B2AA5 pop edi
    c.esi = Pop(c);  // 004B2AA6 pop esi
    c.ebp = Pop(c);  // 004B2AA7 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 004B2AA8 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 004B2AAC pop ebx
    c.ecx = Pop(c);  // 004B2AAD pop ecx
    return Ret(c, 0x8);  // 004B2AAE ret 0x08
}

// LevelScript_oran_ModuleEntry (004AF780): the level module's entry: the engine's interface table (the second argument) called to register it, the script interface slots (0x922140) and the object callbacks set (Scr_SetObjectCallbacks), the level's functions stored in the table and the anim names (anim_main_*) registered (the same code as LevelScript_prologue_ModuleEntry, 0x004588D0, of PROLOGUE)
void LevelScript_oran_ModuleEntry(X86Context& c) {
    Push(c, c.esi);  // 004AF780 push esi
    c.esi = R32(c.esp + 0xCu);  // 004AF781 mov esi, [esp+0x0C]
    CallAt(c, R32(c.esi + 0x90u), 0x004AF78B);  // 004AF785 call [esi+0x90]
    c.eax = R32(c.esp + 0x8u);  // 004AF78B mov eax, [esp+0x08]
    Push(c, 0x9Cu);  // 004AF78F push 0x9C
    W32(c.eax, 0x922140u);  // 004AF794 mov dword ptr [eax], 0x922140
    Push(c, 0xD1Cu);  // 004AF79A push 0xD1C
    W8(0x922164u, uint8_t(0x0u));  // 004AF79F mov byte ptr [0x00922164], 0x00
    CallAt(c, R32(c.esi), 0x004AF7A8);  // 004AF7A6 call [esi]
    Push(c, c.esi);  // 004AF7A8 push esi
    W32(0x922E70u, 0x4861C0u);  // 004AF7A9 mov dword ptr [0x00922E70], 0x4861C0
    CallAt(c, 0x0011F180, 0x004AF7B8);  // 004AF7B3 call 0x0011F180
    Push(c, c.esi);  // 004AF7B8 push esi
    CallAt(c, 0x004A33C0, 0x004AF7BE);  // 004AF7B9 call 0x004A33C0
    Push(c, 0x1DCCA0u);  // 004AF7BE push 0x1DCCA0
    Push(c, 0x83A884u);  // 004AF7C3 push 0x83A884
    W32(c.esi + 0x74u, 0x469FB0u);  // 004AF7C8 mov dword ptr [esi+0x74], 0x469FB0
    W32(c.esi + 0x58u, 0x46A290u);  // 004AF7CF mov dword ptr [esi+0x58], 0x46A290
    W32(c.esi + 0x5Cu, 0x46A0D0u);  // 004AF7D6 mov dword ptr [esi+0x5C], 0x46A0D0
    W32(c.esi + 0x60u, 0x46A1D0u);  // 004AF7DD mov dword ptr [esi+0x60], 0x46A1D0
    W32(c.esi + 0x54u, 0x46A0E0u);  // 004AF7E4 mov dword ptr [esi+0x54], 0x46A0E0
    W32(c.esi + 0x68u, 0x46A2C0u);  // 004AF7EB mov dword ptr [esi+0x68], 0x46A2C0
    W32(c.esi + 0x64u, 0x46A2D0u);  // 004AF7F2 mov dword ptr [esi+0x64], 0x46A2D0
    W32(c.esi + 0x6Cu, 0x46A2E0u);  // 004AF7F9 mov dword ptr [esi+0x6C], 0x46A2E0
    W32(c.esi + 0x70u, 0x46A0C0u);  // 004AF800 mov dword ptr [esi+0x70], 0x46A0C0
    W32(c.esi + 0x88u, 0x46A330u);  // 004AF807 mov dword ptr [esi+0x88], 0x46A330
    W32(c.esi + 0x8Cu, 0x4A6E10u);  // 004AF811 mov dword ptr [esi+0x8C], 0x4A6E10
    W32(c.esi + 0x84u, 0x1ACC10u);  // 004AF81B mov dword ptr [esi+0x84], 0x1ACC10
    W32(c.esi + 0x80u, 0x4A6860u);  // 004AF825 mov dword ptr [esi+0x80], 0x4A6860
    CallAt(c, R32(c.esi + 0x94u), 0x004AF835);  // 004AF82F call [esi+0x94]
    Push(c, 0x1DD850u);  // 004AF835 push 0x1DD850
    Push(c, 0x83A870u);  // 004AF83A push 0x83A870
    CallAt(c, R32(c.esi + 0x94u), 0x004AF845);  // 004AF83F call [esi+0x94]
    Push(c, 0x1DCCD0u);  // 004AF845 push 0x1DCCD0
    Push(c, 0x83A850u);  // 004AF84A push 0x83A850
    CallAt(c, R32(c.esi + 0x94u), 0x004AF855);  // 004AF84F call [esi+0x94]
    Push(c, 0x1DE940u);  // 004AF855 push 0x1DE940
    Push(c, 0x83A834u);  // 004AF85A push 0x83A834
    CallAt(c, R32(c.esi + 0x94u), 0x004AF865);  // 004AF85F call [esi+0x94]
    Push(c, 0x1D96D0u);  // 004AF865 push 0x1D96D0
    Push(c, 0x83A818u);  // 004AF86A push 0x83A818
    CallAt(c, R32(c.esi + 0x94u), 0x004AF875);  // 004AF86F call [esi+0x94]
    Push(c, 0x1DCCF0u);  // 004AF875 push 0x1DCCF0
    Push(c, 0x83A800u);  // 004AF87A push 0x83A800
    CallAt(c, R32(c.esi + 0x94u), 0x004AF885);  // 004AF87F call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 004AF885 add esp, 0x40
    Push(c, 0x1DD870u);  // 004AF888 push 0x1DD870
    Push(c, 0x83A7E8u);  // 004AF88D push 0x83A7E8
    CallAt(c, R32(c.esi + 0x94u), 0x004AF898);  // 004AF892 call [esi+0x94]
    Push(c, 0x1DE960u);  // 004AF898 push 0x1DE960
    Push(c, 0x83A7D0u);  // 004AF89D push 0x83A7D0
    CallAt(c, R32(c.esi + 0x94u), 0x004AF8A8);  // 004AF8A2 call [esi+0x94]
    Push(c, 0x1DD890u);  // 004AF8A8 push 0x1DD890
    Push(c, 0x83A7B8u);  // 004AF8AD push 0x83A7B8
    CallAt(c, R32(c.esi + 0x94u), 0x004AF8B8);  // 004AF8B2 call [esi+0x94]
    Push(c, 0x1DD8B0u);  // 004AF8B8 push 0x1DD8B0
    Push(c, 0x83A7A0u);  // 004AF8BD push 0x83A7A0
    CallAt(c, R32(c.esi + 0x94u), 0x004AF8C8);  // 004AF8C2 call [esi+0x94]
    Push(c, 0x1D96F0u);  // 004AF8C8 push 0x1D96F0
    Push(c, 0x83A784u);  // 004AF8CD push 0x83A784
    CallAt(c, R32(c.esi + 0x94u), 0x004AF8D8);  // 004AF8D2 call [esi+0x94]
    Push(c, 0x1D9710u);  // 004AF8D8 push 0x1D9710
    Push(c, 0x83A768u);  // 004AF8DD push 0x83A768
    CallAt(c, R32(c.esi + 0x94u), 0x004AF8E8);  // 004AF8E2 call [esi+0x94]
    Push(c, 0x1D9730u);  // 004AF8E8 push 0x1D9730
    Push(c, 0x83A758u);  // 004AF8ED push 0x83A758
    CallAt(c, R32(c.esi + 0x94u), 0x004AF8F8);  // 004AF8F2 call [esi+0x94]
    Push(c, 0x1C79E0u);  // 004AF8F8 push 0x1C79E0
    Push(c, 0x83A738u);  // 004AF8FD push 0x83A738
    CallAt(c, R32(c.esi + 0x94u), 0x004AF908);  // 004AF902 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 004AF908 add esp, 0x40
    Push(c, 0x1CDB10u);  // 004AF90B push 0x1CDB10
    Push(c, 0x83A728u);  // 004AF910 push 0x83A728
    CallAt(c, R32(c.esi + 0x94u), 0x004AF91B);  // 004AF915 call [esi+0x94]
    Push(c, 0x1E3DA0u);  // 004AF91B push 0x1E3DA0
    Push(c, 0x83A714u);  // 004AF920 push 0x83A714
    CallAt(c, R32(c.esi + 0x94u), 0x004AF92B);  // 004AF925 call [esi+0x94]
    Push(c, 0x1E3C60u);  // 004AF92B push 0x1E3C60
    Push(c, 0x83A704u);  // 004AF930 push 0x83A704
    CallAt(c, R32(c.esi + 0x94u), 0x004AF93B);  // 004AF935 call [esi+0x94]
    Push(c, 0x1DCD10u);  // 004AF93B push 0x1DCD10
    Push(c, 0x83A6F4u);  // 004AF940 push 0x83A6F4
    CallAt(c, R32(c.esi + 0x94u), 0x004AF94B);  // 004AF945 call [esi+0x94]
    Push(c, 0x1CDB30u);  // 004AF94B push 0x1CDB30
    Push(c, 0x83A6E0u);  // 004AF950 push 0x83A6E0
    CallAt(c, R32(c.esi + 0x94u), 0x004AF95B);  // 004AF955 call [esi+0x94]
    Push(c, 0x1C25F0u);  // 004AF95B push 0x1C25F0
    Push(c, 0x83A6C8u);  // 004AF960 push 0x83A6C8
    CallAt(c, R32(c.esi + 0x94u), 0x004AF96B);  // 004AF965 call [esi+0x94]
    Push(c, 0x1ACAC0u);  // 004AF96B push 0x1ACAC0
    Push(c, 0x83A6ACu);  // 004AF970 push 0x83A6AC
    CallAt(c, R32(c.esi + 0x94u), 0x004AF97B);  // 004AF975 call [esi+0x94]
    Push(c, 0x1C7A00u);  // 004AF97B push 0x1C7A00
    Push(c, 0x83A69Cu);  // 004AF980 push 0x83A69C
    CallAt(c, R32(c.esi + 0x94u), 0x004AF98B);  // 004AF985 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 004AF98B add esp, 0x40
    Push(c, 0x1C7A40u);  // 004AF98E push 0x1C7A40
    Push(c, 0x7F8C78u);  // 004AF993 push 0x7F8C78
    CallAt(c, R32(c.esi + 0x94u), 0x004AF99E);  // 004AF998 call [esi+0x94]
    Push(c, 0x1C7A70u);  // 004AF99E push 0x1C7A70
    Push(c, 0x7F8C6Cu);  // 004AF9A3 push 0x7F8C6C
    CallAt(c, R32(c.esi + 0x94u), 0x004AF9AE);  // 004AF9A8 call [esi+0x94]
    Push(c, 0x1C2610u);  // 004AF9AE push 0x1C2610
    Push(c, 0x7F8C5Cu);  // 004AF9B3 push 0x7F8C5C
    CallAt(c, R32(c.esi + 0x94u), 0x004AF9BE);  // 004AF9B8 call [esi+0x94]
    Push(c, 0x1C2640u);  // 004AF9BE push 0x1C2640
    Push(c, 0x7F8C4Cu);  // 004AF9C3 push 0x7F8C4C
    CallAt(c, R32(c.esi + 0x94u), 0x004AF9CE);  // 004AF9C8 call [esi+0x94]
    Push(c, 0x1C7AA0u);  // 004AF9CE push 0x1C7AA0
    Push(c, 0x7F8C3Cu);  // 004AF9D3 push 0x7F8C3C
    CallAt(c, R32(c.esi + 0x94u), 0x004AF9DE);  // 004AF9D8 call [esi+0x94]
    Push(c, 0x1836A0u);  // 004AF9DE push 0x1836A0
    Push(c, 0x83A5F0u);  // 004AF9E3 push 0x83A5F0
    CallAt(c, R32(c.esi + 0x94u), 0x004AF9EE);  // 004AF9E8 call [esi+0x94]
    Push(c, 0x1836C0u);  // 004AF9EE push 0x1836C0
    Push(c, 0x83A5C0u);  // 004AF9F3 push 0x83A5C0
    CallAt(c, R32(c.esi + 0x94u), 0x004AF9FE);  // 004AF9F8 call [esi+0x94]
    Push(c, 0x1836E0u);  // 004AF9FE push 0x1836E0
    Push(c, 0x83A4FCu);  // 004AFA03 push 0x83A4FC
    CallAt(c, R32(c.esi + 0x94u), 0x004AFA0E);  // 004AFA08 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 004AFA0E add esp, 0x40
    Push(c, 0x1B8D80u);  // 004AFA11 push 0x1B8D80
    Push(c, 0x7F8C30u);  // 004AFA16 push 0x7F8C30
    CallAt(c, R32(c.esi + 0x94u), 0x004AFA21);  // 004AFA1B call [esi+0x94]
    Push(c, 0x1B8D60u);  // 004AFA21 push 0x1B8D60
    Push(c, 0x7F8C24u);  // 004AFA26 push 0x7F8C24
    CallAt(c, R32(c.esi + 0x94u), 0x004AFA31);  // 004AFA2B call [esi+0x94]
    Push(c, 0x1B8C80u);  // 004AFA31 push 0x1B8C80
    Push(c, 0x7F8C18u);  // 004AFA36 push 0x7F8C18
    CallAt(c, R32(c.esi + 0x94u), 0x004AFA41);  // 004AFA3B call [esi+0x94]
    Push(c, 0x1B8CA0u);  // 004AFA41 push 0x1B8CA0
    Push(c, 0x7F8C08u);  // 004AFA46 push 0x7F8C08
    CallAt(c, R32(c.esi + 0x94u), 0x004AFA51);  // 004AFA4B call [esi+0x94]
    Push(c, 0x1B8D00u);  // 004AFA51 push 0x1B8D00
    Push(c, 0x7F8BFCu);  // 004AFA56 push 0x7F8BFC
    CallAt(c, R32(c.esi + 0x94u), 0x004AFA61);  // 004AFA5B call [esi+0x94]
    Push(c, 0x1B8D00u);  // 004AFA61 push 0x1B8D00
    Push(c, 0x7F8BECu);  // 004AFA66 push 0x7F8BEC
    CallAt(c, R32(c.esi + 0x94u), 0x004AFA71);  // 004AFA6B call [esi+0x94]
    Push(c, 0x1B8D20u);  // 004AFA71 push 0x1B8D20
    Push(c, 0x7F8BDCu);  // 004AFA76 push 0x7F8BDC
    CallAt(c, R32(c.esi + 0x94u), 0x004AFA81);  // 004AFA7B call [esi+0x94]
    Push(c, 0x1B8D40u);  // 004AFA81 push 0x1B8D40
    Push(c, 0x7F8BC8u);  // 004AFA86 push 0x7F8BC8
    CallAt(c, R32(c.esi + 0x94u), 0x004AFA91);  // 004AFA8B call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 004AFA91 add esp, 0x40
    Push(c, 0x1B8E00u);  // 004AFA94 push 0x1B8E00
    Push(c, 0x7F8BBCu);  // 004AFA99 push 0x7F8BBC
    CallAt(c, R32(c.esi + 0x94u), 0x004AFAA4);  // 004AFA9E call [esi+0x94]
    Push(c, 0x1B8C60u);  // 004AFAA4 push 0x1B8C60
    Push(c, 0x7F8BACu);  // 004AFAA9 push 0x7F8BAC
    CallAt(c, R32(c.esi + 0x94u), 0x004AFAB4);  // 004AFAAE call [esi+0x94]
    Push(c, 0x1B8E80u);  // 004AFAB4 push 0x1B8E80
    Push(c, 0x7F8BA0u);  // 004AFAB9 push 0x7F8BA0
    CallAt(c, R32(c.esi + 0x94u), 0x004AFAC4);  // 004AFABE call [esi+0x94]
    Push(c, 0x1B8CC0u);  // 004AFAC4 push 0x1B8CC0
    Push(c, 0x7F8B90u);  // 004AFAC9 push 0x7F8B90
    CallAt(c, R32(c.esi + 0x94u), 0x004AFAD4);  // 004AFACE call [esi+0x94]
    Push(c, 0x1B8CE0u);  // 004AFAD4 push 0x1B8CE0
    Push(c, 0x7F8B80u);  // 004AFAD9 push 0x7F8B80
    CallAt(c, R32(c.esi + 0x94u), 0x004AFAE4);  // 004AFADE call [esi+0x94]
    Push(c, 0x1B8DC0u);  // 004AFAE4 push 0x1B8DC0
    Push(c, 0x7F8B74u);  // 004AFAE9 push 0x7F8B74
    CallAt(c, R32(c.esi + 0x94u), 0x004AFAF4);  // 004AFAEE call [esi+0x94]
    Push(c, 0x1B8DE0u);  // 004AFAF4 push 0x1B8DE0
    Push(c, 0x7F8B68u);  // 004AFAF9 push 0x7F8B68
    CallAt(c, R32(c.esi + 0x94u), 0x004AFB04);  // 004AFAFE call [esi+0x94]
    Push(c, 0x1B8E60u);  // 004AFB04 push 0x1B8E60
    Push(c, 0x7F8B5Cu);  // 004AFB09 push 0x7F8B5C
    CallAt(c, R32(c.esi + 0x94u), 0x004AFB14);  // 004AFB0E call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 004AFB14 add esp, 0x40
    Push(c, 0x1B8E20u);  // 004AFB17 push 0x1B8E20
    Push(c, 0x7F8B54u);  // 004AFB1C push 0x7F8B54
    CallAt(c, R32(c.esi + 0x94u), 0x004AFB27);  // 004AFB21 call [esi+0x94]
    Push(c, 0x1B8DA0u);  // 004AFB27 push 0x1B8DA0
    Push(c, 0x7F8B44u);  // 004AFB2C push 0x7F8B44
    CallAt(c, R32(c.esi + 0x94u), 0x004AFB37);  // 004AFB31 call [esi+0x94]
    Push(c, 0x1B8E40u);  // 004AFB37 push 0x1B8E40
    Push(c, 0x7F8B38u);  // 004AFB3C push 0x7F8B38
    CallAt(c, R32(c.esi + 0x94u), 0x004AFB47);  // 004AFB41 call [esi+0x94]
    Push(c, 0x1B8EA0u);  // 004AFB47 push 0x1B8EA0
    Push(c, 0x7F8B2Cu);  // 004AFB4C push 0x7F8B2C
    CallAt(c, R32(c.esi + 0x94u), 0x004AFB57);  // 004AFB51 call [esi+0x94]
    c.esp = c.esp + 0x20u;  // 004AFB57 add esp, 0x20
    c.eax = 0x4AF640u;  // 004AFB5A mov eax, 0x4AF640
    c.esi = Pop(c);  // 004AFB5F pop esi
    return Ret(c);  // 004AFB60 ret
}

// HashMap_Find_ORAN (004B19E0): (ecx map, out, key; ret 8) the node holding key, or the end when there is none (the same code as HashMap_Find_PROLOGUE, 0x0045E6D0, of PROLOGUE)
void HashMap_Find_ORAN(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 004B19E0 push ecx
    c.eax = R32(c.esp + 0xCu);  // 004B19E1 mov eax, [esp+0x0C]
    c.edx = R32(c.ecx + 0x20u);  // 004B19E5 mov edx, [ecx+0x20]
    Push(c, c.esi);  // 004B19E8 push esi
    c.esi = R32(c.eax);  // 004B19E9 mov esi, [eax]
    c.eax = c.esi;  // 004B19EB mov eax, esi
    c.eax = c.eax ^ 0xDEADBEEFu;  // 004B19ED xor eax, 0xDEADBEEF
    Push(c, c.edi);  // 004B19F2 push edi
    c.edi = R32(c.ecx + 0x24u);  // 004B19F3 mov edi, [ecx+0x24]
    c.eax = c.eax & c.edx;  // 004B19F6 and eax, edx
    if (c.edi <= c.eax) {  // 004B19FA jnbe 0x004B1A05
        c.edx = c.edx >> 1u;  // 004B19FC shr edx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 004B19FE or edi, 0xFFFFFFFF
        c.edi = c.edi - c.edx;  // 004B1A01 sub edi, edx
        c.eax = c.eax + c.edi;  // 004B1A03 add eax, edi
    }
    c.edx = R32(c.ecx + 0x14u);  // 004B1A05 mov edx, [ecx+0x14]
    c.edi = R32(c.edx + c.eax * 4 + 0x4u);  // 004B1A08 mov edi, [edx+eax*4+0x04]
    c.edx = c.edx + c.eax * 4;  // 004B1A0C lea edx, [edx+eax*4]
    c.eax = R32(c.edx);  // 004B1A0F mov eax, [edx]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.eax);  // 004B1A13 mov [esp+0x14], eax
    if (ua == ub) goto loc_004B1A2F;  // 004B1A17 jz 0x004B1A2F
    c.edx = c.edi;  // 004B1A19 mov edx, edi
    goto loc_004B1A20;  // 004B1A1B jmp 0x004B1A20
loc_004B1A20:
    if (R32(c.eax + 0x8u) >= c.esi) goto loc_004B1A3E;  // 004B1A23 jnb 0x004B1A3E
    c.eax = R32(c.eax);  // 004B1A25 mov eax, [eax]
    if (c.eax != c.edx) goto loc_004B1A20;  // 004B1A29 jnz 0x004B1A20
    W32(c.esp + 0x14u, c.eax);  // 004B1A2B mov [esp+0x14], eax
loc_004B1A2F:
    c.edx = R32(c.ecx + 0x8u);  // 004B1A2F mov edx, [ecx+0x08]
    c.eax = R32(c.esp + 0x10u);  // 004B1A32 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 004B1A36 pop edi
    W32(c.eax, c.edx);  // 004B1A37 mov [eax], edx
    c.esi = Pop(c);  // 004B1A39 pop esi
    c.ecx = Pop(c);  // 004B1A3A pop ecx
    return Ret(c, 0x8);  // 004B1A3B ret 0x08
loc_004B1A3E:
    ua = c.esi; ub = R32(c.eax + 0x8u);
    W32(c.esp + 0x14u, c.eax);  // 004B1A41 mov [esp+0x14], eax
    if (ua < ub) {  // 004B1A45 jnb 0x004B1A60
        c.eax = R32(c.ecx + 0x8u);  // 004B1A47 mov eax, [ecx+0x08]
        W32(c.esp + 0x8u, c.eax);  // 004B1A4A mov [esp+0x08], eax
        c.eax = c.esp + 0x8u;  // 004B1A4E lea eax, [esp+0x08]
        c.ecx = R32(c.eax);  // 004B1A52 mov ecx, [eax]
        c.eax = R32(c.esp + 0x10u);  // 004B1A54 mov eax, [esp+0x10]
        c.edi = Pop(c);  // 004B1A58 pop edi
        W32(c.eax, c.ecx);  // 004B1A59 mov [eax], ecx
        c.esi = Pop(c);  // 004B1A5B pop esi
        c.ecx = Pop(c);  // 004B1A5C pop ecx
        return Ret(c, 0x8);  // 004B1A5D ret 0x08
    }
    c.eax = c.esp + 0x14u;  // 004B1A60 lea eax, [esp+0x14]
    c.ecx = R32(c.eax);  // 004B1A64 mov ecx, [eax]
    c.eax = R32(c.esp + 0x10u);  // 004B1A66 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 004B1A6A pop edi
    W32(c.eax, c.ecx);  // 004B1A6B mov [eax], ecx
    c.esi = Pop(c);  // 004B1A6D pop esi
    c.ecx = Pop(c);  // 004B1A6E pop ecx
    return Ret(c, 0x8);  // 004B1A6F ret 0x08
}

// HashMap_Find_ORAN_Loop (004B1A1D): the loop of HashMap_Find_PROLOGUE: the bucket's nodes walked while their key is less than esi, then the key checked (the same code as HashMap_Find_PROLOGUE_Loop, 0x0045E70D, of PROLOGUE)
void HashMap_Find_ORAN_Loop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 004B1A1D lea ecx, [ecx]
loc_004B1A20:
    if (R32(c.eax + 0x8u) < c.esi) {  // 004B1A23 jnb 0x004B1A3E
        c.eax = R32(c.eax);  // 004B1A25 mov eax, [eax]
        if (c.eax != c.edx) goto loc_004B1A20;  // 004B1A29 jnz 0x004B1A20
        W32(c.esp + 0x14u, c.eax);  // 004B1A2B mov [esp+0x14], eax
        c.edx = R32(c.ecx + 0x8u);  // 004B1A2F mov edx, [ecx+0x08]
        c.eax = R32(c.esp + 0x10u);  // 004B1A32 mov eax, [esp+0x10]
        c.edi = Pop(c);  // 004B1A36 pop edi
        W32(c.eax, c.edx);  // 004B1A37 mov [eax], edx
        c.esi = Pop(c);  // 004B1A39 pop esi
        c.ecx = Pop(c);  // 004B1A3A pop ecx
        return Ret(c, 0x8);  // 004B1A3B ret 0x08
    }
    ua = c.esi; ub = R32(c.eax + 0x8u);
    W32(c.esp + 0x14u, c.eax);  // 004B1A41 mov [esp+0x14], eax
    if (ua < ub) {  // 004B1A45 jnb 0x004B1A60
        c.eax = R32(c.ecx + 0x8u);  // 004B1A47 mov eax, [ecx+0x08]
        W32(c.esp + 0x8u, c.eax);  // 004B1A4A mov [esp+0x08], eax
        c.eax = c.esp + 0x8u;  // 004B1A4E lea eax, [esp+0x08]
        c.ecx = R32(c.eax);  // 004B1A52 mov ecx, [eax]
        c.eax = R32(c.esp + 0x10u);  // 004B1A54 mov eax, [esp+0x10]
        c.edi = Pop(c);  // 004B1A58 pop edi
        W32(c.eax, c.ecx);  // 004B1A59 mov [eax], ecx
        c.esi = Pop(c);  // 004B1A5B pop esi
        c.ecx = Pop(c);  // 004B1A5C pop ecx
        return Ret(c, 0x8);  // 004B1A5D ret 0x08
    }
    c.eax = c.esp + 0x14u;  // 004B1A60 lea eax, [esp+0x14]
    c.ecx = R32(c.eax);  // 004B1A64 mov ecx, [eax]
    c.eax = R32(c.esp + 0x10u);  // 004B1A66 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 004B1A6A pop edi
    W32(c.eax, c.ecx);  // 004B1A6B mov [eax], ecx
    c.esi = Pop(c);  // 004B1A6D pop esi
    c.ecx = Pop(c);  // 004B1A6E pop ecx
    return Ret(c, 0x8);  // 004B1A6F ret 0x08
}

// LevelScript_oran_AnimHandles_oran_halftrack_passenger4 (004682F0): (key in ecx, out* in eax, value in edx) the oran_halftrack_passenger4 anim handle table: by the hashed anim name a static handle word read into *out, or set from edx when out is 0 (the same code as LevelScript_oran_AnimHandles_oran_halftrack_passenger4, 0x00468060, of ORAN)
void LevelScript_oran_AnimHandles_oran_halftrack_passenger4(X86Context& c) {
    if (c.ecx <= 0x99B93D58u) {  // 004682F6 jnbe 0x0046844D
        if (c.ecx != 0x99B93D58u) {  // 004682FC jz 0x00468432
            if (c.ecx <= 0x444FF5EAu) {  // 00468308 jnbe 0x004683C5
                if (c.ecx != 0x444FF5EAu) {  // 0046830E jz 0x004683AA
                    if (c.ecx <= 0x27CB7729u) {  // 0046831A jnbe 0x00468383
                        if (c.ecx != 0x27CB7729u) {  // 0046831C jz 0x00468368
                            if (c.ecx != 0xEE378E4u) {  // 00468324 jz 0x0046834D
                                if (c.ecx != 0x27CB0F29u) goto loc_00468524;  // 0046832C jnz 0x00468524
                                if (c.eax != 0) {  // 00468334 jz 0x00468344
                                    c.ecx = R32(0x8C64B4u);  // 00468336 mov ecx, [0x008C64B4]
                                    W32(c.eax, c.ecx);  // 0046833C mov [eax], ecx
                                    c.eax = R32(0x8C64B4u);  // 0046833E mov eax, [0x008C64B4]
                                    return Ret(c);  // 00468343 ret
                                }
                                W32(0x8C64B4u, c.edx);  // 00468344 mov [0x008C64B4], edx
                                c.eax = c.edx;  // 0046834A mov eax, edx
                                return Ret(c);  // 0046834C ret
                            }
                            if (c.eax != 0) {  // 0046834F jz 0x0046835F
                                c.edx = R32(0x8C6430u);  // 00468351 mov edx, [0x008C6430]
                                W32(c.eax, c.edx);  // 00468357 mov [eax], edx
                                c.eax = R32(0x8C6430u);  // 00468359 mov eax, [0x008C6430]
                                return Ret(c);  // 0046835E ret
                            }
                            W32(0x8C6430u, c.edx);  // 0046835F mov [0x008C6430], edx
                            c.eax = c.edx;  // 00468365 mov eax, edx
                            return Ret(c);  // 00468367 ret
                        }
                        if (c.eax != 0) {  // 0046836A jz 0x0046837A
                            c.ecx = R32(0x8C64D8u);  // 0046836C mov ecx, [0x008C64D8]
                            W32(c.eax, c.ecx);  // 00468372 mov [eax], ecx
                            c.eax = R32(0x8C64D8u);  // 00468374 mov eax, [0x008C64D8]
                            return Ret(c);  // 00468379 ret
                        }
                        W32(0x8C64D8u, c.edx);  // 0046837A mov [0x008C64D8], edx
                        c.eax = c.edx;  // 00468380 mov eax, edx
                        return Ret(c);  // 00468382 ret
                    }
                    if (c.ecx != 0x3E05F9CBu) goto loc_00468524;  // 00468389 jnz 0x00468524
                    if (c.eax != 0) {  // 00468391 jz 0x004683A1
                        c.edx = R32(0x8C649Cu);  // 00468393 mov edx, [0x008C649C]
                        W32(c.eax, c.edx);  // 00468399 mov [eax], edx
                        c.eax = R32(0x8C649Cu);  // 0046839B mov eax, [0x008C649C]
                        return Ret(c);  // 004683A0 ret
                    }
                    W32(0x8C649Cu, c.edx);  // 004683A1 mov [0x008C649C], edx
                    c.eax = c.edx;  // 004683A7 mov eax, edx
                    return Ret(c);  // 004683A9 ret
                }
                if (c.eax != 0) {  // 004683AC jz 0x004683BC
                    c.ecx = R32(0x8C6454u);  // 004683AE mov ecx, [0x008C6454]
                    W32(c.eax, c.ecx);  // 004683B4 mov [eax], ecx
                    c.eax = R32(0x8C6454u);  // 004683B6 mov eax, [0x008C6454]
                    return Ret(c);  // 004683BB ret
                }
                W32(0x8C6454u, c.edx);  // 004683BC mov [0x008C6454], edx
                c.eax = c.edx;  // 004683C2 mov eax, edx
                return Ret(c);  // 004683C4 ret
            }
            if (c.ecx != 0x64CDC82Bu) {  // 004683CB jz 0x00468417
                if (c.ecx != 0x7FAAD04Au) {  // 004683D3 jz 0x004683FC
                    if (c.ecx != 0x98110BADu) goto loc_00468524;  // 004683DB jnz 0x00468524
                    if (c.eax != 0) {  // 004683E3 jz 0x004683F3
                        c.edx = R32(0x8C643Cu);  // 004683E5 mov edx, [0x008C643C]
                        W32(c.eax, c.edx);  // 004683EB mov [eax], edx
                        c.eax = R32(0x8C643Cu);  // 004683ED mov eax, [0x008C643C]
                        return Ret(c);  // 004683F2 ret
                    }
                    W32(0x8C643Cu, c.edx);  // 004683F3 mov [0x008C643C], edx
                    c.eax = c.edx;  // 004683F9 mov eax, edx
                    return Ret(c);  // 004683FB ret
                }
                if (c.eax != 0) {  // 004683FE jz 0x0046840E
                    c.ecx = R32(0x8C6460u);  // 00468400 mov ecx, [0x008C6460]
                    W32(c.eax, c.ecx);  // 00468406 mov [eax], ecx
                    c.eax = R32(0x8C6460u);  // 00468408 mov eax, [0x008C6460]
                    return Ret(c);  // 0046840D ret
                }
                W32(0x8C6460u, c.edx);  // 0046840E mov [0x008C6460], edx
                c.eax = c.edx;  // 00468414 mov eax, edx
                return Ret(c);  // 00468416 ret
            }
            if (c.eax != 0) {  // 00468419 jz 0x00468429
                c.edx = R32(0x8C6484u);  // 0046841B mov edx, [0x008C6484]
                W32(c.eax, c.edx);  // 00468421 mov [eax], edx
                c.eax = R32(0x8C6484u);  // 00468423 mov eax, [0x008C6484]
                return Ret(c);  // 00468428 ret
            }
            W32(0x8C6484u, c.edx);  // 00468429 mov [0x008C6484], edx
            c.eax = c.edx;  // 0046842F mov eax, edx
            return Ret(c);  // 00468431 ret
        }
        if (c.eax != 0) {  // 00468434 jz 0x00468444
            c.ecx = R32(0x8C6478u);  // 00468436 mov ecx, [0x008C6478]
            W32(c.eax, c.ecx);  // 0046843C mov [eax], ecx
            c.eax = R32(0x8C6478u);  // 0046843E mov eax, [0x008C6478]
            return Ret(c);  // 00468443 ret
        }
        W32(0x8C6478u, c.edx);  // 00468444 mov [0x008C6478], edx
        c.eax = c.edx;  // 0046844A mov eax, edx
        return Ret(c);  // 0046844C ret
    }
    if (c.ecx <= 0xB4F437BFu) {  // 00468453 jnbe 0x0046850C
        if (c.ecx != 0xB4F437BFu) {  // 00468459 jz 0x004684F1
            if (c.ecx <= 0xA315D390u) {  // 00468465 jnbe 0x004684CE
                if (c.ecx != 0xA315D390u) {  // 00468467 jz 0x004684B3
                    if (c.ecx != 0x99C9F2C0u) {  // 0046846F jz 0x00468498
                        if (c.ecx != 0x99C9F2DEu) goto loc_00468524;  // 00468477 jnz 0x00468524
                        if (c.eax != 0) {  // 0046847F jz 0x0046848F
                            c.edx = R32(0x8C64CCu);  // 00468481 mov edx, [0x008C64CC]
                            W32(c.eax, c.edx);  // 00468487 mov [eax], edx
                            c.eax = R32(0x8C64CCu);  // 00468489 mov eax, [0x008C64CC]
                            return Ret(c);  // 0046848E ret
                        }
                        W32(0x8C64CCu, c.edx);  // 0046848F mov [0x008C64CC], edx
                        c.eax = c.edx;  // 00468495 mov eax, edx
                        return Ret(c);  // 00468497 ret
                    }
                    if (c.eax != 0) {  // 0046849A jz 0x004684AA
                        c.ecx = R32(0x8C64A8u);  // 0046849C mov ecx, [0x008C64A8]
                        W32(c.eax, c.ecx);  // 004684A2 mov [eax], ecx
                        c.eax = R32(0x8C64A8u);  // 004684A4 mov eax, [0x008C64A8]
                        return Ret(c);  // 004684A9 ret
                    }
                    W32(0x8C64A8u, c.edx);  // 004684AA mov [0x008C64A8], edx
                    c.eax = c.edx;  // 004684B0 mov eax, edx
                    return Ret(c);  // 004684B2 ret
                }
                if (c.eax != 0) {  // 004684B5 jz 0x004684C5
                    c.edx = R32(0x8C6490u);  // 004684B7 mov edx, [0x008C6490]
                    W32(c.eax, c.edx);  // 004684BD mov [eax], edx
                    c.eax = R32(0x8C6490u);  // 004684BF mov eax, [0x008C6490]
                    return Ret(c);  // 004684C4 ret
                }
                W32(0x8C6490u, c.edx);  // 004684C5 mov [0x008C6490], edx
                c.eax = c.edx;  // 004684CB mov eax, edx
                return Ret(c);  // 004684CD ret
            }
            if (c.ecx != 0xA63402C6u) goto loc_00468524;  // 004684D4 jnz 0x00468524
            if (c.eax != 0) {  // 004684D8 jz 0x004684E8
                c.ecx = R32(0x8C6448u);  // 004684DA mov ecx, [0x008C6448]
                W32(c.eax, c.ecx);  // 004684E0 mov [eax], ecx
                c.eax = R32(0x8C6448u);  // 004684E2 mov eax, [0x008C6448]
                return Ret(c);  // 004684E7 ret
            }
            W32(0x8C6448u, c.edx);  // 004684E8 mov [0x008C6448], edx
            c.eax = c.edx;  // 004684EE mov eax, edx
            return Ret(c);  // 004684F0 ret
        }
        if (c.eax != 0) {  // 004684F3 jz 0x00468503
            c.edx = R32(0x8C6424u);  // 004684F5 mov edx, [0x008C6424]
            W32(c.eax, c.edx);  // 004684FB mov [eax], edx
            c.eax = R32(0x8C6424u);  // 004684FD mov eax, [0x008C6424]
            return Ret(c);  // 00468502 ret
        }
        W32(0x8C6424u, c.edx);  // 00468503 mov [0x008C6424], edx
        c.eax = c.edx;  // 00468509 mov eax, edx
        return Ret(c);  // 0046850B ret
    }
    if (c.ecx == 0xF55A092Du) goto loc_0046855D;  // 00468512 jz 0x0046855D
    if (c.ecx == 0xF961FE30u) goto loc_00468542;  // 0046851A jz 0x00468542
    if (c.ecx == 0xF96EFE30u) goto loc_00468527;  // 00468522 jz 0x00468527
loc_00468524:
    c.eax = 0u;  // 00468524 xor eax, eax
    return Ret(c);  // 00468526 ret
loc_00468527:
    if (c.eax != 0) {  // 00468529 jz 0x00468539
        c.ecx = R32(0x8C64E4u);  // 0046852B mov ecx, [0x008C64E4]
        W32(c.eax, c.ecx);  // 00468531 mov [eax], ecx
        c.eax = R32(0x8C64E4u);  // 00468533 mov eax, [0x008C64E4]
        return Ret(c);  // 00468538 ret
    }
    W32(0x8C64E4u, c.edx);  // 00468539 mov [0x008C64E4], edx
    c.eax = c.edx;  // 0046853F mov eax, edx
    return Ret(c);  // 00468541 ret
loc_00468542:
    if (c.eax != 0) {  // 00468544 jz 0x00468554
        c.edx = R32(0x8C64C0u);  // 00468546 mov edx, [0x008C64C0]
        W32(c.eax, c.edx);  // 0046854C mov [eax], edx
        c.eax = R32(0x8C64C0u);  // 0046854E mov eax, [0x008C64C0]
        return Ret(c);  // 00468553 ret
    }
    W32(0x8C64C0u, c.edx);  // 00468554 mov [0x008C64C0], edx
    c.eax = c.edx;  // 0046855A mov eax, edx
    return Ret(c);  // 0046855C ret
loc_0046855D:
    if (c.eax != 0) {  // 0046855F jz 0x0046856F
        c.ecx = R32(0x8C646Cu);  // 00468561 mov ecx, [0x008C646C]
        W32(c.eax, c.ecx);  // 00468567 mov [eax], ecx
        c.eax = R32(0x8C646Cu);  // 00468569 mov eax, [0x008C646C]
        return Ret(c);  // 0046856E ret
    }
    W32(0x8C646Cu, c.edx);  // 0046856F mov [0x008C646C], edx
    c.eax = c.edx;  // 00468575 mov eax, edx
    return Ret(c);  // 00468577 ret
}

// LevelScript_oran_AnimHandles_oran_halftrack_passenger4_469920 (00469920): (key in ecx, out* in eax, value in edx) the oran_halftrack_passenger4 anim handle table: by the hashed anim name a static handle word read into *out, or set from edx when out is 0 (the same code as LevelScript_oran_AnimHandles_oran_halftrack_passenger4, 0x00468060, of ORAN)
void LevelScript_oran_AnimHandles_oran_halftrack_passenger4_469920(X86Context& c) {
    if (c.ecx <= 0x99B93D59u) {  // 00469926 jnbe 0x00469A7D
        if (c.ecx != 0x99B93D59u) {  // 0046992C jz 0x00469A62
            if (c.ecx <= 0x3E05F1CBu) {  // 00469938 jnbe 0x004699F5
                if (c.ecx != 0x3E05F1CBu) {  // 0046993E jz 0x004699DA
                    if (c.ecx <= 0x27CB0B29u) {  // 0046994A jnbe 0x004699B3
                        if (c.ecx != 0x27CB0B29u) {  // 0046994C jz 0x00469998
                            if (c.ecx != 0x44FF5EAu) {  // 00469954 jz 0x0046997D
                                if (c.ecx != 0xEE3F8E4u) goto loc_00469B54;  // 0046995C jnz 0x00469B54
                                if (c.eax != 0) {  // 00469964 jz 0x00469974
                                    c.ecx = R32(0x8C6B2Cu);  // 00469966 mov ecx, [0x008C6B2C]
                                    W32(c.eax, c.ecx);  // 0046996C mov [eax], ecx
                                    c.eax = R32(0x8C6B2Cu);  // 0046996E mov eax, [0x008C6B2C]
                                    return Ret(c);  // 00469973 ret
                                }
                                W32(0x8C6B2Cu, c.edx);  // 00469974 mov [0x008C6B2C], edx
                                c.eax = c.edx;  // 0046997A mov eax, edx
                                return Ret(c);  // 0046997C ret
                            }
                            if (c.eax != 0) {  // 0046997F jz 0x0046998F
                                c.edx = R32(0x8C6B50u);  // 00469981 mov edx, [0x008C6B50]
                                W32(c.eax, c.edx);  // 00469987 mov [eax], edx
                                c.eax = R32(0x8C6B50u);  // 00469989 mov eax, [0x008C6B50]
                                return Ret(c);  // 0046998E ret
                            }
                            W32(0x8C6B50u, c.edx);  // 0046998F mov [0x008C6B50], edx
                            c.eax = c.edx;  // 00469995 mov eax, edx
                            return Ret(c);  // 00469997 ret
                        }
                        if (c.eax != 0) {  // 0046999A jz 0x004699AA
                            c.ecx = R32(0x8C6BB0u);  // 0046999C mov ecx, [0x008C6BB0]
                            W32(c.eax, c.ecx);  // 004699A2 mov [eax], ecx
                            c.eax = R32(0x8C6BB0u);  // 004699A4 mov eax, [0x008C6BB0]
                            return Ret(c);  // 004699A9 ret
                        }
                        W32(0x8C6BB0u, c.edx);  // 004699AA mov [0x008C6BB0], edx
                        c.eax = c.edx;  // 004699B0 mov eax, edx
                        return Ret(c);  // 004699B2 ret
                    }
                    if (c.ecx != 0x27CB7329u) goto loc_00469B54;  // 004699B9 jnz 0x00469B54
                    if (c.eax != 0) {  // 004699C1 jz 0x004699D1
                        c.edx = R32(0x8C6BD4u);  // 004699C3 mov edx, [0x008C6BD4]
                        W32(c.eax, c.edx);  // 004699C9 mov [eax], edx
                        c.eax = R32(0x8C6BD4u);  // 004699CB mov eax, [0x008C6BD4]
                        return Ret(c);  // 004699D0 ret
                    }
                    W32(0x8C6BD4u, c.edx);  // 004699D1 mov [0x008C6BD4], edx
                    c.eax = c.edx;  // 004699D7 mov eax, edx
                    return Ret(c);  // 004699D9 ret
                }
                if (c.eax != 0) {  // 004699DC jz 0x004699EC
                    c.ecx = R32(0x8C6B98u);  // 004699DE mov ecx, [0x008C6B98]
                    W32(c.eax, c.ecx);  // 004699E4 mov [eax], ecx
                    c.eax = R32(0x8C6B98u);  // 004699E6 mov eax, [0x008C6B98]
                    return Ret(c);  // 004699EB ret
                }
                W32(0x8C6B98u, c.edx);  // 004699EC mov [0x008C6B98], edx
                c.eax = c.edx;  // 004699F2 mov eax, edx
                return Ret(c);  // 004699F4 ret
            }
            if (c.ecx != 0x3FAAD04Au) {  // 004699FB jz 0x00469A47
                if (c.ecx != 0x6CCDC82Bu) {  // 00469A03 jz 0x00469A2C
                    if (c.ecx != 0x98110BACu) goto loc_00469B54;  // 00469A0B jnz 0x00469B54
                    if (c.eax != 0) {  // 00469A13 jz 0x00469A23
                        c.edx = R32(0x8C6B38u);  // 00469A15 mov edx, [0x008C6B38]
                        W32(c.eax, c.edx);  // 00469A1B mov [eax], edx
                        c.eax = R32(0x8C6B38u);  // 00469A1D mov eax, [0x008C6B38]
                        return Ret(c);  // 00469A22 ret
                    }
                    W32(0x8C6B38u, c.edx);  // 00469A23 mov [0x008C6B38], edx
                    c.eax = c.edx;  // 00469A29 mov eax, edx
                    return Ret(c);  // 00469A2B ret
                }
                if (c.eax != 0) {  // 00469A2E jz 0x00469A3E
                    c.ecx = R32(0x8C6B80u);  // 00469A30 mov ecx, [0x008C6B80]
                    W32(c.eax, c.ecx);  // 00469A36 mov [eax], ecx
                    c.eax = R32(0x8C6B80u);  // 00469A38 mov eax, [0x008C6B80]
                    return Ret(c);  // 00469A3D ret
                }
                W32(0x8C6B80u, c.edx);  // 00469A3E mov [0x008C6B80], edx
                c.eax = c.edx;  // 00469A44 mov eax, edx
                return Ret(c);  // 00469A46 ret
            }
            if (c.eax != 0) {  // 00469A49 jz 0x00469A59
                c.edx = R32(0x8C6B5Cu);  // 00469A4B mov edx, [0x008C6B5C]
                W32(c.eax, c.edx);  // 00469A51 mov [eax], edx
                c.eax = R32(0x8C6B5Cu);  // 00469A53 mov eax, [0x008C6B5C]
                return Ret(c);  // 00469A58 ret
            }
            W32(0x8C6B5Cu, c.edx);  // 00469A59 mov [0x008C6B5C], edx
            c.eax = c.edx;  // 00469A5F mov eax, edx
            return Ret(c);  // 00469A61 ret
        }
        if (c.eax != 0) {  // 00469A64 jz 0x00469A74
            c.ecx = R32(0x8C6B74u);  // 00469A66 mov ecx, [0x008C6B74]
            W32(c.eax, c.ecx);  // 00469A6C mov [eax], ecx
            c.eax = R32(0x8C6B74u);  // 00469A6E mov eax, [0x008C6B74]
            return Ret(c);  // 00469A73 ret
        }
        W32(0x8C6B74u, c.edx);  // 00469A74 mov [0x008C6B74], edx
        c.eax = c.edx;  // 00469A7A mov eax, edx
        return Ret(c);  // 00469A7C ret
    }
    if (c.ecx <= 0xE315D390u) {  // 00469A83 jnbe 0x00469B3C
        if (c.ecx != 0xE315D390u) {  // 00469A89 jz 0x00469B21
            if (c.ecx <= 0xA63406C6u) {  // 00469A95 jnbe 0x00469AFE
                if (c.ecx != 0xA63406C6u) {  // 00469A97 jz 0x00469AE3
                    if (c.ecx != 0x99C9F2C1u) {  // 00469A9F jz 0x00469AC8
                        if (c.ecx != 0x99C9F2DFu) goto loc_00469B54;  // 00469AA7 jnz 0x00469B54
                        if (c.eax != 0) {  // 00469AAF jz 0x00469ABF
                            c.edx = R32(0x8C6BC8u);  // 00469AB1 mov edx, [0x008C6BC8]
                            W32(c.eax, c.edx);  // 00469AB7 mov [eax], edx
                            c.eax = R32(0x8C6BC8u);  // 00469AB9 mov eax, [0x008C6BC8]
                            return Ret(c);  // 00469ABE ret
                        }
                        W32(0x8C6BC8u, c.edx);  // 00469ABF mov [0x008C6BC8], edx
                        c.eax = c.edx;  // 00469AC5 mov eax, edx
                        return Ret(c);  // 00469AC7 ret
                    }
                    if (c.eax != 0) {  // 00469ACA jz 0x00469ADA
                        c.ecx = R32(0x8C6BA4u);  // 00469ACC mov ecx, [0x008C6BA4]
                        W32(c.eax, c.ecx);  // 00469AD2 mov [eax], ecx
                        c.eax = R32(0x8C6BA4u);  // 00469AD4 mov eax, [0x008C6BA4]
                        return Ret(c);  // 00469AD9 ret
                    }
                    W32(0x8C6BA4u, c.edx);  // 00469ADA mov [0x008C6BA4], edx
                    c.eax = c.edx;  // 00469AE0 mov eax, edx
                    return Ret(c);  // 00469AE2 ret
                }
                if (c.eax != 0) {  // 00469AE5 jz 0x00469AF5
                    c.edx = R32(0x8C6B44u);  // 00469AE7 mov edx, [0x008C6B44]
                    W32(c.eax, c.edx);  // 00469AED mov [eax], edx
                    c.eax = R32(0x8C6B44u);  // 00469AEF mov eax, [0x008C6B44]
                    return Ret(c);  // 00469AF4 ret
                }
                W32(0x8C6B44u, c.edx);  // 00469AF5 mov [0x008C6B44], edx
                c.eax = c.edx;  // 00469AFB mov eax, edx
                return Ret(c);  // 00469AFD ret
            }
            if (c.ecx != 0xB6F437BFu) goto loc_00469B54;  // 00469B04 jnz 0x00469B54
            if (c.eax != 0) {  // 00469B08 jz 0x00469B18
                c.ecx = R32(0x8C6B20u);  // 00469B0A mov ecx, [0x008C6B20]
                W32(c.eax, c.ecx);  // 00469B10 mov [eax], ecx
                c.eax = R32(0x8C6B20u);  // 00469B12 mov eax, [0x008C6B20]
                return Ret(c);  // 00469B17 ret
            }
            W32(0x8C6B20u, c.edx);  // 00469B18 mov [0x008C6B20], edx
            c.eax = c.edx;  // 00469B1E mov eax, edx
            return Ret(c);  // 00469B20 ret
        }
        if (c.eax != 0) {  // 00469B23 jz 0x00469B33
            c.edx = R32(0x8C6B8Cu);  // 00469B25 mov edx, [0x008C6B8C]
            W32(c.eax, c.edx);  // 00469B2B mov [eax], edx
            c.eax = R32(0x8C6B8Cu);  // 00469B2D mov eax, [0x008C6B8C]
            return Ret(c);  // 00469B32 ret
        }
        W32(0x8C6B8Cu, c.edx);  // 00469B33 mov [0x008C6B8C], edx
        c.eax = c.edx;  // 00469B39 mov eax, edx
        return Ret(c);  // 00469B3B ret
    }
    if (c.ecx == 0xF55A0925u) goto loc_00469B8D;  // 00469B42 jz 0x00469B8D
    if (c.ecx == 0xF9617E30u) goto loc_00469B72;  // 00469B4A jz 0x00469B72
    if (c.ecx == 0xF96E7E30u) goto loc_00469B57;  // 00469B52 jz 0x00469B57
loc_00469B54:
    c.eax = 0u;  // 00469B54 xor eax, eax
    return Ret(c);  // 00469B56 ret
loc_00469B57:
    if (c.eax != 0) {  // 00469B59 jz 0x00469B69
        c.ecx = R32(0x8C6BE0u);  // 00469B5B mov ecx, [0x008C6BE0]
        W32(c.eax, c.ecx);  // 00469B61 mov [eax], ecx
        c.eax = R32(0x8C6BE0u);  // 00469B63 mov eax, [0x008C6BE0]
        return Ret(c);  // 00469B68 ret
    }
    W32(0x8C6BE0u, c.edx);  // 00469B69 mov [0x008C6BE0], edx
    c.eax = c.edx;  // 00469B6F mov eax, edx
    return Ret(c);  // 00469B71 ret
loc_00469B72:
    if (c.eax != 0) {  // 00469B74 jz 0x00469B84
        c.edx = R32(0x8C6BBCu);  // 00469B76 mov edx, [0x008C6BBC]
        W32(c.eax, c.edx);  // 00469B7C mov [eax], edx
        c.eax = R32(0x8C6BBCu);  // 00469B7E mov eax, [0x008C6BBC]
        return Ret(c);  // 00469B83 ret
    }
    W32(0x8C6BBCu, c.edx);  // 00469B84 mov [0x008C6BBC], edx
    c.eax = c.edx;  // 00469B8A mov eax, edx
    return Ret(c);  // 00469B8C ret
loc_00469B8D:
    if (c.eax != 0) {  // 00469B8F jz 0x00469B9F
        c.ecx = R32(0x8C6B68u);  // 00469B91 mov ecx, [0x008C6B68]
        W32(c.eax, c.ecx);  // 00469B97 mov [eax], ecx
        c.eax = R32(0x8C6B68u);  // 00469B99 mov eax, [0x008C6B68]
        return Ret(c);  // 00469B9E ret
    }
    W32(0x8C6B68u, c.edx);  // 00469B9F mov [0x008C6B68], edx
    c.eax = c.edx;  // 00469BA5 mov eax, edx
    return Ret(c);  // 00469BA7 ret
}

// LevelScript_oran_AnimHandles_oran_halftrack_passenger2 (00469D70): (key in ecx, out* in eax, value in edx) the oran_halftrack_passenger2 anim handle table: by the hashed anim name a static handle word read into *out, or set from edx when out is 0 (the same code as LevelScript_oran_AnimHandles_oran_halftrack_passenger2, 0x00467E20, of ORAN)
void LevelScript_oran_AnimHandles_oran_halftrack_passenger2(X86Context& c) {
    if (c.ecx <= 0x27CB0929u) {  // 00469D76 jnbe 0x00469EA0
        if (c.ecx != 0x27CB0929u) {  // 00469D7C jz 0x00469E85
            if (c.ecx <= 0x19C9F2C1u) {  // 00469D88 jnbe 0x00469E18
                if (c.ecx != 0x19C9F2C1u) {  // 00469D8E jz 0x00469DFD
                    if (c.ecx != 0xEE3B8E4u) {  // 00469D96 jz 0x00469DE2
                        if (c.ecx != 0x18110BACu) {  // 00469D9E jz 0x00469DC7
                            if (c.ecx != 0x19B93D59u) goto loc_00469F4E;  // 00469DA6 jnz 0x00469F4E
                            if (c.eax != 0) {  // 00469DAE jz 0x00469DBE
                                c.ecx = R32(0x8C6CD0u);  // 00469DB0 mov ecx, [0x008C6CD0]
                                W32(c.eax, c.ecx);  // 00469DB6 mov [eax], ecx
                                c.eax = R32(0x8C6CD0u);  // 00469DB8 mov eax, [0x008C6CD0]
                                return Ret(c);  // 00469DBD ret
                            }
                            W32(0x8C6CD0u, c.edx);  // 00469DBE mov [0x008C6CD0], edx
                            c.eax = c.edx;  // 00469DC4 mov eax, edx
                            return Ret(c);  // 00469DC6 ret
                        }
                        if (c.eax != 0) {  // 00469DC9 jz 0x00469DD9
                            c.edx = R32(0x8C6C94u);  // 00469DCB mov edx, [0x008C6C94]
                            W32(c.eax, c.edx);  // 00469DD1 mov [eax], edx
                            c.eax = R32(0x8C6C94u);  // 00469DD3 mov eax, [0x008C6C94]
                            return Ret(c);  // 00469DD8 ret
                        }
                        W32(0x8C6C94u, c.edx);  // 00469DD9 mov [0x008C6C94], edx
                        c.eax = c.edx;  // 00469DDF mov eax, edx
                        return Ret(c);  // 00469DE1 ret
                    }
                    if (c.eax != 0) {  // 00469DE4 jz 0x00469DF4
                        c.ecx = R32(0x8C6C88u);  // 00469DE6 mov ecx, [0x008C6C88]
                        W32(c.eax, c.ecx);  // 00469DEC mov [eax], ecx
                        c.eax = R32(0x8C6C88u);  // 00469DEE mov eax, [0x008C6C88]
                        return Ret(c);  // 00469DF3 ret
                    }
                    W32(0x8C6C88u, c.edx);  // 00469DF4 mov [0x008C6C88], edx
                    c.eax = c.edx;  // 00469DFA mov eax, edx
                    return Ret(c);  // 00469DFC ret
                }
                if (c.eax != 0) {  // 00469DFF jz 0x00469E0F
                    c.edx = R32(0x8C6CE8u);  // 00469E01 mov edx, [0x008C6CE8]
                    W32(c.eax, c.edx);  // 00469E07 mov [eax], edx
                    c.eax = R32(0x8C6CE8u);  // 00469E09 mov eax, [0x008C6CE8]
                    return Ret(c);  // 00469E0E ret
                }
                W32(0x8C6CE8u, c.edx);  // 00469E0F mov [0x008C6CE8], edx
                c.eax = c.edx;  // 00469E15 mov eax, edx
                return Ret(c);  // 00469E17 ret
            }
            if (c.ecx != 0x19C9F2DFu) {  // 00469E1E jz 0x00469E6A
                if (c.ecx != 0x1FAAD04Au) {  // 00469E26 jz 0x00469E4F
                    if (c.ecx != 0x244FF5EAu) goto loc_00469F4E;  // 00469E2E jnz 0x00469F4E
                    if (c.eax != 0) {  // 00469E36 jz 0x00469E46
                        c.ecx = R32(0x8C6CACu);  // 00469E38 mov ecx, [0x008C6CAC]
                        W32(c.eax, c.ecx);  // 00469E3E mov [eax], ecx
                        c.eax = R32(0x8C6CACu);  // 00469E40 mov eax, [0x008C6CAC]
                        return Ret(c);  // 00469E45 ret
                    }
                    W32(0x8C6CACu, c.edx);  // 00469E46 mov [0x008C6CAC], edx
                    c.eax = c.edx;  // 00469E4C mov eax, edx
                    return Ret(c);  // 00469E4E ret
                }
                if (c.eax != 0) {  // 00469E51 jz 0x00469E61
                    c.edx = R32(0x8C6CB8u);  // 00469E53 mov edx, [0x008C6CB8]
                    W32(c.eax, c.edx);  // 00469E59 mov [eax], edx
                    c.eax = R32(0x8C6CB8u);  // 00469E5B mov eax, [0x008C6CB8]
                    return Ret(c);  // 00469E60 ret
                }
                W32(0x8C6CB8u, c.edx);  // 00469E61 mov [0x008C6CB8], edx
                c.eax = c.edx;  // 00469E67 mov eax, edx
                return Ret(c);  // 00469E69 ret
            }
            if (c.eax != 0) {  // 00469E6C jz 0x00469E7C
                c.ecx = R32(0x8C6D0Cu);  // 00469E6E mov ecx, [0x008C6D0C]
                W32(c.eax, c.ecx);  // 00469E74 mov [eax], ecx
                c.eax = R32(0x8C6D0Cu);  // 00469E76 mov eax, [0x008C6D0C]
                return Ret(c);  // 00469E7B ret
            }
            W32(0x8C6D0Cu, c.edx);  // 00469E7C mov [0x008C6D0C], edx
            c.eax = c.edx;  // 00469E82 mov eax, edx
            return Ret(c);  // 00469E84 ret
        }
        if (c.eax != 0) {  // 00469E87 jz 0x00469E97
            c.edx = R32(0x8C6CF4u);  // 00469E89 mov edx, [0x008C6CF4]
            W32(c.eax, c.edx);  // 00469E8F mov [eax], edx
            c.eax = R32(0x8C6CF4u);  // 00469E91 mov eax, [0x008C6CF4]
            return Ret(c);  // 00469E96 ret
        }
        W32(0x8C6CF4u, c.edx);  // 00469E97 mov [0x008C6CF4], edx
        c.eax = c.edx;  // 00469E9D mov eax, edx
        return Ret(c);  // 00469E9F ret
    }
    if (c.ecx <= 0xB7F437BFu) {  // 00469EA6 jnbe 0x00469F36
        if (c.ecx != 0xB7F437BFu) {  // 00469EAC jz 0x00469F1B
            if (c.ecx != 0x27CB7129u) {  // 00469EB4 jz 0x00469F00
                if (c.ecx != 0x68CDC82Bu) {  // 00469EBC jz 0x00469EE5
                    if (c.ecx != 0xA63404C6u) goto loc_00469F4E;  // 00469EC4 jnz 0x00469F4E
                    if (c.eax != 0) {  // 00469ECC jz 0x00469EDC
                        c.ecx = R32(0x8C6CA0u);  // 00469ECE mov ecx, [0x008C6CA0]
                        W32(c.eax, c.ecx);  // 00469ED4 mov [eax], ecx
                        c.eax = R32(0x8C6CA0u);  // 00469ED6 mov eax, [0x008C6CA0]
                        return Ret(c);  // 00469EDB ret
                    }
                    W32(0x8C6CA0u, c.edx);  // 00469EDC mov [0x008C6CA0], edx
                    c.eax = c.edx;  // 00469EE2 mov eax, edx
                    return Ret(c);  // 00469EE4 ret
                }
                if (c.eax != 0) {  // 00469EE7 jz 0x00469EF7
                    c.edx = R32(0x8C6CDCu);  // 00469EE9 mov edx, [0x008C6CDC]
                    W32(c.eax, c.edx);  // 00469EEF mov [eax], edx
                    c.eax = R32(0x8C6CDCu);  // 00469EF1 mov eax, [0x008C6CDC]
                    return Ret(c);  // 00469EF6 ret
                }
                W32(0x8C6CDCu, c.edx);  // 00469EF7 mov [0x008C6CDC], edx
                c.eax = c.edx;  // 00469EFD mov eax, edx
                return Ret(c);  // 00469EFF ret
            }
            if (c.eax != 0) {  // 00469F02 jz 0x00469F12
                c.ecx = R32(0x8C6D18u);  // 00469F04 mov ecx, [0x008C6D18]
                W32(c.eax, c.ecx);  // 00469F0A mov [eax], ecx
                c.eax = R32(0x8C6D18u);  // 00469F0C mov eax, [0x008C6D18]
                return Ret(c);  // 00469F11 ret
            }
            W32(0x8C6D18u, c.edx);  // 00469F12 mov [0x008C6D18], edx
            c.eax = c.edx;  // 00469F18 mov eax, edx
            return Ret(c);  // 00469F1A ret
        }
        if (c.eax != 0) {  // 00469F1D jz 0x00469F2D
            c.edx = R32(0x8C6C7Cu);  // 00469F1F mov edx, [0x008C6C7C]
            W32(c.eax, c.edx);  // 00469F25 mov [eax], edx
            c.eax = R32(0x8C6C7Cu);  // 00469F27 mov eax, [0x008C6C7C]
            return Ret(c);  // 00469F2C ret
        }
        W32(0x8C6C7Cu, c.edx);  // 00469F2D mov [0x008C6C7C], edx
        c.eax = c.edx;  // 00469F33 mov eax, edx
        return Ret(c);  // 00469F35 ret
    }
    if (c.ecx == 0xF55A0921u) goto loc_00469F87;  // 00469F3C jz 0x00469F87
    if (c.ecx == 0xF9613E30u) goto loc_00469F6C;  // 00469F44 jz 0x00469F6C
    if (c.ecx == 0xF96E3E30u) goto loc_00469F51;  // 00469F4C jz 0x00469F51
loc_00469F4E:
    c.eax = 0u;  // 00469F4E xor eax, eax
    return Ret(c);  // 00469F50 ret
loc_00469F51:
    if (c.eax != 0) {  // 00469F53 jz 0x00469F63
        c.ecx = R32(0x8C6D24u);  // 00469F55 mov ecx, [0x008C6D24]
        W32(c.eax, c.ecx);  // 00469F5B mov [eax], ecx
        c.eax = R32(0x8C6D24u);  // 00469F5D mov eax, [0x008C6D24]
        return Ret(c);  // 00469F62 ret
    }
    W32(0x8C6D24u, c.edx);  // 00469F63 mov [0x008C6D24], edx
    c.eax = c.edx;  // 00469F69 mov eax, edx
    return Ret(c);  // 00469F6B ret
loc_00469F6C:
    if (c.eax != 0) {  // 00469F6E jz 0x00469F7E
        c.edx = R32(0x8C6D00u);  // 00469F70 mov edx, [0x008C6D00]
        W32(c.eax, c.edx);  // 00469F76 mov [eax], edx
        c.eax = R32(0x8C6D00u);  // 00469F78 mov eax, [0x008C6D00]
        return Ret(c);  // 00469F7D ret
    }
    W32(0x8C6D00u, c.edx);  // 00469F7E mov [0x008C6D00], edx
    c.eax = c.edx;  // 00469F84 mov eax, edx
    return Ret(c);  // 00469F86 ret
loc_00469F87:
    if (c.eax != 0) {  // 00469F89 jz 0x00469F99
        c.ecx = R32(0x8C6CC4u);  // 00469F8B mov ecx, [0x008C6CC4]
        W32(c.eax, c.ecx);  // 00469F91 mov [eax], ecx
        c.eax = R32(0x8C6CC4u);  // 00469F93 mov eax, [0x008C6CC4]
        return Ret(c);  // 00469F98 ret
    }
    W32(0x8C6CC4u, c.edx);  // 00469F99 mov [0x008C6CC4], edx
    c.eax = c.edx;  // 00469F9F mov eax, edx
    return Ret(c);  // 00469FA1 ret
}

// BroLvl_oran_AnimCallByNames (0046A2E0): (a, b) both names hashed (Scr_HashName) and passed with 0 to BroLvl_prologue_AnimCallByType; the result made a mask (-1 when it is not 0) and anded with the first hash (the same code as BroLvl_prologue_AnimCallByNames, 0x0041BA00, of PROLOGUE)
void BroLvl_oran_AnimCallByNames(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 0046A2E0 sub esp, 0x08
    c.eax = R32(c.esp + 0xCu);  // 0046A2E3 mov eax, [esp+0x0C]
    Push(c, c.esi);  // 0046A2E7 push esi
    Push(c, c.eax);  // 0046A2E8 push eax
    c.ecx = c.esp + 0xCu;  // 0046A2E9 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0046A2ED push ecx
    W32(c.esp + 0xCu, 0x0u);  // 0046A2EE mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D890, 0x0046A2FB);  // 0046A2F6 call 0x0011D890
    c.edx = R32(c.esp + 0x1Cu);  // 0046A2FB mov edx, [esp+0x1C]
    c.esi = R32(c.eax);  // 0046A2FF mov esi, [eax]
    Push(c, c.edx);  // 0046A301 push edx
    c.eax = c.esp + 0x14u;  // 0046A302 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0046A306 push eax
    CallAt(c, 0x0011D890, 0x0046A30C);  // 0046A307 call 0x0011D890
    c.eax = R32(c.eax);  // 0046A30C mov eax, [eax]
    Push(c, 0x0u);  // 0046A30E push 0x00
    c.ecx = c.esp + 0x18u;  // 0046A310 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0046A314 push ecx
    Push(c, c.eax);  // 0046A315 push eax
    Push(c, c.esi);  // 0046A316 push esi
    CallAt(c, 0x00469FC0, 0x0046A31C);  // 0046A317 call 0x00469FC0
    c.ecx = R32(c.esp + 0x24u);  // 0046A31C mov ecx, [esp+0x24]
    c.esp = c.esp + 0x20u;  // 0046A320 add esp, 0x20
    c.eax = 0u - c.eax;  // 0046A323 neg eax
    c.eax = c.eax != 0 ? 0xFFFFFFFFu : 0u;  // 0046A325 sbb eax, eax (the carry of the neg: the value was not 0)
    c.eax = c.eax & c.ecx;  // 0046A327 and eax, ecx
    c.esi = Pop(c);  // 0046A329 pop esi
    c.esp = c.esp + 0x8u;  // 0046A32A add esp, 0x08
    return Ret(c);  // 0046A32D ret
}

// BroLvl_oran_SpawnSpitfire_2 (00485240): a Spitfire spawned: oran_Vehicles, Spitfire_noturret and v_spitfire_flying made strings, the vehicle made (0x922494, 0x9222FC) and set up (BroLvl_oran_EntSetup47B350) (the same code as BroLvl_oran_SpawnSpitfire_2, 0x00485140, of ORAN)
void BroLvl_oran_SpawnSpitfire_2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00485240 push 0xFFFFFFFF
    Push(c, 0x341040u);  // 00485242 push 0x341040
    c.eax = R32(c.fs_base);  // 00485247 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0048524D push eax
    W32(c.fs_base, c.esp);  // 0048524E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00485255 sub esp, 0x0C
    Push(c, c.esi);  // 00485258 push esi
    Push(c, c.edi);  // 00485259 push edi
    Push(c, 0x7F8DA8u);  // 0048525A push 0x7F8DA8
    c.ecx = c.esp + 0x14u;  // 0048525F lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, 0x0u);  // 00485263 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011EB50, 0x00485270);  // 0048526B call 0x0011EB50
    Push(c, 0x7F8DC8u);  // 00485270 push 0x7F8DC8
    c.ecx = c.esp + 0x10u;  // 00485275 lea ecx, [esp+0x10]
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 00485279 mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x0011EB50, 0x00485283);  // 0048527E call 0x0011EB50
    Push(c, 0x7F8DB8u);  // 00485283 push 0x7F8DB8
    c.ecx = c.esp + 0xCu;  // 00485288 lea ecx, [esp+0x0C]
    W8(c.esp + 0x20u, uint8_t(0x2u));  // 0048528C mov byte ptr [esp+0x20], 0x02
    CallAt(c, 0x0011EB50, 0x00485296);  // 00485291 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 00485296 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0048529A push eax
    W8(c.esp + 0x20u, uint8_t(0x3u));  // 0048529B mov byte ptr [esp+0x20], 0x03
    CallAt(c, R32(0x922494u), 0x004852A6);  // 004852A0 call [0x00922494]
    Push(c, c.eax);  // 004852A6 push eax
    c.ecx = c.esp + 0x44u;  // 004852A7 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 004852AB push ecx
    c.edx = c.esp + 0x38u;  // 004852AC lea edx, [esp+0x38]
    Push(c, c.edx);  // 004852B0 push edx
    c.eax = c.esp + 0x1Cu;  // 004852B1 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004852B5 push eax
    c.ecx = c.esp + 0x3Cu;  // 004852B6 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 004852BA push ecx
    c.edx = c.esp + 0x20u;  // 004852BB lea edx, [esp+0x20]
    Push(c, c.edx);  // 004852BF push edx
    CallAt(c, R32(0x9222FCu), 0x004852C6);  // 004852C0 call [0x009222FC]
    c.esp = c.esp + 0x1Cu;  // 004852C6 add esp, 0x1C
    c.ecx = c.esp + 0x8u;  // 004852C9 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 004852CD mov esi, eax
    W8(c.esp + 0x1Cu, uint8_t(0x2u));  // 004852CF mov byte ptr [esp+0x1C], 0x02
    CallAt(c, 0x0011D640, 0x004852D9);  // 004852D4 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 004852D9 lea ecx, [esp+0x0C]
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 004852DD mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D640, 0x004852E7);  // 004852E2 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004852E7 lea ecx, [esp+0x10]
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 004852EB mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D640, 0x004852F5);  // 004852F0 call 0x0011D640
    c.eax = R32(c.esp + 0x48u);  // 004852F5 mov eax, [esp+0x48]
    c.ecx = R32(c.esp + 0x38u);  // 004852F9 mov ecx, [esp+0x38]
    Push(c, c.eax);  // 004852FD push eax
    Push(c, c.ecx);  // 004852FE push ecx
    Push(c, c.ecx);  // 004852FF push ecx
    c.eax = c.esp;  // 00485300 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 00485302 mov [esp+0x54], esp
    W32(c.eax, c.esi);  // 00485306 mov [eax], esi
    CallAt(c, 0x00481B80, 0x0048530D);  // 00485308 call 0x00481B80
    c.edi = R32(c.esp + 0x30u);  // 0048530D mov edi, [esp+0x30]
    c.esp = c.esp + 0xCu;  // 00485311 add esp, 0x0C
    c.ecx = c.esp + 0x28u;  // 00485314 lea ecx, [esp+0x28]
    W32(c.edi, c.esi);  // 00485318 mov [edi], esi
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0048531A mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00485327);  // 00485322 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 00485327 mov ecx, [esp+0x14]
    c.eax = c.edi;  // 0048532B mov eax, edi
    c.edi = Pop(c);  // 0048532D pop edi
    W32(c.fs_base, c.ecx);  // 0048532E mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00485335 pop esi
    c.esp = c.esp + 0x18u;  // 00485336 add esp, 0x18
    return Ret(c);  // 00485339 ret
}

// BroLvl_oran_SpawnSpitfireCopy (004894E0): (name, ...) the name copied (ScriptString_Copy) and passed to BroLvl_oran_SpawnSpitfire_2, then released (the same code as BroLvl_oran_SpawnSpitfireCopy, 0x004891D0, of ORAN)
void BroLvl_oran_SpawnSpitfireCopy(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004894E0 push 0xFFFFFFFF
    Push(c, 0x341336u);  // 004894E2 push 0x341336
    c.eax = R32(c.fs_base);  // 004894E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004894ED push eax
    W32(c.fs_base, c.esp);  // 004894EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004894F5 sub esp, 0x10
    Push(c, c.esi);  // 004894F8 push esi
    c.xmm[0] = X86Xmm{};  // 004894F9 xorps xmm0, xmm0
    Push(c, c.ecx);  // 004894FC push ecx
    c.eax = c.esp;  // 004894FD mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004894FF mov [esp+0x08], esp
    W8(c.eax, uint8_t(0x0u));  // 00489503 mov byte ptr [eax], 0x00
    c.esp = c.esp - 0xCu;  // 00489506 sub esp, 0x0C
    c.eax = c.esp;  // 00489509 mov eax, esp
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0048950B movss [esp+0x18], xmm0
    c.ecx = R32(c.esp + 0x18u);  // 00489511 mov ecx, [esp+0x18]
    W32(c.eax, c.ecx);  // 00489515 mov [eax], ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00489517 movss [esp+0x1C], xmm0
    c.edx = R32(c.esp + 0x1Cu);  // 0048951D mov edx, [esp+0x1C]
    W32(c.eax + 0x4u, c.edx);  // 00489521 mov [eax+0x04], edx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00489524 movss [esp+0x20], xmm0
    c.ecx = R32(c.esp + 0x20u);  // 0048952A mov ecx, [esp+0x20]
    W32(c.eax + 0x8u, c.ecx);  // 0048952E mov [eax+0x08], ecx
    Push(c, c.ecx);  // 00489531 push ecx
    c.eax = c.esp;  // 00489532 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00489534 mov [esp+0x18], esp
    c.esp = c.esp - 0xCu;  // 00489538 sub esp, 0x0C
    W32(c.eax, 0x0u);  // 0048953B mov dword ptr [eax], 0x00
    c.edx = c.esp;  // 00489541 mov edx, esp
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00489543 movss [esp+0x28], xmm0
    c.eax = R32(c.esp + 0x28u);  // 00489549 mov eax, [esp+0x28]
    W32(c.edx, c.eax);  // 0048954D mov [edx], eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0048954F movss [esp+0x2C], xmm0
    c.ecx = R32(c.esp + 0x2Cu);  // 00489555 mov ecx, [esp+0x2C]
    W32(c.edx + 0x4u, c.ecx);  // 00489559 mov [edx+0x04], ecx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0048955C movss [esp+0x30], xmm0
    c.eax = R32(c.esp + 0x30u);  // 00489562 mov eax, [esp+0x30]
    Push(c, c.ecx);  // 00489566 push ecx
    W32(c.edx + 0x8u, c.eax);  // 00489567 mov [edx+0x08], eax
    c.edx = c.esp + 0x4Cu;  // 0048956A lea edx, [esp+0x4C]
    c.ecx = c.esp;  // 0048956E mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00489570 mov [esp+0x28], esp
    Push(c, c.edx);  // 00489574 push edx
    W32(c.esp + 0x44u, 0x0u);  // 00489575 mov dword ptr [esp+0x44], 0x00
    CallAt(c, 0x0011D5E0, 0x00489582);  // 0048957D call 0x0011D5E0
    c.esi = R32(c.esp + 0x48u);  // 00489582 mov esi, [esp+0x48]
    Push(c, c.esi);  // 00489586 push esi
    CallAt(c, 0x00485240, 0x0048958C);  // 00489587 call 0x00485240
    c.esp = c.esp + 0x28u;  // 0048958C add esp, 0x28
    c.ecx = c.esp + 0x28u;  // 0048958F lea ecx, [esp+0x28]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00489593 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004895A0);  // 0048959B call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 004895A0 mov ecx, [esp+0x14]
    c.eax = c.esi;  // 004895A4 mov eax, esi
    W32(c.fs_base, c.ecx);  // 004895A6 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004895AD pop esi
    c.esp = c.esp + 0x1Cu;  // 004895AE add esp, 0x1C
    return Ret(c);  // 004895B1 ret
}

// BroLvl_oran_RunWithOneEntryArray (00473900): a one-entry array made (DynArray_Resize) holding the argument, copied (PtrVector_Assign_PROLOGUE_45C270) and passed to Array_SetFlag1, then freed; in an SEH frame (the same code as BroLvl_oran_RunWithOneEntryArray, 0x00473870, of ORAN)
void BroLvl_oran_RunWithOneEntryArray(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00473900 push 0xFFFFFFFF
    Push(c, 0x33FF2Eu);  // 00473902 push 0x33FF2E
    c.eax = R32(c.fs_base);  // 00473907 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047390D push eax
    W32(c.fs_base, c.esp);  // 0047390E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00473915 sub esp, 0x0C
    Push(c, c.esi);  // 00473918 push esi
    c.esi = 0u;  // 00473919 xor esi, esi
    Push(c, c.edi);  // 0047391B push edi
    W32(c.esp + 0x8u, c.esi);  // 0047391C mov [esp+0x08], esi
    W32(c.esp + 0xCu, c.esi);  // 00473920 mov [esp+0x0C], esi
    W32(c.esp + 0x10u, c.esi);  // 00473924 mov [esp+0x10], esi
    Push(c, 0x4u);  // 00473928 push 0x04
    Push(c, 0x1u);  // 0047392A push 0x01
    c.ecx = c.esp + 0x10u;  // 0047392C lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.esi);  // 00473930 mov [esp+0x24], esi
    CallAt(c, 0x00015A90, 0x00473939);  // 00473934 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 00473939 mov eax, [esp+0x24]
    c.edi = R32(c.esp + 0x8u);  // 0047393D mov edi, [esp+0x08]
    c.esp = c.esp - 0xCu;  // 00473941 sub esp, 0x0C
    c.ecx = c.esp;  // 00473944 mov ecx, esp
    W32(c.edi, c.eax);  // 00473946 mov [edi], eax
    c.edx = c.esp + 0x14u;  // 00473948 lea edx, [esp+0x14]
    W32(c.esp + 0x30u, c.esp);  // 0047394C mov [esp+0x30], esp
    Push(c, c.edx);  // 00473950 push edx
    W32(c.ecx, c.esi);  // 00473951 mov [ecx], esi
    W32(c.ecx + 0x4u, c.esi);  // 00473953 mov [ecx+0x04], esi
    W32(c.ecx + 0x8u, c.esi);  // 00473956 mov [ecx+0x08], esi
    CallAt(c, 0x0045C270, 0x0047395E);  // 00473959 call 0x0045C270
    CallAt(c, 0x001354F0, 0x00473963);  // 0047395E call 0x001354F0
    Push(c, c.edi);  // 00473963 push edi
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 00473964 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x002F5E10, 0x00473971);  // 0047396C call 0x002F5E10
    c.ecx = R32(c.esp + 0x24u);  // 00473971 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x10u;  // 00473975 add esp, 0x10
    c.edi = Pop(c);  // 00473978 pop edi
    W32(c.fs_base, c.ecx);  // 00473979 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00473980 pop esi
    c.esp = c.esp + 0x18u;  // 00473981 add esp, 0x18
    return Ret(c);  // 00473984 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004960D0) { decomp::BroLvl_oran_RegisterFourKeys(ctx); }
DECOMP_FUNC(00496320) { decomp::BroLvl_oran_RegisterKey496320(ctx); }
DECOMP_FUNC(004B1EB0) { decomp::std_vector_InsertN4_ORAN(ctx); }
DECOMP_FUNC(004B2021) { decomp::std_vector_InsertN4_Catch_ORAN(ctx); }
DECOMP_FUNC(004B202D) { decomp::std_vector_InsertN4_ORAN_InPlace(ctx); }
DECOMP_FUNC(004B21A0) { decomp::std_vector_InsertN4_ORAN_4B21A0(ctx); }
DECOMP_FUNC(004B2311) { decomp::std_vector_InsertN4_Catch_ORAN_4B2311(ctx); }
DECOMP_FUNC(004B231D) { decomp::std_vector_InsertN4_ORAN_InPlace_4B231D(ctx); }
DECOMP_FUNC(004B2589) { decomp::std_vector_ConstructN4_Catch_ORAN(ctx); }
DECOMP_FUNC(004B2870) { decomp::HashMap_Insert_ORAN(ctx); }
DECOMP_FUNC(004AF780) { decomp::LevelScript_oran_ModuleEntry(ctx); }
DECOMP_FUNC(004B19E0) { decomp::HashMap_Find_ORAN(ctx); }
DECOMP_FUNC(004B1A1D) { decomp::HashMap_Find_ORAN_Loop(ctx); }
DECOMP_FUNC(004682F0) { decomp::LevelScript_oran_AnimHandles_oran_halftrack_passenger4(ctx); }
DECOMP_FUNC(00469920) { decomp::LevelScript_oran_AnimHandles_oran_halftrack_passenger4_469920(ctx); }
DECOMP_FUNC(00469D70) { decomp::LevelScript_oran_AnimHandles_oran_halftrack_passenger2(ctx); }
DECOMP_FUNC(0046A2E0) { decomp::BroLvl_oran_AnimCallByNames(ctx); }
DECOMP_FUNC(00485240) { decomp::BroLvl_oran_SpawnSpitfire_2(ctx); }
DECOMP_FUNC(004894E0) { decomp::BroLvl_oran_SpawnSpitfireCopy(ctx); }
DECOMP_FUNC(00473900) { decomp::BroLvl_oran_RunWithOneEntryArray(ctx); }
