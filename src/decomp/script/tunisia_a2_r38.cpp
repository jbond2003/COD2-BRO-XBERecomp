// script / TUNISIA mission section, agent 2 round 38: tunisia level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// Bro_tunisia_utility__CommendPlayer (004B8A80): calls Scr_HashName ("tunisia_utility::CommendPlayer"), the script interface's GScr_GetEntVar, Scr_Wait, the script interface's Scr_RandomInt, the script interface's GScr_PlaySoundWithNotify ("TUN_ADDL01_TAN_Niceshot"), the script interface's GScr_PlaySoundWithNotify ("TUN_ADDL02_TAN_Yougotim"), the script interface's GScr_PlaySoundWithNotify ("TUN_ADDL03_TAN_Waytogo"), the script interface's GScr_PlaySoundWithNotify ("TUN_ADDL04_TAN_Niceone"), the script interface's GScr_PlaySoundWithNotify ("TUN_ADDL05_TAN_Gotim"), the script interface's GScr_PlaySoundWithNotify ("TUN_ADDL06_TAN_Nice"); in an SEH frame, its script strings released
void Bro_tunisia_utility__CommendPlayer(X86Context& c) {
    c.eax = R32(c.fs_base);  // 004B8A80 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004B8A86 push 0xFFFFFFFF
    Push(c, 0x343A16u);  // 004B8A88 push 0x343A16
    Push(c, c.eax);  // 004B8A8D push eax
    W32(c.fs_base, c.esp);  // 004B8A8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 004B8A95 sub esp, 0x18
    c.eax = c.esp + 0x14u;  // 004B8A98 lea eax, [esp+0x14]
    Push(c, 0x7FD610u);  // 004B8A9C push 0x7FD610
    Push(c, c.eax);  // 004B8AA1 push eax
    CallAt(c, 0x0011D890, 0x004B8AA7);  // 004B8AA2 call 0x0011D890
    c.eax = R32(c.eax);  // 004B8AA7 mov eax, [eax]
    c.ecx = R32(c.esp + 0x30u);  // 004B8AA9 mov ecx, [esp+0x30]
    Push(c, c.eax);  // 004B8AAD push eax
    Push(c, 0x6730AE8u);  // 004B8AAE push 0x6730AE8
    Push(c, c.ecx);  // 004B8AB3 push ecx
    CallAt(c, R32(0x9221C0u), 0x004B8ABA);  // 004B8AB4 call [0x009221C0]
    c.eax = R32(c.esp + 0x40u);  // 004B8ABA mov eax, [esp+0x40]
    c.ecx = R32(0x921D88u);  // 004B8ABE mov ecx, [0x00921D88]
    c.esp = c.esp + 0x14u;  // 004B8AC4 add esp, 0x14
    if (c.eax != c.ecx) {  // 004B8AC9 jz 0x004B8ADD
        c.edx = R32(0x921D6Cu);  // 004B8ACB mov edx, [0x00921D6C]
        if (c.eax != R32(c.edx + 0x6ECu)) goto loc_004B8C43;  // 004B8AD7 jnz 0x004B8C43
    }
    Push(c, 0x3F000000u);  // 004B8ADD push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004B8AE7);  // 004B8AE2 call 0x0011E4F0
    Push(c, 0x8u);  // 004B8AE7 push 0x08
    CallAt(c, R32(0x92222Cu), 0x004B8AEF);  // 004B8AE9 call [0x0092222C]
    c.esp = c.esp + 0x8u;  // 004B8AEF add esp, 0x08
    if (c.eax > 0x5u) goto loc_004B8C43;  // 004B8AF5 jnbe 0x004B8C43
    switch (R32(c.eax * 4 + 0x4B8C54u)) {  // 004B8AFB jmp [eax*4+0x4B8C54]
    case 0x4B8B02u: goto loc_004B8B02;
    case 0x4B8B37u: goto loc_004B8B37;
    case 0x4B8B6Bu: goto loc_004B8B6B;
    case 0x4B8BA0u: goto loc_004B8BA0;
    case 0x4B8BD2u: goto loc_004B8BD2;
    case 0x4B8C03u: goto loc_004B8C03;
    default: return Jump(c, R32(c.eax * 4 + 0x4B8C54u));
    }
loc_004B8B02:
    Push(c, 0x7FD5F8u);  // 004B8B02 push 0x7FD5F8
    c.ecx = c.esp + 0x30u;  // 004B8B07 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x004B8B10);  // 004B8B0B call 0x0011EB50
    c.ecx = R32(0x921D88u);  // 004B8B10 mov ecx, [0x00921D88]
    Push(c, 0x0u);  // 004B8B16 push 0x00
    Push(c, 0x0u);  // 004B8B18 push 0x00
    c.eax = c.esp + 0x34u;  // 004B8B1A lea eax, [esp+0x34]
    Push(c, c.eax);  // 004B8B1E push eax
    Push(c, c.ecx);  // 004B8B1F push ecx
    W32(c.esp + 0x30u, 0x0u);  // 004B8B20 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x92220Cu), 0x004B8B2E);  // 004B8B28 call [0x0092220C]
    c.ecx = c.esp + 0x3Cu;  // 004B8B2E lea ecx, [esp+0x3C]
    goto loc_004B8C33;  // 004B8B32 jmp 0x004B8C33
loc_004B8B37:
    Push(c, 0x7FD5E0u);  // 004B8B37 push 0x7FD5E0
    c.ecx = c.esp + 0x4u;  // 004B8B3C lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x004B8B45);  // 004B8B40 call 0x0011EB50
    c.eax = R32(0x921D88u);  // 004B8B45 mov eax, [0x00921D88]
    Push(c, 0x0u);  // 004B8B4A push 0x00
    Push(c, 0x0u);  // 004B8B4C push 0x00
    c.edx = c.esp + 0x8u;  // 004B8B4E lea edx, [esp+0x08]
    Push(c, c.edx);  // 004B8B52 push edx
    Push(c, c.eax);  // 004B8B53 push eax
    W32(c.esp + 0x30u, 0x1u);  // 004B8B54 mov dword ptr [esp+0x30], 0x01
    CallAt(c, R32(0x92220Cu), 0x004B8B62);  // 004B8B5C call [0x0092220C]
    c.ecx = c.esp + 0x10u;  // 004B8B62 lea ecx, [esp+0x10]
    goto loc_004B8C33;  // 004B8B66 jmp 0x004B8C33
loc_004B8B6B:
    Push(c, 0x7FD5C8u);  // 004B8B6B push 0x7FD5C8
    c.ecx = c.esp + 0x8u;  // 004B8B70 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004B8B79);  // 004B8B74 call 0x0011EB50
    c.edx = R32(0x921D88u);  // 004B8B79 mov edx, [0x00921D88]
    Push(c, 0x0u);  // 004B8B7F push 0x00
    Push(c, 0x0u);  // 004B8B81 push 0x00
    c.ecx = c.esp + 0xCu;  // 004B8B83 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004B8B87 push ecx
    Push(c, c.edx);  // 004B8B88 push edx
    W32(c.esp + 0x30u, 0x2u);  // 004B8B89 mov dword ptr [esp+0x30], 0x02
    CallAt(c, R32(0x92220Cu), 0x004B8B97);  // 004B8B91 call [0x0092220C]
    c.ecx = c.esp + 0x14u;  // 004B8B97 lea ecx, [esp+0x14]
    goto loc_004B8C33;  // 004B8B9B jmp 0x004B8C33
loc_004B8BA0:
    Push(c, 0x7FD5B0u);  // 004B8BA0 push 0x7FD5B0
    c.ecx = c.esp + 0xCu;  // 004B8BA5 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004B8BAE);  // 004B8BA9 call 0x0011EB50
    c.ecx = R32(0x921D88u);  // 004B8BAE mov ecx, [0x00921D88]
    Push(c, 0x0u);  // 004B8BB4 push 0x00
    Push(c, 0x0u);  // 004B8BB6 push 0x00
    c.eax = c.esp + 0x10u;  // 004B8BB8 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004B8BBC push eax
    Push(c, c.ecx);  // 004B8BBD push ecx
    W32(c.esp + 0x30u, 0x3u);  // 004B8BBE mov dword ptr [esp+0x30], 0x03
    CallAt(c, R32(0x92220Cu), 0x004B8BCC);  // 004B8BC6 call [0x0092220C]
    c.ecx = c.esp + 0x18u;  // 004B8BCC lea ecx, [esp+0x18]
    goto loc_004B8C33;  // 004B8BD0 jmp 0x004B8C33
loc_004B8BD2:
    Push(c, 0x7FD598u);  // 004B8BD2 push 0x7FD598
    c.ecx = c.esp + 0x10u;  // 004B8BD7 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004B8BE0);  // 004B8BDB call 0x0011EB50
    c.eax = R32(0x921D88u);  // 004B8BE0 mov eax, [0x00921D88]
    Push(c, 0x0u);  // 004B8BE5 push 0x00
    Push(c, 0x0u);  // 004B8BE7 push 0x00
    c.edx = c.esp + 0x14u;  // 004B8BE9 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004B8BED push edx
    Push(c, c.eax);  // 004B8BEE push eax
    W32(c.esp + 0x30u, 0x4u);  // 004B8BEF mov dword ptr [esp+0x30], 0x04
    CallAt(c, R32(0x92220Cu), 0x004B8BFD);  // 004B8BF7 call [0x0092220C]
    c.ecx = c.esp + 0x1Cu;  // 004B8BFD lea ecx, [esp+0x1C]
    goto loc_004B8C33;  // 004B8C01 jmp 0x004B8C33
loc_004B8C03:
    Push(c, 0x7FD584u);  // 004B8C03 push 0x7FD584
    c.ecx = c.esp + 0x14u;  // 004B8C08 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004B8C11);  // 004B8C0C call 0x0011EB50
    c.edx = R32(0x921D88u);  // 004B8C11 mov edx, [0x00921D88]
    Push(c, 0x0u);  // 004B8C17 push 0x00
    Push(c, 0x0u);  // 004B8C19 push 0x00
    c.ecx = c.esp + 0x18u;  // 004B8C1B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004B8C1F push ecx
    Push(c, c.edx);  // 004B8C20 push edx
    W32(c.esp + 0x30u, 0x5u);  // 004B8C21 mov dword ptr [esp+0x30], 0x05
    CallAt(c, R32(0x92220Cu), 0x004B8C2F);  // 004B8C29 call [0x0092220C]
    c.ecx = c.esp + 0x20u;  // 004B8C2F lea ecx, [esp+0x20]
loc_004B8C33:
    c.esp = c.esp + 0x10u;  // 004B8C33 add esp, 0x10
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 004B8C36 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B8C43);  // 004B8C3E call 0x0011D640
loc_004B8C43:
    c.ecx = R32(c.esp + 0x18u);  // 004B8C43 mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 004B8C47 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x24u;  // 004B8C4E add esp, 0x24
    return Ret(c);  // 004B8C51 ret
}

// BroLvl_tunisia_Bro_tunisia2__DestroyTruck_ScrEnt_GetTarget_event5_truckguy1 (004BD240): calls Bro_tunisia2__DestroyTruck, ScrCall_ScrEnt_GetTarget, the script interface's GScr_GetEntArray, the script interface's GScr_GetEntArray ("event5_truckguy1"), the script interface's ScrEnt_GetOrigin, BroLvl_tunisia_RunOn_4B84F0, the script interface's GScr_GetEntArray ("event5_truckguy2"), the script interface's ScrEnt_GetOrigin, BroLvl_tunisia_RunOn_4B84F0; in an SEH frame, its script strings released
void BroLvl_tunisia_Bro_tunisia2__DestroyTruck_ScrEnt_GetTarget_event5_truckguy1(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004BD240 push 0xFFFFFFFF
    Push(c, 0x343C46u);  // 004BD242 push 0x343C46
    c.eax = R32(c.fs_base);  // 004BD247 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004BD24D push eax
    W32(c.fs_base, c.esp);  // 004BD24E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 004BD255 sub esp, 0x1C
    Push(c, c.esi);  // 004BD258 push esi
    Push(c, c.edi);  // 004BD259 push edi
    Push(c, c.ecx);  // 004BD25A push ecx
    c.ecx = R32(c.esp + 0x38u);  // 004BD25B mov ecx, [esp+0x38]
    c.eax = c.esp;  // 004BD25F mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004BD261 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 004BD265 mov [eax], ecx
    CallAt(c, 0x004B51A0, 0x004BD26C);  // 004BD267 call 0x004B51A0
    c.esp = c.esp + 0x4u;  // 004BD26C add esp, 0x04
    c.edx = c.esp + 0x8u;  // 004BD26F lea edx, [esp+0x08]
    Push(c, c.edx);  // 004BD273 push edx
    c.ecx = c.esp + 0x38u;  // 004BD274 lea ecx, [esp+0x38]
    CallAt(c, 0x00119E50, 0x004BD27D);  // 004BD278 call 0x00119E50
    Push(c, 0x0u);  // 004BD27D push 0x00
    Push(c, 0x0u);  // 004BD27F push 0x00
    Push(c, 0x0u);  // 004BD281 push 0x00
    Push(c, 0xD786B4Cu);  // 004BD283 push 0xD786B4C
    Push(c, c.eax);  // 004BD288 push eax
    W32(c.esp + 0x40u, 0x0u);  // 004BD289 mov dword ptr [esp+0x40], 0x00
    CallAt(c, R32(0x9221C4u), 0x004BD297);  // 004BD291 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004BD297 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 004BD29A lea ecx, [esp+0x08]
    c.edi = c.eax;  // 004BD29E mov edi, eax
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 004BD2A0 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004BD2AD);  // 004BD2A8 call 0x0011D640
    Push(c, 0x7FDD60u);  // 004BD2AD push 0x7FDD60
    c.ecx = c.esp + 0x38u;  // 004BD2B2 lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x004BD2BB);  // 004BD2B6 call 0x0011EB50
    Push(c, 0x0u);  // 004BD2BB push 0x00
    Push(c, 0x0u);  // 004BD2BD push 0x00
    Push(c, 0x0u);  // 004BD2BF push 0x00
    c.eax = c.esp + 0x40u;  // 004BD2C1 lea eax, [esp+0x40]
    Push(c, 0xD786B4Cu);  // 004BD2C5 push 0xD786B4C
    Push(c, c.eax);  // 004BD2CA push eax
    W32(c.esp + 0x40u, 0x1u);  // 004BD2CB mov dword ptr [esp+0x40], 0x01
    CallAt(c, R32(0x9221C4u), 0x004BD2D9);  // 004BD2D3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004BD2D9 add esp, 0x14
    c.ecx = c.esp + 0x34u;  // 004BD2DC lea ecx, [esp+0x34]
    c.esi = c.eax;  // 004BD2E0 mov esi, eax
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 004BD2E2 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004BD2EF);  // 004BD2EA call 0x0011D640
    Push(c, c.esi);  // 004BD2EF push esi
    CallAt(c, R32(0x922214u), 0x004BD2F6);  // 004BD2F0 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BD2F6 add esp, 0x04
    if (c.eax != 0) {  // 004BD2FB jz 0x004BD32D
        c.ecx = c.esp + 0xCu;  // 004BD2FD lea ecx, [esp+0x0C]
        Push(c, c.edi);  // 004BD301 push edi
        Push(c, c.ecx);  // 004BD302 push ecx
        CallAt(c, R32(0x922B20u), 0x004BD309);  // 004BD303 call [0x00922B20]
        Push(c, c.ecx);  // 004BD309 push ecx
        c.ecx = R32(c.eax);  // 004BD30A mov ecx, [eax]
        c.edx = c.esp;  // 004BD30C mov edx, esp
        W32(c.edx, c.ecx);  // 004BD30E mov [edx], ecx
        c.ecx = R32(c.eax + 0x4u);  // 004BD310 mov ecx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 004BD313 mov eax, [eax+0x08]
        W32(c.edx + 0x4u, c.ecx);  // 004BD316 mov [edx+0x04], ecx
        Push(c, c.ecx);  // 004BD319 push ecx
        W32(c.edx + 0x8u, c.eax);  // 004BD31A mov [edx+0x08], eax
        c.eax = c.esp;  // 004BD31D mov eax, esp
        W32(c.esp + 0x44u, c.esp);  // 004BD31F mov [esp+0x44], esp
        W32(c.eax, c.esi);  // 004BD323 mov [eax], esi
        CallAt(c, 0x004B84F0, 0x004BD32A);  // 004BD325 call 0x004B84F0
        c.esp = c.esp + 0x10u;  // 004BD32A add esp, 0x10
    }
    Push(c, 0x7FDD4Cu);  // 004BD32D push 0x7FDD4C
    c.ecx = c.esp + 0x38u;  // 004BD332 lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x004BD33B);  // 004BD336 call 0x0011EB50
    Push(c, 0x0u);  // 004BD33B push 0x00
    Push(c, 0x0u);  // 004BD33D push 0x00
    Push(c, 0x0u);  // 004BD33F push 0x00
    c.ecx = c.esp + 0x40u;  // 004BD341 lea ecx, [esp+0x40]
    Push(c, 0xD786B4Cu);  // 004BD345 push 0xD786B4C
    Push(c, c.ecx);  // 004BD34A push ecx
    W32(c.esp + 0x40u, 0x2u);  // 004BD34B mov dword ptr [esp+0x40], 0x02
    CallAt(c, R32(0x9221C4u), 0x004BD359);  // 004BD353 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004BD359 add esp, 0x14
    c.ecx = c.esp + 0x34u;  // 004BD35C lea ecx, [esp+0x34]
    c.esi = c.eax;  // 004BD360 mov esi, eax
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 004BD362 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004BD36F);  // 004BD36A call 0x0011D640
    Push(c, c.esi);  // 004BD36F push esi
    CallAt(c, R32(0x922214u), 0x004BD376);  // 004BD370 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BD376 add esp, 0x04
    if (c.eax != 0) {  // 004BD37B jz 0x004BD3AD
        c.edx = c.esp + 0x18u;  // 004BD37D lea edx, [esp+0x18]
        Push(c, c.edi);  // 004BD381 push edi
        Push(c, c.edx);  // 004BD382 push edx
        CallAt(c, R32(0x922B20u), 0x004BD389);  // 004BD383 call [0x00922B20]
        c.edx = R32(c.eax);  // 004BD389 mov edx, [eax]
        Push(c, c.ecx);  // 004BD38B push ecx
        c.ecx = c.esp;  // 004BD38C mov ecx, esp
        W32(c.ecx, c.edx);  // 004BD38E mov [ecx], edx
        c.edx = R32(c.eax + 0x4u);  // 004BD390 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 004BD393 mov eax, [eax+0x08]
        W32(c.ecx + 0x4u, c.edx);  // 004BD396 mov [ecx+0x04], edx
        Push(c, c.ecx);  // 004BD399 push ecx
        W32(c.ecx + 0x8u, c.eax);  // 004BD39A mov [ecx+0x08], eax
        c.eax = c.esp;  // 004BD39D mov eax, esp
        W32(c.esp + 0x44u, c.esp);  // 004BD39F mov [esp+0x44], esp
        W32(c.eax, c.esi);  // 004BD3A3 mov [eax], esi
        CallAt(c, 0x004B84F0, 0x004BD3AA);  // 004BD3A5 call 0x004B84F0
        c.esp = c.esp + 0x10u;  // 004BD3AA add esp, 0x10
    }
    c.ecx = R32(c.esp + 0x24u);  // 004BD3AD mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 004BD3B1 pop edi
    W32(c.fs_base, c.ecx);  // 004BD3B2 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004BD3B9 pop esi
    c.esp = c.esp + 0x28u;  // 004BD3BA add esp, 0x28
    return Ret(c);  // 004BD3BD ret
}

// BroLvl_tunisia_DynArray_Resize_IsAlive_stopthink (004BFC98): calls DynArray_Resize (2 times), the script interface's GScr_IsAlive, Scr_Wait, the script interface's Scr_QueueNotify, the script interface's BroLvl_prologue_VarsD_Set (2 times), the script interface's Scr_QueueNotify, the script interface's GScr_IsAlive, Scr_HashName ("stopthink"), the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0x3F800000, 0x4BEBE305, 0x37FF641A, 0xAD36D16D); in an SEH frame, its script strings released
void BroLvl_tunisia_DynArray_Resize_IsAlive_stopthink(X86Context& c) {
    c.esp = c.esp;  // 004BFC98 lea esp, [esp]
loc_004BFCA0:
    c.esi = R32(0x921D6Cu);  // 004BFCA0 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x8D0u);  // 004BFCA6 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004BFCAC add esi, 0x8C8
    c.edi = 0x1u;  // 004BFCB2 mov edi, 0x01
    if (c.eax <= c.edi) {  // 004BFCB9 jnbe 0x004BFCC6
        Push(c, 0x5u);  // 004BFCBB push 0x05
        Push(c, 0x2u);  // 004BFCBD push 0x02
        c.ecx = c.esi;  // 004BFCBF mov ecx, esi
        CallAt(c, 0x00015A90, 0x004BFCC6);  // 004BFCC1 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004BFCC6 mov eax, [esi]
    c.ecx = R32(c.eax + 0x4u);  // 004BFCC8 mov ecx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 004BFCCB add eax, 0x04
    Push(c, c.ecx);  // 004BFCCE push ecx
    CallAt(c, R32(0x922214u), 0x004BFCD5);  // 004BFCCF call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BFCD5 add esp, 0x04
    if (c.eax == 0) goto loc_004BFD24;  // 004BFCDA jz 0x004BFD24
    c.esi = R32(0x921D6Cu);  // 004BFCDC mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x8D0u);  // 004BFCE2 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004BFCE8 add esi, 0x8C8
    if (c.eax <= c.edi) {  // 004BFCF0 jnbe 0x004BFCFD
        Push(c, 0x5u);  // 004BFCF2 push 0x05
        Push(c, 0x2u);  // 004BFCF4 push 0x02
        c.ecx = c.esi;  // 004BFCF6 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004BFCFD);  // 004BFCF8 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004BFCFD mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004BFCFF add eax, 0x04
    c.eax = R32(c.eax);  // 004BFD02 mov eax, [eax]
    Push(c, c.eax);  // 004BFD04 push eax
    CallAt(c, R32(0x922210u), 0x004BFD0B);  // 004BFD05 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004BFD0B add esp, 0x04
    if (c.eax == 0) goto loc_004BFD24;  // 004BFD10 jz 0x004BFD24
    Push(c, 0x3F800000u);  // 004BFD12 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004BFD1C);  // 004BFD17 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004BFD1C add esp, 0x04
    goto loc_004BFCA0;  // 004BFD1F jmp 0x004BFCA0
loc_004BFD24:
    c.eax = R32(0x921D6Cu);  // 004BFD24 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004BFD2B jz 0x004BFD32
        c.eax = c.eax + 0x4u;  // 004BFD2D add eax, 0x04
        goto loc_004BFD34;  // 004BFD30 jmp 0x004BFD34
    }
    c.eax = 0u;  // 004BFD32 xor eax, eax
loc_004BFD34:
    c.edx = R32(c.eax);  // 004BFD34 mov edx, [eax]
    Push(c, 0x4BEBE305u);  // 004BFD36 push 0x4BEBE305
    Push(c, c.edx);  // 004BFD3B push edx
    CallAt(c, R32(0x9221A4u), 0x004BFD42);  // 004BFD3C call [0x009221A4]
    Push(c, 0x2u);  // 004BFD42 push 0x02
    Push(c, 0x37FF641Au);  // 004BFD44 push 0x37FF641A
    Push(c, c.ebp);  // 004BFD49 push ebp
    CallAt(c, R32(0x92297Cu), 0x004BFD50);  // 004BFD4A call [0x0092297C]
    c.eax = R32(c.esp + 0x28u);  // 004BFD50 mov eax, [esp+0x28]
    Push(c, 0x2u);  // 004BFD54 push 0x02
    Push(c, 0x37FF641Au);  // 004BFD56 push 0x37FF641A
    Push(c, c.eax);  // 004BFD5B push eax
    CallAt(c, R32(0x92297Cu), 0x004BFD62);  // 004BFD5C call [0x0092297C]
    c.eax = R32(0x921D6Cu);  // 004BFD62 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x20u;  // 004BFD67 add esp, 0x20
    if (c.eax != 0) {  // 004BFD6C jz 0x004BFD73
        c.eax = c.eax + 0x4u;  // 004BFD6E add eax, 0x04
        goto loc_004BFD75;  // 004BFD71 jmp 0x004BFD75
    }
    c.eax = 0u;  // 004BFD73 xor eax, eax
loc_004BFD75:
    c.ecx = R32(c.eax);  // 004BFD75 mov ecx, [eax]
    Push(c, 0xAD36D16Du);  // 004BFD77 push 0xAD36D16D
    Push(c, c.ecx);  // 004BFD7C push ecx
    CallAt(c, R32(0x9221A4u), 0x004BFD83);  // 004BFD7D call [0x009221A4]
    c.edx = R32(0x921D6Cu);  // 004BFD83 mov edx, [0x00921D6C]
    c.eax = R32(c.edx + 0x858u);  // 004BFD89 mov eax, [edx+0x858]
    Push(c, c.eax);  // 004BFD8F push eax
    CallAt(c, R32(0x922214u), 0x004BFD96);  // 004BFD90 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 004BFD96 add esp, 0x0C
    if (c.eax == 0) goto loc_004BFE24;  // 004BFD9B jz 0x004BFE24
    c.ecx = R32(0x921D6Cu);  // 004BFDA1 mov ecx, [0x00921D6C]
    c.eax = R32(c.ecx + 0x858u);  // 004BFDA7 mov eax, [ecx+0x858]
    Push(c, c.eax);  // 004BFDAD push eax
    CallAt(c, R32(0x922210u), 0x004BFDB4);  // 004BFDAE call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004BFDB4 add esp, 0x04
    if (c.eax == 0) goto loc_004BFE24;  // 004BFDB9 jz 0x004BFE24
    c.esi = R32(0x921D6Cu);  // 004BFDBB mov esi, [0x00921D6C]
    c.edx = c.esp + 0x14u;  // 004BFDC1 lea edx, [esp+0x14]
    Push(c, 0x7FDFA0u);  // 004BFDC5 push 0x7FDFA0
    Push(c, c.edx);  // 004BFDCA push edx
    c.esi = c.esi + 0x858u;  // 004BFDCB add esi, 0x858
    CallAt(c, 0x0011D890, 0x004BFDD6);  // 004BFDD1 call 0x0011D890
    c.eax = R32(c.eax);  // 004BFDD6 mov eax, [eax]
    c.ecx = R32(c.esi);  // 004BFDD8 mov ecx, [esi]
    Push(c, c.eax);  // 004BFDDA push eax
    Push(c, c.ecx);  // 004BFDDB push ecx
    CallAt(c, R32(0x9221A4u), 0x004BFDE2);  // 004BFDDC call [0x009221A4]
    c.edx = R32(0x921D6Cu);  // 004BFDE2 mov edx, [0x00921D6C]
    c.esi = R32(c.edx + 0x858u);  // 004BFDE8 mov esi, [edx+0x858]
    Push(c, 0xCu);  // 004BFDEE push 0x0C
    CallAt(c, R32(0x922928u), 0x004BFDF6);  // 004BFDF0 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 004BFDF6 add esp, 0x14
    if (c.eax != 0) {  // 004BFDFB jz 0x004BFE0F
        W32(c.eax, 0x7F5BA0u);  // 004BFDFD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4B77A0u);  // 004BFE03 mov dword ptr [eax+0x04], 0x4B77A0
        W32(c.eax + 0x8u, c.esi);  // 004BFE0A mov [eax+0x08], esi
        goto loc_004BFE11;  // 004BFE0D jmp 0x004BFE11
    }
    c.eax = 0u;  // 004BFE0F xor eax, eax
loc_004BFE11:
    Push(c, 0x0u);  // 004BFE11 push 0x00
    Push(c, c.eax);  // 004BFE13 push eax
    Push(c, c.esi);  // 004BFE14 push esi
    Push(c, 0x0u);  // 004BFE15 push 0x00
    Push(c, 0x0u);  // 004BFE17 push 0x00
    Push(c, 0x0u);  // 004BFE19 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004BFE21);  // 004BFE1B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004BFE21 add esp, 0x18
loc_004BFE24:
    c.ecx = R32(c.esp + 0x18u);  // 004BFE24 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 004BFE28 pop edi
    c.esi = Pop(c);  // 004BFE29 pop esi
    c.ebp = Pop(c);  // 004BFE2A pop ebp
    W32(c.fs_base, c.ecx);  // 004BFE2B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 004BFE32 add esp, 0x18
    return Ret(c);  // 004BFE35 ret
}

// BroLvl_tunisia_RandomInt_PtrVector_Assign_PROLOGUE_45C270 (004C3FB8): calls the script interface's Scr_RandomInt (2 times), PtrVector_Assign_PROLOGUE_45C270, a tail jump to 0x4C3F9C, PtrVector_Assign_PROLOGUE_45C270, a tail jump to 0x4C3F9C, PtrVector_Assign_PROLOGUE_45C270, the script interface's Scr_QueueNotify, the script interface's Scr_RandomInt (2 times), DynArray_Resize, the script interface's ScrEnt_GetOrigin, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_RandomInt, Scr_Wait, a tail jump to 0x4C3F40 (notify hashes 0xED15DCC0, 0xFCAAC042); threads of BroLvl_tunisia_P38Overflights
void BroLvl_tunisia_RandomInt_PtrVector_Assign_PROLOGUE_45C270(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_004C3FB8;
loc_004C3F40:
    Push(c, 0x4u);  // 004C3F40 push 0x04
    CallAt(c, R32(0x92222Cu), 0x004C3F48);  // 004C3F42 call [0x0092222C]
    c.esi = c.eax;  // 004C3F48 mov esi, eax
    Push(c, 0x3u);  // 004C3F4A push 0x03
    c.esi = c.esi + 0x2u;  // 004C3F4C add esi, 0x02
    CallAt(c, R32(0x92222Cu), 0x004C3F55);  // 004C3F4F call [0x0092222C]
    c.esp = c.esp + 0x8u;  // 004C3F55 add esp, 0x08
    c.eax = c.eax + 1u;  // 004C3F58 inc eax
    if (c.eax == 0x1u) {  // 004C3F5C jnz 0x004C3F73
        c.ecx = c.esp + 0x2Cu;  // 004C3F5E lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 004C3F62 push ecx
        c.ecx = c.esp + 0x24u;  // 004C3F63 lea ecx, [esp+0x24]
        CallAt(c, 0x0045C270, 0x004C3F6C);  // 004C3F67 call 0x0045C270
        Push(c, 0xED15DCC0u);  // 004C3F6C push 0xED15DCC0
        goto loc_004C3F9C;  // 004C3F71 jmp 0x004C3F9C
    }
    ua = c.eax; ub = 0x2u;
    c.ecx = c.esp + 0x20u;  // 004C3F76 lea ecx, [esp+0x20]
    if (ua == ub) {  // 004C3F7A jnz 0x004C3F8D
        c.edx = c.esp + 0x38u;  // 004C3F7C lea edx, [esp+0x38]
        Push(c, c.edx);  // 004C3F80 push edx
        CallAt(c, 0x0045C270, 0x004C3F86);  // 004C3F81 call 0x0045C270
        Push(c, 0xED15DCC0u);  // 004C3F86 push 0xED15DCC0
        goto loc_004C3F9C;  // 004C3F8B jmp 0x004C3F9C
    }
    c.eax = c.esp + 0x44u;  // 004C3F8D lea eax, [esp+0x44]
    Push(c, c.eax);  // 004C3F91 push eax
    CallAt(c, 0x0045C270, 0x004C3F97);  // 004C3F92 call 0x0045C270
    Push(c, 0xFCAAC042u);  // 004C3F97 push 0xFCAAC042
loc_004C3F9C:
    Push(c, c.ebx);  // 004C3F9C push ebx
    CallAt(c, R32(0x9221A4u), 0x004C3FA3);  // 004C3F9D call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004C3FA3 add esp, 0x08
    if (int32_t(c.esi) <= int32_t(c.edi)) goto loc_004C408B;  // 004C3FA8 jle 0x004C408B
    W32(c.esp + 0x14u, c.esi);  // 004C3FAE mov [esp+0x14], esi
    goto loc_004C3FC0;  // 004C3FB2 jmp 0x004C3FC0
loc_004C3FB4:
    c.edi = 0u;  // 004C3FB4 xor edi, edi
    goto loc_004C3FC0;  // 004C3FB6 jmp 0x004C3FC0
loc_004C3FB8:
    c.esp = c.esp;  // 004C3FB8 lea esp, [esp]
loc_004C3FC0:
    c.ebx = R32(c.esp + 0x28u);  // 004C3FC0 mov ebx, [esp+0x28]
    Push(c, c.ebx);  // 004C3FC4 push ebx
    CallAt(c, R32(0x92222Cu), 0x004C3FCB);  // 004C3FC5 call [0x0092222C]
    Push(c, 0x6u);  // 004C3FCB push 0x06
    c.esi = c.eax;  // 004C3FCD mov esi, eax
    CallAt(c, R32(0x92222Cu), 0x004C3FD5);  // 004C3FCF call [0x0092222C]
    c.eax = c.eax + 0x14u;  // 004C3FD5 add eax, 0x14
    W32(c.esp + 0x20u, c.eax);  // 004C3FD8 mov [esp+0x20], eax
    c.eax = R32(0x921D6Cu);  // 004C3FDC mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004C3FE1 add esp, 0x08
    if (c.eax != c.edi) {  // 004C3FE6 jz 0x004C3FF1
        c.eax = c.eax + 0x4u;  // 004C3FE8 add eax, 0x04
        W32(c.esp + 0x10u, c.eax);  // 004C3FEB mov [esp+0x10], eax
        goto loc_004C3FF5;  // 004C3FEF jmp 0x004C3FF5
    }
    W32(c.esp + 0x10u, c.edi);  // 004C3FF1 mov [esp+0x10], edi
loc_004C3FF5:
    if (c.esi >= c.ebx) {  // 004C3FF7 jb 0x004C400A
        c.edx = c.esi + 0x4u;  // 004C3FF9 lea edx, [esi+0x04]
        Push(c, c.edx);  // 004C3FFC push edx
        c.eax = c.esi + 0x1u;  // 004C3FFD lea eax, [esi+0x01]
        Push(c, c.eax);  // 004C4000 push eax
        c.ecx = c.esp + 0x28u;  // 004C4001 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x004C400A);  // 004C4005 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x20u);  // 004C400A mov ecx, [esp+0x20]
    c.edx = R32(c.ecx + c.esi * 4);  // 004C400E mov edx, [ecx+esi*4]
    c.eax = c.ecx + c.esi * 4;  // 004C4011 lea eax, [ecx+esi*4]
    Push(c, c.edx);  // 004C4014 push edx
    c.eax = c.esp + 0x54u;  // 004C4015 lea eax, [esp+0x54]
    Push(c, c.eax);  // 004C4019 push eax
    CallAt(c, R32(0x922B20u), 0x004C4020);  // 004C401A call [0x00922B20]
    c.ecx = R32(c.esp + 0x18u);  // 004C4020 mov ecx, [esp+0x18]
    c.edi = R32(c.eax);  // 004C4024 mov edi, [eax]
    c.ebp = R32(c.eax + 0x4u);  // 004C4026 mov ebp, [eax+0x04]
    c.ebx = R32(c.eax + 0x8u);  // 004C4029 mov ebx, [eax+0x08]
    c.esi = R32(c.ecx);  // 004C402C mov esi, [ecx]
    Push(c, 0x1Cu);  // 004C402E push 0x1C
    CallAt(c, R32(0x922928u), 0x004C4036);  // 004C4030 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 004C4036 add esp, 0x0C
    if (c.eax != 0) {  // 004C403B jz 0x004C4061
        c.ecx = R32(c.esp + 0x18u);  // 004C403D mov ecx, [esp+0x18]
        c.edx = c.eax + 0xCu;  // 004C4041 lea edx, [eax+0x0C]
        W32(c.eax, 0x7F4B84u);  // 004C4044 mov dword ptr [eax], 0x7F4B84
        W32(c.eax + 0x4u, 0x4B7DB0u);  // 004C404A mov dword ptr [eax+0x04], 0x4B7DB0
        W32(c.eax + 0x8u, c.esi);  // 004C4051 mov [eax+0x08], esi
        W32(c.edx, c.edi);  // 004C4054 mov [edx], edi
        W32(c.edx + 0x4u, c.ebp);  // 004C4056 mov [edx+0x04], ebp
        W32(c.edx + 0x8u, c.ebx);  // 004C4059 mov [edx+0x08], ebx
        W32(c.eax + 0x18u, c.ecx);  // 004C405C mov [eax+0x18], ecx
        goto loc_004C4063;  // 004C405F jmp 0x004C4063
    }
    c.eax = 0u;  // 004C4061 xor eax, eax
loc_004C4063:
    Push(c, 0x0u);  // 004C4063 push 0x00
    Push(c, c.eax);  // 004C4065 push eax
    Push(c, c.esi);  // 004C4066 push esi
    Push(c, 0x0u);  // 004C4067 push 0x00
    Push(c, 0x0u);  // 004C4069 push 0x00
    Push(c, 0x0u);  // 004C406B push 0x00
    CallAt(c, R32(0x92216Cu), 0x004C4073);  // 004C406D call [0x0092216C]
    c.eax = R32(c.esp + 0x2Cu);  // 004C4073 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 004C4077 add esp, 0x18
    c.eax = c.eax - 1u;  // 004C407A dec eax
    ua = c.eax;
    W32(c.esp + 0x14u, c.eax);  // 004C407B mov [esp+0x14], eax
    if (ua != 0) goto loc_004C3FB4;  // 004C407F jnz 0x004C3FB4
    c.ebx = R32(c.esp + 0x1Cu);  // 004C4085 mov ebx, [esp+0x1C]
    c.edi = 0u;  // 004C4089 xor edi, edi
loc_004C408B:
    Push(c, 0x15u);  // 004C408B push 0x15
    CallAt(c, R32(0x92222Cu), 0x004C4093);  // 004C408D call [0x0092222C]
    c.eax = c.eax + 0xAu;  // 004C4093 add eax, 0x0A
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004C4096 cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 004C409A movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x004C40A4);  // 004C409F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004C40A4 add esp, 0x04
    goto loc_004C3F40;  // 004C40A7 jmp 0x004C3F40
}

// BroLvl_tunisia_SpawnPanzerIV (004C4730): calls the script interface's GScr_GetVehicleNode ("targetname"), the script interface's ScrVehNode_GetOrigin ("panzeriv", "v_panzeriv_desert"), the script interface's GScr_SpawnVehicle, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_Vehicle_AttachPath, Scr_WaitFrames, the script interface's Scr_RandomInt, the script interface's ScrEnt_SetHealth; sets to 1 the bytes +0x40, +0x40 of an object it holds (the level object for a notify); threads of BroScr_PanzerIVSetup_2; in an SEH frame, its script strings released
void BroLvl_tunisia_SpawnPanzerIV(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004C4730 push 0xFFFFFFFF
    Push(c, 0x3444F1u);  // 004C4732 push 0x3444F1
    c.eax = R32(c.fs_base);  // 004C4737 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C473D push eax
    W32(c.fs_base, c.esp);  // 004C473E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 004C4745 sub esp, 0x30
    Push(c, c.esi);  // 004C4748 push esi
    Push(c, c.edi);  // 004C4749 push edi
    Push(c, 0x82DDA8u);  // 004C474A push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 004C474F lea ecx, [esp+0x0C]
    W32(c.esp + 0x44u, 0x1u);  // 004C4753 mov dword ptr [esp+0x44], 0x01
    CallAt(c, 0x0011EB50, 0x004C4760);  // 004C475B call 0x0011EB50
    Push(c, 0x0u);  // 004C4760 push 0x00
    Push(c, 0x0u);  // 004C4762 push 0x00
    c.eax = c.esp + 0x10u;  // 004C4764 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004C4768 push eax
    c.ecx = c.esp + 0x58u;  // 004C4769 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 004C476D push ecx
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 004C476E mov byte ptr [esp+0x50], 0x02
    CallAt(c, R32(0x9221D0u), 0x004C4779);  // 004C4773 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004C4779 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004C477C lea ecx, [esp+0x08]
    W32(c.esp + 0x10u, c.eax);  // 004C4780 mov [esp+0x10], eax
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 004C4784 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x004C478E);  // 004C4789 call 0x0011D640
    Push(c, 0x7F755Cu);  // 004C478E push 0x7F755C
    c.ecx = c.esp + 0x10u;  // 004C4793 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004C479C);  // 004C4797 call 0x0011EB50
    Push(c, 0x7FE6F8u);  // 004C479C push 0x7FE6F8
    c.ecx = c.esp + 0xCu;  // 004C47A1 lea ecx, [esp+0x0C]
    W8(c.esp + 0x44u, uint8_t(0x3u));  // 004C47A5 mov byte ptr [esp+0x44], 0x03
    CallAt(c, 0x0011EB50, 0x004C47AF);  // 004C47AA call 0x0011EB50
    c.edx = R32(c.esp + 0x10u);  // 004C47AF mov edx, [esp+0x10]
    c.xmm[1] = X86Xmm{};  // 004C47B3 xorps xmm1, xmm1
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x54u)));  // 004C47B6 cvtsi2ss xmm0, [esp+0x54]
    Push(c, c.edx);  // 004C47BC push edx
    c.eax = c.esp + 0x30u;  // 004C47BD lea eax, [esp+0x30]
    Push(c, c.eax);  // 004C47C1 push eax
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 004C47C2 mov byte ptr [esp+0x48], 0x04
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 004C47C7 movss [esp+0x1C], xmm1
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004C47CD movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 004C47D3 movss [esp+0x24], xmm1
    CallAt(c, R32(0x922AF0u), 0x004C47DF);  // 004C47D9 call [0x00922AF0]
    c.ecx = R32(c.eax);  // 004C47DF mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 004C47E1 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 004C47E5 mov edx, [eax+0x04]
    Push(c, 0x0u);  // 004C47E8 push 0x00
    W32(c.esp + 0x30u, c.edx);  // 004C47EA mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 004C47EE mov eax, [eax+0x08]
    c.ecx = c.esp + 0x20u;  // 004C47F1 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004C47F5 push ecx
    c.edx = c.esp + 0x30u;  // 004C47F6 lea edx, [esp+0x30]
    Push(c, c.edx);  // 004C47FA push edx
    W32(c.esp + 0x3Cu, c.eax);  // 004C47FB mov [esp+0x3C], eax
    c.eax = c.esp + 0x20u;  // 004C47FF lea eax, [esp+0x20]
    Push(c, c.eax);  // 004C4803 push eax
    c.ecx = c.esp + 0x68u;  // 004C4804 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 004C4808 push ecx
    c.edx = c.esp + 0x24u;  // 004C4809 lea edx, [esp+0x24]
    Push(c, c.edx);  // 004C480D push edx
    CallAt(c, R32(0x9222FCu), 0x004C4814);  // 004C480E call [0x009222FC]
    c.esp = c.esp + 0x20u;  // 004C4814 add esp, 0x20
    c.ecx = c.esp + 0x8u;  // 004C4817 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 004C481B mov esi, eax
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 004C481D mov byte ptr [esp+0x40], 0x03
    CallAt(c, 0x0011D640, 0x004C4827);  // 004C4822 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 004C4827 lea ecx, [esp+0x0C]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 004C482B mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x004C4835);  // 004C4830 call 0x0011D640
    Push(c, 0xCu);  // 004C4835 push 0x0C
    CallAt(c, R32(0x922928u), 0x004C483D);  // 004C4837 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004C483D add esp, 0x04
    if (c.eax != 0) {  // 004C4842 jz 0x004C4856
        W32(c.eax, 0x7F5BA0u);  // 004C4844 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1567F0u);  // 004C484A mov dword ptr [eax+0x04], 0x1567F0
        W32(c.eax + 0x8u, c.esi);  // 004C4851 mov [eax+0x08], esi
        goto loc_004C4858;  // 004C4854 jmp 0x004C4858
    }
    c.eax = 0u;  // 004C4856 xor eax, eax
loc_004C4858:
    Push(c, 0x0u);  // 004C4858 push 0x00
    Push(c, c.eax);  // 004C485A push eax
    Push(c, c.esi);  // 004C485B push esi
    Push(c, 0x0u);  // 004C485C push 0x00
    Push(c, 0x0u);  // 004C485E push 0x00
    Push(c, 0x0u);  // 004C4860 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004C4868);  // 004C4862 call [0x0092216C]
    c.eax = c.esp + 0x28u;  // 004C4868 lea eax, [esp+0x28]
    Push(c, c.eax);  // 004C486C push eax
    Push(c, c.esi);  // 004C486D push esi
    CallAt(c, R32(0x92287Cu), 0x004C4874);  // 004C486E call [0x0092287C]
    Push(c, 0x0u);  // 004C4874 push 0x00
    CallAt(c, 0x0011E540, 0x004C487B);  // 004C4876 call 0x0011E540
    Push(c, 0x7D0u);  // 004C487B push 0x7D0
    CallAt(c, R32(0x92222Cu), 0x004C4886);  // 004C4880 call [0x0092222C]
    c.eax = c.eax + 0x5DCu;  // 004C4886 add eax, 0x5DC
    Push(c, c.eax);  // 004C488B push eax
    Push(c, c.esi);  // 004C488C push esi
    CallAt(c, R32(0x922B94u), 0x004C4893);  // 004C488D call [0x00922B94]
    c.edi = R32(c.esp + 0x78u);  // 004C4893 mov edi, [esp+0x78]
    c.esp = c.esp + 0x30u;  // 004C4897 add esp, 0x30
    c.ecx = c.esp + 0x4Cu;  // 004C489A lea ecx, [esp+0x4C]
    W32(c.edi, c.esi);  // 004C489E mov [edi], esi
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 004C48A0 mov byte ptr [esp+0x40], 0x00
    CallAt(c, 0x0011D640, 0x004C48AA);  // 004C48A5 call 0x0011D640
    c.ecx = c.esp + 0x50u;  // 004C48AA lea ecx, [esp+0x50]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 004C48AE mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004C48BB);  // 004C48B6 call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 004C48BB mov ecx, [esp+0x38]
    c.eax = c.edi;  // 004C48BF mov eax, edi
    c.edi = Pop(c);  // 004C48C1 pop edi
    c.esi = Pop(c);  // 004C48C2 pop esi
    W32(c.fs_base, c.ecx);  // 004C48C3 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x3Cu;  // 004C48CA add esp, 0x3C
    return Ret(c);  // 004C48CD ret
}

// BroLvl_tunisia_MinefieldTriggers_StartThreadFunctor1 (004D6040): calls BroScr_MinefieldTriggers, Scr_StartThreadFunctor1 (2 times), Scr_WaitFrames, Scr_StartThreadFunctor1, the script interface's GameApi_SetFloat34AndBump, Scr_WaitOnObject, Scr_StartThreadFunctor1, Scr_WaitTill (2 times), Scr_Wait, BroLvl_tunisia_Event8Planes (2 times)
void BroLvl_tunisia_MinefieldTriggers_StartThreadFunctor1(X86Context& c) {
    c.eax = R32(0x921D6Cu);  // 004D6040 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004D6047 jz 0x004D604E
        c.ecx = c.eax + 0x4u;  // 004D6049 lea ecx, [eax+0x04]
        goto loc_004D6050;  // 004D604C jmp 0x004D6050
    }
    c.ecx = 0u;  // 004D604E xor ecx, ecx
loc_004D6050:
    Push(c, c.ecx);  // 004D6050 push ecx
    c.ecx = R32(c.ecx);  // 004D6051 mov ecx, [ecx]
    c.eax = c.esp;  // 004D6053 mov eax, esp
    W32(c.eax, c.ecx);  // 004D6055 mov [eax], ecx
    CallAt(c, 0x001654A0, 0x004D605C);  // 004D6057 call 0x001654A0
    c.eax = R32(0x921D6Cu);  // 004D605C mov eax, [0x00921D6C]
    c.esp = c.esp + 0x4u;  // 004D6061 add esp, 0x04
    if (c.eax != 0) {  // 004D6066 jz 0x004D606D
        c.ecx = c.eax + 0x4u;  // 004D6068 lea ecx, [eax+0x04]
        goto loc_004D606F;  // 004D606B jmp 0x004D606F
    }
    c.ecx = 0u;  // 004D606D xor ecx, ecx
loc_004D606F:
    c.edx = R32(c.ecx);  // 004D606F mov edx, [ecx]
    Push(c, c.ecx);  // 004D6071 push ecx
    c.eax = c.esp;  // 004D6072 mov eax, esp
    Push(c, 0x4B6540u);  // 004D6074 push 0x4B6540
    Push(c, 0x0u);  // 004D6079 push 0x00
    Push(c, 0x0u);  // 004D607B push 0x00
    Push(c, 0x0u);  // 004D607D push 0x00
    Push(c, 0x0u);  // 004D607F push 0x00
    W32(c.eax, c.edx);  // 004D6081 mov [eax], edx
    CallAt(c, 0x0011A910, 0x004D6088);  // 004D6083 call 0x0011A910
    c.eax = R32(0x921D6Cu);  // 004D6088 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004D608D add esp, 0x18
    if (c.eax != 0) {  // 004D6092 jz 0x004D6099
        c.ecx = c.eax + 0x4u;  // 004D6094 lea ecx, [eax+0x04]
        goto loc_004D609B;  // 004D6097 jmp 0x004D609B
    }
    c.ecx = 0u;  // 004D6099 xor ecx, ecx
loc_004D609B:
    Push(c, c.ecx);  // 004D609B push ecx
    c.ecx = R32(c.ecx);  // 004D609C mov ecx, [ecx]
    c.eax = c.esp;  // 004D609E mov eax, esp
    Push(c, 0x4B6790u);  // 004D60A0 push 0x4B6790
    Push(c, 0x0u);  // 004D60A5 push 0x00
    Push(c, 0x0u);  // 004D60A7 push 0x00
    Push(c, 0x0u);  // 004D60A9 push 0x00
    Push(c, 0x0u);  // 004D60AB push 0x00
    W32(c.eax, c.ecx);  // 004D60AD mov [eax], ecx
    CallAt(c, 0x0011A910, 0x004D60B4);  // 004D60AF call 0x0011A910
    Push(c, 0x0u);  // 004D60B4 push 0x00
    CallAt(c, 0x0011E540, 0x004D60BB);  // 004D60B6 call 0x0011E540
    c.eax = R32(0x921D6Cu);  // 004D60BB mov eax, [0x00921D6C]
    c.esp = c.esp + 0x1Cu;  // 004D60C0 add esp, 0x1C
    if (c.eax != 0) {  // 004D60C5 jz 0x004D60CC
        c.ecx = c.eax + 0x4u;  // 004D60C7 lea ecx, [eax+0x04]
        goto loc_004D60CE;  // 004D60CA jmp 0x004D60CE
    }
    c.ecx = 0u;  // 004D60CC xor ecx, ecx
loc_004D60CE:
    c.edx = R32(c.ecx);  // 004D60CE mov edx, [ecx]
    Push(c, c.ecx);  // 004D60D0 push ecx
    c.eax = c.esp;  // 004D60D1 mov eax, esp
    Push(c, 0x4D5130u);  // 004D60D3 push 0x4D5130
    Push(c, 0x0u);  // 004D60D8 push 0x00
    Push(c, 0x0u);  // 004D60DA push 0x00
    Push(c, 0x0u);  // 004D60DC push 0x00
    Push(c, 0x0u);  // 004D60DE push 0x00
    W32(c.eax, c.edx);  // 004D60E0 mov [eax], edx
    CallAt(c, 0x0011A910, 0x004D60E7);  // 004D60E2 call 0x0011A910
    c.eax = R32(0x921D6Cu);  // 004D60E7 mov eax, [0x00921D6C]
    c.eax = R32(c.eax + 0x898u);  // 004D60EC mov eax, [eax+0x898]
    Push(c, 0x0u);  // 004D60F2 push 0x00
    Push(c, c.eax);  // 004D60F4 push eax
    CallAt(c, R32(0x9224A4u), 0x004D60FB);  // 004D60F5 call [0x009224A4]
    c.ecx = R32(0x921D6Cu);  // 004D60FB mov ecx, [0x00921D6C]
    c.edx = R32(c.ecx + 0x898u);  // 004D6101 mov edx, [ecx+0x898]
    Push(c, c.edx);  // 004D6107 push edx
    CallAt(c, 0x0011E780, 0x004D610D);  // 004D6108 call 0x0011E780
    c.eax = R32(0x921D6Cu);  // 004D610D mov eax, [0x00921D6C]
    c.esp = c.esp + 0x24u;  // 004D6112 add esp, 0x24
    if (c.eax != 0) {  // 004D6117 jz 0x004D611E
        c.ecx = c.eax + 0x4u;  // 004D6119 lea ecx, [eax+0x04]
        goto loc_004D6120;  // 004D611C jmp 0x004D6120
    }
    c.ecx = 0u;  // 004D611E xor ecx, ecx
loc_004D6120:
    Push(c, c.ecx);  // 004D6120 push ecx
    c.ecx = R32(c.ecx);  // 004D6121 mov ecx, [ecx]
    c.eax = c.esp;  // 004D6123 mov eax, esp
    Push(c, 0x4C3DD0u);  // 004D6125 push 0x4C3DD0
    Push(c, 0x0u);  // 004D612A push 0x00
    Push(c, 0x0u);  // 004D612C push 0x00
    Push(c, 0x0u);  // 004D612E push 0x00
    Push(c, 0x0u);  // 004D6130 push 0x00
    W32(c.eax, c.ecx);  // 004D6132 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x004D6139);  // 004D6134 call 0x0011A910
    c.eax = R32(0x921D6Cu);  // 004D6139 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004D613E add esp, 0x18
    if (c.eax != 0) {  // 004D6143 jz 0x004D614A
        c.ecx = c.eax + 0x4u;  // 004D6145 lea ecx, [eax+0x04]
        goto loc_004D614C;  // 004D6148 jmp 0x004D614C
    }
    c.ecx = 0u;  // 004D614A xor ecx, ecx
loc_004D614C:
    c.edx = R32(c.ecx);  // 004D614C mov edx, [ecx]
    c.eax = 0xD3923CC4u;  // 004D614E mov eax, 0xD3923CC4
    Push(c, c.eax);  // 004D6153 push eax
    Push(c, c.ecx);  // 004D6154 push ecx
    c.eax = c.esp;  // 004D6155 mov eax, esp
    W32(c.eax, c.edx);  // 004D6157 mov [eax], edx
    CallAt(c, 0x0011E570, 0x004D615E);  // 004D6159 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004D615E add esp, 0x08
    c.eax = 0xD5D12717u;  // 004D6161 mov eax, 0xD5D12717
    Push(c, c.eax);  // 004D6166 push eax
    Push(c, c.ecx);  // 004D6167 push ecx
    c.ecx = R32(0x921D88u);  // 004D6168 mov ecx, [0x00921D88]
    c.eax = c.esp;  // 004D616E mov eax, esp
    W32(c.eax, c.ecx);  // 004D6170 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004D6177);  // 004D6172 call 0x0011E570
    Push(c, 0x40400000u);  // 004D6177 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x004D6181);  // 004D617C call 0x0011E4F0
    c.eax = R32(0x921D6Cu);  // 004D6181 mov eax, [0x00921D6C]
    c.esp = c.esp + 0xCu;  // 004D6186 add esp, 0x0C
    if (c.eax != 0) {  // 004D618B jz 0x004D619F
        c.edx = R32(c.eax + 0x4u);  // 004D618D mov edx, [eax+0x04]
        c.eax = c.eax + 0x4u;  // 004D6190 add eax, 0x04
        Push(c, c.ecx);  // 004D6193 push ecx
        c.ecx = c.esp;  // 004D6194 mov ecx, esp
        W32(c.ecx, c.edx);  // 004D6196 mov [ecx], edx
        CallAt(c, 0x004CA580, 0x004D619D);  // 004D6198 call 0x004CA580
        c.ecx = Pop(c);  // 004D619D pop ecx
        return Ret(c);  // 004D619E ret
    }
    c.eax = 0u;  // 004D619F xor eax, eax
    c.edx = R32(c.eax);  // 004D61A1 mov edx, [eax]
    Push(c, c.ecx);  // 004D61A3 push ecx
    c.ecx = c.esp;  // 004D61A4 mov ecx, esp
    W32(c.ecx, c.edx);  // 004D61A6 mov [ecx], edx
    CallAt(c, 0x004CA580, 0x004D61AD);  // 004D61A8 call 0x004CA580
    c.ecx = Pop(c);  // 004D61AD pop ecx
    return Ret(c);  // 004D61AE ret
}

// BroLvl_tunisia_SetupFlak88s (004DD220): calls the script interface's GScr_SpawnVehicle ("Flak88", "flak88"), the script interface's ScrEnt_SetHealth, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrEnt_SetTarget, BroLvl_tunisia_FlakGunCrew, the script interface's GScr_Vehicle_SetTurretTargetVec, Scr_WaitTill, Scr_StartThread_ent_ptrvec_ORAN, Scr_Free; sets to 1 the byte +0x18 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_tunisia_SetupFlak88s(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004DD220 push 0xFFFFFFFF
    Push(c, 0x345704u);  // 004DD222 push 0x345704
    c.eax = R32(c.fs_base);  // 004DD227 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004DD22D push eax
    W32(c.fs_base, c.esp);  // 004DD22E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004DD235 sub esp, 0x08
    Push(c, c.esi);  // 004DD238 push esi
    Push(c, c.edi);  // 004DD239 push edi
    Push(c, 0x7FF3F8u);  // 004DD23A push 0x7FF3F8
    c.ecx = c.esp + 0x10u;  // 004DD23F lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, 0x2u);  // 004DD243 mov dword ptr [esp+0x1C], 0x02
    CallAt(c, 0x0011EB50, 0x004DD250);  // 004DD24B call 0x0011EB50
    Push(c, 0x7F49D4u);  // 004DD250 push 0x7F49D4
    c.ecx = c.esp + 0xCu;  // 004DD255 lea ecx, [esp+0x0C]
    W8(c.esp + 0x1Cu, uint8_t(0x3u));  // 004DD259 mov byte ptr [esp+0x1C], 0x03
    CallAt(c, 0x0011EB50, 0x004DD263);  // 004DD25E call 0x0011EB50
    Push(c, 0x0u);  // 004DD263 push 0x00
    c.eax = c.esp + 0x34u;  // 004DD265 lea eax, [esp+0x34]
    Push(c, c.eax);  // 004DD269 push eax
    c.ecx = c.esp + 0x2Cu;  // 004DD26A lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 004DD26E push ecx
    c.edx = c.esp + 0x18u;  // 004DD26F lea edx, [esp+0x18]
    Push(c, c.edx);  // 004DD273 push edx
    c.eax = c.esp + 0x4Cu;  // 004DD274 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 004DD278 push eax
    c.ecx = c.esp + 0x1Cu;  // 004DD279 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004DD27D push ecx
    W8(c.esp + 0x30u, uint8_t(0x4u));  // 004DD27E mov byte ptr [esp+0x30], 0x04
    CallAt(c, R32(0x9222FCu), 0x004DD289);  // 004DD283 call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 004DD289 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 004DD28C lea ecx, [esp+0x08]
    c.esi = c.eax;  // 004DD290 mov esi, eax
    W8(c.esp + 0x18u, uint8_t(0x3u));  // 004DD292 mov byte ptr [esp+0x18], 0x03
    CallAt(c, 0x0011D640, 0x004DD29C);  // 004DD297 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 004DD29C lea ecx, [esp+0x0C]
    W8(c.esp + 0x18u, uint8_t(0x2u));  // 004DD2A0 mov byte ptr [esp+0x18], 0x02
    CallAt(c, 0x0011D640, 0x004DD2AA);  // 004DD2A5 call 0x0011D640
    Push(c, 0x3E8u);  // 004DD2AA push 0x3E8
    Push(c, c.esi);  // 004DD2AF push esi
    CallAt(c, R32(0x922B94u), 0x004DD2B6);  // 004DD2B0 call [0x00922B94]
    Push(c, c.esi);  // 004DD2B6 push esi
    CallAt(c, 0x0011DB20, 0x004DD2BC);  // 004DD2B7 call 0x0011DB20
    c.edi = c.eax;  // 004DD2BC mov edi, eax
    c.esp = c.esp + 0xCu;  // 004DD2BE add esp, 0x0C
    if (c.edi == 0) {  // 004DD2C3 jnz 0x004DD2CA
        c.edi = 0x922E94u;  // 004DD2C5 mov edi, 0x922E94
    }
    Push(c, 0xD4D42A1Du);  // 004DD2CA push 0xD4D42A1D
    c.ecx = c.edi;  // 004DD2CF mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004DD2D6);  // 004DD2D1 call 0x0011DB70
    if (c.eax == 0) {  // 004DD2D8 jnz 0x004DD2F5
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 004DD2DA mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0xCu, uint8_t((c.edx & 0xFF)));  // 004DD2E0 mov byte ptr [esp+0x0C], dl
        c.eax = R32(c.esp + 0xCu);  // 004DD2E4 mov eax, [esp+0x0C]
        Push(c, c.eax);  // 004DD2E8 push eax
        Push(c, 0xD4D42A1Du);  // 004DD2E9 push 0xD4D42A1D
        c.ecx = c.edi;  // 004DD2EE mov ecx, edi
        CallAt(c, 0x0011EA10, 0x004DD2F5);  // 004DD2F0 call 0x0011EA10
    }
    Push(c, c.ecx);  // 004DD2F5 push ecx
    c.edx = c.esp + 0x44u;  // 004DD2F6 lea edx, [esp+0x44]
    c.ecx = c.esp;  // 004DD2FA mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 004DD2FC mov [esp+0x10], esp
    Push(c, c.edx);  // 004DD300 push edx
    W8(c.eax, uint8_t(0x0u));  // 004DD301 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011D5E0, 0x004DD309);  // 004DD304 call 0x0011D5E0
    Push(c, c.esi);  // 004DD309 push esi
    CallAt(c, R32(0x922B4Cu), 0x004DD310);  // 004DD30A call [0x00922B4C]
    c.eax = R32(0x922E88u);  // 004DD310 mov eax, [0x00922E88]
    c.esp = c.esp + 0x8u;  // 004DD315 add esp, 0x08
    Push(c, c.eax);  // 004DD318 push eax
    Push(c, c.ecx);  // 004DD319 push ecx
    c.eax = c.esp;  // 004DD31A mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004DD31C mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004DD320 mov [eax], esi
    CallAt(c, 0x004DC0A0, 0x004DD327);  // 004DD322 call 0x004DC0A0
    c.ecx = c.esp + 0x58u;  // 004DD327 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 004DD32B push ecx
    Push(c, c.esi);  // 004DD32C push esi
    CallAt(c, R32(0x9228C8u), 0x004DD333);  // 004DD32D call [0x009228C8]
    c.esp = c.esp + 0x10u;  // 004DD333 add esp, 0x10
    c.eax = 0x3D70A110u;  // 004DD336 mov eax, 0x3D70A110
    Push(c, c.eax);  // 004DD33B push eax
    Push(c, c.ecx);  // 004DD33C push ecx
    c.eax = c.esp;  // 004DD33D mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004DD33F mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004DD343 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004DD34A);  // 004DD345 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004DD34A add esp, 0x08
    c.edx = c.esp + 0x44u;  // 004DD34D lea edx, [esp+0x44]
    Push(c, c.edx);  // 004DD351 push edx
    Push(c, c.ecx);  // 004DD352 push ecx
    c.eax = c.esp;  // 004DD353 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004DD355 mov [esp+0x14], esp
    Push(c, 0x4DC5E0u);  // 004DD359 push 0x4DC5E0
    Push(c, 0x0u);  // 004DD35E push 0x00
    Push(c, 0x0u);  // 004DD360 push 0x00
    Push(c, 0x0u);  // 004DD362 push 0x00
    Push(c, 0x0u);  // 004DD364 push 0x00
    W32(c.eax, c.esi);  // 004DD366 mov [eax], esi
    CallAt(c, 0x004B1850, 0x004DD36D);  // 004DD368 call 0x004B1850
    c.esp = c.esp + 0x1Cu;  // 004DD36D add esp, 0x1C
    c.ecx = c.esp + 0x3Cu;  // 004DD370 lea ecx, [esp+0x3C]
    W8(c.esp + 0x18u, uint8_t(0x1u));  // 004DD374 mov byte ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D640, 0x004DD37E);  // 004DD379 call 0x0011D640
    c.ecx = c.esp + 0x40u;  // 004DD37E lea ecx, [esp+0x40]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 004DD382 mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x004DD38C);  // 004DD387 call 0x0011D640
    c.eax = R32(c.esp + 0x44u);  // 004DD38C mov eax, [esp+0x44]
    ua = c.eax;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 004DD392 mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 004DD39A jz 0x004DD3A5
        Push(c, c.eax);  // 004DD39C push eax
        CallAt(c, 0x002F5E10, 0x004DD3A2);  // 004DD39D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004DD3A2 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 004DD3A5 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 004DD3A9 pop edi
    W32(c.fs_base, c.ecx);  // 004DD3AA mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004DD3B1 pop esi
    c.esp = c.esp + 0x14u;  // 004DD3B2 add esp, 0x14
    return Ret(c);  // 004DD3B5 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004B8A80) { decomp::Bro_tunisia_utility__CommendPlayer(ctx); }
DECOMP_FUNC(004BD240) { decomp::BroLvl_tunisia_Bro_tunisia2__DestroyTruck_ScrEnt_GetTarget_event5_truckguy1(ctx); }
DECOMP_FUNC(004BFC98) { decomp::BroLvl_tunisia_DynArray_Resize_IsAlive_stopthink(ctx); }
DECOMP_FUNC(004C3FB8) { decomp::BroLvl_tunisia_RandomInt_PtrVector_Assign_PROLOGUE_45C270(ctx); }
DECOMP_FUNC(004C4730) { decomp::BroLvl_tunisia_SpawnPanzerIV(ctx); }
DECOMP_FUNC(004D6040) { decomp::BroLvl_tunisia_MinefieldTriggers_StartThreadFunctor1(ctx); }
DECOMP_FUNC(004DD220) { decomp::BroLvl_tunisia_SetupFlak88s(ctx); }
