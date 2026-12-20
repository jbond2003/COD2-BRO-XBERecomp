// script / PIANLUPO mission section, agent 1 round 79: pianlupo level script functions (one per code shape; the functions of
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

// BroLvl_piano_lupo_WaitLoop_6069C0 (006069C0): the texts script_origin, plane_explode_ground; calls Scr_Wait, ScriptString_FromText, ScriptString_Release; the script interface's 0x922B20, 0x9222F0, 0x9221DC, 0x9221A4, 0x922444, 0x922540; a loop; an SEH frame
void BroLvl_piano_lupo_WaitLoop_6069C0(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    Push(c, 0xFFFFFFFFu);  // 006069C0 push 0xFFFFFFFF
    Push(c, 0x353464u);  // 006069C2 push 0x353464
    c.eax = R32(c.fs_base);  // 006069C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006069CD push eax
    W32(c.fs_base, c.esp);  // 006069CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 006069D5 sub esp, 0x40
    Push(c, c.esi);  // 006069D8 push esi
    c.esi = R32(c.esp + 0x54u);  // 006069D9 mov esi, [esp+0x54]
    Push(c, c.edi);  // 006069DD push edi
    c.eax = c.esp + 0x24u;  // 006069DE lea eax, [esp+0x24]
    Push(c, c.esi);  // 006069E2 push esi
    Push(c, c.eax);  // 006069E3 push eax
    CallAt(c, R32(0x922B20u), 0x006069EA);  // 006069E4 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006069EA mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006069EC mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006069EF mov eax, [eax+0x08]
    W32(c.esp + 0x20u, c.ecx);  // 006069F2 mov [esp+0x20], ecx
    c.ecx = R32(0x921F04u);  // 006069F6 mov ecx, [0x00921F04]
    W32(c.esp + 0x24u, c.edx);  // 006069FC mov [esp+0x24], edx
    c.edx = R32(c.ecx + 0x7F8u);  // 00606A00 mov edx, [ecx+0x7F8]
    W32(c.esp + 0x28u, c.eax);  // 00606A06 mov [esp+0x28], eax
    Push(c, c.edx);  // 00606A0A push edx
    c.eax = c.esp + 0x3Cu;  // 00606A0B lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00606A0F push eax
    CallAt(c, R32(0x922B20u), 0x00606A16);  // 00606A10 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00606A16 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00606A18 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00606A1B mov eax, [eax+0x08]
    W32(c.esp + 0x24u, c.eax);  // 00606A1E mov [esp+0x24], eax
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 00606A22 movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EEACu);  // 00606A28 subss xmm0, [0x0083EEAC]
    c.esp = c.esp + 0x10u;  // 00606A30 add esp, 0x10
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x20u);
    W32(c.esp + 0xCu, c.ecx);  // 00606A38 mov [esp+0x0C], ecx
    W32(c.esp + 0x10u, c.edx);  // 00606A3C mov [esp+0x10], edx
    if (fa > fb) goto loc_00606AAF;  // 00606A40 jnbe 0x00606AAF
loc_00606A42:
    Push(c, 0x3DCCCCCDu);  // 00606A42 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00606A4C);  // 00606A47 call 0x0011E4F0
    c.ecx = c.esp + 0x28u;  // 00606A4C lea ecx, [esp+0x28]
    Push(c, c.esi);  // 00606A50 push esi
    Push(c, c.ecx);  // 00606A51 push ecx
    CallAt(c, R32(0x922B20u), 0x00606A58);  // 00606A52 call [0x00922B20]
    c.edx = R32(c.eax);  // 00606A58 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00606A5A mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 00606A5D mov [esp+0x24], edx
    c.edx = R32(c.eax + 0x8u);  // 00606A61 mov edx, [eax+0x08]
    c.eax = R32(0x921F04u);  // 00606A64 mov eax, [0x00921F04]
    W32(c.esp + 0x28u, c.ecx);  // 00606A69 mov [esp+0x28], ecx
    c.ecx = R32(c.eax + 0x7F8u);  // 00606A6D mov ecx, [eax+0x7F8]
    W32(c.esp + 0x2Cu, c.edx);  // 00606A73 mov [esp+0x2C], edx
    Push(c, c.ecx);  // 00606A77 push ecx
    c.edx = c.esp + 0x40u;  // 00606A78 lea edx, [esp+0x40]
    Push(c, c.edx);  // 00606A7C push edx
    CallAt(c, R32(0x922B20u), 0x00606A83);  // 00606A7D call [0x00922B20]
    c.ecx = R32(c.eax);  // 00606A83 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00606A85 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00606A88 mov eax, [eax+0x08]
    W32(c.esp + 0x28u, c.eax);  // 00606A8B mov [esp+0x28], eax
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00606A8F movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EEACu);  // 00606A95 subss xmm0, [0x0083EEAC]
    c.esp = c.esp + 0x14u;  // 00606A9D add esp, 0x14
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x20u);
    W32(c.esp + 0xCu, c.ecx);  // 00606AA5 mov [esp+0x0C], ecx
    W32(c.esp + 0x10u, c.edx);  // 00606AA9 mov [esp+0x10], edx
    if (!(fa > fb)) goto loc_00606A42;  // 00606AAD jbe 0x00606A42
loc_00606AAF:
    Push(c, c.ebx);  // 00606AAF push ebx
    Push(c, 0x83AB88u);  // 00606AB0 push 0x83AB88
    c.ecx = c.esp + 0x10u;  // 00606AB5 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00606ABE);  // 00606AB9 call 0x0011EB50
    c.ecx = c.esp + 0x34u;  // 00606ABE lea ecx, [esp+0x34]
    Push(c, c.esi);  // 00606AC2 push esi
    Push(c, c.ecx);  // 00606AC3 push ecx
    W32(c.esp + 0x5Cu, 0x0u);  // 00606AC4 mov dword ptr [esp+0x5C], 0x00
    CallAt(c, R32(0x922B20u), 0x00606AD2);  // 00606ACC call [0x00922B20]
    c.edx = R32(c.eax);  // 00606AD2 mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 00606AD4 mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 00606AD8 mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 00606ADB mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 00606ADF mov edx, [eax+0x08]
    Push(c, 0x0u);  // 00606AE2 push 0x00
    c.eax = c.esp + 0x28u;  // 00606AE4 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00606AE8 push eax
    c.ecx = c.esp + 0x1Cu;  // 00606AE9 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00606AED push ecx
    W32(c.esp + 0x38u, c.edx);  // 00606AEE mov [esp+0x38], edx
    CallAt(c, R32(0x9222F0u), 0x00606AF8);  // 00606AF2 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00606AF8 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00606AFB lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00606AFF mov edi, eax
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 00606B01 mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00606B0E);  // 00606B09 call 0x0011D640
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x60u)));  // 00606B0E mov bl, byte ptr [esp+0x60]
    if ((c.ebx & 0xFF) != 0) {  // 00606B14 jz 0x00606B52
        Push(c, 0x80E2C4u);  // 00606B16 push 0x80E2C4
        c.ecx = c.esp + 0x64u;  // 00606B1B lea ecx, [esp+0x64]
        CallAt(c, 0x0011EB50, 0x00606B24);  // 00606B1F call 0x0011EB50
        Push(c, 0x0u);  // 00606B24 push 0x00
        Push(c, 0x0u);  // 00606B26 push 0x00
        Push(c, 0x0u);  // 00606B28 push 0x00
        c.edx = c.esp + 0x6Cu;  // 00606B2A lea edx, [esp+0x6C]
        Push(c, c.edx);  // 00606B2E push edx
        Push(c, c.edi);  // 00606B2F push edi
        W32(c.esp + 0x68u, 0x1u);  // 00606B30 mov dword ptr [esp+0x68], 0x01
        CallAt(c, R32(0x9221DCu), 0x00606B3E);  // 00606B38 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 00606B3E add esp, 0x14
        c.ecx = c.esp + 0x60u;  // 00606B41 lea ecx, [esp+0x60]
        W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 00606B45 mov dword ptr [esp+0x54], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00606B52);  // 00606B4D call 0x0011D640
    }
    c.eax = R32(c.esp + 0x64u);  // 00606B52 mov eax, [esp+0x64]
    Push(c, 0xCA3285D2u);  // 00606B56 push 0xCA3285D2
    Push(c, c.eax);  // 00606B5B push eax
    CallAt(c, R32(0x9221A4u), 0x00606B62);  // 00606B5C call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00606B62 add esp, 0x08
    ua = (c.ebx & 0xFF);
    c.ebx = Pop(c);  // 00606B67 pop ebx
    if (ua != 0) {  // 00606B68 jz 0x00606BA7
        c.ecx = c.esp + 0x3Cu;  // 00606B6A lea ecx, [esp+0x3C]
        Push(c, c.edi);  // 00606B6E push edi
        Push(c, c.ecx);  // 00606B6F push ecx
        CallAt(c, R32(0x922B20u), 0x00606B76);  // 00606B70 call [0x00922B20]
        c.edx = R32(c.eax);  // 00606B76 mov edx, [eax]
        W32(c.esp + 0x14u, c.edx);  // 00606B78 mov [esp+0x14], edx
        c.ecx = R32(c.eax + 0x4u);  // 00606B7C mov ecx, [eax+0x04]
        W32(c.esp + 0x18u, c.ecx);  // 00606B7F mov [esp+0x18], ecx
        c.edx = R32(c.eax + 0x8u);  // 00606B83 mov edx, [eax+0x08]
        Push(c, 0x457A0000u);  // 00606B86 push 0x457A0000
        c.eax = c.esp + 0x18u;  // 00606B8B lea eax, [esp+0x18]
        Push(c, c.eax);  // 00606B8F push eax
        Push(c, 0x40000000u);  // 00606B90 push 0x40000000
        Push(c, 0x3F000000u);  // 00606B95 push 0x3F000000
        W32(c.esp + 0x2Cu, c.edx);  // 00606B9A mov [esp+0x2C], edx
        CallAt(c, R32(0x922444u), 0x00606BA4);  // 00606B9E call [0x00922444]
        c.esp = c.esp + 0x18u;  // 00606BA4 add esp, 0x18
    }
    Push(c, 0x3DCCCCCDu);  // 00606BA7 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00606BB1);  // 00606BAC call 0x0011E4F0
    Push(c, c.esi);  // 00606BB1 push esi
    CallAt(c, R32(0x922540u), 0x00606BB8);  // 00606BB2 call [0x00922540]
    Push(c, 0x3F000000u);  // 00606BB8 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00606BC2);  // 00606BBD call 0x0011E4F0
    Push(c, c.edi);  // 00606BC2 push edi
    CallAt(c, R32(0x922540u), 0x00606BC9);  // 00606BC3 call [0x00922540]
    c.ecx = R32(c.esp + 0x58u);  // 00606BC9 mov ecx, [esp+0x58]
    c.esp = c.esp + 0x10u;  // 00606BCD add esp, 0x10
    c.edi = Pop(c);  // 00606BD0 pop edi
    c.esi = Pop(c);  // 00606BD1 pop esi
    W32(c.fs_base, c.ecx);  // 00606BD2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x4Cu;  // 00606BD9 add esp, 0x4C
    return Ret(c);  // 00606BDC ret
}

// BroLvl_piano_lupo_WaitLoop_607330 (00607330): a piece of FUN_00607220 (+0x110); the texts m1_fire_world_flash; calls Scr_Wait, ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x922188, 0x922230, 0x92222C, 0x922BA0, 0x922B20, 0x9224C0, 0x9221DC; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_piano_lupo_WaitLoop_607330(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00607330 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00607336 push 0xFFFFFFFF
    Push(c, 0x35351Au);  // 00607338 push 0x35351A
    Push(c, c.eax);  // 0060733D push eax
    W32(c.fs_base, c.esp);  // 0060733E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x68u;  // 00607345 sub esp, 0x68
    Push(c, c.ebx);  // 00607348 push ebx
    Push(c, c.ebp);  // 00607349 push ebp
    Push(c, c.esi);  // 0060734A push esi
    c.esi = R32(c.esp + 0x84u);  // 0060734B mov esi, [esp+0x84]
    Push(c, c.edi);  // 00607352 push edi
    Push(c, 0x8BE19C23u);  // 00607353 push 0x8BE19C23
    Push(c, c.esi);  // 00607358 push esi
    CallAt(c, R32(0x922188u), 0x0060735F);  // 00607359 call [0x00922188]
    Push(c, 0x40000000u);  // 0060735F push 0x40000000
    CallAt(c, R32(0x922230u), 0x0060736A);  // 00607364 call [0x00922230]
    FstpF(c, c.esp + 0x8u);  // 0060736A fstp [esp+0x08]
    c.esp = c.esp + 0x8u;  // 0060736E add esp, 0x08
    CallAt(c, 0x0011E4F0, 0x00607376);  // 00607371 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00607376 add esp, 0x04
    c.esp = c.esp;  // 00607379 lea esp, [esp]
loc_00607380:
    Push(c, 0x7u);  // 00607380 push 0x07
    CallAt(c, R32(0x92222Cu), 0x00607388);  // 00607382 call [0x0092222C]
    c.ebp = c.eax;  // 00607388 mov ebp, eax
    Push(c, 0x1u);  // 0060738A push 0x01
    c.ebp = c.ebp + 0x2u;  // 0060738C add ebp, 0x02
    CallAt(c, R32(0x92222Cu), 0x00607395);  // 0060738F call [0x0092222C]
    c.ecx = R32(0x921F04u);  // 00607395 mov ecx, [0x00921F04]
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x858u)));  // 0060739B mov dl, byte ptr [ecx+0x858]
    c.esp = c.esp + 0x8u;  // 006073A1 add esp, 0x08
    c.eax = c.eax + 1u;  // 006073A4 inc eax
    ua = (c.edx & 0xFF);
    W32(c.esp + 0x10u, c.eax);  // 006073A7 mov [esp+0x10], eax
    if (ua == 0) goto loc_00607497;  // 006073AB jz 0x00607497
    c.ecx = 0u;  // 006073B1 xor ecx, ecx
    c.edi = 0u;  // 006073B3 xor edi, edi
    SetLow8(c.ecx, (int32_t(c.ebp) > 0) ? 1u : 0u);  // 006073B7 setnle cl
    if (c.ecx == 0) goto loc_00607497;  // 006073BC jz 0x00607497
    c.ebx = 0x54E3B2B6u;  // 006073C2 mov ebx, 0x54E3B2B6
loc_006073C7:
    c.edx = c.esp + 0x48u;  // 006073C7 lea edx, [esp+0x48]
    Push(c, c.esi);  // 006073CB push esi
    Push(c, c.edx);  // 006073CC push edx
    CallAt(c, R32(0x922BA0u), 0x006073D3);  // 006073CD call [0x00922BA0]
    c.ecx = R32(c.eax);  // 006073D3 mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 006073D5 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 006073D9 mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 006073DC mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 006073E0 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x5Cu;  // 006073E3 lea ecx, [esp+0x5C]
    Push(c, c.esi);  // 006073E7 push esi
    Push(c, c.ecx);  // 006073E8 push ecx
    W32(c.esp + 0x30u, c.eax);  // 006073E9 mov [esp+0x30], eax
    CallAt(c, R32(0x922B20u), 0x006073F3);  // 006073ED call [0x00922B20]
    c.edx = R32(c.eax);  // 006073F3 mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 006073F5 mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 006073F9 mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 006073FC mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 00607400 mov edx, [eax+0x08]
    c.eax = R32(0x8CA10Cu);  // 00607403 mov eax, [0x008CA10C]
    Push(c, c.eax);  // 00607408 push eax
    c.ecx = c.esp + 0x2Cu;  // 00607409 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0060740D push ecx
    W32(c.esp + 0x44u, c.edx);  // 0060740E mov [esp+0x44], edx
    c.edx = c.esp + 0x3Cu;  // 00607412 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 00607416 push edx
    Push(c, 0x54E3B2B6u);  // 00607417 push 0x54E3B2B6
    Push(c, c.esi);  // 0060741C push esi
    CallAt(c, R32(0x9224C0u), 0x00607423);  // 0060741D call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 00607423 add esp, 0x24
    Push(c, 0x80E364u);  // 00607426 push 0x80E364
    c.ecx = c.esp + 0x8Cu;  // 0060742B lea ecx, [esp+0x8C]
    CallAt(c, 0x0011EB50, 0x00607437);  // 00607432 call 0x0011EB50
    Push(c, 0x0u);  // 00607437 push 0x00
    Push(c, 0x0u);  // 00607439 push 0x00
    Push(c, 0x0u);  // 0060743B push 0x00
    c.eax = c.esp + 0x94u;  // 0060743D lea eax, [esp+0x94]
    Push(c, c.eax);  // 00607444 push eax
    Push(c, c.esi);  // 00607445 push esi
    W32(c.esp + 0x94u, 0x0u);  // 00607446 mov dword ptr [esp+0x94], 0x00
    CallAt(c, R32(0x9221DCu), 0x00607457);  // 00607451 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00607457 add esp, 0x14
    c.ecx = c.esp + 0x88u;  // 0060745A lea ecx, [esp+0x88]
    W32(c.esp + 0x80u, 0xFFFFFFFFu);  // 00607461 mov dword ptr [esp+0x80], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00607471);  // 0060746C call 0x0011D640
    Push(c, c.ebx);  // 00607471 push ebx
    Push(c, c.ecx);  // 00607472 push ecx
    c.eax = c.esp;  // 00607473 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00607475 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00607479 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00607480);  // 0060747B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00607480 add esp, 0x08
    c.edi = c.edi + 1u;  // 00607483 inc edi
    c.eax = 0u;  // 00607484 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ebp)) ? 1u : 0u);  // 00607488 setl al
    if (c.eax != 0) goto loc_006073C7;  // 0060748D jnz 0x006073C7
    c.eax = R32(c.esp + 0x10u);  // 00607493 mov eax, [esp+0x10]
loc_00607497:
    c.ecx = 0u;  // 00607497 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 0060749B setnle cl
    if (c.ecx == 0) goto loc_00607380;  // 006074A0 jz 0x00607380
    c.ebx = 0x54E3B2B6u;  // 006074A6 mov ebx, 0x54E3B2B6
    c.edi = c.eax;  // 006074AB mov edi, eax
    c.ecx = c.ecx;  // 006074AD lea ecx, [ecx]
loc_006074B0:
    c.ecx = c.esp + 0x60u;  // 006074B0 lea ecx, [esp+0x60]
    Push(c, c.esi);  // 006074B4 push esi
    Push(c, c.ecx);  // 006074B5 push ecx
    CallAt(c, R32(0x922BA0u), 0x006074BC);  // 006074B6 call [0x00922BA0]
    c.edx = R32(c.eax);  // 006074BC mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 006074BE mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 006074C2 mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 006074C5 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 006074C9 mov edx, [eax+0x08]
    c.eax = c.esp + 0x74u;  // 006074CC lea eax, [esp+0x74]
    Push(c, c.esi);  // 006074D0 push esi
    Push(c, c.eax);  // 006074D1 push eax
    W32(c.esp + 0x48u, c.edx);  // 006074D2 mov [esp+0x48], edx
    CallAt(c, R32(0x922B20u), 0x006074DC);  // 006074D6 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006074DC mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 006074DE mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 006074E2 mov edx, [eax+0x04]
    c.ecx = R32(0x8CA088u);  // 006074E5 mov ecx, [0x008CA088]
    W32(c.esp + 0x50u, c.edx);  // 006074EB mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x8u);  // 006074EF mov eax, [eax+0x08]
    Push(c, c.ecx);  // 006074F2 push ecx
    c.edx = c.esp + 0x44u;  // 006074F3 lea edx, [esp+0x44]
    Push(c, c.edx);  // 006074F7 push edx
    W32(c.esp + 0x5Cu, c.eax);  // 006074F8 mov [esp+0x5C], eax
    c.eax = c.esp + 0x54u;  // 006074FC lea eax, [esp+0x54]
    Push(c, c.eax);  // 00607500 push eax
    Push(c, 0x54E3B2B6u);  // 00607501 push 0x54E3B2B6
    Push(c, c.esi);  // 00607506 push esi
    CallAt(c, R32(0x9224C0u), 0x0060750D);  // 00607507 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0060750D add esp, 0x24
    Push(c, c.ebx);  // 00607510 push ebx
    Push(c, c.ecx);  // 00607511 push ecx
    c.eax = c.esp;  // 00607512 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00607514 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00607518 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0060751F);  // 0060751A call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0060751F add esp, 0x08
    c.edi = c.edi - 1u;  // 00607522 dec edi
    if (c.edi != 0) goto loc_006074B0;  // 00607523 jnz 0x006074B0
    goto loc_00607380;  // 00607525 jmp 0x00607380
}

// BroLvl_piano_lupo_RadioBinocularsNotetracks_WaitNotify_60DA30 (0060DA30): the texts attach radio, TAG_WEAPON_LEFT, p_mil_handset2, detach radio, attach binoculars, w_spotter_world; calls ScrWait_NotifyName, ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x9224D0, 0x9224D8; an SEH frame
void BroLvl_piano_lupo_RadioBinocularsNotetracks_WaitNotify_60DA30(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0060DA30 push 0xFFFFFFFF
    Push(c, 0x353BE4u);  // 0060DA32 push 0x353BE4
    c.eax = R32(c.fs_base);  // 0060DA37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060DA3D push eax
    W32(c.fs_base, c.esp);  // 0060DA3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0060DA45 sub esp, 0x10
    Push(c, c.ebx);  // 0060DA48 push ebx
    Push(c, c.esi);  // 0060DA49 push esi
    Push(c, 0x80EB08u);  // 0060DA4A push 0x80EB08
    Push(c, c.ecx);  // 0060DA4F push ecx
    c.ecx = R32(0x921F04u);  // 0060DA50 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x880u);  // 0060DA56 mov edx, [ecx+0x880]
    c.eax = c.esp;  // 0060DA5C mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0060DA5E mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0060DA62 mov [eax], edx
    CallAt(c, 0x0011E750, 0x0060DA69);  // 0060DA64 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0060DA69 add esp, 0x08
    Push(c, 0x7F644Cu);  // 0060DA6C push 0x7F644C
    c.ecx = c.esp + 0x10u;  // 0060DA71 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0060DA7A);  // 0060DA75 call 0x0011EB50
    Push(c, 0x80EAF8u);  // 0060DA7A push 0x80EAF8
    c.ecx = c.esp + 0xCu;  // 0060DA7F lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, 0x0u);  // 0060DA83 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011EB50, 0x0060DA90);  // 0060DA8B call 0x0011EB50
    c.eax = R32(0x921F04u);  // 0060DA90 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x880u);  // 0060DA95 mov eax, [eax+0x880]
    Push(c, 0x0u);  // 0060DA9B push 0x00
    c.ecx = c.esp + 0x10u;  // 0060DA9D lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0060DAA1 push ecx
    c.edx = c.esp + 0x10u;  // 0060DAA2 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0060DAA6 push edx
    Push(c, c.eax);  // 0060DAA7 push eax
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 0060DAA8 mov byte ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9224D0u), 0x0060DAB3);  // 0060DAAD call [0x009224D0]
    c.esp = c.esp + 0x10u;  // 0060DAB3 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0060DAB6 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 0060DABA mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x0060DAC4);  // 0060DABF call 0x0011D640
    c.esi = c.esi | 0xFFFFFFFFu;  // 0060DAC4 or esi, 0xFFFFFFFF
    c.ecx = c.esp + 0xCu;  // 0060DAC7 lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.esi);  // 0060DACB mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x0060DAD4);  // 0060DACF call 0x0011D640
    Push(c, 0x80EAE8u);  // 0060DAD4 push 0x80EAE8
    Push(c, c.ecx);  // 0060DAD9 push ecx
    c.ecx = R32(0x921F04u);  // 0060DADA mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x880u);  // 0060DAE0 mov edx, [ecx+0x880]
    c.eax = c.esp;  // 0060DAE6 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0060DAE8 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0060DAEC mov [eax], edx
    CallAt(c, 0x0011E750, 0x0060DAF3);  // 0060DAEE call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0060DAF3 add esp, 0x08
    Push(c, 0x7F644Cu);  // 0060DAF6 push 0x7F644C
    c.ecx = c.esp + 0xCu;  // 0060DAFB lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0060DB04);  // 0060DAFF call 0x0011EB50
    c.ebx = 0x2u;  // 0060DB04 mov ebx, 0x02
    Push(c, 0x80EAF8u);  // 0060DB09 push 0x80EAF8
    c.ecx = c.esp + 0x10u;  // 0060DB0E lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.ebx);  // 0060DB12 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x0060DB1B);  // 0060DB16 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 0060DB1B mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x880u);  // 0060DB20 mov eax, [eax+0x880]
    c.ecx = c.esp + 0x8u;  // 0060DB26 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0060DB2A push ecx
    c.edx = c.esp + 0x10u;  // 0060DB2B lea edx, [esp+0x10]
    Push(c, c.edx);  // 0060DB2F push edx
    Push(c, c.eax);  // 0060DB30 push eax
    W8(c.esp + 0x2Cu, uint8_t(0x3u));  // 0060DB31 mov byte ptr [esp+0x2C], 0x03
    CallAt(c, R32(0x9224D8u), 0x0060DB3C);  // 0060DB36 call [0x009224D8]
    c.esp = c.esp + 0xCu;  // 0060DB3C add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0060DB3F lea ecx, [esp+0x0C]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 0060DB43 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x0060DB4C);  // 0060DB47 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0060DB4C lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, c.esi);  // 0060DB50 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x0060DB59);  // 0060DB54 call 0x0011D640
    Push(c, 0x80EAD4u);  // 0060DB59 push 0x80EAD4
    Push(c, c.ecx);  // 0060DB5E push ecx
    c.ecx = R32(0x921F04u);  // 0060DB5F mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x880u);  // 0060DB65 mov edx, [ecx+0x880]
    c.eax = c.esp;  // 0060DB6B mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0060DB6D mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0060DB71 mov [eax], edx
    CallAt(c, 0x0011E750, 0x0060DB78);  // 0060DB73 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0060DB78 add esp, 0x08
    Push(c, 0x7F644Cu);  // 0060DB7B push 0x7F644C
    c.ecx = c.esp + 0xCu;  // 0060DB80 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0060DB89);  // 0060DB84 call 0x0011EB50
    c.ebx = 0x4u;  // 0060DB89 mov ebx, 0x04
    Push(c, 0x80EAC4u);  // 0060DB8E push 0x80EAC4
    c.ecx = c.esp + 0x10u;  // 0060DB93 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.ebx);  // 0060DB97 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x0060DBA0);  // 0060DB9B call 0x0011EB50
    c.eax = R32(0x921F04u);  // 0060DBA0 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x880u);  // 0060DBA5 mov eax, [eax+0x880]
    Push(c, 0x0u);  // 0060DBAB push 0x00
    c.ecx = c.esp + 0xCu;  // 0060DBAD lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0060DBB1 push ecx
    c.edx = c.esp + 0x14u;  // 0060DBB2 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0060DBB6 push edx
    Push(c, c.eax);  // 0060DBB7 push eax
    W8(c.esp + 0x30u, uint8_t(0x5u));  // 0060DBB8 mov byte ptr [esp+0x30], 0x05
    CallAt(c, R32(0x9224D0u), 0x0060DBC3);  // 0060DBBD call [0x009224D0]
    c.esp = c.esp + 0x10u;  // 0060DBC3 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0060DBC6 lea ecx, [esp+0x0C]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 0060DBCA mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x0060DBD3);  // 0060DBCE call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0060DBD3 lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, c.esi);  // 0060DBD7 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x0060DBE0);  // 0060DBDB call 0x0011D640
    c.eax = R32(0x921F04u);  // 0060DBE0 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0060DBE7 jz 0x0060DBEE
        c.ecx = c.eax + 0x4u;  // 0060DBE9 lea ecx, [eax+0x04]
        goto loc_0060DBF0;  // 0060DBEC jmp 0x0060DBF0
    }
    c.ecx = 0u;  // 0060DBEE xor ecx, ecx
loc_0060DBF0:
    c.eax = 0xCA17A090u;  // 0060DBF0 mov eax, 0xCA17A090
    Push(c, c.eax);  // 0060DBF5 push eax
    Push(c, c.ecx);  // 0060DBF6 push ecx
    c.ecx = R32(c.ecx);  // 0060DBF7 mov ecx, [ecx]
    c.eax = c.esp;  // 0060DBF9 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0060DBFB mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0060DBFF mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0060DC06);  // 0060DC01 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0060DC06 add esp, 0x08
    Push(c, 0x7F644Cu);  // 0060DC09 push 0x7F644C
    c.ecx = c.esp + 0x18u;  // 0060DC0E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0060DC17);  // 0060DC12 call 0x0011EB50
    c.ebx = 0x6u;  // 0060DC17 mov ebx, 0x06
    Push(c, 0x80EAC4u);  // 0060DC1C push 0x80EAC4
    c.ecx = c.esp + 0x14u;  // 0060DC21 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.ebx);  // 0060DC25 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x0060DC2E);  // 0060DC29 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0060DC2E mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 0060DC34 mov eax, [edx+0x880]
    c.ecx = c.esp + 0x14u;  // 0060DC3A lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0060DC3E push ecx
    c.edx = c.esp + 0x14u;  // 0060DC3F lea edx, [esp+0x14]
    Push(c, c.edx);  // 0060DC43 push edx
    Push(c, c.eax);  // 0060DC44 push eax
    W8(c.esp + 0x2Cu, uint8_t(0x7u));  // 0060DC45 mov byte ptr [esp+0x2C], 0x07
    CallAt(c, R32(0x9224D8u), 0x0060DC50);  // 0060DC4A call [0x009224D8]
    c.esp = c.esp + 0xCu;  // 0060DC50 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0060DC53 lea ecx, [esp+0x10]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 0060DC57 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x0060DC60);  // 0060DC5B call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0060DC60 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.esi);  // 0060DC64 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x0060DC6D);  // 0060DC68 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 0060DC6D mov ecx, [esp+0x18]
    c.esi = Pop(c);  // 0060DC71 pop esi
    W32(c.fs_base, c.ecx);  // 0060DC72 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0060DC79 pop ebx
    c.esp = c.esp + 0x1Cu;  // 0060DC7A add esp, 0x1C
    return Ret(c);  // 0060DC7D ret
}

// BroLvl_piano_lupo_Event8BunkerGoals_WaitLoop_616130 (00616130): the texts targetname, ev8_bunker_goal1, ev8_naval_goal11; calls ScriptString_FromText, ScriptString_Release, Scr_Wait; the script interface's 0x9221CC, 0x922928, 0x92216C, 0x922688; a loop; an SEH frame
void BroLvl_piano_lupo_Event8BunkerGoals_WaitLoop_616130(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00616130 push 0xFFFFFFFF
    Push(c, 0x35440Cu);  // 00616132 push 0x35440C
    c.eax = R32(c.fs_base);  // 00616137 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0061613D push eax
    W32(c.fs_base, c.esp);  // 0061613E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00616145 sub esp, 0x10
    Push(c, c.esi);  // 00616148 push esi
    Push(c, c.edi);  // 00616149 push edi
    Push(c, 0x82DDA8u);  // 0061614A push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0061614F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00616158);  // 00616153 call 0x0011EB50
    c.edi = 0u;  // 00616158 xor edi, edi
    Push(c, 0x80F618u);  // 0061615A push 0x80F618
    c.ecx = c.esp + 0xCu;  // 0061615F lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.edi);  // 00616163 mov [esp+0x24], edi
    CallAt(c, 0x0011EB50, 0x0061616C);  // 00616167 call 0x0011EB50
    Push(c, c.edi);  // 0061616C push edi
    Push(c, c.edi);  // 0061616D push edi
    c.eax = c.esp + 0x14u;  // 0061616E lea eax, [esp+0x14]
    Push(c, c.eax);  // 00616172 push eax
    c.ecx = c.esp + 0x14u;  // 00616173 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00616177 push ecx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 00616178 mov byte ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221CCu), 0x00616183);  // 0061617D call [0x009221CC]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00616183 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 00616186 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x10u, c.eax);  // 0061618B mov [esp+0x10], eax
    if (ua == ub) {  // 0061618F jnz 0x00616195
        W32(c.esp + 0x10u, c.edi);  // 00616191 mov [esp+0x10], edi
    }
    c.ecx = c.esp + 0x8u;  // 00616195 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 00616199 mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x006161A3);  // 0061619E call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 006161A3 lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.esi);  // 006161A7 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x006161B0);  // 006161AB call 0x0011D640
    Push(c, 0x82DDA8u);  // 006161B0 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 006161B5 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006161BE);  // 006161B9 call 0x0011EB50
    Push(c, 0x80E0ECu);  // 006161BE push 0x80E0EC
    c.ecx = c.esp + 0x10u;  // 006161C3 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, 0x2u);  // 006161C7 mov dword ptr [esp+0x24], 0x02
    CallAt(c, 0x0011EB50, 0x006161D4);  // 006161CF call 0x0011EB50
    Push(c, c.edi);  // 006161D4 push edi
    Push(c, c.edi);  // 006161D5 push edi
    c.edx = c.esp + 0x10u;  // 006161D6 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006161DA push edx
    c.eax = c.esp + 0x18u;  // 006161DB lea eax, [esp+0x18]
    Push(c, c.eax);  // 006161DF push eax
    W8(c.esp + 0x30u, uint8_t(0x3u));  // 006161E0 mov byte ptr [esp+0x30], 0x03
    CallAt(c, R32(0x9221CCu), 0x006161EB);  // 006161E5 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006161EB add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x14u, c.eax);  // 006161F0 mov [esp+0x14], eax
    if (ua == ub) {  // 006161F4 jnz 0x006161FA
        W32(c.esp + 0x14u, c.edi);  // 006161F6 mov [esp+0x14], edi
    }
    c.ecx = c.esp + 0xCu;  // 006161FA lea ecx, [esp+0x0C]
    W8(c.esp + 0x20u, uint8_t(0x2u));  // 006161FE mov byte ptr [esp+0x20], 0x02
    CallAt(c, 0x0011D640, 0x00616208);  // 00616203 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 00616208 lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, c.esi);  // 0061620C mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x00616215);  // 00616210 call 0x0011D640
    c.ecx = R32(0x921F04u);  // 00616215 mov ecx, [0x00921F04]
    c.esi = R32(c.ecx + 0x880u);  // 0061621B mov esi, [ecx+0x880]
    Push(c, 0x14u);  // 00616221 push 0x14
    CallAt(c, R32(0x922928u), 0x00616229);  // 00616223 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00616229 add esp, 0x04
    ua = c.eax;
    c.edi = 0x8u;  // 0061622E mov edi, 0x08
    if (ua != 0) {  // 00616233 jz 0x00616251
        W32(c.eax, 0x7F4B90u);  // 00616235 mov dword ptr [eax], 0x7F4B90
        W32(c.eax + 0x4u, 0x60C130u);  // 0061623B mov dword ptr [eax+0x04], 0x60C130
        W32(c.eax + 0x8u, c.esi);  // 00616242 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xC6F5E978u);  // 00616245 mov dword ptr [eax+0x0C], 0xC6F5E978
        W32(c.eax + 0x10u, c.edi);  // 0061624C mov [eax+0x10], edi
        goto loc_00616253;  // 0061624F jmp 0x00616253
    }
    c.eax = 0u;  // 00616251 xor eax, eax
loc_00616253:
    Push(c, 0x0u);  // 00616253 push 0x00
    Push(c, c.eax);  // 00616255 push eax
    Push(c, c.esi);  // 00616256 push esi
    Push(c, 0x0u);  // 00616257 push 0x00
    Push(c, 0x0u);  // 00616259 push 0x00
    Push(c, 0x0u);  // 0061625B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00616263);  // 0061625D call [0x0092216C]
    c.edx = R32(0x921F04u);  // 00616263 mov edx, [0x00921F04]
    c.esi = R32(c.edx + 0x95Cu);  // 00616269 mov esi, [edx+0x95C]
    Push(c, 0x14u);  // 0061626F push 0x14
    CallAt(c, R32(0x922928u), 0x00616277);  // 00616271 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00616277 add esp, 0x1C
    if (c.eax != 0) {  // 0061627C jz 0x0061629A
        W32(c.eax, 0x7F4B90u);  // 0061627E mov dword ptr [eax], 0x7F4B90
        W32(c.eax + 0x4u, 0x60C130u);  // 00616284 mov dword ptr [eax+0x04], 0x60C130
        W32(c.eax + 0x8u, c.esi);  // 0061628B mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xC6F5E978u);  // 0061628E mov dword ptr [eax+0x0C], 0xC6F5E978
        W32(c.eax + 0x10u, c.edi);  // 00616295 mov [eax+0x10], edi
        goto loc_0061629C;  // 00616298 jmp 0x0061629C
    }
    c.eax = 0u;  // 0061629A xor eax, eax
loc_0061629C:
    Push(c, 0x0u);  // 0061629C push 0x00
    Push(c, c.eax);  // 0061629E push eax
    Push(c, c.esi);  // 0061629F push esi
    Push(c, 0x0u);  // 006162A0 push 0x00
    Push(c, 0x0u);  // 006162A2 push 0x00
    Push(c, 0x0u);  // 006162A4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006162AC);  // 006162A6 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 006162AC mov eax, [0x00921F04]
    W32(c.eax + 0x93Cu, 0x2u);  // 006162B1 mov dword ptr [eax+0x93C], 0x02
    c.edx = R32(0x921F04u);  // 006162BB mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 006162C1 mov eax, [edx+0x880]
    c.ecx = c.esp + 0x28u;  // 006162C7 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006162CB push ecx
    Push(c, c.eax);  // 006162CC push eax
    CallAt(c, R32(0x922688u), 0x006162D3);  // 006162CD call [0x00922688]
    c.ecx = R32(0x921F04u);  // 006162D3 mov ecx, [0x00921F04]
    c.esi = R32(c.ecx + 0x8B8u);  // 006162D9 mov esi, [ecx+0x8B8]
    Push(c, 0xCu);  // 006162DF push 0x0C
    CallAt(c, R32(0x922928u), 0x006162E7);  // 006162E1 call [0x00922928]
    c.esp = c.esp + 0x24u;  // 006162E7 add esp, 0x24
    ua = c.eax;
    c.edi = 0x60C8A0u;  // 006162EC mov edi, 0x60C8A0
    if (ua != 0) {  // 006162F1 jz 0x00616301
        W32(c.eax, 0x7F5BA0u);  // 006162F3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 006162F9 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 006162FC mov [eax+0x08], esi
        goto loc_00616303;  // 006162FF jmp 0x00616303
    }
    c.eax = 0u;  // 00616301 xor eax, eax
loc_00616303:
    Push(c, 0x0u);  // 00616303 push 0x00
    Push(c, c.eax);  // 00616305 push eax
    Push(c, c.esi);  // 00616306 push esi
    Push(c, 0x0u);  // 00616307 push 0x00
    Push(c, 0x0u);  // 00616309 push 0x00
    Push(c, 0x0u);  // 0061630B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00616313);  // 0061630D call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00616313 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x95Cu);  // 00616318 mov ecx, [eax+0x95C]
    c.edx = c.esp + 0x2Cu;  // 0061631E lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00616322 push edx
    Push(c, c.ecx);  // 00616323 push ecx
    CallAt(c, R32(0x922688u), 0x0061632A);  // 00616324 call [0x00922688]
    c.edx = R32(0x921F04u);  // 0061632A mov edx, [0x00921F04]
    c.esi = R32(c.edx + 0x880u);  // 00616330 mov esi, [edx+0x880]
    Push(c, 0xCu);  // 00616336 push 0x0C
    CallAt(c, R32(0x922928u), 0x0061633E);  // 00616338 call [0x00922928]
    c.esp = c.esp + 0x24u;  // 0061633E add esp, 0x24
    if (c.eax != 0) {  // 00616343 jz 0x00616353
        W32(c.eax, 0x7F5BA0u);  // 00616345 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 0061634B mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0061634E mov [eax+0x08], esi
        goto loc_00616355;  // 00616351 jmp 0x00616355
    }
    c.eax = 0u;  // 00616353 xor eax, eax
loc_00616355:
    Push(c, 0x0u);  // 00616355 push 0x00
    Push(c, c.eax);  // 00616357 push eax
    Push(c, c.esi);  // 00616358 push esi
    Push(c, 0x0u);  // 00616359 push 0x00
    Push(c, 0x0u);  // 0061635B push 0x00
    Push(c, 0x0u);  // 0061635D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00616365);  // 0061635F call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00616365 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x93Cu);  // 0061636A mov ecx, [eax+0x93C]
    c.esp = c.esp + 0x18u;  // 00616370 add esp, 0x18
    if (int32_t(c.ecx) <= 0) goto loc_0061639D;  // 00616375 jle 0x0061639D
    goto loc_00616380;  // 00616377 jmp 0x00616380
loc_00616380:
    Push(c, 0x3DCCCCCDu);  // 00616380 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0061638A);  // 00616385 call 0x0011E4F0
    c.ecx = R32(0x921F04u);  // 0061638A mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x93Cu);  // 00616390 mov eax, [ecx+0x93C]
    c.esp = c.esp + 0x4u;  // 00616396 add esp, 0x04
    if (int32_t(c.eax) > 0) goto loc_00616380;  // 0061639B jnle 0x00616380
loc_0061639D:
    c.ecx = R32(c.esp + 0x18u);  // 0061639D mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 006163A1 pop edi
    W32(c.fs_base, c.ecx);  // 006163A2 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006163A9 pop esi
    c.esp = c.esp + 0x1Cu;  // 006163AA add esp, 0x1C
    return Ret(c);  // 006163AD ret
}

// BroLvl_piano_lupo__ev5_hawkins_armor_WaitTillLoop_619210 (00619210): a piece of Bro_piano_lupo__ev5_hawkins_armor (+0x150); the texts Howitzer_m2a1; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x922188, 0x9225F0, 0x922928, 0x92216C, 0x922BA0, 0x922B20, 0x9224C0, 0x9221A4, 0x9224C8; a loop; an SEH frame
void BroLvl_piano_lupo__ev5_hawkins_armor_WaitTillLoop_619210(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00619210 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00619216 push 0xFFFFFFFF
    Push(c, 0x354776u);  // 00619218 push 0x354776
    Push(c, c.eax);  // 0061921D push eax
    c.eax = R32(0x921F04u);  // 0061921E mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 00619223 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 0061922A sub esp, 0x34
    ua = c.eax;
    Push(c, c.esi);  // 0061922F push esi
    Push(c, c.edi);  // 00619230 push edi
    if (ua != 0) {  // 00619231 jz 0x00619238
        c.eax = c.eax + 0x4u;  // 00619233 add eax, 0x04
        goto loc_0061923A;  // 00619236 jmp 0x0061923A
    }
    c.eax = 0u;  // 00619238 xor eax, eax
loc_0061923A:
    c.eax = R32(c.eax);  // 0061923A mov eax, [eax]
    Push(c, 0xB2C71186u);  // 0061923C push 0xB2C71186
    Push(c, c.eax);  // 00619241 push eax
    CallAt(c, R32(0x922188u), 0x00619248);  // 00619242 call [0x00922188]
    c.esi = R32(c.esp + 0x54u);  // 00619248 mov esi, [esp+0x54]
    Push(c, c.esi);  // 0061924C push esi
    CallAt(c, 0x0011DB20, 0x00619252);  // 0061924D call 0x0011DB20
    c.edi = c.eax;  // 00619252 mov edi, eax
    c.esp = c.esp + 0xCu;  // 00619254 add esp, 0x0C
    if (c.edi == 0) {  // 00619259 jnz 0x00619260
        c.edi = 0x922E94u;  // 0061925B mov edi, 0x922E94
    }
    Push(c, 0xB086F30u);  // 00619260 push 0xB086F30
    c.ecx = c.edi;  // 00619265 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0061926C);  // 00619267 call 0x0011DB70
    if (c.eax == 0) {  // 0061926E jnz 0x0061928A
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00619270 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x4Cu, uint8_t((c.eax & 0xFF)));  // 00619275 mov byte ptr [esp+0x4C], al
        c.ecx = R32(c.esp + 0x4Cu);  // 00619279 mov ecx, [esp+0x4C]
        Push(c, c.ecx);  // 0061927D push ecx
        Push(c, 0xB086F30u);  // 0061927E push 0xB086F30
        c.ecx = c.edi;  // 00619283 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0061928A);  // 00619285 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x1u));  // 0061928A mov byte ptr [eax], 0x01
    c.edi = R32(0x8CA19Cu);  // 0061928D mov edi, [0x008CA19C]
    Push(c, 0x7FFAF8u);  // 00619293 push 0x7FFAF8
    c.ecx = c.esp + 0x50u;  // 00619298 lea ecx, [esp+0x50]
    CallAt(c, 0x0011EB50, 0x006192A1);  // 0061929C call 0x0011EB50
    c.edx = c.esp + 0x4Cu;  // 006192A1 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 006192A5 push edx
    Push(c, c.esi);  // 006192A6 push esi
    W32(c.esp + 0x4Cu, 0x0u);  // 006192A7 mov dword ptr [esp+0x4C], 0x00
    CallAt(c, R32(0x9225F0u), 0x006192B5);  // 006192AF call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006192B5 add esp, 0x08
    c.ecx = c.esp + 0x4Cu;  // 006192B8 lea ecx, [esp+0x4C]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 006192BC mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006192C9);  // 006192C4 call 0x0011D640
    Push(c, 0xCu);  // 006192C9 push 0x0C
    CallAt(c, R32(0x922928u), 0x006192D1);  // 006192CB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006192D1 add esp, 0x04
    if (c.eax != 0) {  // 006192D6 jz 0x006192EA
        W32(c.eax, 0x7F5BA0u);  // 006192D8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6079C0u);  // 006192DE mov dword ptr [eax+0x04], 0x6079C0
        W32(c.eax + 0x8u, c.esi);  // 006192E5 mov [eax+0x08], esi
        goto loc_006192EC;  // 006192E8 jmp 0x006192EC
    }
    c.eax = 0u;  // 006192EA xor eax, eax
loc_006192EC:
    Push(c, 0x0u);  // 006192EC push 0x00
    Push(c, c.eax);  // 006192EE push eax
    Push(c, c.esi);  // 006192EF push esi
    Push(c, 0x0u);  // 006192F0 push 0x00
    Push(c, 0x0u);  // 006192F2 push 0x00
    Push(c, 0x0u);  // 006192F4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006192FC);  // 006192F6 call [0x0092216C]
    c.eax = c.esp + 0x3Cu;  // 006192FC lea eax, [esp+0x3C]
    Push(c, c.esi);  // 00619300 push esi
    Push(c, c.eax);  // 00619301 push eax
    CallAt(c, R32(0x922BA0u), 0x00619308);  // 00619302 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00619308 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 0061930A mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0061930E mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 00619311 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 00619315 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x50u;  // 00619318 lea ecx, [esp+0x50]
    Push(c, c.esi);  // 0061931C push esi
    Push(c, c.ecx);  // 0061931D push ecx
    W32(c.esp + 0x3Cu, c.eax);  // 0061931E mov [esp+0x3C], eax
    CallAt(c, R32(0x922B20u), 0x00619328);  // 00619322 call [0x00922B20]
    c.edx = R32(c.eax);  // 00619328 mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 0061932A mov [esp+0x40], edx
    c.ecx = R32(c.eax + 0x4u);  // 0061932E mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 00619331 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x8u);  // 00619335 mov edx, [eax+0x08]
    Push(c, c.edi);  // 00619338 push edi
    c.eax = c.esp + 0x38u;  // 00619339 lea eax, [esp+0x38]
    Push(c, c.eax);  // 0061933D push eax
    c.ecx = c.esp + 0x48u;  // 0061933E lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 00619342 push ecx
    Push(c, 0x54E3B2B6u);  // 00619343 push 0x54E3B2B6
    Push(c, c.esi);  // 00619348 push esi
    W32(c.esp + 0x5Cu, c.edx);  // 00619349 mov [esp+0x5C], edx
    CallAt(c, R32(0x9224C0u), 0x00619353);  // 0061934D call [0x009224C0]
    c.esp = c.esp + 0x3Cu;  // 00619353 add esp, 0x3C
loc_00619356:
    Push(c, c.esi);  // 00619356 push esi
    CallAt(c, 0x0011DB20, 0x0061935C);  // 00619357 call 0x0011DB20
    c.edi = c.eax;  // 0061935C mov edi, eax
    c.esp = c.esp + 0x4u;  // 0061935E add esp, 0x04
    if (c.edi == 0) {  // 00619363 jnz 0x0061936A
        c.edi = 0x922E94u;  // 00619365 mov edi, 0x922E94
    }
    Push(c, 0xB086F30u);  // 0061936A push 0xB086F30
    c.ecx = c.edi;  // 0061936F mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00619376);  // 00619371 call 0x0011DB70
    if (c.eax == 0) {  // 00619378 jnz 0x00619395
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0061937A mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4Cu, uint8_t((c.edx & 0xFF)));  // 00619380 mov byte ptr [esp+0x4C], dl
        c.eax = R32(c.esp + 0x4Cu);  // 00619384 mov eax, [esp+0x4C]
        Push(c, c.eax);  // 00619388 push eax
        Push(c, 0xB086F30u);  // 00619389 push 0xB086F30
        c.ecx = c.edi;  // 0061938E mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00619395);  // 00619390 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_006193F8;  // 00619398 jz 0x006193F8
    Push(c, 0x9D0BE85Eu);  // 0061939A push 0x9D0BE85E
    Push(c, c.esi);  // 0061939F push esi
    CallAt(c, R32(0x9221A4u), 0x006193A6);  // 006193A0 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 006193A6 add esp, 0x08
    c.eax = 0x54E3B2B6u;  // 006193A9 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 006193AE push eax
    Push(c, c.ecx);  // 006193AF push ecx
    c.eax = c.esp;  // 006193B0 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006193B2 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 006193B6 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006193BD);  // 006193B8 call 0x0011E570
    Push(c, 0xCu);  // 006193BD push 0x0C
    CallAt(c, R32(0x922928u), 0x006193C5);  // 006193BF call [0x00922928]
    c.esp = c.esp + 0xCu;  // 006193C5 add esp, 0x0C
    if (c.eax != 0) {  // 006193CA jz 0x006193DE
        W32(c.eax, 0x7F5BA0u);  // 006193CC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x607740u);  // 006193D2 mov dword ptr [eax+0x04], 0x607740
        W32(c.eax + 0x8u, c.esi);  // 006193D9 mov [eax+0x08], esi
        goto loc_006193E0;  // 006193DC jmp 0x006193E0
    }
    c.eax = 0u;  // 006193DE xor eax, eax
loc_006193E0:
    Push(c, 0x0u);  // 006193E0 push 0x00
    Push(c, c.eax);  // 006193E2 push eax
    Push(c, c.esi);  // 006193E3 push esi
    Push(c, 0x0u);  // 006193E4 push 0x00
    Push(c, 0x0u);  // 006193E6 push 0x00
    Push(c, 0x0u);  // 006193E8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006193F0);  // 006193EA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006193F0 add esp, 0x18
    goto loc_00619356;  // 006193F3 jmp 0x00619356
loc_006193F8:
    Push(c, c.esi);  // 006193F8 push esi
    CallAt(c, R32(0x9224C8u), 0x006193FF);  // 006193F9 call [0x009224C8]
    c.ecx = R32(c.esp + 0x40u);  // 006193FF mov ecx, [esp+0x40]
    c.esp = c.esp + 0x4u;  // 00619403 add esp, 0x04
    c.edi = Pop(c);  // 00619406 pop edi
    W32(c.fs_base, c.ecx);  // 00619407 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0061940E pop esi
    c.esp = c.esp + 0x40u;  // 0061940F add esp, 0x40
    return Ret(c);  // 00619412 ret
}

// BroLvl_piano_lupo_SpawnPassengers_WaitLoop_62BCE0 (0062BCE0): a piece of BroLvl_piano_lupo_SpawnPassengers (+0xAD0); the texts ev5_mg end, ev5_mg1_spawner, finished spawning, ev_mg1_guy; calls Scr_EndOnString, Scr_Wait, ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, ScriptString_Copy; the script interface's 0x9221C4, 0x922B8C, 0x922220, 0x922520, 0x922DF4, 0x922D0C, 0x922B54, 0x922710, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_piano_lupo_SpawnPassengers_WaitLoop_62BCE0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0062BCE0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0062BCE6 push 0xFFFFFFFF
    Push(c, 0x35593Du);  // 0062BCE8 push 0x35593D
    Push(c, c.eax);  // 0062BCED push eax
    c.eax = R32(0x921F04u);  // 0062BCEE mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 0062BCF3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0062BCFA sub esp, 0x08
    ua = c.eax;
    Push(c, c.ebx);  // 0062BCFF push ebx
    Push(c, c.esi);  // 0062BD00 push esi
    if (ua != 0) {  // 0062BD01 jz 0x0062BD08
        c.eax = c.eax + 0x4u;  // 0062BD03 add eax, 0x04
        goto loc_0062BD0A;  // 0062BD06 jmp 0x0062BD0A
    }
    c.eax = 0u;  // 0062BD08 xor eax, eax
loc_0062BD0A:
    c.eax = R32(c.eax);  // 0062BD0A mov eax, [eax]
    Push(c, 0x80ED04u);  // 0062BD0C push 0x80ED04
    Push(c, c.ecx);  // 0062BD11 push ecx
    c.ecx = c.esp;  // 0062BD12 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0062BD14 mov [esp+0x10], esp
    W32(c.ecx, c.eax);  // 0062BD18 mov [ecx], eax
    CallAt(c, 0x0011D930, 0x0062BD1F);  // 0062BD1A call 0x0011D930
    c.esp = c.esp + 0x8u;  // 0062BD1F add esp, 0x08
    c.ebx = 0x1u;  // 0062BD22 mov ebx, 0x01
    goto loc_0062BD30;  // 0062BD27 jmp 0x0062BD30
loc_0062BD30:
    c.eax = R32(0x921F04u);  // 0062BD30 mov eax, [0x00921F04]
    if (uint32_t(R8(c.eax + 0x994u)) != (c.ebx & 0xFF)) {  // 0062BD3B jz 0x0062BD45
        if (uint32_t(R8(c.eax + 0x934u)) != (c.ebx & 0xFF)) goto loc_0062BD54;  // 0062BD43 jnz 0x0062BD54
    }
    Push(c, 0x3F000000u);  // 0062BD45 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0062BD4F);  // 0062BD4A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0062BD4F add esp, 0x04
    goto loc_0062BD30;  // 0062BD52 jmp 0x0062BD30
loc_0062BD54:
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + 0x91Cu)));  // 0062BD54 cvtsi2ss xmm0, [eax+0x91C]
    Push(c, c.ecx);  // 0062BD5C push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 0062BD5D movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x0062BD67);  // 0062BD62 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0062BD67 add esp, 0x04
    Push(c, 0x810DDCu);  // 0062BD6A push 0x810DDC
    c.ecx = c.esp + 0xCu;  // 0062BD6F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0062BD78);  // 0062BD73 call 0x0011EB50
    Push(c, 0x0u);  // 0062BD78 push 0x00
    Push(c, 0x0u);  // 0062BD7A push 0x00
    Push(c, 0x0u);  // 0062BD7C push 0x00
    c.ecx = c.esp + 0x14u;  // 0062BD7E lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0062BD82 push 0xD786B4C
    Push(c, c.ecx);  // 0062BD87 push ecx
    W32(c.esp + 0x2Cu, 0x0u);  // 0062BD88 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x0062BD96);  // 0062BD90 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0062BD96 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0062BD99 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0062BD9D mov esi, eax
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0062BD9F mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0062BDAC);  // 0062BDA7 call 0x0011D640
    Push(c, 0x32u);  // 0062BDAC push 0x32
    Push(c, c.esi);  // 0062BDAE push esi
    CallAt(c, R32(0x922B8Cu), 0x0062BDB5);  // 0062BDAF call [0x00922B8C]
    Push(c, c.esi);  // 0062BDB5 push esi
    CallAt(c, R32(0x922220u), 0x0062BDBC);  // 0062BDB6 call [0x00922220]
    c.esp = c.esp + 0xCu;  // 0062BDBC add esp, 0x0C
    if (c.eax != 0) goto loc_0062BED6;  // 0062BDC1 jnz 0x0062BED6
    Push(c, c.eax);  // 0062BDC7 push eax
    Push(c, c.esi);  // 0062BDC8 push esi
    CallAt(c, R32(0x922520u), 0x0062BDCF);  // 0062BDC9 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0062BDCF add esp, 0x08
    Push(c, 0x7F6000u);  // 0062BDD2 push 0x7F6000
    Push(c, c.ecx);  // 0062BDD7 push ecx
    c.esi = c.eax;  // 0062BDD8 mov esi, eax
    c.eax = c.esp;  // 0062BDDA mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0062BDDC mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0062BDE0 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0062BDE7);  // 0062BDE2 call 0x0011E750
    Push(c, 0x40800000u);  // 0062BDE7 push 0x40800000
    Push(c, c.esi);  // 0062BDEC push esi
    CallAt(c, R32(0x922DF4u), 0x0062BDF3);  // 0062BDED call [0x00922DF4]
    Push(c, 0x461C4000u);  // 0062BDF3 push 0x461C4000
    Push(c, c.esi);  // 0062BDF8 push esi
    CallAt(c, R32(0x922D0Cu), 0x0062BDFF);  // 0062BDF9 call [0x00922D0C]
    c.esp = c.esp + 0x18u;  // 0062BDFF add esp, 0x18
    Push(c, 0x810DD0u);  // 0062BE02 push 0x810DD0
    c.ecx = c.esp + 0xCu;  // 0062BE07 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0062BE10);  // 0062BE0B call 0x0011EB50
    Push(c, c.ecx);  // 0062BE10 push ecx
    c.edx = c.esp + 0xCu;  // 0062BE11 lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 0062BE15 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0062BE17 mov [esp+0x10], esp
    Push(c, c.edx);  // 0062BE1B push edx
    W32(c.esp + 0x20u, c.ebx);  // 0062BE1C mov [esp+0x20], ebx
    CallAt(c, 0x0011D5E0, 0x0062BE25);  // 0062BE20 call 0x0011D5E0
    Push(c, c.esi);  // 0062BE25 push esi
    CallAt(c, R32(0x922B54u), 0x0062BE2C);  // 0062BE26 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0062BE2C add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0062BE2F lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0062BE33 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0062BE40);  // 0062BE3B call 0x0011D640
    Push(c, 0x70B89A4u);  // 0062BE40 push 0x70B89A4
    Push(c, 0x70B89A4u);  // 0062BE45 push 0x70B89A4
    Push(c, 0x70B89A4u);  // 0062BE4A push 0x70B89A4
    Push(c, c.esi);  // 0062BE4F push esi
    CallAt(c, R32(0x922710u), 0x0062BE56);  // 0062BE50 call [0x00922710]
    c.eax = R32(0x921F04u);  // 0062BE56 mov eax, [0x00921F04]
    W32(c.eax + 0x964u, c.esi);  // 0062BE5B mov [eax+0x964], esi
    c.ecx = R32(0x921F04u);  // 0062BE61 mov ecx, [0x00921F04]
    Push(c, 0xCu);  // 0062BE67 push 0x0C
    W8(c.ecx + 0x994u, uint8_t((c.ebx & 0xFF)));  // 0062BE69 mov byte ptr [ecx+0x994], bl
    CallAt(c, R32(0x922928u), 0x0062BE75);  // 0062BE6F call [0x00922928]
    c.esp = c.esp + 0x14u;  // 0062BE75 add esp, 0x14
    if (c.eax != 0) {  // 0062BE7A jz 0x0062BE8E
        W32(c.eax, 0x7F5BA0u);  // 0062BE7C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60F2D0u);  // 0062BE82 mov dword ptr [eax+0x04], 0x60F2D0
        W32(c.eax + 0x8u, c.esi);  // 0062BE89 mov [eax+0x08], esi
        goto loc_0062BE90;  // 0062BE8C jmp 0x0062BE90
    }
    c.eax = 0u;  // 0062BE8E xor eax, eax
loc_0062BE90:
    Push(c, 0x0u);  // 0062BE90 push 0x00
    Push(c, c.eax);  // 0062BE92 push eax
    Push(c, c.esi);  // 0062BE93 push esi
    Push(c, 0x0u);  // 0062BE94 push 0x00
    Push(c, 0x0u);  // 0062BE96 push 0x00
    Push(c, 0x0u);  // 0062BE98 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0062BEA0);  // 0062BE9A call [0x0092216C]
    Push(c, 0xCu);  // 0062BEA0 push 0x0C
    CallAt(c, R32(0x922928u), 0x0062BEA8);  // 0062BEA2 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0062BEA8 add esp, 0x1C
    if (c.eax != 0) {  // 0062BEAD jz 0x0062BEC1
        W32(c.eax, 0x7F5BA0u);  // 0062BEAF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x620DA0u);  // 0062BEB5 mov dword ptr [eax+0x04], 0x620DA0
        W32(c.eax + 0x8u, c.esi);  // 0062BEBC mov [eax+0x08], esi
        goto loc_0062BEC3;  // 0062BEBF jmp 0x0062BEC3
    }
    c.eax = 0u;  // 0062BEC1 xor eax, eax
loc_0062BEC3:
    Push(c, 0x0u);  // 0062BEC3 push 0x00
    Push(c, c.eax);  // 0062BEC5 push eax
    Push(c, c.esi);  // 0062BEC6 push esi
    Push(c, 0x0u);  // 0062BEC7 push 0x00
    Push(c, 0x0u);  // 0062BEC9 push 0x00
    Push(c, 0x0u);  // 0062BECB push 0x00
    CallAt(c, R32(0x92216Cu), 0x0062BED3);  // 0062BECD call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0062BED3 add esp, 0x18
loc_0062BED6:
    c.ecx = R32(c.esp + 0x10u);  // 0062BED6 mov ecx, [esp+0x10]
    c.esi = Pop(c);  // 0062BEDA pop esi
    W32(c.fs_base, c.ecx);  // 0062BEDB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0062BEE2 pop ebx
    c.esp = c.esp + 0x14u;  // 0062BEE3 add esp, 0x14
    return Ret(c);  // 0062BEE6 ret
}

// BroLvl_piano_lupo_Event5HillDrones2_WaitTill_631A50 (00631A50): the texts ev5_hilldrones2, event5_hill_drones, ev5_stop_drones; calls ScriptString_FromText, Scr_GetArgStrings, Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE, Scr_WaitTill, ScriptString_Release, Scr_StartThread_ent_str_PROLOGUE, Scr_Free; the script interface's 0x9221C4, 0x922928, 0x92216C; an SEH frame
void BroLvl_piano_lupo_Event5HillDrones2_WaitTill_631A50(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00631A50 push 0xFFFFFFFF
    Push(c, 0x356095u);  // 00631A52 push 0x356095
    c.eax = R32(c.fs_base);  // 00631A57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00631A5D push eax
    W32(c.fs_base, c.esp);  // 00631A5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 00631A65 sub esp, 0x28
    Push(c, c.ebx);  // 00631A68 push ebx
    c.ebx = 0u;  // 00631A69 xor ebx, ebx
    Push(c, c.esi);  // 00631A6B push esi
    W32(c.esp + 0x24u, c.ebx);  // 00631A6C mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00631A70 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 00631A74 mov [esp+0x2C], ebx
    Push(c, 0x810348u);  // 00631A78 push 0x810348
    c.ecx = c.esp + 0x10u;  // 00631A7D lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebx);  // 00631A81 mov [esp+0x3C], ebx
    CallAt(c, 0x0011EB50, 0x00631A8A);  // 00631A85 call 0x0011EB50
    Push(c, 0x8110D0u);  // 00631A8A push 0x8110D0
    c.ecx = c.esp + 0x18u;  // 00631A8F lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 00631A93 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011EB50, 0x00631A9D);  // 00631A98 call 0x0011EB50
    Push(c, c.ebx);  // 00631A9D push ebx
    c.ecx = c.esp + 0x28u;  // 00631A9E lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00631AA2 push ecx
    c.eax = 0xD786B4Cu;  // 00631AA3 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00631AA8 push eax
    c.edx = c.esp + 0x18u;  // 00631AA9 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00631AAD push edx
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 00631AAE mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011F5D0, 0x00631AB8);  // 00631AB3 call 0x0011F5D0
    c.eax = R32(0x921F04u);  // 00631AB8 mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 00631ABD add esp, 0x10
    if (c.eax != c.ebx) {  // 00631AC2 jz 0x00631AC9
        c.ecx = c.eax + 0x4u;  // 00631AC4 lea ecx, [eax+0x04]
        goto loc_00631ACB;  // 00631AC7 jmp 0x00631ACB
    }
    c.ecx = 0u;  // 00631AC9 xor ecx, ecx
loc_00631ACB:
    LoadSS(c, 0, R32(0x83EC78u));  // 00631ACB movss xmm0, dword ptr [0x0083EC78]
    c.eax = c.esp + 0xBu;  // 00631AD3 lea eax, [esp+0x0B]
    Push(c, c.eax);  // 00631AD7 push eax
    c.edx = c.esp + 0x14u;  // 00631AD8 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00631ADC push edx
    c.eax = c.esp + 0x20u;  // 00631ADD lea eax, [esp+0x20]
    Push(c, c.eax);  // 00631AE1 push eax
    c.edx = c.esp + 0x28u;  // 00631AE2 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00631AE6 push edx
    c.eax = c.esp + 0x24u;  // 00631AE7 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00631AEB push eax
    c.edx = c.esp + 0x38u;  // 00631AEC lea edx, [esp+0x38]
    Push(c, c.edx);  // 00631AF0 push edx
    Push(c, c.ecx);  // 00631AF1 push ecx
    c.ecx = R32(c.ecx);  // 00631AF2 mov ecx, [ecx]
    c.eax = c.esp;  // 00631AF4 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00631AF6 mov [esp+0x3C], esp
    Push(c, 0x173710u);  // 00631AFA push 0x173710
    Push(c, c.ebx);  // 00631AFF push ebx
    Push(c, c.ebx);  // 00631B00 push ebx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00631B01 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83F1F8u));  // 00631B07 movss xmm0, dword ptr [0x0083F1F8]
    Push(c, c.ebx);  // 00631B0F push ebx
    Push(c, c.ebx);  // 00631B10 push ebx
    W8(c.esp + 0x3Bu, uint8_t(0x1u));  // 00631B11 mov byte ptr [esp+0x3B], 0x01
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00631B16 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.ebx);  // 00631B1C mov [esp+0x4C], ebx
    W32(c.eax, c.ecx);  // 00631B20 mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x00631B27);  // 00631B22 call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 00631B27 add esp, 0x30
    Push(c, 0x81139Cu);  // 00631B2A push 0x81139C
    c.ecx = c.esp + 0x14u;  // 00631B2F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00631B38);  // 00631B33 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 00631B38 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00631B3D push eax
    Push(c, c.ecx);  // 00631B3E push ecx
    W32(c.esp + 0x28u, c.esp);  // 00631B3F mov [esp+0x28], esp
    c.esi = c.esp;  // 00631B43 mov esi, esp
    Push(c, c.ebx);  // 00631B45 push ebx
    Push(c, c.ebx);  // 00631B46 push ebx
    Push(c, c.ebx);  // 00631B47 push ebx
    c.edx = c.esp + 0x24u;  // 00631B48 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00631B4C push 0xD786B4C
    Push(c, c.edx);  // 00631B51 push edx
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 00631B52 mov byte ptr [esp+0x54], 0x03
    CallAt(c, R32(0x9221C4u), 0x00631B5D);  // 00631B57 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00631B5D add esp, 0x14
    W32(c.esi, c.eax);  // 00631B60 mov [esi], eax
    CallAt(c, 0x0011E570, 0x00631B67);  // 00631B62 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00631B67 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00631B6A lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 00631B6E mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x0011D640, 0x00631B78);  // 00631B73 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00631B78 mov eax, [0x00921F04]
    if (c.eax != c.ebx) {  // 00631B7F jz 0x00631B86
        c.ecx = c.eax + 0x4u;  // 00631B81 lea ecx, [eax+0x04]
        goto loc_00631B88;  // 00631B84 jmp 0x00631B88
    }
    c.ecx = 0u;  // 00631B86 xor ecx, ecx
loc_00631B88:
    c.eax = c.esp + 0xCu;  // 00631B88 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00631B8C push eax
    Push(c, c.ecx);  // 00631B8D push ecx
    c.ecx = R32(c.ecx);  // 00631B8E mov ecx, [ecx]
    c.eax = c.esp;  // 00631B90 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00631B92 mov [esp+0x28], esp
    Push(c, 0x135ED0u);  // 00631B96 push 0x135ED0
    Push(c, c.ebx);  // 00631B9B push ebx
    Push(c, c.ebx);  // 00631B9C push ebx
    Push(c, c.ebx);  // 00631B9D push ebx
    Push(c, c.ebx);  // 00631B9E push ebx
    W32(c.eax, c.ecx);  // 00631B9F mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x00631BA6);  // 00631BA1 call 0x0045A7C0
    c.eax = R32(0x921F04u);  // 00631BA6 mov eax, [0x00921F04]
    c.esp = c.esp + 0x1Cu;  // 00631BAB add esp, 0x1C
    if (c.eax != c.ebx) {  // 00631BB0 jz 0x00631BB7
        c.eax = c.eax + 0x4u;  // 00631BB2 add eax, 0x04
        goto loc_00631BB9;  // 00631BB5 jmp 0x00631BB9
    }
    c.eax = 0u;  // 00631BB7 xor eax, eax
loc_00631BB9:
    c.esi = R32(c.eax);  // 00631BB9 mov esi, [eax]
    Push(c, 0xCu);  // 00631BBB push 0x0C
    CallAt(c, R32(0x922928u), 0x00631BC3);  // 00631BBD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00631BC3 add esp, 0x04
    if (c.eax != c.ebx) {  // 00631BC8 jz 0x00631BDC
        W32(c.eax, 0x7F5BA0u);  // 00631BCA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x61F8C0u);  // 00631BD0 mov dword ptr [eax+0x04], 0x61F8C0
        W32(c.eax + 0x8u, c.esi);  // 00631BD7 mov [eax+0x08], esi
        goto loc_00631BDE;  // 00631BDA jmp 0x00631BDE
    }
    c.eax = 0u;  // 00631BDC xor eax, eax
loc_00631BDE:
    Push(c, c.ebx);  // 00631BDE push ebx
    Push(c, c.eax);  // 00631BDF push eax
    Push(c, c.esi);  // 00631BE0 push esi
    Push(c, c.ebx);  // 00631BE1 push ebx
    Push(c, c.ebx);  // 00631BE2 push ebx
    Push(c, c.ebx);  // 00631BE3 push ebx
    CallAt(c, R32(0x92216Cu), 0x00631BEA);  // 00631BE4 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00631BEA add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 00631BED lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 00631BF1 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D640, 0x00631BFB);  // 00631BF6 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00631BFB lea ecx, [esp+0x0C]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00631BFF mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00631C08);  // 00631C03 call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 00631C08 mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00631C0E mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != ub) {  // 00631C16 jz 0x00631C21
        Push(c, c.eax);  // 00631C18 push eax
        CallAt(c, 0x002F5E10, 0x00631C1E);  // 00631C19 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00631C1E add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 00631C21 mov ecx, [esp+0x30]
    c.esi = Pop(c);  // 00631C25 pop esi
    W32(c.fs_base, c.ecx);  // 00631C26 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00631C2D pop ebx
    c.esp = c.esp + 0x34u;  // 00631C2E add esp, 0x34
    return Ret(c);  // 00631C31 ret
}

// BroLvl_piano_lupo_Event5BombedRuinsDrones_WaitExact_632330 (00632330): the texts ev5_bombed_ruins_drones, event5_hill_drones, script_origin; calls ScriptString_FromText, Scr_GetArgStrings, Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE, Scr_WaitExact, Scr_StartThread_ent_str_PROLOGUE, Scr_WaitTill, Scr_Wait, ScriptString_Release, Scr_Free; the script interface's 0x9222F0, 0x922928, 0x92216C, 0x922540; an SEH frame
void BroLvl_piano_lupo_Event5BombedRuinsDrones_WaitExact_632330(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00632330 push 0xFFFFFFFF
    Push(c, 0x35614Du);  // 00632332 push 0x35614D
    c.eax = R32(c.fs_base);  // 00632337 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0063233D push eax
    W32(c.fs_base, c.esp);  // 0063233E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 00632345 sub esp, 0x34
    Push(c, c.ebx);  // 00632348 push ebx
    c.ebx = 0u;  // 00632349 xor ebx, ebx
    Push(c, c.esi);  // 0063234B push esi
    W32(c.esp + 0x24u, c.ebx);  // 0063234C mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00632350 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 00632354 mov [esp+0x2C], ebx
    Push(c, 0x811448u);  // 00632358 push 0x811448
    c.ecx = c.esp + 0x10u;  // 0063235D lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.ebx);  // 00632361 mov [esp+0x48], ebx
    CallAt(c, 0x0011EB50, 0x0063236A);  // 00632365 call 0x0011EB50
    Push(c, 0x8110D0u);  // 0063236A push 0x8110D0
    c.ecx = c.esp + 0x18u;  // 0063236F lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 00632373 mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011EB50, 0x0063237D);  // 00632378 call 0x0011EB50
    Push(c, c.ebx);  // 0063237D push ebx
    c.ecx = c.esp + 0x28u;  // 0063237E lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00632382 push ecx
    c.eax = 0xD786B4Cu;  // 00632383 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00632388 push eax
    c.edx = c.esp + 0x18u;  // 00632389 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0063238D push edx
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 0063238E mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011F5D0, 0x00632398);  // 00632393 call 0x0011F5D0
    c.eax = R32(0x921F04u);  // 00632398 mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 0063239D add esp, 0x10
    if (c.eax != c.ebx) {  // 006323A2 jz 0x006323A9
        c.ecx = c.eax + 0x4u;  // 006323A4 lea ecx, [eax+0x04]
        goto loc_006323AB;  // 006323A7 jmp 0x006323AB
    }
    c.ecx = 0u;  // 006323A9 xor ecx, ecx
loc_006323AB:
    LoadSS(c, 0, R32(0x83EB24u));  // 006323AB movss xmm0, dword ptr [0x0083EB24]
    c.eax = c.esp + 0xBu;  // 006323B3 lea eax, [esp+0x0B]
    Push(c, c.eax);  // 006323B7 push eax
    c.edx = c.esp + 0x14u;  // 006323B8 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006323BC push edx
    c.eax = c.esp + 0x20u;  // 006323BD lea eax, [esp+0x20]
    Push(c, c.eax);  // 006323C1 push eax
    c.edx = c.esp + 0x28u;  // 006323C2 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006323C6 push edx
    c.eax = c.esp + 0x24u;  // 006323C7 lea eax, [esp+0x24]
    Push(c, c.eax);  // 006323CB push eax
    c.edx = c.esp + 0x38u;  // 006323CC lea edx, [esp+0x38]
    Push(c, c.edx);  // 006323D0 push edx
    Push(c, c.ecx);  // 006323D1 push ecx
    c.ecx = R32(c.ecx);  // 006323D2 mov ecx, [ecx]
    c.eax = c.esp;  // 006323D4 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006323D6 mov [esp+0x3C], esp
    Push(c, 0x173710u);  // 006323DA push 0x173710
    Push(c, c.ebx);  // 006323DF push ebx
    Push(c, c.ebx);  // 006323E0 push ebx
    Push(c, c.ebx);  // 006323E1 push ebx
    Push(c, c.ebx);  // 006323E2 push ebx
    W8(c.esp + 0x3Bu, uint8_t(0x1u));  // 006323E3 mov byte ptr [esp+0x3B], 0x01
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006323E8 movss [esp+0x40], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006323EE movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.ebx);  // 006323F4 mov [esp+0x4C], ebx
    W32(c.eax, c.ecx);  // 006323F8 mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x006323FF);  // 006323FA call 0x0045DDC0
    Push(c, 0x3FE00000u);  // 006323FF push 0x3FE00000
    CallAt(c, 0x0011E4B0, 0x00632409);  // 00632404 call 0x0011E4B0
    c.eax = R32(0x921F04u);  // 00632409 mov eax, [0x00921F04]
    c.esp = c.esp + 0x34u;  // 0063240E add esp, 0x34
    if (c.eax != c.ebx) {  // 00632413 jz 0x0063241A
        c.ecx = c.eax + 0x4u;  // 00632415 lea ecx, [eax+0x04]
        goto loc_0063241C;  // 00632418 jmp 0x0063241C
    }
    c.ecx = 0u;  // 0063241A xor ecx, ecx
loc_0063241C:
    c.edx = c.esp + 0xCu;  // 0063241C lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00632420 push edx
    Push(c, c.ecx);  // 00632421 push ecx
    c.ecx = R32(c.ecx);  // 00632422 mov ecx, [ecx]
    c.eax = c.esp;  // 00632424 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00632426 mov [esp+0x28], esp
    Push(c, 0x135ED0u);  // 0063242A push 0x135ED0
    Push(c, c.ebx);  // 0063242F push ebx
    Push(c, c.ebx);  // 00632430 push ebx
    Push(c, c.ebx);  // 00632431 push ebx
    Push(c, c.ebx);  // 00632432 push ebx
    W32(c.eax, c.ecx);  // 00632433 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x0063243A);  // 00632435 call 0x0045A7C0
    c.eax = R32(0x921F04u);  // 0063243A mov eax, [0x00921F04]
    c.esp = c.esp + 0x1Cu;  // 0063243F add esp, 0x1C
    if (c.eax != c.ebx) {  // 00632444 jz 0x0063244B
        c.ecx = c.eax + 0x4u;  // 00632446 lea ecx, [eax+0x04]
        goto loc_0063244D;  // 00632449 jmp 0x0063244D
    }
    c.ecx = 0u;  // 0063244B xor ecx, ecx
loc_0063244D:
    c.edx = R32(c.ecx);  // 0063244D mov edx, [ecx]
    c.eax = 0xA581B0E9u;  // 0063244F mov eax, 0xA581B0E9
    Push(c, c.eax);  // 00632454 push eax
    Push(c, c.ecx);  // 00632455 push ecx
    c.eax = c.esp;  // 00632456 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00632458 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 0063245C mov [eax], edx
    CallAt(c, 0x0011E570, 0x00632463);  // 0063245E call 0x0011E570
    Push(c, 0x3DCCCCCDu);  // 00632463 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0063246D);  // 00632468 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0063246D add esp, 0x0C
    Push(c, 0x83AB88u);  // 00632470 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 00632475 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063247E);  // 00632479 call 0x0011EB50
    LoadSS(c, 0, R32(0x811444u));  // 0063247E movss xmm0, dword ptr [0x00811444]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00632486 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x811440u));  // 0063248C movss xmm0, dword ptr [0x00811440]
    Push(c, c.ebx);  // 00632494 push ebx
    c.eax = c.esp + 0x34u;  // 00632495 lea eax, [esp+0x34]
    Push(c, c.eax);  // 00632499 push eax
    c.ecx = c.esp + 0x18u;  // 0063249A lea ecx, [esp+0x18]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0063249E movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x7F4E28u));  // 006324A4 movss xmm0, dword ptr [0x007F4E28]
    Push(c, c.ecx);  // 006324AC push ecx
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 006324AD mov byte ptr [esp+0x50], 0x03
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006324B2 movss [esp+0x44], xmm0
    CallAt(c, R32(0x9222F0u), 0x006324BE);  // 006324B8 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 006324BE add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 006324C1 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006324C5 mov esi, eax
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 006324C7 mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D640, 0x006324D1);  // 006324CC call 0x0011D640
    Push(c, 0xCu);  // 006324D1 push 0x0C
    CallAt(c, R32(0x922928u), 0x006324D9);  // 006324D3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006324D9 add esp, 0x04
    if (c.eax != c.ebx) {  // 006324DE jz 0x006324F2
        W32(c.eax, 0x7F5BA0u);  // 006324E0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x16C9D0u);  // 006324E6 mov dword ptr [eax+0x04], 0x16C9D0
        W32(c.eax + 0x8u, c.esi);  // 006324ED mov [eax+0x08], esi
        goto loc_006324F4;  // 006324F0 jmp 0x006324F4
    }
    c.eax = 0u;  // 006324F2 xor eax, eax
loc_006324F4:
    Push(c, c.ebx);  // 006324F4 push ebx
    Push(c, c.eax);  // 006324F5 push eax
    Push(c, c.esi);  // 006324F6 push esi
    Push(c, c.ebx);  // 006324F7 push ebx
    Push(c, c.ebx);  // 006324F8 push ebx
    Push(c, c.ebx);  // 006324F9 push ebx
    CallAt(c, R32(0x92216Cu), 0x00632500);  // 006324FA call [0x0092216C]
    Push(c, 0x40000000u);  // 00632500 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0063250A);  // 00632505 call 0x0011E4F0
    Push(c, c.esi);  // 0063250A push esi
    CallAt(c, R32(0x922540u), 0x00632511);  // 0063250B call [0x00922540]
    c.esp = c.esp + 0x20u;  // 00632511 add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 00632514 lea ecx, [esp+0x14]
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 00632518 mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011D640, 0x00632522);  // 0063251D call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00632522 lea ecx, [esp+0x0C]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 00632526 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x0063252F);  // 0063252A call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 0063252F mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 00632535 mov dword ptr [esp+0x44], 0xFFFFFFFF
    if (ua != ub) {  // 0063253D jz 0x00632548
        Push(c, c.eax);  // 0063253F push eax
        CallAt(c, 0x002F5E10, 0x00632545);  // 00632540 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00632545 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x3Cu);  // 00632548 mov ecx, [esp+0x3C]
    c.esi = Pop(c);  // 0063254C pop esi
    W32(c.fs_base, c.ecx);  // 0063254D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00632554 pop ebx
    c.esp = c.esp + 0x40u;  // 00632555 add esp, 0x40
    return Ret(c);  // 00632558 ret
}

// BroLvl_piano_lupo_WoundedSoldier_WaitTillLoop_64CC80 (0064CC80): the texts trigger_wounded_soldier, PIA_E05L23_WOU_YesSir, PIA_E05L24_HAW_YouMustBeT; calls ScriptString_FromRep, BroLvl_oran_Scr_WaitTillOutputStr_ORAN_WaitTill_4B14F0, ScriptString_Equals, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x9221A4, 0x922BA0, 0x922B20, 0x9224C0, 0x92220C, 0x922928, 0x92216C; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_piano_lupo_WoundedSoldier_WaitTillLoop_64CC80(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0064CC80 push 0xFFFFFFFF
    Push(c, 0x357A63u);  // 0064CC82 push 0x357A63
    c.eax = R32(c.fs_base);  // 0064CC87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0064CC8D push eax
    W32(c.fs_base, c.esp);  // 0064CC8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 0064CC95 sub esp, 0x58
    Push(c, c.ebx);  // 0064CC98 push ebx
    Push(c, c.esi);  // 0064CC99 push esi
    Push(c, c.edi);  // 0064CC9A push edi
    c.ebx = 0u;  // 0064CC9B xor ebx, ebx
    Push(c, c.ebx);  // 0064CC9D push ebx
    c.ecx = c.esp + 0x10u;  // 0064CC9E lea ecx, [esp+0x10]
    CallAt(c, 0x0011D5D0, 0x0064CCA7);  // 0064CCA2 call 0x0011D5D0
    W32(c.esp + 0x6Cu, c.ebx);  // 0064CCA7 mov [esp+0x6C], ebx
    c.edi = 0x4BCAA2BFu;  // 0064CCAB mov edi, 0x4BCAA2BF
loc_0064CCB0:
    c.eax = c.esp + 0xCu;  // 0064CCB0 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0064CCB4 push eax
    c.eax = 0x54E3B2B6u;  // 0064CCB5 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0064CCBA push eax
    Push(c, c.ecx);  // 0064CCBB push ecx
    c.ecx = R32(c.esp + 0x80u);  // 0064CCBC mov ecx, [esp+0x80]
    c.eax = c.esp;  // 0064CCC3 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0064CCC5 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 0064CCC9 mov [eax], ecx
    CallAt(c, 0x004B14F0, 0x0064CCD0);  // 0064CCCB call 0x004B14F0
    c.eax = R32(c.esp + 0x18u);  // 0064CCD0 mov eax, [esp+0x18]
    c.esp = c.esp + 0xCu;  // 0064CCD4 add esp, 0x0C
    if (c.eax == c.ebx) goto loc_0064CCB0;  // 0064CCD9 jz 0x0064CCB0
    c.edx = c.esp + 0xCu;  // 0064CCDB lea edx, [esp+0x0C]
    Push(c, 0x812BA8u);  // 0064CCDF push 0x812BA8
    Push(c, c.edx);  // 0064CCE4 push edx
    CallAt(c, 0x0011D7C0, 0x0064CCEA);  // 0064CCE5 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0064CCEA add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0064CCB0;  // 0064CCEF jz 0x0064CCB0
    c.eax = R32(0x921F04u);  // 0064CCF1 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x8B4u);  // 0064CCF6 mov eax, [eax+0x8B4]
    Push(c, 0x47F0CB39u);  // 0064CCFC push 0x47F0CB39
    Push(c, c.eax);  // 0064CD01 push eax
    CallAt(c, R32(0x9221A4u), 0x0064CD08);  // 0064CD02 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0064CD08 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 0064CD0B lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0064CD0F push ecx
    c.ecx = R32(0x921F04u);  // 0064CD10 mov ecx, [0x00921F04]
    c.ecx = c.ecx + 0x19Cu;  // 0064CD16 add ecx, 0x19C
    W32(c.esp + 0x24u, c.edi);  // 0064CD1C mov [esp+0x24], edi
    W32(c.esp + 0x20u, 0xC324C26u);  // 0064CD20 mov dword ptr [esp+0x20], 0xC324C26
    CallAt(c, 0x004641E0, 0x0064CD2D);  // 0064CD28 call 0x004641E0
    c.esi = c.eax;  // 0064CD2D mov esi, eax
    c.edx = c.esp + 0x20u;  // 0064CD2F lea edx, [esp+0x20]
    Push(c, c.edx);  // 0064CD33 push edx
    c.eax = c.esp + 0x14u;  // 0064CD34 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0064CD38 push eax
    c.ecx = c.esi;  // 0064CD39 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0064CD40);  // 0064CD3B call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0064CD40 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 0064CD43 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 0064CD49 jnz 0x0064CD6A
        c.ecx = c.esp + 0x24u;  // 0064CD4B lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 0064CD4F push ecx
        c.edx = c.esp + 0x30u;  // 0064CD50 lea edx, [esp+0x30]
        Push(c, c.edx);  // 0064CD54 push edx
        c.ecx = c.esi;  // 0064CD55 mov ecx, esi
        W32(c.esp + 0x2Cu, c.edi);  // 0064CD57 mov [esp+0x2C], edi
        W32(c.esp + 0x30u, c.ebx);  // 0064CD5B mov [esp+0x30], ebx
        CallAt(c, 0x004608A0, 0x0064CD64);  // 0064CD5F call 0x004608A0
        c.eax = R32(c.eax);  // 0064CD64 mov eax, [eax]
        W32(c.esp + 0x10u, c.eax);  // 0064CD66 mov [esp+0x10], eax
    }
    c.esi = R32(c.eax + 0xCu);  // 0064CD6A mov esi, [eax+0x0C]
    c.eax = R32(0x921F04u);  // 0064CD6D mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x8B4u);  // 0064CD72 mov ecx, [eax+0x8B4]
    Push(c, c.ecx);  // 0064CD78 push ecx
    c.edx = c.esp + 0x50u;  // 0064CD79 lea edx, [esp+0x50]
    Push(c, c.edx);  // 0064CD7D push edx
    CallAt(c, R32(0x922BA0u), 0x0064CD84);  // 0064CD7E call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0064CD84 mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 0064CD86 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0064CD8A mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 0064CD8D mov ecx, [0x00921F04]
    W32(c.esp + 0x40u, c.edx);  // 0064CD93 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 0064CD97 mov eax, [eax+0x08]
    W32(c.esp + 0x44u, c.eax);  // 0064CD9A mov [esp+0x44], eax
    c.edx = R32(c.ecx + 0x8B4u);  // 0064CD9E mov edx, [ecx+0x8B4]
    Push(c, c.edx);  // 0064CDA4 push edx
    c.eax = c.esp + 0x64u;  // 0064CDA5 lea eax, [esp+0x64]
    Push(c, c.eax);  // 0064CDA9 push eax
    CallAt(c, R32(0x922B20u), 0x0064CDB0);  // 0064CDAA call [0x00922B20]
    c.ecx = R32(c.eax);  // 0064CDB0 mov ecx, [eax]
    W32(c.esp + 0x50u, c.ecx);  // 0064CDB2 mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x4u);  // 0064CDB6 mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 0064CDB9 mov ecx, [0x00921F04]
    W32(c.esp + 0x54u, c.edx);  // 0064CDBF mov [esp+0x54], edx
    c.eax = R32(c.eax + 0x8u);  // 0064CDC3 mov eax, [eax+0x08]
    Push(c, c.esi);  // 0064CDC6 push esi
    W32(c.esp + 0x5Cu, c.eax);  // 0064CDC7 mov [esp+0x5C], eax
    c.eax = R32(c.ecx + 0x8B4u);  // 0064CDCB mov eax, [ecx+0x8B4]
    c.edx = c.esp + 0x48u;  // 0064CDD1 lea edx, [esp+0x48]
    Push(c, c.edx);  // 0064CDD5 push edx
    c.ecx = c.esp + 0x58u;  // 0064CDD6 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0064CDDA push ecx
    Push(c, 0x54E3B2B6u);  // 0064CDDB push 0x54E3B2B6
    Push(c, c.eax);  // 0064CDE0 push eax
    CallAt(c, R32(0x9224C0u), 0x0064CDE7);  // 0064CDE1 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0064CDE7 add esp, 0x24
    Push(c, 0x812B90u);  // 0064CDEA push 0x812B90
    c.ecx = c.esp + 0x18u;  // 0064CDEF lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0064CDF8);  // 0064CDF3 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0064CDF8 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x8B4u);  // 0064CDFE mov eax, [edx+0x8B4]
    Push(c, c.ebx);  // 0064CE04 push ebx
    Push(c, 0xD43E19BDu);  // 0064CE05 push 0xD43E19BD
    c.ecx = c.esp + 0x1Cu;  // 0064CE0A lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0064CE0E push ecx
    Push(c, c.eax);  // 0064CE0F push eax
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 0064CE10 mov byte ptr [esp+0x7C], 0x01
    CallAt(c, R32(0x92220Cu), 0x0064CE1B);  // 0064CE15 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0064CE1B add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0064CE1E lea ecx, [esp+0x14]
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 0064CE22 mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0011D640, 0x0064CE2B);  // 0064CE26 call 0x0011D640
    c.edx = R32(0x921F04u);  // 0064CE2B mov edx, [0x00921F04]
    c.eax = 0x54E3B2B6u;  // 0064CE31 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0064CE36 push eax
    Push(c, c.ecx);  // 0064CE37 push ecx
    c.ecx = R32(c.edx + 0x8B4u);  // 0064CE38 mov ecx, [edx+0x8B4]
    c.eax = c.esp;  // 0064CE3E mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0064CE40 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0064CE44 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0064CE4B);  // 0064CE46 call 0x0011E570
    c.edx = R32(0x921F04u);  // 0064CE4B mov edx, [0x00921F04]
    c.esi = R32(c.edx + 0x8B4u);  // 0064CE51 mov esi, [edx+0x8B4]
    Push(c, 0x10u);  // 0064CE57 push 0x10
    CallAt(c, R32(0x922928u), 0x0064CE5F);  // 0064CE59 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0064CE5F add esp, 0x0C
    if (c.eax != c.ebx) {  // 0064CE64 jz 0x0064CE7B
        W32(c.eax, 0x7F4A1Cu);  // 0064CE66 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x64CA50u);  // 0064CE6C mov dword ptr [eax+0x04], 0x64CA50
        W32(c.eax + 0x8u, c.esi);  // 0064CE73 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 0064CE76 mov [eax+0x0C], ebx
        goto loc_0064CE7D;  // 0064CE79 jmp 0x0064CE7D
    }
    c.eax = 0u;  // 0064CE7B xor eax, eax
loc_0064CE7D:
    Push(c, c.ebx);  // 0064CE7D push ebx
    Push(c, c.eax);  // 0064CE7E push eax
    Push(c, c.esi);  // 0064CE7F push esi
    Push(c, c.ebx);  // 0064CE80 push ebx
    Push(c, c.ebx);  // 0064CE81 push ebx
    Push(c, c.ebx);  // 0064CE82 push ebx
    CallAt(c, R32(0x92216Cu), 0x0064CE89);  // 0064CE83 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0064CE89 add esp, 0x18
    Push(c, 0x812B74u);  // 0064CE8C push 0x812B74
    c.ecx = c.esp + 0x1Cu;  // 0064CE91 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0064CE9A);  // 0064CE95 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 0064CE9A mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x880u);  // 0064CE9F mov eax, [eax+0x880]
    Push(c, c.ebx);  // 0064CEA5 push ebx
    Push(c, 0xD43E19BDu);  // 0064CEA6 push 0xD43E19BD
    c.ecx = c.esp + 0x20u;  // 0064CEAB lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0064CEAF push ecx
    Push(c, c.eax);  // 0064CEB0 push eax
    W8(c.esp + 0x7Cu, uint8_t(0x2u));  // 0064CEB1 mov byte ptr [esp+0x7C], 0x02
    CallAt(c, R32(0x92220Cu), 0x0064CEBC);  // 0064CEB6 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0064CEBC add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0064CEBF lea ecx, [esp+0x18]
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 0064CEC3 mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0011D640, 0x0064CECC);  // 0064CEC7 call 0x0011D640
    goto loc_0064CCB0;  // 0064CECC jmp 0x0064CCB0
}

// BroLvl_piano_lupo_Ev8LeaveMainBunker_WaitTill_659DB0 (00659DB0): a piece of BroLvl_piano_lupo_Ev8LeaveMainBunker (+0x400); calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrHandle_GetString2C40, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120, ScriptString_Release, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, Scr_WaitTill; the script interface's 0x9221A0, 0x92219C, 0x9225F0, 0x9225E4, 0x922928, 0x92216C; an SEH frame
void BroLvl_piano_lupo_Ev8LeaveMainBunker_WaitTill_659DB0(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00659DB0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00659DB6 push 0xFFFFFFFF
    Push(c, 0x3583D6u);  // 00659DB8 push 0x3583D6
    Push(c, c.eax);  // 00659DBD push eax
    W32(c.fs_base, c.esp);  // 00659DBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00659DC5 sub esp, 0x08
    Push(c, c.ebx);  // 00659DC8 push ebx
    Push(c, c.esi);  // 00659DC9 push esi
    c.esi = R32(c.esp + 0x20u);  // 00659DCA mov esi, [esp+0x20]
    Push(c, c.edi);  // 00659DCE push edi
    Push(c, c.esi);  // 00659DCF push esi
    CallAt(c, 0x0011DB20, 0x00659DD5);  // 00659DD0 call 0x0011DB20
    c.edi = c.eax;  // 00659DD5 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00659DD7 add esp, 0x04
    if (c.edi == 0) {  // 00659DDC jnz 0x00659DE3
        c.edi = 0x922E94u;  // 00659DDE mov edi, 0x922E94
    }
    Push(c, 0x4FCF92F3u);  // 00659DE3 push 0x4FCF92F3
    c.ecx = c.edi;  // 00659DE8 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00659DEF);  // 00659DEA call 0x0011DB70
    if (c.eax == 0) {  // 00659DF1 jnz 0x00659E00
        Push(c, c.eax);  // 00659DF3 push eax
        Push(c, 0x4FCF92F3u);  // 00659DF4 push 0x4FCF92F3
        c.ecx = c.edi;  // 00659DF9 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00659E00);  // 00659DFB call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00659E00 mov eax, [eax]
    Push(c, c.eax);  // 00659E02 push eax
    CallAt(c, R32(0x9221A0u), 0x00659E09);  // 00659E03 call [0x009221A0]
    Push(c, c.esi);  // 00659E09 push esi
    CallAt(c, 0x0011DB20, 0x00659E0F);  // 00659E0A call 0x0011DB20
    c.edi = c.eax;  // 00659E0F mov edi, eax
    c.esp = c.esp + 0x8u;  // 00659E11 add esp, 0x08
    if (c.edi == 0) {  // 00659E16 jnz 0x00659E1D
        c.edi = 0x922E94u;  // 00659E18 mov edi, 0x922E94
    }
    Push(c, 0xB8B83CDCu);  // 00659E1D push 0xB8B83CDC
    c.ecx = c.edi;  // 00659E22 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00659E29);  // 00659E24 call 0x0011DB70
    if (c.eax == 0) {  // 00659E2B jnz 0x00659E3A
        Push(c, c.eax);  // 00659E2D push eax
        Push(c, 0xB8B83CDCu);  // 00659E2E push 0xB8B83CDC
        c.ecx = c.edi;  // 00659E33 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00659E3A);  // 00659E35 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00659E3A mov eax, [eax]
    Push(c, c.eax);  // 00659E3C push eax
    CallAt(c, R32(0x9221A0u), 0x00659E43);  // 00659E3D call [0x009221A0]
    Push(c, c.esi);  // 00659E43 push esi
    CallAt(c, 0x0011DB20, 0x00659E49);  // 00659E44 call 0x0011DB20
    c.edi = c.eax;  // 00659E49 mov edi, eax
    c.esp = c.esp + 0x8u;  // 00659E4B add esp, 0x08
    if (c.edi == 0) {  // 00659E50 jnz 0x00659E57
        c.edi = 0x922E94u;  // 00659E52 mov edi, 0x922E94
    }
    Push(c, 0x4FCF92F3u);  // 00659E57 push 0x4FCF92F3
    c.ecx = c.edi;  // 00659E5C mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00659E63);  // 00659E5E call 0x0011DB70
    c.ebx = c.eax;  // 00659E63 mov ebx, eax
    if (c.ebx == 0) {  // 00659E67 jnz 0x00659E78
        Push(c, c.eax);  // 00659E69 push eax
        Push(c, 0x4FCF92F3u);  // 00659E6A push 0x4FCF92F3
        c.ecx = c.edi;  // 00659E6F mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00659E76);  // 00659E71 call 0x0011EA10
        c.ebx = c.eax;  // 00659E76 mov ebx, eax
    }
    CallAt(c, R32(0x92219Cu), 0x00659E7E);  // 00659E78 call [0x0092219C]
    Push(c, c.esi);  // 00659E7E push esi
    W32(c.ebx, c.eax);  // 00659E7F mov [ebx], eax
    CallAt(c, 0x0011DB20, 0x00659E86);  // 00659E81 call 0x0011DB20
    c.ebx = c.eax;  // 00659E86 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 00659E88 add esp, 0x04
    if (c.ebx == 0) {  // 00659E8D jnz 0x00659E94
        c.ebx = 0x922E94u;  // 00659E8F mov ebx, 0x922E94
    }
    Push(c, 0xB8B83CDCu);  // 00659E94 push 0xB8B83CDC
    c.ecx = c.ebx;  // 00659E99 mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x00659EA0);  // 00659E9B call 0x0011DB70
    c.edi = c.eax;  // 00659EA0 mov edi, eax
    if (c.edi == 0) {  // 00659EA4 jnz 0x00659EB5
        Push(c, c.eax);  // 00659EA6 push eax
        Push(c, 0xB8B83CDCu);  // 00659EA7 push 0xB8B83CDC
        c.ecx = c.ebx;  // 00659EAC mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x00659EB3);  // 00659EAE call 0x0011EA10
        c.edi = c.eax;  // 00659EB3 mov edi, eax
    }
    CallAt(c, R32(0x92219Cu), 0x00659EBB);  // 00659EB5 call [0x0092219C]
    W32(c.edi, c.eax);  // 00659EBB mov [edi], eax
    c.eax = c.esp + 0xCu;  // 00659EBD lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00659EC1 push eax
    c.ecx = c.esp + 0x28u;  // 00659EC2 lea ecx, [esp+0x28]
    CallAt(c, 0x0011A170, 0x00659ECB);  // 00659EC6 call 0x0011A170
    Push(c, c.eax);  // 00659ECB push eax
    c.ecx = c.esp + 0x14u;  // 00659ECC lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00659ED0 push ecx
    W32(c.esp + 0x24u, 0x0u);  // 00659ED1 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D8B0, 0x00659EDE);  // 00659ED9 call 0x0011D8B0
    c.ecx = R32(0x921F04u);  // 00659EDE mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00659EE4 add esp, 0x08
    Push(c, c.eax);  // 00659EE7 push eax
    c.ecx = c.ecx + 0x238u;  // 00659EE8 add ecx, 0x238
    CallAt(c, 0x00461120, 0x00659EF3);  // 00659EEE call 0x00461120
    Push(c, c.eax);  // 00659EF3 push eax
    Push(c, c.esi);  // 00659EF4 push esi
    CallAt(c, R32(0x9225F0u), 0x00659EFB);  // 00659EF5 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 00659EFB add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00659EFE lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00659F02 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00659F0F);  // 00659F0A call 0x0011D640
    c.eax = R32(c.esp + 0x28u);  // 00659F0F mov eax, [esp+0x28]
    c.eax = c.eax + 0xFFFFFFF7u;  // 00659F13 add eax, 0xFFFFFFF7
    if (c.eax > 0xBu) goto loc_00659FA7;  // 00659F19 jnbe 0x00659FA7
    c.edx = uint32_t(R8(c.eax + 0x65A018u));  // 00659F1F movzx edx, byte ptr [eax+0x65A018]
    switch (R32(c.edx * 4 + 0x65A004u)) {  // 00659F26 jmp [edx*4+0x65A004]
    case 0x659F2Du: goto loc_00659F2D;
    case 0x659F37u: goto loc_00659F37;
    case 0x659F41u: goto loc_00659F41;
    case 0x659F4Bu: goto loc_00659F4B;
    case 0x659FA7u: goto loc_00659FA7;
    default: return Jump(c, R32(c.edx * 4 + 0x65A004u));
    }
loc_00659F2D:
    W32(c.esp + 0x24u, 0x555537BDu);  // 00659F2D mov dword ptr [esp+0x24], 0x555537BD
    goto loc_00659F53;  // 00659F35 jmp 0x00659F53
loc_00659F37:
    W32(c.esp + 0x24u, 0x70B8A34u);  // 00659F37 mov dword ptr [esp+0x24], 0x70B8A34
    goto loc_00659F53;  // 00659F3F jmp 0x00659F53
loc_00659F41:
    W32(c.esp + 0x24u, 0x385D90u);  // 00659F41 mov dword ptr [esp+0x24], 0x385D90
    goto loc_00659F53;  // 00659F49 jmp 0x00659F53
loc_00659F4B:
    W32(c.esp + 0x24u, 0x6E548578u);  // 00659F4B mov dword ptr [esp+0x24], 0x6E548578
loc_00659F53:
    c.eax = c.esp + 0x24u;  // 00659F53 lea eax, [esp+0x24]
    c.ecx = c.esp + 0x28u;  // 00659F57 lea ecx, [esp+0x28]
    Push(c, c.eax);  // 00659F5B push eax
    Push(c, c.ecx);  // 00659F5C push ecx
    c.ecx = R32(0x921F04u);  // 00659F5D mov ecx, [0x00921F04]
    c.ecx = c.ecx + 0x19Cu;  // 00659F63 add ecx, 0x19C
    W32(c.esp + 0x30u, 0x3498D0u);  // 00659F69 mov dword ptr [esp+0x30], 0x3498D0
    CallAt(c, 0x004641E0, 0x00659F76);  // 00659F71 call 0x004641E0
    c.ecx = c.eax;  // 00659F76 mov ecx, eax
    CallAt(c, 0x00461030, 0x00659F7D);  // 00659F78 call 0x00461030
    c.edx = R32(0x8C9DACu);  // 00659F7D mov edx, [0x008C9DAC]
    c.eax = R32(c.eax);  // 00659F83 mov eax, [eax]
    Push(c, 0x1u);  // 00659F85 push 0x01
    Push(c, 0x3F800000u);  // 00659F87 push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 00659F8C push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 00659F91 push 0x3F800000
    Push(c, c.edx);  // 00659F96 push edx
    Push(c, c.eax);  // 00659F97 push eax
    Push(c, 0xA5C3D894u);  // 00659F98 push 0xA5C3D894
    Push(c, c.esi);  // 00659F9D push esi
    CallAt(c, R32(0x9225E4u), 0x00659FA4);  // 00659F9E call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 00659FA4 add esp, 0x20
loc_00659FA7:
    c.eax = 0xA5C3D894u;  // 00659FA7 mov eax, 0xA5C3D894
    Push(c, c.eax);  // 00659FAC push eax
    Push(c, c.ecx);  // 00659FAD push ecx
    c.eax = c.esp;  // 00659FAE mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00659FB0 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 00659FB4 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00659FBB);  // 00659FB6 call 0x0011E570
    Push(c, 0xCu);  // 00659FBB push 0x0C
    CallAt(c, R32(0x922928u), 0x00659FC3);  // 00659FBD call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00659FC3 add esp, 0x0C
    if (c.eax != 0) {  // 00659FC8 jz 0x00659FDC
        W32(c.eax, 0x7F5BA0u);  // 00659FCA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6512B0u);  // 00659FD0 mov dword ptr [eax+0x04], 0x6512B0
        W32(c.eax + 0x8u, c.esi);  // 00659FD7 mov [eax+0x08], esi
        goto loc_00659FDE;  // 00659FDA jmp 0x00659FDE
    }
    c.eax = 0u;  // 00659FDC xor eax, eax
loc_00659FDE:
    Push(c, 0x0u);  // 00659FDE push 0x00
    Push(c, c.eax);  // 00659FE0 push eax
    Push(c, c.esi);  // 00659FE1 push esi
    Push(c, 0x0u);  // 00659FE2 push 0x00
    Push(c, 0x0u);  // 00659FE4 push 0x00
    Push(c, 0x0u);  // 00659FE6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00659FEE);  // 00659FE8 call [0x0092216C]
    c.ecx = R32(c.esp + 0x2Cu);  // 00659FEE mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 00659FF2 add esp, 0x18
    c.edi = Pop(c);  // 00659FF5 pop edi
    c.esi = Pop(c);  // 00659FF6 pop esi
    W32(c.fs_base, c.ecx);  // 00659FF7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00659FFE pop ebx
    c.esp = c.esp + 0x14u;  // 00659FFF add esp, 0x14
    return Ret(c);  // 0065A002 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006069C0) { decomp::BroLvl_piano_lupo_WaitLoop_6069C0(ctx); }
DECOMP_FUNC(00607330) { decomp::BroLvl_piano_lupo_WaitLoop_607330(ctx); }
DECOMP_FUNC(0060DA30) { decomp::BroLvl_piano_lupo_RadioBinocularsNotetracks_WaitNotify_60DA30(ctx); }
DECOMP_FUNC(00616130) { decomp::BroLvl_piano_lupo_Event8BunkerGoals_WaitLoop_616130(ctx); }
DECOMP_FUNC(00619210) { decomp::BroLvl_piano_lupo__ev5_hawkins_armor_WaitTillLoop_619210(ctx); }
DECOMP_FUNC(0062BCE0) { decomp::BroLvl_piano_lupo_SpawnPassengers_WaitLoop_62BCE0(ctx); }
DECOMP_FUNC(00631A50) { decomp::BroLvl_piano_lupo_Event5HillDrones2_WaitTill_631A50(ctx); }
DECOMP_FUNC(00632330) { decomp::BroLvl_piano_lupo_Event5BombedRuinsDrones_WaitExact_632330(ctx); }
DECOMP_FUNC(0064CC80) { decomp::BroLvl_piano_lupo_WoundedSoldier_WaitTillLoop_64CC80(ctx); }
DECOMP_FUNC(00659DB0) { decomp::BroLvl_piano_lupo_Ev8LeaveMainBunker_WaitTill_659DB0(ctx); }
