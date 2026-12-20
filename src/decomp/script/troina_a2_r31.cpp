// script / TROINA mission section, agent 2 round 31: troina level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape: the lead generates the identical copies in other sections),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_troina_Ev5MortarHouse (006669A0): calls the script interface's GScr_GetEntArray ("trig_in_mortar_house"), the script interface's GScr_GetNode ("targetname", "ev5_hawkins_1"), the script interface's GScr_IsTouching, the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_GetNode ("targetname", "ev5_chain_1"), the script interface's GScr_IsTouching, the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_GetNode ("targetname", "NickM30"), the script interface's GScr_IsTouching, the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_IsAlive, the script interface's GScr_GetNode ("targetname", "NickM35"), the script interface's GScr_IsTouching, the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport; sets to 1 the byte +0x80 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_troina_Ev5MortarHouse(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006669A0 push 0xFFFFFFFF
    Push(c, 0x358F24u);  // 006669A2 push 0x358F24
    c.eax = R32(c.fs_base);  // 006669A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006669AD push eax
    W32(c.fs_base, c.esp);  // 006669AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x68u;  // 006669B5 sub esp, 0x68
    Push(c, c.ebx);  // 006669B8 push ebx
    Push(c, c.ebp);  // 006669B9 push ebp
    Push(c, c.esi);  // 006669BA push esi
    Push(c, c.edi);  // 006669BB push edi
    Push(c, 0x813B7Cu);  // 006669BC push 0x813B7C
    c.ecx = c.esp + 0x14u;  // 006669C1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006669CA);  // 006669C5 call 0x0011EB50
    Push(c, 0x0u);  // 006669CA push 0x00
    Push(c, 0x0u);  // 006669CC push 0x00
    Push(c, 0x0u);  // 006669CE push 0x00
    c.eax = c.esp + 0x1Cu;  // 006669D0 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006669D4 push 0xD786B4C
    Push(c, c.eax);  // 006669D9 push eax
    W32(c.esp + 0x94u, 0x0u);  // 006669DA mov dword ptr [esp+0x94], 0x00
    CallAt(c, R32(0x9221C4u), 0x006669EB);  // 006669E5 call [0x009221C4]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 006669EB or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006669EE add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006669F1 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 006669F5 mov edi, eax
    W32(c.esp + 0x80u, c.ebp);  // 006669F7 mov [esp+0x80], ebp
    CallAt(c, 0x0011D640, 0x00666A03);  // 006669FE call 0x0011D640
    Push(c, 0x82DDA8u);  // 00666A03 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00666A08 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00666A11);  // 00666A0C call 0x0011EB50
    Push(c, 0x813B6Cu);  // 00666A11 push 0x813B6C
    c.ecx = c.esp + 0x14u;  // 00666A16 lea ecx, [esp+0x14]
    W32(c.esp + 0x84u, 0x1u);  // 00666A1A mov dword ptr [esp+0x84], 0x01
    CallAt(c, 0x0011EB50, 0x00666A2A);  // 00666A25 call 0x0011EB50
    Push(c, 0x0u);  // 00666A2A push 0x00
    Push(c, 0x0u);  // 00666A2C push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00666A2E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00666A32 push ecx
    c.edx = c.esp + 0x1Cu;  // 00666A33 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00666A37 push edx
    W8(c.esp + 0x90u, uint8_t(0x2u));  // 00666A38 mov byte ptr [esp+0x90], 0x02
    CallAt(c, R32(0x9221CCu), 0x00666A46);  // 00666A40 call [0x009221CC]
    c.esi = c.eax;  // 00666A46 mov esi, eax
    c.esp = c.esp + 0x10u;  // 00666A48 add esp, 0x10
    if (c.esi == c.ebp) {  // 00666A4D jnz 0x00666A51
        c.esi = 0u;  // 00666A4F xor esi, esi
    }
    c.ecx = c.esp + 0x10u;  // 00666A51 lea ecx, [esp+0x10]
    W8(c.esp + 0x80u, uint8_t(0x1u));  // 00666A55 mov byte ptr [esp+0x80], 0x01
    CallAt(c, 0x0011D640, 0x00666A62);  // 00666A5D call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00666A62 lea ecx, [esp+0x14]
    W32(c.esp + 0x80u, c.ebp);  // 00666A66 mov [esp+0x80], ebp
    CallAt(c, 0x0011D640, 0x00666A72);  // 00666A6D call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 00666A72 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x8E8u);  // 00666A77 mov eax, [eax+0x8E8]
    Push(c, c.edi);  // 00666A7D push edi
    Push(c, c.eax);  // 00666A7E push eax
    CallAt(c, R32(0x922530u), 0x00666A85);  // 00666A7F call [0x00922530]
    c.esp = c.esp + 0x8u;  // 00666A85 add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 00666A8A jnz 0x00666AEE
        c.ecx = c.esp + 0x48u;  // 00666A8C lea ecx, [esp+0x48]
        Push(c, c.esi);  // 00666A90 push esi
        Push(c, c.ecx);  // 00666A91 push ecx
        CallAt(c, R32(0x922AC0u), 0x00666A98);  // 00666A92 call [0x00922AC0]
        c.edx = R32(c.eax);  // 00666A98 mov edx, [eax]
        W32(c.esp + 0x20u, c.edx);  // 00666A9A mov [esp+0x20], edx
        c.ecx = R32(c.eax + 0x4u);  // 00666A9E mov ecx, [eax+0x04]
        W32(c.esp + 0x24u, c.ecx);  // 00666AA1 mov [esp+0x24], ecx
        c.edx = R32(c.eax + 0x8u);  // 00666AA5 mov edx, [eax+0x08]
        c.eax = c.esp + 0x5Cu;  // 00666AA8 lea eax, [esp+0x5C]
        Push(c, c.esi);  // 00666AAC push esi
        Push(c, c.eax);  // 00666AAD push eax
        W32(c.esp + 0x30u, c.edx);  // 00666AAE mov [esp+0x30], edx
        CallAt(c, R32(0x922AB8u), 0x00666AB8);  // 00666AB2 call [0x00922AB8]
        c.ecx = R32(c.eax);  // 00666AB8 mov ecx, [eax]
        W32(c.esp + 0x34u, c.ecx);  // 00666ABA mov [esp+0x34], ecx
        c.edx = R32(c.eax + 0x4u);  // 00666ABE mov edx, [eax+0x04]
        c.ecx = R32(0x921F4Cu);  // 00666AC1 mov ecx, [0x00921F4C]
        W32(c.esp + 0x38u, c.edx);  // 00666AC7 mov [esp+0x38], edx
        c.eax = R32(c.eax + 0x8u);  // 00666ACB mov eax, [eax+0x08]
        Push(c, 0x1u);  // 00666ACE push 0x01
        W32(c.esp + 0x40u, c.eax);  // 00666AD0 mov [esp+0x40], eax
        c.eax = R32(c.ecx + 0x8E8u);  // 00666AD4 mov eax, [ecx+0x8E8]
        c.edx = c.esp + 0x2Cu;  // 00666ADA lea edx, [esp+0x2C]
        Push(c, c.edx);  // 00666ADE push edx
        c.ecx = c.esp + 0x3Cu;  // 00666ADF lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 00666AE3 push ecx
        Push(c, c.eax);  // 00666AE4 push eax
        CallAt(c, R32(0x9226F8u), 0x00666AEB);  // 00666AE5 call [0x009226F8]
        c.esp = c.esp + 0x20u;  // 00666AEB add esp, 0x20
    }
    Push(c, 0x82DDA8u);  // 00666AEE push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00666AF3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00666AFC);  // 00666AF7 call 0x0011EB50
    c.ebx = 0x3u;  // 00666AFC mov ebx, 0x03
    Push(c, 0x813B60u);  // 00666B01 push 0x813B60
    c.ecx = c.esp + 0x18u;  // 00666B06 lea ecx, [esp+0x18]
    W32(c.esp + 0x84u, c.ebx);  // 00666B0A mov [esp+0x84], ebx
    CallAt(c, 0x0011EB50, 0x00666B16);  // 00666B11 call 0x0011EB50
    Push(c, 0x0u);  // 00666B16 push 0x00
    Push(c, 0x0u);  // 00666B18 push 0x00
    c.edx = c.esp + 0x18u;  // 00666B1A lea edx, [esp+0x18]
    Push(c, c.edx);  // 00666B1E push edx
    c.eax = c.esp + 0x20u;  // 00666B1F lea eax, [esp+0x20]
    Push(c, c.eax);  // 00666B23 push eax
    W8(c.esp + 0x90u, uint8_t(0x4u));  // 00666B24 mov byte ptr [esp+0x90], 0x04
    CallAt(c, R32(0x9221CCu), 0x00666B32);  // 00666B2C call [0x009221CC]
    c.esi = c.eax;  // 00666B32 mov esi, eax
    c.esp = c.esp + 0x10u;  // 00666B34 add esp, 0x10
    if (c.esi == c.ebp) {  // 00666B39 jnz 0x00666B3D
        c.esi = 0u;  // 00666B3B xor esi, esi
    }
    c.ecx = c.esp + 0x14u;  // 00666B3D lea ecx, [esp+0x14]
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 00666B41 mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011D640, 0x00666B4D);  // 00666B48 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00666B4D lea ecx, [esp+0x10]
    W32(c.esp + 0x80u, c.ebp);  // 00666B51 mov [esp+0x80], ebp
    CallAt(c, 0x0011D640, 0x00666B5D);  // 00666B58 call 0x0011D640
    c.ecx = R32(0x921F4Cu);  // 00666B5D mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x840u);  // 00666B63 mov eax, [ecx+0x840]
    Push(c, c.edi);  // 00666B69 push edi
    Push(c, c.eax);  // 00666B6A push eax
    CallAt(c, R32(0x922530u), 0x00666B71);  // 00666B6B call [0x00922530]
    c.esp = c.esp + 0x8u;  // 00666B71 add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 00666B76 jnz 0x00666BD9
        c.edx = c.esp + 0x54u;  // 00666B78 lea edx, [esp+0x54]
        Push(c, c.esi);  // 00666B7C push esi
        Push(c, c.edx);  // 00666B7D push edx
        CallAt(c, R32(0x922AC0u), 0x00666B84);  // 00666B7E call [0x00922AC0]
        c.ecx = R32(c.eax);  // 00666B84 mov ecx, [eax]
        W32(c.esp + 0x2Cu, c.ecx);  // 00666B86 mov [esp+0x2C], ecx
        c.edx = R32(c.eax + 0x4u);  // 00666B8A mov edx, [eax+0x04]
        W32(c.esp + 0x30u, c.edx);  // 00666B8D mov [esp+0x30], edx
        c.eax = R32(c.eax + 0x8u);  // 00666B91 mov eax, [eax+0x08]
        c.ecx = c.esp + 0x50u;  // 00666B94 lea ecx, [esp+0x50]
        Push(c, c.esi);  // 00666B98 push esi
        Push(c, c.ecx);  // 00666B99 push ecx
        W32(c.esp + 0x3Cu, c.eax);  // 00666B9A mov [esp+0x3C], eax
        CallAt(c, R32(0x922AB8u), 0x00666BA4);  // 00666B9E call [0x00922AB8]
        c.edx = R32(c.eax);  // 00666BA4 mov edx, [eax]
        W32(c.esp + 0x28u, c.edx);  // 00666BA6 mov [esp+0x28], edx
        c.ecx = R32(c.eax + 0x4u);  // 00666BAA mov ecx, [eax+0x04]
        W32(c.esp + 0x2Cu, c.ecx);  // 00666BAD mov [esp+0x2C], ecx
        c.edx = R32(c.eax + 0x8u);  // 00666BB1 mov edx, [eax+0x08]
        c.eax = R32(0x921F4Cu);  // 00666BB4 mov eax, [0x00921F4C]
        Push(c, 0x1u);  // 00666BB9 push 0x01
        W32(c.esp + 0x34u, c.edx);  // 00666BBB mov [esp+0x34], edx
        c.eax = R32(c.eax + 0x840u);  // 00666BBF mov eax, [eax+0x840]
        c.ecx = c.esp + 0x38u;  // 00666BC5 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 00666BC9 push ecx
        c.edx = c.esp + 0x30u;  // 00666BCA lea edx, [esp+0x30]
        Push(c, c.edx);  // 00666BCE push edx
        Push(c, c.eax);  // 00666BCF push eax
        CallAt(c, R32(0x9226F8u), 0x00666BD6);  // 00666BD0 call [0x009226F8]
        c.esp = c.esp + 0x20u;  // 00666BD6 add esp, 0x20
    }
    Push(c, 0x82DDA8u);  // 00666BD9 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00666BDE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00666BE7);  // 00666BE2 call 0x0011EB50
    c.ebx = 0x5u;  // 00666BE7 mov ebx, 0x05
    Push(c, 0x813B58u);  // 00666BEC push 0x813B58
    c.ecx = c.esp + 0x18u;  // 00666BF1 lea ecx, [esp+0x18]
    W32(c.esp + 0x84u, c.ebx);  // 00666BF5 mov [esp+0x84], ebx
    CallAt(c, 0x0011EB50, 0x00666C01);  // 00666BFC call 0x0011EB50
    Push(c, 0x0u);  // 00666C01 push 0x00
    Push(c, 0x0u);  // 00666C03 push 0x00
    c.eax = c.esp + 0x18u;  // 00666C05 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00666C09 push eax
    c.ecx = c.esp + 0x20u;  // 00666C0A lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00666C0E push ecx
    W8(c.esp + 0x90u, uint8_t(0x6u));  // 00666C0F mov byte ptr [esp+0x90], 0x06
    CallAt(c, R32(0x9221CCu), 0x00666C1D);  // 00666C17 call [0x009221CC]
    c.esi = c.eax;  // 00666C1D mov esi, eax
    c.esp = c.esp + 0x10u;  // 00666C1F add esp, 0x10
    if (c.esi == c.ebp) {  // 00666C24 jnz 0x00666C28
        c.esi = 0u;  // 00666C26 xor esi, esi
    }
    c.ecx = c.esp + 0x14u;  // 00666C28 lea ecx, [esp+0x14]
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 00666C2C mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011D640, 0x00666C38);  // 00666C33 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00666C38 lea ecx, [esp+0x10]
    W32(c.esp + 0x80u, c.ebp);  // 00666C3C mov [esp+0x80], ebp
    CallAt(c, 0x0011D640, 0x00666C48);  // 00666C43 call 0x0011D640
    c.edx = R32(0x921F4Cu);  // 00666C48 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x854u);  // 00666C4E mov eax, [edx+0x854]
    Push(c, c.edi);  // 00666C54 push edi
    Push(c, c.eax);  // 00666C55 push eax
    CallAt(c, R32(0x922530u), 0x00666C5C);  // 00666C56 call [0x00922530]
    c.esp = c.esp + 0x8u;  // 00666C5C add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 00666C61 jnz 0x00666CC4
        c.eax = c.esp + 0x54u;  // 00666C63 lea eax, [esp+0x54]
        Push(c, c.esi);  // 00666C67 push esi
        Push(c, c.eax);  // 00666C68 push eax
        CallAt(c, R32(0x922AC0u), 0x00666C6F);  // 00666C69 call [0x00922AC0]
        c.ecx = R32(c.eax);  // 00666C6F mov ecx, [eax]
        W32(c.esp + 0x2Cu, c.ecx);  // 00666C71 mov [esp+0x2C], ecx
        c.edx = R32(c.eax + 0x4u);  // 00666C75 mov edx, [eax+0x04]
        W32(c.esp + 0x30u, c.edx);  // 00666C78 mov [esp+0x30], edx
        c.eax = R32(c.eax + 0x8u);  // 00666C7C mov eax, [eax+0x08]
        c.ecx = c.esp + 0x50u;  // 00666C7F lea ecx, [esp+0x50]
        Push(c, c.esi);  // 00666C83 push esi
        Push(c, c.ecx);  // 00666C84 push ecx
        W32(c.esp + 0x3Cu, c.eax);  // 00666C85 mov [esp+0x3C], eax
        CallAt(c, R32(0x922AB8u), 0x00666C8F);  // 00666C89 call [0x00922AB8]
        c.edx = R32(c.eax);  // 00666C8F mov edx, [eax]
        W32(c.esp + 0x28u, c.edx);  // 00666C91 mov [esp+0x28], edx
        c.ecx = R32(c.eax + 0x4u);  // 00666C95 mov ecx, [eax+0x04]
        W32(c.esp + 0x2Cu, c.ecx);  // 00666C98 mov [esp+0x2C], ecx
        c.edx = R32(c.eax + 0x8u);  // 00666C9C mov edx, [eax+0x08]
        c.eax = R32(0x921F4Cu);  // 00666C9F mov eax, [0x00921F4C]
        Push(c, 0x1u);  // 00666CA4 push 0x01
        W32(c.esp + 0x34u, c.edx);  // 00666CA6 mov [esp+0x34], edx
        c.eax = R32(c.eax + 0x854u);  // 00666CAA mov eax, [eax+0x854]
        c.ecx = c.esp + 0x38u;  // 00666CB0 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 00666CB4 push ecx
        c.edx = c.esp + 0x30u;  // 00666CB5 lea edx, [esp+0x30]
        Push(c, c.edx);  // 00666CB9 push edx
        Push(c, c.eax);  // 00666CBA push eax
        CallAt(c, R32(0x9226F8u), 0x00666CC1);  // 00666CBB call [0x009226F8]
        c.esp = c.esp + 0x20u;  // 00666CC1 add esp, 0x20
    }
    c.eax = R32(0x921F4Cu);  // 00666CC4 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x900u);  // 00666CC9 mov eax, [eax+0x900]
    Push(c, c.eax);  // 00666CCF push eax
    CallAt(c, R32(0x922210u), 0x00666CD6);  // 00666CD0 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00666CD6 add esp, 0x04
    if (c.eax == 0) goto loc_00666DCB;  // 00666CDB jz 0x00666DCB
    Push(c, 0x82DDA8u);  // 00666CE1 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00666CE6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00666CEF);  // 00666CEA call 0x0011EB50
    c.ebx = 0x7u;  // 00666CEF mov ebx, 0x07
    Push(c, 0x813B50u);  // 00666CF4 push 0x813B50
    c.ecx = c.esp + 0x18u;  // 00666CF9 lea ecx, [esp+0x18]
    W32(c.esp + 0x84u, c.ebx);  // 00666CFD mov [esp+0x84], ebx
    CallAt(c, 0x0011EB50, 0x00666D09);  // 00666D04 call 0x0011EB50
    Push(c, 0x0u);  // 00666D09 push 0x00
    Push(c, 0x0u);  // 00666D0B push 0x00
    c.ecx = c.esp + 0x18u;  // 00666D0D lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00666D11 push ecx
    c.edx = c.esp + 0x20u;  // 00666D12 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00666D16 push edx
    W8(c.esp + 0x90u, uint8_t(0x8u));  // 00666D17 mov byte ptr [esp+0x90], 0x08
    CallAt(c, R32(0x9221CCu), 0x00666D25);  // 00666D1F call [0x009221CC]
    c.esi = c.eax;  // 00666D25 mov esi, eax
    c.esp = c.esp + 0x10u;  // 00666D27 add esp, 0x10
    if (c.esi == c.ebp) {  // 00666D2C jnz 0x00666D30
        c.esi = 0u;  // 00666D2E xor esi, esi
    }
    c.ecx = c.esp + 0x14u;  // 00666D30 lea ecx, [esp+0x14]
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 00666D34 mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011D640, 0x00666D40);  // 00666D3B call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00666D40 lea ecx, [esp+0x10]
    W32(c.esp + 0x80u, c.ebp);  // 00666D44 mov [esp+0x80], ebp
    CallAt(c, 0x0011D640, 0x00666D50);  // 00666D4B call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 00666D50 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x900u);  // 00666D55 mov eax, [eax+0x900]
    Push(c, c.edi);  // 00666D5B push edi
    Push(c, c.eax);  // 00666D5C push eax
    CallAt(c, R32(0x922530u), 0x00666D63);  // 00666D5D call [0x00922530]
    c.esp = c.esp + 0x8u;  // 00666D63 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00666DCB;  // 00666D68 jnz 0x00666DCB
    c.ecx = c.esp + 0x60u;  // 00666D6A lea ecx, [esp+0x60]
    Push(c, c.esi);  // 00666D6E push esi
    Push(c, c.ecx);  // 00666D6F push ecx
    CallAt(c, R32(0x922AC0u), 0x00666D76);  // 00666D70 call [0x00922AC0]
    c.edx = R32(c.eax);  // 00666D76 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 00666D78 mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 00666D7C mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 00666D7F mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00666D83 mov edx, [eax+0x08]
    c.eax = c.esp + 0x74u;  // 00666D86 lea eax, [esp+0x74]
    Push(c, c.esi);  // 00666D8A push esi
    Push(c, c.eax);  // 00666D8B push eax
    W32(c.esp + 0x48u, c.edx);  // 00666D8C mov [esp+0x48], edx
    CallAt(c, R32(0x922AB8u), 0x00666D96);  // 00666D90 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 00666D96 mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 00666D98 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00666D9C mov edx, [eax+0x04]
    W32(c.esp + 0x50u, c.edx);  // 00666D9F mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x8u);  // 00666DA3 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 00666DA6 push 0x01
    W32(c.esp + 0x58u, c.eax);  // 00666DA8 mov [esp+0x58], eax
    c.eax = R32(0x921F4Cu);  // 00666DAC mov eax, [0x00921F4C]
    c.ecx = c.esp + 0x44u;  // 00666DB1 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00666DB5 push ecx
    c.ecx = R32(c.eax + 0x900u);  // 00666DB6 mov ecx, [eax+0x900]
    c.edx = c.esp + 0x54u;  // 00666DBC lea edx, [esp+0x54]
    Push(c, c.edx);  // 00666DC0 push edx
    Push(c, c.ecx);  // 00666DC1 push ecx
    CallAt(c, R32(0x9226F8u), 0x00666DC8);  // 00666DC2 call [0x009226F8]
    c.esp = c.esp + 0x20u;  // 00666DC8 add esp, 0x20
loc_00666DCB:
    c.ecx = R32(c.esp + 0x78u);  // 00666DCB mov ecx, [esp+0x78]
    c.edi = Pop(c);  // 00666DCF pop edi
    c.esi = Pop(c);  // 00666DD0 pop esi
    c.ebp = Pop(c);  // 00666DD1 pop ebp
    c.ebx = Pop(c);  // 00666DD2 pop ebx
    W32(c.fs_base, c.ecx);  // 00666DD3 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x74u;  // 00666DDA add esp, 0x74
    return Ret(c);  // 00666DDD ret
}

// BroLvl_troina_StartFromCheckpointCvar (0068EB30): calls ScrCall_GScr_GetCvar ("checkpoint"), ScrCall_GScr_GetCvar ("skipto"), Scr_HashScriptString (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_RestorePlayerLoadout; sets to 1 the bytes +0x2C, +0x849, +0x849, +0x849, +0x849, +0x849, +0x849, +0x849 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_troina_StartFromCheckpointCvar(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0068EB30 push 0xFFFFFFFF
    Push(c, 0x35B377u);  // 0068EB32 push 0x35B377
    c.eax = R32(c.fs_base);  // 0068EB37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0068EB3D push eax
    W32(c.fs_base, c.esp);  // 0068EB3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0068EB45 sub esp, 0x10
    c.eax = c.esp + 0x4u;  // 0068EB48 lea eax, [esp+0x04]
    Push(c, 0x8353B8u);  // 0068EB4C push 0x8353B8
    Push(c, c.eax);  // 0068EB51 push eax
    CallAt(c, 0x0011A6B0, 0x0068EB57);  // 0068EB52 call 0x0011A6B0
    c.esp = c.esp + 0x8u;  // 0068EB57 add esp, 0x08
    c.ecx = R32(0x921F4Cu);  // 0068EB5A mov ecx, [0x00921F4C]
    W8(c.ecx + 0x849u, uint8_t(0x0u));  // 0068EB60 mov byte ptr [ecx+0x849], 0x00
    c.eax = R32(c.esp + 0x4u);  // 0068EB67 mov eax, [esp+0x04]
    ua = c.eax;
    W32(c.esp + 0x18u, 0x0u);  // 0068EB6D mov dword ptr [esp+0x18], 0x00
    if (ua == 0) {  // 0068EB75 jnz 0x0068EB97
        c.ecx = c.esp + 0x4u;  // 0068EB77 lea ecx, [esp+0x04]
        W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0068EB7B mov dword ptr [esp+0x18], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0068EB88);  // 0068EB83 call 0x0011D640
        c.ecx = R32(c.esp + 0x10u);  // 0068EB88 mov ecx, [esp+0x10]
        W32(c.fs_base, c.ecx);  // 0068EB8C mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x1Cu;  // 0068EB93 add esp, 0x1C
        return Ret(c);  // 0068EB96 ret
    }
    Push(c, c.esi);  // 0068EB97 push esi
    c.edx = c.esp + 0xCu;  // 0068EB98 lea edx, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 0068EB9C push 0x7F4CCC
    Push(c, c.edx);  // 0068EBA1 push edx
    CallAt(c, 0x0011A6B0, 0x0068EBA7);  // 0068EBA2 call 0x0011A6B0
    Push(c, c.eax);  // 0068EBA7 push eax
    c.eax = c.esp + 0x1Cu;  // 0068EBA8 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0068EBAC push eax
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 0068EBAD mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011D8B0, 0x0068EBB7);  // 0068EBB2 call 0x0011D8B0
    c.esi = R32(c.eax);  // 0068EBB7 mov esi, [eax]
    c.esp = c.esp + 0x10u;  // 0068EBB9 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0068EBBC lea ecx, [esp+0x0C]
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 0068EBC0 mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D640, 0x0068EBCA);  // 0068EBC5 call 0x0011D640
    if (c.esi <= 0xCD5336B2u) {  // 0068EBD0 jnbe 0x0068EC47
        if (c.esi != 0xCD5336B2u) {  // 0068EBD2 jz 0x0068EC35
            if (c.esi <= 0xAA66D6FBu) {  // 0068EBDA jnbe 0x0068EC1C
                if (c.esi == 0xAA66D6FBu) goto loc_0068EC71;  // 0068EBDC jz 0x0068EC71
                if (c.esi != 0xAA66D608u) {  // 0068EBE8 jz 0x0068EC07
                    if (c.esi != 0xAA66D60Bu) goto loc_0068EC5F;  // 0068EBF0 jnz 0x0068EC5F
                    c.ecx = R32(0x921F4Cu);  // 0068EBF2 mov ecx, [0x00921F4C]
                    W32(c.ecx + 0x91Cu, 0x8u);  // 0068EBF8 mov dword ptr [ecx+0x91C], 0x08
                    goto loc_0068ECA4;  // 0068EC02 jmp 0x0068ECA4
                }
                c.edx = R32(0x921F4Cu);  // 0068EC07 mov edx, [0x00921F4C]
                W32(c.edx + 0x91Cu, 0x7u);  // 0068EC0D mov dword ptr [edx+0x91C], 0x07
                goto loc_0068ECA4;  // 0068EC17 jmp 0x0068ECA4
            }
            if (c.esi != 0xCD5336B1u) goto loc_0068EC5F;  // 0068EC22 jnz 0x0068EC5F
            c.eax = R32(0x921F4Cu);  // 0068EC24 mov eax, [0x00921F4C]
            W32(c.eax + 0x91Cu, 0x1u);  // 0068EC29 mov dword ptr [eax+0x91C], 0x01
            goto loc_0068ECA4;  // 0068EC33 jmp 0x0068ECA4
        }
        c.ecx = R32(0x921F4Cu);  // 0068EC35 mov ecx, [0x00921F4C]
        W32(c.ecx + 0x91Cu, 0x2u);  // 0068EC3B mov dword ptr [ecx+0x91C], 0x02
        goto loc_0068ECA4;  // 0068EC45 jmp 0x0068ECA4
    }
    if (c.esi == 0xCD5336B3u) goto loc_0068EC94;  // 0068EC4D jz 0x0068EC94
    if (c.esi == 0xCD5336B4u) goto loc_0068EC82;  // 0068EC55 jz 0x0068EC82
    if (c.esi == 0xCD5336B8u) goto loc_0068EC71;  // 0068EC5D jz 0x0068EC71
loc_0068EC5F:
    c.edx = R32(0x921F4Cu);  // 0068EC5F mov edx, [0x00921F4C]
    W32(c.edx + 0x91Cu, 0x1u);  // 0068EC65 mov dword ptr [edx+0x91C], 0x01
    goto loc_0068ECA4;  // 0068EC6F jmp 0x0068ECA4
loc_0068EC71:
    c.eax = R32(0x921F4Cu);  // 0068EC71 mov eax, [0x00921F4C]
    W32(c.eax + 0x91Cu, 0x5u);  // 0068EC76 mov dword ptr [eax+0x91C], 0x05
    goto loc_0068ECA4;  // 0068EC80 jmp 0x0068ECA4
loc_0068EC82:
    c.ecx = R32(0x921F4Cu);  // 0068EC82 mov ecx, [0x00921F4C]
    W32(c.ecx + 0x91Cu, 0x4u);  // 0068EC88 mov dword ptr [ecx+0x91C], 0x04
    goto loc_0068ECA4;  // 0068EC92 jmp 0x0068ECA4
loc_0068EC94:
    c.edx = R32(0x921F4Cu);  // 0068EC94 mov edx, [0x00921F4C]
    W32(c.edx + 0x91Cu, 0x3u);  // 0068EC9A mov dword ptr [edx+0x91C], 0x03
loc_0068ECA4:
    c.eax = c.esp + 0x8u;  // 0068ECA4 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0068ECA8 push eax
    c.ecx = c.esp + 0x8u;  // 0068ECA9 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0068ECAD push ecx
    CallAt(c, 0x0011D8B0, 0x0068ECB3);  // 0068ECAE call 0x0011D8B0
    c.eax = R32(c.esp + 0xCu);  // 0068ECB3 mov eax, [esp+0x0C]
    c.esp = c.esp + 0x8u;  // 0068ECB7 add esp, 0x08
    if (c.eax != 0xE88A1B95u) goto loc_0068ED25;  // 0068ECBF jnz 0x0068ED25
    c.edx = R32(0x921F4Cu);  // 0068ECC1 mov edx, [0x00921F4C]
    W32(c.edx + 0x91Cu, 0x2u);  // 0068ECC7 mov dword ptr [edx+0x91C], 0x02
    c.eax = R32(0x921F4Cu);  // 0068ECD1 mov eax, [0x00921F4C]
    W8(c.eax + 0x849u, uint8_t(0x1u));  // 0068ECD6 mov byte ptr [eax+0x849], 0x01
    c.eax = R32(0x921F4Cu);  // 0068ECDD mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 0068ECE4 jz 0x0068ECEB
        c.eax = c.eax + 0x4u;  // 0068ECE6 add eax, 0x04
        goto loc_0068ECED;  // 0068ECE9 jmp 0x0068ECED
    }
    c.eax = 0u;  // 0068ECEB xor eax, eax
loc_0068ECED:
    c.esi = R32(c.eax);  // 0068ECED mov esi, [eax]
    Push(c, 0xCu);  // 0068ECEF push 0x0C
    CallAt(c, R32(0x922928u), 0x0068ECF7);  // 0068ECF1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0068ECF7 add esp, 0x04
    if (c.eax != 0) {  // 0068ECFC jz 0x0068ED10
        W32(c.eax, 0x7F5BA0u);  // 0068ECFE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x68DF50u);  // 0068ED04 mov dword ptr [eax+0x04], 0x68DF50
        W32(c.eax + 0x8u, c.esi);  // 0068ED0B mov [eax+0x08], esi
        goto loc_0068ED12;  // 0068ED0E jmp 0x0068ED12
    }
    c.eax = 0u;  // 0068ED10 xor eax, eax
loc_0068ED12:
    Push(c, 0x0u);  // 0068ED12 push 0x00
    Push(c, c.eax);  // 0068ED14 push eax
    Push(c, c.esi);  // 0068ED15 push esi
    Push(c, 0x0u);  // 0068ED16 push 0x00
    Push(c, 0x0u);  // 0068ED18 push 0x00
    Push(c, 0x0u);  // 0068ED1A push 0x00
    CallAt(c, R32(0x92216Cu), 0x0068ED22);  // 0068ED1C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0068ED22 add esp, 0x18
loc_0068ED25:
    if (R32(c.esp + 0x4u) != 0xE88A1B96u) goto loc_0068ED94;  // 0068ED2D jnz 0x0068ED94
    c.ecx = R32(0x921F4Cu);  // 0068ED2F mov ecx, [0x00921F4C]
    W8(c.ecx + 0x849u, uint8_t(0x1u));  // 0068ED35 mov byte ptr [ecx+0x849], 0x01
    c.edx = R32(0x921F4Cu);  // 0068ED3C mov edx, [0x00921F4C]
    W32(c.edx + 0x91Cu, 0x3u);  // 0068ED42 mov dword ptr [edx+0x91C], 0x03
    c.eax = R32(0x921F4Cu);  // 0068ED4C mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 0068ED53 jz 0x0068ED5A
        c.eax = c.eax + 0x4u;  // 0068ED55 add eax, 0x04
        goto loc_0068ED5C;  // 0068ED58 jmp 0x0068ED5C
    }
    c.eax = 0u;  // 0068ED5A xor eax, eax
loc_0068ED5C:
    c.esi = R32(c.eax);  // 0068ED5C mov esi, [eax]
    Push(c, 0xCu);  // 0068ED5E push 0x0C
    CallAt(c, R32(0x922928u), 0x0068ED66);  // 0068ED60 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0068ED66 add esp, 0x04
    if (c.eax != 0) {  // 0068ED6B jz 0x0068ED7F
        W32(c.eax, 0x7F5BA0u);  // 0068ED6D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x68D6B0u);  // 0068ED73 mov dword ptr [eax+0x04], 0x68D6B0
        W32(c.eax + 0x8u, c.esi);  // 0068ED7A mov [eax+0x08], esi
        goto loc_0068ED81;  // 0068ED7D jmp 0x0068ED81
    }
    c.eax = 0u;  // 0068ED7F xor eax, eax
loc_0068ED81:
    Push(c, 0x0u);  // 0068ED81 push 0x00
    Push(c, c.eax);  // 0068ED83 push eax
    Push(c, c.esi);  // 0068ED84 push esi
    Push(c, 0x0u);  // 0068ED85 push 0x00
    Push(c, 0x0u);  // 0068ED87 push 0x00
    Push(c, 0x0u);  // 0068ED89 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0068ED91);  // 0068ED8B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0068ED91 add esp, 0x18
loc_0068ED94:
    if (R32(c.esp + 0x4u) != 0xE88A1B97u) goto loc_0068EE02;  // 0068ED9C jnz 0x0068EE02
    c.eax = R32(0x921F4Cu);  // 0068ED9E mov eax, [0x00921F4C]
    W8(c.eax + 0x849u, uint8_t(0x1u));  // 0068EDA3 mov byte ptr [eax+0x849], 0x01
    c.ecx = R32(0x921F4Cu);  // 0068EDAA mov ecx, [0x00921F4C]
    W32(c.ecx + 0x91Cu, 0x4u);  // 0068EDB0 mov dword ptr [ecx+0x91C], 0x04
    c.eax = R32(0x921F4Cu);  // 0068EDBA mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 0068EDC1 jz 0x0068EDC8
        c.eax = c.eax + 0x4u;  // 0068EDC3 add eax, 0x04
        goto loc_0068EDCA;  // 0068EDC6 jmp 0x0068EDCA
    }
    c.eax = 0u;  // 0068EDC8 xor eax, eax
loc_0068EDCA:
    c.esi = R32(c.eax);  // 0068EDCA mov esi, [eax]
    Push(c, 0xCu);  // 0068EDCC push 0x0C
    CallAt(c, R32(0x922928u), 0x0068EDD4);  // 0068EDCE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0068EDD4 add esp, 0x04
    if (c.eax != 0) {  // 0068EDD9 jz 0x0068EDED
        W32(c.eax, 0x7F5BA0u);  // 0068EDDB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x68A0B0u);  // 0068EDE1 mov dword ptr [eax+0x04], 0x68A0B0
        W32(c.eax + 0x8u, c.esi);  // 0068EDE8 mov [eax+0x08], esi
        goto loc_0068EDEF;  // 0068EDEB jmp 0x0068EDEF
    }
    c.eax = 0u;  // 0068EDED xor eax, eax
loc_0068EDEF:
    Push(c, 0x0u);  // 0068EDEF push 0x00
    Push(c, c.eax);  // 0068EDF1 push eax
    Push(c, c.esi);  // 0068EDF2 push esi
    Push(c, 0x0u);  // 0068EDF3 push 0x00
    Push(c, 0x0u);  // 0068EDF5 push 0x00
    Push(c, 0x0u);  // 0068EDF7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0068EDFF);  // 0068EDF9 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0068EDFF add esp, 0x18
loc_0068EE02:
    if (R32(c.esp + 0x4u) != 0xE88A1B90u) goto loc_0068EE70;  // 0068EE0A jnz 0x0068EE70
    c.edx = R32(0x921F4Cu);  // 0068EE0C mov edx, [0x00921F4C]
    W8(c.edx + 0x849u, uint8_t(0x1u));  // 0068EE12 mov byte ptr [edx+0x849], 0x01
    c.eax = R32(0x921F4Cu);  // 0068EE19 mov eax, [0x00921F4C]
    W32(c.eax + 0x91Cu, 0x5u);  // 0068EE1E mov dword ptr [eax+0x91C], 0x05
    c.eax = R32(0x921F4Cu);  // 0068EE28 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 0068EE2F jz 0x0068EE36
        c.eax = c.eax + 0x4u;  // 0068EE31 add eax, 0x04
        goto loc_0068EE38;  // 0068EE34 jmp 0x0068EE38
    }
    c.eax = 0u;  // 0068EE36 xor eax, eax
loc_0068EE38:
    c.esi = R32(c.eax);  // 0068EE38 mov esi, [eax]
    Push(c, 0xCu);  // 0068EE3A push 0x0C
    CallAt(c, R32(0x922928u), 0x0068EE42);  // 0068EE3C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0068EE42 add esp, 0x04
    if (c.eax != 0) {  // 0068EE47 jz 0x0068EE5B
        W32(c.eax, 0x7F5BA0u);  // 0068EE49 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6893D0u);  // 0068EE4F mov dword ptr [eax+0x04], 0x6893D0
        W32(c.eax + 0x8u, c.esi);  // 0068EE56 mov [eax+0x08], esi
        goto loc_0068EE5D;  // 0068EE59 jmp 0x0068EE5D
    }
    c.eax = 0u;  // 0068EE5B xor eax, eax
loc_0068EE5D:
    Push(c, 0x0u);  // 0068EE5D push 0x00
    Push(c, c.eax);  // 0068EE5F push eax
    Push(c, c.esi);  // 0068EE60 push esi
    Push(c, 0x0u);  // 0068EE61 push 0x00
    Push(c, 0x0u);  // 0068EE63 push 0x00
    Push(c, 0x0u);  // 0068EE65 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0068EE6D);  // 0068EE67 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0068EE6D add esp, 0x18
loc_0068EE70:
    if (R32(c.esp + 0x4u) != 0xE88A1B91u) goto loc_0068EEDF;  // 0068EE78 jnz 0x0068EEDF
    c.ecx = R32(0x921F4Cu);  // 0068EE7A mov ecx, [0x00921F4C]
    W8(c.ecx + 0x849u, uint8_t(0x1u));  // 0068EE80 mov byte ptr [ecx+0x849], 0x01
    c.edx = R32(0x921F4Cu);  // 0068EE87 mov edx, [0x00921F4C]
    W32(c.edx + 0x91Cu, 0x5u);  // 0068EE8D mov dword ptr [edx+0x91C], 0x05
    c.eax = R32(0x921F4Cu);  // 0068EE97 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 0068EE9E jz 0x0068EEA5
        c.eax = c.eax + 0x4u;  // 0068EEA0 add eax, 0x04
        goto loc_0068EEA7;  // 0068EEA3 jmp 0x0068EEA7
    }
    c.eax = 0u;  // 0068EEA5 xor eax, eax
loc_0068EEA7:
    c.esi = R32(c.eax);  // 0068EEA7 mov esi, [eax]
    Push(c, 0xCu);  // 0068EEA9 push 0x0C
    CallAt(c, R32(0x922928u), 0x0068EEB1);  // 0068EEAB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0068EEB1 add esp, 0x04
    if (c.eax != 0) {  // 0068EEB6 jz 0x0068EECA
        W32(c.eax, 0x7F5BA0u);  // 0068EEB8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x688C10u);  // 0068EEBE mov dword ptr [eax+0x04], 0x688C10
        W32(c.eax + 0x8u, c.esi);  // 0068EEC5 mov [eax+0x08], esi
        goto loc_0068EECC;  // 0068EEC8 jmp 0x0068EECC
    }
    c.eax = 0u;  // 0068EECA xor eax, eax
loc_0068EECC:
    Push(c, 0x0u);  // 0068EECC push 0x00
    Push(c, c.eax);  // 0068EECE push eax
    Push(c, c.esi);  // 0068EECF push esi
    Push(c, 0x0u);  // 0068EED0 push 0x00
    Push(c, 0x0u);  // 0068EED2 push 0x00
    Push(c, 0x0u);  // 0068EED4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0068EEDC);  // 0068EED6 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0068EEDC add esp, 0x18
loc_0068EEDF:
    if (R32(c.esp + 0x4u) != 0xE88A1B92u) goto loc_0068EF4D;  // 0068EEE7 jnz 0x0068EF4D
    c.eax = R32(0x921F4Cu);  // 0068EEE9 mov eax, [0x00921F4C]
    W8(c.eax + 0x849u, uint8_t(0x1u));  // 0068EEEE mov byte ptr [eax+0x849], 0x01
    c.ecx = R32(0x921F4Cu);  // 0068EEF5 mov ecx, [0x00921F4C]
    W32(c.ecx + 0x91Cu, 0x7u);  // 0068EEFB mov dword ptr [ecx+0x91C], 0x07
    c.eax = R32(0x921F4Cu);  // 0068EF05 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 0068EF0C jz 0x0068EF13
        c.eax = c.eax + 0x4u;  // 0068EF0E add eax, 0x04
        goto loc_0068EF15;  // 0068EF11 jmp 0x0068EF15
    }
    c.eax = 0u;  // 0068EF13 xor eax, eax
loc_0068EF15:
    c.esi = R32(c.eax);  // 0068EF15 mov esi, [eax]
    Push(c, 0xCu);  // 0068EF17 push 0x0C
    CallAt(c, R32(0x922928u), 0x0068EF1F);  // 0068EF19 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0068EF1F add esp, 0x04
    if (c.eax != 0) {  // 0068EF24 jz 0x0068EF38
        W32(c.eax, 0x7F5BA0u);  // 0068EF26 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x686D60u);  // 0068EF2C mov dword ptr [eax+0x04], 0x686D60
        W32(c.eax + 0x8u, c.esi);  // 0068EF33 mov [eax+0x08], esi
        goto loc_0068EF3A;  // 0068EF36 jmp 0x0068EF3A
    }
    c.eax = 0u;  // 0068EF38 xor eax, eax
loc_0068EF3A:
    Push(c, 0x0u);  // 0068EF3A push 0x00
    Push(c, c.eax);  // 0068EF3C push eax
    Push(c, c.esi);  // 0068EF3D push esi
    Push(c, 0x0u);  // 0068EF3E push 0x00
    Push(c, 0x0u);  // 0068EF40 push 0x00
    Push(c, 0x0u);  // 0068EF42 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0068EF4A);  // 0068EF44 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0068EF4A add esp, 0x18
loc_0068EF4D:
    if (R32(c.esp + 0x4u) != 0xE88A1B93u) goto loc_0068EFBB;  // 0068EF55 jnz 0x0068EFBB
    c.edx = R32(0x921F4Cu);  // 0068EF57 mov edx, [0x00921F4C]
    W8(c.edx + 0x849u, uint8_t(0x1u));  // 0068EF5D mov byte ptr [edx+0x849], 0x01
    c.eax = R32(0x921F4Cu);  // 0068EF64 mov eax, [0x00921F4C]
    W32(c.eax + 0x91Cu, 0x8u);  // 0068EF69 mov dword ptr [eax+0x91C], 0x08
    c.eax = R32(0x921F4Cu);  // 0068EF73 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 0068EF7A jz 0x0068EF81
        c.eax = c.eax + 0x4u;  // 0068EF7C add eax, 0x04
        goto loc_0068EF83;  // 0068EF7F jmp 0x0068EF83
    }
    c.eax = 0u;  // 0068EF81 xor eax, eax
loc_0068EF83:
    c.esi = R32(c.eax);  // 0068EF83 mov esi, [eax]
    Push(c, 0xCu);  // 0068EF85 push 0x0C
    CallAt(c, R32(0x922928u), 0x0068EF8D);  // 0068EF87 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0068EF8D add esp, 0x04
    if (c.eax != 0) {  // 0068EF92 jz 0x0068EFA6
        W32(c.eax, 0x7F5BA0u);  // 0068EF94 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x686230u);  // 0068EF9A mov dword ptr [eax+0x04], 0x686230
        W32(c.eax + 0x8u, c.esi);  // 0068EFA1 mov [eax+0x08], esi
        goto loc_0068EFA8;  // 0068EFA4 jmp 0x0068EFA8
    }
    c.eax = 0u;  // 0068EFA6 xor eax, eax
loc_0068EFA8:
    Push(c, 0x0u);  // 0068EFA8 push 0x00
    Push(c, c.eax);  // 0068EFAA push eax
    Push(c, c.esi);  // 0068EFAB push esi
    Push(c, 0x0u);  // 0068EFAC push 0x00
    Push(c, 0x0u);  // 0068EFAE push 0x00
    Push(c, 0x0u);  // 0068EFB0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0068EFB8);  // 0068EFB2 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0068EFB8 add esp, 0x18
loc_0068EFBB:
    CallAt(c, R32(0x922324u), 0x0068EFC1);  // 0068EFBB call [0x00922324]
    c.ecx = c.esp + 0x8u;  // 0068EFC1 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0068EFC5 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0068EFD2);  // 0068EFCD call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 0068EFD2 mov ecx, [esp+0x14]
    c.esi = Pop(c);  // 0068EFD6 pop esi
    W32(c.fs_base, c.ecx);  // 0068EFD7 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 0068EFDE add esp, 0x1C
    return Ret(c);  // 0068EFE1 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006669A0) { decomp::BroLvl_troina_Ev5MortarHouse(ctx); }
DECOMP_FUNC(0068EB30) { decomp::BroLvl_troina_StartFromCheckpointCvar(ctx); }
