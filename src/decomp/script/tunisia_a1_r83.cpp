// script / TUNISIA mission section, agent 1 round 83: tunisia level script functions (one per code shape; the functions of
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
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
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

// BroLvl_tunisia_Event7FlakObjective_WaitLoop_4C8230 (004C8230): the texts active, event7_flak1, event7_flak2, event7_flak3; calls ScriptString_FromText, ScriptString_Release, PtrVector_Assign_PROLOGUE_45C270, BroLvl_tunisia_SpawnArray, DynArray_Resize, Scr_Wait, Scr_WaitTill, Scr_WaitFrames; the script interface's 0x9222B0, 0x9222D0, 0x9221C4, 0x922214, 0x922210, 0x922B20, 0x9222CC, 0x9221A4; a loop; an SEH frame
void BroLvl_tunisia_Event7FlakObjective_WaitLoop_4C8230(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004C8230 push 0xFFFFFFFF
    Push(c, 0x3448C3u);  // 004C8232 push 0x3448C3
    c.eax = R32(c.fs_base);  // 004C8237 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C823D push eax
    W32(c.fs_base, c.esp);  // 004C823E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 004C8245 sub esp, 0x44
    Push(c, c.ebx);  // 004C8248 push ebx
    Push(c, c.ebp);  // 004C8249 push ebp
    Push(c, c.esi);  // 004C824A push esi
    Push(c, c.edi);  // 004C824B push edi
    Push(c, 0x83AECCu);  // 004C824C push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 004C8251 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004C825A);  // 004C8255 call 0x0011EB50
    Push(c, 0xCAFC5EAAu);  // 004C825A push 0xCAFC5EAA
    c.eax = c.esp + 0x18u;  // 004C825F lea eax, [esp+0x18]
    Push(c, c.eax);  // 004C8263 push eax
    c.ebx = 0u;  // 004C8264 xor ebx, ebx
    Push(c, 0xDu);  // 004C8266 push 0x0D
    W32(c.esp + 0x68u, c.ebx);  // 004C8268 mov [esp+0x68], ebx
    CallAt(c, R32(0x9222B0u), 0x004C8272);  // 004C826C call [0x009222B0]
    c.esi = c.esi | 0xFFFFFFFFu;  // 004C8272 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 004C8275 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 004C8278 lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.esi);  // 004C827C mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x004C8285);  // 004C8280 call 0x0011D640
    Push(c, 0xDu);  // 004C8285 push 0x0D
    CallAt(c, R32(0x9222D0u), 0x004C828D);  // 004C8287 call [0x009222D0]
    c.esp = c.esp + 0x4u;  // 004C828D add esp, 0x04
    Push(c, 0x7FE6ACu);  // 004C8290 push 0x7FE6AC
    c.ecx = c.esp + 0x18u;  // 004C8295 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004C829E);  // 004C8299 call 0x0011EB50
    Push(c, c.ebx);  // 004C829E push ebx
    Push(c, c.ebx);  // 004C829F push ebx
    Push(c, c.ebx);  // 004C82A0 push ebx
    c.ecx = c.esp + 0x20u;  // 004C82A1 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004C82A5 push 0xD786B4C
    Push(c, c.ecx);  // 004C82AA push ecx
    W32(c.esp + 0x70u, 0x1u);  // 004C82AB mov dword ptr [esp+0x70], 0x01
    CallAt(c, R32(0x9221C4u), 0x004C82B9);  // 004C82B3 call [0x009221C4]
    c.edi = c.eax;  // 004C82B9 mov edi, eax
    c.esp = c.esp + 0x14u;  // 004C82BB add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004C82BE lea ecx, [esp+0x14]
    W32(c.esp + 0x1Cu, c.edi);  // 004C82C2 mov [esp+0x1C], edi
    W32(c.esp + 0x5Cu, c.esi);  // 004C82C6 mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x004C82CF);  // 004C82CA call 0x0011D640
    Push(c, 0x7FE8F8u);  // 004C82CF push 0x7FE8F8
    c.ecx = c.esp + 0x18u;  // 004C82D4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004C82DD);  // 004C82D8 call 0x0011EB50
    Push(c, c.ebx);  // 004C82DD push ebx
    Push(c, c.ebx);  // 004C82DE push ebx
    Push(c, c.ebx);  // 004C82DF push ebx
    c.edx = c.esp + 0x20u;  // 004C82E0 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004C82E4 push 0xD786B4C
    Push(c, c.edx);  // 004C82E9 push edx
    W32(c.esp + 0x70u, 0x2u);  // 004C82EA mov dword ptr [esp+0x70], 0x02
    CallAt(c, R32(0x9221C4u), 0x004C82F8);  // 004C82F2 call [0x009221C4]
    c.ebp = c.eax;  // 004C82F8 mov ebp, eax
    c.esp = c.esp + 0x14u;  // 004C82FA add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004C82FD lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.ebp);  // 004C8301 mov [esp+0x10], ebp
    W32(c.esp + 0x5Cu, c.esi);  // 004C8305 mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x004C830E);  // 004C8309 call 0x0011D640
    Push(c, 0x7FE660u);  // 004C830E push 0x7FE660
    c.ecx = c.esp + 0x1Cu;  // 004C8313 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004C831C);  // 004C8317 call 0x0011EB50
    Push(c, c.ebx);  // 004C831C push ebx
    Push(c, c.ebx);  // 004C831D push ebx
    Push(c, c.ebx);  // 004C831E push ebx
    c.eax = c.esp + 0x24u;  // 004C831F lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004C8323 push 0xD786B4C
    Push(c, c.eax);  // 004C8328 push eax
    W32(c.esp + 0x70u, 0x3u);  // 004C8329 mov dword ptr [esp+0x70], 0x03
    CallAt(c, R32(0x9221C4u), 0x004C8337);  // 004C8331 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004C8337 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 004C833A lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.eax);  // 004C833E mov [esp+0x14], eax
    W32(c.esp + 0x5Cu, c.esi);  // 004C8342 mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x004C834B);  // 004C8346 call 0x0011D640
    goto loc_004C8350;  // 004C834B jmp 0x004C8350
loc_004C8350:
    c.eax = R32(0x921D6Cu);  // 004C8350 mov eax, [0x00921D6C]
    c.esp = c.esp - 0xCu;  // 004C8355 sub esp, 0x0C
    c.ecx = c.esp;  // 004C8358 mov ecx, esp
    c.eax = c.eax + 0x934u;  // 004C835A add eax, 0x934
    W32(c.esp + 0x24u, c.esp);  // 004C835F mov [esp+0x24], esp
    Push(c, c.eax);  // 004C8363 push eax
    W32(c.ecx, c.ebx);  // 004C8364 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 004C8366 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 004C8369 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x004C8371);  // 004C836C call 0x0045C270
    c.ecx = c.esp + 0x2Cu;  // 004C8371 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 004C8375 push ecx
    CallAt(c, 0x004C6750, 0x004C837B);  // 004C8376 call 0x004C6750
    c.eax = R32(c.eax);  // 004C837B mov eax, [eax]
    c.edx = 0u;  // 004C837D xor edx, edx
    c.esp = c.esp + 0x10u;  // 004C837F add esp, 0x10
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 004C8384 setnle dl
    c.eax = c.edx;  // 004C8387 mov eax, edx
    if (c.eax == c.ebx) goto loc_004C84AB;  // 004C838B jz 0x004C84AB
    c.ebx = R32(0x921D6Cu);  // 004C8391 mov ebx, [0x00921D6C]
    c.eax = R32(c.ebx + 0x93Cu);  // 004C8397 mov eax, [ebx+0x93C]
    c.esi = 0u;  // 004C839D xor esi, esi
    if (int32_t(c.eax) <= 0) goto loc_004C8497;  // 004C83A1 jle 0x004C8497
    c.ebp = 0x1u;  // 004C83A7 mov ebp, 0x01
    c.esp = c.esp;  // 004C83AC lea esp, [esp]
loc_004C83B0:
    c.eax = R32(c.ebx + 0x93Cu);  // 004C83B0 mov eax, [ebx+0x93C]
    c.ebx = c.ebx + 0x934u;  // 004C83B6 add ebx, 0x934
    if (c.esi >= c.eax) {  // 004C83BE jb 0x004C83CC
        c.eax = c.ebp + 0x3u;  // 004C83C0 lea eax, [ebp+0x03]
        Push(c, c.eax);  // 004C83C3 push eax
        Push(c, c.ebp);  // 004C83C4 push ebp
        c.ecx = c.ebx;  // 004C83C5 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x004C83CC);  // 004C83C7 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 004C83CC mov eax, [ebx]
    c.edi = c.esi * 4;  // 004C83CE lea edi, [esi*4]
    c.ecx = R32(c.eax + c.edi * 1);  // 004C83D5 mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 004C83D8 add eax, edi
    Push(c, c.ecx);  // 004C83DA push ecx
    CallAt(c, R32(0x922214u), 0x004C83E1);  // 004C83DB call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C83E1 add esp, 0x04
    if (c.eax != 0) {  // 004C83E6 jz 0x004C841E
        c.ebx = R32(0x921D6Cu);  // 004C83E8 mov ebx, [0x00921D6C]
        c.eax = R32(c.ebx + 0x93Cu);  // 004C83EE mov eax, [ebx+0x93C]
        c.ebx = c.ebx + 0x934u;  // 004C83F4 add ebx, 0x934
        if (c.esi >= c.eax) {  // 004C83FC jb 0x004C840A
            c.edx = c.ebp + 0x3u;  // 004C83FE lea edx, [ebp+0x03]
            Push(c, c.edx);  // 004C8401 push edx
            Push(c, c.ebp);  // 004C8402 push ebp
            c.ecx = c.ebx;  // 004C8403 mov ecx, ebx
            CallAt(c, 0x00015A90, 0x004C840A);  // 004C8405 call 0x00015A90
        }
        c.eax = R32(c.ebx);  // 004C840A mov eax, [ebx]
        c.eax = c.eax + c.edi;  // 004C840C add eax, edi
        c.eax = R32(c.eax);  // 004C840E mov eax, [eax]
        Push(c, c.eax);  // 004C8410 push eax
        CallAt(c, R32(0x922210u), 0x004C8417);  // 004C8411 call [0x00922210]
        c.esp = c.esp + 0x4u;  // 004C8417 add esp, 0x04
        if (c.eax != 0) goto loc_004C8432;  // 004C841C jnz 0x004C8432
    }
    c.ebx = R32(0x921D6Cu);  // 004C841E mov ebx, [0x00921D6C]
    c.eax = R32(c.ebx + 0x93Cu);  // 004C8424 mov eax, [ebx+0x93C]
    c.esi = c.esi + 1u;  // 004C842A inc esi
    c.ebp = c.ebp + 1u;  // 004C842B inc ebp
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_004C83B0;  // 004C842E jl 0x004C83B0
    goto loc_004C848F;  // 004C8430 jmp 0x004C848F
loc_004C8432:
    c.edi = R32(0x921D6Cu);  // 004C8432 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x93Cu);  // 004C8438 mov eax, [edi+0x93C]
    c.edi = c.edi + 0x934u;  // 004C843E add edi, 0x934
    if (c.esi >= c.eax) {  // 004C8446 jb 0x004C8457
        c.ecx = c.esi + 0x4u;  // 004C8448 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 004C844B push ecx
        c.edx = c.esi + 0x1u;  // 004C844C lea edx, [esi+0x01]
        Push(c, c.edx);  // 004C844F push edx
        c.ecx = c.edi;  // 004C8450 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004C8457);  // 004C8452 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004C8457 mov eax, [edi]
    c.ecx = R32(c.eax + c.esi * 4);  // 004C8459 mov ecx, [eax+esi*4]
    c.esi = c.eax + c.esi * 4;  // 004C845C lea esi, [eax+esi*4]
    Push(c, c.ecx);  // 004C845F push ecx
    c.edx = c.esp + 0x40u;  // 004C8460 lea edx, [esp+0x40]
    Push(c, c.edx);  // 004C8464 push edx
    CallAt(c, R32(0x922B20u), 0x004C846B);  // 004C8465 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004C846B mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 004C846D mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 004C8471 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x2Cu;  // 004C8474 lea ecx, [esp+0x2C]
    W32(c.esp + 0x30u, c.edx);  // 004C8478 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 004C847C mov eax, [eax+0x08]
    Push(c, c.ecx);  // 004C847F push ecx
    Push(c, 0xDu);  // 004C8480 push 0x0D
    W32(c.esp + 0x3Cu, c.eax);  // 004C8482 mov [esp+0x3C], eax
    CallAt(c, R32(0x9222CCu), 0x004C848C);  // 004C8486 call [0x009222CC]
    c.esp = c.esp + 0x10u;  // 004C848C add esp, 0x10
loc_004C848F:
    c.ebp = R32(c.esp + 0x10u);  // 004C848F mov ebp, [esp+0x10]
    c.edi = R32(c.esp + 0x1Cu);  // 004C8493 mov edi, [esp+0x1C]
loc_004C8497:
    Push(c, 0x3F000000u);  // 004C8497 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004C84A1);  // 004C849C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004C84A1 add esp, 0x04
    c.ebx = 0u;  // 004C84A4 xor ebx, ebx
    goto loc_004C8350;  // 004C84A6 jmp 0x004C8350
loc_004C84AB:
    Push(c, c.edi);  // 004C84AB push edi
    CallAt(c, R32(0x922214u), 0x004C84B2);  // 004C84AC call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C84B2 add esp, 0x04
    if (c.eax == 0) goto loc_004C8513;  // 004C84B7 jz 0x004C8513
    c.esp = c.esp;  // 004C84B9 lea esp, [esp]
loc_004C84C0:
    Push(c, c.edi);  // 004C84C0 push edi
    CallAt(c, R32(0x922210u), 0x004C84C7);  // 004C84C1 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004C84C7 add esp, 0x04
    if (c.eax == 0) goto loc_004C8513;  // 004C84CC jz 0x004C8513
    c.edx = c.esp + 0x3Cu;  // 004C84CE lea edx, [esp+0x3C]
    Push(c, c.edi);  // 004C84D2 push edi
    Push(c, c.edx);  // 004C84D3 push edx
    CallAt(c, R32(0x922B20u), 0x004C84DA);  // 004C84D4 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004C84DA mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 004C84DC mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 004C84E0 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x2Cu;  // 004C84E3 lea ecx, [esp+0x2C]
    W32(c.esp + 0x30u, c.edx);  // 004C84E7 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 004C84EB mov eax, [eax+0x08]
    Push(c, c.ecx);  // 004C84EE push ecx
    Push(c, 0xDu);  // 004C84EF push 0x0D
    W32(c.esp + 0x3Cu, c.eax);  // 004C84F1 mov [esp+0x3C], eax
    CallAt(c, R32(0x9222CCu), 0x004C84FB);  // 004C84F5 call [0x009222CC]
    Push(c, 0x3F000000u);  // 004C84FB push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004C8505);  // 004C8500 call 0x0011E4F0
    Push(c, c.edi);  // 004C8505 push edi
    CallAt(c, R32(0x922214u), 0x004C850C);  // 004C8506 call [0x00922214]
    c.esp = c.esp + 0x18u;  // 004C850C add esp, 0x18
    if (c.eax != 0) goto loc_004C84C0;  // 004C8511 jnz 0x004C84C0
loc_004C8513:
    Push(c, c.ebp);  // 004C8513 push ebp
    CallAt(c, R32(0x922214u), 0x004C851A);  // 004C8514 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C851A add esp, 0x04
    if (c.eax == 0) goto loc_004C855F;  // 004C851F jz 0x004C855F
    Push(c, c.ebp);  // 004C8521 push ebp
    CallAt(c, R32(0x922210u), 0x004C8528);  // 004C8522 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004C8528 add esp, 0x04
    if (c.eax == 0) goto loc_004C855F;  // 004C852D jz 0x004C855F
    c.edx = c.esp + 0x3Cu;  // 004C852F lea edx, [esp+0x3C]
    Push(c, c.ebp);  // 004C8533 push ebp
    Push(c, c.edx);  // 004C8534 push edx
    CallAt(c, R32(0x922B20u), 0x004C853B);  // 004C8535 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004C853B mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 004C853D mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 004C8541 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x2Cu;  // 004C8544 lea ecx, [esp+0x2C]
    W32(c.esp + 0x30u, c.edx);  // 004C8548 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 004C854C mov eax, [eax+0x08]
    Push(c, c.ecx);  // 004C854F push ecx
    Push(c, 0xDu);  // 004C8550 push 0x0D
    W32(c.esp + 0x3Cu, c.eax);  // 004C8552 mov [esp+0x3C], eax
    CallAt(c, R32(0x9222CCu), 0x004C855C);  // 004C8556 call [0x009222CC]
    c.esp = c.esp + 0x10u;  // 004C855C add esp, 0x10
loc_004C855F:
    c.ecx = R32(0x921D6Cu);  // 004C855F mov ecx, [0x00921D6C]
    if (R32(c.ecx + 0x8ACu) == c.ebx) {  // 004C856B jnz 0x004C8589
        c.edx = R32(c.ecx + 0x4u);  // 004C856D mov edx, [ecx+0x04]
        c.eax = 0x555F606Bu;  // 004C8570 mov eax, 0x555F606B
        Push(c, c.eax);  // 004C8575 push eax
        Push(c, c.ecx);  // 004C8576 push ecx
        c.eax = c.esp;  // 004C8577 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 004C8579 mov [esp+0x28], esp
        W32(c.eax, c.edx);  // 004C857D mov [eax], edx
        CallAt(c, 0x0011E570, 0x004C8584);  // 004C857F call 0x0011E570
        c.esp = c.esp + 0x8u;  // 004C8584 add esp, 0x08
        goto loc_004C8592;  // 004C8587 jmp 0x004C8592
    }
    Push(c, c.ebx);  // 004C8589 push ebx
    CallAt(c, 0x0011E540, 0x004C858F);  // 004C858A call 0x0011E540
    c.esp = c.esp + 0x4u;  // 004C858F add esp, 0x04
loc_004C8592:
    c.eax = R32(0x921D6Cu);  // 004C8592 mov eax, [0x00921D6C]
    c.esp = c.esp - 0xCu;  // 004C8597 sub esp, 0x0C
    c.ecx = c.esp;  // 004C859A mov ecx, esp
    c.eax = c.eax + 0x878u;  // 004C859C add eax, 0x878
    W32(c.esp + 0x2Cu, c.esp);  // 004C85A1 mov [esp+0x2C], esp
    Push(c, c.eax);  // 004C85A5 push eax
    W32(c.ecx, c.ebx);  // 004C85A6 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 004C85A8 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 004C85AB mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x004C85B3);  // 004C85AE call 0x0045C270
    c.eax = c.esp + 0x28u;  // 004C85B3 lea eax, [esp+0x28]
    Push(c, c.eax);  // 004C85B7 push eax
    CallAt(c, 0x004C6750, 0x004C85BD);  // 004C85B8 call 0x004C6750
    c.eax = R32(c.eax);  // 004C85BD mov eax, [eax]
    c.ecx = 0u;  // 004C85BF xor ecx, ecx
    c.esp = c.esp + 0x10u;  // 004C85C1 add esp, 0x10
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 004C85C6 setnle cl
    c.eax = c.ecx;  // 004C85C9 mov eax, ecx
    if (c.eax == c.ebx) goto loc_004C86E6;  // 004C85CD jz 0x004C86E6
    c.ebx = R32(0x921D6Cu);  // 004C85D3 mov ebx, [0x00921D6C]
    c.eax = R32(c.ebx + 0x880u);  // 004C85D9 mov eax, [ebx+0x880]
    c.esi = 0u;  // 004C85DF xor esi, esi
    if (int32_t(c.eax) <= 0) goto loc_004C86D2;  // 004C85E3 jle 0x004C86D2
    c.ebp = 0x1u;  // 004C85E9 mov ebp, 0x01
    c.edi = c.edi;  // 004C85EE mov edi, edi
loc_004C85F0:
    c.eax = R32(c.ebx + 0x880u);  // 004C85F0 mov eax, [ebx+0x880]
    c.ebx = c.ebx + 0x878u;  // 004C85F6 add ebx, 0x878
    if (c.esi >= c.eax) {  // 004C85FE jb 0x004C860C
        c.edx = c.ebp + 0x3u;  // 004C8600 lea edx, [ebp+0x03]
        Push(c, c.edx);  // 004C8603 push edx
        Push(c, c.ebp);  // 004C8604 push ebp
        c.ecx = c.ebx;  // 004C8605 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x004C860C);  // 004C8607 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 004C860C mov eax, [ebx]
    c.edi = c.esi * 4;  // 004C860E lea edi, [esi*4]
    c.eax = c.eax + c.edi;  // 004C8615 add eax, edi
    c.eax = R32(c.eax);  // 004C8617 mov eax, [eax]
    Push(c, c.eax);  // 004C8619 push eax
    CallAt(c, R32(0x922214u), 0x004C8620);  // 004C861A call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C8620 add esp, 0x04
    if (c.eax != 0) {  // 004C8625 jz 0x004C865D
        c.ebx = R32(0x921D6Cu);  // 004C8627 mov ebx, [0x00921D6C]
        c.eax = R32(c.ebx + 0x880u);  // 004C862D mov eax, [ebx+0x880]
        c.ebx = c.ebx + 0x878u;  // 004C8633 add ebx, 0x878
        if (c.esi >= c.eax) {  // 004C863B jb 0x004C8649
            c.ecx = c.ebp + 0x3u;  // 004C863D lea ecx, [ebp+0x03]
            Push(c, c.ecx);  // 004C8640 push ecx
            Push(c, c.ebp);  // 004C8641 push ebp
            c.ecx = c.ebx;  // 004C8642 mov ecx, ebx
            CallAt(c, 0x00015A90, 0x004C8649);  // 004C8644 call 0x00015A90
        }
        c.eax = R32(c.ebx);  // 004C8649 mov eax, [ebx]
        c.eax = c.eax + c.edi;  // 004C864B add eax, edi
        c.eax = R32(c.eax);  // 004C864D mov eax, [eax]
        Push(c, c.eax);  // 004C864F push eax
        CallAt(c, R32(0x922210u), 0x004C8656);  // 004C8650 call [0x00922210]
        c.esp = c.esp + 0x4u;  // 004C8656 add esp, 0x04
        if (c.eax != 0) goto loc_004C8671;  // 004C865B jnz 0x004C8671
    }
    c.ebx = R32(0x921D6Cu);  // 004C865D mov ebx, [0x00921D6C]
    c.eax = R32(c.ebx + 0x880u);  // 004C8663 mov eax, [ebx+0x880]
    c.esi = c.esi + 1u;  // 004C8669 inc esi
    c.ebp = c.ebp + 1u;  // 004C866A inc ebp
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_004C85F0;  // 004C866D jl 0x004C85F0
    goto loc_004C86CE;  // 004C866F jmp 0x004C86CE
loc_004C8671:
    c.edi = R32(0x921D6Cu);  // 004C8671 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x880u);  // 004C8677 mov eax, [edi+0x880]
    c.edi = c.edi + 0x878u;  // 004C867D add edi, 0x878
    if (c.esi >= c.eax) {  // 004C8685 jb 0x004C8696
        c.eax = c.esi + 0x4u;  // 004C8687 lea eax, [esi+0x04]
        Push(c, c.eax);  // 004C868A push eax
        c.ecx = c.esi + 0x1u;  // 004C868B lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 004C868E push ecx
        c.ecx = c.edi;  // 004C868F mov ecx, edi
        CallAt(c, 0x00015A90, 0x004C8696);  // 004C8691 call 0x00015A90
    }
    c.edx = R32(c.edi);  // 004C8696 mov edx, [edi]
    c.eax = R32(c.edx + c.esi * 4);  // 004C8698 mov eax, [edx+esi*4]
    c.esi = c.edx + c.esi * 4;  // 004C869B lea esi, [edx+esi*4]
    Push(c, c.eax);  // 004C869E push eax
    c.ecx = c.esp + 0x40u;  // 004C869F lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 004C86A3 push ecx
    CallAt(c, R32(0x922B20u), 0x004C86AA);  // 004C86A4 call [0x00922B20]
    c.edx = R32(c.eax);  // 004C86AA mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 004C86AC mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 004C86B0 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 004C86B3 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 004C86B7 mov edx, [eax+0x08]
    c.eax = c.esp + 0x2Cu;  // 004C86BA lea eax, [esp+0x2C]
    Push(c, c.eax);  // 004C86BE push eax
    Push(c, 0xDu);  // 004C86BF push 0x0D
    W32(c.esp + 0x3Cu, c.edx);  // 004C86C1 mov [esp+0x3C], edx
    CallAt(c, R32(0x9222CCu), 0x004C86CB);  // 004C86C5 call [0x009222CC]
    c.esp = c.esp + 0x10u;  // 004C86CB add esp, 0x10
loc_004C86CE:
    c.ebp = R32(c.esp + 0x10u);  // 004C86CE mov ebp, [esp+0x10]
loc_004C86D2:
    Push(c, 0x3F000000u);  // 004C86D2 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004C86DC);  // 004C86D7 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004C86DC add esp, 0x04
    c.ebx = 0u;  // 004C86DF xor ebx, ebx
    goto loc_004C8592;  // 004C86E1 jmp 0x004C8592
loc_004C86E6:
    Push(c, c.ebp);  // 004C86E6 push ebp
    CallAt(c, R32(0x922214u), 0x004C86ED);  // 004C86E7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C86ED add esp, 0x04
    if (c.eax == 0) goto loc_004C8747;  // 004C86F2 jz 0x004C8747
loc_004C86F4:
    Push(c, c.ebp);  // 004C86F4 push ebp
    CallAt(c, R32(0x922210u), 0x004C86FB);  // 004C86F5 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004C86FB add esp, 0x04
    if (c.eax == 0) goto loc_004C8747;  // 004C8700 jz 0x004C8747
    c.ecx = c.esp + 0x3Cu;  // 004C8702 lea ecx, [esp+0x3C]
    Push(c, c.ebp);  // 004C8706 push ebp
    Push(c, c.ecx);  // 004C8707 push ecx
    CallAt(c, R32(0x922B20u), 0x004C870E);  // 004C8708 call [0x00922B20]
    c.edx = R32(c.eax);  // 004C870E mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 004C8710 mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 004C8714 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 004C8717 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 004C871B mov edx, [eax+0x08]
    c.eax = c.esp + 0x2Cu;  // 004C871E lea eax, [esp+0x2C]
    Push(c, c.eax);  // 004C8722 push eax
    Push(c, 0xDu);  // 004C8723 push 0x0D
    W32(c.esp + 0x3Cu, c.edx);  // 004C8725 mov [esp+0x3C], edx
    CallAt(c, R32(0x9222CCu), 0x004C872F);  // 004C8729 call [0x009222CC]
    Push(c, 0x3F000000u);  // 004C872F push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004C8739);  // 004C8734 call 0x0011E4F0
    Push(c, c.ebp);  // 004C8739 push ebp
    CallAt(c, R32(0x922214u), 0x004C8740);  // 004C873A call [0x00922214]
    c.esp = c.esp + 0x18u;  // 004C8740 add esp, 0x18
    if (c.eax != 0) goto loc_004C86F4;  // 004C8745 jnz 0x004C86F4
loc_004C8747:
    c.edi = R32(c.esp + 0x14u);  // 004C8747 mov edi, [esp+0x14]
    Push(c, c.edi);  // 004C874B push edi
    CallAt(c, R32(0x922214u), 0x004C8752);  // 004C874C call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C8752 add esp, 0x04
    if (c.eax == 0) goto loc_004C8797;  // 004C8757 jz 0x004C8797
    Push(c, c.edi);  // 004C8759 push edi
    CallAt(c, R32(0x922210u), 0x004C8760);  // 004C875A call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004C8760 add esp, 0x04
    if (c.eax == 0) goto loc_004C8797;  // 004C8765 jz 0x004C8797
    c.ecx = c.esp + 0x3Cu;  // 004C8767 lea ecx, [esp+0x3C]
    Push(c, c.edi);  // 004C876B push edi
    Push(c, c.ecx);  // 004C876C push ecx
    CallAt(c, R32(0x922B20u), 0x004C8773);  // 004C876D call [0x00922B20]
    c.edx = R32(c.eax);  // 004C8773 mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 004C8775 mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 004C8779 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 004C877C mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 004C8780 mov edx, [eax+0x08]
    c.eax = c.esp + 0x2Cu;  // 004C8783 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 004C8787 push eax
    Push(c, 0xDu);  // 004C8788 push 0x0D
    W32(c.esp + 0x3Cu, c.edx);  // 004C878A mov [esp+0x3C], edx
    CallAt(c, R32(0x9222CCu), 0x004C8794);  // 004C878E call [0x009222CC]
    c.esp = c.esp + 0x10u;  // 004C8794 add esp, 0x10
loc_004C8797:
    c.ecx = R32(0x921D6Cu);  // 004C8797 mov ecx, [0x00921D6C]
    if (R32(c.ecx + 0x884u) == c.ebx) {  // 004C87A3 jnz 0x004C87C1
        c.eax = 0x55DF606Bu;  // 004C87A5 mov eax, 0x55DF606B
        Push(c, c.eax);  // 004C87AA push eax
        Push(c, c.ecx);  // 004C87AB push ecx
        c.ecx = R32(c.ecx + 0x4u);  // 004C87AC mov ecx, [ecx+0x04]
        c.eax = c.esp;  // 004C87AF mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 004C87B1 mov [esp+0x28], esp
        W32(c.eax, c.ecx);  // 004C87B5 mov [eax], ecx
        CallAt(c, 0x0011E570, 0x004C87BC);  // 004C87B7 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 004C87BC add esp, 0x08
        goto loc_004C87D0;  // 004C87BF jmp 0x004C87D0
    }
    Push(c, c.ebx);  // 004C87C1 push ebx
    CallAt(c, 0x0011E540, 0x004C87C7);  // 004C87C2 call 0x0011E540
loc_004C87C7:
    c.esp = c.esp + 0x4u;  // 004C87C7 add esp, 0x04
    c.ebx = c.ebx;  // 004C87CA lea ebx, [ebx]
loc_004C87D0:
    c.eax = R32(0x921D6Cu);  // 004C87D0 mov eax, [0x00921D6C]
    c.esp = c.esp - 0xCu;  // 004C87D5 sub esp, 0x0C
    c.ecx = c.esp;  // 004C87D8 mov ecx, esp
    c.eax = c.eax + 0x8DCu;  // 004C87DA add eax, 0x8DC
    W32(c.esp + 0x2Cu, c.esp);  // 004C87DF mov [esp+0x2C], esp
    Push(c, c.eax);  // 004C87E3 push eax
    W32(c.ecx, c.ebx);  // 004C87E4 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 004C87E6 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 004C87E9 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x004C87F1);  // 004C87EC call 0x0045C270
    c.edx = c.esp + 0x28u;  // 004C87F1 lea edx, [esp+0x28]
    Push(c, c.edx);  // 004C87F5 push edx
    CallAt(c, 0x004C6750, 0x004C87FB);  // 004C87F6 call 0x004C6750
    c.ecx = R32(c.eax);  // 004C87FB mov ecx, [eax]
    c.esp = c.esp + 0x10u;  // 004C87FD add esp, 0x10
    if (int32_t(c.ecx) <= int32_t(c.ebx)) goto loc_004C8923;  // 004C8802 jle 0x004C8923
    c.eax = R32(0x921D6Cu);  // 004C8808 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x8E4u);  // 004C880D mov ecx, [eax+0x8E4]
    c.esi = 0u;  // 004C8813 xor esi, esi
    if (int32_t(c.ecx) <= int32_t(c.ebx)) goto loc_004C8914;  // 004C8817 jle 0x004C8914
    c.ebp = 0x1u;  // 004C881D mov ebp, 0x01
loc_004C8822:
    c.ebx = c.eax + 0x8DCu;  // 004C8822 lea ebx, [eax+0x8DC]
    if (c.esi >= R32(c.ebx + 0x8u)) {  // 004C882B jb 0x004C8839
        c.eax = c.ebp + 0x3u;  // 004C882D lea eax, [ebp+0x03]
        Push(c, c.eax);  // 004C8830 push eax
        Push(c, c.ebp);  // 004C8831 push ebp
        c.ecx = c.ebx;  // 004C8832 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x004C8839);  // 004C8834 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 004C8839 mov eax, [ebx]
    c.edi = c.esi * 4;  // 004C883B lea edi, [esi*4]
    c.ecx = R32(c.eax + c.edi * 1);  // 004C8842 mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 004C8845 add eax, edi
    Push(c, c.ecx);  // 004C8847 push ecx
    CallAt(c, R32(0x922214u), 0x004C884E);  // 004C8848 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C884E add esp, 0x04
    if (c.eax != 0) {  // 004C8853 jz 0x004C888B
        c.ebx = R32(0x921D6Cu);  // 004C8855 mov ebx, [0x00921D6C]
        c.eax = R32(c.ebx + 0x8E4u);  // 004C885B mov eax, [ebx+0x8E4]
        c.ebx = c.ebx + 0x8DCu;  // 004C8861 add ebx, 0x8DC
        if (c.esi >= c.eax) {  // 004C8869 jb 0x004C8877
            c.edx = c.ebp + 0x3u;  // 004C886B lea edx, [ebp+0x03]
            Push(c, c.edx);  // 004C886E push edx
            Push(c, c.ebp);  // 004C886F push ebp
            c.ecx = c.ebx;  // 004C8870 mov ecx, ebx
            CallAt(c, 0x00015A90, 0x004C8877);  // 004C8872 call 0x00015A90
        }
        c.eax = R32(c.ebx);  // 004C8877 mov eax, [ebx]
        c.eax = c.eax + c.edi;  // 004C8879 add eax, edi
        c.eax = R32(c.eax);  // 004C887B mov eax, [eax]
        Push(c, c.eax);  // 004C887D push eax
        CallAt(c, R32(0x922210u), 0x004C8884);  // 004C887E call [0x00922210]
        c.esp = c.esp + 0x4u;  // 004C8884 add esp, 0x04
        if (c.eax != 0) goto loc_004C88B1;  // 004C8889 jnz 0x004C88B1
    }
    c.eax = R32(0x921D6Cu);  // 004C888B mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x8E4u);  // 004C8890 mov ecx, [eax+0x8E4]
    c.esi = c.esi + 1u;  // 004C8896 inc esi
    c.ebp = c.ebp + 1u;  // 004C8897 inc ebp
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_004C8822;  // 004C889A jl 0x004C8822
    c.edi = R32(c.esp + 0x14u);  // 004C889C mov edi, [esp+0x14]
    Push(c, 0x3F000000u);  // 004C88A0 push 0x3F000000
    c.ebx = 0u;  // 004C88A5 xor ebx, ebx
    CallAt(c, 0x0011E4F0, 0x004C88AC);  // 004C88A7 call 0x0011E4F0
    goto loc_004C87C7;  // 004C88AC jmp 0x004C87C7
loc_004C88B1:
    c.edi = R32(0x921D6Cu);  // 004C88B1 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x8E4u);  // 004C88B7 mov eax, [edi+0x8E4]
    c.edi = c.edi + 0x8DCu;  // 004C88BD add edi, 0x8DC
    if (c.esi >= c.eax) {  // 004C88C5 jb 0x004C88D6
        c.ecx = c.esi + 0x4u;  // 004C88C7 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 004C88CA push ecx
        c.edx = c.esi + 0x1u;  // 004C88CB lea edx, [esi+0x01]
        Push(c, c.edx);  // 004C88CE push edx
        c.ecx = c.edi;  // 004C88CF mov ecx, edi
        CallAt(c, 0x00015A90, 0x004C88D6);  // 004C88D1 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004C88D6 mov eax, [edi]
    c.ecx = R32(c.eax + c.esi * 4);  // 004C88D8 mov ecx, [eax+esi*4]
    c.eax = c.eax + c.esi * 4;  // 004C88DB lea eax, [eax+esi*4]
    Push(c, c.ecx);  // 004C88DE push ecx
    c.edx = c.esp + 0x40u;  // 004C88DF lea edx, [esp+0x40]
    Push(c, c.edx);  // 004C88E3 push edx
    CallAt(c, R32(0x922B20u), 0x004C88EA);  // 004C88E4 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004C88EA mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 004C88EC mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 004C88F0 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x2Cu;  // 004C88F3 lea ecx, [esp+0x2C]
    W32(c.esp + 0x30u, c.edx);  // 004C88F7 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 004C88FB mov eax, [eax+0x08]
    Push(c, c.ecx);  // 004C88FE push ecx
    Push(c, 0xDu);  // 004C88FF push 0x0D
    W32(c.esp + 0x3Cu, c.eax);  // 004C8901 mov [esp+0x3C], eax
    CallAt(c, R32(0x9222CCu), 0x004C890B);  // 004C8905 call [0x009222CC]
    c.edi = R32(c.esp + 0x24u);  // 004C890B mov edi, [esp+0x24]
    c.esp = c.esp + 0x10u;  // 004C890F add esp, 0x10
    c.ebx = 0u;  // 004C8912 xor ebx, ebx
loc_004C8914:
    Push(c, 0x3F000000u);  // 004C8914 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004C891E);  // 004C8919 call 0x0011E4F0
    goto loc_004C87C7;  // 004C891E jmp 0x004C87C7
loc_004C8923:
    Push(c, c.edi);  // 004C8923 push edi
    CallAt(c, R32(0x922214u), 0x004C892A);  // 004C8924 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C892A add esp, 0x04
    if (c.eax == 0) goto loc_004C8984;  // 004C892F jz 0x004C8984
loc_004C8931:
    Push(c, c.edi);  // 004C8931 push edi
    CallAt(c, R32(0x922210u), 0x004C8938);  // 004C8932 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004C8938 add esp, 0x04
    if (c.eax == 0) goto loc_004C8984;  // 004C893D jz 0x004C8984
    c.edx = c.esp + 0x48u;  // 004C893F lea edx, [esp+0x48]
    Push(c, c.edi);  // 004C8943 push edi
    Push(c, c.edx);  // 004C8944 push edx
    CallAt(c, R32(0x922B20u), 0x004C894B);  // 004C8945 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004C894B mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 004C894D mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 004C8951 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x38u;  // 004C8954 lea ecx, [esp+0x38]
    W32(c.esp + 0x3Cu, c.edx);  // 004C8958 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 004C895C mov eax, [eax+0x08]
    Push(c, c.ecx);  // 004C895F push ecx
    Push(c, 0xDu);  // 004C8960 push 0x0D
    W32(c.esp + 0x48u, c.eax);  // 004C8962 mov [esp+0x48], eax
    CallAt(c, R32(0x9222CCu), 0x004C896C);  // 004C8966 call [0x009222CC]
    Push(c, 0x3F000000u);  // 004C896C push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004C8976);  // 004C8971 call 0x0011E4F0
    Push(c, c.edi);  // 004C8976 push edi
    CallAt(c, R32(0x922214u), 0x004C897D);  // 004C8977 call [0x00922214]
    c.esp = c.esp + 0x18u;  // 004C897D add esp, 0x18
    if (c.eax != 0) goto loc_004C8931;  // 004C8982 jnz 0x004C8931
loc_004C8984:
    c.eax = R32(0x921D6Cu);  // 004C8984 mov eax, [0x00921D6C]
    if (c.eax != c.ebx) {  // 004C898B jz 0x004C8992
        c.eax = c.eax + 0x4u;  // 004C898D add eax, 0x04
        goto loc_004C8994;  // 004C8990 jmp 0x004C8994
    }
    c.eax = 0u;  // 004C8992 xor eax, eax
loc_004C8994:
    c.edx = R32(c.eax);  // 004C8994 mov edx, [eax]
    Push(c, 0x98977C12u);  // 004C8996 push 0x98977C12
    Push(c, c.edx);  // 004C899B push edx
    CallAt(c, R32(0x9221A4u), 0x004C89A2);  // 004C899C call [0x009221A4]
    c.ecx = R32(c.esp + 0x5Cu);  // 004C89A2 mov ecx, [esp+0x5C]
    c.esp = c.esp + 0x8u;  // 004C89A6 add esp, 0x08
    c.edi = Pop(c);  // 004C89A9 pop edi
    c.esi = Pop(c);  // 004C89AA pop esi
    c.ebp = Pop(c);  // 004C89AB pop ebp
    W32(c.fs_base, c.ecx);  // 004C89AC mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004C89B3 pop ebx
    c.esp = c.esp + 0x50u;  // 004C89B4 add esp, 0x50
    return Ret(c);  // 004C89B7 ret
}

// BroLvl_tunisia_Event7FlakObjective_WaitLoop_4C834D (004C834D): a piece of BroLvl_tunisia_Event7FlakObjective (+0x11D); calls PtrVector_Assign_PROLOGUE_45C270, BroLvl_tunisia_SpawnArray, DynArray_Resize, Scr_Wait, Scr_WaitTill, Scr_WaitFrames; the script interface's 0x922214, 0x922210, 0x922B20, 0x9222CC, 0x9221A4; a loop
void BroLvl_tunisia_Event7FlakObjective_WaitLoop_4C834D(X86Context& c) {
    c.ecx = c.ecx;  // 004C834D lea ecx, [ecx]
loc_004C8350:
    c.eax = R32(0x921D6Cu);  // 004C8350 mov eax, [0x00921D6C]
    c.esp = c.esp - 0xCu;  // 004C8355 sub esp, 0x0C
    c.ecx = c.esp;  // 004C8358 mov ecx, esp
    c.eax = c.eax + 0x934u;  // 004C835A add eax, 0x934
    W32(c.esp + 0x24u, c.esp);  // 004C835F mov [esp+0x24], esp
    Push(c, c.eax);  // 004C8363 push eax
    W32(c.ecx, c.ebx);  // 004C8364 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 004C8366 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 004C8369 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x004C8371);  // 004C836C call 0x0045C270
    c.ecx = c.esp + 0x2Cu;  // 004C8371 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 004C8375 push ecx
    CallAt(c, 0x004C6750, 0x004C837B);  // 004C8376 call 0x004C6750
    c.eax = R32(c.eax);  // 004C837B mov eax, [eax]
    c.edx = 0u;  // 004C837D xor edx, edx
    c.esp = c.esp + 0x10u;  // 004C837F add esp, 0x10
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 004C8384 setnle dl
    c.eax = c.edx;  // 004C8387 mov eax, edx
    if (c.eax == c.ebx) goto loc_004C84AB;  // 004C838B jz 0x004C84AB
    c.ebx = R32(0x921D6Cu);  // 004C8391 mov ebx, [0x00921D6C]
    c.eax = R32(c.ebx + 0x93Cu);  // 004C8397 mov eax, [ebx+0x93C]
    c.esi = 0u;  // 004C839D xor esi, esi
    if (int32_t(c.eax) <= 0) goto loc_004C8497;  // 004C83A1 jle 0x004C8497
    c.ebp = 0x1u;  // 004C83A7 mov ebp, 0x01
    c.esp = c.esp;  // 004C83AC lea esp, [esp]
loc_004C83B0:
    c.eax = R32(c.ebx + 0x93Cu);  // 004C83B0 mov eax, [ebx+0x93C]
    c.ebx = c.ebx + 0x934u;  // 004C83B6 add ebx, 0x934
    if (c.esi >= c.eax) {  // 004C83BE jb 0x004C83CC
        c.eax = c.ebp + 0x3u;  // 004C83C0 lea eax, [ebp+0x03]
        Push(c, c.eax);  // 004C83C3 push eax
        Push(c, c.ebp);  // 004C83C4 push ebp
        c.ecx = c.ebx;  // 004C83C5 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x004C83CC);  // 004C83C7 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 004C83CC mov eax, [ebx]
    c.edi = c.esi * 4;  // 004C83CE lea edi, [esi*4]
    c.ecx = R32(c.eax + c.edi * 1);  // 004C83D5 mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 004C83D8 add eax, edi
    Push(c, c.ecx);  // 004C83DA push ecx
    CallAt(c, R32(0x922214u), 0x004C83E1);  // 004C83DB call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C83E1 add esp, 0x04
    if (c.eax != 0) {  // 004C83E6 jz 0x004C841E
        c.ebx = R32(0x921D6Cu);  // 004C83E8 mov ebx, [0x00921D6C]
        c.eax = R32(c.ebx + 0x93Cu);  // 004C83EE mov eax, [ebx+0x93C]
        c.ebx = c.ebx + 0x934u;  // 004C83F4 add ebx, 0x934
        if (c.esi >= c.eax) {  // 004C83FC jb 0x004C840A
            c.edx = c.ebp + 0x3u;  // 004C83FE lea edx, [ebp+0x03]
            Push(c, c.edx);  // 004C8401 push edx
            Push(c, c.ebp);  // 004C8402 push ebp
            c.ecx = c.ebx;  // 004C8403 mov ecx, ebx
            CallAt(c, 0x00015A90, 0x004C840A);  // 004C8405 call 0x00015A90
        }
        c.eax = R32(c.ebx);  // 004C840A mov eax, [ebx]
        c.eax = c.eax + c.edi;  // 004C840C add eax, edi
        c.eax = R32(c.eax);  // 004C840E mov eax, [eax]
        Push(c, c.eax);  // 004C8410 push eax
        CallAt(c, R32(0x922210u), 0x004C8417);  // 004C8411 call [0x00922210]
        c.esp = c.esp + 0x4u;  // 004C8417 add esp, 0x04
        if (c.eax != 0) goto loc_004C8432;  // 004C841C jnz 0x004C8432
    }
    c.ebx = R32(0x921D6Cu);  // 004C841E mov ebx, [0x00921D6C]
    c.eax = R32(c.ebx + 0x93Cu);  // 004C8424 mov eax, [ebx+0x93C]
    c.esi = c.esi + 1u;  // 004C842A inc esi
    c.ebp = c.ebp + 1u;  // 004C842B inc ebp
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_004C83B0;  // 004C842E jl 0x004C83B0
    goto loc_004C848F;  // 004C8430 jmp 0x004C848F
loc_004C8432:
    c.edi = R32(0x921D6Cu);  // 004C8432 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x93Cu);  // 004C8438 mov eax, [edi+0x93C]
    c.edi = c.edi + 0x934u;  // 004C843E add edi, 0x934
    if (c.esi >= c.eax) {  // 004C8446 jb 0x004C8457
        c.ecx = c.esi + 0x4u;  // 004C8448 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 004C844B push ecx
        c.edx = c.esi + 0x1u;  // 004C844C lea edx, [esi+0x01]
        Push(c, c.edx);  // 004C844F push edx
        c.ecx = c.edi;  // 004C8450 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004C8457);  // 004C8452 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004C8457 mov eax, [edi]
    c.ecx = R32(c.eax + c.esi * 4);  // 004C8459 mov ecx, [eax+esi*4]
    c.esi = c.eax + c.esi * 4;  // 004C845C lea esi, [eax+esi*4]
    Push(c, c.ecx);  // 004C845F push ecx
    c.edx = c.esp + 0x40u;  // 004C8460 lea edx, [esp+0x40]
    Push(c, c.edx);  // 004C8464 push edx
    CallAt(c, R32(0x922B20u), 0x004C846B);  // 004C8465 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004C846B mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 004C846D mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 004C8471 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x2Cu;  // 004C8474 lea ecx, [esp+0x2C]
    W32(c.esp + 0x30u, c.edx);  // 004C8478 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 004C847C mov eax, [eax+0x08]
    Push(c, c.ecx);  // 004C847F push ecx
    Push(c, 0xDu);  // 004C8480 push 0x0D
    W32(c.esp + 0x3Cu, c.eax);  // 004C8482 mov [esp+0x3C], eax
    CallAt(c, R32(0x9222CCu), 0x004C848C);  // 004C8486 call [0x009222CC]
    c.esp = c.esp + 0x10u;  // 004C848C add esp, 0x10
loc_004C848F:
    c.ebp = R32(c.esp + 0x10u);  // 004C848F mov ebp, [esp+0x10]
    c.edi = R32(c.esp + 0x1Cu);  // 004C8493 mov edi, [esp+0x1C]
loc_004C8497:
    Push(c, 0x3F000000u);  // 004C8497 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004C84A1);  // 004C849C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004C84A1 add esp, 0x04
    c.ebx = 0u;  // 004C84A4 xor ebx, ebx
    goto loc_004C8350;  // 004C84A6 jmp 0x004C8350
loc_004C84AB:
    Push(c, c.edi);  // 004C84AB push edi
    CallAt(c, R32(0x922214u), 0x004C84B2);  // 004C84AC call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C84B2 add esp, 0x04
    if (c.eax == 0) goto loc_004C8513;  // 004C84B7 jz 0x004C8513
    c.esp = c.esp;  // 004C84B9 lea esp, [esp]
loc_004C84C0:
    Push(c, c.edi);  // 004C84C0 push edi
    CallAt(c, R32(0x922210u), 0x004C84C7);  // 004C84C1 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004C84C7 add esp, 0x04
    if (c.eax == 0) goto loc_004C8513;  // 004C84CC jz 0x004C8513
    c.edx = c.esp + 0x3Cu;  // 004C84CE lea edx, [esp+0x3C]
    Push(c, c.edi);  // 004C84D2 push edi
    Push(c, c.edx);  // 004C84D3 push edx
    CallAt(c, R32(0x922B20u), 0x004C84DA);  // 004C84D4 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004C84DA mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 004C84DC mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 004C84E0 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x2Cu;  // 004C84E3 lea ecx, [esp+0x2C]
    W32(c.esp + 0x30u, c.edx);  // 004C84E7 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 004C84EB mov eax, [eax+0x08]
    Push(c, c.ecx);  // 004C84EE push ecx
    Push(c, 0xDu);  // 004C84EF push 0x0D
    W32(c.esp + 0x3Cu, c.eax);  // 004C84F1 mov [esp+0x3C], eax
    CallAt(c, R32(0x9222CCu), 0x004C84FB);  // 004C84F5 call [0x009222CC]
    Push(c, 0x3F000000u);  // 004C84FB push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004C8505);  // 004C8500 call 0x0011E4F0
    Push(c, c.edi);  // 004C8505 push edi
    CallAt(c, R32(0x922214u), 0x004C850C);  // 004C8506 call [0x00922214]
    c.esp = c.esp + 0x18u;  // 004C850C add esp, 0x18
    if (c.eax != 0) goto loc_004C84C0;  // 004C8511 jnz 0x004C84C0
loc_004C8513:
    Push(c, c.ebp);  // 004C8513 push ebp
    CallAt(c, R32(0x922214u), 0x004C851A);  // 004C8514 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C851A add esp, 0x04
    if (c.eax == 0) goto loc_004C855F;  // 004C851F jz 0x004C855F
    Push(c, c.ebp);  // 004C8521 push ebp
    CallAt(c, R32(0x922210u), 0x004C8528);  // 004C8522 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004C8528 add esp, 0x04
    if (c.eax == 0) goto loc_004C855F;  // 004C852D jz 0x004C855F
    c.edx = c.esp + 0x3Cu;  // 004C852F lea edx, [esp+0x3C]
    Push(c, c.ebp);  // 004C8533 push ebp
    Push(c, c.edx);  // 004C8534 push edx
    CallAt(c, R32(0x922B20u), 0x004C853B);  // 004C8535 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004C853B mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 004C853D mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 004C8541 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x2Cu;  // 004C8544 lea ecx, [esp+0x2C]
    W32(c.esp + 0x30u, c.edx);  // 004C8548 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 004C854C mov eax, [eax+0x08]
    Push(c, c.ecx);  // 004C854F push ecx
    Push(c, 0xDu);  // 004C8550 push 0x0D
    W32(c.esp + 0x3Cu, c.eax);  // 004C8552 mov [esp+0x3C], eax
    CallAt(c, R32(0x9222CCu), 0x004C855C);  // 004C8556 call [0x009222CC]
    c.esp = c.esp + 0x10u;  // 004C855C add esp, 0x10
loc_004C855F:
    c.ecx = R32(0x921D6Cu);  // 004C855F mov ecx, [0x00921D6C]
    if (R32(c.ecx + 0x8ACu) == c.ebx) {  // 004C856B jnz 0x004C8589
        c.edx = R32(c.ecx + 0x4u);  // 004C856D mov edx, [ecx+0x04]
        c.eax = 0x555F606Bu;  // 004C8570 mov eax, 0x555F606B
        Push(c, c.eax);  // 004C8575 push eax
        Push(c, c.ecx);  // 004C8576 push ecx
        c.eax = c.esp;  // 004C8577 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 004C8579 mov [esp+0x28], esp
        W32(c.eax, c.edx);  // 004C857D mov [eax], edx
        CallAt(c, 0x0011E570, 0x004C8584);  // 004C857F call 0x0011E570
        c.esp = c.esp + 0x8u;  // 004C8584 add esp, 0x08
        goto loc_004C8592;  // 004C8587 jmp 0x004C8592
    }
    Push(c, c.ebx);  // 004C8589 push ebx
    CallAt(c, 0x0011E540, 0x004C858F);  // 004C858A call 0x0011E540
    c.esp = c.esp + 0x4u;  // 004C858F add esp, 0x04
loc_004C8592:
    c.eax = R32(0x921D6Cu);  // 004C8592 mov eax, [0x00921D6C]
    c.esp = c.esp - 0xCu;  // 004C8597 sub esp, 0x0C
    c.ecx = c.esp;  // 004C859A mov ecx, esp
    c.eax = c.eax + 0x878u;  // 004C859C add eax, 0x878
    W32(c.esp + 0x2Cu, c.esp);  // 004C85A1 mov [esp+0x2C], esp
    Push(c, c.eax);  // 004C85A5 push eax
    W32(c.ecx, c.ebx);  // 004C85A6 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 004C85A8 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 004C85AB mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x004C85B3);  // 004C85AE call 0x0045C270
    c.eax = c.esp + 0x28u;  // 004C85B3 lea eax, [esp+0x28]
    Push(c, c.eax);  // 004C85B7 push eax
    CallAt(c, 0x004C6750, 0x004C85BD);  // 004C85B8 call 0x004C6750
    c.eax = R32(c.eax);  // 004C85BD mov eax, [eax]
    c.ecx = 0u;  // 004C85BF xor ecx, ecx
    c.esp = c.esp + 0x10u;  // 004C85C1 add esp, 0x10
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 004C85C6 setnle cl
    c.eax = c.ecx;  // 004C85C9 mov eax, ecx
    if (c.eax == c.ebx) goto loc_004C86E6;  // 004C85CD jz 0x004C86E6
    c.ebx = R32(0x921D6Cu);  // 004C85D3 mov ebx, [0x00921D6C]
    c.eax = R32(c.ebx + 0x880u);  // 004C85D9 mov eax, [ebx+0x880]
    c.esi = 0u;  // 004C85DF xor esi, esi
    if (int32_t(c.eax) <= 0) goto loc_004C86D2;  // 004C85E3 jle 0x004C86D2
    c.ebp = 0x1u;  // 004C85E9 mov ebp, 0x01
    c.edi = c.edi;  // 004C85EE mov edi, edi
loc_004C85F0:
    c.eax = R32(c.ebx + 0x880u);  // 004C85F0 mov eax, [ebx+0x880]
    c.ebx = c.ebx + 0x878u;  // 004C85F6 add ebx, 0x878
    if (c.esi >= c.eax) {  // 004C85FE jb 0x004C860C
        c.edx = c.ebp + 0x3u;  // 004C8600 lea edx, [ebp+0x03]
        Push(c, c.edx);  // 004C8603 push edx
        Push(c, c.ebp);  // 004C8604 push ebp
        c.ecx = c.ebx;  // 004C8605 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x004C860C);  // 004C8607 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 004C860C mov eax, [ebx]
    c.edi = c.esi * 4;  // 004C860E lea edi, [esi*4]
    c.eax = c.eax + c.edi;  // 004C8615 add eax, edi
    c.eax = R32(c.eax);  // 004C8617 mov eax, [eax]
    Push(c, c.eax);  // 004C8619 push eax
    CallAt(c, R32(0x922214u), 0x004C8620);  // 004C861A call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C8620 add esp, 0x04
    if (c.eax != 0) {  // 004C8625 jz 0x004C865D
        c.ebx = R32(0x921D6Cu);  // 004C8627 mov ebx, [0x00921D6C]
        c.eax = R32(c.ebx + 0x880u);  // 004C862D mov eax, [ebx+0x880]
        c.ebx = c.ebx + 0x878u;  // 004C8633 add ebx, 0x878
        if (c.esi >= c.eax) {  // 004C863B jb 0x004C8649
            c.ecx = c.ebp + 0x3u;  // 004C863D lea ecx, [ebp+0x03]
            Push(c, c.ecx);  // 004C8640 push ecx
            Push(c, c.ebp);  // 004C8641 push ebp
            c.ecx = c.ebx;  // 004C8642 mov ecx, ebx
            CallAt(c, 0x00015A90, 0x004C8649);  // 004C8644 call 0x00015A90
        }
        c.eax = R32(c.ebx);  // 004C8649 mov eax, [ebx]
        c.eax = c.eax + c.edi;  // 004C864B add eax, edi
        c.eax = R32(c.eax);  // 004C864D mov eax, [eax]
        Push(c, c.eax);  // 004C864F push eax
        CallAt(c, R32(0x922210u), 0x004C8656);  // 004C8650 call [0x00922210]
        c.esp = c.esp + 0x4u;  // 004C8656 add esp, 0x04
        if (c.eax != 0) goto loc_004C8671;  // 004C865B jnz 0x004C8671
    }
    c.ebx = R32(0x921D6Cu);  // 004C865D mov ebx, [0x00921D6C]
    c.eax = R32(c.ebx + 0x880u);  // 004C8663 mov eax, [ebx+0x880]
    c.esi = c.esi + 1u;  // 004C8669 inc esi
    c.ebp = c.ebp + 1u;  // 004C866A inc ebp
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_004C85F0;  // 004C866D jl 0x004C85F0
    goto loc_004C86CE;  // 004C866F jmp 0x004C86CE
loc_004C8671:
    c.edi = R32(0x921D6Cu);  // 004C8671 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x880u);  // 004C8677 mov eax, [edi+0x880]
    c.edi = c.edi + 0x878u;  // 004C867D add edi, 0x878
    if (c.esi >= c.eax) {  // 004C8685 jb 0x004C8696
        c.eax = c.esi + 0x4u;  // 004C8687 lea eax, [esi+0x04]
        Push(c, c.eax);  // 004C868A push eax
        c.ecx = c.esi + 0x1u;  // 004C868B lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 004C868E push ecx
        c.ecx = c.edi;  // 004C868F mov ecx, edi
        CallAt(c, 0x00015A90, 0x004C8696);  // 004C8691 call 0x00015A90
    }
    c.edx = R32(c.edi);  // 004C8696 mov edx, [edi]
    c.eax = R32(c.edx + c.esi * 4);  // 004C8698 mov eax, [edx+esi*4]
    c.esi = c.edx + c.esi * 4;  // 004C869B lea esi, [edx+esi*4]
    Push(c, c.eax);  // 004C869E push eax
    c.ecx = c.esp + 0x40u;  // 004C869F lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 004C86A3 push ecx
    CallAt(c, R32(0x922B20u), 0x004C86AA);  // 004C86A4 call [0x00922B20]
    c.edx = R32(c.eax);  // 004C86AA mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 004C86AC mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 004C86B0 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 004C86B3 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 004C86B7 mov edx, [eax+0x08]
    c.eax = c.esp + 0x2Cu;  // 004C86BA lea eax, [esp+0x2C]
    Push(c, c.eax);  // 004C86BE push eax
    Push(c, 0xDu);  // 004C86BF push 0x0D
    W32(c.esp + 0x3Cu, c.edx);  // 004C86C1 mov [esp+0x3C], edx
    CallAt(c, R32(0x9222CCu), 0x004C86CB);  // 004C86C5 call [0x009222CC]
    c.esp = c.esp + 0x10u;  // 004C86CB add esp, 0x10
loc_004C86CE:
    c.ebp = R32(c.esp + 0x10u);  // 004C86CE mov ebp, [esp+0x10]
loc_004C86D2:
    Push(c, 0x3F000000u);  // 004C86D2 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004C86DC);  // 004C86D7 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004C86DC add esp, 0x04
    c.ebx = 0u;  // 004C86DF xor ebx, ebx
    goto loc_004C8592;  // 004C86E1 jmp 0x004C8592
loc_004C86E6:
    Push(c, c.ebp);  // 004C86E6 push ebp
    CallAt(c, R32(0x922214u), 0x004C86ED);  // 004C86E7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C86ED add esp, 0x04
    if (c.eax == 0) goto loc_004C8747;  // 004C86F2 jz 0x004C8747
loc_004C86F4:
    Push(c, c.ebp);  // 004C86F4 push ebp
    CallAt(c, R32(0x922210u), 0x004C86FB);  // 004C86F5 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004C86FB add esp, 0x04
    if (c.eax == 0) goto loc_004C8747;  // 004C8700 jz 0x004C8747
    c.ecx = c.esp + 0x3Cu;  // 004C8702 lea ecx, [esp+0x3C]
    Push(c, c.ebp);  // 004C8706 push ebp
    Push(c, c.ecx);  // 004C8707 push ecx
    CallAt(c, R32(0x922B20u), 0x004C870E);  // 004C8708 call [0x00922B20]
    c.edx = R32(c.eax);  // 004C870E mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 004C8710 mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 004C8714 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 004C8717 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 004C871B mov edx, [eax+0x08]
    c.eax = c.esp + 0x2Cu;  // 004C871E lea eax, [esp+0x2C]
    Push(c, c.eax);  // 004C8722 push eax
    Push(c, 0xDu);  // 004C8723 push 0x0D
    W32(c.esp + 0x3Cu, c.edx);  // 004C8725 mov [esp+0x3C], edx
    CallAt(c, R32(0x9222CCu), 0x004C872F);  // 004C8729 call [0x009222CC]
    Push(c, 0x3F000000u);  // 004C872F push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004C8739);  // 004C8734 call 0x0011E4F0
    Push(c, c.ebp);  // 004C8739 push ebp
    CallAt(c, R32(0x922214u), 0x004C8740);  // 004C873A call [0x00922214]
    c.esp = c.esp + 0x18u;  // 004C8740 add esp, 0x18
    if (c.eax != 0) goto loc_004C86F4;  // 004C8745 jnz 0x004C86F4
loc_004C8747:
    c.edi = R32(c.esp + 0x14u);  // 004C8747 mov edi, [esp+0x14]
    Push(c, c.edi);  // 004C874B push edi
    CallAt(c, R32(0x922214u), 0x004C8752);  // 004C874C call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C8752 add esp, 0x04
    if (c.eax == 0) goto loc_004C8797;  // 004C8757 jz 0x004C8797
    Push(c, c.edi);  // 004C8759 push edi
    CallAt(c, R32(0x922210u), 0x004C8760);  // 004C875A call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004C8760 add esp, 0x04
    if (c.eax == 0) goto loc_004C8797;  // 004C8765 jz 0x004C8797
    c.ecx = c.esp + 0x3Cu;  // 004C8767 lea ecx, [esp+0x3C]
    Push(c, c.edi);  // 004C876B push edi
    Push(c, c.ecx);  // 004C876C push ecx
    CallAt(c, R32(0x922B20u), 0x004C8773);  // 004C876D call [0x00922B20]
    c.edx = R32(c.eax);  // 004C8773 mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 004C8775 mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 004C8779 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 004C877C mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 004C8780 mov edx, [eax+0x08]
    c.eax = c.esp + 0x2Cu;  // 004C8783 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 004C8787 push eax
    Push(c, 0xDu);  // 004C8788 push 0x0D
    W32(c.esp + 0x3Cu, c.edx);  // 004C878A mov [esp+0x3C], edx
    CallAt(c, R32(0x9222CCu), 0x004C8794);  // 004C878E call [0x009222CC]
    c.esp = c.esp + 0x10u;  // 004C8794 add esp, 0x10
loc_004C8797:
    c.ecx = R32(0x921D6Cu);  // 004C8797 mov ecx, [0x00921D6C]
    if (R32(c.ecx + 0x884u) == c.ebx) {  // 004C87A3 jnz 0x004C87C1
        c.eax = 0x55DF606Bu;  // 004C87A5 mov eax, 0x55DF606B
        Push(c, c.eax);  // 004C87AA push eax
        Push(c, c.ecx);  // 004C87AB push ecx
        c.ecx = R32(c.ecx + 0x4u);  // 004C87AC mov ecx, [ecx+0x04]
        c.eax = c.esp;  // 004C87AF mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 004C87B1 mov [esp+0x28], esp
        W32(c.eax, c.ecx);  // 004C87B5 mov [eax], ecx
        CallAt(c, 0x0011E570, 0x004C87BC);  // 004C87B7 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 004C87BC add esp, 0x08
        goto loc_004C87D0;  // 004C87BF jmp 0x004C87D0
    }
    Push(c, c.ebx);  // 004C87C1 push ebx
    CallAt(c, 0x0011E540, 0x004C87C7);  // 004C87C2 call 0x0011E540
loc_004C87C7:
    c.esp = c.esp + 0x4u;  // 004C87C7 add esp, 0x04
    c.ebx = c.ebx;  // 004C87CA lea ebx, [ebx]
loc_004C87D0:
    c.eax = R32(0x921D6Cu);  // 004C87D0 mov eax, [0x00921D6C]
    c.esp = c.esp - 0xCu;  // 004C87D5 sub esp, 0x0C
    c.ecx = c.esp;  // 004C87D8 mov ecx, esp
    c.eax = c.eax + 0x8DCu;  // 004C87DA add eax, 0x8DC
    W32(c.esp + 0x2Cu, c.esp);  // 004C87DF mov [esp+0x2C], esp
    Push(c, c.eax);  // 004C87E3 push eax
    W32(c.ecx, c.ebx);  // 004C87E4 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 004C87E6 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 004C87E9 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x004C87F1);  // 004C87EC call 0x0045C270
    c.edx = c.esp + 0x28u;  // 004C87F1 lea edx, [esp+0x28]
    Push(c, c.edx);  // 004C87F5 push edx
    CallAt(c, 0x004C6750, 0x004C87FB);  // 004C87F6 call 0x004C6750
    c.ecx = R32(c.eax);  // 004C87FB mov ecx, [eax]
    c.esp = c.esp + 0x10u;  // 004C87FD add esp, 0x10
    if (int32_t(c.ecx) <= int32_t(c.ebx)) goto loc_004C8923;  // 004C8802 jle 0x004C8923
    c.eax = R32(0x921D6Cu);  // 004C8808 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x8E4u);  // 004C880D mov ecx, [eax+0x8E4]
    c.esi = 0u;  // 004C8813 xor esi, esi
    if (int32_t(c.ecx) <= int32_t(c.ebx)) goto loc_004C8914;  // 004C8817 jle 0x004C8914
    c.ebp = 0x1u;  // 004C881D mov ebp, 0x01
loc_004C8822:
    c.ebx = c.eax + 0x8DCu;  // 004C8822 lea ebx, [eax+0x8DC]
    if (c.esi >= R32(c.ebx + 0x8u)) {  // 004C882B jb 0x004C8839
        c.eax = c.ebp + 0x3u;  // 004C882D lea eax, [ebp+0x03]
        Push(c, c.eax);  // 004C8830 push eax
        Push(c, c.ebp);  // 004C8831 push ebp
        c.ecx = c.ebx;  // 004C8832 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x004C8839);  // 004C8834 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 004C8839 mov eax, [ebx]
    c.edi = c.esi * 4;  // 004C883B lea edi, [esi*4]
    c.ecx = R32(c.eax + c.edi * 1);  // 004C8842 mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 004C8845 add eax, edi
    Push(c, c.ecx);  // 004C8847 push ecx
    CallAt(c, R32(0x922214u), 0x004C884E);  // 004C8848 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C884E add esp, 0x04
    if (c.eax != 0) {  // 004C8853 jz 0x004C888B
        c.ebx = R32(0x921D6Cu);  // 004C8855 mov ebx, [0x00921D6C]
        c.eax = R32(c.ebx + 0x8E4u);  // 004C885B mov eax, [ebx+0x8E4]
        c.ebx = c.ebx + 0x8DCu;  // 004C8861 add ebx, 0x8DC
        if (c.esi >= c.eax) {  // 004C8869 jb 0x004C8877
            c.edx = c.ebp + 0x3u;  // 004C886B lea edx, [ebp+0x03]
            Push(c, c.edx);  // 004C886E push edx
            Push(c, c.ebp);  // 004C886F push ebp
            c.ecx = c.ebx;  // 004C8870 mov ecx, ebx
            CallAt(c, 0x00015A90, 0x004C8877);  // 004C8872 call 0x00015A90
        }
        c.eax = R32(c.ebx);  // 004C8877 mov eax, [ebx]
        c.eax = c.eax + c.edi;  // 004C8879 add eax, edi
        c.eax = R32(c.eax);  // 004C887B mov eax, [eax]
        Push(c, c.eax);  // 004C887D push eax
        CallAt(c, R32(0x922210u), 0x004C8884);  // 004C887E call [0x00922210]
        c.esp = c.esp + 0x4u;  // 004C8884 add esp, 0x04
        if (c.eax != 0) goto loc_004C88B1;  // 004C8889 jnz 0x004C88B1
    }
    c.eax = R32(0x921D6Cu);  // 004C888B mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x8E4u);  // 004C8890 mov ecx, [eax+0x8E4]
    c.esi = c.esi + 1u;  // 004C8896 inc esi
    c.ebp = c.ebp + 1u;  // 004C8897 inc ebp
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_004C8822;  // 004C889A jl 0x004C8822
    c.edi = R32(c.esp + 0x14u);  // 004C889C mov edi, [esp+0x14]
    Push(c, 0x3F000000u);  // 004C88A0 push 0x3F000000
    c.ebx = 0u;  // 004C88A5 xor ebx, ebx
    CallAt(c, 0x0011E4F0, 0x004C88AC);  // 004C88A7 call 0x0011E4F0
    goto loc_004C87C7;  // 004C88AC jmp 0x004C87C7
loc_004C88B1:
    c.edi = R32(0x921D6Cu);  // 004C88B1 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x8E4u);  // 004C88B7 mov eax, [edi+0x8E4]
    c.edi = c.edi + 0x8DCu;  // 004C88BD add edi, 0x8DC
    if (c.esi >= c.eax) {  // 004C88C5 jb 0x004C88D6
        c.ecx = c.esi + 0x4u;  // 004C88C7 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 004C88CA push ecx
        c.edx = c.esi + 0x1u;  // 004C88CB lea edx, [esi+0x01]
        Push(c, c.edx);  // 004C88CE push edx
        c.ecx = c.edi;  // 004C88CF mov ecx, edi
        CallAt(c, 0x00015A90, 0x004C88D6);  // 004C88D1 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004C88D6 mov eax, [edi]
    c.ecx = R32(c.eax + c.esi * 4);  // 004C88D8 mov ecx, [eax+esi*4]
    c.eax = c.eax + c.esi * 4;  // 004C88DB lea eax, [eax+esi*4]
    Push(c, c.ecx);  // 004C88DE push ecx
    c.edx = c.esp + 0x40u;  // 004C88DF lea edx, [esp+0x40]
    Push(c, c.edx);  // 004C88E3 push edx
    CallAt(c, R32(0x922B20u), 0x004C88EA);  // 004C88E4 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004C88EA mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 004C88EC mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 004C88F0 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x2Cu;  // 004C88F3 lea ecx, [esp+0x2C]
    W32(c.esp + 0x30u, c.edx);  // 004C88F7 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 004C88FB mov eax, [eax+0x08]
    Push(c, c.ecx);  // 004C88FE push ecx
    Push(c, 0xDu);  // 004C88FF push 0x0D
    W32(c.esp + 0x3Cu, c.eax);  // 004C8901 mov [esp+0x3C], eax
    CallAt(c, R32(0x9222CCu), 0x004C890B);  // 004C8905 call [0x009222CC]
    c.edi = R32(c.esp + 0x24u);  // 004C890B mov edi, [esp+0x24]
    c.esp = c.esp + 0x10u;  // 004C890F add esp, 0x10
    c.ebx = 0u;  // 004C8912 xor ebx, ebx
loc_004C8914:
    Push(c, 0x3F000000u);  // 004C8914 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004C891E);  // 004C8919 call 0x0011E4F0
    goto loc_004C87C7;  // 004C891E jmp 0x004C87C7
loc_004C8923:
    Push(c, c.edi);  // 004C8923 push edi
    CallAt(c, R32(0x922214u), 0x004C892A);  // 004C8924 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C892A add esp, 0x04
    if (c.eax == 0) goto loc_004C8984;  // 004C892F jz 0x004C8984
loc_004C8931:
    Push(c, c.edi);  // 004C8931 push edi
    CallAt(c, R32(0x922210u), 0x004C8938);  // 004C8932 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004C8938 add esp, 0x04
    if (c.eax == 0) goto loc_004C8984;  // 004C893D jz 0x004C8984
    c.edx = c.esp + 0x48u;  // 004C893F lea edx, [esp+0x48]
    Push(c, c.edi);  // 004C8943 push edi
    Push(c, c.edx);  // 004C8944 push edx
    CallAt(c, R32(0x922B20u), 0x004C894B);  // 004C8945 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004C894B mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 004C894D mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 004C8951 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x38u;  // 004C8954 lea ecx, [esp+0x38]
    W32(c.esp + 0x3Cu, c.edx);  // 004C8958 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 004C895C mov eax, [eax+0x08]
    Push(c, c.ecx);  // 004C895F push ecx
    Push(c, 0xDu);  // 004C8960 push 0x0D
    W32(c.esp + 0x48u, c.eax);  // 004C8962 mov [esp+0x48], eax
    CallAt(c, R32(0x9222CCu), 0x004C896C);  // 004C8966 call [0x009222CC]
    Push(c, 0x3F000000u);  // 004C896C push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004C8976);  // 004C8971 call 0x0011E4F0
    Push(c, c.edi);  // 004C8976 push edi
    CallAt(c, R32(0x922214u), 0x004C897D);  // 004C8977 call [0x00922214]
    c.esp = c.esp + 0x18u;  // 004C897D add esp, 0x18
    if (c.eax != 0) goto loc_004C8931;  // 004C8982 jnz 0x004C8931
loc_004C8984:
    c.eax = R32(0x921D6Cu);  // 004C8984 mov eax, [0x00921D6C]
    if (c.eax != c.ebx) {  // 004C898B jz 0x004C8992
        c.eax = c.eax + 0x4u;  // 004C898D add eax, 0x04
        goto loc_004C8994;  // 004C8990 jmp 0x004C8994
    }
    c.eax = 0u;  // 004C8992 xor eax, eax
loc_004C8994:
    c.edx = R32(c.eax);  // 004C8994 mov edx, [eax]
    Push(c, 0x98977C12u);  // 004C8996 push 0x98977C12
    Push(c, c.edx);  // 004C899B push edx
    CallAt(c, R32(0x9221A4u), 0x004C89A2);  // 004C899C call [0x009221A4]
    c.ecx = R32(c.esp + 0x5Cu);  // 004C89A2 mov ecx, [esp+0x5C]
    c.esp = c.esp + 0x8u;  // 004C89A6 add esp, 0x08
    c.edi = Pop(c);  // 004C89A9 pop edi
    c.esi = Pop(c);  // 004C89AA pop esi
    c.ebp = Pop(c);  // 004C89AB pop ebp
    W32(c.fs_base, c.ecx);  // 004C89AC mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004C89B3 pop ebx
    c.esp = c.esp + 0x50u;  // 004C89B4 add esp, 0x50
    return Ret(c);  // 004C89B7 ret
}

// BroLvl_tunisia_TurretThink_WaitLoop_4CF3ED (004CF3ED): a piece of BroLvl_tunisia_TurretThink (+0x3FD); the texts novistarget, turret_fire; calls ScrField_B527D7F6_IsDefined_TUNISIA, BroLvl_tunisia_FieldB527D7F6Spawn, ScrField_script_accuracy_IsDefined, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, DynArray_Resize, ScrField_script_accuracy, Vec3_SetScaled, ScrField_Default_4D917BA7, Scr_Wait, Scr_HashName, ScriptKeyTable_GetArray, PtrArray_RemoveValue, Scr_WaitFrames, PtrVector_Assign_PROLOGUE_45C270, BroLvl_tunisia_ArrayCopyLoopB, Scr_Free; the script interface's 0x922B20, 0x922268, 0x92222C, 0x922214, 0x9228CC, 0x922928, 0x92216C, 0x9223C4, 0x9221A4, 0x9228D0; a loop; no return of its own (runs on or jumps on)
void BroLvl_tunisia_TurretThink_WaitLoop_4CF3ED(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_004CF3ED;
loc_004CF0B7:
    Push(c, c.ecx);  // 004CF0B7 push ecx
    c.eax = c.esp;  // 004CF0B8 mov eax, esp
    c.esi = c.esp + 0x23u;  // 004CF0BA lea esi, [esp+0x23]
    W32(c.eax, c.edi);  // 004CF0BE mov [eax], edi
    CallAt(c, 0x004C9C90, 0x004CF0C5);  // 004CF0C0 call 0x004C9C90
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004CF0C5 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 004CF0C7 add esp, 0x04
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_004CF9A4;  // 004CF0CC jz 0x004CF9A4
    Push(c, c.ecx);  // 004CF0D2 push ecx
    c.ecx = R32(0x922E84u);  // 004CF0D3 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 004CF0D9 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004CF0DB mov [esp+0x14], esp
    Push(c, c.ecx);  // 004CF0DF push ecx
    W32(c.eax, c.ecx);  // 004CF0E0 mov [eax], ecx
    c.eax = c.esp;  // 004CF0E2 mov eax, esp
    c.edx = c.esp + 0x43u;  // 004CF0E4 lea edx, [esp+0x43]
    W32(c.esp + 0x18u, c.esp);  // 004CF0E8 mov [esp+0x18], esp
    Push(c, c.edx);  // 004CF0EC push edx
    W32(c.eax, c.edi);  // 004CF0ED mov [eax], edi
    CallAt(c, 0x004CB620, 0x004CF0F4);  // 004CF0EF call 0x004CB620
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004CF0F4 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 004CF0F6 add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_004CF9A4;  // 004CF0FB jz 0x004CF9A4
    Push(c, c.ecx);  // 004CF101 push ecx
    c.eax = c.esp;  // 004CF102 mov eax, esp
    W32(c.eax, c.edi);  // 004CF104 mov [eax], edi
    c.eax = c.esp + 0x36u;  // 004CF106 lea eax, [esp+0x36]
    W32(c.esp + 0x14u, c.esp);  // 004CF10A mov [esp+0x14], esp
    Push(c, c.eax);  // 004CF10E push eax
    CallAt(c, 0x001927C0, 0x004CF114);  // 004CF10F call 0x001927C0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004CF114 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 004CF116 add esp, 0x08
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_004CF335;  // 004CF11B jz 0x004CF335
    Push(c, c.edi);  // 004CF121 push edi
    CallAt(c, 0x0011DB20, 0x004CF127);  // 004CF122 call 0x0011DB20
    c.esi = c.eax;  // 004CF127 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004CF129 add esp, 0x04
    if (c.esi == c.ebx) {  // 004CF12E jnz 0x004CF135
        c.esi = 0x922E94u;  // 004CF130 mov esi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004CF135 push 0xB527D7F6
    c.ecx = c.esi;  // 004CF13A mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004CF141);  // 004CF13C call 0x0011DB70
    if (c.eax == c.ebx) {  // 004CF143 jnz 0x004CF180
        W32(c.esp + 0xBCu, c.ebx);  // 004CF145 mov [esp+0xBC], ebx
        W32(c.esp + 0xC0u, c.ebx);  // 004CF14C mov [esp+0xC0], ebx
        W32(c.esp + 0xC4u, c.ebx);  // 004CF153 mov [esp+0xC4], ebx
        c.ecx = c.esp + 0xBCu;  // 004CF15A lea ecx, [esp+0xBC]
        Push(c, c.ecx);  // 004CF161 push ecx
        Push(c, 0xB527D7F6u);  // 004CF162 push 0xB527D7F6
        c.ecx = c.esi;  // 004CF167 mov ecx, esi
        W32(c.esp + 0x128u, c.ebx);  // 004CF169 mov [esp+0x128], ebx
        CallAt(c, 0x0045CC80, 0x004CF175);  // 004CF170 call 0x0045CC80
        W32(c.esp + 0x120u, 0xFFFFFFFFu);  // 004CF175 mov dword ptr [esp+0x120], 0xFFFFFFFF
    }
    c.esi = R32(c.eax);  // 004CF180 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 004CF185 jnbe 0x004CF192
        Push(c, 0x4u);  // 004CF187 push 0x04
        Push(c, 0x1u);  // 004CF189 push 0x01
        c.ecx = c.esi;  // 004CF18B mov ecx, esi
        CallAt(c, 0x00015A90, 0x004CF192);  // 004CF18D call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004CF192 mov esi, [esi]
    c.edx = R32(c.esi);  // 004CF194 mov edx, [esi]
    Push(c, c.edx);  // 004CF196 push edx
    c.eax = c.esp + 0xF8u;  // 004CF197 lea eax, [esp+0xF8]
    Push(c, c.eax);  // 004CF19E push eax
    CallAt(c, R32(0x922B20u), 0x004CF1A5);  // 004CF19F call [0x00922B20]
    c.ecx = R32(c.eax);  // 004CF1A5 mov ecx, [eax]
    W32(c.esp + 0x88u, c.ecx);  // 004CF1A7 mov [esp+0x88], ecx
    c.edx = R32(c.eax + 0x4u);  // 004CF1AE mov edx, [eax+0x04]
    W32(c.esp + 0x8Cu, c.edx);  // 004CF1B1 mov [esp+0x8C], edx
    c.eax = R32(c.eax + 0x8u);  // 004CF1B8 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x108u;  // 004CF1BB lea ecx, [esp+0x108]
    Push(c, c.edi);  // 004CF1C2 push edi
    Push(c, c.ecx);  // 004CF1C3 push ecx
    W32(c.esp + 0x98u, c.eax);  // 004CF1C4 mov [esp+0x98], eax
    CallAt(c, R32(0x922B20u), 0x004CF1D1);  // 004CF1CB call [0x00922B20]
    c.edx = R32(c.eax);  // 004CF1D1 mov edx, [eax]
    W32(c.esp + 0xC0u, c.edx);  // 004CF1D3 mov [esp+0xC0], edx
    c.ecx = R32(c.eax + 0x4u);  // 004CF1DA mov ecx, [eax+0x04]
    W32(c.esp + 0xC4u, c.ecx);  // 004CF1DD mov [esp+0xC4], ecx
    c.edx = R32(c.eax + 0x8u);  // 004CF1E4 mov edx, [eax+0x08]
    c.eax = c.esp + 0x90u;  // 004CF1E7 lea eax, [esp+0x90]
    Push(c, c.eax);  // 004CF1EE push eax
    c.ecx = c.esp + 0xC4u;  // 004CF1EF lea ecx, [esp+0xC4]
    Push(c, c.ecx);  // 004CF1F6 push ecx
    W32(c.esp + 0xD0u, c.edx);  // 004CF1F7 mov [esp+0xD0], edx
    CallAt(c, R32(0x922268u), 0x004CF204);  // 004CF1FE call [0x00922268]
    c.esp = c.esp + 0x14u;  // 004CF204 add esp, 0x14
    c.eax = c.esp;  // 004CF207 mov eax, esp
    FstpF(c, c.esp + 0x50u);  // 004CF209 fstp [esp+0x50]
    W32(c.esp + 0x14u, c.esp);  // 004CF20D mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 004CF211 mov [eax], edi
    CallAt(c, 0x00192770, 0x004CF218);  // 004CF213 call 0x00192770
    c.edx = R32(c.eax);  // 004CF218 mov edx, [eax]
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 004CF21A movss xmm0, dword ptr [esp+0x50]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x7FEC48u));  // 004CF220 mulss xmm0, [0x007FEC48]
    W32(c.esp + 0x14u, c.edx);  // 004CF228 mov [esp+0x14], edx
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 004CF22C movss xmm1, dword ptr [esp+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 004CF232 mulss xmm1, xmm0
    W32(c.esp + 0x74u, c.xmm[1].u[0]);  // 004CF236 movss [esp+0x74], xmm1
    c.eax = R32(c.esp + 0x74u);  // 004CF23C mov eax, [esp+0x74]
    W32(c.esp + 0x14u, c.eax);  // 004CF240 mov [esp+0x14], eax
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 004CF244 movss xmm0, dword ptr [esp+0x14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F008u));  // 004CF24A mulss xmm0, [0x0083F008]
    W32(c.esp + 0x14u, c.eax);  // 004CF252 mov [esp+0x14], eax
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 004CF256 movss xmm1, dword ptr [esp+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83ED2Cu));  // 004CF25C mulss xmm1, [0x0083ED2C]
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 004CF264 movss [esp+0x64], xmm0
    c.eax = R32(c.esp + 0x64u);  // 004CF26A mov eax, [esp+0x64]
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 004CF26E movss [esp+0x4C], xmm1
    LoadSS(c, 1, R32(0x83EB20u));  // 004CF274 movss xmm1, dword ptr [0x0083EB20]
    c.esp = c.esp + 0x4u;  // 004CF27C add esp, 0x04
    W32(c.esp + 0x10u, c.eax);  // 004CF27F mov [esp+0x10], eax
    if (c.xmm[1].f[0] > F(c.esp + 0x10u)) {  // 004CF288 jbe 0x004CF291
        c.eax = 0x1u;  // 004CF28A mov eax, 0x01
        goto loc_004CF293;  // 004CF28F jmp 0x004CF293
    }
    c.eax = 0u;  // 004CF291 xor eax, eax
loc_004CF293:
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 004CF293 cvtsi2ss xmm2, eax
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], F(0x83EAFCu)));  // 004CF29E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 004CF2A2 jnp 0x004CF2A7
        c.xmm[0] = c.xmm[1];  // 004CF2A4 movaps xmm0, xmm1
    }
    c.esi = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 004CF2A7 cvttss2si esi, xmm0
    Push(c, c.esi);  // 004CF2AB push esi
    CallAt(c, R32(0x92222Cu), 0x004CF2B2);  // 004CF2AC call [0x0092222C]
    c.ebp = R32(c.esp + 0x4Cu);  // 004CF2B2 mov ebp, [esp+0x4C]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004CF2B6 cvtsi2ss xmm0, eax
    W32(c.esp + 0x14u, c.ebp);  // 004CF2BA mov [esp+0x14], ebp
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 004CF2BE addss xmm0, [esp+0x14]
    Push(c, c.esi);  // 004CF2C4 push esi
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004CF2C5 movss [esp+0x58], xmm0
    CallAt(c, R32(0x92222Cu), 0x004CF2D1);  // 004CF2CB call [0x0092222C]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004CF2D1 cvtsi2ss xmm0, eax
    W32(c.esp + 0x18u, c.ebp);  // 004CF2D5 mov [esp+0x18], ebp
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x18u));  // 004CF2D9 addss xmm0, [esp+0x18]
    Push(c, c.esi);  // 004CF2DF push esi
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004CF2E0 movss [esp+0x38], xmm0
    CallAt(c, R32(0x92222Cu), 0x004CF2EC);  // 004CF2E6 call [0x0092222C]
    LoadSS(c, 1, R32(c.esp + 0x5Cu));  // 004CF2EC movss xmm1, dword ptr [esp+0x5C]
    W32(c.esp + 0x1Cu, c.ebp);  // 004CF2F2 mov [esp+0x1C], ebp
    c.ebp = R32(c.esp + 0x50u);  // 004CF2F6 mov ebp, [esp+0x50]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004CF2FA cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x1Cu));  // 004CF2FE addss xmm0, [esp+0x1C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7E5BF0u));  // 004CF304 addss xmm0, [0x007E5BF0]
    W32(c.esp + 0x60u, c.xmm[1].u[0]);  // 004CF30C movss [esp+0x60], xmm1
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 004CF312 movss xmm1, dword ptr [esp+0x38]
    c.ecx = R32(c.esp + 0x60u);  // 004CF318 mov ecx, [esp+0x60]
    W32(c.esp + 0x64u, c.xmm[1].u[0]);  // 004CF31C movss [esp+0x64], xmm1
    c.edx = R32(c.esp + 0x64u);  // 004CF322 mov edx, [esp+0x64]
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 004CF326 movss [esp+0x68], xmm0
    c.eax = R32(c.esp + 0x68u);  // 004CF32C mov eax, [esp+0x68]
    c.esp = c.esp + 0xCu;  // 004CF330 add esp, 0x0C
    goto loc_004CF35E;  // 004CF333 jmp 0x004CF35E
loc_004CF335:
    c.xmm[0] = X86Xmm{};  // 004CF335 xorps xmm0, xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 004CF338 movss [esp+0x64], xmm0
    c.ecx = R32(c.esp + 0x64u);  // 004CF33E mov ecx, [esp+0x64]
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 004CF342 movss [esp+0x68], xmm0
    LoadSS(c, 0, R32(0x7E5BF0u));  // 004CF348 movss xmm0, dword ptr [0x007E5BF0]
    c.edx = R32(c.esp + 0x68u);  // 004CF350 mov edx, [esp+0x68]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 004CF354 movss [esp+0x6C], xmm0
    c.eax = R32(c.esp + 0x6Cu);  // 004CF35A mov eax, [esp+0x6C]
loc_004CF35E:
    W32(c.esp + 0x20u, c.ecx);  // 004CF35E mov [esp+0x20], ecx
    c.ecx = R32(0x921D6Cu);  // 004CF362 mov ecx, [0x00921D6C]
    W32(c.esp + 0x24u, c.edx);  // 004CF368 mov [esp+0x24], edx
    W32(c.esp + 0x28u, c.eax);  // 004CF36C mov [esp+0x28], eax
    c.edx = R32(c.ecx + 0x6ECu);  // 004CF370 mov edx, [ecx+0x6EC]
    Push(c, c.edx);  // 004CF376 push edx
    CallAt(c, R32(0x922214u), 0x004CF37D);  // 004CF377 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004CF37D add esp, 0x04
    if (c.eax == 0) goto loc_004CF4D5;  // 004CF382 jz 0x004CF4D5
    Push(c, c.edi);  // 004CF388 push edi
    CallAt(c, 0x0011DB20, 0x004CF38E);  // 004CF389 call 0x0011DB20
    c.esi = c.eax;  // 004CF38E mov esi, eax
    c.esp = c.esp + 0x4u;  // 004CF390 add esp, 0x04
    if (c.esi == c.ebx) {  // 004CF395 jnz 0x004CF39C
        c.esi = 0x922E94u;  // 004CF397 mov esi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004CF39C push 0xB527D7F6
    c.ecx = c.esi;  // 004CF3A1 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004CF3A8);  // 004CF3A3 call 0x0011DB70
    if (c.eax != c.ebx) goto loc_004CF3F0;  // 004CF3AA jnz 0x004CF3F0
    W32(c.esp + 0x98u, c.ebx);  // 004CF3AC mov [esp+0x98], ebx
    W32(c.esp + 0x9Cu, c.ebx);  // 004CF3B3 mov [esp+0x9C], ebx
    W32(c.esp + 0xA0u, c.ebx);  // 004CF3BA mov [esp+0xA0], ebx
    c.eax = c.esp + 0x98u;  // 004CF3C1 lea eax, [esp+0x98]
    Push(c, c.eax);  // 004CF3C8 push eax
    Push(c, 0xB527D7F6u);  // 004CF3C9 push 0xB527D7F6
    c.ecx = c.esi;  // 004CF3CE mov ecx, esi
    W32(c.esp + 0x128u, 0x1u);  // 004CF3D0 mov dword ptr [esp+0x128], 0x01
    CallAt(c, 0x0045CC80, 0x004CF3E0);  // 004CF3DB call 0x0045CC80
    W32(c.esp + 0x120u, 0xFFFFFFFFu);  // 004CF3E0 mov dword ptr [esp+0x120], 0xFFFFFFFF
    goto loc_004CF3F0;  // 004CF3EB jmp 0x004CF3F0
loc_004CF3ED:
    c.ecx = c.ecx;  // 004CF3ED lea ecx, [ecx]
loc_004CF3F0:
    c.esi = R32(c.eax);  // 004CF3F0 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 004CF3F5 jnbe 0x004CF402
        Push(c, 0x4u);  // 004CF3F7 push 0x04
        Push(c, 0x1u);  // 004CF3F9 push 0x01
        c.ecx = c.esi;  // 004CF3FB mov ecx, esi
        CallAt(c, 0x00015A90, 0x004CF402);  // 004CF3FD call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004CF402 mov esi, [esi]
    c.eax = R32(0x921D6Cu);  // 004CF404 mov eax, [0x00921D6C]
    c.esi = R32(c.esi);  // 004CF409 mov esi, [esi]
    if (c.esi != R32(c.eax + 0x6ECu)) goto loc_004CF4D5;  // 004CF411 jnz 0x004CF4D5
    c.eax = R32(c.eax + 0x918u);  // 004CF417 mov eax, [eax+0x918]
    if (c.eax == R32(0x922EC0u)) goto loc_004CF4D5;  // 004CF423 jz 0x004CF4D5
    LoadSS(c, 0, R32(0x83EB24u));  // 004CF429 movss xmm0, dword ptr [0x0083EB24]
    Push(c, c.ecx);  // 004CF431 push ecx
    c.eax = c.esp;  // 004CF432 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 004CF434 movss [eax], xmm0
    c.edx = R32(c.esp + 0x24u);  // 004CF438 mov edx, [esp+0x24]
    c.eax = R32(c.esp + 0x28u);  // 004CF43C mov eax, [esp+0x28]
    W32(c.esp + 0x14u, c.esp);  // 004CF440 mov [esp+0x14], esp
    c.esp = c.esp - 0xCu;  // 004CF444 sub esp, 0x0C
    c.ecx = c.esp;  // 004CF447 mov ecx, esp
    W32(c.ecx, c.edx);  // 004CF449 mov [ecx], edx
    c.edx = R32(c.esp + 0x38u);  // 004CF44B mov edx, [esp+0x38]
    W32(c.ecx + 0x4u, c.eax);  // 004CF44F mov [ecx+0x04], eax
    c.eax = c.esp + 0x11Cu;  // 004CF452 lea eax, [esp+0x11C]
    Push(c, c.eax);  // 004CF459 push eax
    W32(c.ecx + 0x8u, c.edx);  // 004CF45A mov [ecx+0x08], edx
    CallAt(c, 0x00182090, 0x004CF462);  // 004CF45D call 0x00182090
    c.ecx = R32(c.eax);  // 004CF462 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 004CF464 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 004CF468 mov edx, [eax+0x04]
    c.ecx = R32(0x921D6Cu);  // 004CF46B mov ecx, [0x00921D6C]
    LoadSS(c, 2, R32(c.esp + 0x34u));  // 004CF471 movss xmm2, dword ptr [esp+0x34]
    W32(c.esp + 0x38u, c.edx);  // 004CF477 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 004CF47B mov eax, [eax+0x08]
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 004CF47E movss xmm1, dword ptr [esp+0x38]
    W32(c.esp + 0x3Cu, c.eax);  // 004CF484 mov [esp+0x3C], eax
    c.xmm[0].f[0] = float(int32_t(R32(c.ecx + 0x918u)));  // 004CF488 cvtsi2ss xmm0, [ecx+0x918]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x3Cu));  // 004CF490 addss xmm0, [esp+0x3C]
    W32(c.esp + 0x88u, c.xmm[2].u[0]);  // 004CF496 movss [esp+0x88], xmm2
    c.edx = R32(c.esp + 0x88u);  // 004CF49F mov edx, [esp+0x88]
    W32(c.esp + 0x8Cu, c.xmm[1].u[0]);  // 004CF4A6 movss [esp+0x8C], xmm1
    c.eax = R32(c.esp + 0x8Cu);  // 004CF4AF mov eax, [esp+0x8C]
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 004CF4B6 movss [esp+0x90], xmm0
    c.ecx = R32(c.esp + 0x90u);  // 004CF4BF mov ecx, [esp+0x90]
    c.esp = c.esp + 0x14u;  // 004CF4C6 add esp, 0x14
    W32(c.esp + 0x20u, c.edx);  // 004CF4C9 mov [esp+0x20], edx
    W32(c.esp + 0x24u, c.eax);  // 004CF4CD mov [esp+0x24], eax
    W32(c.esp + 0x28u, c.ecx);  // 004CF4D1 mov [esp+0x28], ecx
loc_004CF4D5:
    Push(c, c.edi);  // 004CF4D5 push edi
    CallAt(c, 0x0011DB20, 0x004CF4DB);  // 004CF4D6 call 0x0011DB20
    c.esi = c.eax;  // 004CF4DB mov esi, eax
    c.esp = c.esp + 0x4u;  // 004CF4DD add esp, 0x04
    if (c.esi == c.ebx) {  // 004CF4E2 jnz 0x004CF4E9
        c.esi = 0x922E94u;  // 004CF4E4 mov esi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004CF4E9 push 0xB527D7F6
    c.ecx = c.esi;  // 004CF4EE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004CF4F5);  // 004CF4F0 call 0x0011DB70
    if (c.eax == c.ebx) {  // 004CF4F7 jnz 0x004CF538
        W32(c.esp + 0xA4u, c.ebx);  // 004CF4F9 mov [esp+0xA4], ebx
        W32(c.esp + 0xA8u, c.ebx);  // 004CF500 mov [esp+0xA8], ebx
        W32(c.esp + 0xACu, c.ebx);  // 004CF507 mov [esp+0xAC], ebx
        c.edx = c.esp + 0xA4u;  // 004CF50E lea edx, [esp+0xA4]
        Push(c, c.edx);  // 004CF515 push edx
        Push(c, 0xB527D7F6u);  // 004CF516 push 0xB527D7F6
        c.ecx = c.esi;  // 004CF51B mov ecx, esi
        W32(c.esp + 0x128u, 0x2u);  // 004CF51D mov dword ptr [esp+0x128], 0x02
        CallAt(c, 0x0045CC80, 0x004CF52D);  // 004CF528 call 0x0045CC80
        W32(c.esp + 0x120u, 0xFFFFFFFFu);  // 004CF52D mov dword ptr [esp+0x120], 0xFFFFFFFF
    }
    c.esi = R32(c.eax);  // 004CF538 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 004CF53D jnbe 0x004CF54A
        Push(c, 0x4u);  // 004CF53F push 0x04
        Push(c, 0x1u);  // 004CF541 push 0x01
        c.ecx = c.esi;  // 004CF543 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004CF54A);  // 004CF545 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004CF54A mov esi, [esi]
    c.eax = R32(c.esi);  // 004CF54C mov eax, [esi]
    c.ecx = c.esp + 0x20u;  // 004CF54E lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004CF552 push ecx
    Push(c, c.eax);  // 004CF553 push eax
    Push(c, c.edi);  // 004CF554 push edi
    CallAt(c, R32(0x9228CCu), 0x004CF55B);  // 004CF555 call [0x009228CC]
    c.esp = c.esp + 0x8u;  // 004CF55B add esp, 0x08
    c.eax = c.esp;  // 004CF55E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004CF560 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 004CF564 mov [eax], edi
    CallAt(c, 0x0012DAB0, 0x004CF56B);  // 004CF566 call 0x0012DAB0
    Push(c, 0xCu);  // 004CF56B push 0x0C
    W32(c.eax, c.ebx);  // 004CF56D mov [eax], ebx
    CallAt(c, R32(0x922928u), 0x004CF575);  // 004CF56F call [0x00922928]
    c.esp = c.esp + 0x8u;  // 004CF575 add esp, 0x08
    if (c.eax != c.ebx) {  // 004CF57A jz 0x004CF58E
        W32(c.eax, 0x7F5BA0u);  // 004CF57C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4B3E40u);  // 004CF582 mov dword ptr [eax+0x04], 0x4B3E40
        W32(c.eax + 0x8u, c.edi);  // 004CF589 mov [eax+0x08], edi
        goto loc_004CF590;  // 004CF58C jmp 0x004CF590
    }
    c.eax = 0u;  // 004CF58E xor eax, eax
loc_004CF590:
    Push(c, c.ebx);  // 004CF590 push ebx
    Push(c, c.eax);  // 004CF591 push eax
    Push(c, c.edi);  // 004CF592 push edi
    Push(c, c.ebx);  // 004CF593 push ebx
    Push(c, c.ebx);  // 004CF594 push ebx
    Push(c, c.ebx);  // 004CF595 push ebx
    CallAt(c, R32(0x92216Cu), 0x004CF59C);  // 004CF596 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004CF59C add esp, 0x18
loc_004CF5A0:
    c.edx = R32(0x922E84u);  // 004CF5A0 mov edx, [0x00922E84]
    Push(c, c.ecx);  // 004CF5A6 push ecx
    c.eax = c.esp;  // 004CF5A7 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004CF5A9 mov [esp+0x14], esp
    Push(c, c.ecx);  // 004CF5AD push ecx
    W32(c.eax, c.edx);  // 004CF5AE mov [eax], edx
    c.eax = c.esp;  // 004CF5B0 mov eax, esp
    W32(c.eax, c.edi);  // 004CF5B2 mov [eax], edi
    c.eax = c.esp + 0x47u;  // 004CF5B4 lea eax, [esp+0x47]
    W32(c.esp + 0x18u, c.esp);  // 004CF5B8 mov [esp+0x18], esp
    Push(c, c.eax);  // 004CF5BC push eax
    CallAt(c, 0x004CB620, 0x004CF5C2);  // 004CF5BD call 0x004CB620
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004CF5C2 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 004CF5C4 add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_004CF60A;  // 004CF5C9 jz 0x004CF60A
    Push(c, c.ecx);  // 004CF5CB push ecx
    c.eax = c.esp;  // 004CF5CC mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004CF5CE mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 004CF5D2 mov [eax], edi
    CallAt(c, 0x0012DAB0, 0x004CF5D9);  // 004CF5D4 call 0x0012DAB0
    c.ecx = R32(c.eax);  // 004CF5D9 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004CF5DB add esp, 0x04
    if (c.ecx != c.ebx) goto loc_004CF60A;  // 004CF5E0 jnz 0x004CF60A
    c.esi = c.ebp + 0x2710u;  // 004CF5E2 lea esi, [ebp+0x2710]
    CallAt(c, R32(0x9223C4u), 0x004CF5EE);  // 004CF5E8 call [0x009223C4]
    c.ecx = 0u;  // 004CF5EE xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.esi)) ? 1u : 0u);  // 004CF5F2 setl cl
    c.eax = c.ecx;  // 004CF5F5 mov eax, ecx
    if (c.eax == c.ebx) goto loc_004CF60A;  // 004CF5F9 jz 0x004CF60A
    Push(c, 0x3E4CCCCDu);  // 004CF5FB push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004CF605);  // 004CF600 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004CF605 add esp, 0x04
    goto loc_004CF5A0;  // 004CF608 jmp 0x004CF5A0
loc_004CF60A:
    c.edx = c.esp + 0xE4u;  // 004CF60A lea edx, [esp+0xE4]
    Push(c, 0x7FCEC8u);  // 004CF611 push 0x7FCEC8
    Push(c, c.edx);  // 004CF616 push edx
    CallAt(c, 0x0011D890, 0x004CF61C);  // 004CF617 call 0x0011D890
    c.eax = R32(c.eax);  // 004CF61C mov eax, [eax]
    Push(c, c.eax);  // 004CF61E push eax
    Push(c, c.edi);  // 004CF61F push edi
    CallAt(c, R32(0x9221A4u), 0x004CF626);  // 004CF620 call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 004CF626 add esp, 0x0C
    c.eax = c.esp;  // 004CF629 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004CF62B mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 004CF62F mov [eax], edi
    CallAt(c, 0x0012DAB0, 0x004CF636);  // 004CF631 call 0x0012DAB0
    W32(c.eax, c.ebx);  // 004CF636 mov [eax], ebx
    c.ecx = R32(0x922E84u);  // 004CF638 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 004CF63E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004CF640 mov [esp+0x14], esp
    Push(c, c.ecx);  // 004CF644 push ecx
    W32(c.eax, c.ecx);  // 004CF645 mov [eax], ecx
    c.eax = c.esp;  // 004CF647 mov eax, esp
    c.edx = c.esp + 0x49u;  // 004CF649 lea edx, [esp+0x49]
    W32(c.esp + 0x18u, c.esp);  // 004CF64D mov [esp+0x18], esp
    Push(c, c.edx);  // 004CF651 push edx
    W32(c.eax, c.edi);  // 004CF652 mov [eax], edi
    CallAt(c, 0x004CB620, 0x004CF659);  // 004CF654 call 0x004CB620
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004CF659 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 004CF65B add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_004CF9A4;  // 004CF660 jz 0x004CF9A4
    c.eax = R32(0x921D6Cu);  // 004CF666 mov eax, [0x00921D6C]
    c.eax = R32(c.eax + 0x77Cu);  // 004CF66B mov eax, [eax+0x77C]
    if (c.eax == R32(0x922EC0u)) goto loc_004CF71A;  // 004CF677 jz 0x004CF71A
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x3E8u));  // 004CF67D imul eax, eax, 0x3E8
    c.esi = c.eax;  // 004CF683 mov esi, eax
    CallAt(c, R32(0x9223C4u), 0x004CF68B);  // 004CF685 call [0x009223C4]
    c.ecx = R32(0x922EC0u);  // 004CF68B mov ecx, [0x00922EC0]
    c.eax = c.eax + c.esi;  // 004CF691 add eax, esi
    ua = c.eax; ub = c.ecx;
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004CF695 cvtsi2ss xmm0, eax
    if (ua == ub) {  // 004CF699 jnz 0x004CF6A3
        LoadSS(c, 0, R32(0x922EACu));  // 004CF69B movss xmm0, dword ptr [0x00922EAC]
    }
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004CF6A3 movss [esp+0x18], xmm0
    c.ecx = R32(c.esp + 0x18u);  // 004CF6A9 mov ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.ecx);  // 004CF6AD mov [esp+0x10], ecx
loc_004CF6B1:
    CallAt(c, R32(0x9223C4u), 0x004CF6B7);  // 004CF6B1 call [0x009223C4]
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 004CF6B7 movss xmm1, dword ptr [esp+0x10]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004CF6BD cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 004CF6C4 jbe 0x004CF6CD
        c.eax = 0x1u;  // 004CF6C6 mov eax, 0x01
        goto loc_004CF6CF;  // 004CF6CB jmp 0x004CF6CF
    }
    c.eax = 0u;  // 004CF6CD xor eax, eax
loc_004CF6CF:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004CF6CF cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004CF6DA lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004CF71A;  // 004CF6DE jnp 0x004CF71A
    c.edx = R32(0x922E84u);  // 004CF6E0 mov edx, [0x00922E84]
    Push(c, c.ecx);  // 004CF6E6 push ecx
    c.eax = c.esp;  // 004CF6E7 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004CF6E9 mov [esp+0x18], esp
    Push(c, c.ecx);  // 004CF6ED push ecx
    W32(c.eax, c.edx);  // 004CF6EE mov [eax], edx
    c.eax = c.esp;  // 004CF6F0 mov eax, esp
    W32(c.eax, c.edi);  // 004CF6F2 mov [eax], edi
    c.eax = c.esp + 0x4Bu;  // 004CF6F4 lea eax, [esp+0x4B]
    W32(c.esp + 0x1Cu, c.esp);  // 004CF6F8 mov [esp+0x1C], esp
    Push(c, c.eax);  // 004CF6FC push eax
    CallAt(c, 0x004CB620, 0x004CF702);  // 004CF6FD call 0x004CB620
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004CF702 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 004CF704 add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_004CF71A;  // 004CF709 jz 0x004CF71A
    Push(c, 0x3DCCCCCDu);  // 004CF70B push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x004CF715);  // 004CF710 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004CF715 add esp, 0x04
    goto loc_004CF6B1;  // 004CF718 jmp 0x004CF6B1
loc_004CF71A:
    Push(c, c.ecx);  // 004CF71A push ecx
    c.ecx = R32(0x922E84u);  // 004CF71B mov ecx, [0x00922E84]
    c.eax = c.esp;  // 004CF721 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004CF723 mov [esp+0x18], esp
    Push(c, c.ecx);  // 004CF727 push ecx
    W32(c.eax, c.ecx);  // 004CF728 mov [eax], ecx
    c.eax = c.esp;  // 004CF72A mov eax, esp
    c.edx = c.esp + 0x48u;  // 004CF72C lea edx, [esp+0x48]
    W32(c.esp + 0x1Cu, c.esp);  // 004CF730 mov [esp+0x1C], esp
    Push(c, c.edx);  // 004CF734 push edx
    W32(c.eax, c.edi);  // 004CF735 mov [eax], edi
    CallAt(c, 0x004CB620, 0x004CF73C);  // 004CF737 call 0x004CB620
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004CF73C mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 004CF73E add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_004CF9A4;  // 004CF743 jz 0x004CF9A4
    c.eax = c.esp + 0xE0u;  // 004CF749 lea eax, [esp+0xE0]
    Push(c, 0x83AA04u);  // 004CF750 push 0x83AA04
    Push(c, c.eax);  // 004CF755 push eax
    CallAt(c, 0x0011D890, 0x004CF75B);  // 004CF756 call 0x0011D890
    c.eax = R32(c.eax);  // 004CF75B mov eax, [eax]
    Push(c, c.eax);  // 004CF75D push eax
    Push(c, c.edi);  // 004CF75E push edi
    CallAt(c, R32(0x9221A4u), 0x004CF765);  // 004CF75F call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 004CF765 add esp, 0x10
    CallAt(c, R32(0x9223C4u), 0x004CF76E);  // 004CF768 call [0x009223C4]
    c.ecx = R32(0x922EC0u);  // 004CF76E mov ecx, [0x00922EC0]
    c.eax = c.eax + 0x3E8u;  // 004CF774 add eax, 0x3E8
    ua = c.eax; ub = c.ecx;
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004CF77B cvtsi2ss xmm0, eax
    if (ua == ub) {  // 004CF77F jnz 0x004CF789
        LoadSS(c, 0, R32(0x922EACu));  // 004CF781 movss xmm0, dword ptr [0x00922EAC]
    }
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004CF789 movss [esp+0x18], xmm0
    c.ecx = R32(c.esp + 0x18u);  // 004CF78F mov ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.ecx);  // 004CF793 mov [esp+0x10], ecx
loc_004CF797:
    CallAt(c, R32(0x9223C4u), 0x004CF79D);  // 004CF797 call [0x009223C4]
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 004CF79D movss xmm1, dword ptr [esp+0x10]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004CF7A3 cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 004CF7AA jbe 0x004CF7B3
        c.eax = 0x1u;  // 004CF7AC mov eax, 0x01
        goto loc_004CF7B5;  // 004CF7B1 jmp 0x004CF7B5
    }
    c.eax = 0u;  // 004CF7B3 xor eax, eax
loc_004CF7B5:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004CF7B5 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004CF7C0 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004CF800;  // 004CF7C4 jnp 0x004CF800
    c.edx = R32(0x922E84u);  // 004CF7C6 mov edx, [0x00922E84]
    Push(c, c.ecx);  // 004CF7CC push ecx
    c.eax = c.esp;  // 004CF7CD mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004CF7CF mov [esp+0x18], esp
    Push(c, c.ecx);  // 004CF7D3 push ecx
    W32(c.eax, c.edx);  // 004CF7D4 mov [eax], edx
    c.eax = c.esp;  // 004CF7D6 mov eax, esp
    W32(c.eax, c.edi);  // 004CF7D8 mov [eax], edi
    c.eax = c.esp + 0x3Bu;  // 004CF7DA lea eax, [esp+0x3B]
    W32(c.esp + 0x1Cu, c.esp);  // 004CF7DE mov [esp+0x1C], esp
    Push(c, c.eax);  // 004CF7E2 push eax
    CallAt(c, 0x004CB620, 0x004CF7E8);  // 004CF7E3 call 0x004CB620
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004CF7E8 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 004CF7EA add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_004CF800;  // 004CF7EF jz 0x004CF800
    Push(c, 0x3DCCCCCDu);  // 004CF7F1 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x004CF7FB);  // 004CF7F6 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004CF7FB add esp, 0x04
    goto loc_004CF797;  // 004CF7FE jmp 0x004CF797
loc_004CF800:
    Push(c, c.ecx);  // 004CF800 push ecx
    c.ecx = R32(0x922E84u);  // 004CF801 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 004CF807 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004CF809 mov [esp+0x18], esp
    Push(c, c.ecx);  // 004CF80D push ecx
    W32(c.eax, c.ecx);  // 004CF80E mov [eax], ecx
    c.eax = c.esp;  // 004CF810 mov eax, esp
    c.edx = c.esp + 0x4Au;  // 004CF812 lea edx, [esp+0x4A]
    W32(c.esp + 0x1Cu, c.esp);  // 004CF816 mov [esp+0x1C], esp
    Push(c, c.edx);  // 004CF81A push edx
    W32(c.eax, c.edi);  // 004CF81B mov [eax], edi
    CallAt(c, 0x004CB620, 0x004CF822);  // 004CF81D call 0x004CB620
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004CF822 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 004CF824 add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_004CF9A4;  // 004CF829 jz 0x004CF9A4
    c.xmm[0] = X86Xmm{};  // 004CF82F xorps xmm0, xmm0
    W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 004CF832 movss [esp+0xD4], xmm0
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 004CF83B movss [esp+0xD8], xmm0
    LoadSS(c, 0, R32(0x7E5BF0u));  // 004CF844 movss xmm0, dword ptr [0x007E5BF0]
    Push(c, c.edi);  // 004CF84C push edi
    W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 004CF84D movss [esp+0xE0], xmm0
    CallAt(c, 0x0011DB20, 0x004CF85B);  // 004CF856 call 0x0011DB20
    c.esi = c.eax;  // 004CF85B mov esi, eax
    c.esp = c.esp + 0x4u;  // 004CF85D add esp, 0x04
    if (c.esi == c.ebx) {  // 004CF862 jnz 0x004CF869
        c.esi = 0x922E94u;  // 004CF864 mov esi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004CF869 push 0xB527D7F6
    c.ecx = c.esi;  // 004CF86E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004CF875);  // 004CF870 call 0x0011DB70
    if (c.eax == c.ebx) {  // 004CF877 jnz 0x004CF8B8
        W32(c.esp + 0x8Cu, c.ebx);  // 004CF879 mov [esp+0x8C], ebx
        W32(c.esp + 0x90u, c.ebx);  // 004CF880 mov [esp+0x90], ebx
        W32(c.esp + 0x94u, c.ebx);  // 004CF887 mov [esp+0x94], ebx
        c.eax = c.esp + 0x8Cu;  // 004CF88E lea eax, [esp+0x8C]
        Push(c, c.eax);  // 004CF895 push eax
        Push(c, 0xB527D7F6u);  // 004CF896 push 0xB527D7F6
        c.ecx = c.esi;  // 004CF89B mov ecx, esi
        W32(c.esp + 0x128u, 0x3u);  // 004CF89D mov dword ptr [esp+0x128], 0x03
        CallAt(c, 0x0045CC80, 0x004CF8AD);  // 004CF8A8 call 0x0045CC80
        W32(c.esp + 0x120u, 0xFFFFFFFFu);  // 004CF8AD mov dword ptr [esp+0x120], 0xFFFFFFFF
    }
    c.esi = R32(c.eax);  // 004CF8B8 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 004CF8BD jnbe 0x004CF8CA
        Push(c, 0x4u);  // 004CF8BF push 0x04
        Push(c, 0x1u);  // 004CF8C1 push 0x01
        c.ecx = c.esi;  // 004CF8C3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004CF8CA);  // 004CF8C5 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004CF8CA mov esi, [esi]
    c.eax = R32(c.esi);  // 004CF8CC mov eax, [esi]
    c.ecx = c.esp + 0xD4u;  // 004CF8CE lea ecx, [esp+0xD4]
    Push(c, c.ecx);  // 004CF8D5 push ecx
    Push(c, c.eax);  // 004CF8D6 push eax
    Push(c, c.edi);  // 004CF8D7 push edi
    CallAt(c, R32(0x9228CCu), 0x004CF8DE);  // 004CF8D8 call [0x009228CC]
    Push(c, 0x7D0u);  // 004CF8DE push 0x7D0
    CallAt(c, R32(0x92222Cu), 0x004CF8E9);  // 004CF8E3 call [0x0092222C]
    c.esi = c.eax;  // 004CF8E9 mov esi, eax
    c.esp = c.esp + 0x10u;  // 004CF8EB add esp, 0x10
    c.esi = c.esi + 0x5DCu;  // 004CF8EE add esi, 0x5DC
    CallAt(c, R32(0x9223C4u), 0x004CF8FA);  // 004CF8F4 call [0x009223C4]
    c.ecx = R32(0x922EC0u);  // 004CF8FA mov ecx, [0x00922EC0]
    c.eax = c.eax + c.esi;  // 004CF900 add eax, esi
    ua = c.eax; ub = c.ecx;
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004CF904 cvtsi2ss xmm0, eax
    if (ua == ub) {  // 004CF908 jnz 0x004CF912
        LoadSS(c, 0, R32(0x922EACu));  // 004CF90A movss xmm0, dword ptr [0x00922EAC]
    }
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004CF912 movss [esp+0x18], xmm0
    c.edx = R32(c.esp + 0x18u);  // 004CF918 mov edx, [esp+0x18]
    W32(c.esp + 0x10u, c.edx);  // 004CF91C mov [esp+0x10], edx
loc_004CF920:
    CallAt(c, R32(0x9223C4u), 0x004CF926);  // 004CF920 call [0x009223C4]
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 004CF926 movss xmm1, dword ptr [esp+0x10]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004CF92C cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 004CF933 jbe 0x004CF93C
        c.eax = 0x1u;  // 004CF935 mov eax, 0x01
        goto loc_004CF93E;  // 004CF93A jmp 0x004CF93E
    }
    c.eax = 0u;  // 004CF93C xor eax, eax
loc_004CF93E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004CF93E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004CF949 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004CF989;  // 004CF94D jnp 0x004CF989
    Push(c, c.ecx);  // 004CF94F push ecx
    c.ecx = R32(0x922E84u);  // 004CF950 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 004CF956 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004CF958 mov [esp+0x18], esp
    Push(c, c.ecx);  // 004CF95C push ecx
    W32(c.eax, c.ecx);  // 004CF95D mov [eax], ecx
    c.eax = c.esp;  // 004CF95F mov eax, esp
    c.edx = c.esp + 0x39u;  // 004CF961 lea edx, [esp+0x39]
    W32(c.esp + 0x1Cu, c.esp);  // 004CF965 mov [esp+0x1C], esp
    Push(c, c.edx);  // 004CF969 push edx
    W32(c.eax, c.edi);  // 004CF96A mov [eax], edi
    CallAt(c, 0x004CB620, 0x004CF971);  // 004CF96C call 0x004CB620
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004CF971 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 004CF973 add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_004CF989;  // 004CF978 jz 0x004CF989
    Push(c, 0x3E99999Au);  // 004CF97A push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x004CF984);  // 004CF97F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004CF984 add esp, 0x04
    goto loc_004CF920;  // 004CF987 jmp 0x004CF920
loc_004CF989:
    c.eax = R32(c.esp + 0x34u);  // 004CF989 mov eax, [esp+0x34]
    c.eax = c.eax + 1u;  // 004CF98D inc eax
    c.ecx = 0u;  // 004CF98E xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x1u)) ? 1u : 0u);  // 004CF993 setnle cl
    W32(c.esp + 0x34u, c.eax);  // 004CF996 mov [esp+0x34], eax
    c.eax = c.ecx;  // 004CF99A mov eax, ecx
    if (c.eax == c.ebx) goto loc_004CF0B7;  // 004CF99E jz 0x004CF0B7
loc_004CF9A4:
    Push(c, c.ecx);  // 004CF9A4 push ecx
    c.eax = c.esp;  // 004CF9A5 mov eax, esp
    c.esi = c.esp + 0x40u;  // 004CF9A7 lea esi, [esp+0x40]
    W32(c.esp + 0x38u, c.ebx);  // 004CF9AB mov [esp+0x38], ebx
    W32(c.esp + 0x18u, c.esp);  // 004CF9AF mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 004CF9B3 mov [eax], edi
    CallAt(c, 0x004C9C90, 0x004CF9BA);  // 004CF9B5 call 0x004C9C90
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004CF9BA mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 004CF9BC add esp, 0x04
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) {  // 004CF9C1 jz 0x004CFBBB
        c.edx = R32(0x922E84u);  // 004CF9C7 mov edx, [0x00922E84]
        Push(c, c.ecx);  // 004CF9CD push ecx
        c.eax = c.esp;  // 004CF9CE mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004CF9D0 mov [esp+0x18], esp
        Push(c, c.ecx);  // 004CF9D4 push ecx
        W32(c.eax, c.edx);  // 004CF9D5 mov [eax], edx
        c.eax = c.esp;  // 004CF9D7 mov eax, esp
        W32(c.eax, c.edi);  // 004CF9D9 mov [eax], edi
        c.eax = c.esp + 0x45u;  // 004CF9DB lea eax, [esp+0x45]
        W32(c.esp + 0x1Cu, c.esp);  // 004CF9DF mov [esp+0x1C], esp
        Push(c, c.eax);  // 004CF9E3 push eax
        CallAt(c, 0x004CB620, 0x004CF9E9);  // 004CF9E4 call 0x004CB620
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004CF9E9 mov cl, byte ptr [eax]
        c.esp = c.esp + 0xCu;  // 004CF9EB add esp, 0x0C
        if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) {  // 004CF9F0 jnz 0x004CFAE4
            Push(c, c.edi);  // 004CF9F6 push edi
            CallAt(c, 0x0011DB20, 0x004CF9FC);  // 004CF9F7 call 0x0011DB20
            c.esi = c.eax;  // 004CF9FC mov esi, eax
            c.esp = c.esp + 0x4u;  // 004CF9FE add esp, 0x04
            if (c.esi == c.ebx) {  // 004CFA03 jnz 0x004CFA0A
                c.esi = 0x922E94u;  // 004CFA05 mov esi, 0x922E94
            }
            Push(c, 0xB527D7F6u);  // 004CFA0A push 0xB527D7F6
            c.ecx = c.esi;  // 004CFA0F mov ecx, esi
            CallAt(c, 0x0011DB70, 0x004CFA16);  // 004CFA11 call 0x0011DB70
            if (c.eax == c.ebx) {  // 004CFA18 jnz 0x004CFA60
                W32(c.esp + 0xC8u, c.ebx);  // 004CFA1A mov [esp+0xC8], ebx
                W32(c.esp + 0xCCu, c.ebx);  // 004CFA21 mov [esp+0xCC], ebx
                W32(c.esp + 0xD0u, c.ebx);  // 004CFA28 mov [esp+0xD0], ebx
                c.ecx = c.esp + 0xC8u;  // 004CFA2F lea ecx, [esp+0xC8]
                Push(c, c.ecx);  // 004CFA36 push ecx
                Push(c, 0xB527D7F6u);  // 004CFA37 push 0xB527D7F6
                c.ecx = c.esi;  // 004CFA3C mov ecx, esi
                W32(c.esp + 0x128u, 0x4u);  // 004CFA3E mov dword ptr [esp+0x128], 0x04
                CallAt(c, 0x0045CC80, 0x004CFA4E);  // 004CFA49 call 0x0045CC80
                W32(c.esp + 0x120u, 0xFFFFFFFFu);  // 004CFA4E mov dword ptr [esp+0x120], 0xFFFFFFFF
                c.esp = c.esp;  // 004CFA59 lea esp, [esp]
            }
            c.esi = R32(c.eax);  // 004CFA60 mov esi, [eax]
            if (R32(c.esi + 0x8u) <= c.ebx) {  // 004CFA65 jnbe 0x004CFA72
                Push(c, 0x4u);  // 004CFA67 push 0x04
                Push(c, 0x1u);  // 004CFA69 push 0x01
                c.ecx = c.esi;  // 004CFA6B mov ecx, esi
                CallAt(c, 0x00015A90, 0x004CFA72);  // 004CFA6D call 0x00015A90
            }
            c.esi = R32(c.esi);  // 004CFA72 mov esi, [esi]
            c.ebp = R32(c.esi);  // 004CFA74 mov ebp, [esi]
            Push(c, c.ecx);  // 004CFA76 push ecx
            c.eax = c.esp;  // 004CFA77 mov eax, esp
            c.esi = c.esp + 0x42u;  // 004CFA79 lea esi, [esp+0x42]
            W32(c.eax, c.edi);  // 004CFA7D mov [eax], edi
            CallAt(c, 0x004C9C90, 0x004CFA84);  // 004CFA7F call 0x004C9C90
            SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004CFA84 mov cl, byte ptr [eax]
            c.esp = c.esp + 0x4u;  // 004CFA86 add esp, 0x04
            if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) {  // 004CFA8B jz 0x004CFAB9
                Push(c, c.ecx);  // 004CFA8D push ecx
                c.eax = c.esp;  // 004CFA8E mov eax, esp
                Push(c, c.edi);  // 004CFA90 push edi
                W32(c.eax, c.ebp);  // 004CFA91 mov [eax], ebp
                CallAt(c, 0x0011DB20, 0x004CFA98);  // 004CFA93 call 0x0011DB20
                c.esp = c.esp + 0x4u;  // 004CFA98 add esp, 0x04
                if (c.eax == c.ebx) {  // 004CFA9D jnz 0x004CFAA4
                    c.eax = 0x922E94u;  // 004CFA9F mov eax, 0x922E94
                }
                Push(c, 0xB527D7F6u);  // 004CFAA4 push 0xB527D7F6
                c.ecx = c.eax;  // 004CFAA9 mov ecx, eax
                CallAt(c, 0x0045CD50, 0x004CFAB0);  // 004CFAAB call 0x0045CD50
                Push(c, c.eax);  // 004CFAB0 push eax
                CallAt(c, 0x0019BA60, 0x004CFAB6);  // 004CFAB1 call 0x0019BA60
                c.esp = c.esp + 0x8u;  // 004CFAB6 add esp, 0x08
            }
            Push(c, 0xD76D0BDu);  // 004CFAB9 push 0xD76D0BD
            Push(c, c.edi);  // 004CFABE push edi
            CallAt(c, R32(0x9221A4u), 0x004CFAC5);  // 004CFABF call [0x009221A4]
            Push(c, c.ebx);  // 004CFAC5 push ebx
            CallAt(c, 0x0011E540, 0x004CFACB);  // 004CFAC6 call 0x0011E540
            c.ebp = R32(c.esp + 0x50u);  // 004CFACB mov ebp, [esp+0x50]
            c.esp = c.esp + 0xCu;  // 004CFACF add esp, 0x0C
            Push(c, 0x3E99999Au);  // 004CFAD2 push 0x3E99999A
            CallAt(c, 0x0011E4F0, 0x004CFADC);  // 004CFAD7 call 0x0011E4F0
            c.esp = c.esp + 0x4u;  // 004CFADC add esp, 0x04
            goto loc_004CF0B7;  // 004CFADF jmp 0x004CF0B7
        }
        c.esi = c.ebp + 0x2710u;  // 004CFAE4 lea esi, [ebp+0x2710]
        CallAt(c, R32(0x9223C4u), 0x004CFAF0);  // 004CFAEA call [0x009223C4]
        c.edx = 0u;  // 004CFAF0 xor edx, edx
        SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.esi)) ? 1u : 0u);  // 004CFAF4 setnle dl
        c.eax = c.edx;  // 004CFAF7 mov eax, edx
        if (c.eax == c.ebx) goto loc_004CFBC5;  // 004CFAFB jz 0x004CFBC5
        Push(c, 0xD76D0BDu);  // 004CFB01 push 0xD76D0BD
        Push(c, c.edi);  // 004CFB06 push edi
        CallAt(c, R32(0x9221A4u), 0x004CFB0D);  // 004CFB07 call [0x009221A4]
        Push(c, 0x64u);  // 004CFB0D push 0x64
        CallAt(c, R32(0x92222Cu), 0x004CFB15);  // 004CFB0F call [0x0092222C]
        c.esp = c.esp + 0xCu;  // 004CFB15 add esp, 0x0C
        if (int32_t(c.eax) <= int32_t(0x4Bu)) goto loc_004CFBC5;  // 004CFB1B jle 0x004CFBC5
        Push(c, c.ebx);  // 004CFB21 push ebx
        CallAt(c, 0x0011E540, 0x004CFB27);  // 004CFB22 call 0x0011E540
        Push(c, c.edi);  // 004CFB27 push edi
        CallAt(c, 0x0011DB20, 0x004CFB2D);  // 004CFB28 call 0x0011DB20
        c.esp = c.esp + 0x8u;  // 004CFB2D add esp, 0x08
        if (c.eax == c.ebx) {  // 004CFB32 jnz 0x004CFB39
            c.eax = 0x922E94u;  // 004CFB34 mov eax, 0x922E94
        }
        Push(c, 0xB527D7F6u);  // 004CFB39 push 0xB527D7F6
        c.ecx = c.eax;  // 004CFB3E mov ecx, eax
        CallAt(c, 0x0045CD50, 0x004CFB45);  // 004CFB40 call 0x0045CD50
        c.esp = c.esp - 0xCu;  // 004CFB45 sub esp, 0x0C
        c.ecx = c.esp;  // 004CFB48 mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 004CFB4A mov [esp+0x20], esp
        Push(c, c.eax);  // 004CFB4E push eax
        W32(c.ecx, c.ebx);  // 004CFB4F mov [ecx], ebx
        W32(c.ecx + 0x4u, c.ebx);  // 004CFB51 mov [ecx+0x04], ebx
        W32(c.ecx + 0x8u, c.ebx);  // 004CFB54 mov [ecx+0x08], ebx
        CallAt(c, 0x0045C270, 0x004CFB5C);  // 004CFB57 call 0x0045C270
        c.eax = c.esp + 0xF4u;  // 004CFB5C lea eax, [esp+0xF4]
        Push(c, c.eax);  // 004CFB63 push eax
        CallAt(c, 0x004C9850, 0x004CFB69);  // 004CFB64 call 0x004C9850
        c.esp = c.esp + 0x10u;  // 004CFB69 add esp, 0x10
        Push(c, c.eax);  // 004CFB6C push eax
        Push(c, c.edi);  // 004CFB6D push edi
        W32(c.esp + 0x128u, 0x5u);  // 004CFB6E mov dword ptr [esp+0x128], 0x05
        CallAt(c, 0x0011DB20, 0x004CFB7E);  // 004CFB79 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 004CFB7E add esp, 0x04
        if (c.eax == c.ebx) {  // 004CFB83 jnz 0x004CFB8A
            c.eax = 0x922E94u;  // 004CFB85 mov eax, 0x922E94
        }
        Push(c, 0xB527D7F6u);  // 004CFB8A push 0xB527D7F6
        c.ecx = c.eax;  // 004CFB8F mov ecx, eax
        CallAt(c, 0x0045CD50, 0x004CFB96);  // 004CFB91 call 0x0045CD50
        c.ecx = c.eax;  // 004CFB96 mov ecx, eax
        CallAt(c, 0x0045C270, 0x004CFB9D);  // 004CFB98 call 0x0045C270
        c.eax = R32(c.esp + 0xE8u);  // 004CFB9D mov eax, [esp+0xE8]
        ua = c.eax; ub = c.ebx;
        W32(c.esp + 0x120u, 0xFFFFFFFFu);  // 004CFBA6 mov dword ptr [esp+0x120], 0xFFFFFFFF
        if (ua == ub) goto loc_004CFBC5;  // 004CFBB1 jz 0x004CFBC5
        Push(c, c.eax);  // 004CFBB3 push eax
        CallAt(c, 0x002F5E10, 0x004CFBB9);  // 004CFBB4 call 0x002F5E10
        goto loc_004CFBC2;  // 004CFBB9 jmp 0x004CFBC2
    }
    Push(c, c.edi);  // 004CFBBB push edi
    CallAt(c, R32(0x9228D0u), 0x004CFBC2);  // 004CFBBC call [0x009228D0]
loc_004CFBC2:
    c.esp = c.esp + 0x4u;  // 004CFBC2 add esp, 0x04
loc_004CFBC5:
    Push(c, 0x3E99999Au);  // 004CFBC5 push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x004CFBCF);  // 004CFBCA call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004CFBCF add esp, 0x04
    goto loc_004CF0B7;  // 004CFBD2 jmp 0x004CF0B7
}

// BroLvl_tunisia_Event7Panzers_WaitTillLoop_4D3310 (004D3310): a piece of BroLvl_tunisia_Event7Panzers (+0x6F0); the texts event7_panzer3, event7_panzer3_node, event7_panzer4, event7_panzer4_node, event7_panzer5, event7_panzer5_node, event7_panzer6, event7_panzer6_node, targetname, tunisia_utility::CommendPlayer; calls Scr_WaitTill, ScriptString_FromText, BroLvl_tunisia_SpawnPanzerIV, DynArray_Resize, ScriptString_Release, ScrField_script_accuracy, ScrField_Default_9A652FCD, Scr_HashName, PtrVector_Assign_PROLOGUE_45C270, BroLvl_tunisia_SpawnArray, Scr_Wait; the script interface's 0x9221A4, 0x9221D0, 0x922928, 0x92216C, 0x922214, 0x922210, 0x9221BC, 0x922880; a loop; an SEH frame
void BroLvl_tunisia_Event7Panzers_WaitTillLoop_4D3310(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004D3310 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004D3316 push 0xFFFFFFFF
    Push(c, 0x34522Cu);  // 004D3318 push 0x34522C
    Push(c, c.eax);  // 004D331D push eax
    c.eax = R32(0x921D6Cu);  // 004D331E mov eax, [0x00921D6C]
    W32(c.fs_base, c.esp);  // 004D3323 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004D332A sub esp, 0x10
    ua = c.eax;
    Push(c, c.ebx);  // 004D332F push ebx
    Push(c, c.ebp);  // 004D3330 push ebp
    Push(c, c.esi);  // 004D3331 push esi
    Push(c, c.edi);  // 004D3332 push edi
    if (ua != 0) {  // 004D3333 jz 0x004D333A
        c.ecx = c.eax + 0x4u;  // 004D3335 lea ecx, [eax+0x04]
        goto loc_004D333C;  // 004D3338 jmp 0x004D333C
    }
    c.ecx = 0u;  // 004D333A xor ecx, ecx
loc_004D333C:
    c.eax = 0x674430F8u;  // 004D333C mov eax, 0x674430F8
    Push(c, c.eax);  // 004D3341 push eax
    Push(c, c.ecx);  // 004D3342 push ecx
    c.ecx = R32(c.ecx);  // 004D3343 mov ecx, [ecx]
    c.eax = c.esp;  // 004D3345 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004D3347 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 004D334B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004D3352);  // 004D334D call 0x0011E570
    c.eax = R32(0x921D6Cu);  // 004D3352 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004D3357 add esp, 0x08
    if (c.eax != 0) {  // 004D335C jz 0x004D3363
        c.eax = c.eax + 0x4u;  // 004D335E add eax, 0x04
        goto loc_004D3365;  // 004D3361 jmp 0x004D3365
    }
    c.eax = 0u;  // 004D3363 xor eax, eax
loc_004D3365:
    c.eax = R32(c.eax);  // 004D3365 mov eax, [eax]
    Push(c, 0x6964770u);  // 004D3367 push 0x6964770
    Push(c, c.eax);  // 004D336C push eax
    CallAt(c, R32(0x9221A4u), 0x004D3373);  // 004D336D call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 004D3373 add esp, 0x04
    W32(c.esp + 0x18u, c.esp);  // 004D3376 mov [esp+0x18], esp
    c.eax = c.esp;  // 004D337A mov eax, esp
    Push(c, c.ecx);  // 004D337C push ecx
    c.ecx = c.esp;  // 004D337D mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004D337F mov [esp+0x1C], esp
    Push(c, 0x7FEFC0u);  // 004D3383 push 0x7FEFC0
    W32(c.eax, 0x0u);  // 004D3388 mov dword ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x004D3393);  // 004D338E call 0x0011EB50
    Push(c, c.ecx);  // 004D3393 push ecx
    c.ecx = c.esp;  // 004D3394 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004D3396 mov [esp+0x1C], esp
    Push(c, 0x7FEFACu);  // 004D339A push 0x7FEFAC
    W32(c.esp + 0x38u, 0x0u);  // 004D339F mov dword ptr [esp+0x38], 0x00
    CallAt(c, 0x0011EB50, 0x004D33AC);  // 004D33A7 call 0x0011EB50
    c.edx = c.esp + 0x24u;  // 004D33AC lea edx, [esp+0x24]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 004D33B0 or ebp, 0xFFFFFFFF
    Push(c, c.edx);  // 004D33B3 push edx
    W32(c.esp + 0x38u, c.ebp);  // 004D33B4 mov [esp+0x38], ebp
    CallAt(c, 0x004C4730, 0x004D33BD);  // 004D33B8 call 0x004C4730
    c.esi = R32(0x921D6Cu);  // 004D33BD mov esi, [0x00921D6C]
    c.esi = c.esi + 0x878u;  // 004D33C3 add esi, 0x878
    c.edi = c.eax;  // 004D33C9 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 004D33CB mov eax, [esi+0x08]
    c.esp = c.esp + 0x10u;  // 004D33CE add esp, 0x10
    if (int32_t(c.eax) == 0) {  // 004D33D3 jnbe 0x004D33E0
        Push(c, 0x4u);  // 004D33D5 push 0x04
        Push(c, 0x1u);  // 004D33D7 push 0x01
        c.ecx = c.esi;  // 004D33D9 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D33E0);  // 004D33DB call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D33E0 mov eax, [edi]
    c.esi = R32(c.esi);  // 004D33E2 mov esi, [esi]
    Push(c, c.ecx);  // 004D33E4 push ecx
    W32(c.esi, c.eax);  // 004D33E5 mov [esi], eax
    W32(c.esp + 0x1Cu, c.esp);  // 004D33E7 mov [esp+0x1C], esp
    c.eax = c.esp;  // 004D33EB mov eax, esp
    Push(c, c.ecx);  // 004D33ED push ecx
    c.ecx = c.esp;  // 004D33EE mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004D33F0 mov [esp+0x20], esp
    Push(c, 0x7FEF9Cu);  // 004D33F4 push 0x7FEF9C
    W32(c.eax, 0x0u);  // 004D33F9 mov dword ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x004D3404);  // 004D33FF call 0x0011EB50
    Push(c, c.ecx);  // 004D3404 push ecx
    c.ecx = c.esp;  // 004D3405 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004D3407 mov [esp+0x20], esp
    Push(c, 0x7FEF88u);  // 004D340B push 0x7FEF88
    W32(c.esp + 0x38u, 0x1u);  // 004D3410 mov dword ptr [esp+0x38], 0x01
    CallAt(c, 0x0011EB50, 0x004D341D);  // 004D3418 call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 004D341D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004D3421 push ecx
    W32(c.esp + 0x38u, c.ebp);  // 004D3422 mov [esp+0x38], ebp
    CallAt(c, 0x004C4730, 0x004D342B);  // 004D3426 call 0x004C4730
    c.esi = R32(0x921D6Cu);  // 004D342B mov esi, [0x00921D6C]
    c.esi = c.esi + 0x878u;  // 004D3431 add esi, 0x878
    c.edi = c.eax;  // 004D3437 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 004D3439 mov eax, [esi+0x08]
    c.esp = c.esp + 0x10u;  // 004D343C add esp, 0x10
    ua = c.eax; ub = 0x1u;
    c.ebx = 0x2u;  // 004D3442 mov ebx, 0x02
    if (ua <= ub) {  // 004D3447 jnbe 0x004D3453
        Push(c, 0x5u);  // 004D3449 push 0x05
        Push(c, c.ebx);  // 004D344B push ebx
        c.ecx = c.esi;  // 004D344C mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D3453);  // 004D344E call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D3453 mov esi, [esi]
    c.edx = R32(c.edi);  // 004D3455 mov edx, [edi]
    Push(c, c.ecx);  // 004D3457 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 004D3458 mov [esp+0x1C], esp
    c.eax = c.esp;  // 004D345C mov eax, esp
    Push(c, c.ecx);  // 004D345E push ecx
    c.esi = c.esi + 0x4u;  // 004D345F add esi, 0x04
    c.ecx = c.esp;  // 004D3462 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004D3464 mov [esp+0x20], esp
    W32(c.esi, c.edx);  // 004D3468 mov [esi], edx
    Push(c, 0x7FEF78u);  // 004D346A push 0x7FEF78
    W32(c.eax, 0x0u);  // 004D346F mov dword ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x004D347A);  // 004D3475 call 0x0011EB50
    Push(c, c.ecx);  // 004D347A push ecx
    c.ecx = c.esp;  // 004D347B mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004D347D mov [esp+0x20], esp
    Push(c, 0x7FEF64u);  // 004D3481 push 0x7FEF64
    W32(c.esp + 0x38u, c.ebx);  // 004D3486 mov [esp+0x38], ebx
    CallAt(c, 0x0011EB50, 0x004D348F);  // 004D348A call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 004D348F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004D3493 push eax
    W32(c.esp + 0x38u, c.ebp);  // 004D3494 mov [esp+0x38], ebp
    CallAt(c, 0x004C4730, 0x004D349D);  // 004D3498 call 0x004C4730
    c.esi = R32(0x921D6Cu);  // 004D349D mov esi, [0x00921D6C]
    c.esi = c.esi + 0x878u;  // 004D34A3 add esi, 0x878
    c.edi = c.eax;  // 004D34A9 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 004D34AB mov eax, [esi+0x08]
    c.esp = c.esp + 0x10u;  // 004D34AE add esp, 0x10
    if (c.eax <= c.ebx) {  // 004D34B3 jnbe 0x004D34C0
        Push(c, 0x6u);  // 004D34B5 push 0x06
        Push(c, 0x3u);  // 004D34B7 push 0x03
        c.ecx = c.esi;  // 004D34B9 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D34C0);  // 004D34BB call 0x00015A90
    }
    c.ecx = R32(c.edi);  // 004D34C0 mov ecx, [edi]
    c.esi = R32(c.esi);  // 004D34C2 mov esi, [esi]
    Push(c, c.ecx);  // 004D34C4 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 004D34C5 mov [esp+0x1C], esp
    c.eax = c.esp;  // 004D34C9 mov eax, esp
    Push(c, c.ecx);  // 004D34CB push ecx
    c.esi = c.esi + 0x8u;  // 004D34CC add esi, 0x08
    W32(c.esi, c.ecx);  // 004D34CF mov [esi], ecx
    c.ecx = c.esp;  // 004D34D1 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004D34D3 mov [esp+0x20], esp
    Push(c, 0x7FEF54u);  // 004D34D7 push 0x7FEF54
    W32(c.eax, 0x0u);  // 004D34DC mov dword ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x004D34E7);  // 004D34E2 call 0x0011EB50
    Push(c, c.ecx);  // 004D34E7 push ecx
    c.ecx = c.esp;  // 004D34E8 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004D34EA mov [esp+0x20], esp
    c.ebx = 0x3u;  // 004D34EE mov ebx, 0x03
    Push(c, 0x7FEF40u);  // 004D34F3 push 0x7FEF40
    W32(c.esp + 0x38u, c.ebx);  // 004D34F8 mov [esp+0x38], ebx
    CallAt(c, 0x0011EB50, 0x004D3501);  // 004D34FC call 0x0011EB50
    c.edx = c.esp + 0x1Cu;  // 004D3501 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004D3505 push edx
    W32(c.esp + 0x38u, c.ebp);  // 004D3506 mov [esp+0x38], ebp
    CallAt(c, 0x004C4730, 0x004D350F);  // 004D350A call 0x004C4730
    c.esi = R32(0x921D6Cu);  // 004D350F mov esi, [0x00921D6C]
    c.esi = c.esi + 0x878u;  // 004D3515 add esi, 0x878
    c.edi = c.eax;  // 004D351B mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 004D351D mov eax, [esi+0x08]
    c.esp = c.esp + 0x10u;  // 004D3520 add esp, 0x10
    if (c.eax <= c.ebx) {  // 004D3525 jnbe 0x004D3532
        Push(c, 0x7u);  // 004D3527 push 0x07
        Push(c, 0x4u);  // 004D3529 push 0x04
        c.ecx = c.esi;  // 004D352B mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D3532);  // 004D352D call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D3532 mov eax, [esi]
    c.ecx = R32(c.edi);  // 004D3534 mov ecx, [edi]
    c.eax = c.eax + 0xCu;  // 004D3536 add eax, 0x0C
    W32(c.eax, c.ecx);  // 004D3539 mov [eax], ecx
    Push(c, 0x82DDA8u);  // 004D353B push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004D3540 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004D3549);  // 004D3544 call 0x0011EB50
    Push(c, 0x7FEFACu);  // 004D3549 push 0x7FEFAC
    c.ecx = c.esp + 0x14u;  // 004D354E lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, 0x4u);  // 004D3552 mov dword ptr [esp+0x2C], 0x04
    CallAt(c, 0x0011EB50, 0x004D355F);  // 004D355A call 0x0011EB50
    Push(c, 0x0u);  // 004D355F push 0x00
    Push(c, 0x0u);  // 004D3561 push 0x00
    c.edx = c.esp + 0x1Cu;  // 004D3563 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004D3567 push edx
    c.eax = c.esp + 0x1Cu;  // 004D3568 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004D356C push eax
    W8(c.esp + 0x38u, uint8_t(0x5u));  // 004D356D mov byte ptr [esp+0x38], 0x05
    CallAt(c, R32(0x9221D0u), 0x004D3578);  // 004D3572 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004D3578 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004D357B lea ecx, [esp+0x10]
    c.edi = c.eax;  // 004D357F mov edi, eax
    W8(c.esp + 0x28u, uint8_t(0x4u));  // 004D3581 mov byte ptr [esp+0x28], 0x04
    CallAt(c, 0x0011D640, 0x004D358B);  // 004D3586 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004D358B lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.ebp);  // 004D358F mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x004D3598);  // 004D3593 call 0x0011D640
    c.esi = R32(0x921D6Cu);  // 004D3598 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x880u);  // 004D359E mov eax, [esi+0x880]
    c.esi = c.esi + 0x878u;  // 004D35A4 add esi, 0x878
    if (int32_t(c.eax) == 0) {  // 004D35AC jnbe 0x004D35B9
        Push(c, 0x4u);  // 004D35AE push 0x04
        Push(c, 0x1u);  // 004D35B0 push 0x01
        c.ecx = c.esi;  // 004D35B2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D35B9);  // 004D35B4 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D35B9 mov esi, [esi]
    c.esi = R32(c.esi);  // 004D35BB mov esi, [esi]
    Push(c, 0x10u);  // 004D35BD push 0x10
    CallAt(c, R32(0x922928u), 0x004D35C5);  // 004D35BF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D35C5 add esp, 0x04
    ua = c.eax;
    c.ebx = 0x4C6200u;  // 004D35CA mov ebx, 0x4C6200
    if (ua != 0) {  // 004D35CF jz 0x004D35E2
        W32(c.eax, 0x7F8F1Cu);  // 004D35D1 mov dword ptr [eax], 0x7F8F1C
        W32(c.eax + 0x4u, c.ebx);  // 004D35D7 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 004D35DA mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 004D35DD mov [eax+0x0C], edi
        goto loc_004D35E4;  // 004D35E0 jmp 0x004D35E4
    }
    c.eax = 0u;  // 004D35E2 xor eax, eax
loc_004D35E4:
    Push(c, 0x0u);  // 004D35E4 push 0x00
    Push(c, c.eax);  // 004D35E6 push eax
    Push(c, c.esi);  // 004D35E7 push esi
    Push(c, 0x0u);  // 004D35E8 push 0x00
    Push(c, 0x0u);  // 004D35EA push 0x00
    Push(c, 0x0u);  // 004D35EC push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D35F4);  // 004D35EE call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004D35F4 add esp, 0x18
    Push(c, 0x82DDA8u);  // 004D35F7 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004D35FC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004D3605);  // 004D3600 call 0x0011EB50
    Push(c, 0x7FEF88u);  // 004D3605 push 0x7FEF88
    c.ecx = c.esp + 0x18u;  // 004D360A lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, 0x6u);  // 004D360E mov dword ptr [esp+0x2C], 0x06
    CallAt(c, 0x0011EB50, 0x004D361B);  // 004D3616 call 0x0011EB50
    Push(c, 0x0u);  // 004D361B push 0x00
    Push(c, 0x0u);  // 004D361D push 0x00
    c.ecx = c.esp + 0x18u;  // 004D361F lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004D3623 push ecx
    c.edx = c.esp + 0x20u;  // 004D3624 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004D3628 push edx
    W8(c.esp + 0x38u, uint8_t(0x7u));  // 004D3629 mov byte ptr [esp+0x38], 0x07
    CallAt(c, R32(0x9221D0u), 0x004D3634);  // 004D362E call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004D3634 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 004D3637 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 004D363B mov edi, eax
    W8(c.esp + 0x28u, uint8_t(0x6u));  // 004D363D mov byte ptr [esp+0x28], 0x06
    CallAt(c, 0x0011D640, 0x004D3647);  // 004D3642 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004D3647 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.ebp);  // 004D364B mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x004D3654);  // 004D364F call 0x0011D640
    c.esi = R32(0x921D6Cu);  // 004D3654 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x880u);  // 004D365A mov eax, [esi+0x880]
    c.esi = c.esi + 0x878u;  // 004D3660 add esi, 0x878
    if (c.eax <= 0x1u) {  // 004D3669 jnbe 0x004D3676
        Push(c, 0x5u);  // 004D366B push 0x05
        Push(c, 0x2u);  // 004D366D push 0x02
        c.ecx = c.esi;  // 004D366F mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D3676);  // 004D3671 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D3676 mov esi, [esi]
    c.esi = c.esi + 0x4u;  // 004D3678 add esi, 0x04
    c.esi = R32(c.esi);  // 004D367B mov esi, [esi]
    Push(c, 0x10u);  // 004D367D push 0x10
    CallAt(c, R32(0x922928u), 0x004D3685);  // 004D367F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D3685 add esp, 0x04
    if (c.eax != 0) {  // 004D368A jz 0x004D369D
        W32(c.eax, 0x7F8F1Cu);  // 004D368C mov dword ptr [eax], 0x7F8F1C
        W32(c.eax + 0x4u, c.ebx);  // 004D3692 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 004D3695 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 004D3698 mov [eax+0x0C], edi
        goto loc_004D369F;  // 004D369B jmp 0x004D369F
    }
    c.eax = 0u;  // 004D369D xor eax, eax
loc_004D369F:
    Push(c, 0x0u);  // 004D369F push 0x00
    Push(c, c.eax);  // 004D36A1 push eax
    Push(c, c.esi);  // 004D36A2 push esi
    Push(c, 0x0u);  // 004D36A3 push 0x00
    Push(c, 0x0u);  // 004D36A5 push 0x00
    Push(c, 0x0u);  // 004D36A7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D36AF);  // 004D36A9 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004D36AF add esp, 0x18
    Push(c, 0x82DDA8u);  // 004D36B2 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004D36B7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004D36C0);  // 004D36BB call 0x0011EB50
    Push(c, 0x7FEF64u);  // 004D36C0 push 0x7FEF64
    c.ecx = c.esp + 0x18u;  // 004D36C5 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, 0x8u);  // 004D36C9 mov dword ptr [esp+0x2C], 0x08
    CallAt(c, 0x0011EB50, 0x004D36D6);  // 004D36D1 call 0x0011EB50
    Push(c, 0x0u);  // 004D36D6 push 0x00
    Push(c, 0x0u);  // 004D36D8 push 0x00
    c.eax = c.esp + 0x18u;  // 004D36DA lea eax, [esp+0x18]
    Push(c, c.eax);  // 004D36DE push eax
    c.ecx = c.esp + 0x20u;  // 004D36DF lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004D36E3 push ecx
    W8(c.esp + 0x38u, uint8_t(0x9u));  // 004D36E4 mov byte ptr [esp+0x38], 0x09
    CallAt(c, R32(0x9221D0u), 0x004D36EF);  // 004D36E9 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004D36EF add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 004D36F2 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 004D36F6 mov edi, eax
    W8(c.esp + 0x28u, uint8_t(0x8u));  // 004D36F8 mov byte ptr [esp+0x28], 0x08
    CallAt(c, 0x0011D640, 0x004D3702);  // 004D36FD call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004D3702 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.ebp);  // 004D3706 mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x004D370F);  // 004D370A call 0x0011D640
    c.esi = R32(0x921D6Cu);  // 004D370F mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x880u);  // 004D3715 mov eax, [esi+0x880]
    c.esi = c.esi + 0x878u;  // 004D371B add esi, 0x878
    if (c.eax <= 0x2u) {  // 004D3724 jnbe 0x004D3731
        Push(c, 0x6u);  // 004D3726 push 0x06
        Push(c, 0x3u);  // 004D3728 push 0x03
        c.ecx = c.esi;  // 004D372A mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D3731);  // 004D372C call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D3731 mov esi, [esi]
    c.esi = c.esi + 0x8u;  // 004D3733 add esi, 0x08
    c.esi = R32(c.esi);  // 004D3736 mov esi, [esi]
    Push(c, 0x10u);  // 004D3738 push 0x10
    CallAt(c, R32(0x922928u), 0x004D3740);  // 004D373A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D3740 add esp, 0x04
    if (c.eax != 0) {  // 004D3745 jz 0x004D3758
        W32(c.eax, 0x7F8F1Cu);  // 004D3747 mov dword ptr [eax], 0x7F8F1C
        W32(c.eax + 0x4u, c.ebx);  // 004D374D mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 004D3750 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 004D3753 mov [eax+0x0C], edi
        goto loc_004D375A;  // 004D3756 jmp 0x004D375A
    }
    c.eax = 0u;  // 004D3758 xor eax, eax
loc_004D375A:
    Push(c, 0x0u);  // 004D375A push 0x00
    Push(c, c.eax);  // 004D375C push eax
    Push(c, c.esi);  // 004D375D push esi
    Push(c, 0x0u);  // 004D375E push 0x00
    Push(c, 0x0u);  // 004D3760 push 0x00
    Push(c, 0x0u);  // 004D3762 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D376A);  // 004D3764 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004D376A add esp, 0x18
    Push(c, 0x82DDA8u);  // 004D376D push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004D3772 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004D377B);  // 004D3776 call 0x0011EB50
    c.ebx = 0xAu;  // 004D377B mov ebx, 0x0A
    Push(c, 0x7FEF40u);  // 004D3780 push 0x7FEF40
    c.ecx = c.esp + 0x18u;  // 004D3785 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 004D3789 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x004D3792);  // 004D378D call 0x0011EB50
    Push(c, 0x0u);  // 004D3792 push 0x00
    Push(c, 0x0u);  // 004D3794 push 0x00
    c.edx = c.esp + 0x18u;  // 004D3796 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004D379A push edx
    c.eax = c.esp + 0x20u;  // 004D379B lea eax, [esp+0x20]
    Push(c, c.eax);  // 004D379F push eax
    W8(c.esp + 0x38u, uint8_t(0xBu));  // 004D37A0 mov byte ptr [esp+0x38], 0x0B
    CallAt(c, R32(0x9221D0u), 0x004D37AB);  // 004D37A5 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004D37AB add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 004D37AE lea ecx, [esp+0x14]
    c.edi = c.eax;  // 004D37B2 mov edi, eax
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 004D37B4 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x004D37BD);  // 004D37B8 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004D37BD lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.ebp);  // 004D37C1 mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x004D37CA);  // 004D37C5 call 0x0011D640
    c.esi = R32(0x921D6Cu);  // 004D37CA mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x880u);  // 004D37D0 mov eax, [esi+0x880]
    c.esi = c.esi + 0x878u;  // 004D37D6 add esi, 0x878
    if (c.eax <= 0x3u) {  // 004D37DF jnbe 0x004D37EC
        Push(c, 0x7u);  // 004D37E1 push 0x07
        Push(c, 0x4u);  // 004D37E3 push 0x04
        c.ecx = c.esi;  // 004D37E5 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D37EC);  // 004D37E7 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D37EC mov esi, [esi]
    c.esi = c.esi + 0xCu;  // 004D37EE add esi, 0x0C
    c.esi = R32(c.esi);  // 004D37F1 mov esi, [esi]
    Push(c, 0x10u);  // 004D37F3 push 0x10
    CallAt(c, R32(0x922928u), 0x004D37FB);  // 004D37F5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D37FB add esp, 0x04
    if (c.eax != 0) {  // 004D3800 jz 0x004D3817
        W32(c.eax, 0x7F8F1Cu);  // 004D3802 mov dword ptr [eax], 0x7F8F1C
        W32(c.eax + 0x4u, 0x4C6200u);  // 004D3808 mov dword ptr [eax+0x04], 0x4C6200
        W32(c.eax + 0x8u, c.esi);  // 004D380F mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 004D3812 mov [eax+0x0C], edi
        goto loc_004D3819;  // 004D3815 jmp 0x004D3819
    }
    c.eax = 0u;  // 004D3817 xor eax, eax
loc_004D3819:
    Push(c, 0x0u);  // 004D3819 push 0x00
    Push(c, c.eax);  // 004D381B push eax
    Push(c, c.esi);  // 004D381C push esi
    Push(c, 0x0u);  // 004D381D push 0x00
    Push(c, 0x0u);  // 004D381F push 0x00
    Push(c, 0x0u);  // 004D3821 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D3829);  // 004D3823 call [0x0092216C]
    c.ecx = R32(0x921D6Cu);  // 004D3829 mov ecx, [0x00921D6C]
    W32(c.ecx + 0x8ACu, 0x1u);  // 004D382F mov dword ptr [ecx+0x8AC], 0x01
    c.edi = R32(0x921D6Cu);  // 004D3839 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x880u);  // 004D383F mov eax, [edi+0x880]
    c.edx = 0u;  // 004D3845 xor edx, edx
    c.esp = c.esp + 0x18u;  // 004D3847 add esp, 0x18
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 004D384C setnle dl
    c.eax = c.edx;  // 004D384F mov eax, edx
    if (c.eax == 0) goto loc_004D3A83;  // 004D3853 jz 0x004D3A83
    c.ebp = 0u;  // 004D3859 xor ebp, ebp
    c.esi = 0x1u;  // 004D385B mov esi, 0x01
loc_004D3860:
    c.eax = R32(c.edi + 0x880u);  // 004D3860 mov eax, [edi+0x880]
    c.edi = c.edi + 0x878u;  // 004D3866 add edi, 0x878
    c.ebx = c.esi - 0x1u;  // 004D386C lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 004D3871 jb 0x004D387F
        c.eax = c.esi + 0x3u;  // 004D3873 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D3876 push eax
        Push(c, c.esi);  // 004D3877 push esi
        c.ecx = c.edi;  // 004D3878 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D387F);  // 004D387A call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D387F mov eax, [edi]
    c.ecx = R32(c.eax + c.ebp * 1);  // 004D3881 mov ecx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 004D3884 add eax, ebp
    Push(c, c.ecx);  // 004D3886 push ecx
    CallAt(c, R32(0x922214u), 0x004D388D);  // 004D3887 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004D388D add esp, 0x04
    if (c.eax == 0) goto loc_004D3A5F;  // 004D3892 jz 0x004D3A5F
    c.edi = R32(0x921D6Cu);  // 004D3898 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x880u);  // 004D389E mov eax, [edi+0x880]
    c.edi = c.edi + 0x878u;  // 004D38A4 add edi, 0x878
    if (c.ebx >= c.eax) {  // 004D38AC jb 0x004D38BA
        c.edx = c.esi + 0x3u;  // 004D38AE lea edx, [esi+0x03]
        Push(c, c.edx);  // 004D38B1 push edx
        Push(c, c.esi);  // 004D38B2 push esi
        c.ecx = c.edi;  // 004D38B3 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D38BA);  // 004D38B5 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D38BA mov eax, [edi]
    c.eax = c.eax + c.ebp;  // 004D38BC add eax, ebp
    c.eax = R32(c.eax);  // 004D38BE mov eax, [eax]
    Push(c, c.eax);  // 004D38C0 push eax
    CallAt(c, R32(0x922210u), 0x004D38C7);  // 004D38C1 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004D38C7 add esp, 0x04
    if (c.eax == 0) goto loc_004D3A5F;  // 004D38CC jz 0x004D3A5F
    c.edi = R32(0x921D6Cu);  // 004D38D2 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x880u);  // 004D38D8 mov eax, [edi+0x880]
    c.edi = c.edi + 0x878u;  // 004D38DE add edi, 0x878
    if (c.ebx >= c.eax) {  // 004D38E6 jb 0x004D38F4
        c.eax = c.esi + 0x3u;  // 004D38E8 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D38EB push eax
        Push(c, c.esi);  // 004D38EC push esi
        c.ecx = c.edi;  // 004D38ED mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D38F4);  // 004D38EF call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D38F4 mov eax, [edi]
    c.edi = R32(c.eax + c.ebp * 1);  // 004D38F6 mov edi, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 004D38F9 add eax, ebp
    Push(c, 0xCu);  // 004D38FB push 0x0C
    CallAt(c, R32(0x922928u), 0x004D3903);  // 004D38FD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D3903 add esp, 0x04
    if (c.eax != 0) {  // 004D3908 jz 0x004D391C
        W32(c.eax, 0x7F5BA0u);  // 004D390A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4CED00u);  // 004D3910 mov dword ptr [eax+0x04], 0x4CED00
        W32(c.eax + 0x8u, c.edi);  // 004D3917 mov [eax+0x08], edi
        goto loc_004D391E;  // 004D391A jmp 0x004D391E
    }
    c.eax = 0u;  // 004D391C xor eax, eax
loc_004D391E:
    Push(c, 0x0u);  // 004D391E push 0x00
    Push(c, c.eax);  // 004D3920 push eax
    Push(c, c.edi);  // 004D3921 push edi
    Push(c, 0x0u);  // 004D3922 push 0x00
    Push(c, 0x0u);  // 004D3924 push 0x00
    Push(c, 0x0u);  // 004D3926 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D392E);  // 004D3928 call [0x0092216C]
    c.edi = R32(0x921D6Cu);  // 004D392E mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x880u);  // 004D3934 mov eax, [edi+0x880]
    c.edi = c.edi + 0x878u;  // 004D393A add edi, 0x878
    c.esp = c.esp + 0x18u;  // 004D3940 add esp, 0x18
    if (c.ebx >= c.eax) {  // 004D3945 jb 0x004D3953
        c.ecx = c.esi + 0x3u;  // 004D3947 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 004D394A push ecx
        Push(c, c.esi);  // 004D394B push esi
        c.ecx = c.edi;  // 004D394C mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D3953);  // 004D394E call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D3953 mov eax, [edi]
    c.edx = R32(c.eax + c.ebp * 1);  // 004D3955 mov edx, [eax+ebp*1]
    Push(c, c.ecx);  // 004D3958 push ecx
    c.eax = c.eax + c.ebp;  // 004D3959 add eax, ebp
    c.ecx = c.esp;  // 004D395B mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004D395D mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 004D3961 mov [ecx], edx
    CallAt(c, 0x00192770, 0x004D3968);  // 004D3963 call 0x00192770
    LoadSS(c, 0, R32(0x83EB9Cu));  // 004D3968 movss xmm0, dword ptr [0x0083EB9C]
    W32(c.eax, c.xmm[0].u[0]);  // 004D3970 movss [eax], xmm0
    c.edi = R32(0x921D6Cu);  // 004D3974 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x880u);  // 004D397A mov eax, [edi+0x880]
    c.edi = c.edi + 0x878u;  // 004D3980 add edi, 0x878
    c.esp = c.esp + 0x4u;  // 004D3986 add esp, 0x04
    if (c.ebx >= c.eax) {  // 004D398B jb 0x004D3999
        c.eax = c.esi + 0x3u;  // 004D398D lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D3990 push eax
        Push(c, c.esi);  // 004D3991 push esi
        c.ecx = c.edi;  // 004D3992 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D3999);  // 004D3994 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D3999 mov eax, [edi]
    c.edx = R32(c.eax + c.ebp * 1);  // 004D399B mov edx, [eax+ebp*1]
    Push(c, c.ecx);  // 004D399E push ecx
    c.eax = c.eax + c.ebp;  // 004D399F add eax, ebp
    c.ecx = c.esp;  // 004D39A1 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004D39A3 mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 004D39A7 mov [ecx], edx
    CallAt(c, 0x001297F0, 0x004D39AE);  // 004D39A9 call 0x001297F0
    W32(c.eax, 0x1u);  // 004D39AE mov dword ptr [eax], 0x01
    c.edi = R32(0x921D6Cu);  // 004D39B4 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x880u);  // 004D39BA mov eax, [edi+0x880]
    c.edi = c.edi + 0x878u;  // 004D39C0 add edi, 0x878
    c.esp = c.esp + 0x4u;  // 004D39C6 add esp, 0x04
    if (c.ebx >= c.eax) {  // 004D39CB jb 0x004D39D9
        c.eax = c.esi + 0x3u;  // 004D39CD lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D39D0 push eax
        Push(c, c.esi);  // 004D39D1 push esi
        c.ecx = c.edi;  // 004D39D2 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D39D9);  // 004D39D4 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D39D9 mov eax, [edi]
    c.edi = R32(c.eax + c.ebp * 1);  // 004D39DB mov edi, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 004D39DE add eax, ebp
    Push(c, 0xCu);  // 004D39E0 push 0x0C
    CallAt(c, R32(0x922928u), 0x004D39E8);  // 004D39E2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D39E8 add esp, 0x04
    if (c.eax != 0) {  // 004D39ED jz 0x004D3A01
        W32(c.eax, 0x7F5BA0u);  // 004D39EF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4CEFF0u);  // 004D39F5 mov dword ptr [eax+0x04], 0x4CEFF0
        W32(c.eax + 0x8u, c.edi);  // 004D39FC mov [eax+0x08], edi
        goto loc_004D3A03;  // 004D39FF jmp 0x004D3A03
    }
    c.eax = 0u;  // 004D3A01 xor eax, eax
loc_004D3A03:
    Push(c, 0x0u);  // 004D3A03 push 0x00
    Push(c, c.eax);  // 004D3A05 push eax
    Push(c, c.edi);  // 004D3A06 push edi
    Push(c, 0x0u);  // 004D3A07 push 0x00
    Push(c, 0x0u);  // 004D3A09 push 0x00
    Push(c, 0x0u);  // 004D3A0B push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D3A13);  // 004D3A0D call [0x0092216C]
    c.edi = R32(0x921D6Cu);  // 004D3A13 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x880u);  // 004D3A19 mov eax, [edi+0x880]
    c.edi = c.edi + 0x878u;  // 004D3A1F add edi, 0x878
    c.esp = c.esp + 0x18u;  // 004D3A25 add esp, 0x18
    if (c.ebx >= c.eax) {  // 004D3A2A jb 0x004D3A38
        c.ecx = c.esi + 0x3u;  // 004D3A2C lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 004D3A2F push ecx
        Push(c, c.esi);  // 004D3A30 push esi
        c.ecx = c.edi;  // 004D3A31 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D3A38);  // 004D3A33 call 0x00015A90
    }
    c.edi = R32(c.edi);  // 004D3A38 mov edi, [edi]
    c.edx = c.esp + 0x14u;  // 004D3A3A lea edx, [esp+0x14]
    Push(c, 0x7FD610u);  // 004D3A3E push 0x7FD610
    Push(c, c.edx);  // 004D3A43 push edx
    c.edi = c.edi + c.ebp;  // 004D3A44 add edi, ebp
    CallAt(c, 0x0011D890, 0x004D3A4B);  // 004D3A46 call 0x0011D890
    c.eax = R32(c.eax);  // 004D3A4B mov eax, [eax]
    c.edi = R32(c.edi);  // 004D3A4D mov edi, [edi]
    Push(c, c.eax);  // 004D3A4F push eax
    Push(c, 0x6730AE8u);  // 004D3A50 push 0x6730AE8
    Push(c, c.edi);  // 004D3A55 push edi
    CallAt(c, R32(0x9221BCu), 0x004D3A5C);  // 004D3A56 call [0x009221BC]
    c.esp = c.esp + 0x14u;  // 004D3A5C add esp, 0x14
loc_004D3A5F:
    c.edi = R32(0x921D6Cu);  // 004D3A5F mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x880u);  // 004D3A65 mov eax, [edi+0x880]
    c.esi = c.esi + 1u;  // 004D3A6B inc esi
    c.edx = 0u;  // 004D3A6C xor edx, edx
    c.ebp = c.ebp + 0x4u;  // 004D3A6E add ebp, 0x04
    c.ecx = c.esi - 0x1u;  // 004D3A71 lea ecx, [esi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 004D3A76 setl dl
    c.eax = c.edx;  // 004D3A79 mov eax, edx
    if (c.eax != 0) goto loc_004D3860;  // 004D3A7D jnz 0x004D3860
loc_004D3A83:
    c.eax = R32(c.edi + 0x880u);  // 004D3A83 mov eax, [edi+0x880]
    ua = c.eax;
    c.esi = c.edi + 0x878u;  // 004D3A8B lea esi, [edi+0x878]
    if (int32_t(ua) == 0) {  // 004D3A91 jnbe 0x004D3A9E
        Push(c, 0x4u);  // 004D3A93 push 0x04
        Push(c, 0x1u);  // 004D3A95 push 0x01
        c.ecx = c.esi;  // 004D3A97 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D3A9E);  // 004D3A99 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D3A9E mov esi, [esi]
    c.esi = R32(c.esi);  // 004D3AA0 mov esi, [esi]
    Push(c, c.esi);  // 004D3AA2 push esi
    CallAt(c, R32(0x922880u), 0x004D3AA9);  // 004D3AA3 call [0x00922880]
    c.esi = R32(0x921D6Cu);  // 004D3AA9 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x880u);  // 004D3AAF mov eax, [esi+0x880]
    c.esi = c.esi + 0x878u;  // 004D3AB5 add esi, 0x878
    c.esp = c.esp + 0x4u;  // 004D3ABB add esp, 0x04
    if (c.eax <= 0x1u) {  // 004D3AC1 jnbe 0x004D3ACE
        Push(c, 0x5u);  // 004D3AC3 push 0x05
        Push(c, 0x2u);  // 004D3AC5 push 0x02
        c.ecx = c.esi;  // 004D3AC7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D3ACE);  // 004D3AC9 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D3ACE mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004D3AD0 add eax, 0x04
    c.eax = R32(c.eax);  // 004D3AD3 mov eax, [eax]
    Push(c, c.eax);  // 004D3AD5 push eax
    CallAt(c, R32(0x922880u), 0x004D3ADC);  // 004D3AD6 call [0x00922880]
    c.esi = R32(0x921D6Cu);  // 004D3ADC mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x880u);  // 004D3AE2 mov eax, [esi+0x880]
    c.esi = c.esi + 0x878u;  // 004D3AE8 add esi, 0x878
    c.esp = c.esp + 0x4u;  // 004D3AEE add esp, 0x04
    if (c.eax <= 0x2u) {  // 004D3AF4 jnbe 0x004D3B01
        Push(c, 0x6u);  // 004D3AF6 push 0x06
        Push(c, 0x3u);  // 004D3AF8 push 0x03
        c.ecx = c.esi;  // 004D3AFA mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D3B01);  // 004D3AFC call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D3B01 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 004D3B03 add eax, 0x08
    c.eax = R32(c.eax);  // 004D3B06 mov eax, [eax]
    Push(c, c.eax);  // 004D3B08 push eax
    CallAt(c, R32(0x922880u), 0x004D3B0F);  // 004D3B09 call [0x00922880]
    c.esi = R32(0x921D6Cu);  // 004D3B0F mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x880u);  // 004D3B15 mov eax, [esi+0x880]
    c.esi = c.esi + 0x878u;  // 004D3B1B add esi, 0x878
    c.esp = c.esp + 0x4u;  // 004D3B21 add esp, 0x04
    if (c.eax <= 0x3u) {  // 004D3B27 jnbe 0x004D3B34
        Push(c, 0x7u);  // 004D3B29 push 0x07
        Push(c, 0x4u);  // 004D3B2B push 0x04
        c.ecx = c.esi;  // 004D3B2D mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D3B34);  // 004D3B2F call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D3B34 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 004D3B36 add eax, 0x0C
    c.eax = R32(c.eax);  // 004D3B39 mov eax, [eax]
    Push(c, c.eax);  // 004D3B3B push eax
    CallAt(c, R32(0x922880u), 0x004D3B42);  // 004D3B3C call [0x00922880]
    c.eax = R32(0x921D6Cu);  // 004D3B42 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x4u;  // 004D3B47 add esp, 0x04
    if (c.eax != 0) {  // 004D3B4C jz 0x004D3B53
        c.eax = c.eax + 0x4u;  // 004D3B4E add eax, 0x04
        goto loc_004D3B55;  // 004D3B51 jmp 0x004D3B55
    }
    c.eax = 0u;  // 004D3B53 xor eax, eax
loc_004D3B55:
    c.eax = R32(c.eax);  // 004D3B55 mov eax, [eax]
    Push(c, 0x555F606Bu);  // 004D3B57 push 0x555F606B
    Push(c, c.eax);  // 004D3B5C push eax
    CallAt(c, R32(0x9221A4u), 0x004D3B63);  // 004D3B5D call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004D3B63 add esp, 0x08
loc_004D3B66:
    c.eax = R32(0x921D6Cu);  // 004D3B66 mov eax, [0x00921D6C]
    c.esp = c.esp - 0xCu;  // 004D3B6B sub esp, 0x0C
    c.ecx = c.esp;  // 004D3B6E mov ecx, esp
    c.eax = c.eax + 0x878u;  // 004D3B70 add eax, 0x878
    c.esi = 0u;  // 004D3B75 xor esi, esi
    W32(c.esp + 0x24u, c.esp);  // 004D3B77 mov [esp+0x24], esp
    Push(c, c.eax);  // 004D3B7B push eax
    W32(c.ecx, c.esi);  // 004D3B7C mov [ecx], esi
    W32(c.ecx + 0x4u, c.esi);  // 004D3B7E mov [ecx+0x04], esi
    W32(c.ecx + 0x8u, c.esi);  // 004D3B81 mov [ecx+0x08], esi
    CallAt(c, 0x0045C270, 0x004D3B89);  // 004D3B84 call 0x0045C270
    c.eax = c.esp + 0x28u;  // 004D3B89 lea eax, [esp+0x28]
    Push(c, c.eax);  // 004D3B8D push eax
    CallAt(c, 0x004C6750, 0x004D3B93);  // 004D3B8E call 0x004C6750
    c.eax = R32(c.eax);  // 004D3B93 mov eax, [eax]
    c.ecx = 0u;  // 004D3B95 xor ecx, ecx
    c.esp = c.esp + 0x10u;  // 004D3B97 add esp, 0x10
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.esi)) ? 1u : 0u);  // 004D3B9C setnle cl
    c.eax = c.ecx;  // 004D3B9F mov eax, ecx
    if (c.eax == c.esi) goto loc_004D3D00;  // 004D3BA3 jz 0x004D3D00
    c.eax = R32(0x921D6Cu);  // 004D3BA9 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x880u);  // 004D3BAE mov ecx, [eax+0x880]
    c.edx = 0u;  // 004D3BB4 xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.esi)) ? 1u : 0u);  // 004D3BB8 setnle dl
    c.ecx = c.edx;  // 004D3BBB mov ecx, edx
    if (c.ecx == c.esi) goto loc_004D3CEE;  // 004D3BBF jz 0x004D3CEE
    c.edi = 0u;  // 004D3BC5 xor edi, edi
    c.esi = 0x1u;  // 004D3BC7 mov esi, 0x01
    c.esp = c.esp;  // 004D3BCC lea esp, [esp]
loc_004D3BD0:
    c.ebp = c.eax + 0x878u;  // 004D3BD0 lea ebp, [eax+0x878]
    c.eax = R32(c.ebp + 0x8u);  // 004D3BD6 mov eax, [ebp+0x08]
    c.ebx = c.esi - 0x1u;  // 004D3BD9 lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 004D3BDE jb 0x004D3BEC
        c.eax = c.esi + 0x3u;  // 004D3BE0 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D3BE3 push eax
        Push(c, c.esi);  // 004D3BE4 push esi
        c.ecx = c.ebp;  // 004D3BE5 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004D3BEC);  // 004D3BE7 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004D3BEC mov eax, [ebp]
    c.ecx = R32(c.eax + c.edi * 1);  // 004D3BEF mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 004D3BF2 add eax, edi
    Push(c, c.ecx);  // 004D3BF4 push ecx
    CallAt(c, R32(0x922214u), 0x004D3BFB);  // 004D3BF5 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004D3BFB add esp, 0x04
    if (c.eax == 0) goto loc_004D3CD4;  // 004D3C00 jz 0x004D3CD4
    c.ebp = R32(0x921D6Cu);  // 004D3C06 mov ebp, [0x00921D6C]
    c.eax = R32(c.ebp + 0x880u);  // 004D3C0C mov eax, [ebp+0x880]
    c.ebp = c.ebp + 0x878u;  // 004D3C12 add ebp, 0x878
    if (c.ebx >= c.eax) {  // 004D3C1A jb 0x004D3C28
        c.edx = c.esi + 0x3u;  // 004D3C1C lea edx, [esi+0x03]
        Push(c, c.edx);  // 004D3C1F push edx
        Push(c, c.esi);  // 004D3C20 push esi
        c.ecx = c.ebp;  // 004D3C21 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004D3C28);  // 004D3C23 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004D3C28 mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 004D3C2B add eax, edi
    c.eax = R32(c.eax);  // 004D3C2D mov eax, [eax]
    Push(c, c.eax);  // 004D3C2F push eax
    CallAt(c, R32(0x922210u), 0x004D3C36);  // 004D3C30 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004D3C36 add esp, 0x04
    if (c.eax == 0) goto loc_004D3CD4;  // 004D3C3B jz 0x004D3CD4
    c.ebp = R32(0x921D6Cu);  // 004D3C41 mov ebp, [0x00921D6C]
    c.eax = R32(c.ebp + 0x880u);  // 004D3C47 mov eax, [ebp+0x880]
    c.ebp = c.ebp + 0x878u;  // 004D3C4D add ebp, 0x878
    if (c.ebx >= c.eax) {  // 004D3C55 jb 0x004D3C63
        c.eax = c.esi + 0x3u;  // 004D3C57 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D3C5A push eax
        Push(c, c.esi);  // 004D3C5B push esi
        c.ecx = c.ebp;  // 004D3C5C mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004D3C63);  // 004D3C5E call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004D3C63 mov eax, [ebp]
    c.edx = R32(c.eax + c.edi * 1);  // 004D3C66 mov edx, [eax+edi*1]
    Push(c, c.ecx);  // 004D3C69 push ecx
    c.eax = c.eax + c.edi;  // 004D3C6A add eax, edi
    c.ecx = c.esp;  // 004D3C6C mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004D3C6E mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 004D3C72 mov [ecx], edx
    CallAt(c, 0x00192770, 0x004D3C79);  // 004D3C74 call 0x00192770
    c.eax = R32(c.eax);  // 004D3C79 mov eax, [eax]
    c.ebp = R32(0x921D6Cu);  // 004D3C7B mov ebp, [0x00921D6C]
    c.ebp = c.ebp + 0x878u;  // 004D3C81 add ebp, 0x878
    W32(c.esp + 0x18u, c.eax);  // 004D3C87 mov [esp+0x18], eax
    c.eax = R32(c.ebp + 0x8u);  // 004D3C8B mov eax, [ebp+0x08]
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 004D3C8E movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F08Cu));  // 004D3C94 mulss xmm0, [0x0083F08C]
    c.esp = c.esp + 0x4u;  // 004D3C9C add esp, 0x04
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004D3CA1 movss [esp+0x10], xmm0
    if (ua >= ub) {  // 004D3CA7 jb 0x004D3CB5
        c.ecx = c.esi + 0x3u;  // 004D3CA9 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 004D3CAC push ecx
        Push(c, c.esi);  // 004D3CAD push esi
        c.ecx = c.ebp;  // 004D3CAE mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004D3CB5);  // 004D3CB0 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004D3CB5 mov eax, [ebp]
    c.edx = R32(c.eax + c.edi * 1);  // 004D3CB8 mov edx, [eax+edi*1]
    Push(c, c.ecx);  // 004D3CBB push ecx
    c.eax = c.eax + c.edi;  // 004D3CBC add eax, edi
    c.ecx = c.esp;  // 004D3CBE mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004D3CC0 mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 004D3CC4 mov [ecx], edx
    CallAt(c, 0x00192770, 0x004D3CCB);  // 004D3CC6 call 0x00192770
    c.ecx = R32(c.esp + 0x14u);  // 004D3CCB mov ecx, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 004D3CCF add esp, 0x04
    W32(c.eax, c.ecx);  // 004D3CD2 mov [eax], ecx
loc_004D3CD4:
    c.eax = R32(0x921D6Cu);  // 004D3CD4 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x880u);  // 004D3CD9 mov ecx, [eax+0x880]
    c.esi = c.esi + 1u;  // 004D3CDF inc esi
    c.edx = c.esi - 0x1u;  // 004D3CE0 lea edx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 004D3CE3 add edi, 0x04
    if (int32_t(c.edx) < int32_t(c.ecx)) goto loc_004D3BD0;  // 004D3CE8 jl 0x004D3BD0
loc_004D3CEE:
    Push(c, 0x40400000u);  // 004D3CEE push 0x40400000
    CallAt(c, 0x0011E4F0, 0x004D3CF8);  // 004D3CF3 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004D3CF8 add esp, 0x04
    goto loc_004D3B66;  // 004D3CFB jmp 0x004D3B66
loc_004D3D00:
    c.ecx = R32(c.esp + 0x20u);  // 004D3D00 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 004D3D04 pop edi
    c.esi = Pop(c);  // 004D3D05 pop esi
    c.ebp = Pop(c);  // 004D3D06 pop ebp
    W32(c.fs_base, c.ecx);  // 004D3D07 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004D3D0E pop ebx
    c.esp = c.esp + 0x1Cu;  // 004D3D0F add esp, 0x1C
    return Ret(c);  // 004D3D12 ret
}

// BroLvl_tunisia_Event7Panzers_WaitTillLoop_4D3D20 (004D3D20): a piece of BroLvl_tunisia_Event7Panzers (+0x1100); the texts event7_panzer7, event7_panzer7_node, event7_panzer8, event7_panzer8_node, targetname; calls Scr_WaitTill, ScriptString_FromText, BroLvl_tunisia_SpawnPanzerIV, DynArray_Resize, ScriptString_Release, ScrField_script_accuracy, ScrField_Default_9A652FCD, PtrVector_Assign_PROLOGUE_45C270, BroLvl_tunisia_SpawnArray, Scr_Wait; the script interface's 0x9221D0, 0x922928, 0x92216C, 0x922214, 0x922210, 0x922880, 0x9221A4; a loop; an SEH frame
void BroLvl_tunisia_Event7Panzers_WaitTillLoop_4D3D20(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004D3D20 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004D3D26 push 0xFFFFFFFF
    Push(c, 0x345266u);  // 004D3D28 push 0x345266
    Push(c, c.eax);  // 004D3D2D push eax
    c.eax = R32(0x921D6Cu);  // 004D3D2E mov eax, [0x00921D6C]
    W32(c.fs_base, c.esp);  // 004D3D33 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004D3D3A sub esp, 0x10
    ua = c.eax;
    Push(c, c.ebx);  // 004D3D3F push ebx
    Push(c, c.ebp);  // 004D3D40 push ebp
    Push(c, c.esi);  // 004D3D41 push esi
    Push(c, c.edi);  // 004D3D42 push edi
    if (ua != 0) {  // 004D3D43 jz 0x004D3D4A
        c.ecx = c.eax + 0x4u;  // 004D3D45 lea ecx, [eax+0x04]
        goto loc_004D3D4C;  // 004D3D48 jmp 0x004D3D4C
    }
    c.ecx = 0u;  // 004D3D4A xor ecx, ecx
loc_004D3D4C:
    c.eax = 0x674450F8u;  // 004D3D4C mov eax, 0x674450F8
    Push(c, c.eax);  // 004D3D51 push eax
    Push(c, c.ecx);  // 004D3D52 push ecx
    c.ecx = R32(c.ecx);  // 004D3D53 mov ecx, [ecx]
    c.eax = c.esp;  // 004D3D55 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004D3D57 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 004D3D5B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004D3D62);  // 004D3D5D call 0x0011E570
    c.esp = c.esp + 0x4u;  // 004D3D62 add esp, 0x04
    W32(c.esp + 0x18u, c.esp);  // 004D3D65 mov [esp+0x18], esp
    c.eax = c.esp;  // 004D3D69 mov eax, esp
    Push(c, c.ecx);  // 004D3D6B push ecx
    c.ecx = c.esp;  // 004D3D6C mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004D3D6E mov [esp+0x1C], esp
    Push(c, 0x7FF008u);  // 004D3D72 push 0x7FF008
    W32(c.eax, 0x0u);  // 004D3D77 mov dword ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x004D3D82);  // 004D3D7D call 0x0011EB50
    Push(c, c.ecx);  // 004D3D82 push ecx
    c.ecx = c.esp;  // 004D3D83 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004D3D85 mov [esp+0x1C], esp
    Push(c, 0x7FEFF4u);  // 004D3D89 push 0x7FEFF4
    W32(c.esp + 0x38u, 0x0u);  // 004D3D8E mov dword ptr [esp+0x38], 0x00
    CallAt(c, 0x0011EB50, 0x004D3D9B);  // 004D3D96 call 0x0011EB50
    c.edx = c.esp + 0x24u;  // 004D3D9B lea edx, [esp+0x24]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 004D3D9F or ebx, 0xFFFFFFFF
    Push(c, c.edx);  // 004D3DA2 push edx
    W32(c.esp + 0x38u, c.ebx);  // 004D3DA3 mov [esp+0x38], ebx
    CallAt(c, 0x004C4730, 0x004D3DAC);  // 004D3DA7 call 0x004C4730
    c.esi = R32(0x921D6Cu);  // 004D3DAC mov esi, [0x00921D6C]
    c.esi = c.esi + 0x8DCu;  // 004D3DB2 add esi, 0x8DC
    c.edi = c.eax;  // 004D3DB8 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 004D3DBA mov eax, [esi+0x08]
    c.esp = c.esp + 0x10u;  // 004D3DBD add esp, 0x10
    if (int32_t(c.eax) == 0) {  // 004D3DC2 jnbe 0x004D3DCF
        Push(c, 0x4u);  // 004D3DC4 push 0x04
        Push(c, 0x1u);  // 004D3DC6 push 0x01
        c.ecx = c.esi;  // 004D3DC8 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D3DCF);  // 004D3DCA call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D3DCF mov eax, [edi]
    c.esi = R32(c.esi);  // 004D3DD1 mov esi, [esi]
    Push(c, c.ecx);  // 004D3DD3 push ecx
    W32(c.esi, c.eax);  // 004D3DD4 mov [esi], eax
    W32(c.esp + 0x1Cu, c.esp);  // 004D3DD6 mov [esp+0x1C], esp
    c.eax = c.esp;  // 004D3DDA mov eax, esp
    Push(c, c.ecx);  // 004D3DDC push ecx
    c.ecx = c.esp;  // 004D3DDD mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004D3DDF mov [esp+0x20], esp
    Push(c, 0x7FEFE4u);  // 004D3DE3 push 0x7FEFE4
    W32(c.eax, 0x0u);  // 004D3DE8 mov dword ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x004D3DF3);  // 004D3DEE call 0x0011EB50
    Push(c, c.ecx);  // 004D3DF3 push ecx
    c.ecx = c.esp;  // 004D3DF4 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004D3DF6 mov [esp+0x20], esp
    c.ebp = 0x1u;  // 004D3DFA mov ebp, 0x01
    Push(c, 0x7FEFD0u);  // 004D3DFF push 0x7FEFD0
    W32(c.esp + 0x38u, c.ebp);  // 004D3E04 mov [esp+0x38], ebp
    CallAt(c, 0x0011EB50, 0x004D3E0D);  // 004D3E08 call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 004D3E0D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004D3E11 push ecx
    W32(c.esp + 0x38u, c.ebx);  // 004D3E12 mov [esp+0x38], ebx
    CallAt(c, 0x004C4730, 0x004D3E1B);  // 004D3E16 call 0x004C4730
    c.esi = R32(0x921D6Cu);  // 004D3E1B mov esi, [0x00921D6C]
    c.esi = c.esi + 0x8DCu;  // 004D3E21 add esi, 0x8DC
    c.edi = c.eax;  // 004D3E27 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 004D3E29 mov eax, [esi+0x08]
    c.esp = c.esp + 0x10u;  // 004D3E2C add esp, 0x10
    if (c.eax <= c.ebp) {  // 004D3E31 jnbe 0x004D3E3E
        Push(c, 0x5u);  // 004D3E33 push 0x05
        Push(c, 0x2u);  // 004D3E35 push 0x02
        c.ecx = c.esi;  // 004D3E37 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D3E3E);  // 004D3E39 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D3E3E mov esi, [esi]
    c.edx = R32(c.edi);  // 004D3E40 mov edx, [edi]
    c.esi = c.esi + 0x4u;  // 004D3E42 add esi, 0x04
    Push(c, 0x82DDA8u);  // 004D3E45 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004D3E4A lea ecx, [esp+0x18]
    W32(c.esi, c.edx);  // 004D3E4E mov [esi], edx
    CallAt(c, 0x0011EB50, 0x004D3E55);  // 004D3E50 call 0x0011EB50
    Push(c, 0x7FEFF4u);  // 004D3E55 push 0x7FEFF4
    c.ecx = c.esp + 0x14u;  // 004D3E5A lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, 0x2u);  // 004D3E5E mov dword ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011EB50, 0x004D3E6B);  // 004D3E66 call 0x0011EB50
    Push(c, 0x0u);  // 004D3E6B push 0x00
    Push(c, 0x0u);  // 004D3E6D push 0x00
    c.eax = c.esp + 0x1Cu;  // 004D3E6F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004D3E73 push eax
    c.ecx = c.esp + 0x1Cu;  // 004D3E74 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004D3E78 push ecx
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 004D3E79 mov byte ptr [esp+0x38], 0x03
    CallAt(c, R32(0x9221D0u), 0x004D3E84);  // 004D3E7E call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004D3E84 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004D3E87 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 004D3E8B mov edi, eax
    W8(c.esp + 0x28u, uint8_t(0x2u));  // 004D3E8D mov byte ptr [esp+0x28], 0x02
    CallAt(c, 0x0011D640, 0x004D3E97);  // 004D3E92 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004D3E97 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.ebx);  // 004D3E9B mov [esp+0x28], ebx
    CallAt(c, 0x0011D640, 0x004D3EA4);  // 004D3E9F call 0x0011D640
    c.esi = R32(0x921D6Cu);  // 004D3EA4 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x8E4u);  // 004D3EAA mov eax, [esi+0x8E4]
    c.esi = c.esi + 0x8DCu;  // 004D3EB0 add esi, 0x8DC
    if (int32_t(c.eax) == 0) {  // 004D3EB8 jnbe 0x004D3EC4
        Push(c, 0x4u);  // 004D3EBA push 0x04
        Push(c, c.ebp);  // 004D3EBC push ebp
        c.ecx = c.esi;  // 004D3EBD mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D3EC4);  // 004D3EBF call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D3EC4 mov esi, [esi]
    c.esi = R32(c.esi);  // 004D3EC6 mov esi, [esi]
    Push(c, 0x10u);  // 004D3EC8 push 0x10
    CallAt(c, R32(0x922928u), 0x004D3ED0);  // 004D3ECA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D3ED0 add esp, 0x04
    ua = c.eax;
    c.ebp = 0x4C6200u;  // 004D3ED5 mov ebp, 0x4C6200
    if (ua != 0) {  // 004D3EDA jz 0x004D3EED
        W32(c.eax, 0x7F8F1Cu);  // 004D3EDC mov dword ptr [eax], 0x7F8F1C
        W32(c.eax + 0x4u, c.ebp);  // 004D3EE2 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 004D3EE5 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 004D3EE8 mov [eax+0x0C], edi
        goto loc_004D3EEF;  // 004D3EEB jmp 0x004D3EEF
    }
    c.eax = 0u;  // 004D3EED xor eax, eax
loc_004D3EEF:
    Push(c, 0x0u);  // 004D3EEF push 0x00
    Push(c, c.eax);  // 004D3EF1 push eax
    Push(c, c.esi);  // 004D3EF2 push esi
    Push(c, 0x0u);  // 004D3EF3 push 0x00
    Push(c, 0x0u);  // 004D3EF5 push 0x00
    Push(c, 0x0u);  // 004D3EF7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D3EFF);  // 004D3EF9 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004D3EFF add esp, 0x18
    Push(c, 0x82DDA8u);  // 004D3F02 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004D3F07 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004D3F10);  // 004D3F0B call 0x0011EB50
    Push(c, 0x7FEFD0u);  // 004D3F10 push 0x7FEFD0
    c.ecx = c.esp + 0x18u;  // 004D3F15 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, 0x4u);  // 004D3F19 mov dword ptr [esp+0x2C], 0x04
    CallAt(c, 0x0011EB50, 0x004D3F26);  // 004D3F21 call 0x0011EB50
    Push(c, 0x0u);  // 004D3F26 push 0x00
    Push(c, 0x0u);  // 004D3F28 push 0x00
    c.edx = c.esp + 0x18u;  // 004D3F2A lea edx, [esp+0x18]
    Push(c, c.edx);  // 004D3F2E push edx
    c.eax = c.esp + 0x20u;  // 004D3F2F lea eax, [esp+0x20]
    Push(c, c.eax);  // 004D3F33 push eax
    W8(c.esp + 0x38u, uint8_t(0x5u));  // 004D3F34 mov byte ptr [esp+0x38], 0x05
    CallAt(c, R32(0x9221D0u), 0x004D3F3F);  // 004D3F39 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004D3F3F add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 004D3F42 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 004D3F46 mov edi, eax
    W8(c.esp + 0x28u, uint8_t(0x4u));  // 004D3F48 mov byte ptr [esp+0x28], 0x04
    CallAt(c, 0x0011D640, 0x004D3F52);  // 004D3F4D call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004D3F52 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.ebx);  // 004D3F56 mov [esp+0x28], ebx
    CallAt(c, 0x0011D640, 0x004D3F5F);  // 004D3F5A call 0x0011D640
    c.esi = R32(0x921D6Cu);  // 004D3F5F mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x8E4u);  // 004D3F65 mov eax, [esi+0x8E4]
    c.esi = c.esi + 0x8DCu;  // 004D3F6B add esi, 0x8DC
    c.ebx = 0x1u;  // 004D3F71 mov ebx, 0x01
    if (c.eax <= c.ebx) {  // 004D3F78 jnbe 0x004D3F85
        Push(c, 0x5u);  // 004D3F7A push 0x05
        Push(c, 0x2u);  // 004D3F7C push 0x02
        c.ecx = c.esi;  // 004D3F7E mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D3F85);  // 004D3F80 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D3F85 mov esi, [esi]
    c.esi = c.esi + 0x4u;  // 004D3F87 add esi, 0x04
    c.esi = R32(c.esi);  // 004D3F8A mov esi, [esi]
    Push(c, 0x10u);  // 004D3F8C push 0x10
    CallAt(c, R32(0x922928u), 0x004D3F94);  // 004D3F8E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D3F94 add esp, 0x04
    if (c.eax != 0) {  // 004D3F99 jz 0x004D3FAC
        W32(c.eax, 0x7F8F1Cu);  // 004D3F9B mov dword ptr [eax], 0x7F8F1C
        W32(c.eax + 0x4u, c.ebp);  // 004D3FA1 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 004D3FA4 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 004D3FA7 mov [eax+0x0C], edi
        goto loc_004D3FAE;  // 004D3FAA jmp 0x004D3FAE
    }
    c.eax = 0u;  // 004D3FAC xor eax, eax
loc_004D3FAE:
    Push(c, 0x0u);  // 004D3FAE push 0x00
    Push(c, c.eax);  // 004D3FB0 push eax
    Push(c, c.esi);  // 004D3FB1 push esi
    Push(c, 0x0u);  // 004D3FB2 push 0x00
    Push(c, 0x0u);  // 004D3FB4 push 0x00
    Push(c, 0x0u);  // 004D3FB6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D3FBE);  // 004D3FB8 call [0x0092216C]
    c.ecx = R32(0x921D6Cu);  // 004D3FBE mov ecx, [0x00921D6C]
    W32(c.ecx + 0x884u, c.ebx);  // 004D3FC4 mov [ecx+0x884], ebx
    c.edi = R32(0x921D6Cu);  // 004D3FCA mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x8E4u);  // 004D3FD0 mov eax, [edi+0x8E4]
    c.edx = 0u;  // 004D3FD6 xor edx, edx
    c.esp = c.esp + 0x18u;  // 004D3FD8 add esp, 0x18
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 004D3FDD setnle dl
    c.eax = c.edx;  // 004D3FE0 mov eax, edx
    if (c.eax == 0) goto loc_004D41CB;  // 004D3FE4 jz 0x004D41CB
    c.ebp = 0u;  // 004D3FEA xor ebp, ebp
    c.esi = 0x1u;  // 004D3FEC mov esi, 0x01
loc_004D3FF1:
    c.eax = R32(c.edi + 0x8E4u);  // 004D3FF1 mov eax, [edi+0x8E4]
    c.edi = c.edi + 0x8DCu;  // 004D3FF7 add edi, 0x8DC
    c.ebx = c.esi - 0x1u;  // 004D3FFD lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 004D4002 jb 0x004D4010
        c.eax = c.esi + 0x3u;  // 004D4004 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D4007 push eax
        Push(c, c.esi);  // 004D4008 push esi
        c.ecx = c.edi;  // 004D4009 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D4010);  // 004D400B call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D4010 mov eax, [edi]
    c.ecx = R32(c.eax + c.ebp * 1);  // 004D4012 mov ecx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 004D4015 add eax, ebp
    Push(c, c.ecx);  // 004D4017 push ecx
    CallAt(c, R32(0x922214u), 0x004D401E);  // 004D4018 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004D401E add esp, 0x04
    if (c.eax == 0) goto loc_004D41A7;  // 004D4023 jz 0x004D41A7
    c.edi = R32(0x921D6Cu);  // 004D4029 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x8E4u);  // 004D402F mov eax, [edi+0x8E4]
    c.edi = c.edi + 0x8DCu;  // 004D4035 add edi, 0x8DC
    if (c.ebx >= c.eax) {  // 004D403D jb 0x004D404B
        c.edx = c.esi + 0x3u;  // 004D403F lea edx, [esi+0x03]
        Push(c, c.edx);  // 004D4042 push edx
        Push(c, c.esi);  // 004D4043 push esi
        c.ecx = c.edi;  // 004D4044 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D404B);  // 004D4046 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D404B mov eax, [edi]
    c.eax = c.eax + c.ebp;  // 004D404D add eax, ebp
    c.eax = R32(c.eax);  // 004D404F mov eax, [eax]
    Push(c, c.eax);  // 004D4051 push eax
    CallAt(c, R32(0x922210u), 0x004D4058);  // 004D4052 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004D4058 add esp, 0x04
    if (c.eax == 0) goto loc_004D41A7;  // 004D405D jz 0x004D41A7
    c.edi = R32(0x921D6Cu);  // 004D4063 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x8E4u);  // 004D4069 mov eax, [edi+0x8E4]
    c.edi = c.edi + 0x8DCu;  // 004D406F add edi, 0x8DC
    if (c.ebx >= c.eax) {  // 004D4077 jb 0x004D4085
        c.eax = c.esi + 0x3u;  // 004D4079 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D407C push eax
        Push(c, c.esi);  // 004D407D push esi
        c.ecx = c.edi;  // 004D407E mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D4085);  // 004D4080 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D4085 mov eax, [edi]
    c.edi = R32(c.eax + c.ebp * 1);  // 004D4087 mov edi, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 004D408A add eax, ebp
    Push(c, 0xCu);  // 004D408C push 0x0C
    CallAt(c, R32(0x922928u), 0x004D4094);  // 004D408E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D4094 add esp, 0x04
    if (c.eax != 0) {  // 004D4099 jz 0x004D40AD
        W32(c.eax, 0x7F5BA0u);  // 004D409B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4CED00u);  // 004D40A1 mov dword ptr [eax+0x04], 0x4CED00
        W32(c.eax + 0x8u, c.edi);  // 004D40A8 mov [eax+0x08], edi
        goto loc_004D40AF;  // 004D40AB jmp 0x004D40AF
    }
    c.eax = 0u;  // 004D40AD xor eax, eax
loc_004D40AF:
    Push(c, 0x0u);  // 004D40AF push 0x00
    Push(c, c.eax);  // 004D40B1 push eax
    Push(c, c.edi);  // 004D40B2 push edi
    Push(c, 0x0u);  // 004D40B3 push 0x00
    Push(c, 0x0u);  // 004D40B5 push 0x00
    Push(c, 0x0u);  // 004D40B7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D40BF);  // 004D40B9 call [0x0092216C]
    c.edi = R32(0x921D6Cu);  // 004D40BF mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x8E4u);  // 004D40C5 mov eax, [edi+0x8E4]
    c.edi = c.edi + 0x8DCu;  // 004D40CB add edi, 0x8DC
    c.esp = c.esp + 0x18u;  // 004D40D1 add esp, 0x18
    if (c.ebx >= c.eax) {  // 004D40D6 jb 0x004D40E4
        c.ecx = c.esi + 0x3u;  // 004D40D8 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 004D40DB push ecx
        Push(c, c.esi);  // 004D40DC push esi
        c.ecx = c.edi;  // 004D40DD mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D40E4);  // 004D40DF call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D40E4 mov eax, [edi]
    c.edx = R32(c.eax + c.ebp * 1);  // 004D40E6 mov edx, [eax+ebp*1]
    Push(c, c.ecx);  // 004D40E9 push ecx
    c.eax = c.eax + c.ebp;  // 004D40EA add eax, ebp
    c.ecx = c.esp;  // 004D40EC mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004D40EE mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 004D40F2 mov [ecx], edx
    CallAt(c, 0x00192770, 0x004D40F9);  // 004D40F4 call 0x00192770
    LoadSS(c, 0, R32(0x83EB9Cu));  // 004D40F9 movss xmm0, dword ptr [0x0083EB9C]
    W32(c.eax, c.xmm[0].u[0]);  // 004D4101 movss [eax], xmm0
    c.edi = R32(0x921D6Cu);  // 004D4105 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x8E4u);  // 004D410B mov eax, [edi+0x8E4]
    c.edi = c.edi + 0x8DCu;  // 004D4111 add edi, 0x8DC
    c.esp = c.esp + 0x4u;  // 004D4117 add esp, 0x04
    if (c.ebx >= c.eax) {  // 004D411C jb 0x004D412A
        c.eax = c.esi + 0x3u;  // 004D411E lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D4121 push eax
        Push(c, c.esi);  // 004D4122 push esi
        c.ecx = c.edi;  // 004D4123 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D412A);  // 004D4125 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D412A mov eax, [edi]
    c.edx = R32(c.eax + c.ebp * 1);  // 004D412C mov edx, [eax+ebp*1]
    Push(c, c.ecx);  // 004D412F push ecx
    c.eax = c.eax + c.ebp;  // 004D4130 add eax, ebp
    c.ecx = c.esp;  // 004D4132 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004D4134 mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 004D4138 mov [ecx], edx
    CallAt(c, 0x001297F0, 0x004D413F);  // 004D413A call 0x001297F0
    W32(c.eax, 0x1u);  // 004D413F mov dword ptr [eax], 0x01
    c.edi = R32(0x921D6Cu);  // 004D4145 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x8E4u);  // 004D414B mov eax, [edi+0x8E4]
    c.edi = c.edi + 0x8DCu;  // 004D4151 add edi, 0x8DC
    c.esp = c.esp + 0x4u;  // 004D4157 add esp, 0x04
    if (c.ebx >= c.eax) {  // 004D415C jb 0x004D416A
        c.eax = c.esi + 0x3u;  // 004D415E lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D4161 push eax
        Push(c, c.esi);  // 004D4162 push esi
        c.ecx = c.edi;  // 004D4163 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D416A);  // 004D4165 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D416A mov eax, [edi]
    c.edi = R32(c.eax + c.ebp * 1);  // 004D416C mov edi, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 004D416F add eax, ebp
    Push(c, 0xCu);  // 004D4171 push 0x0C
    CallAt(c, R32(0x922928u), 0x004D4179);  // 004D4173 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D4179 add esp, 0x04
    if (c.eax != 0) {  // 004D417E jz 0x004D4192
        W32(c.eax, 0x7F5BA0u);  // 004D4180 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4CEFF0u);  // 004D4186 mov dword ptr [eax+0x04], 0x4CEFF0
        W32(c.eax + 0x8u, c.edi);  // 004D418D mov [eax+0x08], edi
        goto loc_004D4194;  // 004D4190 jmp 0x004D4194
    }
    c.eax = 0u;  // 004D4192 xor eax, eax
loc_004D4194:
    Push(c, 0x0u);  // 004D4194 push 0x00
    Push(c, c.eax);  // 004D4196 push eax
    Push(c, c.edi);  // 004D4197 push edi
    Push(c, 0x0u);  // 004D4198 push 0x00
    Push(c, 0x0u);  // 004D419A push 0x00
    Push(c, 0x0u);  // 004D419C push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D41A4);  // 004D419E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004D41A4 add esp, 0x18
loc_004D41A7:
    c.edi = R32(0x921D6Cu);  // 004D41A7 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x8E4u);  // 004D41AD mov eax, [edi+0x8E4]
    c.esi = c.esi + 1u;  // 004D41B3 inc esi
    c.edx = 0u;  // 004D41B4 xor edx, edx
    c.ebp = c.ebp + 0x4u;  // 004D41B6 add ebp, 0x04
    c.ecx = c.esi - 0x1u;  // 004D41B9 lea ecx, [esi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 004D41BE setl dl
    c.eax = c.edx;  // 004D41C1 mov eax, edx
    if (c.eax != 0) goto loc_004D3FF1;  // 004D41C5 jnz 0x004D3FF1
loc_004D41CB:
    c.eax = R32(c.edi + 0x8E4u);  // 004D41CB mov eax, [edi+0x8E4]
    c.esi = c.edi + 0x8DCu;  // 004D41D1 lea esi, [edi+0x8DC]
    c.edi = 0u;  // 004D41D7 xor edi, edi
    if (c.eax <= c.edi) {  // 004D41DB jnbe 0x004D41E8
        Push(c, 0x4u);  // 004D41DD push 0x04
        Push(c, 0x1u);  // 004D41DF push 0x01
        c.ecx = c.esi;  // 004D41E1 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D41E8);  // 004D41E3 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D41E8 mov esi, [esi]
    c.esi = R32(c.esi);  // 004D41EA mov esi, [esi]
    Push(c, c.esi);  // 004D41EC push esi
    CallAt(c, R32(0x922880u), 0x004D41F3);  // 004D41ED call [0x00922880]
    c.esi = R32(0x921D6Cu);  // 004D41F3 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x8E4u);  // 004D41F9 mov eax, [esi+0x8E4]
    c.esi = c.esi + 0x8DCu;  // 004D41FF add esi, 0x8DC
    c.esp = c.esp + 0x4u;  // 004D4205 add esp, 0x04
    if (c.eax <= 0x1u) {  // 004D420B jnbe 0x004D4218
        Push(c, 0x5u);  // 004D420D push 0x05
        Push(c, 0x2u);  // 004D420F push 0x02
        c.ecx = c.esi;  // 004D4211 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D4218);  // 004D4213 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D4218 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004D421A add eax, 0x04
    c.eax = R32(c.eax);  // 004D421D mov eax, [eax]
    Push(c, c.eax);  // 004D421F push eax
    CallAt(c, R32(0x922880u), 0x004D4226);  // 004D4220 call [0x00922880]
    c.eax = R32(0x921D6Cu);  // 004D4226 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x4u;  // 004D422B add esp, 0x04
    if (c.eax != c.edi) {  // 004D4230 jz 0x004D4237
        c.eax = c.eax + 0x4u;  // 004D4232 add eax, 0x04
        goto loc_004D4239;  // 004D4235 jmp 0x004D4239
    }
    c.eax = 0u;  // 004D4237 xor eax, eax
loc_004D4239:
    c.eax = R32(c.eax);  // 004D4239 mov eax, [eax]
    Push(c, 0x55DF606Bu);  // 004D423B push 0x55DF606B
    Push(c, c.eax);  // 004D4240 push eax
    CallAt(c, R32(0x9221A4u), 0x004D4247);  // 004D4241 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004D4247 add esp, 0x08
    c.ebx = c.ebx;  // 004D424A lea ebx, [ebx]
loc_004D4250:
    c.eax = R32(0x921D6Cu);  // 004D4250 mov eax, [0x00921D6C]
    c.esp = c.esp - 0xCu;  // 004D4255 sub esp, 0x0C
    c.ecx = c.esp;  // 004D4258 mov ecx, esp
    c.eax = c.eax + 0x8DCu;  // 004D425A add eax, 0x8DC
    W32(c.esp + 0x24u, c.esp);  // 004D425F mov [esp+0x24], esp
    Push(c, c.eax);  // 004D4263 push eax
    W32(c.ecx, c.edi);  // 004D4264 mov [ecx], edi
    W32(c.ecx + 0x4u, c.edi);  // 004D4266 mov [ecx+0x04], edi
    W32(c.ecx + 0x8u, c.edi);  // 004D4269 mov [ecx+0x08], edi
    CallAt(c, 0x0045C270, 0x004D4271);  // 004D426C call 0x0045C270
    c.eax = c.esp + 0x28u;  // 004D4271 lea eax, [esp+0x28]
    Push(c, c.eax);  // 004D4275 push eax
    CallAt(c, 0x004C6750, 0x004D427B);  // 004D4276 call 0x004C6750
    c.eax = R32(c.eax);  // 004D427B mov eax, [eax]
    c.ecx = 0u;  // 004D427D xor ecx, ecx
    c.esp = c.esp + 0x10u;  // 004D427F add esp, 0x10
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 004D4284 setnle cl
    c.eax = c.ecx;  // 004D4287 mov eax, ecx
    if (c.eax == c.edi) goto loc_004D43E4;  // 004D428B jz 0x004D43E4
    c.eax = R32(0x921D6Cu);  // 004D4291 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x8E4u);  // 004D4296 mov ecx, [eax+0x8E4]
    c.edx = 0u;  // 004D429C xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 004D42A0 setnle dl
    c.ecx = c.edx;  // 004D42A3 mov ecx, edx
    if (c.ecx == c.edi) goto loc_004D43D0;  // 004D42A7 jz 0x004D43D0
    c.esi = 0x1u;  // 004D42AD mov esi, 0x01
loc_004D42B2:
    c.ebp = c.eax + 0x8DCu;  // 004D42B2 lea ebp, [eax+0x8DC]
    c.eax = R32(c.ebp + 0x8u);  // 004D42B8 mov eax, [ebp+0x08]
    c.ebx = c.esi - 0x1u;  // 004D42BB lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 004D42C0 jb 0x004D42CE
        c.eax = c.esi + 0x3u;  // 004D42C2 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D42C5 push eax
        Push(c, c.esi);  // 004D42C6 push esi
        c.ecx = c.ebp;  // 004D42C7 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004D42CE);  // 004D42C9 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004D42CE mov eax, [ebp]
    c.ecx = R32(c.eax + c.edi * 1);  // 004D42D1 mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 004D42D4 add eax, edi
    Push(c, c.ecx);  // 004D42D6 push ecx
    CallAt(c, R32(0x922214u), 0x004D42DD);  // 004D42D7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004D42DD add esp, 0x04
    if (c.eax == 0) goto loc_004D43B6;  // 004D42E2 jz 0x004D43B6
    c.ebp = R32(0x921D6Cu);  // 004D42E8 mov ebp, [0x00921D6C]
    c.eax = R32(c.ebp + 0x8E4u);  // 004D42EE mov eax, [ebp+0x8E4]
    c.ebp = c.ebp + 0x8DCu;  // 004D42F4 add ebp, 0x8DC
    if (c.ebx >= c.eax) {  // 004D42FC jb 0x004D430A
        c.edx = c.esi + 0x3u;  // 004D42FE lea edx, [esi+0x03]
        Push(c, c.edx);  // 004D4301 push edx
        Push(c, c.esi);  // 004D4302 push esi
        c.ecx = c.ebp;  // 004D4303 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004D430A);  // 004D4305 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004D430A mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 004D430D add eax, edi
    c.eax = R32(c.eax);  // 004D430F mov eax, [eax]
    Push(c, c.eax);  // 004D4311 push eax
    CallAt(c, R32(0x922210u), 0x004D4318);  // 004D4312 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004D4318 add esp, 0x04
    if (c.eax == 0) goto loc_004D43B6;  // 004D431D jz 0x004D43B6
    c.ebp = R32(0x921D6Cu);  // 004D4323 mov ebp, [0x00921D6C]
    c.eax = R32(c.ebp + 0x8E4u);  // 004D4329 mov eax, [ebp+0x8E4]
    c.ebp = c.ebp + 0x8DCu;  // 004D432F add ebp, 0x8DC
    if (c.ebx >= c.eax) {  // 004D4337 jb 0x004D4345
        c.eax = c.esi + 0x3u;  // 004D4339 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D433C push eax
        Push(c, c.esi);  // 004D433D push esi
        c.ecx = c.ebp;  // 004D433E mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004D4345);  // 004D4340 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004D4345 mov eax, [ebp]
    c.edx = R32(c.eax + c.edi * 1);  // 004D4348 mov edx, [eax+edi*1]
    Push(c, c.ecx);  // 004D434B push ecx
    c.eax = c.eax + c.edi;  // 004D434C add eax, edi
    c.ecx = c.esp;  // 004D434E mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004D4350 mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 004D4354 mov [ecx], edx
    CallAt(c, 0x00192770, 0x004D435B);  // 004D4356 call 0x00192770
    c.eax = R32(c.eax);  // 004D435B mov eax, [eax]
    c.ebp = R32(0x921D6Cu);  // 004D435D mov ebp, [0x00921D6C]
    c.ebp = c.ebp + 0x8DCu;  // 004D4363 add ebp, 0x8DC
    W32(c.esp + 0x18u, c.eax);  // 004D4369 mov [esp+0x18], eax
    c.eax = R32(c.ebp + 0x8u);  // 004D436D mov eax, [ebp+0x08]
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 004D4370 movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x7E4404u));  // 004D4376 mulss xmm0, [0x007E4404]
    c.esp = c.esp + 0x4u;  // 004D437E add esp, 0x04
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004D4383 movss [esp+0x10], xmm0
    if (ua >= ub) {  // 004D4389 jb 0x004D4397
        c.ecx = c.esi + 0x3u;  // 004D438B lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 004D438E push ecx
        Push(c, c.esi);  // 004D438F push esi
        c.ecx = c.ebp;  // 004D4390 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004D4397);  // 004D4392 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004D4397 mov eax, [ebp]
    c.edx = R32(c.eax + c.edi * 1);  // 004D439A mov edx, [eax+edi*1]
    Push(c, c.ecx);  // 004D439D push ecx
    c.eax = c.eax + c.edi;  // 004D439E add eax, edi
    c.ecx = c.esp;  // 004D43A0 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004D43A2 mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 004D43A6 mov [ecx], edx
    CallAt(c, 0x00192770, 0x004D43AD);  // 004D43A8 call 0x00192770
    c.ecx = R32(c.esp + 0x14u);  // 004D43AD mov ecx, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 004D43B1 add esp, 0x04
    W32(c.eax, c.ecx);  // 004D43B4 mov [eax], ecx
loc_004D43B6:
    c.eax = R32(0x921D6Cu);  // 004D43B6 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x8E4u);  // 004D43BB mov ecx, [eax+0x8E4]
    c.esi = c.esi + 1u;  // 004D43C1 inc esi
    c.edx = c.esi - 0x1u;  // 004D43C2 lea edx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 004D43C5 add edi, 0x04
    if (int32_t(c.edx) < int32_t(c.ecx)) goto loc_004D42B2;  // 004D43CA jl 0x004D42B2
loc_004D43D0:
    Push(c, 0x40400000u);  // 004D43D0 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x004D43DA);  // 004D43D5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004D43DA add esp, 0x04
    c.edi = 0u;  // 004D43DD xor edi, edi
    goto loc_004D4250;  // 004D43DF jmp 0x004D4250
loc_004D43E4:
    c.ecx = R32(c.esp + 0x20u);  // 004D43E4 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 004D43E8 pop edi
    c.esi = Pop(c);  // 004D43E9 pop esi
    c.ebp = Pop(c);  // 004D43EA pop ebp
    W32(c.fs_base, c.ecx);  // 004D43EB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004D43F2 pop ebx
    c.esp = c.esp + 0x1Cu;  // 004D43F3 add esp, 0x1C
    return Ret(c);  // 004D43F6 ret
}

// BroLvl_tunisia__event6_EnemyReinforcements_WaitFrames_4D4850 (004D4850): the texts tunisia2::event6_EnemyReinforcements, targetname, event6_tank2_start, event6_tank3_start, panzeriv, event6_tank2, v_panzeriv_desert, event6_tank3, event6_reinforcements, tunisia_utility::CommendPlayer, tunisia2::event6_NotifyAboutReinforcements, stopthink; calls Scr_HashName, ScriptString_FromText, ScriptString_Release, ScrObj_GetVec3_AF0, ScriptString_Copy, BroLvl_tunisia_InitEntKeyFD2768EA, ScrField_script_accuracy, ScrField_h35ee66af, Scr_AddThreadImport, Scr_WaitFrames, Scr_StartThread_ent_ent_PROLOGUE, DynArray_Resize, BroLvl_tunisia_Wait_GetEntArray, BroLvl_tunisia_Event6ReinforcementWait; the script interface's 0x9221C0, 0x9221D0, 0x9222FC, 0x922C1C, 0x92287C, 0x9221BC, 0x922B94, 0x922880, 0x9221A4, 0x922540; an SEH frame
void BroLvl_tunisia__event6_EnemyReinforcements_WaitFrames_4D4850(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004D4850 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004D4856 push 0xFFFFFFFF
    Push(c, 0x3452EAu);  // 004D4858 push 0x3452EA
    Push(c, c.eax);  // 004D485D push eax
    W32(c.fs_base, c.esp);  // 004D485E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 004D4865 sub esp, 0x34
    Push(c, c.ebx);  // 004D4868 push ebx
    Push(c, c.ebp);  // 004D4869 push ebp
    Push(c, c.esi);  // 004D486A push esi
    Push(c, c.edi);  // 004D486B push edi
    c.eax = c.esp + 0x24u;  // 004D486C lea eax, [esp+0x24]
    Push(c, 0x7FF090u);  // 004D4870 push 0x7FF090
    Push(c, c.eax);  // 004D4875 push eax
    CallAt(c, 0x0011D890, 0x004D487B);  // 004D4876 call 0x0011D890
    c.eax = R32(c.eax);  // 004D487B mov eax, [eax]
    c.ecx = R32(c.esp + 0x5Cu);  // 004D487D mov ecx, [esp+0x5C]
    Push(c, c.eax);  // 004D4881 push eax
    Push(c, 0xE2A210CFu);  // 004D4882 push 0xE2A210CF
    Push(c, c.ecx);  // 004D4887 push ecx
    CallAt(c, R32(0x9221C0u), 0x004D488E);  // 004D4888 call [0x009221C0]
    c.edx = R32(0x921D6Cu);  // 004D488E mov edx, [0x00921D6C]
    c.eax = R32(c.edx + 0x8C0u);  // 004D4894 mov eax, [edx+0x8C0]
    c.esp = c.esp + 0x14u;  // 004D489A add esp, 0x14
    if (c.eax == 0) goto loc_004D5118;  // 004D489F jz 0x004D5118
    Push(c, 0x82DDA8u);  // 004D48A5 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 004D48AA lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004D48B3);  // 004D48AE call 0x0011EB50
    Push(c, 0x7FF07Cu);  // 004D48B3 push 0x7FF07C
    c.ecx = c.esp + 0x1Cu;  // 004D48B8 lea ecx, [esp+0x1C]
    W32(c.esp + 0x50u, 0x0u);  // 004D48BC mov dword ptr [esp+0x50], 0x00
    CallAt(c, 0x0011EB50, 0x004D48C9);  // 004D48C4 call 0x0011EB50
    Push(c, 0x0u);  // 004D48C9 push 0x00
    Push(c, 0x0u);  // 004D48CB push 0x00
    c.eax = c.esp + 0x24u;  // 004D48CD lea eax, [esp+0x24]
    Push(c, c.eax);  // 004D48D1 push eax
    c.ecx = c.esp + 0x24u;  // 004D48D2 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004D48D6 push ecx
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 004D48D7 mov byte ptr [esp+0x5C], 0x01
    CallAt(c, R32(0x9221D0u), 0x004D48E2);  // 004D48DC call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004D48E2 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 004D48E5 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 004D48E9 mov [esp+0x10], eax
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 004D48ED mov byte ptr [esp+0x4C], 0x00
    CallAt(c, 0x0011D640, 0x004D48F7);  // 004D48F2 call 0x0011D640
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 004D48F7 or ebp, 0xFFFFFFFF
    c.ecx = c.esp + 0x1Cu;  // 004D48FA lea ecx, [esp+0x1C]
    W32(c.esp + 0x4Cu, c.ebp);  // 004D48FE mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x004D4907);  // 004D4902 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004D4907 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004D490C lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004D4915);  // 004D4910 call 0x0011EB50
    Push(c, 0x7FF068u);  // 004D4915 push 0x7FF068
    c.ecx = c.esp + 0x20u;  // 004D491A lea ecx, [esp+0x20]
    W32(c.esp + 0x50u, 0x2u);  // 004D491E mov dword ptr [esp+0x50], 0x02
    CallAt(c, 0x0011EB50, 0x004D492B);  // 004D4926 call 0x0011EB50
    Push(c, 0x0u);  // 004D492B push 0x00
    Push(c, 0x0u);  // 004D492D push 0x00
    c.edx = c.esp + 0x20u;  // 004D492F lea edx, [esp+0x20]
    Push(c, c.edx);  // 004D4933 push edx
    c.eax = c.esp + 0x28u;  // 004D4934 lea eax, [esp+0x28]
    Push(c, c.eax);  // 004D4938 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x3u));  // 004D4939 mov byte ptr [esp+0x5C], 0x03
    CallAt(c, R32(0x9221D0u), 0x004D4944);  // 004D493E call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004D4944 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 004D4947 lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, c.eax);  // 004D494B mov [esp+0x14], eax
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 004D494F mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011D640, 0x004D4959);  // 004D4954 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004D4959 lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, c.ebp);  // 004D495D mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x004D4966);  // 004D4961 call 0x0011D640
    if (R32(c.esp + 0x10u) == c.ebp) goto loc_004D5118;  // 004D496A jz 0x004D5118
    if (R32(c.esp + 0x14u) == c.ebp) goto loc_004D5118;  // 004D4974 jz 0x004D5118
    Push(c, 0x7F755Cu);  // 004D497A push 0x7F755C
    c.ecx = c.esp + 0x24u;  // 004D497F lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004D4988);  // 004D4983 call 0x0011EB50
    Push(c, 0x7FF058u);  // 004D4988 push 0x7FF058
    c.ecx = c.esp + 0x1Cu;  // 004D498D lea ecx, [esp+0x1C]
    W32(c.esp + 0x50u, 0x4u);  // 004D4991 mov dword ptr [esp+0x50], 0x04
    CallAt(c, 0x0011EB50, 0x004D499E);  // 004D4999 call 0x0011EB50
    Push(c, 0x7FE6F8u);  // 004D499E push 0x7FE6F8
    c.ecx = c.esp + 0x20u;  // 004D49A3 lea ecx, [esp+0x20]
    W8(c.esp + 0x50u, uint8_t(0x5u));  // 004D49A7 mov byte ptr [esp+0x50], 0x05
    CallAt(c, 0x0011EB50, 0x004D49B1);  // 004D49AC call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 004D49B1 xorps xmm0, xmm0
    c.ecx = c.esp + 0x38u;  // 004D49B4 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 004D49B8 push ecx
    c.ecx = c.esp + 0x14u;  // 004D49B9 lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t(0x6u));  // 004D49BD mov byte ptr [esp+0x50], 0x06
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004D49C2 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004D49C8 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004D49CE movss [esp+0x38], xmm0
    CallAt(c, 0x00119C50, 0x004D49D9);  // 004D49D4 call 0x00119C50
    Push(c, 0x0u);  // 004D49D9 push 0x00
    c.edx = c.esp + 0x30u;  // 004D49DB lea edx, [esp+0x30]
    Push(c, c.edx);  // 004D49DF push edx
    Push(c, c.eax);  // 004D49E0 push eax
    c.eax = c.esp + 0x2Cu;  // 004D49E1 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 004D49E5 push eax
    c.ecx = c.esp + 0x28u;  // 004D49E6 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004D49EA push ecx
    c.edx = c.esp + 0x30u;  // 004D49EB lea edx, [esp+0x30]
    Push(c, c.edx);  // 004D49EF push edx
    CallAt(c, R32(0x9222FCu), 0x004D49F6);  // 004D49F0 call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 004D49F6 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 004D49F9 lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 004D49FD mov esi, eax
    W8(c.esp + 0x4Cu, uint8_t(0x5u));  // 004D49FF mov byte ptr [esp+0x4C], 0x05
    CallAt(c, 0x0011D640, 0x004D4A09);  // 004D4A04 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004D4A09 lea ecx, [esp+0x18]
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 004D4A0D mov byte ptr [esp+0x4C], 0x04
    CallAt(c, 0x0011D640, 0x004D4A17);  // 004D4A12 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 004D4A17 lea ecx, [esp+0x20]
    W32(c.esp + 0x4Cu, c.ebp);  // 004D4A1B mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x004D4A24);  // 004D4A1F call 0x0011D640
    Push(c, 0x7F755Cu);  // 004D4A24 push 0x7F755C
    c.ecx = c.esp + 0x1Cu;  // 004D4A29 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004D4A32);  // 004D4A2D call 0x0011EB50
    c.ebx = 0x7u;  // 004D4A32 mov ebx, 0x07
    Push(c, 0x7FF048u);  // 004D4A37 push 0x7FF048
    c.ecx = c.esp + 0x20u;  // 004D4A3C lea ecx, [esp+0x20]
    W32(c.esp + 0x50u, c.ebx);  // 004D4A40 mov [esp+0x50], ebx
    CallAt(c, 0x0011EB50, 0x004D4A49);  // 004D4A44 call 0x0011EB50
    Push(c, 0x7FE6F8u);  // 004D4A49 push 0x7FE6F8
    c.ecx = c.esp + 0x24u;  // 004D4A4E lea ecx, [esp+0x24]
    W8(c.esp + 0x50u, uint8_t(0x8u));  // 004D4A52 mov byte ptr [esp+0x50], 0x08
    CallAt(c, 0x0011EB50, 0x004D4A5C);  // 004D4A57 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 004D4A5C xorps xmm0, xmm0
    c.eax = c.esp + 0x38u;  // 004D4A5F lea eax, [esp+0x38]
    Push(c, c.eax);  // 004D4A63 push eax
    c.ecx = c.esp + 0x18u;  // 004D4A64 lea ecx, [esp+0x18]
    W8(c.esp + 0x50u, uint8_t(0x9u));  // 004D4A68 mov byte ptr [esp+0x50], 0x09
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004D4A6D movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004D4A73 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004D4A79 movss [esp+0x38], xmm0
    CallAt(c, 0x00119C50, 0x004D4A84);  // 004D4A7F call 0x00119C50
    Push(c, 0x0u);  // 004D4A84 push 0x00
    c.ecx = c.esp + 0x30u;  // 004D4A86 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 004D4A8A push ecx
    Push(c, c.eax);  // 004D4A8B push eax
    c.edx = c.esp + 0x24u;  // 004D4A8C lea edx, [esp+0x24]
    Push(c, c.edx);  // 004D4A90 push edx
    c.eax = c.esp + 0x2Cu;  // 004D4A91 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 004D4A95 push eax
    c.ecx = c.esp + 0x34u;  // 004D4A96 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 004D4A9A push ecx
    CallAt(c, R32(0x9222FCu), 0x004D4AA1);  // 004D4A9B call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 004D4AA1 add esp, 0x18
    c.edi = c.eax;  // 004D4AA4 mov edi, eax
    c.ecx = c.esp + 0x20u;  // 004D4AA6 lea ecx, [esp+0x20]
    W32(c.esp + 0x24u, c.edi);  // 004D4AAA mov [esp+0x24], edi
    W8(c.esp + 0x4Cu, uint8_t(0x8u));  // 004D4AAE mov byte ptr [esp+0x4C], 0x08
    CallAt(c, 0x0011D640, 0x004D4AB8);  // 004D4AB3 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 004D4AB8 lea ecx, [esp+0x1C]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 004D4ABC mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x004D4AC5);  // 004D4AC0 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004D4AC5 lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, c.ebp);  // 004D4AC9 mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x004D4AD2);  // 004D4ACD call 0x0011D640
    Push(c, 0x7FF030u);  // 004D4AD2 push 0x7FF030
    c.ecx = c.esp + 0x24u;  // 004D4AD7 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004D4AE0);  // 004D4ADB call 0x0011EB50
    Push(c, c.ecx);  // 004D4AE0 push ecx
    c.edx = c.esp + 0x24u;  // 004D4AE1 lea edx, [esp+0x24]
    c.ecx = c.esp;  // 004D4AE5 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004D4AE7 mov [esp+0x20], esp
    Push(c, c.edx);  // 004D4AEB push edx
    W32(c.esp + 0x54u, 0xAu);  // 004D4AEC mov dword ptr [esp+0x54], 0x0A
    CallAt(c, 0x0011D5E0, 0x004D4AF9);  // 004D4AF4 call 0x0011D5E0
    Push(c, c.esi);  // 004D4AF9 push esi
    CallAt(c, R32(0x922C1Cu), 0x004D4B00);  // 004D4AFA call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 004D4B00 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 004D4B03 lea ecx, [esp+0x20]
    W32(c.esp + 0x4Cu, c.ebp);  // 004D4B07 mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x004D4B10);  // 004D4B0B call 0x0011D640
    Push(c, 0x7FF030u);  // 004D4B10 push 0x7FF030
    c.ecx = c.esp + 0x24u;  // 004D4B15 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004D4B1E);  // 004D4B19 call 0x0011EB50
    Push(c, c.ecx);  // 004D4B1E push ecx
    c.eax = c.esp + 0x24u;  // 004D4B1F lea eax, [esp+0x24]
    c.ecx = c.esp;  // 004D4B23 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004D4B25 mov [esp+0x20], esp
    Push(c, c.eax);  // 004D4B29 push eax
    W32(c.esp + 0x54u, 0xBu);  // 004D4B2A mov dword ptr [esp+0x54], 0x0B
    CallAt(c, 0x0011D5E0, 0x004D4B37);  // 004D4B32 call 0x0011D5E0
    Push(c, c.edi);  // 004D4B37 push edi
    CallAt(c, R32(0x922C1Cu), 0x004D4B3E);  // 004D4B38 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 004D4B3E add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 004D4B41 lea ecx, [esp+0x20]
    W32(c.esp + 0x4Cu, c.ebp);  // 004D4B45 mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x004D4B4E);  // 004D4B49 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004D4B4E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004D4B52 push ecx
    Push(c, c.esi);  // 004D4B53 push esi
    CallAt(c, R32(0x92287Cu), 0x004D4B5A);  // 004D4B54 call [0x0092287C]
    c.edx = c.esp + 0x1Cu;  // 004D4B5A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004D4B5E push edx
    Push(c, c.edi);  // 004D4B5F push edi
    CallAt(c, R32(0x92287Cu), 0x004D4B66);  // 004D4B60 call [0x0092287C]
    c.esp = c.esp + 0xCu;  // 004D4B66 add esp, 0x0C
    c.eax = c.esp;  // 004D4B69 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004D4B6B mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 004D4B6F mov [eax], esi
    CallAt(c, 0x004BAD00, 0x004D4B76);  // 004D4B71 call 0x004BAD00
    c.ecx = R32(c.esp + 0x14u);  // 004D4B76 mov ecx, [esp+0x14]
    W32(c.eax, c.ecx);  // 004D4B7A mov [eax], ecx
    c.eax = c.esp;  // 004D4B7C mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004D4B7E mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 004D4B82 mov [eax], edi
    CallAt(c, 0x004BAD00, 0x004D4B89);  // 004D4B84 call 0x004BAD00
    c.edx = R32(c.esp + 0x18u);  // 004D4B89 mov edx, [esp+0x18]
    W32(c.eax, c.edx);  // 004D4B8D mov [eax], edx
    c.eax = c.esp;  // 004D4B8F mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004D4B91 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 004D4B95 mov [eax], esi
    CallAt(c, 0x00192770, 0x004D4B9C);  // 004D4B97 call 0x00192770
    LoadSS(c, 0, R32(0x83ECE8u));  // 004D4B9C movss xmm0, dword ptr [0x0083ECE8]
    W32(c.eax, c.xmm[0].u[0]);  // 004D4BA4 movss [eax], xmm0
    c.eax = c.esp;  // 004D4BA8 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004D4BAA mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 004D4BAE mov [eax], edi
    CallAt(c, 0x00192770, 0x004D4BB5);  // 004D4BB0 call 0x00192770
    LoadSS(c, 0, R32(0x83ECE8u));  // 004D4BB5 movss xmm0, dword ptr [0x0083ECE8]
    W32(c.eax, c.xmm[0].u[0]);  // 004D4BBD movss [eax], xmm0
    c.eax = c.esp;  // 004D4BC1 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004D4BC3 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 004D4BC7 mov [eax], esi
    CallAt(c, 0x0012A9E0, 0x004D4BCE);  // 004D4BC9 call 0x0012A9E0
    LoadSS(c, 0, R32(0x83EB24u));  // 004D4BCE movss xmm0, dword ptr [0x0083EB24]
    W32(c.eax, c.xmm[0].u[0]);  // 004D4BD6 movss [eax], xmm0
    c.eax = c.esp;  // 004D4BDA mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004D4BDC mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 004D4BE0 mov [eax], edi
    CallAt(c, 0x0012A9E0, 0x004D4BE7);  // 004D4BE2 call 0x0012A9E0
    LoadSS(c, 0, R32(0x83EB24u));  // 004D4BE7 movss xmm0, dword ptr [0x0083EB24]
    W32(c.eax, c.xmm[0].u[0]);  // 004D4BEF movss [eax], xmm0
    c.eax = c.esp + 0x24u;  // 004D4BF3 lea eax, [esp+0x24]
    Push(c, 0x7FD610u);  // 004D4BF7 push 0x7FD610
    Push(c, c.eax);  // 004D4BFC push eax
    CallAt(c, 0x0011D890, 0x004D4C02);  // 004D4BFD call 0x0011D890
    c.eax = R32(c.eax);  // 004D4C02 mov eax, [eax]
    Push(c, c.eax);  // 004D4C04 push eax
    Push(c, 0x6730AE8u);  // 004D4C05 push 0x6730AE8
    Push(c, c.esi);  // 004D4C0A push esi
    CallAt(c, R32(0x9221BCu), 0x004D4C11);  // 004D4C0B call [0x009221BC]
    c.ecx = c.esp + 0x38u;  // 004D4C11 lea ecx, [esp+0x38]
    Push(c, 0x7FD610u);  // 004D4C15 push 0x7FD610
    Push(c, c.ecx);  // 004D4C1A push ecx
    CallAt(c, 0x0011D890, 0x004D4C20);  // 004D4C1B call 0x0011D890
    c.eax = R32(c.eax);  // 004D4C20 mov eax, [eax]
    Push(c, c.eax);  // 004D4C22 push eax
    Push(c, 0x6730AE8u);  // 004D4C23 push 0x6730AE8
    Push(c, c.edi);  // 004D4C28 push edi
    CallAt(c, R32(0x9221BCu), 0x004D4C2F);  // 004D4C29 call [0x009221BC]
    c.esp = c.esp + 0x28u;  // 004D4C2F add esp, 0x28
    c.eax = c.esp;  // 004D4C32 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004D4C34 mov [esp+0x24], esp
    Push(c, 0x1567F0u);  // 004D4C38 push 0x1567F0
    Push(c, 0x0u);  // 004D4C3D push 0x00
    Push(c, 0x0u);  // 004D4C3F push 0x00
    Push(c, 0x0u);  // 004D4C41 push 0x00
    Push(c, 0x0u);  // 004D4C43 push 0x00
    W32(c.eax, c.esi);  // 004D4C45 mov [eax], esi
    CallAt(c, 0x0011A910, 0x004D4C4C);  // 004D4C47 call 0x0011A910
    c.esp = c.esp + 0x14u;  // 004D4C4C add esp, 0x14
    c.eax = c.esp;  // 004D4C4F mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004D4C51 mov [esp+0x24], esp
    Push(c, 0x1567F0u);  // 004D4C55 push 0x1567F0
    Push(c, 0x0u);  // 004D4C5A push 0x00
    Push(c, 0x0u);  // 004D4C5C push 0x00
    Push(c, 0x0u);  // 004D4C5E push 0x00
    Push(c, 0x0u);  // 004D4C60 push 0x00
    W32(c.eax, c.edi);  // 004D4C62 mov [eax], edi
    CallAt(c, 0x0011A910, 0x004D4C69);  // 004D4C64 call 0x0011A910
    c.esp = c.esp + 0x14u;  // 004D4C69 add esp, 0x14
    c.eax = c.esp;  // 004D4C6C mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004D4C6E mov [esp+0x24], esp
    Push(c, 0x4CED00u);  // 004D4C72 push 0x4CED00
    Push(c, 0x0u);  // 004D4C77 push 0x00
    Push(c, 0x0u);  // 004D4C79 push 0x00
    Push(c, 0x0u);  // 004D4C7B push 0x00
    Push(c, 0x0u);  // 004D4C7D push 0x00
    W32(c.eax, c.esi);  // 004D4C7F mov [eax], esi
    CallAt(c, 0x0011A910, 0x004D4C86);  // 004D4C81 call 0x0011A910
    c.esp = c.esp + 0x14u;  // 004D4C86 add esp, 0x14
    c.eax = c.esp;  // 004D4C89 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004D4C8B mov [esp+0x24], esp
    Push(c, 0x4CED00u);  // 004D4C8F push 0x4CED00
    Push(c, 0x0u);  // 004D4C94 push 0x00
    Push(c, 0x0u);  // 004D4C96 push 0x00
    Push(c, 0x0u);  // 004D4C98 push 0x00
    Push(c, 0x0u);  // 004D4C9A push 0x00
    W32(c.eax, c.edi);  // 004D4C9C mov [eax], edi
    CallAt(c, 0x0011A910, 0x004D4CA3);  // 004D4C9E call 0x0011A910
    c.esp = c.esp + 0x14u;  // 004D4CA3 add esp, 0x14
    c.eax = c.esp;  // 004D4CA6 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004D4CA8 mov [esp+0x24], esp
    Push(c, 0x4CEFF0u);  // 004D4CAC push 0x4CEFF0
    Push(c, 0x0u);  // 004D4CB1 push 0x00
    Push(c, 0x0u);  // 004D4CB3 push 0x00
    Push(c, 0x0u);  // 004D4CB5 push 0x00
    Push(c, 0x0u);  // 004D4CB7 push 0x00
    W32(c.eax, c.esi);  // 004D4CB9 mov [eax], esi
    CallAt(c, 0x0011A910, 0x004D4CC0);  // 004D4CBB call 0x0011A910
    c.esp = c.esp + 0x14u;  // 004D4CC0 add esp, 0x14
    c.eax = c.esp;  // 004D4CC3 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004D4CC5 mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 004D4CC9 mov [eax], edi
    Push(c, 0x4CEFF0u);  // 004D4CCB push 0x4CEFF0
    Push(c, 0x0u);  // 004D4CD0 push 0x00
    Push(c, 0x0u);  // 004D4CD2 push 0x00
    Push(c, 0x0u);  // 004D4CD4 push 0x00
    Push(c, 0x0u);  // 004D4CD6 push 0x00
    CallAt(c, 0x0011A910, 0x004D4CDD);  // 004D4CD8 call 0x0011A910
    Push(c, 0x0u);  // 004D4CDD push 0x00
    CallAt(c, 0x0011E540, 0x004D4CE4);  // 004D4CDF call 0x0011E540
    Push(c, 0x157Cu);  // 004D4CE4 push 0x157C
    Push(c, c.esi);  // 004D4CE9 push esi
    CallAt(c, R32(0x922B94u), 0x004D4CF0);  // 004D4CEA call [0x00922B94]
    Push(c, 0x157Cu);  // 004D4CF0 push 0x157C
    Push(c, c.edi);  // 004D4CF5 push edi
    CallAt(c, R32(0x922B94u), 0x004D4CFC);  // 004D4CF6 call [0x00922B94]
    Push(c, c.esi);  // 004D4CFC push esi
    CallAt(c, R32(0x922880u), 0x004D4D03);  // 004D4CFD call [0x00922880]
    Push(c, c.edi);  // 004D4D03 push edi
    CallAt(c, R32(0x922880u), 0x004D4D0A);  // 004D4D04 call [0x00922880]
    c.esp = c.esp + 0x34u;  // 004D4D0A add esp, 0x34
    c.edx = c.esp + 0x24u;  // 004D4D0D lea edx, [esp+0x24]
    Push(c, c.edx);  // 004D4D11 push edx
    Push(c, c.ecx);  // 004D4D12 push ecx
    c.eax = c.esp;  // 004D4D13 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004D4D15 mov [esp+0x28], esp
    Push(c, 0x4D22D0u);  // 004D4D19 push 0x4D22D0
    Push(c, 0x0u);  // 004D4D1E push 0x00
    Push(c, 0x0u);  // 004D4D20 push 0x00
    Push(c, 0x0u);  // 004D4D22 push 0x00
    Push(c, 0x0u);  // 004D4D24 push 0x00
    W32(c.eax, c.esi);  // 004D4D26 mov [eax], esi
    CallAt(c, 0x0045A6D0, 0x004D4D2D);  // 004D4D28 call 0x0045A6D0
    c.eax = c.esp + 0x40u;  // 004D4D2D lea eax, [esp+0x40]
    Push(c, 0x7FE610u);  // 004D4D31 push 0x7FE610
    Push(c, c.eax);  // 004D4D36 push eax
    CallAt(c, 0x0011D890, 0x004D4D3C);  // 004D4D37 call 0x0011D890
    c.eax = R32(c.eax);  // 004D4D3C mov eax, [eax]
    c.ecx = R32(0x921D6Cu);  // 004D4D3E mov ecx, [0x00921D6C]
    c.edx = R32(c.ecx + 0x6ECu);  // 004D4D44 mov edx, [ecx+0x6EC]
    Push(c, c.eax);  // 004D4D4A push eax
    Push(c, 0xCE270885u);  // 004D4D4B push 0xCE270885
    Push(c, c.edx);  // 004D4D50 push edx
    CallAt(c, R32(0x9221BCu), 0x004D4D57);  // 004D4D51 call [0x009221BC]
    c.esi = R32(0x921D6Cu);  // 004D4D57 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D4D5D mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D4D63 add esi, 0x90C
    c.esp = c.esp + 0x30u;  // 004D4D69 add esp, 0x30
    ua = c.eax;
    c.ebx = 0x1u;  // 004D4D6E mov ebx, 0x01
    if (int32_t(ua) == 0) {  // 004D4D73 jnbe 0x004D4D7F
        Push(c, 0x4u);  // 004D4D75 push 0x04
        Push(c, c.ebx);  // 004D4D77 push ebx
        c.ecx = c.esi;  // 004D4D78 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D4D7F);  // 004D4D7A call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D4D7F mov esi, [esi]
    c.eax = c.esp + 0x24u;  // 004D4D81 lea eax, [esp+0x24]
    Push(c, 0x7FE610u);  // 004D4D85 push 0x7FE610
    Push(c, c.eax);  // 004D4D8A push eax
    CallAt(c, 0x0011D890, 0x004D4D90);  // 004D4D8B call 0x0011D890
    c.eax = R32(c.eax);  // 004D4D90 mov eax, [eax]
    c.ecx = R32(c.esi);  // 004D4D92 mov ecx, [esi]
    Push(c, c.eax);  // 004D4D94 push eax
    Push(c, 0xCE270885u);  // 004D4D95 push 0xCE270885
    Push(c, c.ecx);  // 004D4D9A push ecx
    CallAt(c, R32(0x9221BCu), 0x004D4DA1);  // 004D4D9B call [0x009221BC]
    c.esi = R32(0x921D6Cu);  // 004D4DA1 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D4DA7 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D4DAD add esi, 0x90C
    c.esp = c.esp + 0x14u;  // 004D4DB3 add esp, 0x14
    ua = c.eax; ub = c.ebx;
    c.edi = 0x2u;  // 004D4DB8 mov edi, 0x02
    if (ua <= ub) {  // 004D4DBD jnbe 0x004D4DC9
        Push(c, 0x5u);  // 004D4DBF push 0x05
        Push(c, c.edi);  // 004D4DC1 push edi
        c.ecx = c.esi;  // 004D4DC2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D4DC9);  // 004D4DC4 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D4DC9 mov esi, [esi]
    c.edx = c.esp + 0x24u;  // 004D4DCB lea edx, [esp+0x24]
    Push(c, 0x7FE610u);  // 004D4DCF push 0x7FE610
    Push(c, c.edx);  // 004D4DD4 push edx
    c.esi = c.esi + 0x4u;  // 004D4DD5 add esi, 0x04
    CallAt(c, 0x0011D890, 0x004D4DDD);  // 004D4DD8 call 0x0011D890
    c.eax = R32(c.eax);  // 004D4DDD mov eax, [eax]
    Push(c, c.eax);  // 004D4DDF push eax
    c.eax = R32(c.esi);  // 004D4DE0 mov eax, [esi]
    Push(c, 0xCE270885u);  // 004D4DE2 push 0xCE270885
    Push(c, c.eax);  // 004D4DE7 push eax
    CallAt(c, R32(0x9221BCu), 0x004D4DEE);  // 004D4DE8 call [0x009221BC]
    c.esi = R32(0x921D6Cu);  // 004D4DEE mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D4DF4 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D4DFA add esi, 0x90C
    c.esp = c.esp + 0x14u;  // 004D4E00 add esp, 0x14
    if (c.eax <= c.edi) {  // 004D4E05 jnbe 0x004D4E12
        Push(c, 0x6u);  // 004D4E07 push 0x06
        Push(c, 0x3u);  // 004D4E09 push 0x03
        c.ecx = c.esi;  // 004D4E0B mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D4E12);  // 004D4E0D call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D4E12 mov esi, [esi]
    c.ecx = c.esp + 0x24u;  // 004D4E14 lea ecx, [esp+0x24]
    Push(c, 0x7FE610u);  // 004D4E18 push 0x7FE610
    Push(c, c.ecx);  // 004D4E1D push ecx
    c.esi = c.esi + 0x8u;  // 004D4E1E add esi, 0x08
    CallAt(c, 0x0011D890, 0x004D4E26);  // 004D4E21 call 0x0011D890
    c.eax = R32(c.eax);  // 004D4E26 mov eax, [eax]
    c.edx = R32(c.esi);  // 004D4E28 mov edx, [esi]
    Push(c, c.eax);  // 004D4E2A push eax
    Push(c, 0xCE270885u);  // 004D4E2B push 0xCE270885
    Push(c, c.edx);  // 004D4E30 push edx
    CallAt(c, R32(0x9221BCu), 0x004D4E37);  // 004D4E31 call [0x009221BC]
    c.esp = c.esp + 0x10u;  // 004D4E37 add esp, 0x10
    c.ecx = c.esp;  // 004D4E3A mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 004D4E3C mov [esp+0x28], esp
    Push(c, 0x7FF030u);  // 004D4E40 push 0x7FF030
    CallAt(c, 0x0011EB50, 0x004D4E4A);  // 004D4E45 call 0x0011EB50
    CallAt(c, 0x004C6F10, 0x004D4E4F);  // 004D4E4A call 0x004C6F10
    c.eax = c.esp + 0x28u;  // 004D4E4F lea eax, [esp+0x28]
    Push(c, 0x7FE610u);  // 004D4E53 push 0x7FE610
    Push(c, c.eax);  // 004D4E58 push eax
    CallAt(c, 0x0011D890, 0x004D4E5E);  // 004D4E59 call 0x0011D890
    c.eax = R32(c.eax);  // 004D4E5E mov eax, [eax]
    c.ecx = R32(0x921D6Cu);  // 004D4E60 mov ecx, [0x00921D6C]
    c.edx = R32(c.ecx + 0x6ECu);  // 004D4E66 mov edx, [ecx+0x6EC]
    Push(c, c.eax);  // 004D4E6C push eax
    Push(c, 0xCE270885u);  // 004D4E6D push 0xCE270885
    Push(c, c.edx);  // 004D4E72 push edx
    CallAt(c, R32(0x9221C0u), 0x004D4E79);  // 004D4E73 call [0x009221C0]
    c.esi = R32(0x921D6Cu);  // 004D4E79 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D4E7F mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D4E85 add esi, 0x90C
    c.esp = c.esp + 0x18u;  // 004D4E8B add esp, 0x18
    if (int32_t(c.eax) == 0) {  // 004D4E90 jnbe 0x004D4E9C
        Push(c, 0x4u);  // 004D4E92 push 0x04
        Push(c, c.ebx);  // 004D4E94 push ebx
        c.ecx = c.esi;  // 004D4E95 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D4E9C);  // 004D4E97 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D4E9C mov esi, [esi]
    c.eax = c.esp + 0x24u;  // 004D4E9E lea eax, [esp+0x24]
    Push(c, 0x7FE610u);  // 004D4EA2 push 0x7FE610
    Push(c, c.eax);  // 004D4EA7 push eax
    CallAt(c, 0x0011D890, 0x004D4EAD);  // 004D4EA8 call 0x0011D890
    c.eax = R32(c.eax);  // 004D4EAD mov eax, [eax]
    c.ecx = R32(c.esi);  // 004D4EAF mov ecx, [esi]
    Push(c, c.eax);  // 004D4EB1 push eax
    Push(c, 0xCE270885u);  // 004D4EB2 push 0xCE270885
    Push(c, c.ecx);  // 004D4EB7 push ecx
    CallAt(c, R32(0x9221C0u), 0x004D4EBE);  // 004D4EB8 call [0x009221C0]
    c.esi = R32(0x921D6Cu);  // 004D4EBE mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D4EC4 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D4ECA add esi, 0x90C
    c.esp = c.esp + 0x14u;  // 004D4ED0 add esp, 0x14
    if (c.eax <= c.ebx) {  // 004D4ED5 jnbe 0x004D4EE1
        Push(c, 0x5u);  // 004D4ED7 push 0x05
        Push(c, c.edi);  // 004D4ED9 push edi
        c.ecx = c.esi;  // 004D4EDA mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D4EE1);  // 004D4EDC call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D4EE1 mov esi, [esi]
    c.edx = c.esp + 0x24u;  // 004D4EE3 lea edx, [esp+0x24]
    Push(c, 0x7FE610u);  // 004D4EE7 push 0x7FE610
    Push(c, c.edx);  // 004D4EEC push edx
    c.esi = c.esi + 0x4u;  // 004D4EED add esi, 0x04
    CallAt(c, 0x0011D890, 0x004D4EF5);  // 004D4EF0 call 0x0011D890
    c.eax = R32(c.eax);  // 004D4EF5 mov eax, [eax]
    Push(c, c.eax);  // 004D4EF7 push eax
    c.eax = R32(c.esi);  // 004D4EF8 mov eax, [esi]
    Push(c, 0xCE270885u);  // 004D4EFA push 0xCE270885
    Push(c, c.eax);  // 004D4EFF push eax
    CallAt(c, R32(0x9221C0u), 0x004D4F06);  // 004D4F00 call [0x009221C0]
    c.esi = R32(0x921D6Cu);  // 004D4F06 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D4F0C mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D4F12 add esi, 0x90C
    c.esp = c.esp + 0x14u;  // 004D4F18 add esp, 0x14
    if (c.eax <= c.edi) {  // 004D4F1D jnbe 0x004D4F2A
        Push(c, 0x6u);  // 004D4F1F push 0x06
        Push(c, 0x3u);  // 004D4F21 push 0x03
        c.ecx = c.esi;  // 004D4F23 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D4F2A);  // 004D4F25 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D4F2A mov esi, [esi]
    c.ecx = c.esp + 0x24u;  // 004D4F2C lea ecx, [esp+0x24]
    Push(c, 0x7FE610u);  // 004D4F30 push 0x7FE610
    Push(c, c.ecx);  // 004D4F35 push ecx
    c.esi = c.esi + 0x8u;  // 004D4F36 add esi, 0x08
    CallAt(c, 0x0011D890, 0x004D4F3E);  // 004D4F39 call 0x0011D890
    c.eax = R32(c.eax);  // 004D4F3E mov eax, [eax]
    c.edx = R32(c.esi);  // 004D4F40 mov edx, [esi]
    Push(c, c.eax);  // 004D4F42 push eax
    Push(c, 0xCE270885u);  // 004D4F43 push 0xCE270885
    Push(c, c.edx);  // 004D4F48 push edx
    CallAt(c, R32(0x9221C0u), 0x004D4F4F);  // 004D4F49 call [0x009221C0]
    c.esp = c.esp + 0x14u;  // 004D4F4F add esp, 0x14
    CallAt(c, 0x004B5AD0, 0x004D4F57);  // 004D4F52 call 0x004B5AD0
    c.esi = R32(0x921D6Cu);  // 004D4F57 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D4F5D mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D4F63 add esi, 0x90C
    if (int32_t(c.eax) == 0) {  // 004D4F6B jnbe 0x004D4F77
        Push(c, 0x4u);  // 004D4F6D push 0x04
        Push(c, c.ebx);  // 004D4F6F push ebx
        c.ecx = c.esi;  // 004D4F70 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D4F77);  // 004D4F72 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D4F77 mov esi, [esi]
    c.eax = c.esp + 0x24u;  // 004D4F79 lea eax, [esp+0x24]
    Push(c, 0x7FDFA0u);  // 004D4F7D push 0x7FDFA0
    Push(c, c.eax);  // 004D4F82 push eax
    CallAt(c, 0x0011D890, 0x004D4F88);  // 004D4F83 call 0x0011D890
    c.ecx = R32(c.eax);  // 004D4F88 mov ecx, [eax]
    c.edx = R32(c.esi);  // 004D4F8A mov edx, [esi]
    Push(c, c.ecx);  // 004D4F8C push ecx
    Push(c, c.edx);  // 004D4F8D push edx
    CallAt(c, R32(0x9221A4u), 0x004D4F94);  // 004D4F8E call [0x009221A4]
    c.esi = R32(0x921D6Cu);  // 004D4F94 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D4F9A mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D4FA0 add esi, 0x90C
    c.esp = c.esp + 0x10u;  // 004D4FA6 add esp, 0x10
    if (c.eax <= c.ebx) {  // 004D4FAB jnbe 0x004D4FB7
        Push(c, 0x5u);  // 004D4FAD push 0x05
        Push(c, c.edi);  // 004D4FAF push edi
        c.ecx = c.esi;  // 004D4FB0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D4FB7);  // 004D4FB2 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D4FB7 mov esi, [esi]
    c.eax = c.esp + 0x24u;  // 004D4FB9 lea eax, [esp+0x24]
    Push(c, 0x7FDFA0u);  // 004D4FBD push 0x7FDFA0
    Push(c, c.eax);  // 004D4FC2 push eax
    c.esi = c.esi + 0x4u;  // 004D4FC3 add esi, 0x04
    CallAt(c, 0x0011D890, 0x004D4FCB);  // 004D4FC6 call 0x0011D890
    c.ecx = R32(c.eax);  // 004D4FCB mov ecx, [eax]
    c.edx = R32(c.esi);  // 004D4FCD mov edx, [esi]
    Push(c, c.ecx);  // 004D4FCF push ecx
    Push(c, c.edx);  // 004D4FD0 push edx
    CallAt(c, R32(0x9221A4u), 0x004D4FD7);  // 004D4FD1 call [0x009221A4]
    c.esi = R32(0x921D6Cu);  // 004D4FD7 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D4FDD mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D4FE3 add esi, 0x90C
    c.esp = c.esp + 0x10u;  // 004D4FE9 add esp, 0x10
    if (c.eax <= c.edi) {  // 004D4FEE jnbe 0x004D4FFB
        Push(c, 0x6u);  // 004D4FF0 push 0x06
        Push(c, 0x3u);  // 004D4FF2 push 0x03
        c.ecx = c.esi;  // 004D4FF4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D4FFB);  // 004D4FF6 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D4FFB mov esi, [esi]
    c.eax = c.esp + 0x28u;  // 004D4FFD lea eax, [esp+0x28]
    Push(c, 0x7FDFA0u);  // 004D5001 push 0x7FDFA0
    Push(c, c.eax);  // 004D5006 push eax
    c.esi = c.esi + 0x8u;  // 004D5007 add esi, 0x08
    CallAt(c, 0x0011D890, 0x004D500F);  // 004D500A call 0x0011D890
    c.ecx = R32(c.eax);  // 004D500F mov ecx, [eax]
    c.edx = R32(c.esi);  // 004D5011 mov edx, [esi]
    Push(c, c.ecx);  // 004D5013 push ecx
    Push(c, c.edx);  // 004D5014 push edx
    CallAt(c, R32(0x9221A4u), 0x004D501B);  // 004D5015 call [0x009221A4]
    c.esi = R32(0x921D6Cu);  // 004D501B mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D5021 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D5027 add esi, 0x90C
    c.esp = c.esp + 0x10u;  // 004D502D add esp, 0x10
    if (int32_t(c.eax) == 0) {  // 004D5032 jnbe 0x004D503E
        Push(c, 0x4u);  // 004D5034 push 0x04
        Push(c, c.ebx);  // 004D5036 push ebx
        c.ecx = c.esi;  // 004D5037 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D503E);  // 004D5039 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D503E mov esi, [esi]
    Push(c, c.ecx);  // 004D5040 push ecx
    c.ecx = R32(c.esi);  // 004D5041 mov ecx, [esi]
    c.eax = c.esp;  // 004D5043 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004D5045 mov [esp+0x28], esp
    Push(c, 0x4B77A0u);  // 004D5049 push 0x4B77A0
    Push(c, 0x0u);  // 004D504E push 0x00
    Push(c, 0x0u);  // 004D5050 push 0x00
    Push(c, 0x0u);  // 004D5052 push 0x00
    Push(c, 0x0u);  // 004D5054 push 0x00
    W32(c.eax, c.ecx);  // 004D5056 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x004D505D);  // 004D5058 call 0x0011A910
    c.esi = R32(0x921D6Cu);  // 004D505D mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D5063 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D5069 add esi, 0x90C
    c.esp = c.esp + 0x18u;  // 004D506F add esp, 0x18
    if (c.eax <= c.ebx) {  // 004D5074 jnbe 0x004D5080
        Push(c, 0x5u);  // 004D5076 push 0x05
        Push(c, c.edi);  // 004D5078 push edi
        c.ecx = c.esi;  // 004D5079 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D5080);  // 004D507B call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D5080 mov eax, [esi]
    c.edx = R32(c.eax + 0x4u);  // 004D5082 mov edx, [eax+0x04]
    Push(c, c.ecx);  // 004D5085 push ecx
    c.ecx = c.esp;  // 004D5086 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 004D5088 mov [esp+0x28], esp
    Push(c, 0x4B77A0u);  // 004D508C push 0x4B77A0
    Push(c, 0x0u);  // 004D5091 push 0x00
    Push(c, 0x0u);  // 004D5093 push 0x00
    c.eax = c.eax + 0x4u;  // 004D5095 add eax, 0x04
    Push(c, 0x0u);  // 004D5098 push 0x00
    Push(c, 0x0u);  // 004D509A push 0x00
    W32(c.ecx, c.edx);  // 004D509C mov [ecx], edx
    CallAt(c, 0x0011A910, 0x004D50A3);  // 004D509E call 0x0011A910
    c.esi = R32(0x921D6Cu);  // 004D50A3 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D50A9 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D50AF add esi, 0x90C
    c.esp = c.esp + 0x18u;  // 004D50B5 add esp, 0x18
    if (c.eax <= c.edi) {  // 004D50BA jnbe 0x004D50C7
        Push(c, 0x6u);  // 004D50BC push 0x06
        Push(c, 0x3u);  // 004D50BE push 0x03
        c.ecx = c.esi;  // 004D50C0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D50C7);  // 004D50C2 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D50C7 mov eax, [esi]
    Push(c, c.ecx);  // 004D50C9 push ecx
    c.ecx = c.esp;  // 004D50CA mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 004D50CC mov [esp+0x28], esp
    Push(c, 0x4B77A0u);  // 004D50D0 push 0x4B77A0
    Push(c, 0x0u);  // 004D50D5 push 0x00
    Push(c, 0x0u);  // 004D50D7 push 0x00
    c.eax = c.eax + 0x8u;  // 004D50D9 add eax, 0x08
    c.eax = R32(c.eax);  // 004D50DC mov eax, [eax]
    Push(c, 0x0u);  // 004D50DE push 0x00
    Push(c, 0x0u);  // 004D50E0 push 0x00
    W32(c.ecx, c.eax);  // 004D50E2 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x004D50E9);  // 004D50E4 call 0x0011A910
    c.eax = R32(0x921D6Cu);  // 004D50E9 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004D50EE add esp, 0x18
    if (c.eax != 0) {  // 004D50F3 jz 0x004D50FA
        c.eax = c.eax + 0x4u;  // 004D50F5 add eax, 0x04
        goto loc_004D50FC;  // 004D50F8 jmp 0x004D50FC
    }
    c.eax = 0u;  // 004D50FA xor eax, eax
loc_004D50FC:
    c.ecx = R32(c.eax);  // 004D50FC mov ecx, [eax]
    Push(c, 0x4918DD70u);  // 004D50FE push 0x4918DD70
    Push(c, c.ecx);  // 004D5103 push ecx
    CallAt(c, R32(0x9221A4u), 0x004D510A);  // 004D5104 call [0x009221A4]
    c.edx = R32(c.esp + 0x5Cu);  // 004D510A mov edx, [esp+0x5C]
    Push(c, c.edx);  // 004D510E push edx
    CallAt(c, R32(0x922540u), 0x004D5115);  // 004D510F call [0x00922540]
    c.esp = c.esp + 0xCu;  // 004D5115 add esp, 0x0C
loc_004D5118:
    c.ecx = R32(c.esp + 0x44u);  // 004D5118 mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 004D511C pop edi
    c.esi = Pop(c);  // 004D511D pop esi
    c.ebp = Pop(c);  // 004D511E pop ebp
    W32(c.fs_base, c.ecx);  // 004D511F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004D5126 pop ebx
    c.esp = c.esp + 0x40u;  // 004D5127 add esp, 0x40
    return Ret(c);  // 004D512A ret
}

// BroLvl_tunisia_SkipToDropoff2_WaitOnObject_4D7A90 (004D7A90): the texts targetname, skipto_dropoff2, tunisia_zone06, tunisia_zone07, tunisia_zone08, 11000, r_zfar, player_tank, stuart_tunisia, v_stuart_mp, skipto_dropoff1, friendlytank_1, skipto_dropoff3, friendlytank_2, skipto_dropoff4, friendlytank_3; calls ScriptString_FromText, ScriptString_Release, Scr_WaitOnObject, BroLvl_tunisia_CrossroadsInfantry, BroLvl_tunisia_SkipToApplyDifficulty_WaitFrames_4B8990, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, BroLvl_tunisia_Event2DeadTanks, Scr_WaitTill, Scr_Wait, DynArray_Resize; the script interface's 0x9221D0, 0x922AF0, 0x9227F4, 0x922494, 0x9222E4, 0x9221C4, 0x922540, 0x9222FC, 0x922928, 0x92216C, 0x92252C, 0x92287C, 0x922880; an SEH frame
void BroLvl_tunisia_SkipToDropoff2_WaitOnObject_4D7A90(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004D7A90 push 0xFFFFFFFF
    Push(c, 0x345567u);  // 004D7A92 push 0x345567
    c.eax = R32(c.fs_base);  // 004D7A97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004D7A9D push eax
    W32(c.fs_base, c.esp);  // 004D7A9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 004D7AA5 sub esp, 0x34
    Push(c, c.ebx);  // 004D7AA8 push ebx
    Push(c, c.ebp);  // 004D7AA9 push ebp
    Push(c, c.esi);  // 004D7AAA push esi
    Push(c, c.edi);  // 004D7AAB push edi
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 004D7AAC or ebp, 0xFFFFFFFF
    Push(c, 0x82DDA8u);  // 004D7AAF push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004D7AB4 lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, c.ebp);  // 004D7AB8 mov [esp+0x14], ebp
    CallAt(c, 0x0011EB50, 0x004D7AC1);  // 004D7ABC call 0x0011EB50
    Push(c, 0x7FF2A0u);  // 004D7AC1 push 0x7FF2A0
    c.ecx = c.esp + 0x18u;  // 004D7AC6 lea ecx, [esp+0x18]
    W32(c.esp + 0x50u, 0x0u);  // 004D7ACA mov dword ptr [esp+0x50], 0x00
    CallAt(c, 0x0011EB50, 0x004D7AD7);  // 004D7AD2 call 0x0011EB50
    Push(c, 0x0u);  // 004D7AD7 push 0x00
    Push(c, 0x0u);  // 004D7AD9 push 0x00
    c.eax = c.esp + 0x20u;  // 004D7ADB lea eax, [esp+0x20]
    Push(c, c.eax);  // 004D7ADF push eax
    c.ecx = c.esp + 0x20u;  // 004D7AE0 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004D7AE4 push ecx
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 004D7AE5 mov byte ptr [esp+0x5C], 0x01
    CallAt(c, R32(0x9221D0u), 0x004D7AF0);  // 004D7AEA call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004D7AF0 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 004D7AF3 lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 004D7AF7 mov [esp+0x10], eax
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 004D7AFB mov byte ptr [esp+0x4C], 0x00
    CallAt(c, 0x0011D640, 0x004D7B05);  // 004D7B00 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004D7B05 lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, c.ebp);  // 004D7B09 mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x004D7B12);  // 004D7B0D call 0x0011D640
    c.edx = R32(c.esp + 0x10u);  // 004D7B12 mov edx, [esp+0x10]
    Push(c, c.edx);  // 004D7B16 push edx
    c.eax = c.esp + 0x30u;  // 004D7B17 lea eax, [esp+0x30]
    Push(c, c.eax);  // 004D7B1B push eax
    CallAt(c, R32(0x922AF0u), 0x004D7B22);  // 004D7B1C call [0x00922AF0]
    c.ecx = R32(c.eax);  // 004D7B22 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 004D7B24 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 004D7B28 mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 004D7B2B mov [esp+0x2C], edx
    c.edx = R32(0x921D88u);  // 004D7B2F mov edx, [0x00921D88]
    c.eax = R32(c.eax + 0x8u);  // 004D7B35 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x28u;  // 004D7B38 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004D7B3C push ecx
    Push(c, c.edx);  // 004D7B3D push edx
    W32(c.esp + 0x38u, c.eax);  // 004D7B3E mov [esp+0x38], eax
    CallAt(c, R32(0x9227F4u), 0x004D7B48);  // 004D7B42 call [0x009227F4]
    c.esp = c.esp + 0x10u;  // 004D7B48 add esp, 0x10
    Push(c, 0x7FF290u);  // 004D7B4B push 0x7FF290
    c.ecx = c.esp + 0x1Cu;  // 004D7B50 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004D7B59);  // 004D7B54 call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 004D7B59 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004D7B5D push eax
    W32(c.esp + 0x50u, 0x2u);  // 004D7B5E mov dword ptr [esp+0x50], 0x02
    CallAt(c, R32(0x922494u), 0x004D7B6C);  // 004D7B66 call [0x00922494]
    c.ecx = R32(0x921D6Cu);  // 004D7B6C mov ecx, [0x00921D6C]
    W32(c.ecx + 0x840u, c.eax);  // 004D7B72 mov [ecx+0x840], eax
    c.esp = c.esp + 0x4u;  // 004D7B78 add esp, 0x04
    c.ecx = c.esp + 0x18u;  // 004D7B7B lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, c.ebp);  // 004D7B7F mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x004D7B88);  // 004D7B83 call 0x0011D640
    Push(c, 0x7FF280u);  // 004D7B88 push 0x7FF280
    c.ecx = c.esp + 0x1Cu;  // 004D7B8D lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004D7B96);  // 004D7B91 call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 004D7B96 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004D7B9A push edx
    W32(c.esp + 0x50u, 0x3u);  // 004D7B9B mov dword ptr [esp+0x50], 0x03
    CallAt(c, R32(0x922494u), 0x004D7BA9);  // 004D7BA3 call [0x00922494]
    c.ecx = R32(0x921D6Cu);  // 004D7BA9 mov ecx, [0x00921D6C]
    W32(c.ecx + 0x8F0u, c.eax);  // 004D7BAF mov [ecx+0x8F0], eax
    c.esp = c.esp + 0x4u;  // 004D7BB5 add esp, 0x04
    c.ecx = c.esp + 0x18u;  // 004D7BB8 lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, c.ebp);  // 004D7BBC mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x004D7BC5);  // 004D7BC0 call 0x0011D640
    Push(c, 0x7FF270u);  // 004D7BC5 push 0x7FF270
    c.ecx = c.esp + 0x1Cu;  // 004D7BCA lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004D7BD3);  // 004D7BCE call 0x0011EB50
    W32(c.esp + 0x4Cu, 0x4u);  // 004D7BD3 mov dword ptr [esp+0x4C], 0x04
    c.edx = c.esp + 0x18u;  // 004D7BDB lea edx, [esp+0x18]
    Push(c, c.edx);  // 004D7BDF push edx
    CallAt(c, R32(0x922494u), 0x004D7BE6);  // 004D7BE0 call [0x00922494]
    c.ecx = R32(0x921D6Cu);  // 004D7BE6 mov ecx, [0x00921D6C]
    W32(c.ecx + 0x91Cu, c.eax);  // 004D7BEC mov [ecx+0x91C], eax
    c.esp = c.esp + 0x4u;  // 004D7BF2 add esp, 0x04
    c.ecx = c.esp + 0x18u;  // 004D7BF5 lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, c.ebp);  // 004D7BF9 mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x004D7C02);  // 004D7BFD call 0x0011D640
    c.edx = R32(0x921D6Cu);  // 004D7C02 mov edx, [0x00921D6C]
    c.eax = R32(c.edx + 0x840u);  // 004D7C08 mov eax, [edx+0x840]
    Push(c, c.eax);  // 004D7C0E push eax
    CallAt(c, 0x0011E780, 0x004D7C14);  // 004D7C0F call 0x0011E780
    c.ecx = R32(0x921D6Cu);  // 004D7C14 mov ecx, [0x00921D6C]
    c.edx = R32(c.ecx + 0x8F0u);  // 004D7C1A mov edx, [ecx+0x8F0]
    Push(c, c.edx);  // 004D7C20 push edx
    CallAt(c, 0x0011E780, 0x004D7C26);  // 004D7C21 call 0x0011E780
    c.eax = R32(0x921D6Cu);  // 004D7C26 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x91Cu);  // 004D7C2B mov ecx, [eax+0x91C]
    Push(c, c.ecx);  // 004D7C31 push ecx
    CallAt(c, 0x0011E780, 0x004D7C37);  // 004D7C32 call 0x0011E780
    Push(c, 0x7FF268u);  // 004D7C37 push 0x7FF268
    Push(c, 0x83C34Cu);  // 004D7C3C push 0x83C34C
    CallAt(c, R32(0x9222E4u), 0x004D7C47);  // 004D7C41 call [0x009222E4]
    c.ecx = R32(0x921D6Cu);  // 004D7C47 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x14u;  // 004D7C4D add esp, 0x14
    if (c.ecx != 0) {  // 004D7C52 jz 0x004D7C59
        c.ecx = c.ecx + 0x4u;  // 004D7C54 add ecx, 0x04
        goto loc_004D7C5B;  // 004D7C57 jmp 0x004D7C5B
    }
    c.ecx = 0u;  // 004D7C59 xor ecx, ecx
loc_004D7C5B:
    c.edx = R32(c.ecx);  // 004D7C5B mov edx, [ecx]
    Push(c, c.ecx);  // 004D7C5D push ecx
    c.eax = c.esp;  // 004D7C5E mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004D7C60 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 004D7C64 mov [eax], edx
    CallAt(c, 0x004C0310, 0x004D7C6B);  // 004D7C66 call 0x004C0310
    c.esp = c.esp + 0x4u;  // 004D7C6B add esp, 0x04
    Push(c, 0x82DD9Cu);  // 004D7C6E push 0x82DD9C
    c.ecx = c.esp + 0x1Cu;  // 004D7C73 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004D7C7C);  // 004D7C77 call 0x0011EB50
    Push(c, 0x0u);  // 004D7C7C push 0x00
    Push(c, 0x0u);  // 004D7C7E push 0x00
    Push(c, 0x0u);  // 004D7C80 push 0x00
    c.eax = c.esp + 0x24u;  // 004D7C82 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004D7C86 push 0xD786B4C
    Push(c, c.eax);  // 004D7C8B push eax
    W32(c.esp + 0x60u, 0x5u);  // 004D7C8C mov dword ptr [esp+0x60], 0x05
    CallAt(c, R32(0x9221C4u), 0x004D7C9A);  // 004D7C94 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004D7C9A add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 004D7C9D lea ecx, [esp+0x18]
    c.esi = c.eax;  // 004D7CA1 mov esi, eax
    W32(c.esp + 0x4Cu, c.ebp);  // 004D7CA3 mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x004D7CAC);  // 004D7CA7 call 0x0011D640
    Push(c, c.esi);  // 004D7CAC push esi
    CallAt(c, R32(0x922540u), 0x004D7CB3);  // 004D7CAD call [0x00922540]
    c.esp = c.esp + 0x4u;  // 004D7CB3 add esp, 0x04
    Push(c, 0x7FEC0Cu);  // 004D7CB6 push 0x7FEC0C
    c.ecx = c.esp + 0x20u;  // 004D7CBB lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004D7CC4);  // 004D7CBF call 0x0011EB50
    Push(c, 0x82DD9Cu);  // 004D7CC4 push 0x82DD9C
    c.ecx = c.esp + 0x18u;  // 004D7CC9 lea ecx, [esp+0x18]
    W32(c.esp + 0x50u, 0x6u);  // 004D7CCD mov dword ptr [esp+0x50], 0x06
    CallAt(c, 0x0011EB50, 0x004D7CDA);  // 004D7CD5 call 0x0011EB50
    SetLow8(c.ebx, 0x7u);  // 004D7CDA mov bl, 0x07
    Push(c, 0x7FEC00u);  // 004D7CDC push 0x7FEC00
    c.ecx = c.esp + 0x1Cu;  // 004D7CE1 lea ecx, [esp+0x1C]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 004D7CE5 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011EB50, 0x004D7CEE);  // 004D7CE9 call 0x0011EB50
    c.ecx = R32(c.esp + 0x10u);  // 004D7CEE mov ecx, [esp+0x10]
    c.xmm[0] = X86Xmm{};  // 004D7CF2 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x7FF264u));  // 004D7CF5 movss xmm1, dword ptr [0x007FF264]
    Push(c, c.ecx);  // 004D7CFD push ecx
    c.edx = c.esp + 0x3Cu;  // 004D7CFE lea edx, [esp+0x3C]
    Push(c, c.edx);  // 004D7D02 push edx
    W8(c.esp + 0x54u, uint8_t(0x8u));  // 004D7D03 mov byte ptr [esp+0x54], 0x08
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004D7D08 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 004D7D0E movss [esp+0x2C], xmm1
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004D7D14 movss [esp+0x30], xmm0
    CallAt(c, R32(0x922AF0u), 0x004D7D20);  // 004D7D1A call [0x00922AF0]
    c.ecx = R32(c.eax);  // 004D7D20 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 004D7D22 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 004D7D26 mov edx, [eax+0x04]
    Push(c, 0x0u);  // 004D7D29 push 0x00
    W32(c.esp + 0x3Cu, c.edx);  // 004D7D2B mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 004D7D2F mov eax, [eax+0x08]
    c.ecx = c.esp + 0x2Cu;  // 004D7D32 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 004D7D36 push ecx
    c.edx = c.esp + 0x3Cu;  // 004D7D37 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 004D7D3B push edx
    W32(c.esp + 0x48u, c.eax);  // 004D7D3C mov [esp+0x48], eax
    c.eax = c.esp + 0x30u;  // 004D7D40 lea eax, [esp+0x30]
    Push(c, c.eax);  // 004D7D44 push eax
    c.ecx = c.esp + 0x2Cu;  // 004D7D45 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 004D7D49 push ecx
    c.edx = c.esp + 0x34u;  // 004D7D4A lea edx, [esp+0x34]
    Push(c, c.edx);  // 004D7D4E push edx
    CallAt(c, R32(0x9222FCu), 0x004D7D55);  // 004D7D4F call [0x009222FC]
    c.esp = c.esp + 0x20u;  // 004D7D55 add esp, 0x20
    c.ecx = c.esp + 0x18u;  // 004D7D58 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 004D7D5C mov esi, eax
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 004D7D5E mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x004D7D67);  // 004D7D62 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004D7D67 lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t(0x6u));  // 004D7D6B mov byte ptr [esp+0x4C], 0x06
    CallAt(c, 0x0011D640, 0x004D7D75);  // 004D7D70 call 0x0011D640
    W32(c.esp + 0x4Cu, c.ebp);  // 004D7D75 mov [esp+0x4C], ebp
    c.ecx = c.esp + 0x1Cu;  // 004D7D79 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011D640, 0x004D7D82);  // 004D7D7D call 0x0011D640
    Push(c, 0xCu);  // 004D7D82 push 0x0C
    CallAt(c, R32(0x922928u), 0x004D7D8A);  // 004D7D84 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D7D8A add esp, 0x04
    if (c.eax != 0) {  // 004D7D8F jz 0x004D7DA3
        W32(c.eax, 0x7F5BA0u);  // 004D7D91 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1579D0u);  // 004D7D97 mov dword ptr [eax+0x04], 0x1579D0
        W32(c.eax + 0x8u, c.esi);  // 004D7D9E mov [eax+0x08], esi
        goto loc_004D7DA5;  // 004D7DA1 jmp 0x004D7DA5
    }
    c.eax = 0u;  // 004D7DA3 xor eax, eax
loc_004D7DA5:
    Push(c, 0x0u);  // 004D7DA5 push 0x00
    Push(c, c.eax);  // 004D7DA7 push eax
    Push(c, c.esi);  // 004D7DA8 push esi
    Push(c, 0x0u);  // 004D7DA9 push 0x00
    Push(c, 0x0u);  // 004D7DAB push 0x00
    Push(c, 0x0u);  // 004D7DAD push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D7DB5);  // 004D7DAF call [0x0092216C]
    c.eax = R32(0x921D6Cu);  // 004D7DB5 mov eax, [0x00921D6C]
    W32(c.eax + 0x6ECu, c.esi);  // 004D7DBA mov [eax+0x6EC], esi
    c.ecx = R32(0x921D6Cu);  // 004D7DC0 mov ecx, [0x00921D6C]
    c.eax = R32(c.ecx + 0x7F8u);  // 004D7DC6 mov eax, [ecx+0x7F8]
    Push(c, c.eax);  // 004D7DCC push eax
    Push(c, c.esi);  // 004D7DCD push esi
    CallAt(c, R32(0x92252Cu), 0x004D7DD4);  // 004D7DCE call [0x0092252C]
    c.eax = R32(0x921D6Cu);  // 004D7DD4 mov eax, [0x00921D6C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x920u)));  // 004D7DD9 mov cl, byte ptr [eax+0x920]
    c.esp = c.esp + 0x20u;  // 004D7DDF add esp, 0x20
    if ((c.ecx & 0xFF) != 0) {  // 004D7DE4 jz 0x004D7DF0
        CallAt(c, 0x004B8990, 0x004D7DEB);  // 004D7DE6 call 0x004B8990
        c.eax = R32(0x921D6Cu);  // 004D7DEB mov eax, [0x00921D6C]
    }
    c.esi = R32(c.eax + 0x7F8u);  // 004D7DF0 mov esi, [eax+0x7F8]
    Push(c, 0x10u);  // 004D7DF6 push 0x10
    c.edi = c.eax + 0x6ECu;  // 004D7DF8 lea edi, [eax+0x6EC]
    CallAt(c, R32(0x922928u), 0x004D7E04);  // 004D7DFE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D7E04 add esp, 0x04
    if (c.eax != 0) {  // 004D7E09 jz 0x004D7E22
        W32(c.eax, 0x7F4A28u);  // 004D7E0B mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x4BEA00u);  // 004D7E11 mov dword ptr [eax+0x04], 0x4BEA00
        W32(c.eax + 0x8u, c.esi);  // 004D7E18 mov [eax+0x08], esi
        c.edx = R32(c.edi);  // 004D7E1B mov edx, [edi]
        W32(c.eax + 0xCu, c.edx);  // 004D7E1D mov [eax+0x0C], edx
        goto loc_004D7E24;  // 004D7E20 jmp 0x004D7E24
    }
    c.eax = 0u;  // 004D7E22 xor eax, eax
loc_004D7E24:
    Push(c, 0x0u);  // 004D7E24 push 0x00
    Push(c, c.eax);  // 004D7E26 push eax
    Push(c, c.esi);  // 004D7E27 push esi
    Push(c, 0x0u);  // 004D7E28 push 0x00
    Push(c, 0x0u);  // 004D7E2A push 0x00
    Push(c, 0x0u);  // 004D7E2C push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D7E34);  // 004D7E2E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004D7E34 add esp, 0x18
    Push(c, 0x82DDA8u);  // 004D7E37 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004D7E3C lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004D7E45);  // 004D7E40 call 0x0011EB50
    c.ebx = 0x9u;  // 004D7E45 mov ebx, 0x09
    Push(c, 0x7FF254u);  // 004D7E4A push 0x7FF254
    c.ecx = c.esp + 0x20u;  // 004D7E4F lea ecx, [esp+0x20]
    W32(c.esp + 0x50u, c.ebx);  // 004D7E53 mov [esp+0x50], ebx
    CallAt(c, 0x0011EB50, 0x004D7E5C);  // 004D7E57 call 0x0011EB50
    Push(c, 0x0u);  // 004D7E5C push 0x00
    Push(c, 0x0u);  // 004D7E5E push 0x00
    c.eax = c.esp + 0x20u;  // 004D7E60 lea eax, [esp+0x20]
    Push(c, c.eax);  // 004D7E64 push eax
    c.ecx = c.esp + 0x28u;  // 004D7E65 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004D7E69 push ecx
    W8(c.esp + 0x5Cu, uint8_t(0xAu));  // 004D7E6A mov byte ptr [esp+0x5C], 0x0A
    CallAt(c, R32(0x9221D0u), 0x004D7E75);  // 004D7E6F call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004D7E75 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 004D7E78 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, c.eax);  // 004D7E7C mov [esp+0x10], eax
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 004D7E80 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x004D7E89);  // 004D7E84 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004D7E89 lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, c.ebp);  // 004D7E8D mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x004D7E96);  // 004D7E91 call 0x0011D640
    Push(c, 0x7FEAC0u);  // 004D7E96 push 0x7FEAC0
    c.ecx = c.esp + 0x20u;  // 004D7E9B lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004D7EA4);  // 004D7E9F call 0x0011EB50
    Push(c, 0x0u);  // 004D7EA4 push 0x00
    Push(c, 0x0u);  // 004D7EA6 push 0x00
    Push(c, 0x0u);  // 004D7EA8 push 0x00
    c.edx = c.esp + 0x28u;  // 004D7EAA lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 004D7EAE push 0xD786B4C
    Push(c, c.edx);  // 004D7EB3 push edx
    W32(c.esp + 0x60u, 0xBu);  // 004D7EB4 mov dword ptr [esp+0x60], 0x0B
    CallAt(c, R32(0x9221C4u), 0x004D7EC2);  // 004D7EBC call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004D7EC2 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 004D7EC5 lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 004D7EC9 mov esi, eax
    W32(c.esp + 0x4Cu, c.ebp);  // 004D7ECB mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x004D7ED4);  // 004D7ECF call 0x0011D640
    Push(c, c.esi);  // 004D7ED4 push esi
    CallAt(c, 0x0011DB20, 0x004D7EDA);  // 004D7ED5 call 0x0011DB20
    c.edi = c.eax;  // 004D7EDA mov edi, eax
    c.esp = c.esp + 0x4u;  // 004D7EDC add esp, 0x04
    if (c.edi == 0) {  // 004D7EE1 jnz 0x004D7EE8
        c.edi = 0x922E94u;  // 004D7EE3 mov edi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 004D7EE8 push 0xFD2768EA
    c.ecx = c.edi;  // 004D7EED mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004D7EF4);  // 004D7EEF call 0x0011DB70
    if (c.eax == 0) {  // 004D7EF6 jnz 0x004D7F05
        Push(c, c.ebp);  // 004D7EF8 push ebp
        Push(c, 0xFD2768EAu);  // 004D7EF9 push 0xFD2768EA
        c.ecx = c.edi;  // 004D7EFE mov ecx, edi
        CallAt(c, 0x0011EA10, 0x004D7F05);  // 004D7F00 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x10u);  // 004D7F05 mov ecx, [esp+0x10]
    c.edx = c.esp + 0x10u;  // 004D7F09 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004D7F0D push edx
    Push(c, c.esi);  // 004D7F0E push esi
    W32(c.eax, c.ecx);  // 004D7F0F mov [eax], ecx
    CallAt(c, R32(0x92287Cu), 0x004D7F17);  // 004D7F11 call [0x0092287C]
    Push(c, 0x10u);  // 004D7F17 push 0x10
    CallAt(c, R32(0x922928u), 0x004D7F1F);  // 004D7F19 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 004D7F1F add esp, 0x0C
    if (c.eax != 0) {  // 004D7F24 jz 0x004D7F3F
        W32(c.eax, 0x7F8F1Cu);  // 004D7F26 mov dword ptr [eax], 0x7F8F1C
        W32(c.eax + 0x4u, 0x4D61B0u);  // 004D7F2C mov dword ptr [eax+0x04], 0x4D61B0
        W32(c.eax + 0x8u, c.esi);  // 004D7F33 mov [eax+0x08], esi
        c.ecx = R32(c.esp + 0x10u);  // 004D7F36 mov ecx, [esp+0x10]
        W32(c.eax + 0xCu, c.ecx);  // 004D7F3A mov [eax+0x0C], ecx
        goto loc_004D7F41;  // 004D7F3D jmp 0x004D7F41
    }
    c.eax = 0u;  // 004D7F3F xor eax, eax
loc_004D7F41:
    Push(c, 0x0u);  // 004D7F41 push 0x00
    Push(c, c.eax);  // 004D7F43 push eax
    Push(c, c.esi);  // 004D7F44 push esi
    Push(c, 0x0u);  // 004D7F45 push 0x00
    Push(c, 0x0u);  // 004D7F47 push 0x00
    Push(c, 0x0u);  // 004D7F49 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D7F51);  // 004D7F4B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004D7F51 add esp, 0x18
    Push(c, 0x82DDA8u);  // 004D7F54 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004D7F59 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004D7F62);  // 004D7F5D call 0x0011EB50
    Push(c, 0x7FF244u);  // 004D7F62 push 0x7FF244
    c.ecx = c.esp + 0x20u;  // 004D7F67 lea ecx, [esp+0x20]
    W32(c.esp + 0x50u, 0xCu);  // 004D7F6B mov dword ptr [esp+0x50], 0x0C
    CallAt(c, 0x0011EB50, 0x004D7F78);  // 004D7F73 call 0x0011EB50
    Push(c, 0x0u);  // 004D7F78 push 0x00
    Push(c, 0x0u);  // 004D7F7A push 0x00
    c.edx = c.esp + 0x20u;  // 004D7F7C lea edx, [esp+0x20]
    Push(c, c.edx);  // 004D7F80 push edx
    c.eax = c.esp + 0x28u;  // 004D7F81 lea eax, [esp+0x28]
    Push(c, c.eax);  // 004D7F85 push eax
    W8(c.esp + 0x5Cu, uint8_t(0xDu));  // 004D7F86 mov byte ptr [esp+0x5C], 0x0D
    CallAt(c, R32(0x9221D0u), 0x004D7F91);  // 004D7F8B call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004D7F91 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 004D7F94 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, c.eax);  // 004D7F98 mov [esp+0x10], eax
    W8(c.esp + 0x4Cu, uint8_t(0xCu));  // 004D7F9C mov byte ptr [esp+0x4C], 0x0C
    CallAt(c, 0x0011D640, 0x004D7FA6);  // 004D7FA1 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004D7FA6 lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, c.ebp);  // 004D7FAA mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x004D7FB3);  // 004D7FAE call 0x0011D640
    Push(c, 0x7FF234u);  // 004D7FB3 push 0x7FF234
    c.ecx = c.esp + 0x20u;  // 004D7FB8 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004D7FC1);  // 004D7FBC call 0x0011EB50
    Push(c, 0x0u);  // 004D7FC1 push 0x00
    Push(c, 0x0u);  // 004D7FC3 push 0x00
    Push(c, 0x0u);  // 004D7FC5 push 0x00
    c.ecx = c.esp + 0x28u;  // 004D7FC7 lea ecx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 004D7FCB push 0xD786B4C
    Push(c, c.ecx);  // 004D7FD0 push ecx
    W32(c.esp + 0x60u, 0xEu);  // 004D7FD1 mov dword ptr [esp+0x60], 0x0E
    CallAt(c, R32(0x9221C4u), 0x004D7FDF);  // 004D7FD9 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004D7FDF add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 004D7FE2 lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 004D7FE6 mov esi, eax
    W32(c.esp + 0x4Cu, c.ebp);  // 004D7FE8 mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x004D7FF1);  // 004D7FEC call 0x0011D640
    Push(c, c.esi);  // 004D7FF1 push esi
    CallAt(c, 0x0011DB20, 0x004D7FF7);  // 004D7FF2 call 0x0011DB20
    c.edi = c.eax;  // 004D7FF7 mov edi, eax
    c.esp = c.esp + 0x4u;  // 004D7FF9 add esp, 0x04
    if (c.edi == 0) {  // 004D7FFE jnz 0x004D8005
        c.edi = 0x922E94u;  // 004D8000 mov edi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 004D8005 push 0xFD2768EA
    c.ecx = c.edi;  // 004D800A mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004D8011);  // 004D800C call 0x0011DB70
    if (c.eax == 0) {  // 004D8013 jnz 0x004D8022
        Push(c, c.ebp);  // 004D8015 push ebp
        Push(c, 0xFD2768EAu);  // 004D8016 push 0xFD2768EA
        c.ecx = c.edi;  // 004D801B mov ecx, edi
        CallAt(c, 0x0011EA10, 0x004D8022);  // 004D801D call 0x0011EA10
    }
    c.edx = R32(c.esp + 0x10u);  // 004D8022 mov edx, [esp+0x10]
    W32(c.eax, c.edx);  // 004D8026 mov [eax], edx
    c.eax = c.esp + 0x10u;  // 004D8028 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004D802C push eax
    Push(c, c.esi);  // 004D802D push esi
    CallAt(c, R32(0x92287Cu), 0x004D8034);  // 004D802E call [0x0092287C]
    Push(c, 0x10u);  // 004D8034 push 0x10
    CallAt(c, R32(0x922928u), 0x004D803C);  // 004D8036 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 004D803C add esp, 0x0C
    if (c.eax != 0) {  // 004D8041 jz 0x004D805C
        W32(c.eax, 0x7F8F1Cu);  // 004D8043 mov dword ptr [eax], 0x7F8F1C
        W32(c.eax + 0x4u, 0x4D61B0u);  // 004D8049 mov dword ptr [eax+0x04], 0x4D61B0
        W32(c.eax + 0x8u, c.esi);  // 004D8050 mov [eax+0x08], esi
        c.ecx = R32(c.esp + 0x10u);  // 004D8053 mov ecx, [esp+0x10]
        W32(c.eax + 0xCu, c.ecx);  // 004D8057 mov [eax+0x0C], ecx
        goto loc_004D805E;  // 004D805A jmp 0x004D805E
    }
    c.eax = 0u;  // 004D805C xor eax, eax
loc_004D805E:
    Push(c, 0x0u);  // 004D805E push 0x00
    Push(c, c.eax);  // 004D8060 push eax
    Push(c, c.esi);  // 004D8061 push esi
    Push(c, 0x0u);  // 004D8062 push 0x00
    Push(c, 0x0u);  // 004D8064 push 0x00
    Push(c, 0x0u);  // 004D8066 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D806E);  // 004D8068 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004D806E add esp, 0x18
    Push(c, 0x82DDA8u);  // 004D8071 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004D8076 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004D807F);  // 004D807A call 0x0011EB50
    c.ebx = 0xFu;  // 004D807F mov ebx, 0x0F
    Push(c, 0x7FF224u);  // 004D8084 push 0x7FF224
    c.ecx = c.esp + 0x20u;  // 004D8089 lea ecx, [esp+0x20]
    W32(c.esp + 0x50u, c.ebx);  // 004D808D mov [esp+0x50], ebx
    CallAt(c, 0x0011EB50, 0x004D8096);  // 004D8091 call 0x0011EB50
    Push(c, 0x0u);  // 004D8096 push 0x00
    Push(c, 0x0u);  // 004D8098 push 0x00
    c.edx = c.esp + 0x20u;  // 004D809A lea edx, [esp+0x20]
    Push(c, c.edx);  // 004D809E push edx
    c.eax = c.esp + 0x28u;  // 004D809F lea eax, [esp+0x28]
    Push(c, c.eax);  // 004D80A3 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x10u));  // 004D80A4 mov byte ptr [esp+0x5C], 0x10
    CallAt(c, R32(0x9221D0u), 0x004D80AF);  // 004D80A9 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004D80AF add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 004D80B2 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, c.eax);  // 004D80B6 mov [esp+0x10], eax
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 004D80BA mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x004D80C3);  // 004D80BE call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004D80C3 lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, c.ebp);  // 004D80C7 mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x004D80D0);  // 004D80CB call 0x0011D640
    Push(c, 0x7FF214u);  // 004D80D0 push 0x7FF214
    c.ecx = c.esp + 0x20u;  // 004D80D5 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004D80DE);  // 004D80D9 call 0x0011EB50
    Push(c, 0x0u);  // 004D80DE push 0x00
    Push(c, 0x0u);  // 004D80E0 push 0x00
    Push(c, 0x0u);  // 004D80E2 push 0x00
    c.ecx = c.esp + 0x28u;  // 004D80E4 lea ecx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 004D80E8 push 0xD786B4C
    Push(c, c.ecx);  // 004D80ED push ecx
    W32(c.esp + 0x60u, 0x11u);  // 004D80EE mov dword ptr [esp+0x60], 0x11
    CallAt(c, R32(0x9221C4u), 0x004D80FC);  // 004D80F6 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004D80FC add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 004D80FF lea ecx, [esp+0x1C]
    c.edi = c.eax;  // 004D8103 mov edi, eax
    W32(c.esp + 0x4Cu, c.ebp);  // 004D8105 mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x004D810E);  // 004D8109 call 0x0011D640
    Push(c, c.edi);  // 004D810E push edi
    CallAt(c, 0x0011DB20, 0x004D8114);  // 004D810F call 0x0011DB20
    c.esi = c.eax;  // 004D8114 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004D8116 add esp, 0x04
    if (c.esi == 0) {  // 004D811B jnz 0x004D8122
        c.esi = 0x922E94u;  // 004D811D mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 004D8122 push 0xFD2768EA
    c.ecx = c.esi;  // 004D8127 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004D812E);  // 004D8129 call 0x0011DB70
    if (c.eax == 0) {  // 004D8130 jnz 0x004D813F
        Push(c, c.ebp);  // 004D8132 push ebp
        Push(c, 0xFD2768EAu);  // 004D8133 push 0xFD2768EA
        c.ecx = c.esi;  // 004D8138 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004D813F);  // 004D813A call 0x0011EA10
    }
    c.edx = R32(c.esp + 0x10u);  // 004D813F mov edx, [esp+0x10]
    W32(c.eax, c.edx);  // 004D8143 mov [eax], edx
    c.eax = c.esp + 0x10u;  // 004D8145 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004D8149 push eax
    Push(c, c.edi);  // 004D814A push edi
    CallAt(c, R32(0x92287Cu), 0x004D8151);  // 004D814B call [0x0092287C]
    Push(c, 0x10u);  // 004D8151 push 0x10
    CallAt(c, R32(0x922928u), 0x004D8159);  // 004D8153 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 004D8159 add esp, 0x0C
    if (c.eax != 0) {  // 004D815E jz 0x004D8179
        W32(c.eax, 0x7F8F1Cu);  // 004D8160 mov dword ptr [eax], 0x7F8F1C
        W32(c.eax + 0x4u, 0x4D61B0u);  // 004D8166 mov dword ptr [eax+0x04], 0x4D61B0
        W32(c.eax + 0x8u, c.edi);  // 004D816D mov [eax+0x08], edi
        c.ecx = R32(c.esp + 0x10u);  // 004D8170 mov ecx, [esp+0x10]
        W32(c.eax + 0xCu, c.ecx);  // 004D8174 mov [eax+0x0C], ecx
        goto loc_004D817B;  // 004D8177 jmp 0x004D817B
    }
    c.eax = 0u;  // 004D8179 xor eax, eax
loc_004D817B:
    Push(c, 0x0u);  // 004D817B push 0x00
    Push(c, c.eax);  // 004D817D push eax
    Push(c, c.edi);  // 004D817E push edi
    Push(c, 0x0u);  // 004D817F push 0x00
    Push(c, 0x0u);  // 004D8181 push 0x00
    Push(c, 0x0u);  // 004D8183 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D818B);  // 004D8185 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004D818B add esp, 0x18
    CallAt(c, 0x004BBE80, 0x004D8193);  // 004D818E call 0x004BBE80
    c.ecx = R32(0x921D6Cu);  // 004D8193 mov ecx, [0x00921D6C]
    if (c.ecx != 0) {  // 004D819B jz 0x004D81A2
        c.ecx = c.ecx + 0x4u;  // 004D819D add ecx, 0x04
        goto loc_004D81A4;  // 004D81A0 jmp 0x004D81A4
    }
    c.ecx = 0u;  // 004D81A2 xor ecx, ecx
loc_004D81A4:
    c.edx = R32(c.ecx);  // 004D81A4 mov edx, [ecx]
    c.eax = 0xD06E3679u;  // 004D81A6 mov eax, 0xD06E3679
    Push(c, c.eax);  // 004D81AB push eax
    Push(c, c.ecx);  // 004D81AC push ecx
    c.eax = c.esp;  // 004D81AD mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004D81AF mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 004D81B3 mov [eax], edx
    CallAt(c, 0x0011E570, 0x004D81BA);  // 004D81B5 call 0x0011E570
    Push(c, 0x3F000000u);  // 004D81BA push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004D81C4);  // 004D81BF call 0x0011E4F0
    c.esi = R32(0x921D6Cu);  // 004D81C4 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D81CA mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D81D0 add esi, 0x90C
    c.esp = c.esp + 0xCu;  // 004D81D6 add esp, 0x0C
    if (int32_t(c.eax) == 0) {  // 004D81DB jnbe 0x004D81E8
        Push(c, 0x4u);  // 004D81DD push 0x04
        Push(c, 0x1u);  // 004D81DF push 0x01
        c.ecx = c.esi;  // 004D81E1 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D81E8);  // 004D81E3 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D81E8 mov esi, [esi]
    c.eax = R32(c.esi);  // 004D81EA mov eax, [esi]
    Push(c, c.eax);  // 004D81EC push eax
    CallAt(c, R32(0x922880u), 0x004D81F3);  // 004D81ED call [0x00922880]
    c.esi = R32(0x921D6Cu);  // 004D81F3 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D81F9 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D81FF add esi, 0x90C
    c.esp = c.esp + 0x4u;  // 004D8205 add esp, 0x04
    if (c.eax <= 0x1u) {  // 004D820B jnbe 0x004D8218
        Push(c, 0x5u);  // 004D820D push 0x05
        Push(c, 0x2u);  // 004D820F push 0x02
        c.ecx = c.esi;  // 004D8211 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D8218);  // 004D8213 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D8218 mov eax, [esi]
    c.ecx = R32(c.eax + 0x4u);  // 004D821A mov ecx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 004D821D add eax, 0x04
    Push(c, c.ecx);  // 004D8220 push ecx
    CallAt(c, R32(0x922880u), 0x004D8227);  // 004D8221 call [0x00922880]
    c.esi = R32(0x921D6Cu);  // 004D8227 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D822D mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D8233 add esi, 0x90C
    c.esp = c.esp + 0x4u;  // 004D8239 add esp, 0x04
    if (c.eax <= 0x2u) {  // 004D823F jnbe 0x004D824C
        Push(c, 0x6u);  // 004D8241 push 0x06
        Push(c, 0x3u);  // 004D8243 push 0x03
        c.ecx = c.esi;  // 004D8245 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D824C);  // 004D8247 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D824C mov eax, [esi]
    c.edx = R32(c.eax + 0x8u);  // 004D824E mov edx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 004D8251 add eax, 0x08
    Push(c, c.edx);  // 004D8254 push edx
    CallAt(c, R32(0x922880u), 0x004D825B);  // 004D8255 call [0x00922880]
    c.ecx = R32(c.esp + 0x48u);  // 004D825B mov ecx, [esp+0x48]
    c.esp = c.esp + 0x4u;  // 004D825F add esp, 0x04
    c.edi = Pop(c);  // 004D8262 pop edi
    c.esi = Pop(c);  // 004D8263 pop esi
    c.ebp = Pop(c);  // 004D8264 pop ebp
    W32(c.fs_base, c.ecx);  // 004D8265 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004D826C pop ebx
    c.esp = c.esp + 0x40u;  // 004D826D add esp, 0x40
    return Ret(c);  // 004D8270 ret
}

// BroLvl_tunisia_SkipToDropoff4_WaitTillLoop_4D8F70 (004D8F70): a piece of BroLvl_tunisia_SkipToDropoff4 (+0xB10); the texts event5_m13_attack, event5_justincase, targetname, m13_start_0, m1340, m13_event5, v_m13, tunisia_utility::CommendPlayer, stopthink; calls Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, BroLvl_tunisia_Event3TankWait, ScriptString_FromText, ScriptString_Release, ScrString_AppendInt, ScriptString_Copy, ScrField_h35ee66af, ScrField_script_accuracy, Scr_HashName, Scr_Wait, DynArray_Resize, ScriptKeyTable_SetArray, BroScr_AppendIfValidEnt, BroLvl_tunisia_Wait_GetEntArray, BroLvl_tunisia_Reinforcements, BroLvl_tunisia_NearestInArray, BroLvl_tunisia_Event5WaitHere; the script interface's 0x922188, 0x9221C4, 0x922214, 0x922540, 0x9221D0, 0x922AF0, 0x9222FC, 0x922C1C, 0x922B94, 0x92287C, 0x922928, 0x92216C, 0x922880, 0x9221BC, 0x9221A4, 0x922210; a loop; an SEH frame
void BroLvl_tunisia_SkipToDropoff4_WaitTillLoop_4D8F70(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004D8F70 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004D8F76 push 0xFFFFFFFF
    Push(c, 0x345643u);  // 004D8F78 push 0x345643
    Push(c, c.eax);  // 004D8F7D push eax
    c.eax = R32(0x921D6Cu);  // 004D8F7E mov eax, [0x00921D6C]
    W32(c.fs_base, c.esp);  // 004D8F83 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x5Cu;  // 004D8F8A sub esp, 0x5C
    Push(c, c.ebx);  // 004D8F8D push ebx
    Push(c, c.ebp);  // 004D8F8E push ebp
    Push(c, c.esi);  // 004D8F8F push esi
    Push(c, c.edi);  // 004D8F90 push edi
    c.edi = 0u;  // 004D8F91 xor edi, edi
    if (c.eax != c.edi) {  // 004D8F95 jz 0x004D8F9C
        c.eax = c.eax + 0x4u;  // 004D8F97 add eax, 0x04
        goto loc_004D8F9E;  // 004D8F9A jmp 0x004D8F9E
    }
    c.eax = 0u;  // 004D8F9C xor eax, eax
loc_004D8F9E:
    c.eax = R32(c.eax);  // 004D8F9E mov eax, [eax]
    Push(c, 0x6ABF3575u);  // 004D8FA0 push 0x6ABF3575
    Push(c, c.eax);  // 004D8FA5 push eax
    CallAt(c, R32(0x922188u), 0x004D8FAC);  // 004D8FA6 call [0x00922188]
    c.eax = R32(0x921D6Cu);  // 004D8FAC mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004D8FB1 add esp, 0x08
    if (c.eax != c.edi) {  // 004D8FB6 jz 0x004D8FBD
        c.ecx = c.eax + 0x4u;  // 004D8FB8 lea ecx, [eax+0x04]
        goto loc_004D8FBF;  // 004D8FBB jmp 0x004D8FBF
    }
    c.ecx = 0u;  // 004D8FBD xor ecx, ecx
loc_004D8FBF:
    c.eax = 0xCB47DCE3u;  // 004D8FBF mov eax, 0xCB47DCE3
    Push(c, c.eax);  // 004D8FC4 push eax
    Push(c, c.ecx);  // 004D8FC5 push ecx
    c.ecx = R32(c.ecx);  // 004D8FC6 mov ecx, [ecx]
    c.eax = c.esp;  // 004D8FC8 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004D8FCA mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 004D8FCE mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004D8FD5);  // 004D8FD0 call 0x0011E570
    c.edx = R32(0x921D6Cu);  // 004D8FD5 mov edx, [0x00921D6C]
    c.eax = R32(c.edx + 0x6ECu);  // 004D8FDB mov eax, [edx+0x6EC]
    Push(c, c.eax);  // 004D8FE1 push eax
    CallAt(c, 0x0011DB20, 0x004D8FE7);  // 004D8FE2 call 0x0011DB20
    c.esi = c.eax;  // 004D8FE7 mov esi, eax
    c.esp = c.esp + 0xCu;  // 004D8FE9 add esp, 0x0C
    if (c.esi == c.edi) {  // 004D8FEE jnz 0x004D8FF5
        c.esi = 0x922E94u;  // 004D8FF0 mov esi, 0x922E94
    }
    Push(c, 0xEFB05F93u);  // 004D8FF5 push 0xEFB05F93
    c.ecx = c.esi;  // 004D8FFA mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004D9001);  // 004D8FFC call 0x0011DB70
    if (c.eax == c.edi) {  // 004D9003 jnz 0x004D9024
        LoadSS(c, 0, R32(0x922EACu));  // 004D9005 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004D900D movss [esp+0x24], xmm0
        c.eax = R32(c.esp + 0x24u);  // 004D9013 mov eax, [esp+0x24]
        Push(c, c.eax);  // 004D9017 push eax
        Push(c, 0xEFB05F93u);  // 004D9018 push 0xEFB05F93
        c.ecx = c.esi;  // 004D901D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004D9024);  // 004D901F call 0x0011EA10
    }
    LoadSS(c, 0, R32(0x83EB24u));  // 004D9024 movss xmm0, dword ptr [0x0083EB24]
    W32(c.eax, c.xmm[0].u[0]);  // 004D902C movss [eax], xmm0
    CallAt(c, 0x004BC0C0, 0x004D9035);  // 004D9030 call 0x004BC0C0
    Push(c, 0x7FE3D4u);  // 004D9035 push 0x7FE3D4
    c.ecx = c.esp + 0x18u;  // 004D903A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004D9043);  // 004D903E call 0x0011EB50
    Push(c, 0x7FE348u);  // 004D9043 push 0x7FE348
    c.ecx = c.esp + 0x1Cu;  // 004D9048 lea ecx, [esp+0x1C]
    W32(c.esp + 0x78u, c.edi);  // 004D904C mov [esp+0x78], edi
    CallAt(c, 0x0011EB50, 0x004D9055);  // 004D9050 call 0x0011EB50
    Push(c, c.edi);  // 004D9055 push edi
    Push(c, c.edi);  // 004D9056 push edi
    Push(c, c.edi);  // 004D9057 push edi
    c.ecx = c.esp + 0x24u;  // 004D9058 lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004D905C push 0xD786B4C
    Push(c, c.ecx);  // 004D9061 push ecx
    W8(c.esp + 0x88u, uint8_t(0x1u));  // 004D9062 mov byte ptr [esp+0x88], 0x01
    CallAt(c, R32(0x9221C4u), 0x004D9070);  // 004D906A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004D9070 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 004D9073 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 004D9077 mov esi, eax
    W8(c.esp + 0x74u, uint8_t(0x0u));  // 004D9079 mov byte ptr [esp+0x74], 0x00
    CallAt(c, 0x0011D640, 0x004D9083);  // 004D907E call 0x0011D640
    Push(c, c.esi);  // 004D9083 push esi
    CallAt(c, R32(0x922214u), 0x004D908A);  // 004D9084 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004D908A add esp, 0x04
    if (c.eax != 0) {  // 004D908F jz 0x004D909B
        Push(c, c.esi);  // 004D9091 push esi
        CallAt(c, R32(0x922540u), 0x004D9098);  // 004D9092 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 004D9098 add esp, 0x04
    }
    W32(c.esp + 0x58u, c.edi);  // 004D909B mov [esp+0x58], edi
    W32(c.esp + 0x5Cu, c.edi);  // 004D909F mov [esp+0x5C], edi
    W32(c.esp + 0x60u, c.edi);  // 004D90A3 mov [esp+0x60], edi
    W32(c.esp + 0x64u, c.edi);  // 004D90A7 mov [esp+0x64], edi
    W32(c.esp + 0x68u, c.edi);  // 004D90AB mov [esp+0x68], edi
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 004D90AF mov dword ptr [esp+0x10], 0xFFFFFFFF
    c.esi = 0u;  // 004D90B7 xor esi, esi
    c.esp = c.esp;  // 004D90B9 lea esp, [esp]
loc_004D90C0:
    Push(c, 0x82DDA8u);  // 004D90C0 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004D90C5 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004D90CE);  // 004D90C9 call 0x0011EB50
    c.ebx = c.esi + 0x1u;  // 004D90CE lea ebx, [esi+0x01]
    Push(c, c.ebx);  // 004D90D1 push ebx
    c.edx = c.esp + 0x2Cu;  // 004D90D2 lea edx, [esp+0x2C]
    Push(c, 0x7FF358u);  // 004D90D6 push 0x7FF358
    Push(c, c.edx);  // 004D90DB push edx
    W8(c.esp + 0x80u, uint8_t(0x2u));  // 004D90DC mov byte ptr [esp+0x80], 0x02
    CallAt(c, 0x0011A7D0, 0x004D90E9);  // 004D90E4 call 0x0011A7D0
    Push(c, c.edi);  // 004D90E9 push edi
    Push(c, c.edi);  // 004D90EA push edi
    c.ecx = c.esp + 0x2Cu;  // 004D90EB lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 004D90EF push ecx
    Push(c, c.eax);  // 004D90F0 push eax
    W8(c.esp + 0x90u, uint8_t(0x3u));  // 004D90F1 mov byte ptr [esp+0x90], 0x03
    CallAt(c, R32(0x9221D0u), 0x004D90FF);  // 004D90F9 call [0x009221D0]
    c.esp = c.esp + 0x1Cu;  // 004D90FF add esp, 0x1C
    c.ecx = c.esp + 0x28u;  // 004D9102 lea ecx, [esp+0x28]
    W32(c.esp + 0x10u, c.eax);  // 004D9106 mov [esp+0x10], eax
    W8(c.esp + 0x74u, uint8_t(0x2u));  // 004D910A mov byte ptr [esp+0x74], 0x02
    CallAt(c, 0x0011D640, 0x004D9114);  // 004D910F call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004D9114 lea ecx, [esp+0x18]
    W8(c.esp + 0x74u, uint8_t(0x0u));  // 004D9118 mov byte ptr [esp+0x74], 0x00
    CallAt(c, 0x0011D640, 0x004D9122);  // 004D911D call 0x0011D640
    if (R32(c.esp + 0x10u) == 0xFFFFFFFFu) goto loc_004D92FC;  // 004D9127 jz 0x004D92FC
    Push(c, 0x7FECD8u);  // 004D912D push 0x7FECD8
    c.ecx = c.esp + 0x28u;  // 004D9132 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x004D913B);  // 004D9136 call 0x0011EB50
    Push(c, 0x7FF34Cu);  // 004D913B push 0x7FF34C
    c.ecx = c.esp + 0x24u;  // 004D9140 lea ecx, [esp+0x24]
    W8(c.esp + 0x78u, uint8_t(0x4u));  // 004D9144 mov byte ptr [esp+0x78], 0x04
    CallAt(c, 0x0011EB50, 0x004D914E);  // 004D9149 call 0x0011EB50
    Push(c, 0x7FECC0u);  // 004D914E push 0x7FECC0
    c.ecx = c.esp + 0x20u;  // 004D9153 lea ecx, [esp+0x20]
    W8(c.esp + 0x78u, uint8_t(0x5u));  // 004D9157 mov byte ptr [esp+0x78], 0x05
    CallAt(c, 0x0011EB50, 0x004D9161);  // 004D915C call 0x0011EB50
    c.edx = R32(c.esp + 0x10u);  // 004D9161 mov edx, [esp+0x10]
    c.xmm[0] = X86Xmm{};  // 004D9165 xorps xmm0, xmm0
    Push(c, c.edx);  // 004D9168 push edx
    c.eax = c.esp + 0x50u;  // 004D9169 lea eax, [esp+0x50]
    Push(c, c.eax);  // 004D916D push eax
    W8(c.esp + 0x7Cu, uint8_t(0x6u));  // 004D916E mov byte ptr [esp+0x7C], 0x06
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004D9173 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004D9179 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004D917F movss [esp+0x44], xmm0
    CallAt(c, R32(0x922AF0u), 0x004D918B);  // 004D9185 call [0x00922AF0]
    c.ecx = R32(c.eax);  // 004D918B mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 004D918D mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 004D9191 mov edx, [eax+0x04]
    Push(c, 0x0u);  // 004D9194 push 0x00
    W32(c.esp + 0x50u, c.edx);  // 004D9196 mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x8u);  // 004D919A mov eax, [eax+0x08]
    c.ecx = c.esp + 0x40u;  // 004D919D lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 004D91A1 push ecx
    c.edx = c.esp + 0x50u;  // 004D91A2 lea edx, [esp+0x50]
    Push(c, c.edx);  // 004D91A6 push edx
    W32(c.esp + 0x5Cu, c.eax);  // 004D91A7 mov [esp+0x5C], eax
    c.eax = c.esp + 0x38u;  // 004D91AB lea eax, [esp+0x38]
    Push(c, c.eax);  // 004D91AF push eax
    c.ecx = c.esp + 0x38u;  // 004D91B0 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 004D91B4 push ecx
    c.edx = c.esp + 0x38u;  // 004D91B5 lea edx, [esp+0x38]
    Push(c, c.edx);  // 004D91B9 push edx
    c.esi = c.esp + c.esi * 4 + 0x78u;  // 004D91BA lea esi, [esp+esi*4+0x78]
    CallAt(c, R32(0x9222FCu), 0x004D91C4);  // 004D91BE call [0x009222FC]
    c.esp = c.esp + 0x20u;  // 004D91C4 add esp, 0x20
    c.ecx = c.esp + 0x1Cu;  // 004D91C7 lea ecx, [esp+0x1C]
    W32(c.esi, c.eax);  // 004D91CB mov [esi], eax
    W8(c.esp + 0x74u, uint8_t(0x5u));  // 004D91CD mov byte ptr [esp+0x74], 0x05
    CallAt(c, 0x0011D640, 0x004D91D7);  // 004D91D2 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 004D91D7 lea ecx, [esp+0x20]
    W8(c.esp + 0x74u, uint8_t(0x4u));  // 004D91DB mov byte ptr [esp+0x74], 0x04
    CallAt(c, 0x0011D640, 0x004D91E5);  // 004D91E0 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 004D91E5 lea ecx, [esp+0x24]
    W8(c.esp + 0x74u, uint8_t(0x0u));  // 004D91E9 mov byte ptr [esp+0x74], 0x00
    CallAt(c, 0x0011D640, 0x004D91F3);  // 004D91EE call 0x0011D640
    Push(c, c.ecx);  // 004D91F3 push ecx
    c.eax = c.esp + 0x18u;  // 004D91F4 lea eax, [esp+0x18]
    c.ecx = c.esp;  // 004D91F8 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 004D91FA mov [esp+0x30], esp
    Push(c, c.eax);  // 004D91FE push eax
    CallAt(c, 0x0011D5E0, 0x004D9204);  // 004D91FF call 0x0011D5E0
    c.edi = R32(c.esi);  // 004D9204 mov edi, [esi]
    Push(c, c.edi);  // 004D9206 push edi
    CallAt(c, R32(0x922C1Cu), 0x004D920D);  // 004D9207 call [0x00922C1C]
    Push(c, 0x5DCu);  // 004D920D push 0x5DC
    Push(c, c.edi);  // 004D9212 push edi
    CallAt(c, R32(0x922B94u), 0x004D9219);  // 004D9213 call [0x00922B94]
    c.esp = c.esp + 0xCu;  // 004D9219 add esp, 0x0C
    c.eax = c.esp;  // 004D921C mov eax, esp
    c.ecx = c.edi;  // 004D921E mov ecx, edi
    W32(c.esp + 0x30u, c.esp);  // 004D9220 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 004D9224 mov [eax], ecx
    CallAt(c, 0x0012A9E0, 0x004D922B);  // 004D9226 call 0x0012A9E0
    LoadSS(c, 0, R32(0x83EB58u));  // 004D922B movss xmm0, dword ptr [0x0083EB58]
    c.edx = c.esp + 0x14u;  // 004D9233 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004D9237 push edx
    Push(c, c.edi);  // 004D9238 push edi
    W32(c.eax, c.xmm[0].u[0]);  // 004D9239 movss [eax], xmm0
    CallAt(c, R32(0x92287Cu), 0x004D9243);  // 004D923D call [0x0092287C]
    c.eax = c.edi;  // 004D9243 mov eax, edi
    Push(c, c.eax);  // 004D9245 push eax
    CallAt(c, 0x0011DB20, 0x004D924B);  // 004D9246 call 0x0011DB20
    c.ebp = c.eax;  // 004D924B mov ebp, eax
    c.esp = c.esp + 0x10u;  // 004D924D add esp, 0x10
    if (c.ebp == 0) {  // 004D9252 jnz 0x004D9259
        c.ebp = 0x922E94u;  // 004D9254 mov ebp, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 004D9259 push 0xFD2768EA
    c.ecx = c.ebp;  // 004D925E mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x004D9265);  // 004D9260 call 0x0011DB70
    if (c.eax == 0) {  // 004D9267 jnz 0x004D9277
        Push(c, 0xFFFFFFFFu);  // 004D9269 push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 004D926B push 0xFD2768EA
        c.ecx = c.ebp;  // 004D9270 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x004D9277);  // 004D9272 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x10u);  // 004D9277 mov ecx, [esp+0x10]
    c.ebp = R32(c.esi);  // 004D927B mov ebp, [esi]
    Push(c, 0xCu);  // 004D927D push 0x0C
    W32(c.eax, c.ecx);  // 004D927F mov [eax], ecx
    CallAt(c, R32(0x922928u), 0x004D9287);  // 004D9281 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D9287 add esp, 0x04
    if (c.eax != 0) {  // 004D928C jz 0x004D92A0
        W32(c.eax, 0x7F5BA0u);  // 004D928E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x166B70u);  // 004D9294 mov dword ptr [eax+0x04], 0x166B70
        W32(c.eax + 0x8u, c.ebp);  // 004D929B mov [eax+0x08], ebp
        goto loc_004D92A2;  // 004D929E jmp 0x004D92A2
    }
    c.eax = 0u;  // 004D92A0 xor eax, eax
loc_004D92A2:
    Push(c, 0x0u);  // 004D92A2 push 0x00
    Push(c, c.eax);  // 004D92A4 push eax
    Push(c, c.ebp);  // 004D92A5 push ebp
    Push(c, 0x0u);  // 004D92A6 push 0x00
    Push(c, 0x0u);  // 004D92A8 push 0x00
    Push(c, 0x0u);  // 004D92AA push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D92B2);  // 004D92AC call [0x0092216C]
    c.edx = R32(c.esi);  // 004D92B2 mov edx, [esi]
    c.esp = c.esp + 0x14u;  // 004D92B4 add esp, 0x14
    c.eax = c.esp;  // 004D92B7 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004D92B9 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 004D92BD mov [eax], edx
    CallAt(c, 0x00192770, 0x004D92C4);  // 004D92BF call 0x00192770
    LoadSS(c, 0, R32(0x83EBECu));  // 004D92C4 movss xmm0, dword ptr [0x0083EBEC]
    Push(c, c.edi);  // 004D92CC push edi
    W32(c.eax, c.xmm[0].u[0]);  // 004D92CD movss [eax], xmm0
    CallAt(c, R32(0x922880u), 0x004D92D7);  // 004D92D1 call [0x00922880]
    c.eax = c.esp + 0x38u;  // 004D92D7 lea eax, [esp+0x38]
    Push(c, 0x7FD610u);  // 004D92DB push 0x7FD610
    Push(c, c.eax);  // 004D92E0 push eax
    CallAt(c, 0x0011D890, 0x004D92E6);  // 004D92E1 call 0x0011D890
    c.eax = R32(c.eax);  // 004D92E6 mov eax, [eax]
    c.esi = R32(c.esi);  // 004D92E8 mov esi, [esi]
    Push(c, c.eax);  // 004D92EA push eax
    Push(c, 0x6730AE8u);  // 004D92EB push 0x6730AE8
    Push(c, c.esi);  // 004D92F0 push esi
    CallAt(c, R32(0x9221BCu), 0x004D92F7);  // 004D92F1 call [0x009221BC]
    c.esp = c.esp + 0x1Cu;  // 004D92F7 add esp, 0x1C
    c.edi = 0u;  // 004D92FA xor edi, edi
loc_004D92FC:
    c.eax = 0u;  // 004D92FC xor eax, eax
    c.esi = c.ebx;  // 004D92FE mov esi, ebx
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x5u)) ? 1u : 0u);  // 004D9303 setl al
    if (c.eax != c.edi) goto loc_004D90C0;  // 004D9308 jnz 0x004D90C0
    c.eax = R32(0x921D6Cu);  // 004D930E mov eax, [0x00921D6C]
    if (c.eax != c.edi) {  // 004D9315 jz 0x004D931C
        c.eax = c.eax + 0x4u;  // 004D9317 add eax, 0x04
        goto loc_004D931E;  // 004D931A jmp 0x004D931E
    }
    c.eax = 0u;  // 004D931C xor eax, eax
loc_004D931E:
    c.esi = R32(c.eax);  // 004D931E mov esi, [eax]
    Push(c, 0xCu);  // 004D9320 push 0x0C
    CallAt(c, R32(0x922928u), 0x004D9328);  // 004D9322 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D9328 add esp, 0x04
    if (c.eax != c.edi) {  // 004D932D jz 0x004D9341
        W32(c.eax, 0x7F5BA0u);  // 004D932F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4C1DC0u);  // 004D9335 mov dword ptr [eax+0x04], 0x4C1DC0
        W32(c.eax + 0x8u, c.esi);  // 004D933C mov [eax+0x08], esi
        goto loc_004D9343;  // 004D933F jmp 0x004D9343
    }
    c.eax = 0u;  // 004D9341 xor eax, eax
loc_004D9343:
    Push(c, c.edi);  // 004D9343 push edi
    Push(c, c.eax);  // 004D9344 push eax
    Push(c, c.esi);  // 004D9345 push esi
    Push(c, c.edi);  // 004D9346 push edi
    Push(c, c.edi);  // 004D9347 push edi
    Push(c, c.edi);  // 004D9348 push edi
    CallAt(c, R32(0x92216Cu), 0x004D934F);  // 004D9349 call [0x0092216C]
    Push(c, 0x40A00000u);  // 004D934F push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x004D9359);  // 004D9354 call 0x0011E4F0
    c.eax = R32(0x921D6Cu);  // 004D9359 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x1Cu;  // 004D935E add esp, 0x1C
    if (c.eax != c.edi) {  // 004D9363 jz 0x004D936A
        c.eax = c.eax + 0x4u;  // 004D9365 add eax, 0x04
        goto loc_004D936C;  // 004D9368 jmp 0x004D936C
    }
    c.eax = 0u;  // 004D936A xor eax, eax
loc_004D936C:
    c.eax = R32(c.eax);  // 004D936C mov eax, [eax]
    Push(c, 0xEB28455Bu);  // 004D936E push 0xEB28455B
    Push(c, c.eax);  // 004D9373 push eax
    CallAt(c, R32(0x9221A4u), 0x004D937A);  // 004D9374 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004D937A add esp, 0x08
    c.ebp = 0x4CED00u;  // 004D937D mov ebp, 0x4CED00
    c.ebx = 0x4CEFF0u;  // 004D9382 mov ebx, 0x4CEFF0
    goto loc_004D9390;  // 004D9387 jmp 0x004D9390
loc_004D9390:
    c.esi = R32(c.esp + c.edi * 4 + 0x58u);  // 004D9390 mov esi, [esp+edi*4+0x58]
    Push(c, 0xCu);  // 004D9394 push 0x0C
    CallAt(c, R32(0x922928u), 0x004D939C);  // 004D9396 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D939C add esp, 0x04
    if (c.eax != 0) {  // 004D93A1 jz 0x004D93B1
        W32(c.eax, 0x7F5BA0u);  // 004D93A3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 004D93A9 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 004D93AC mov [eax+0x08], esi
        goto loc_004D93B3;  // 004D93AF jmp 0x004D93B3
    }
    c.eax = 0u;  // 004D93B1 xor eax, eax
loc_004D93B3:
    Push(c, 0x0u);  // 004D93B3 push 0x00
    Push(c, c.eax);  // 004D93B5 push eax
    Push(c, c.esi);  // 004D93B6 push esi
    Push(c, 0x0u);  // 004D93B7 push 0x00
    Push(c, 0x0u);  // 004D93B9 push 0x00
    Push(c, 0x0u);  // 004D93BB push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D93C3);  // 004D93BD call [0x0092216C]
    c.esi = R32(c.esp + c.edi * 4 + 0x70u);  // 004D93C3 mov esi, [esp+edi*4+0x70]
    Push(c, 0xCu);  // 004D93C7 push 0x0C
    CallAt(c, R32(0x922928u), 0x004D93CF);  // 004D93C9 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 004D93CF add esp, 0x1C
    if (c.eax != 0) {  // 004D93D4 jz 0x004D93E4
        W32(c.eax, 0x7F5BA0u);  // 004D93D6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebx);  // 004D93DC mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 004D93DF mov [eax+0x08], esi
        goto loc_004D93E6;  // 004D93E2 jmp 0x004D93E6
    }
    c.eax = 0u;  // 004D93E4 xor eax, eax
loc_004D93E6:
    Push(c, 0x0u);  // 004D93E6 push 0x00
    Push(c, c.eax);  // 004D93E8 push eax
    Push(c, c.esi);  // 004D93E9 push esi
    Push(c, 0x0u);  // 004D93EA push 0x00
    Push(c, 0x0u);  // 004D93EC push 0x00
    Push(c, 0x0u);  // 004D93EE push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D93F6);  // 004D93F0 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004D93F6 add esp, 0x18
    c.edi = c.edi + 1u;  // 004D93F9 inc edi
    c.eax = 0u;  // 004D93FA xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(0x5u)) ? 1u : 0u);  // 004D93FF setl al
    if (c.eax != 0) goto loc_004D9390;  // 004D9404 jnz 0x004D9390
    Push(c, 0x3F800000u);  // 004D9406 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004D9410);  // 004D940B call 0x0011E4F0
    c.esi = R32(0x921D6Cu);  // 004D9410 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D9416 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D941C add esi, 0x90C
    c.ebp = 0u;  // 004D9422 xor ebp, ebp
    c.esp = c.esp + 0x4u;  // 004D9424 add esp, 0x04
    if (c.eax <= c.ebp) {  // 004D9429 jnbe 0x004D9436
        Push(c, 0x4u);  // 004D942B push 0x04
        Push(c, 0x1u);  // 004D942D push 0x01
        c.ecx = c.esi;  // 004D942F mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D9436);  // 004D9431 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D9436 mov esi, [esi]
    c.esi = R32(c.esi);  // 004D9438 mov esi, [esi]
    Push(c, c.esi);  // 004D943A push esi
    CallAt(c, R32(0x922210u), 0x004D9441);  // 004D943B call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004D9441 add esp, 0x04
    if (c.eax == 0) goto loc_004D94EC;  // 004D9446 jz 0x004D94EC
    c.edi = 0u;  // 004D944C xor edi, edi
    SetLow8(c.ebx, 0x7u);  // 004D944E mov bl, 0x07
loc_004D9450:
    Push(c, c.ecx);  // 004D9450 push ecx
    c.ecx = R32(c.esp + c.edi * 4 + 0x5Cu);  // 004D9451 mov ecx, [esp+edi*4+0x5C]
    c.eax = c.esp;  // 004D9455 mov eax, esp
    W32(c.eax, c.ecx);  // 004D9457 mov [eax], ecx
    c.esi = R32(0x921D6Cu);  // 004D9459 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D945F mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D9465 add esi, 0x90C
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x34u, c.esp);  // 004D946D mov [esp+0x34], esp
    if (ua <= ub) {  // 004D9471 jnbe 0x004D947E
        Push(c, 0x4u);  // 004D9473 push 0x04
        Push(c, 0x1u);  // 004D9475 push 0x01
        c.ecx = c.esi;  // 004D9477 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D947E);  // 004D9479 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D947E mov esi, [esi]
    c.esi = R32(c.esi);  // 004D9480 mov esi, [esi]
    Push(c, c.esi);  // 004D9482 push esi
    CallAt(c, 0x0011DB20, 0x004D9488);  // 004D9483 call 0x0011DB20
    c.esi = c.eax;  // 004D9488 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004D948A add esp, 0x04
    if (c.esi == c.ebp) {  // 004D948F jnz 0x004D9496
        c.esi = 0x922E94u;  // 004D9491 mov esi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004D9496 push 0xB527D7F6
    c.ecx = c.esi;  // 004D949B mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004D94A2);  // 004D949D call 0x0011DB70
    if (c.eax == c.ebp) {  // 004D94A4 jnz 0x004D94D0
        W32(c.esp + 0x44u, c.ebp);  // 004D94A6 mov [esp+0x44], ebp
        W32(c.esp + 0x48u, c.ebp);  // 004D94AA mov [esp+0x48], ebp
        W32(c.esp + 0x4Cu, c.ebp);  // 004D94AE mov [esp+0x4C], ebp
        c.edx = c.esp + 0x44u;  // 004D94B2 lea edx, [esp+0x44]
        Push(c, c.edx);  // 004D94B6 push edx
        Push(c, 0xB527D7F6u);  // 004D94B7 push 0xB527D7F6
        c.ecx = c.esi;  // 004D94BC mov ecx, esi
        W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 004D94BE mov byte ptr [esp+0x80], bl
        CallAt(c, 0x0045CC80, 0x004D94CA);  // 004D94C5 call 0x0045CC80
        W8(c.esp + 0x78u, uint8_t(0x0u));  // 004D94CA mov byte ptr [esp+0x78], 0x00
    }
    c.eax = R32(c.eax);  // 004D94D0 mov eax, [eax]
    Push(c, c.eax);  // 004D94D2 push eax
    CallAt(c, 0x001A8840, 0x004D94D8);  // 004D94D3 call 0x001A8840
    c.esp = c.esp + 0x8u;  // 004D94D8 add esp, 0x08
    c.edi = c.edi + 1u;  // 004D94DB inc edi
    c.eax = 0u;  // 004D94DC xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(0x5u)) ? 1u : 0u);  // 004D94E1 setl al
    if (c.eax != c.ebp) goto loc_004D9450;  // 004D94E6 jnz 0x004D9450
loc_004D94EC:
    c.esi = R32(0x921D6Cu);  // 004D94EC mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D94F2 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D94F8 add esi, 0x90C
    c.ebx = 0x1u;  // 004D94FE mov ebx, 0x01
    if (c.eax <= c.ebx) {  // 004D9505 jnbe 0x004D9512
        Push(c, 0x5u);  // 004D9507 push 0x05
        Push(c, 0x2u);  // 004D9509 push 0x02
        c.ecx = c.esi;  // 004D950B mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D9512);  // 004D950D call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D9512 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004D9514 add eax, 0x04
    c.eax = R32(c.eax);  // 004D9517 mov eax, [eax]
    Push(c, c.eax);  // 004D9519 push eax
    CallAt(c, R32(0x922210u), 0x004D9520);  // 004D951A call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004D9520 add esp, 0x04
    if (c.eax == 0) goto loc_004D95CF;  // 004D9525 jz 0x004D95CF
    c.edi = 0u;  // 004D952B xor edi, edi
    c.ecx = c.ecx;  // 004D952D lea ecx, [ecx]
loc_004D9530:
    Push(c, c.ecx);  // 004D9530 push ecx
    c.ecx = R32(c.esp + c.edi * 4 + 0x5Cu);  // 004D9531 mov ecx, [esp+edi*4+0x5C]
    c.eax = c.esp;  // 004D9535 mov eax, esp
    W32(c.eax, c.ecx);  // 004D9537 mov [eax], ecx
    c.esi = R32(0x921D6Cu);  // 004D9539 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D953F mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D9545 add esi, 0x90C
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, c.esp);  // 004D954D mov [esp+0x34], esp
    if (ua <= ub) {  // 004D9551 jnbe 0x004D955E
        Push(c, 0x5u);  // 004D9553 push 0x05
        Push(c, 0x2u);  // 004D9555 push 0x02
        c.ecx = c.esi;  // 004D9557 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D955E);  // 004D9559 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D955E mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004D9560 add eax, 0x04
    c.eax = R32(c.eax);  // 004D9563 mov eax, [eax]
    Push(c, c.eax);  // 004D9565 push eax
    CallAt(c, 0x0011DB20, 0x004D956B);  // 004D9566 call 0x0011DB20
    c.esi = c.eax;  // 004D956B mov esi, eax
    c.esp = c.esp + 0x4u;  // 004D956D add esp, 0x04
    if (c.esi == c.ebp) {  // 004D9572 jnz 0x004D9579
        c.esi = 0x922E94u;  // 004D9574 mov esi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004D9579 push 0xB527D7F6
    c.ecx = c.esi;  // 004D957E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004D9585);  // 004D9580 call 0x0011DB70
    if (c.eax == c.ebp) {  // 004D9587 jnz 0x004D95B3
        W32(c.esp + 0x44u, c.ebp);  // 004D9589 mov [esp+0x44], ebp
        W32(c.esp + 0x48u, c.ebp);  // 004D958D mov [esp+0x48], ebp
        W32(c.esp + 0x4Cu, c.ebp);  // 004D9591 mov [esp+0x4C], ebp
        c.edx = c.esp + 0x44u;  // 004D9595 lea edx, [esp+0x44]
        Push(c, c.edx);  // 004D9599 push edx
        Push(c, 0xB527D7F6u);  // 004D959A push 0xB527D7F6
        c.ecx = c.esi;  // 004D959F mov ecx, esi
        W8(c.esp + 0x80u, uint8_t(0x8u));  // 004D95A1 mov byte ptr [esp+0x80], 0x08
        CallAt(c, 0x0045CC80, 0x004D95AE);  // 004D95A9 call 0x0045CC80
        W8(c.esp + 0x78u, uint8_t(0x0u));  // 004D95AE mov byte ptr [esp+0x78], 0x00
    }
    c.eax = R32(c.eax);  // 004D95B3 mov eax, [eax]
    Push(c, c.eax);  // 004D95B5 push eax
    CallAt(c, 0x001A8840, 0x004D95BB);  // 004D95B6 call 0x001A8840
    c.esp = c.esp + 0x8u;  // 004D95BB add esp, 0x08
    c.edi = c.edi + 1u;  // 004D95BE inc edi
    c.eax = 0u;  // 004D95BF xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(0x5u)) ? 1u : 0u);  // 004D95C4 setl al
    if (c.eax != c.ebp) goto loc_004D9530;  // 004D95C9 jnz 0x004D9530
loc_004D95CF:
    c.esi = R32(0x921D6Cu);  // 004D95CF mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D95D5 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D95DB add esi, 0x90C
    if (c.eax <= 0x2u) {  // 004D95E4 jnbe 0x004D95F1
        Push(c, 0x6u);  // 004D95E6 push 0x06
        Push(c, 0x3u);  // 004D95E8 push 0x03
        c.ecx = c.esi;  // 004D95EA mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D95F1);  // 004D95EC call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D95F1 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 004D95F3 add eax, 0x08
    c.eax = R32(c.eax);  // 004D95F6 mov eax, [eax]
    Push(c, c.eax);  // 004D95F8 push eax
    CallAt(c, R32(0x922210u), 0x004D95FF);  // 004D95F9 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004D95FF add esp, 0x04
    if (c.eax == 0) goto loc_004D96AF;  // 004D9604 jz 0x004D96AF
    c.edi = 0u;  // 004D960A xor edi, edi
    SetLow8(c.ebx, 0x9u);  // 004D960C mov bl, 0x09
    c.edi = c.edi;  // 004D960E mov edi, edi
loc_004D9610:
    Push(c, c.ecx);  // 004D9610 push ecx
    c.ecx = R32(c.esp + c.edi * 4 + 0x5Cu);  // 004D9611 mov ecx, [esp+edi*4+0x5C]
    c.eax = c.esp;  // 004D9615 mov eax, esp
    W32(c.eax, c.ecx);  // 004D9617 mov [eax], ecx
    c.esi = R32(0x921D6Cu);  // 004D9619 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D961F mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D9625 add esi, 0x90C
    ua = c.eax; ub = 0x2u;
    W32(c.esp + 0x34u, c.esp);  // 004D962E mov [esp+0x34], esp
    if (ua <= ub) {  // 004D9632 jnbe 0x004D963F
        Push(c, 0x6u);  // 004D9634 push 0x06
        Push(c, 0x3u);  // 004D9636 push 0x03
        c.ecx = c.esi;  // 004D9638 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D963F);  // 004D963A call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D963F mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 004D9641 add eax, 0x08
    c.eax = R32(c.eax);  // 004D9644 mov eax, [eax]
    Push(c, c.eax);  // 004D9646 push eax
    CallAt(c, 0x0011DB20, 0x004D964C);  // 004D9647 call 0x0011DB20
    c.esi = c.eax;  // 004D964C mov esi, eax
    c.esp = c.esp + 0x4u;  // 004D964E add esp, 0x04
    if (c.esi == c.ebp) {  // 004D9653 jnz 0x004D965A
        c.esi = 0x922E94u;  // 004D9655 mov esi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004D965A push 0xB527D7F6
    c.ecx = c.esi;  // 004D965F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004D9666);  // 004D9661 call 0x0011DB70
    if (c.eax == c.ebp) {  // 004D9668 jnz 0x004D9693
        W32(c.esp + 0x44u, c.ebp);  // 004D966A mov [esp+0x44], ebp
        W32(c.esp + 0x48u, c.ebp);  // 004D966E mov [esp+0x48], ebp
        W32(c.esp + 0x4Cu, c.ebp);  // 004D9672 mov [esp+0x4C], ebp
        c.edx = c.esp + 0x44u;  // 004D9676 lea edx, [esp+0x44]
        Push(c, c.edx);  // 004D967A push edx
        Push(c, 0xB527D7F6u);  // 004D967B push 0xB527D7F6
        c.ecx = c.esi;  // 004D9680 mov ecx, esi
        W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 004D9682 mov byte ptr [esp+0x80], bl
        CallAt(c, 0x0045CC80, 0x004D968E);  // 004D9689 call 0x0045CC80
        W8(c.esp + 0x78u, uint8_t(0x0u));  // 004D968E mov byte ptr [esp+0x78], 0x00
    }
    c.eax = R32(c.eax);  // 004D9693 mov eax, [eax]
    Push(c, c.eax);  // 004D9695 push eax
    CallAt(c, 0x001A8840, 0x004D969B);  // 004D9696 call 0x001A8840
    c.esp = c.esp + 0x8u;  // 004D969B add esp, 0x08
    c.edi = c.edi + 1u;  // 004D969E inc edi
    c.eax = 0u;  // 004D969F xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(0x5u)) ? 1u : 0u);  // 004D96A4 setl al
    if (c.eax != c.ebp) goto loc_004D9610;  // 004D96A9 jnz 0x004D9610
loc_004D96AF:
    Push(c, c.ecx);  // 004D96AF push ecx
    c.edx = c.esp + 0x18u;  // 004D96B0 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 004D96B4 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 004D96B6 mov [esp+0x34], esp
    Push(c, c.edx);  // 004D96BA push edx
    CallAt(c, 0x0011D5E0, 0x004D96C0);  // 004D96BB call 0x0011D5E0
    CallAt(c, 0x004C6F10, 0x004D96C5);  // 004D96C0 call 0x004C6F10
    c.esp = c.esp + 0x4u;  // 004D96C5 add esp, 0x04
    CallAt(c, 0x004D8280, 0x004D96CD);  // 004D96C8 call 0x004D8280
    c.eax = R32(0x921D6Cu);  // 004D96CD mov eax, [0x00921D6C]
    if (c.eax != c.ebp) {  // 004D96D4 jz 0x004D96DB
        c.eax = c.eax + 0x4u;  // 004D96D6 add eax, 0x04
        goto loc_004D96DD;  // 004D96D9 jmp 0x004D96DD
    }
    c.eax = 0u;  // 004D96DB xor eax, eax
loc_004D96DD:
    c.esi = R32(c.eax);  // 004D96DD mov esi, [eax]
    Push(c, 0xCu);  // 004D96DF push 0x0C
    CallAt(c, R32(0x922928u), 0x004D96E7);  // 004D96E1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D96E7 add esp, 0x04
    if (c.eax != c.ebp) {  // 004D96EC jz 0x004D9700
        W32(c.eax, 0x7F5BA0u);  // 004D96EE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4C8B40u);  // 004D96F4 mov dword ptr [eax+0x04], 0x4C8B40
        W32(c.eax + 0x8u, c.esi);  // 004D96FB mov [eax+0x08], esi
        goto loc_004D9702;  // 004D96FE jmp 0x004D9702
    }
    c.eax = 0u;  // 004D9700 xor eax, eax
loc_004D9702:
    Push(c, c.ebp);  // 004D9702 push ebp
    Push(c, c.eax);  // 004D9703 push eax
    Push(c, c.esi);  // 004D9704 push esi
    Push(c, c.ebp);  // 004D9705 push ebp
    Push(c, c.ebp);  // 004D9706 push ebp
    Push(c, c.ebp);  // 004D9707 push ebp
    CallAt(c, R32(0x92216Cu), 0x004D970E);  // 004D9708 call [0x0092216C]
    CallAt(c, 0x004C2170, 0x004D9713);  // 004D970E call 0x004C2170
    c.eax = R32(0x921D6Cu);  // 004D9713 mov eax, [0x00921D6C]
    c.eax = R32(c.eax + 0x6ECu);  // 004D9718 mov eax, [eax+0x6EC]
    Push(c, c.eax);  // 004D971E push eax
    CallAt(c, 0x0011DB20, 0x004D9724);  // 004D971F call 0x0011DB20
    c.esi = c.eax;  // 004D9724 mov esi, eax
    c.esp = c.esp + 0x1Cu;  // 004D9726 add esp, 0x1C
    if (c.esi == c.ebp) {  // 004D972B jnz 0x004D9732
        c.esi = 0x922E94u;  // 004D972D mov esi, 0x922E94
    }
    Push(c, 0xEFB05F93u);  // 004D9732 push 0xEFB05F93
    c.ecx = c.esi;  // 004D9737 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004D973E);  // 004D9739 call 0x0011DB70
    if (c.eax == c.ebp) {  // 004D9740 jnz 0x004D9761
        LoadSS(c, 0, R32(0x922EACu));  // 004D9742 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004D974A movss [esp+0x28], xmm0
        c.ecx = R32(c.esp + 0x28u);  // 004D9750 mov ecx, [esp+0x28]
        Push(c, c.ecx);  // 004D9754 push ecx
        Push(c, 0xEFB05F93u);  // 004D9755 push 0xEFB05F93
        c.ecx = c.esi;  // 004D975A mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004D9761);  // 004D975C call 0x0011EA10
    }
    c.xmm[0] = X86Xmm{};  // 004D9761 xorps xmm0, xmm0
    W32(c.eax, c.xmm[0].u[0]);  // 004D9764 movss [eax], xmm0
    c.eax = R32(0x921D6Cu);  // 004D9768 mov eax, [0x00921D6C]
    if (c.eax != c.ebp) {  // 004D976F jz 0x004D9776
        c.eax = c.eax + 0x4u;  // 004D9771 add eax, 0x04
        goto loc_004D9778;  // 004D9774 jmp 0x004D9778
    }
    c.eax = 0u;  // 004D9776 xor eax, eax
loc_004D9778:
    c.eax = R32(c.eax);  // 004D9778 mov eax, [eax]
    Push(c, 0xC6B57A8Cu);  // 004D977A push 0xC6B57A8C
    Push(c, c.eax);  // 004D977F push eax
    CallAt(c, R32(0x9221A4u), 0x004D9786);  // 004D9780 call [0x009221A4]
    c.edx = R32(0x921D6Cu);  // 004D9786 mov edx, [0x00921D6C]
    W8(c.edx + 0x84Au, uint8_t(0x1u));  // 004D978C mov byte ptr [edx+0x84A], 0x01
    c.esi = R32(0x921D6Cu);  // 004D9793 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D9799 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D979F add esi, 0x90C
    c.esp = c.esp + 0x8u;  // 004D97A5 add esp, 0x08
    if (c.eax <= c.ebp) {  // 004D97AA jnbe 0x004D97B7
        Push(c, 0x4u);  // 004D97AC push 0x04
        Push(c, 0x1u);  // 004D97AE push 0x01
        c.ecx = c.esi;  // 004D97B0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D97B7);  // 004D97B2 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D97B7 mov esi, [esi]
    c.eax = c.esp + 0x30u;  // 004D97B9 lea eax, [esp+0x30]
    Push(c, 0x7FDFA0u);  // 004D97BD push 0x7FDFA0
    Push(c, c.eax);  // 004D97C2 push eax
    CallAt(c, 0x0011D890, 0x004D97C8);  // 004D97C3 call 0x0011D890
    c.eax = R32(c.eax);  // 004D97C8 mov eax, [eax]
    c.ecx = R32(c.esi);  // 004D97CA mov ecx, [esi]
    Push(c, c.eax);  // 004D97CC push eax
    Push(c, c.ecx);  // 004D97CD push ecx
    CallAt(c, R32(0x9221A4u), 0x004D97D4);  // 004D97CE call [0x009221A4]
    c.esi = R32(0x921D6Cu);  // 004D97D4 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D97DA mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D97E0 add esi, 0x90C
    c.ebx = 0x1u;  // 004D97E6 mov ebx, 0x01
    c.esp = c.esp + 0x10u;  // 004D97EB add esp, 0x10
    if (c.eax <= c.ebx) {  // 004D97F0 jnbe 0x004D97FD
        Push(c, 0x5u);  // 004D97F2 push 0x05
        Push(c, 0x2u);  // 004D97F4 push 0x02
        c.ecx = c.esi;  // 004D97F6 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D97FD);  // 004D97F8 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D97FD mov esi, [esi]
    c.ecx = c.esp + 0x30u;  // 004D97FF lea ecx, [esp+0x30]
    Push(c, 0x7FDFA0u);  // 004D9803 push 0x7FDFA0
    Push(c, c.ecx);  // 004D9808 push ecx
    c.esi = c.esi + 0x4u;  // 004D9809 add esi, 0x04
    CallAt(c, 0x0011D890, 0x004D9811);  // 004D980C call 0x0011D890
    c.eax = R32(c.eax);  // 004D9811 mov eax, [eax]
    c.esi = R32(c.esi);  // 004D9813 mov esi, [esi]
    Push(c, c.eax);  // 004D9815 push eax
    Push(c, c.esi);  // 004D9816 push esi
    CallAt(c, R32(0x9221A4u), 0x004D981D);  // 004D9817 call [0x009221A4]
    c.esi = R32(0x921D6Cu);  // 004D981D mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D9823 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D9829 add esi, 0x90C
    c.esp = c.esp + 0x10u;  // 004D982F add esp, 0x10
    if (c.eax <= 0x2u) {  // 004D9835 jnbe 0x004D9842
        Push(c, 0x6u);  // 004D9837 push 0x06
        Push(c, 0x3u);  // 004D9839 push 0x03
        c.ecx = c.esi;  // 004D983B mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D9842);  // 004D983D call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D9842 mov esi, [esi]
    c.edx = c.esp + 0x30u;  // 004D9844 lea edx, [esp+0x30]
    Push(c, 0x7FDFA0u);  // 004D9848 push 0x7FDFA0
    Push(c, c.edx);  // 004D984D push edx
    c.esi = c.esi + 0x8u;  // 004D984E add esi, 0x08
    CallAt(c, 0x0011D890, 0x004D9856);  // 004D9851 call 0x0011D890
    c.eax = R32(c.eax);  // 004D9856 mov eax, [eax]
    c.esi = R32(c.esi);  // 004D9858 mov esi, [esi]
    Push(c, c.eax);  // 004D985A push eax
    Push(c, c.esi);  // 004D985B push esi
    CallAt(c, R32(0x9221A4u), 0x004D9862);  // 004D985C call [0x009221A4]
    c.esi = R32(0x921D6Cu);  // 004D9862 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D9868 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D986E add esi, 0x90C
    c.esp = c.esp + 0x10u;  // 004D9874 add esp, 0x10
    if (c.eax <= c.ebp) {  // 004D9879 jnbe 0x004D9885
        Push(c, 0x4u);  // 004D987B push 0x04
        Push(c, c.ebx);  // 004D987D push ebx
        c.ecx = c.esi;  // 004D987E mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D9885);  // 004D9880 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D9885 mov esi, [esi]
    c.esi = R32(c.esi);  // 004D9887 mov esi, [esi]
    Push(c, 0xCu);  // 004D9889 push 0x0C
    CallAt(c, R32(0x922928u), 0x004D9891);  // 004D988B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D9891 add esp, 0x04
    ua = c.eax; ub = c.ebp;
    c.edi = 0x4B77A0u;  // 004D9896 mov edi, 0x4B77A0
    if (ua != ub) {  // 004D989B jz 0x004D98AB
        W32(c.eax, 0x7F5BA0u);  // 004D989D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 004D98A3 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 004D98A6 mov [eax+0x08], esi
        goto loc_004D98AD;  // 004D98A9 jmp 0x004D98AD
    }
    c.eax = 0u;  // 004D98AB xor eax, eax
loc_004D98AD:
    Push(c, c.ebp);  // 004D98AD push ebp
    Push(c, c.eax);  // 004D98AE push eax
    Push(c, c.esi);  // 004D98AF push esi
    Push(c, c.ebp);  // 004D98B0 push ebp
    Push(c, c.ebp);  // 004D98B1 push ebp
    Push(c, c.ebp);  // 004D98B2 push ebp
    CallAt(c, R32(0x92216Cu), 0x004D98B9);  // 004D98B3 call [0x0092216C]
    c.esi = R32(0x921D6Cu);  // 004D98B9 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D98BF mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D98C5 add esi, 0x90C
    c.esp = c.esp + 0x18u;  // 004D98CB add esp, 0x18
    if (c.eax <= c.ebx) {  // 004D98D0 jnbe 0x004D98DD
        Push(c, 0x5u);  // 004D98D2 push 0x05
        Push(c, 0x2u);  // 004D98D4 push 0x02
        c.ecx = c.esi;  // 004D98D6 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D98DD);  // 004D98D8 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D98DD mov eax, [esi]
    c.esi = R32(c.eax + 0x4u);  // 004D98DF mov esi, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 004D98E2 add eax, 0x04
    Push(c, 0xCu);  // 004D98E5 push 0x0C
    CallAt(c, R32(0x922928u), 0x004D98ED);  // 004D98E7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D98ED add esp, 0x04
    if (c.eax != c.ebp) {  // 004D98F2 jz 0x004D9902
        W32(c.eax, 0x7F5BA0u);  // 004D98F4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 004D98FA mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 004D98FD mov [eax+0x08], esi
        goto loc_004D9904;  // 004D9900 jmp 0x004D9904
    }
    c.eax = 0u;  // 004D9902 xor eax, eax
loc_004D9904:
    Push(c, c.ebp);  // 004D9904 push ebp
    Push(c, c.eax);  // 004D9905 push eax
    Push(c, c.esi);  // 004D9906 push esi
    Push(c, c.ebp);  // 004D9907 push ebp
    Push(c, c.ebp);  // 004D9908 push ebp
    Push(c, c.ebp);  // 004D9909 push ebp
    CallAt(c, R32(0x92216Cu), 0x004D9910);  // 004D990A call [0x0092216C]
    c.esi = R32(0x921D6Cu);  // 004D9910 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D9916 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D991C add esi, 0x90C
    c.esp = c.esp + 0x18u;  // 004D9922 add esp, 0x18
    if (c.eax <= 0x2u) {  // 004D9928 jnbe 0x004D9935
        Push(c, 0x6u);  // 004D992A push 0x06
        Push(c, 0x3u);  // 004D992C push 0x03
        c.ecx = c.esi;  // 004D992E mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D9935);  // 004D9930 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D9935 mov eax, [esi]
    c.esi = R32(c.eax + 0x8u);  // 004D9937 mov esi, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 004D993A add eax, 0x08
    Push(c, 0xCu);  // 004D993D push 0x0C
    CallAt(c, R32(0x922928u), 0x004D9945);  // 004D993F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D9945 add esp, 0x04
    if (c.eax != c.ebp) {  // 004D994A jz 0x004D995A
        W32(c.eax, 0x7F5BA0u);  // 004D994C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 004D9952 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 004D9955 mov [eax+0x08], esi
        goto loc_004D995C;  // 004D9958 jmp 0x004D995C
    }
    c.eax = 0u;  // 004D995A xor eax, eax
loc_004D995C:
    Push(c, c.ebp);  // 004D995C push ebp
    Push(c, c.eax);  // 004D995D push eax
    Push(c, c.esi);  // 004D995E push esi
    Push(c, c.ebp);  // 004D995F push ebp
    Push(c, c.ebp);  // 004D9960 push ebp
    Push(c, c.ebp);  // 004D9961 push ebp
    CallAt(c, R32(0x92216Cu), 0x004D9968);  // 004D9962 call [0x0092216C]
    Push(c, 0x3FC00000u);  // 004D9968 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x004D9972);  // 004D996D call 0x0011E4F0
    c.eax = R32(0x921D6Cu);  // 004D9972 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x1Cu;  // 004D9977 add esp, 0x1C
    if (c.eax != c.ebp) {  // 004D997C jz 0x004D9983
        c.eax = c.eax + 0x4u;  // 004D997E add eax, 0x04
        goto loc_004D9985;  // 004D9981 jmp 0x004D9985
    }
    c.eax = 0u;  // 004D9983 xor eax, eax
loc_004D9985:
    c.eax = R32(c.eax);  // 004D9985 mov eax, [eax]
    Push(c, 0x5A6E5B2Fu);  // 004D9987 push 0x5A6E5B2F
    Push(c, c.eax);  // 004D998C push eax
    CallAt(c, R32(0x9221A4u), 0x004D9993);  // 004D998D call [0x009221A4]
    Push(c, 0x3FC00000u);  // 004D9993 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x004D999D);  // 004D9998 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 004D999D add esp, 0x0C
    CallAt(c, 0x004CDCF0, 0x004D99A5);  // 004D99A0 call 0x004CDCF0
    c.ecx = c.esp + 0x14u;  // 004D99A5 lea ecx, [esp+0x14]
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 004D99A9 mov dword ptr [esp+0x74], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004D99B6);  // 004D99B1 call 0x0011D640
    c.ecx = R32(c.esp + 0x6Cu);  // 004D99B6 mov ecx, [esp+0x6C]
    c.edi = Pop(c);  // 004D99BA pop edi
    c.esi = Pop(c);  // 004D99BB pop esi
    c.ebp = Pop(c);  // 004D99BC pop ebp
    W32(c.fs_base, c.ecx);  // 004D99BD mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004D99C4 pop ebx
    c.esp = c.esp + 0x68u;  // 004D99C5 add esp, 0x68
    return Ret(c);  // 004D99C8 ret
}

// BroLvl_tunisia_SkipToDropoff4_WaitLoop_4D9389 (004D9389): a piece of BroLvl_tunisia_SkipToDropoff4 (+0xF29); the texts stopthink; calls Scr_Wait, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, BroScr_AppendIfValidEnt, ScriptString_Copy, BroLvl_tunisia_Wait_GetEntArray, BroLvl_tunisia_Reinforcements, BroLvl_tunisia_NearestInArray, KeyTable_Set, Scr_HashName, BroLvl_tunisia_Event5WaitHere, ScriptString_Release; the script interface's 0x922928, 0x92216C, 0x922210, 0x9221A4; a loop
void BroLvl_tunisia_SkipToDropoff4_WaitLoop_4D9389(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 004D9389 lea esp, [esp]
loc_004D9390:
    c.esi = R32(c.esp + c.edi * 4 + 0x58u);  // 004D9390 mov esi, [esp+edi*4+0x58]
    Push(c, 0xCu);  // 004D9394 push 0x0C
    CallAt(c, R32(0x922928u), 0x004D939C);  // 004D9396 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D939C add esp, 0x04
    if (c.eax != 0) {  // 004D93A1 jz 0x004D93B1
        W32(c.eax, 0x7F5BA0u);  // 004D93A3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 004D93A9 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 004D93AC mov [eax+0x08], esi
        goto loc_004D93B3;  // 004D93AF jmp 0x004D93B3
    }
    c.eax = 0u;  // 004D93B1 xor eax, eax
loc_004D93B3:
    Push(c, 0x0u);  // 004D93B3 push 0x00
    Push(c, c.eax);  // 004D93B5 push eax
    Push(c, c.esi);  // 004D93B6 push esi
    Push(c, 0x0u);  // 004D93B7 push 0x00
    Push(c, 0x0u);  // 004D93B9 push 0x00
    Push(c, 0x0u);  // 004D93BB push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D93C3);  // 004D93BD call [0x0092216C]
    c.esi = R32(c.esp + c.edi * 4 + 0x70u);  // 004D93C3 mov esi, [esp+edi*4+0x70]
    Push(c, 0xCu);  // 004D93C7 push 0x0C
    CallAt(c, R32(0x922928u), 0x004D93CF);  // 004D93C9 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 004D93CF add esp, 0x1C
    if (c.eax != 0) {  // 004D93D4 jz 0x004D93E4
        W32(c.eax, 0x7F5BA0u);  // 004D93D6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebx);  // 004D93DC mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 004D93DF mov [eax+0x08], esi
        goto loc_004D93E6;  // 004D93E2 jmp 0x004D93E6
    }
    c.eax = 0u;  // 004D93E4 xor eax, eax
loc_004D93E6:
    Push(c, 0x0u);  // 004D93E6 push 0x00
    Push(c, c.eax);  // 004D93E8 push eax
    Push(c, c.esi);  // 004D93E9 push esi
    Push(c, 0x0u);  // 004D93EA push 0x00
    Push(c, 0x0u);  // 004D93EC push 0x00
    Push(c, 0x0u);  // 004D93EE push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D93F6);  // 004D93F0 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004D93F6 add esp, 0x18
    c.edi = c.edi + 1u;  // 004D93F9 inc edi
    c.eax = 0u;  // 004D93FA xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(0x5u)) ? 1u : 0u);  // 004D93FF setl al
    if (c.eax != 0) goto loc_004D9390;  // 004D9404 jnz 0x004D9390
    Push(c, 0x3F800000u);  // 004D9406 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004D9410);  // 004D940B call 0x0011E4F0
    c.esi = R32(0x921D6Cu);  // 004D9410 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D9416 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D941C add esi, 0x90C
    c.ebp = 0u;  // 004D9422 xor ebp, ebp
    c.esp = c.esp + 0x4u;  // 004D9424 add esp, 0x04
    if (c.eax <= c.ebp) {  // 004D9429 jnbe 0x004D9436
        Push(c, 0x4u);  // 004D942B push 0x04
        Push(c, 0x1u);  // 004D942D push 0x01
        c.ecx = c.esi;  // 004D942F mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D9436);  // 004D9431 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D9436 mov esi, [esi]
    c.esi = R32(c.esi);  // 004D9438 mov esi, [esi]
    Push(c, c.esi);  // 004D943A push esi
    CallAt(c, R32(0x922210u), 0x004D9441);  // 004D943B call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004D9441 add esp, 0x04
    if (c.eax == 0) goto loc_004D94EC;  // 004D9446 jz 0x004D94EC
    c.edi = 0u;  // 004D944C xor edi, edi
    SetLow8(c.ebx, 0x7u);  // 004D944E mov bl, 0x07
loc_004D9450:
    Push(c, c.ecx);  // 004D9450 push ecx
    c.ecx = R32(c.esp + c.edi * 4 + 0x5Cu);  // 004D9451 mov ecx, [esp+edi*4+0x5C]
    c.eax = c.esp;  // 004D9455 mov eax, esp
    W32(c.eax, c.ecx);  // 004D9457 mov [eax], ecx
    c.esi = R32(0x921D6Cu);  // 004D9459 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D945F mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D9465 add esi, 0x90C
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x34u, c.esp);  // 004D946D mov [esp+0x34], esp
    if (ua <= ub) {  // 004D9471 jnbe 0x004D947E
        Push(c, 0x4u);  // 004D9473 push 0x04
        Push(c, 0x1u);  // 004D9475 push 0x01
        c.ecx = c.esi;  // 004D9477 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D947E);  // 004D9479 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D947E mov esi, [esi]
    c.esi = R32(c.esi);  // 004D9480 mov esi, [esi]
    Push(c, c.esi);  // 004D9482 push esi
    CallAt(c, 0x0011DB20, 0x004D9488);  // 004D9483 call 0x0011DB20
    c.esi = c.eax;  // 004D9488 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004D948A add esp, 0x04
    if (c.esi == c.ebp) {  // 004D948F jnz 0x004D9496
        c.esi = 0x922E94u;  // 004D9491 mov esi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004D9496 push 0xB527D7F6
    c.ecx = c.esi;  // 004D949B mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004D94A2);  // 004D949D call 0x0011DB70
    if (c.eax == c.ebp) {  // 004D94A4 jnz 0x004D94D0
        W32(c.esp + 0x44u, c.ebp);  // 004D94A6 mov [esp+0x44], ebp
        W32(c.esp + 0x48u, c.ebp);  // 004D94AA mov [esp+0x48], ebp
        W32(c.esp + 0x4Cu, c.ebp);  // 004D94AE mov [esp+0x4C], ebp
        c.edx = c.esp + 0x44u;  // 004D94B2 lea edx, [esp+0x44]
        Push(c, c.edx);  // 004D94B6 push edx
        Push(c, 0xB527D7F6u);  // 004D94B7 push 0xB527D7F6
        c.ecx = c.esi;  // 004D94BC mov ecx, esi
        W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 004D94BE mov byte ptr [esp+0x80], bl
        CallAt(c, 0x0045CC80, 0x004D94CA);  // 004D94C5 call 0x0045CC80
        W8(c.esp + 0x78u, uint8_t(0x0u));  // 004D94CA mov byte ptr [esp+0x78], 0x00
    }
    c.eax = R32(c.eax);  // 004D94D0 mov eax, [eax]
    Push(c, c.eax);  // 004D94D2 push eax
    CallAt(c, 0x001A8840, 0x004D94D8);  // 004D94D3 call 0x001A8840
    c.esp = c.esp + 0x8u;  // 004D94D8 add esp, 0x08
    c.edi = c.edi + 1u;  // 004D94DB inc edi
    c.eax = 0u;  // 004D94DC xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(0x5u)) ? 1u : 0u);  // 004D94E1 setl al
    if (c.eax != c.ebp) goto loc_004D9450;  // 004D94E6 jnz 0x004D9450
loc_004D94EC:
    c.esi = R32(0x921D6Cu);  // 004D94EC mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D94F2 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D94F8 add esi, 0x90C
    c.ebx = 0x1u;  // 004D94FE mov ebx, 0x01
    if (c.eax <= c.ebx) {  // 004D9505 jnbe 0x004D9512
        Push(c, 0x5u);  // 004D9507 push 0x05
        Push(c, 0x2u);  // 004D9509 push 0x02
        c.ecx = c.esi;  // 004D950B mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D9512);  // 004D950D call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D9512 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004D9514 add eax, 0x04
    c.eax = R32(c.eax);  // 004D9517 mov eax, [eax]
    Push(c, c.eax);  // 004D9519 push eax
    CallAt(c, R32(0x922210u), 0x004D9520);  // 004D951A call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004D9520 add esp, 0x04
    if (c.eax == 0) goto loc_004D95CF;  // 004D9525 jz 0x004D95CF
    c.edi = 0u;  // 004D952B xor edi, edi
    c.ecx = c.ecx;  // 004D952D lea ecx, [ecx]
loc_004D9530:
    Push(c, c.ecx);  // 004D9530 push ecx
    c.ecx = R32(c.esp + c.edi * 4 + 0x5Cu);  // 004D9531 mov ecx, [esp+edi*4+0x5C]
    c.eax = c.esp;  // 004D9535 mov eax, esp
    W32(c.eax, c.ecx);  // 004D9537 mov [eax], ecx
    c.esi = R32(0x921D6Cu);  // 004D9539 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D953F mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D9545 add esi, 0x90C
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, c.esp);  // 004D954D mov [esp+0x34], esp
    if (ua <= ub) {  // 004D9551 jnbe 0x004D955E
        Push(c, 0x5u);  // 004D9553 push 0x05
        Push(c, 0x2u);  // 004D9555 push 0x02
        c.ecx = c.esi;  // 004D9557 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D955E);  // 004D9559 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D955E mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004D9560 add eax, 0x04
    c.eax = R32(c.eax);  // 004D9563 mov eax, [eax]
    Push(c, c.eax);  // 004D9565 push eax
    CallAt(c, 0x0011DB20, 0x004D956B);  // 004D9566 call 0x0011DB20
    c.esi = c.eax;  // 004D956B mov esi, eax
    c.esp = c.esp + 0x4u;  // 004D956D add esp, 0x04
    if (c.esi == c.ebp) {  // 004D9572 jnz 0x004D9579
        c.esi = 0x922E94u;  // 004D9574 mov esi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004D9579 push 0xB527D7F6
    c.ecx = c.esi;  // 004D957E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004D9585);  // 004D9580 call 0x0011DB70
    if (c.eax == c.ebp) {  // 004D9587 jnz 0x004D95B3
        W32(c.esp + 0x44u, c.ebp);  // 004D9589 mov [esp+0x44], ebp
        W32(c.esp + 0x48u, c.ebp);  // 004D958D mov [esp+0x48], ebp
        W32(c.esp + 0x4Cu, c.ebp);  // 004D9591 mov [esp+0x4C], ebp
        c.edx = c.esp + 0x44u;  // 004D9595 lea edx, [esp+0x44]
        Push(c, c.edx);  // 004D9599 push edx
        Push(c, 0xB527D7F6u);  // 004D959A push 0xB527D7F6
        c.ecx = c.esi;  // 004D959F mov ecx, esi
        W8(c.esp + 0x80u, uint8_t(0x8u));  // 004D95A1 mov byte ptr [esp+0x80], 0x08
        CallAt(c, 0x0045CC80, 0x004D95AE);  // 004D95A9 call 0x0045CC80
        W8(c.esp + 0x78u, uint8_t(0x0u));  // 004D95AE mov byte ptr [esp+0x78], 0x00
    }
    c.eax = R32(c.eax);  // 004D95B3 mov eax, [eax]
    Push(c, c.eax);  // 004D95B5 push eax
    CallAt(c, 0x001A8840, 0x004D95BB);  // 004D95B6 call 0x001A8840
    c.esp = c.esp + 0x8u;  // 004D95BB add esp, 0x08
    c.edi = c.edi + 1u;  // 004D95BE inc edi
    c.eax = 0u;  // 004D95BF xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(0x5u)) ? 1u : 0u);  // 004D95C4 setl al
    if (c.eax != c.ebp) goto loc_004D9530;  // 004D95C9 jnz 0x004D9530
loc_004D95CF:
    c.esi = R32(0x921D6Cu);  // 004D95CF mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D95D5 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D95DB add esi, 0x90C
    if (c.eax <= 0x2u) {  // 004D95E4 jnbe 0x004D95F1
        Push(c, 0x6u);  // 004D95E6 push 0x06
        Push(c, 0x3u);  // 004D95E8 push 0x03
        c.ecx = c.esi;  // 004D95EA mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D95F1);  // 004D95EC call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D95F1 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 004D95F3 add eax, 0x08
    c.eax = R32(c.eax);  // 004D95F6 mov eax, [eax]
    Push(c, c.eax);  // 004D95F8 push eax
    CallAt(c, R32(0x922210u), 0x004D95FF);  // 004D95F9 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004D95FF add esp, 0x04
    if (c.eax == 0) goto loc_004D96AF;  // 004D9604 jz 0x004D96AF
    c.edi = 0u;  // 004D960A xor edi, edi
    SetLow8(c.ebx, 0x9u);  // 004D960C mov bl, 0x09
    c.edi = c.edi;  // 004D960E mov edi, edi
loc_004D9610:
    Push(c, c.ecx);  // 004D9610 push ecx
    c.ecx = R32(c.esp + c.edi * 4 + 0x5Cu);  // 004D9611 mov ecx, [esp+edi*4+0x5C]
    c.eax = c.esp;  // 004D9615 mov eax, esp
    W32(c.eax, c.ecx);  // 004D9617 mov [eax], ecx
    c.esi = R32(0x921D6Cu);  // 004D9619 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D961F mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D9625 add esi, 0x90C
    ua = c.eax; ub = 0x2u;
    W32(c.esp + 0x34u, c.esp);  // 004D962E mov [esp+0x34], esp
    if (ua <= ub) {  // 004D9632 jnbe 0x004D963F
        Push(c, 0x6u);  // 004D9634 push 0x06
        Push(c, 0x3u);  // 004D9636 push 0x03
        c.ecx = c.esi;  // 004D9638 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D963F);  // 004D963A call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D963F mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 004D9641 add eax, 0x08
    c.eax = R32(c.eax);  // 004D9644 mov eax, [eax]
    Push(c, c.eax);  // 004D9646 push eax
    CallAt(c, 0x0011DB20, 0x004D964C);  // 004D9647 call 0x0011DB20
    c.esi = c.eax;  // 004D964C mov esi, eax
    c.esp = c.esp + 0x4u;  // 004D964E add esp, 0x04
    if (c.esi == c.ebp) {  // 004D9653 jnz 0x004D965A
        c.esi = 0x922E94u;  // 004D9655 mov esi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004D965A push 0xB527D7F6
    c.ecx = c.esi;  // 004D965F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004D9666);  // 004D9661 call 0x0011DB70
    if (c.eax == c.ebp) {  // 004D9668 jnz 0x004D9693
        W32(c.esp + 0x44u, c.ebp);  // 004D966A mov [esp+0x44], ebp
        W32(c.esp + 0x48u, c.ebp);  // 004D966E mov [esp+0x48], ebp
        W32(c.esp + 0x4Cu, c.ebp);  // 004D9672 mov [esp+0x4C], ebp
        c.edx = c.esp + 0x44u;  // 004D9676 lea edx, [esp+0x44]
        Push(c, c.edx);  // 004D967A push edx
        Push(c, 0xB527D7F6u);  // 004D967B push 0xB527D7F6
        c.ecx = c.esi;  // 004D9680 mov ecx, esi
        W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 004D9682 mov byte ptr [esp+0x80], bl
        CallAt(c, 0x0045CC80, 0x004D968E);  // 004D9689 call 0x0045CC80
        W8(c.esp + 0x78u, uint8_t(0x0u));  // 004D968E mov byte ptr [esp+0x78], 0x00
    }
    c.eax = R32(c.eax);  // 004D9693 mov eax, [eax]
    Push(c, c.eax);  // 004D9695 push eax
    CallAt(c, 0x001A8840, 0x004D969B);  // 004D9696 call 0x001A8840
    c.esp = c.esp + 0x8u;  // 004D969B add esp, 0x08
    c.edi = c.edi + 1u;  // 004D969E inc edi
    c.eax = 0u;  // 004D969F xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(0x5u)) ? 1u : 0u);  // 004D96A4 setl al
    if (c.eax != c.ebp) goto loc_004D9610;  // 004D96A9 jnz 0x004D9610
loc_004D96AF:
    Push(c, c.ecx);  // 004D96AF push ecx
    c.edx = c.esp + 0x18u;  // 004D96B0 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 004D96B4 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 004D96B6 mov [esp+0x34], esp
    Push(c, c.edx);  // 004D96BA push edx
    CallAt(c, 0x0011D5E0, 0x004D96C0);  // 004D96BB call 0x0011D5E0
    CallAt(c, 0x004C6F10, 0x004D96C5);  // 004D96C0 call 0x004C6F10
    c.esp = c.esp + 0x4u;  // 004D96C5 add esp, 0x04
    CallAt(c, 0x004D8280, 0x004D96CD);  // 004D96C8 call 0x004D8280
    c.eax = R32(0x921D6Cu);  // 004D96CD mov eax, [0x00921D6C]
    if (c.eax != c.ebp) {  // 004D96D4 jz 0x004D96DB
        c.eax = c.eax + 0x4u;  // 004D96D6 add eax, 0x04
        goto loc_004D96DD;  // 004D96D9 jmp 0x004D96DD
    }
    c.eax = 0u;  // 004D96DB xor eax, eax
loc_004D96DD:
    c.esi = R32(c.eax);  // 004D96DD mov esi, [eax]
    Push(c, 0xCu);  // 004D96DF push 0x0C
    CallAt(c, R32(0x922928u), 0x004D96E7);  // 004D96E1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D96E7 add esp, 0x04
    if (c.eax != c.ebp) {  // 004D96EC jz 0x004D9700
        W32(c.eax, 0x7F5BA0u);  // 004D96EE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4C8B40u);  // 004D96F4 mov dword ptr [eax+0x04], 0x4C8B40
        W32(c.eax + 0x8u, c.esi);  // 004D96FB mov [eax+0x08], esi
        goto loc_004D9702;  // 004D96FE jmp 0x004D9702
    }
    c.eax = 0u;  // 004D9700 xor eax, eax
loc_004D9702:
    Push(c, c.ebp);  // 004D9702 push ebp
    Push(c, c.eax);  // 004D9703 push eax
    Push(c, c.esi);  // 004D9704 push esi
    Push(c, c.ebp);  // 004D9705 push ebp
    Push(c, c.ebp);  // 004D9706 push ebp
    Push(c, c.ebp);  // 004D9707 push ebp
    CallAt(c, R32(0x92216Cu), 0x004D970E);  // 004D9708 call [0x0092216C]
    CallAt(c, 0x004C2170, 0x004D9713);  // 004D970E call 0x004C2170
    c.eax = R32(0x921D6Cu);  // 004D9713 mov eax, [0x00921D6C]
    c.eax = R32(c.eax + 0x6ECu);  // 004D9718 mov eax, [eax+0x6EC]
    Push(c, c.eax);  // 004D971E push eax
    CallAt(c, 0x0011DB20, 0x004D9724);  // 004D971F call 0x0011DB20
    c.esi = c.eax;  // 004D9724 mov esi, eax
    c.esp = c.esp + 0x1Cu;  // 004D9726 add esp, 0x1C
    if (c.esi == c.ebp) {  // 004D972B jnz 0x004D9732
        c.esi = 0x922E94u;  // 004D972D mov esi, 0x922E94
    }
    Push(c, 0xEFB05F93u);  // 004D9732 push 0xEFB05F93
    c.ecx = c.esi;  // 004D9737 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004D973E);  // 004D9739 call 0x0011DB70
    if (c.eax == c.ebp) {  // 004D9740 jnz 0x004D9761
        LoadSS(c, 0, R32(0x922EACu));  // 004D9742 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004D974A movss [esp+0x28], xmm0
        c.ecx = R32(c.esp + 0x28u);  // 004D9750 mov ecx, [esp+0x28]
        Push(c, c.ecx);  // 004D9754 push ecx
        Push(c, 0xEFB05F93u);  // 004D9755 push 0xEFB05F93
        c.ecx = c.esi;  // 004D975A mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004D9761);  // 004D975C call 0x0011EA10
    }
    c.xmm[0] = X86Xmm{};  // 004D9761 xorps xmm0, xmm0
    W32(c.eax, c.xmm[0].u[0]);  // 004D9764 movss [eax], xmm0
    c.eax = R32(0x921D6Cu);  // 004D9768 mov eax, [0x00921D6C]
    if (c.eax != c.ebp) {  // 004D976F jz 0x004D9776
        c.eax = c.eax + 0x4u;  // 004D9771 add eax, 0x04
        goto loc_004D9778;  // 004D9774 jmp 0x004D9778
    }
    c.eax = 0u;  // 004D9776 xor eax, eax
loc_004D9778:
    c.eax = R32(c.eax);  // 004D9778 mov eax, [eax]
    Push(c, 0xC6B57A8Cu);  // 004D977A push 0xC6B57A8C
    Push(c, c.eax);  // 004D977F push eax
    CallAt(c, R32(0x9221A4u), 0x004D9786);  // 004D9780 call [0x009221A4]
    c.edx = R32(0x921D6Cu);  // 004D9786 mov edx, [0x00921D6C]
    W8(c.edx + 0x84Au, uint8_t(0x1u));  // 004D978C mov byte ptr [edx+0x84A], 0x01
    c.esi = R32(0x921D6Cu);  // 004D9793 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D9799 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D979F add esi, 0x90C
    c.esp = c.esp + 0x8u;  // 004D97A5 add esp, 0x08
    if (c.eax <= c.ebp) {  // 004D97AA jnbe 0x004D97B7
        Push(c, 0x4u);  // 004D97AC push 0x04
        Push(c, 0x1u);  // 004D97AE push 0x01
        c.ecx = c.esi;  // 004D97B0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D97B7);  // 004D97B2 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D97B7 mov esi, [esi]
    c.eax = c.esp + 0x30u;  // 004D97B9 lea eax, [esp+0x30]
    Push(c, 0x7FDFA0u);  // 004D97BD push 0x7FDFA0
    Push(c, c.eax);  // 004D97C2 push eax
    CallAt(c, 0x0011D890, 0x004D97C8);  // 004D97C3 call 0x0011D890
    c.eax = R32(c.eax);  // 004D97C8 mov eax, [eax]
    c.ecx = R32(c.esi);  // 004D97CA mov ecx, [esi]
    Push(c, c.eax);  // 004D97CC push eax
    Push(c, c.ecx);  // 004D97CD push ecx
    CallAt(c, R32(0x9221A4u), 0x004D97D4);  // 004D97CE call [0x009221A4]
    c.esi = R32(0x921D6Cu);  // 004D97D4 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D97DA mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D97E0 add esi, 0x90C
    c.ebx = 0x1u;  // 004D97E6 mov ebx, 0x01
    c.esp = c.esp + 0x10u;  // 004D97EB add esp, 0x10
    if (c.eax <= c.ebx) {  // 004D97F0 jnbe 0x004D97FD
        Push(c, 0x5u);  // 004D97F2 push 0x05
        Push(c, 0x2u);  // 004D97F4 push 0x02
        c.ecx = c.esi;  // 004D97F6 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D97FD);  // 004D97F8 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D97FD mov esi, [esi]
    c.ecx = c.esp + 0x30u;  // 004D97FF lea ecx, [esp+0x30]
    Push(c, 0x7FDFA0u);  // 004D9803 push 0x7FDFA0
    Push(c, c.ecx);  // 004D9808 push ecx
    c.esi = c.esi + 0x4u;  // 004D9809 add esi, 0x04
    CallAt(c, 0x0011D890, 0x004D9811);  // 004D980C call 0x0011D890
    c.eax = R32(c.eax);  // 004D9811 mov eax, [eax]
    c.esi = R32(c.esi);  // 004D9813 mov esi, [esi]
    Push(c, c.eax);  // 004D9815 push eax
    Push(c, c.esi);  // 004D9816 push esi
    CallAt(c, R32(0x9221A4u), 0x004D981D);  // 004D9817 call [0x009221A4]
    c.esi = R32(0x921D6Cu);  // 004D981D mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D9823 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D9829 add esi, 0x90C
    c.esp = c.esp + 0x10u;  // 004D982F add esp, 0x10
    if (c.eax <= 0x2u) {  // 004D9835 jnbe 0x004D9842
        Push(c, 0x6u);  // 004D9837 push 0x06
        Push(c, 0x3u);  // 004D9839 push 0x03
        c.ecx = c.esi;  // 004D983B mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D9842);  // 004D983D call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D9842 mov esi, [esi]
    c.edx = c.esp + 0x30u;  // 004D9844 lea edx, [esp+0x30]
    Push(c, 0x7FDFA0u);  // 004D9848 push 0x7FDFA0
    Push(c, c.edx);  // 004D984D push edx
    c.esi = c.esi + 0x8u;  // 004D984E add esi, 0x08
    CallAt(c, 0x0011D890, 0x004D9856);  // 004D9851 call 0x0011D890
    c.eax = R32(c.eax);  // 004D9856 mov eax, [eax]
    c.esi = R32(c.esi);  // 004D9858 mov esi, [esi]
    Push(c, c.eax);  // 004D985A push eax
    Push(c, c.esi);  // 004D985B push esi
    CallAt(c, R32(0x9221A4u), 0x004D9862);  // 004D985C call [0x009221A4]
    c.esi = R32(0x921D6Cu);  // 004D9862 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D9868 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D986E add esi, 0x90C
    c.esp = c.esp + 0x10u;  // 004D9874 add esp, 0x10
    if (c.eax <= c.ebp) {  // 004D9879 jnbe 0x004D9885
        Push(c, 0x4u);  // 004D987B push 0x04
        Push(c, c.ebx);  // 004D987D push ebx
        c.ecx = c.esi;  // 004D987E mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D9885);  // 004D9880 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D9885 mov esi, [esi]
    c.esi = R32(c.esi);  // 004D9887 mov esi, [esi]
    Push(c, 0xCu);  // 004D9889 push 0x0C
    CallAt(c, R32(0x922928u), 0x004D9891);  // 004D988B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D9891 add esp, 0x04
    ua = c.eax; ub = c.ebp;
    c.edi = 0x4B77A0u;  // 004D9896 mov edi, 0x4B77A0
    if (ua != ub) {  // 004D989B jz 0x004D98AB
        W32(c.eax, 0x7F5BA0u);  // 004D989D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 004D98A3 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 004D98A6 mov [eax+0x08], esi
        goto loc_004D98AD;  // 004D98A9 jmp 0x004D98AD
    }
    c.eax = 0u;  // 004D98AB xor eax, eax
loc_004D98AD:
    Push(c, c.ebp);  // 004D98AD push ebp
    Push(c, c.eax);  // 004D98AE push eax
    Push(c, c.esi);  // 004D98AF push esi
    Push(c, c.ebp);  // 004D98B0 push ebp
    Push(c, c.ebp);  // 004D98B1 push ebp
    Push(c, c.ebp);  // 004D98B2 push ebp
    CallAt(c, R32(0x92216Cu), 0x004D98B9);  // 004D98B3 call [0x0092216C]
    c.esi = R32(0x921D6Cu);  // 004D98B9 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D98BF mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D98C5 add esi, 0x90C
    c.esp = c.esp + 0x18u;  // 004D98CB add esp, 0x18
    if (c.eax <= c.ebx) {  // 004D98D0 jnbe 0x004D98DD
        Push(c, 0x5u);  // 004D98D2 push 0x05
        Push(c, 0x2u);  // 004D98D4 push 0x02
        c.ecx = c.esi;  // 004D98D6 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D98DD);  // 004D98D8 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D98DD mov eax, [esi]
    c.esi = R32(c.eax + 0x4u);  // 004D98DF mov esi, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 004D98E2 add eax, 0x04
    Push(c, 0xCu);  // 004D98E5 push 0x0C
    CallAt(c, R32(0x922928u), 0x004D98ED);  // 004D98E7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D98ED add esp, 0x04
    if (c.eax != c.ebp) {  // 004D98F2 jz 0x004D9902
        W32(c.eax, 0x7F5BA0u);  // 004D98F4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 004D98FA mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 004D98FD mov [eax+0x08], esi
        goto loc_004D9904;  // 004D9900 jmp 0x004D9904
    }
    c.eax = 0u;  // 004D9902 xor eax, eax
loc_004D9904:
    Push(c, c.ebp);  // 004D9904 push ebp
    Push(c, c.eax);  // 004D9905 push eax
    Push(c, c.esi);  // 004D9906 push esi
    Push(c, c.ebp);  // 004D9907 push ebp
    Push(c, c.ebp);  // 004D9908 push ebp
    Push(c, c.ebp);  // 004D9909 push ebp
    CallAt(c, R32(0x92216Cu), 0x004D9910);  // 004D990A call [0x0092216C]
    c.esi = R32(0x921D6Cu);  // 004D9910 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D9916 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D991C add esi, 0x90C
    c.esp = c.esp + 0x18u;  // 004D9922 add esp, 0x18
    if (c.eax <= 0x2u) {  // 004D9928 jnbe 0x004D9935
        Push(c, 0x6u);  // 004D992A push 0x06
        Push(c, 0x3u);  // 004D992C push 0x03
        c.ecx = c.esi;  // 004D992E mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D9935);  // 004D9930 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D9935 mov eax, [esi]
    c.esi = R32(c.eax + 0x8u);  // 004D9937 mov esi, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 004D993A add eax, 0x08
    Push(c, 0xCu);  // 004D993D push 0x0C
    CallAt(c, R32(0x922928u), 0x004D9945);  // 004D993F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D9945 add esp, 0x04
    if (c.eax != c.ebp) {  // 004D994A jz 0x004D995A
        W32(c.eax, 0x7F5BA0u);  // 004D994C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 004D9952 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 004D9955 mov [eax+0x08], esi
        goto loc_004D995C;  // 004D9958 jmp 0x004D995C
    }
    c.eax = 0u;  // 004D995A xor eax, eax
loc_004D995C:
    Push(c, c.ebp);  // 004D995C push ebp
    Push(c, c.eax);  // 004D995D push eax
    Push(c, c.esi);  // 004D995E push esi
    Push(c, c.ebp);  // 004D995F push ebp
    Push(c, c.ebp);  // 004D9960 push ebp
    Push(c, c.ebp);  // 004D9961 push ebp
    CallAt(c, R32(0x92216Cu), 0x004D9968);  // 004D9962 call [0x0092216C]
    Push(c, 0x3FC00000u);  // 004D9968 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x004D9972);  // 004D996D call 0x0011E4F0
    c.eax = R32(0x921D6Cu);  // 004D9972 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x1Cu;  // 004D9977 add esp, 0x1C
    if (c.eax != c.ebp) {  // 004D997C jz 0x004D9983
        c.eax = c.eax + 0x4u;  // 004D997E add eax, 0x04
        goto loc_004D9985;  // 004D9981 jmp 0x004D9985
    }
    c.eax = 0u;  // 004D9983 xor eax, eax
loc_004D9985:
    c.eax = R32(c.eax);  // 004D9985 mov eax, [eax]
    Push(c, 0x5A6E5B2Fu);  // 004D9987 push 0x5A6E5B2F
    Push(c, c.eax);  // 004D998C push eax
    CallAt(c, R32(0x9221A4u), 0x004D9993);  // 004D998D call [0x009221A4]
    Push(c, 0x3FC00000u);  // 004D9993 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x004D999D);  // 004D9998 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 004D999D add esp, 0x0C
    CallAt(c, 0x004CDCF0, 0x004D99A5);  // 004D99A0 call 0x004CDCF0
    c.ecx = c.esp + 0x14u;  // 004D99A5 lea ecx, [esp+0x14]
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 004D99A9 mov dword ptr [esp+0x74], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004D99B6);  // 004D99B1 call 0x0011D640
    c.ecx = R32(c.esp + 0x6Cu);  // 004D99B6 mov ecx, [esp+0x6C]
    c.edi = Pop(c);  // 004D99BA pop edi
    c.esi = Pop(c);  // 004D99BB pop esi
    c.ebp = Pop(c);  // 004D99BC pop ebp
    W32(c.fs_base, c.ecx);  // 004D99BD mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004D99C4 pop ebx
    c.esp = c.esp + 0x68u;  // 004D99C5 add esp, 0x68
    return Ret(c);  // 004D99C8 ret
}

// BroLvl_tunisia_SkipToEvent7_WaitOnObject_4DE2A0 (004DE2A0): the texts targetname, dkramer_106, tunisia_zone11, 9000, r_zfar, dkramer_107, dkramer_105, event7_startnode, notank, player_tank, stuart_tunisia, v_stuart_mp; calls ScriptString_FromText, ScriptString_Release, Scr_WaitOnObject, BroLvl_tunisia_CrossroadsInfantry, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_StartThread_ent_vec_PROLOGUE, BroLvl_tunisia_SkipToApplyDifficulty_WaitFrames_4B8990, Scr_WaitTill, Scr_Wait, FUN_004d6040; the script interface's 0x9221D0, 0x922AF0, 0x9227F4, 0x922494, 0x9222E4, 0x92287C, 0x922928, 0x92216C, 0x9222DC, 0x9221C4, 0x922540, 0x9222FC, 0x92252C, 0x9221A4, 0x922880; an SEH frame
void BroLvl_tunisia_SkipToEvent7_WaitOnObject_4DE2A0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004DE2A0 push 0xFFFFFFFF
    Push(c, 0x34588Eu);  // 004DE2A2 push 0x34588E
    c.eax = R32(c.fs_base);  // 004DE2A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004DE2AD push eax
    W32(c.fs_base, c.esp);  // 004DE2AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 004DE2B5 sub esp, 0x34
    Push(c, c.ebx);  // 004DE2B8 push ebx
    Push(c, c.esi);  // 004DE2B9 push esi
    Push(c, c.edi);  // 004DE2BA push edi
    c.edi = c.edi | 0xFFFFFFFFu;  // 004DE2BB or edi, 0xFFFFFFFF
    Push(c, 0x82DDA8u);  // 004DE2BE push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004DE2C3 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.edi);  // 004DE2C7 mov [esp+0x10], edi
    CallAt(c, 0x0011EB50, 0x004DE2D0);  // 004DE2CB call 0x0011EB50
    Push(c, 0x7FF5C0u);  // 004DE2D0 push 0x7FF5C0
    c.ecx = c.esp + 0x14u;  // 004DE2D5 lea ecx, [esp+0x14]
    W32(c.esp + 0x4Cu, 0x0u);  // 004DE2D9 mov dword ptr [esp+0x4C], 0x00
    CallAt(c, 0x0011EB50, 0x004DE2E6);  // 004DE2E1 call 0x0011EB50
    Push(c, 0x0u);  // 004DE2E6 push 0x00
    Push(c, 0x0u);  // 004DE2E8 push 0x00
    c.eax = c.esp + 0x1Cu;  // 004DE2EA lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004DE2EE push eax
    c.ecx = c.esp + 0x1Cu;  // 004DE2EF lea ecx, [esp+0x1C]
    c.ebx = 0x1u;  // 004DE2F3 mov ebx, 0x01
    Push(c, c.ecx);  // 004DE2F8 push ecx
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 004DE2F9 mov byte ptr [esp+0x58], bl
    CallAt(c, R32(0x9221D0u), 0x004DE303);  // 004DE2FD call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004DE303 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004DE306 lea ecx, [esp+0x10]
    W32(c.esp + 0xCu, c.eax);  // 004DE30A mov [esp+0x0C], eax
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 004DE30E mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x0011D640, 0x004DE318);  // 004DE313 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004DE318 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.edi);  // 004DE31C mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x004DE325);  // 004DE320 call 0x0011D640
    c.edx = R32(c.esp + 0xCu);  // 004DE325 mov edx, [esp+0x0C]
    Push(c, c.edx);  // 004DE329 push edx
    c.eax = c.esp + 0x2Cu;  // 004DE32A lea eax, [esp+0x2C]
    Push(c, c.eax);  // 004DE32E push eax
    CallAt(c, R32(0x922AF0u), 0x004DE335);  // 004DE32F call [0x00922AF0]
    c.ecx = R32(c.eax);  // 004DE335 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 004DE337 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 004DE33B mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 004DE33E mov [esp+0x28], edx
    c.edx = R32(0x921D88u);  // 004DE342 mov edx, [0x00921D88]
    c.eax = R32(c.eax + 0x8u);  // 004DE348 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x24u;  // 004DE34B lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004DE34F push ecx
    Push(c, c.edx);  // 004DE350 push edx
    W32(c.esp + 0x34u, c.eax);  // 004DE351 mov [esp+0x34], eax
    CallAt(c, R32(0x9227F4u), 0x004DE35B);  // 004DE355 call [0x009227F4]
    c.esp = c.esp + 0x10u;  // 004DE35B add esp, 0x10
    Push(c, 0x7FEC2Cu);  // 004DE35E push 0x7FEC2C
    c.ecx = c.esp + 0x18u;  // 004DE363 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004DE36C);  // 004DE367 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 004DE36C lea eax, [esp+0x14]
    Push(c, c.eax);  // 004DE370 push eax
    W32(c.esp + 0x4Cu, 0x2u);  // 004DE371 mov dword ptr [esp+0x4C], 0x02
    CallAt(c, R32(0x922494u), 0x004DE37F);  // 004DE379 call [0x00922494]
    c.ecx = R32(0x921D6Cu);  // 004DE37F mov ecx, [0x00921D6C]
    W32(c.ecx + 0x8D4u, c.eax);  // 004DE385 mov [ecx+0x8D4], eax
    c.esp = c.esp + 0x4u;  // 004DE38B add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 004DE38E lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.edi);  // 004DE392 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x004DE39B);  // 004DE396 call 0x0011D640
    c.edx = R32(0x921D6Cu);  // 004DE39B mov edx, [0x00921D6C]
    c.eax = R32(c.edx + 0x8D4u);  // 004DE3A1 mov eax, [edx+0x8D4]
    Push(c, c.eax);  // 004DE3A7 push eax
    CallAt(c, 0x0011E780, 0x004DE3AD);  // 004DE3A8 call 0x0011E780
    c.ecx = R32(0x921D6Cu);  // 004DE3AD mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x4u;  // 004DE3B3 add esp, 0x04
    if (c.ecx != 0) {  // 004DE3B8 jz 0x004DE3BF
        c.ecx = c.ecx + 0x4u;  // 004DE3BA add ecx, 0x04
        goto loc_004DE3C1;  // 004DE3BD jmp 0x004DE3C1
    }
    c.ecx = 0u;  // 004DE3BF xor ecx, ecx
loc_004DE3C1:
    Push(c, c.ecx);  // 004DE3C1 push ecx
    c.ecx = R32(c.ecx);  // 004DE3C2 mov ecx, [ecx]
    c.eax = c.esp;  // 004DE3C4 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004DE3C6 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 004DE3CA mov [eax], ecx
    CallAt(c, 0x004C0310, 0x004DE3D1);  // 004DE3CC call 0x004C0310
    Push(c, 0x7F8AECu);  // 004DE3D1 push 0x7F8AEC
    Push(c, 0x83C34Cu);  // 004DE3D6 push 0x83C34C
    CallAt(c, R32(0x9222E4u), 0x004DE3E1);  // 004DE3DB call [0x009222E4]
    c.esp = c.esp + 0xCu;  // 004DE3E1 add esp, 0x0C
    Push(c, 0x82DDA8u);  // 004DE3E4 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004DE3E9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004DE3F2);  // 004DE3ED call 0x0011EB50
    Push(c, 0x7FF5B4u);  // 004DE3F2 push 0x7FF5B4
    c.ecx = c.esp + 0x18u;  // 004DE3F7 lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, 0x3u);  // 004DE3FB mov dword ptr [esp+0x4C], 0x03
    CallAt(c, 0x0011EB50, 0x004DE408);  // 004DE403 call 0x0011EB50
    Push(c, 0x0u);  // 004DE408 push 0x00
    Push(c, 0x0u);  // 004DE40A push 0x00
    c.edx = c.esp + 0x18u;  // 004DE40C lea edx, [esp+0x18]
    Push(c, c.edx);  // 004DE410 push edx
    c.eax = c.esp + 0x20u;  // 004DE411 lea eax, [esp+0x20]
    Push(c, c.eax);  // 004DE415 push eax
    W8(c.esp + 0x58u, uint8_t(0x4u));  // 004DE416 mov byte ptr [esp+0x58], 0x04
    CallAt(c, R32(0x9221D0u), 0x004DE421);  // 004DE41B call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004DE421 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 004DE424 lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, c.eax);  // 004DE428 mov [esp+0x0C], eax
    W8(c.esp + 0x48u, uint8_t(0x3u));  // 004DE42C mov byte ptr [esp+0x48], 0x03
    CallAt(c, 0x0011D640, 0x004DE436);  // 004DE431 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004DE436 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.edi);  // 004DE43A mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x004DE443);  // 004DE43E call 0x0011D640
    c.esi = R32(0x921D6Cu);  // 004DE443 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004DE449 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004DE44F add esi, 0x90C
    if (int32_t(c.eax) == 0) {  // 004DE457 jnbe 0x004DE463
        Push(c, 0x4u);  // 004DE459 push 0x04
        Push(c, c.ebx);  // 004DE45B push ebx
        c.ecx = c.esi;  // 004DE45C mov ecx, esi
        CallAt(c, 0x00015A90, 0x004DE463);  // 004DE45E call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004DE463 mov esi, [esi]
    c.esi = R32(c.esi);  // 004DE465 mov esi, [esi]
    c.ecx = c.esp + 0xCu;  // 004DE467 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004DE46B push ecx
    Push(c, c.esi);  // 004DE46C push esi
    CallAt(c, R32(0x92287Cu), 0x004DE473);  // 004DE46D call [0x0092287C]
    c.esi = R32(0x921D6Cu);  // 004DE473 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004DE479 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004DE47F add esi, 0x90C
    c.esp = c.esp + 0x8u;  // 004DE485 add esp, 0x08
    if (int32_t(c.eax) == 0) {  // 004DE48A jnbe 0x004DE496
        Push(c, 0x4u);  // 004DE48C push 0x04
        Push(c, c.ebx);  // 004DE48E push ebx
        c.ecx = c.esi;  // 004DE48F mov ecx, esi
        CallAt(c, 0x00015A90, 0x004DE496);  // 004DE491 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004DE496 mov esi, [esi]
    c.esi = R32(c.esi);  // 004DE498 mov esi, [esi]
    Push(c, c.esi);  // 004DE49A push esi
    CallAt(c, 0x0011DB20, 0x004DE4A0);  // 004DE49B call 0x0011DB20
    c.esi = c.eax;  // 004DE4A0 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004DE4A2 add esp, 0x04
    if (c.esi == 0) {  // 004DE4A7 jnz 0x004DE4AE
        c.esi = 0x922E94u;  // 004DE4A9 mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 004DE4AE push 0xFD2768EA
    c.ecx = c.esi;  // 004DE4B3 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004DE4BA);  // 004DE4B5 call 0x0011DB70
    if (c.eax == 0) {  // 004DE4BC jnz 0x004DE4CB
        Push(c, c.edi);  // 004DE4BE push edi
        Push(c, 0xFD2768EAu);  // 004DE4BF push 0xFD2768EA
        c.ecx = c.esi;  // 004DE4C4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004DE4CB);  // 004DE4C6 call 0x0011EA10
    }
    c.edx = R32(c.esp + 0xCu);  // 004DE4CB mov edx, [esp+0x0C]
    W32(c.eax, c.edx);  // 004DE4CF mov [eax], edx
    c.esi = R32(0x921D6Cu);  // 004DE4D1 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004DE4D7 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004DE4DD add esi, 0x90C
    if (int32_t(c.eax) == 0) {  // 004DE4E5 jnbe 0x004DE4F1
        Push(c, 0x4u);  // 004DE4E7 push 0x04
        Push(c, c.ebx);  // 004DE4E9 push ebx
        c.ecx = c.esi;  // 004DE4EA mov ecx, esi
        CallAt(c, 0x00015A90, 0x004DE4F1);  // 004DE4EC call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004DE4F1 mov esi, [esi]
    c.esi = R32(c.esi);  // 004DE4F3 mov esi, [esi]
    Push(c, 0x10u);  // 004DE4F5 push 0x10
    CallAt(c, R32(0x922928u), 0x004DE4FD);  // 004DE4F7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004DE4FD add esp, 0x04
    if (c.eax != 0) {  // 004DE502 jz 0x004DE51D
        W32(c.eax, 0x7F8F1Cu);  // 004DE504 mov dword ptr [eax], 0x7F8F1C
        W32(c.eax + 0x4u, 0x4D61B0u);  // 004DE50A mov dword ptr [eax+0x04], 0x4D61B0
        W32(c.eax + 0x8u, c.esi);  // 004DE511 mov [eax+0x08], esi
        c.ecx = R32(c.esp + 0xCu);  // 004DE514 mov ecx, [esp+0x0C]
        W32(c.eax + 0xCu, c.ecx);  // 004DE518 mov [eax+0x0C], ecx
        goto loc_004DE51F;  // 004DE51B jmp 0x004DE51F
    }
    c.eax = 0u;  // 004DE51D xor eax, eax
loc_004DE51F:
    Push(c, 0x0u);  // 004DE51F push 0x00
    Push(c, c.eax);  // 004DE521 push eax
    Push(c, c.esi);  // 004DE522 push esi
    Push(c, 0x0u);  // 004DE523 push 0x00
    Push(c, 0x0u);  // 004DE525 push 0x00
    Push(c, 0x0u);  // 004DE527 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004DE52F);  // 004DE529 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004DE52F add esp, 0x18
    Push(c, 0x82DDA8u);  // 004DE532 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004DE537 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004DE540);  // 004DE53B call 0x0011EB50
    Push(c, 0x7FF5A8u);  // 004DE540 push 0x7FF5A8
    c.ecx = c.esp + 0x18u;  // 004DE545 lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, 0x5u);  // 004DE549 mov dword ptr [esp+0x4C], 0x05
    CallAt(c, 0x0011EB50, 0x004DE556);  // 004DE551 call 0x0011EB50
    Push(c, 0x0u);  // 004DE556 push 0x00
    Push(c, 0x0u);  // 004DE558 push 0x00
    c.edx = c.esp + 0x18u;  // 004DE55A lea edx, [esp+0x18]
    Push(c, c.edx);  // 004DE55E push edx
    c.eax = c.esp + 0x20u;  // 004DE55F lea eax, [esp+0x20]
    Push(c, c.eax);  // 004DE563 push eax
    W8(c.esp + 0x58u, uint8_t(0x6u));  // 004DE564 mov byte ptr [esp+0x58], 0x06
    CallAt(c, R32(0x9221D0u), 0x004DE56F);  // 004DE569 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004DE56F add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 004DE572 lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, c.eax);  // 004DE576 mov [esp+0x0C], eax
    W8(c.esp + 0x48u, uint8_t(0x5u));  // 004DE57A mov byte ptr [esp+0x48], 0x05
    CallAt(c, 0x0011D640, 0x004DE584);  // 004DE57F call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004DE584 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.edi);  // 004DE588 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x004DE591);  // 004DE58C call 0x0011D640
    c.esi = R32(0x921D6Cu);  // 004DE591 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004DE597 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004DE59D add esi, 0x90C
    if (c.eax <= c.ebx) {  // 004DE5A5 jnbe 0x004DE5B2
        Push(c, 0x5u);  // 004DE5A7 push 0x05
        Push(c, 0x2u);  // 004DE5A9 push 0x02
        c.ecx = c.esi;  // 004DE5AB mov ecx, esi
        CallAt(c, 0x00015A90, 0x004DE5B2);  // 004DE5AD call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004DE5B2 mov esi, [esi]
    c.ecx = c.esp + 0xCu;  // 004DE5B4 lea ecx, [esp+0x0C]
    c.esi = c.esi + 0x4u;  // 004DE5B8 add esi, 0x04
    c.esi = R32(c.esi);  // 004DE5BB mov esi, [esi]
    Push(c, c.ecx);  // 004DE5BD push ecx
    Push(c, c.esi);  // 004DE5BE push esi
    CallAt(c, R32(0x92287Cu), 0x004DE5C5);  // 004DE5BF call [0x0092287C]
    c.esi = R32(0x921D6Cu);  // 004DE5C5 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004DE5CB mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004DE5D1 add esi, 0x90C
    c.esp = c.esp + 0x8u;  // 004DE5D7 add esp, 0x08
    if (c.eax <= c.ebx) {  // 004DE5DC jnbe 0x004DE5E9
        Push(c, 0x5u);  // 004DE5DE push 0x05
        Push(c, 0x2u);  // 004DE5E0 push 0x02
        c.ecx = c.esi;  // 004DE5E2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004DE5E9);  // 004DE5E4 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004DE5E9 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004DE5EB add eax, 0x04
    c.eax = R32(c.eax);  // 004DE5EE mov eax, [eax]
    Push(c, c.eax);  // 004DE5F0 push eax
    CallAt(c, 0x0011DB20, 0x004DE5F6);  // 004DE5F1 call 0x0011DB20
    c.esi = c.eax;  // 004DE5F6 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004DE5F8 add esp, 0x04
    if (c.esi == 0) {  // 004DE5FD jnz 0x004DE604
        c.esi = 0x922E94u;  // 004DE5FF mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 004DE604 push 0xFD2768EA
    c.ecx = c.esi;  // 004DE609 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004DE610);  // 004DE60B call 0x0011DB70
    if (c.eax == 0) {  // 004DE612 jnz 0x004DE621
        Push(c, c.edi);  // 004DE614 push edi
        Push(c, 0xFD2768EAu);  // 004DE615 push 0xFD2768EA
        c.ecx = c.esi;  // 004DE61A mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004DE621);  // 004DE61C call 0x0011EA10
    }
    c.edx = R32(c.esp + 0xCu);  // 004DE621 mov edx, [esp+0x0C]
    W32(c.eax, c.edx);  // 004DE625 mov [eax], edx
    c.esi = R32(0x921D6Cu);  // 004DE627 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004DE62D mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004DE633 add esi, 0x90C
    if (c.eax <= c.ebx) {  // 004DE63B jnbe 0x004DE648
        Push(c, 0x5u);  // 004DE63D push 0x05
        Push(c, 0x2u);  // 004DE63F push 0x02
        c.ecx = c.esi;  // 004DE641 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004DE648);  // 004DE643 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004DE648 mov eax, [esi]
    c.esi = R32(c.eax + 0x4u);  // 004DE64A mov esi, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 004DE64D add eax, 0x04
    Push(c, 0x10u);  // 004DE650 push 0x10
    CallAt(c, R32(0x922928u), 0x004DE658);  // 004DE652 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004DE658 add esp, 0x04
    if (c.eax != 0) {  // 004DE65D jz 0x004DE678
        W32(c.eax, 0x7F8F1Cu);  // 004DE65F mov dword ptr [eax], 0x7F8F1C
        W32(c.eax + 0x4u, 0x4D61B0u);  // 004DE665 mov dword ptr [eax+0x04], 0x4D61B0
        W32(c.eax + 0x8u, c.esi);  // 004DE66C mov [eax+0x08], esi
        c.ecx = R32(c.esp + 0xCu);  // 004DE66F mov ecx, [esp+0x0C]
        W32(c.eax + 0xCu, c.ecx);  // 004DE673 mov [eax+0x0C], ecx
        goto loc_004DE67A;  // 004DE676 jmp 0x004DE67A
    }
    c.eax = 0u;  // 004DE678 xor eax, eax
loc_004DE67A:
    Push(c, 0x0u);  // 004DE67A push 0x00
    Push(c, c.eax);  // 004DE67C push eax
    Push(c, c.esi);  // 004DE67D push esi
    Push(c, 0x0u);  // 004DE67E push 0x00
    Push(c, 0x0u);  // 004DE680 push 0x00
    Push(c, 0x0u);  // 004DE682 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004DE68A);  // 004DE684 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004DE68A add esp, 0x18
    Push(c, 0x82DDA8u);  // 004DE68D push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004DE692 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004DE69B);  // 004DE696 call 0x0011EB50
    c.ebx = 0x7u;  // 004DE69B mov ebx, 0x07
    Push(c, 0x7FF594u);  // 004DE6A0 push 0x7FF594
    c.ecx = c.esp + 0x18u;  // 004DE6A5 lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, c.ebx);  // 004DE6A9 mov [esp+0x4C], ebx
    CallAt(c, 0x0011EB50, 0x004DE6B2);  // 004DE6AD call 0x0011EB50
    Push(c, 0x0u);  // 004DE6B2 push 0x00
    Push(c, 0x0u);  // 004DE6B4 push 0x00
    c.edx = c.esp + 0x18u;  // 004DE6B6 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004DE6BA push edx
    c.eax = c.esp + 0x20u;  // 004DE6BB lea eax, [esp+0x20]
    Push(c, c.eax);  // 004DE6BF push eax
    W8(c.esp + 0x58u, uint8_t(0x8u));  // 004DE6C0 mov byte ptr [esp+0x58], 0x08
    CallAt(c, R32(0x9221D0u), 0x004DE6CB);  // 004DE6C5 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004DE6CB add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 004DE6CE lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, c.eax);  // 004DE6D2 mov [esp+0x0C], eax
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 004DE6D6 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x004DE6DF);  // 004DE6DA call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004DE6DF lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.edi);  // 004DE6E3 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x004DE6EC);  // 004DE6E7 call 0x0011D640
    c.esi = R32(0x921D6Cu);  // 004DE6EC mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004DE6F2 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004DE6F8 add esi, 0x90C
    if (c.eax <= 0x2u) {  // 004DE701 jnbe 0x004DE70E
        Push(c, 0x6u);  // 004DE703 push 0x06
        Push(c, 0x3u);  // 004DE705 push 0x03
        c.ecx = c.esi;  // 004DE707 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004DE70E);  // 004DE709 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004DE70E mov esi, [esi]
    c.ecx = c.esp + 0xCu;  // 004DE710 lea ecx, [esp+0x0C]
    c.esi = c.esi + 0x8u;  // 004DE714 add esi, 0x08
    c.esi = R32(c.esi);  // 004DE717 mov esi, [esi]
    Push(c, c.ecx);  // 004DE719 push ecx
    Push(c, c.esi);  // 004DE71A push esi
    CallAt(c, R32(0x92287Cu), 0x004DE721);  // 004DE71B call [0x0092287C]
    c.esi = R32(0x921D6Cu);  // 004DE721 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004DE727 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004DE72D add esi, 0x90C
    c.ebx = 0x2u;  // 004DE733 mov ebx, 0x02
    c.esp = c.esp + 0x8u;  // 004DE738 add esp, 0x08
    if (c.eax <= c.ebx) {  // 004DE73D jnbe 0x004DE74A
        Push(c, 0x6u);  // 004DE73F push 0x06
        Push(c, 0x3u);  // 004DE741 push 0x03
        c.ecx = c.esi;  // 004DE743 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004DE74A);  // 004DE745 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004DE74A mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 004DE74C add eax, 0x08
    c.eax = R32(c.eax);  // 004DE74F mov eax, [eax]
    Push(c, c.eax);  // 004DE751 push eax
    CallAt(c, 0x0011DB20, 0x004DE757);  // 004DE752 call 0x0011DB20
    c.esi = c.eax;  // 004DE757 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004DE759 add esp, 0x04
    if (c.esi == 0) {  // 004DE75E jnz 0x004DE765
        c.esi = 0x922E94u;  // 004DE760 mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 004DE765 push 0xFD2768EA
    c.ecx = c.esi;  // 004DE76A mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004DE771);  // 004DE76C call 0x0011DB70
    if (c.eax == 0) {  // 004DE773 jnz 0x004DE782
        Push(c, c.edi);  // 004DE775 push edi
        Push(c, 0xFD2768EAu);  // 004DE776 push 0xFD2768EA
        c.ecx = c.esi;  // 004DE77B mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004DE782);  // 004DE77D call 0x0011EA10
    }
    c.edx = R32(c.esp + 0xCu);  // 004DE782 mov edx, [esp+0x0C]
    W32(c.eax, c.edx);  // 004DE786 mov [eax], edx
    c.esi = R32(0x921D6Cu);  // 004DE788 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004DE78E mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004DE794 add esi, 0x90C
    if (c.eax <= c.ebx) {  // 004DE79C jnbe 0x004DE7A9
        Push(c, 0x6u);  // 004DE79E push 0x06
        Push(c, 0x3u);  // 004DE7A0 push 0x03
        c.ecx = c.esi;  // 004DE7A2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004DE7A9);  // 004DE7A4 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004DE7A9 mov eax, [esi]
    c.esi = R32(c.eax + 0x8u);  // 004DE7AB mov esi, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 004DE7AE add eax, 0x08
    Push(c, 0x10u);  // 004DE7B1 push 0x10
    CallAt(c, R32(0x922928u), 0x004DE7B9);  // 004DE7B3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004DE7B9 add esp, 0x04
    if (c.eax != 0) {  // 004DE7BE jz 0x004DE7D9
        W32(c.eax, 0x7F8F1Cu);  // 004DE7C0 mov dword ptr [eax], 0x7F8F1C
        W32(c.eax + 0x4u, 0x4D61B0u);  // 004DE7C6 mov dword ptr [eax+0x04], 0x4D61B0
        W32(c.eax + 0x8u, c.esi);  // 004DE7CD mov [eax+0x08], esi
        c.ecx = R32(c.esp + 0xCu);  // 004DE7D0 mov ecx, [esp+0x0C]
        W32(c.eax + 0xCu, c.ecx);  // 004DE7D4 mov [eax+0x0C], ecx
        goto loc_004DE7DB;  // 004DE7D7 jmp 0x004DE7DB
    }
    c.eax = 0u;  // 004DE7D9 xor eax, eax
loc_004DE7DB:
    Push(c, 0x0u);  // 004DE7DB push 0x00
    Push(c, c.eax);  // 004DE7DD push eax
    Push(c, c.esi);  // 004DE7DE push esi
    Push(c, 0x0u);  // 004DE7DF push 0x00
    Push(c, 0x0u);  // 004DE7E1 push 0x00
    Push(c, 0x0u);  // 004DE7E3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004DE7EB);  // 004DE7E5 call [0x0092216C]
    Push(c, 0x7FEAF8u);  // 004DE7EB push 0x7FEAF8
    CallAt(c, R32(0x9222DCu), 0x004DE7F6);  // 004DE7F0 call [0x009222DC]
    c.esp = c.esp + 0x1Cu;  // 004DE7F6 add esp, 0x1C
    if (c.eax != 0x1u) goto loc_004DE862;  // 004DE7FC jnz 0x004DE862
    c.eax = R32(0x921D6Cu);  // 004DE7FE mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004DE805 jz 0x004DE80C
        c.eax = c.eax + 0x4u;  // 004DE807 add eax, 0x04
        goto loc_004DE80E;  // 004DE80A jmp 0x004DE80E
    }
    c.eax = 0u;  // 004DE80C xor eax, eax
loc_004DE80E:
    LoadSS(c, 0, R32(0x7FF590u));  // 004DE80E movss xmm0, dword ptr [0x007FF590]
    c.eax = R32(c.eax);  // 004DE816 mov eax, [eax]
    c.edx = c.esp + 0x1Cu;  // 004DE818 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004DE81C push edx
    Push(c, c.ecx);  // 004DE81D push ecx
    c.ecx = c.esp;  // 004DE81E mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004DE820 mov [esp+0x20], esp
    Push(c, 0x4B7960u);  // 004DE824 push 0x4B7960
    Push(c, 0x0u);  // 004DE829 push 0x00
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004DE82B movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x7FF58Cu));  // 004DE831 movss xmm0, dword ptr [0x007FF58C]
    Push(c, 0x0u);  // 004DE839 push 0x00
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004DE83B movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7FF588u));  // 004DE841 movss xmm0, dword ptr [0x007FF588]
    Push(c, 0x0u);  // 004DE849 push 0x00
    Push(c, 0x0u);  // 004DE84B push 0x00
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004DE84D movss [esp+0x40], xmm0
    W32(c.ecx, c.eax);  // 004DE853 mov [ecx], eax
    CallAt(c, 0x0045A540, 0x004DE85A);  // 004DE855 call 0x0045A540
    c.esp = c.esp + 0x1Cu;  // 004DE85A add esp, 0x1C
    goto loc_004DEA8F;  // 004DE85D jmp 0x004DEA8F
loc_004DE862:
    Push(c, 0x82DD9Cu);  // 004DE862 push 0x82DD9C
    c.ecx = c.esp + 0x18u;  // 004DE867 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004DE870);  // 004DE86B call 0x0011EB50
    Push(c, 0x0u);  // 004DE870 push 0x00
    Push(c, 0x0u);  // 004DE872 push 0x00
    Push(c, 0x0u);  // 004DE874 push 0x00
    c.ecx = c.esp + 0x20u;  // 004DE876 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004DE87A push 0xD786B4C
    Push(c, c.ecx);  // 004DE87F push ecx
    W32(c.esp + 0x5Cu, 0x9u);  // 004DE880 mov dword ptr [esp+0x5C], 0x09
    CallAt(c, R32(0x9221C4u), 0x004DE88E);  // 004DE888 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004DE88E add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004DE891 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 004DE895 mov esi, eax
    W32(c.esp + 0x48u, c.edi);  // 004DE897 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x004DE8A0);  // 004DE89B call 0x0011D640
    Push(c, c.esi);  // 004DE8A0 push esi
    CallAt(c, R32(0x922540u), 0x004DE8A7);  // 004DE8A1 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 004DE8A7 add esp, 0x04
    Push(c, 0x82DDA8u);  // 004DE8AA push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004DE8AF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004DE8B8);  // 004DE8B3 call 0x0011EB50
    c.ebx = 0xAu;  // 004DE8B8 mov ebx, 0x0A
    Push(c, 0x7FF5C0u);  // 004DE8BD push 0x7FF5C0
    c.ecx = c.esp + 0x18u;  // 004DE8C2 lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, c.ebx);  // 004DE8C6 mov [esp+0x4C], ebx
    CallAt(c, 0x0011EB50, 0x004DE8CF);  // 004DE8CA call 0x0011EB50
    Push(c, 0x0u);  // 004DE8CF push 0x00
    Push(c, 0x0u);  // 004DE8D1 push 0x00
    c.edx = c.esp + 0x18u;  // 004DE8D3 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004DE8D7 push edx
    c.eax = c.esp + 0x20u;  // 004DE8D8 lea eax, [esp+0x20]
    Push(c, c.eax);  // 004DE8DC push eax
    W8(c.esp + 0x58u, uint8_t(0xBu));  // 004DE8DD mov byte ptr [esp+0x58], 0x0B
    CallAt(c, R32(0x9221D0u), 0x004DE8E8);  // 004DE8E2 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004DE8E8 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 004DE8EB lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, c.eax);  // 004DE8EF mov [esp+0x0C], eax
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 004DE8F3 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x004DE8FC);  // 004DE8F7 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004DE8FC lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.edi);  // 004DE900 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x004DE909);  // 004DE904 call 0x0011D640
    Push(c, 0x7FEC0Cu);  // 004DE909 push 0x7FEC0C
    c.ecx = c.esp + 0x1Cu;  // 004DE90E lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004DE917);  // 004DE912 call 0x0011EB50
    Push(c, 0x82DD9Cu);  // 004DE917 push 0x82DD9C
    c.ecx = c.esp + 0x14u;  // 004DE91C lea ecx, [esp+0x14]
    W32(c.esp + 0x4Cu, 0xCu);  // 004DE920 mov dword ptr [esp+0x4C], 0x0C
    CallAt(c, 0x0011EB50, 0x004DE92D);  // 004DE928 call 0x0011EB50
    SetLow8(c.ebx, 0xDu);  // 004DE92D mov bl, 0x0D
    Push(c, 0x7FEC00u);  // 004DE92F push 0x7FEC00
    c.ecx = c.esp + 0x18u;  // 004DE934 lea ecx, [esp+0x18]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 004DE938 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011EB50, 0x004DE941);  // 004DE93C call 0x0011EB50
    c.ecx = R32(c.esp + 0xCu);  // 004DE941 mov ecx, [esp+0x0C]
    c.xmm[0] = X86Xmm{};  // 004DE945 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EFCCu));  // 004DE948 movss xmm1, dword ptr [0x0083EFCC]
    Push(c, c.ecx);  // 004DE950 push ecx
    c.edx = c.esp + 0x38u;  // 004DE951 lea edx, [esp+0x38]
    Push(c, c.edx);  // 004DE955 push edx
    W8(c.esp + 0x50u, uint8_t(0xEu));  // 004DE956 mov byte ptr [esp+0x50], 0x0E
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004DE95B movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 004DE961 movss [esp+0x28], xmm1
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004DE967 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922AF0u), 0x004DE973);  // 004DE96D call [0x00922AF0]
    c.ecx = R32(c.eax);  // 004DE973 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 004DE975 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 004DE979 mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 004DE97C mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 004DE980 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 004DE983 push 0x00
    c.ecx = c.esp + 0x28u;  // 004DE985 lea ecx, [esp+0x28]
    W32(c.esp + 0x3Cu, c.eax);  // 004DE989 mov [esp+0x3C], eax
    Push(c, c.ecx);  // 004DE98D push ecx
    c.edx = c.esp + 0x38u;  // 004DE98E lea edx, [esp+0x38]
    Push(c, c.edx);  // 004DE992 push edx
    c.eax = c.esp + 0x2Cu;  // 004DE993 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 004DE997 push eax
    c.ecx = c.esp + 0x28u;  // 004DE998 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004DE99C push ecx
    c.edx = c.esp + 0x30u;  // 004DE99D lea edx, [esp+0x30]
    Push(c, c.edx);  // 004DE9A1 push edx
    CallAt(c, R32(0x9222FCu), 0x004DE9A8);  // 004DE9A2 call [0x009222FC]
    c.esp = c.esp + 0x20u;  // 004DE9A8 add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 004DE9AB lea ecx, [esp+0x14]
    c.esi = c.eax;  // 004DE9AF mov esi, eax
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 004DE9B1 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x004DE9BA);  // 004DE9B5 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004DE9BA lea ecx, [esp+0x10]
    W8(c.esp + 0x48u, uint8_t(0xCu));  // 004DE9BE mov byte ptr [esp+0x48], 0x0C
    CallAt(c, 0x0011D640, 0x004DE9C8);  // 004DE9C3 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004DE9C8 lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.edi);  // 004DE9CC mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x004DE9D5);  // 004DE9D0 call 0x0011D640
    Push(c, 0xCu);  // 004DE9D5 push 0x0C
    CallAt(c, R32(0x922928u), 0x004DE9DD);  // 004DE9D7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004DE9DD add esp, 0x04
    if (c.eax != 0) {  // 004DE9E2 jz 0x004DE9F6
        W32(c.eax, 0x7F5BA0u);  // 004DE9E4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1579D0u);  // 004DE9EA mov dword ptr [eax+0x04], 0x1579D0
        W32(c.eax + 0x8u, c.esi);  // 004DE9F1 mov [eax+0x08], esi
        goto loc_004DE9F8;  // 004DE9F4 jmp 0x004DE9F8
    }
    c.eax = 0u;  // 004DE9F6 xor eax, eax
loc_004DE9F8:
    Push(c, 0x0u);  // 004DE9F8 push 0x00
    Push(c, c.eax);  // 004DE9FA push eax
    Push(c, c.esi);  // 004DE9FB push esi
    Push(c, 0x0u);  // 004DE9FC push 0x00
    Push(c, 0x0u);  // 004DE9FE push 0x00
    Push(c, 0x0u);  // 004DEA00 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004DEA08);  // 004DEA02 call [0x0092216C]
    c.eax = R32(0x921D6Cu);  // 004DEA08 mov eax, [0x00921D6C]
    W32(c.eax + 0x6ECu, c.esi);  // 004DEA0D mov [eax+0x6EC], esi
    c.ecx = R32(0x921D6Cu);  // 004DEA13 mov ecx, [0x00921D6C]
    c.eax = R32(c.ecx + 0x7F8u);  // 004DEA19 mov eax, [ecx+0x7F8]
    Push(c, c.eax);  // 004DEA1F push eax
    Push(c, c.esi);  // 004DEA20 push esi
    CallAt(c, R32(0x92252Cu), 0x004DEA27);  // 004DEA21 call [0x0092252C]
    c.eax = R32(0x921D6Cu);  // 004DEA27 mov eax, [0x00921D6C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x920u)));  // 004DEA2C mov cl, byte ptr [eax+0x920]
    c.esp = c.esp + 0x20u;  // 004DEA32 add esp, 0x20
    if ((c.ecx & 0xFF) != 0) {  // 004DEA37 jz 0x004DEA43
        CallAt(c, 0x004B8990, 0x004DEA3E);  // 004DEA39 call 0x004B8990
        c.eax = R32(0x921D6Cu);  // 004DEA3E mov eax, [0x00921D6C]
    }
    c.esi = R32(c.eax + 0x7F8u);  // 004DEA43 mov esi, [eax+0x7F8]
    Push(c, 0x10u);  // 004DEA49 push 0x10
    c.edi = c.eax + 0x6ECu;  // 004DEA4B lea edi, [eax+0x6EC]
    CallAt(c, R32(0x922928u), 0x004DEA57);  // 004DEA51 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004DEA57 add esp, 0x04
    if (c.eax != 0) {  // 004DEA5C jz 0x004DEA75
        W32(c.eax, 0x7F4A28u);  // 004DEA5E mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x4BEA00u);  // 004DEA64 mov dword ptr [eax+0x04], 0x4BEA00
        W32(c.eax + 0x8u, c.esi);  // 004DEA6B mov [eax+0x08], esi
        c.edx = R32(c.edi);  // 004DEA6E mov edx, [edi]
        W32(c.eax + 0xCu, c.edx);  // 004DEA70 mov [eax+0x0C], edx
        goto loc_004DEA77;  // 004DEA73 jmp 0x004DEA77
    }
    c.eax = 0u;  // 004DEA75 xor eax, eax
loc_004DEA77:
    Push(c, 0x0u);  // 004DEA77 push 0x00
    Push(c, c.eax);  // 004DEA79 push eax
    Push(c, c.esi);  // 004DEA7A push esi
    Push(c, 0x0u);  // 004DEA7B push 0x00
    Push(c, 0x0u);  // 004DEA7D push 0x00
    Push(c, 0x0u);  // 004DEA7F push 0x00
    CallAt(c, R32(0x92216Cu), 0x004DEA87);  // 004DEA81 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004DEA87 add esp, 0x18
    c.ebx = 0x2u;  // 004DEA8A mov ebx, 0x02
loc_004DEA8F:
    c.eax = R32(0x921D6Cu);  // 004DEA8F mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004DEA96 jz 0x004DEA9D
        c.eax = c.eax + 0x4u;  // 004DEA98 add eax, 0x04
        goto loc_004DEA9F;  // 004DEA9B jmp 0x004DEA9F
    }
    c.eax = 0u;  // 004DEA9D xor eax, eax
loc_004DEA9F:
    c.esi = R32(c.eax);  // 004DEA9F mov esi, [eax]
    Push(c, 0xCu);  // 004DEAA1 push 0x0C
    CallAt(c, R32(0x922928u), 0x004DEAA9);  // 004DEAA3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004DEAA9 add esp, 0x04
    if (c.eax != 0) {  // 004DEAAE jz 0x004DEAC2
        W32(c.eax, 0x7F5BA0u);  // 004DEAB0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4DD640u);  // 004DEAB6 mov dword ptr [eax+0x04], 0x4DD640
        W32(c.eax + 0x8u, c.esi);  // 004DEABD mov [eax+0x08], esi
        goto loc_004DEAC4;  // 004DEAC0 jmp 0x004DEAC4
    }
    c.eax = 0u;  // 004DEAC2 xor eax, eax
loc_004DEAC4:
    Push(c, 0x0u);  // 004DEAC4 push 0x00
    Push(c, c.eax);  // 004DEAC6 push eax
    Push(c, c.esi);  // 004DEAC7 push esi
    Push(c, 0x0u);  // 004DEAC8 push 0x00
    Push(c, 0x0u);  // 004DEACA push 0x00
    Push(c, 0x0u);  // 004DEACC push 0x00
    CallAt(c, R32(0x92216Cu), 0x004DEAD4);  // 004DEACE call [0x0092216C]
    c.eax = R32(0x921D6Cu);  // 004DEAD4 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004DEAD9 add esp, 0x18
    if (c.eax != 0) {  // 004DEADE jz 0x004DEAE5
        c.eax = c.eax + 0x4u;  // 004DEAE0 add eax, 0x04
        goto loc_004DEAE7;  // 004DEAE3 jmp 0x004DEAE7
    }
    c.eax = 0u;  // 004DEAE5 xor eax, eax
loc_004DEAE7:
    c.esi = R32(c.eax);  // 004DEAE7 mov esi, [eax]
    Push(c, 0xCu);  // 004DEAE9 push 0x0C
    CallAt(c, R32(0x922928u), 0x004DEAF1);  // 004DEAEB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004DEAF1 add esp, 0x04
    if (c.eax != 0) {  // 004DEAF6 jz 0x004DEB0A
        W32(c.eax, 0x7F5BA0u);  // 004DEAF8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4D2C20u);  // 004DEAFE mov dword ptr [eax+0x04], 0x4D2C20
        W32(c.eax + 0x8u, c.esi);  // 004DEB05 mov [eax+0x08], esi
        goto loc_004DEB0C;  // 004DEB08 jmp 0x004DEB0C
    }
    c.eax = 0u;  // 004DEB0A xor eax, eax
loc_004DEB0C:
    Push(c, 0x0u);  // 004DEB0C push 0x00
    Push(c, c.eax);  // 004DEB0E push eax
    Push(c, c.esi);  // 004DEB0F push esi
    Push(c, 0x0u);  // 004DEB10 push 0x00
    Push(c, 0x0u);  // 004DEB12 push 0x00
    Push(c, 0x0u);  // 004DEB14 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004DEB1C);  // 004DEB16 call [0x0092216C]
    c.eax = R32(0x921D6Cu);  // 004DEB1C mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004DEB21 add esp, 0x18
    if (c.eax != 0) {  // 004DEB26 jz 0x004DEB2D
        c.eax = c.eax + 0x4u;  // 004DEB28 add eax, 0x04
        goto loc_004DEB2F;  // 004DEB2B jmp 0x004DEB2F
    }
    c.eax = 0u;  // 004DEB2D xor eax, eax
loc_004DEB2F:
    c.esi = R32(c.eax);  // 004DEB2F mov esi, [eax]
    Push(c, 0xCu);  // 004DEB31 push 0x0C
    CallAt(c, R32(0x922928u), 0x004DEB39);  // 004DEB33 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004DEB39 add esp, 0x04
    if (c.eax != 0) {  // 004DEB3E jz 0x004DEB52
        W32(c.eax, 0x7F5BA0u);  // 004DEB40 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4D3310u);  // 004DEB46 mov dword ptr [eax+0x04], 0x4D3310
        W32(c.eax + 0x8u, c.esi);  // 004DEB4D mov [eax+0x08], esi
        goto loc_004DEB54;  // 004DEB50 jmp 0x004DEB54
    }
    c.eax = 0u;  // 004DEB52 xor eax, eax
loc_004DEB54:
    Push(c, 0x0u);  // 004DEB54 push 0x00
    Push(c, c.eax);  // 004DEB56 push eax
    Push(c, c.esi);  // 004DEB57 push esi
    Push(c, 0x0u);  // 004DEB58 push 0x00
    Push(c, 0x0u);  // 004DEB5A push 0x00
    Push(c, 0x0u);  // 004DEB5C push 0x00
    CallAt(c, R32(0x92216Cu), 0x004DEB64);  // 004DEB5E call [0x0092216C]
    c.eax = R32(0x921D6Cu);  // 004DEB64 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004DEB69 add esp, 0x18
    if (c.eax != 0) {  // 004DEB6E jz 0x004DEB75
        c.eax = c.eax + 0x4u;  // 004DEB70 add eax, 0x04
        goto loc_004DEB77;  // 004DEB73 jmp 0x004DEB77
    }
    c.eax = 0u;  // 004DEB75 xor eax, eax
loc_004DEB77:
    c.esi = R32(c.eax);  // 004DEB77 mov esi, [eax]
    Push(c, 0xCu);  // 004DEB79 push 0x0C
    CallAt(c, R32(0x922928u), 0x004DEB81);  // 004DEB7B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004DEB81 add esp, 0x04
    if (c.eax != 0) {  // 004DEB86 jz 0x004DEB9A
        W32(c.eax, 0x7F5BA0u);  // 004DEB88 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4D3D20u);  // 004DEB8E mov dword ptr [eax+0x04], 0x4D3D20
        W32(c.eax + 0x8u, c.esi);  // 004DEB95 mov [eax+0x08], esi
        goto loc_004DEB9C;  // 004DEB98 jmp 0x004DEB9C
    }
    c.eax = 0u;  // 004DEB9A xor eax, eax
loc_004DEB9C:
    Push(c, 0x0u);  // 004DEB9C push 0x00
    Push(c, c.eax);  // 004DEB9E push eax
    Push(c, c.esi);  // 004DEB9F push esi
    Push(c, 0x0u);  // 004DEBA0 push 0x00
    Push(c, 0x0u);  // 004DEBA2 push 0x00
    Push(c, 0x0u);  // 004DEBA4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004DEBAC);  // 004DEBA6 call [0x0092216C]
    c.eax = R32(0x921D6Cu);  // 004DEBAC mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004DEBB1 add esp, 0x18
    if (c.eax != 0) {  // 004DEBB6 jz 0x004DEBBD
        c.ecx = c.eax + 0x4u;  // 004DEBB8 lea ecx, [eax+0x04]
        goto loc_004DEBBF;  // 004DEBBB jmp 0x004DEBBF
    }
    c.ecx = 0u;  // 004DEBBD xor ecx, ecx
loc_004DEBBF:
    c.eax = 0xD06E3679u;  // 004DEBBF mov eax, 0xD06E3679
    Push(c, c.eax);  // 004DEBC4 push eax
    Push(c, c.ecx);  // 004DEBC5 push ecx
    c.ecx = R32(c.ecx);  // 004DEBC6 mov ecx, [ecx]
    c.eax = c.esp;  // 004DEBC8 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004DEBCA mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 004DEBCE mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004DEBD5);  // 004DEBD0 call 0x0011E570
    Push(c, 0x3FC00000u);  // 004DEBD5 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x004DEBDF);  // 004DEBDA call 0x0011E4F0
    c.eax = R32(0x921D6Cu);  // 004DEBDF mov eax, [0x00921D6C]
    c.esp = c.esp + 0xCu;  // 004DEBE4 add esp, 0x0C
    if (c.eax != 0) {  // 004DEBE9 jz 0x004DEBF0
        c.eax = c.eax + 0x4u;  // 004DEBEB add eax, 0x04
        goto loc_004DEBF2;  // 004DEBEE jmp 0x004DEBF2
    }
    c.eax = 0u;  // 004DEBF0 xor eax, eax
loc_004DEBF2:
    c.edx = R32(c.eax);  // 004DEBF2 mov edx, [eax]
    Push(c, 0x13923CC7u);  // 004DEBF4 push 0x13923CC7
    Push(c, c.edx);  // 004DEBF9 push edx
    CallAt(c, R32(0x9221A4u), 0x004DEC00);  // 004DEBFA call [0x009221A4]
    c.esi = R32(0x921D6Cu);  // 004DEC00 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004DEC06 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004DEC0C add esi, 0x90C
    c.esp = c.esp + 0x8u;  // 004DEC12 add esp, 0x08
    if (int32_t(c.eax) == 0) {  // 004DEC17 jnbe 0x004DEC24
        Push(c, 0x4u);  // 004DEC19 push 0x04
        Push(c, 0x1u);  // 004DEC1B push 0x01
        c.ecx = c.esi;  // 004DEC1D mov ecx, esi
        CallAt(c, 0x00015A90, 0x004DEC24);  // 004DEC1F call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004DEC24 mov esi, [esi]
    c.eax = R32(c.esi);  // 004DEC26 mov eax, [esi]
    Push(c, c.eax);  // 004DEC28 push eax
    CallAt(c, R32(0x922880u), 0x004DEC2F);  // 004DEC29 call [0x00922880]
    c.esi = R32(0x921D6Cu);  // 004DEC2F mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004DEC35 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004DEC3B add esi, 0x90C
    c.esp = c.esp + 0x4u;  // 004DEC41 add esp, 0x04
    if (c.eax <= 0x1u) {  // 004DEC47 jnbe 0x004DEC53
        Push(c, 0x5u);  // 004DEC49 push 0x05
        Push(c, c.ebx);  // 004DEC4B push ebx
        c.ecx = c.esi;  // 004DEC4C mov ecx, esi
        CallAt(c, 0x00015A90, 0x004DEC53);  // 004DEC4E call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004DEC53 mov eax, [esi]
    c.ecx = R32(c.eax + 0x4u);  // 004DEC55 mov ecx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 004DEC58 add eax, 0x04
    Push(c, c.ecx);  // 004DEC5B push ecx
    CallAt(c, R32(0x922880u), 0x004DEC62);  // 004DEC5C call [0x00922880]
    c.esi = R32(0x921D6Cu);  // 004DEC62 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004DEC68 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004DEC6E add esi, 0x90C
    c.esp = c.esp + 0x4u;  // 004DEC74 add esp, 0x04
    if (c.eax <= c.ebx) {  // 004DEC79 jnbe 0x004DEC86
        Push(c, 0x6u);  // 004DEC7B push 0x06
        Push(c, 0x3u);  // 004DEC7D push 0x03
        c.ecx = c.esi;  // 004DEC7F mov ecx, esi
        CallAt(c, 0x00015A90, 0x004DEC86);  // 004DEC81 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004DEC86 mov eax, [esi]
    c.edx = R32(c.eax + 0x8u);  // 004DEC88 mov edx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 004DEC8B add eax, 0x08
    Push(c, c.edx);  // 004DEC8E push edx
    CallAt(c, R32(0x922880u), 0x004DEC95);  // 004DEC8F call [0x00922880]
    c.esp = c.esp + 0x4u;  // 004DEC95 add esp, 0x04
    CallAt(c, 0x004D6040, 0x004DEC9D);  // 004DEC98 call 0x004D6040
    c.ecx = R32(c.esp + 0x40u);  // 004DEC9D mov ecx, [esp+0x40]
    c.edi = Pop(c);  // 004DECA1 pop edi
    c.esi = Pop(c);  // 004DECA2 pop esi
    W32(c.fs_base, c.ecx);  // 004DECA3 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004DECAA pop ebx
    c.esp = c.esp + 0x40u;  // 004DECAB add esp, 0x40
    return Ret(c);  // 004DECAE ret
}

// BroLvl_tunisia_WaitTill_4DFF40 (004DFF40): a piece of FUN_004dfed0 (+0x70); the texts tunisia2::event3_HandleLeadTankDeath, event3_flak1_spot, flak88, event3_flak1, event3_flakguns, leadtank_dead, event3_flak2_spot, event3_flak2, event3_flak2_faketarget, event3_mg42_1, event3_mg42_2, event3_tower_spawner, event3_towerguy; calls BroLvl_tunisia_Event2NoBacktrackOff_4C8A80, Scr_HashName, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScriptString_FromText, ScriptString_Release, ScriptString_Copy, ScrHandle_GetString2B48, BroLvl_tunisia_FlakGunCrew, Scr_StartThread_ent_str_PROLOGUE, Scr_WaitTill, Scr_Wait; the script interface's 0x922188, 0x9221BC, 0x9221C4, 0x922214, 0x922BA0, 0x922B20, 0x9222FC, 0x922C1C, 0x922B4C, 0x922B94, 0x922928, 0x92216C, 0x922520, 0x922B54, 0x9221A4; an SEH frame
void BroLvl_tunisia_WaitTill_4DFF40(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004DFF40 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004DFF46 push 0xFFFFFFFF
    Push(c, 0x3459A8u);  // 004DFF48 push 0x3459A8
    Push(c, c.eax);  // 004DFF4D push eax
    c.eax = R32(0x921D6Cu);  // 004DFF4E mov eax, [0x00921D6C]
    W32(c.fs_base, c.esp);  // 004DFF53 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 004DFF5A sub esp, 0x40
    Push(c, c.ebx);  // 004DFF5D push ebx
    Push(c, c.ebp);  // 004DFF5E push ebp
    c.ebp = 0u;  // 004DFF5F xor ebp, ebp
    ua = c.eax; ub = c.ebp;
    Push(c, c.esi);  // 004DFF63 push esi
    Push(c, c.edi);  // 004DFF64 push edi
    if (ua != ub) {  // 004DFF65 jz 0x004DFF6C
        c.eax = c.eax + 0x4u;  // 004DFF67 add eax, 0x04
        goto loc_004DFF6E;  // 004DFF6A jmp 0x004DFF6E
    }
    c.eax = 0u;  // 004DFF6C xor eax, eax
loc_004DFF6E:
    c.eax = R32(c.eax);  // 004DFF6E mov eax, [eax]
    Push(c, 0x6ABF3545u);  // 004DFF70 push 0x6ABF3545
    Push(c, c.eax);  // 004DFF75 push eax
    CallAt(c, R32(0x922188u), 0x004DFF7C);  // 004DFF76 call [0x00922188]
    CallAt(c, 0x004C8A80, 0x004DFF81);  // 004DFF7C call 0x004C8A80
    c.eax = c.esp + 0x24u;  // 004DFF81 lea eax, [esp+0x24]
    Push(c, 0x7FD004u);  // 004DFF85 push 0x7FD004
    Push(c, c.eax);  // 004DFF8A push eax
    CallAt(c, 0x0011D890, 0x004DFF90);  // 004DFF8B call 0x0011D890
    c.eax = R32(c.eax);  // 004DFF90 mov eax, [eax]
    c.ecx = R32(0x921D6Cu);  // 004DFF92 mov ecx, [0x00921D6C]
    c.ecx = R32(c.ecx + 0x858u);  // 004DFF98 mov ecx, [ecx+0x858]
    Push(c, c.eax);  // 004DFF9E push eax
    Push(c, 0x6730AE8u);  // 004DFF9F push 0x6730AE8
    Push(c, c.ecx);  // 004DFFA4 push ecx
    CallAt(c, R32(0x9221BCu), 0x004DFFAB);  // 004DFFA5 call [0x009221BC]
    c.edx = R32(0x921D6Cu);  // 004DFFAB mov edx, [0x00921D6C]
    c.eax = R32(c.edx + 0x6ECu);  // 004DFFB1 mov eax, [edx+0x6EC]
    Push(c, c.eax);  // 004DFFB7 push eax
    CallAt(c, 0x0011DB20, 0x004DFFBD);  // 004DFFB8 call 0x0011DB20
    c.esi = c.eax;  // 004DFFBD mov esi, eax
    c.esp = c.esp + 0x20u;  // 004DFFBF add esp, 0x20
    if (c.esi == c.ebp) {  // 004DFFC4 jnz 0x004DFFCB
        c.esi = 0x922E94u;  // 004DFFC6 mov esi, 0x922E94
    }
    Push(c, 0xEFB05F93u);  // 004DFFCB push 0xEFB05F93
    c.ecx = c.esi;  // 004DFFD0 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004DFFD7);  // 004DFFD2 call 0x0011DB70
    if (c.eax == c.ebp) {  // 004DFFD9 jnz 0x004DFFFA
        LoadSS(c, 0, R32(0x922EACu));  // 004DFFDB movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004DFFE3 movss [esp+0x1C], xmm0
        c.eax = R32(c.esp + 0x1Cu);  // 004DFFE9 mov eax, [esp+0x1C]
        Push(c, c.eax);  // 004DFFED push eax
        Push(c, 0xEFB05F93u);  // 004DFFEE push 0xEFB05F93
        c.ecx = c.esi;  // 004DFFF3 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004DFFFA);  // 004DFFF5 call 0x0011EA10
    }
    c.xmm[0] = X86Xmm{};  // 004DFFFA xorps xmm0, xmm0
    Push(c, 0x7FF634u);  // 004DFFFD push 0x7FF634
    c.ecx = c.esp + 0x18u;  // 004E0002 lea ecx, [esp+0x18]
    W32(c.eax, c.xmm[0].u[0]);  // 004E0006 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x004E000F);  // 004E000A call 0x0011EB50
    Push(c, c.ebp);  // 004E000F push ebp
    Push(c, c.ebp);  // 004E0010 push ebp
    Push(c, c.ebp);  // 004E0011 push ebp
    c.ecx = c.esp + 0x20u;  // 004E0012 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004E0016 push 0xD786B4C
    Push(c, c.ecx);  // 004E001B push ecx
    W32(c.esp + 0x6Cu, c.ebp);  // 004E001C mov [esp+0x6C], ebp
    CallAt(c, R32(0x9221C4u), 0x004E0026);  // 004E0020 call [0x009221C4]
    c.esi = c.eax;  // 004E0026 mov esi, eax
    c.edi = c.edi | 0xFFFFFFFFu;  // 004E0028 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 004E002B add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004E002E lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.esi);  // 004E0032 mov [esp+0x10], esi
    W32(c.esp + 0x58u, c.edi);  // 004E0036 mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x004E003F);  // 004E003A call 0x0011D640
    Push(c, c.esi);  // 004E003F push esi
    CallAt(c, R32(0x922214u), 0x004E0046);  // 004E0040 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004E0046 add esp, 0x04
    if (c.eax != 0) {  // 004E004B jz 0x004E0209
        Push(c, 0x7F49D4u);  // 004E0051 push 0x7F49D4
        c.ecx = c.esp + 0x20u;  // 004E0056 lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x004E005F);  // 004E005A call 0x0011EB50
        Push(c, 0x7FF624u);  // 004E005F push 0x7FF624
        c.ecx = c.esp + 0x1Cu;  // 004E0064 lea ecx, [esp+0x1C]
        W32(c.esp + 0x5Cu, 0x1u);  // 004E0068 mov dword ptr [esp+0x5C], 0x01
        CallAt(c, 0x0011EB50, 0x004E0075);  // 004E0070 call 0x0011EB50
        SetLow8(c.ebx, 0x2u);  // 004E0075 mov bl, 0x02
        Push(c, 0x7F49D4u);  // 004E0077 push 0x7F49D4
        c.ecx = c.esp + 0x18u;  // 004E007C lea ecx, [esp+0x18]
        W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 004E0080 mov byte ptr [esp+0x5C], bl
        CallAt(c, 0x0011EB50, 0x004E0089);  // 004E0084 call 0x0011EB50
        c.edx = c.esp + 0x38u;  // 004E0089 lea edx, [esp+0x38]
        Push(c, c.esi);  // 004E008D push esi
        Push(c, c.edx);  // 004E008E push edx
        W8(c.esp + 0x60u, uint8_t(0x3u));  // 004E008F mov byte ptr [esp+0x60], 0x03
        CallAt(c, R32(0x922BA0u), 0x004E009A);  // 004E0094 call [0x00922BA0]
        c.ecx = R32(c.eax);  // 004E009A mov ecx, [eax]
        W32(c.esp + 0x28u, c.ecx);  // 004E009C mov [esp+0x28], ecx
        c.edx = R32(c.eax + 0x4u);  // 004E00A0 mov edx, [eax+0x04]
        W32(c.esp + 0x2Cu, c.edx);  // 004E00A3 mov [esp+0x2C], edx
        c.eax = R32(c.eax + 0x8u);  // 004E00A7 mov eax, [eax+0x08]
        c.ecx = c.esp + 0x4Cu;  // 004E00AA lea ecx, [esp+0x4C]
        Push(c, c.esi);  // 004E00AE push esi
        Push(c, c.ecx);  // 004E00AF push ecx
        W32(c.esp + 0x38u, c.eax);  // 004E00B0 mov [esp+0x38], eax
        CallAt(c, R32(0x922B20u), 0x004E00BA);  // 004E00B4 call [0x00922B20]
        c.edx = R32(c.eax);  // 004E00BA mov edx, [eax]
        W32(c.esp + 0x3Cu, c.edx);  // 004E00BC mov [esp+0x3C], edx
        c.ecx = R32(c.eax + 0x4u);  // 004E00C0 mov ecx, [eax+0x04]
        W32(c.esp + 0x40u, c.ecx);  // 004E00C3 mov [esp+0x40], ecx
        c.edx = R32(c.eax + 0x8u);  // 004E00C7 mov edx, [eax+0x08]
        Push(c, 0x0u);  // 004E00CA push 0x00
        c.eax = c.esp + 0x34u;  // 004E00CC lea eax, [esp+0x34]
        Push(c, c.eax);  // 004E00D0 push eax
        c.ecx = c.esp + 0x44u;  // 004E00D1 lea ecx, [esp+0x44]
        Push(c, c.ecx);  // 004E00D5 push ecx
        W32(c.esp + 0x50u, c.edx);  // 004E00D6 mov [esp+0x50], edx
        c.edx = c.esp + 0x38u;  // 004E00DA lea edx, [esp+0x38]
        Push(c, c.edx);  // 004E00DE push edx
        c.eax = c.esp + 0x38u;  // 004E00DF lea eax, [esp+0x38]
        Push(c, c.eax);  // 004E00E3 push eax
        c.ecx = c.esp + 0x38u;  // 004E00E4 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 004E00E8 push ecx
        CallAt(c, R32(0x9222FCu), 0x004E00EF);  // 004E00E9 call [0x009222FC]
        c.esp = c.esp + 0x28u;  // 004E00EF add esp, 0x28
        c.ecx = c.esp + 0x14u;  // 004E00F2 lea ecx, [esp+0x14]
        c.ebp = c.eax;  // 004E00F6 mov ebp, eax
        W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 004E00F8 mov byte ptr [esp+0x58], bl
        CallAt(c, 0x0011D640, 0x004E0101);  // 004E00FC call 0x0011D640
        c.ecx = c.esp + 0x18u;  // 004E0101 lea ecx, [esp+0x18]
        W8(c.esp + 0x58u, uint8_t(0x1u));  // 004E0105 mov byte ptr [esp+0x58], 0x01
        CallAt(c, 0x0011D640, 0x004E010F);  // 004E010A call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 004E010F lea ecx, [esp+0x1C]
        W32(c.esp + 0x58u, c.edi);  // 004E0113 mov [esp+0x58], edi
        CallAt(c, 0x0011D640, 0x004E011C);  // 004E0117 call 0x0011D640
        Push(c, 0x7FE3ACu);  // 004E011C push 0x7FE3AC
        c.ecx = c.esp + 0x20u;  // 004E0121 lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x004E012A);  // 004E0125 call 0x0011EB50
        Push(c, c.ecx);  // 004E012A push ecx
        c.edx = c.esp + 0x20u;  // 004E012B lea edx, [esp+0x20]
        c.ecx = c.esp;  // 004E012F mov ecx, esp
        W32(c.esp + 0x1Cu, c.esp);  // 004E0131 mov [esp+0x1C], esp
        Push(c, c.edx);  // 004E0135 push edx
        W32(c.esp + 0x60u, 0x4u);  // 004E0136 mov dword ptr [esp+0x60], 0x04
        CallAt(c, 0x0011D5E0, 0x004E0143);  // 004E013E call 0x0011D5E0
        Push(c, c.ebp);  // 004E0143 push ebp
        CallAt(c, R32(0x922C1Cu), 0x004E014A);  // 004E0144 call [0x00922C1C]
        c.esp = c.esp + 0x8u;  // 004E014A add esp, 0x08
        c.ecx = c.esp + 0x1Cu;  // 004E014D lea ecx, [esp+0x1C]
        W32(c.esp + 0x58u, c.edi);  // 004E0151 mov [esp+0x58], edi
        CallAt(c, 0x0011D640, 0x004E015A);  // 004E0155 call 0x0011D640
        c.eax = c.esp + 0x1Cu;  // 004E015A lea eax, [esp+0x1C]
        Push(c, c.eax);  // 004E015E push eax
        c.ecx = c.esp + 0x14u;  // 004E015F lea ecx, [esp+0x14]
        CallAt(c, 0x00119E50, 0x004E0168);  // 004E0163 call 0x00119E50
        Push(c, c.ecx);  // 004E0168 push ecx
        c.ecx = c.esp;  // 004E0169 mov ecx, esp
        W32(c.esp + 0x1Cu, c.esp);  // 004E016B mov [esp+0x1C], esp
        Push(c, c.eax);  // 004E016F push eax
        W32(c.esp + 0x60u, 0x5u);  // 004E0170 mov dword ptr [esp+0x60], 0x05
        CallAt(c, 0x0011D5E0, 0x004E017D);  // 004E0178 call 0x0011D5E0
        Push(c, c.ebp);  // 004E017D push ebp
        CallAt(c, R32(0x922B4Cu), 0x004E0184);  // 004E017E call [0x00922B4C]
        c.esp = c.esp + 0x8u;  // 004E0184 add esp, 0x08
        c.ecx = c.esp + 0x1Cu;  // 004E0187 lea ecx, [esp+0x1C]
        W32(c.esp + 0x58u, c.edi);  // 004E018B mov [esp+0x58], edi
        CallAt(c, 0x0011D640, 0x004E0194);  // 004E018F call 0x0011D640
        c.ecx = R32(0x921D6Cu);  // 004E0194 mov ecx, [0x00921D6C]
        Push(c, 0x3E8u);  // 004E019A push 0x3E8
        Push(c, c.ebp);  // 004E019F push ebp
        W32(c.ecx + 0x844u, c.ebp);  // 004E01A0 mov [ecx+0x844], ebp
        CallAt(c, R32(0x922B94u), 0x004E01AC);  // 004E01A6 call [0x00922B94]
        c.edx = R32(0x922E88u);  // 004E01AC mov edx, [0x00922E88]
        c.esp = c.esp + 0x8u;  // 004E01B2 add esp, 0x08
        Push(c, c.edx);  // 004E01B5 push edx
        Push(c, c.ecx);  // 004E01B6 push ecx
        c.eax = c.esp;  // 004E01B7 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 004E01B9 mov [esp+0x24], esp
        W32(c.eax, c.ebp);  // 004E01BD mov [eax], ebp
        CallAt(c, 0x004DC0A0, 0x004E01C4);  // 004E01BF call 0x004DC0A0
        c.esp = c.esp + 0x8u;  // 004E01C4 add esp, 0x08
        Push(c, 0x7FF614u);  // 004E01C7 push 0x7FF614
        c.ecx = c.esp + 0x20u;  // 004E01CC lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x004E01D5);  // 004E01D0 call 0x0011EB50
        Push(c, c.eax);  // 004E01D5 push eax
        Push(c, c.ecx);  // 004E01D6 push ecx
        c.eax = c.esp;  // 004E01D7 mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 004E01D9 mov [esp+0x20], esp
        Push(c, 0x4DC750u);  // 004E01DD push 0x4DC750
        Push(c, 0x0u);  // 004E01E2 push 0x00
        Push(c, 0x0u);  // 004E01E4 push 0x00
        Push(c, 0x0u);  // 004E01E6 push 0x00
        Push(c, 0x0u);  // 004E01E8 push 0x00
        W32(c.esp + 0x74u, 0x6u);  // 004E01EA mov dword ptr [esp+0x74], 0x06
        W32(c.eax, c.ebp);  // 004E01F2 mov [eax], ebp
        CallAt(c, 0x0045A7C0, 0x004E01F9);  // 004E01F4 call 0x0045A7C0
        c.esp = c.esp + 0x1Cu;  // 004E01F9 add esp, 0x1C
        c.ecx = c.esp + 0x1Cu;  // 004E01FC lea ecx, [esp+0x1C]
        W32(c.esp + 0x58u, c.edi);  // 004E0200 mov [esp+0x58], edi
        CallAt(c, 0x0011D640, 0x004E0209);  // 004E0204 call 0x0011D640
    }
    Push(c, 0x7FDE34u);  // 004E0209 push 0x7FDE34
    c.ecx = c.esp + 0x20u;  // 004E020E lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004E0217);  // 004E0212 call 0x0011EB50
    Push(c, 0x0u);  // 004E0217 push 0x00
    Push(c, 0x0u);  // 004E0219 push 0x00
    Push(c, 0x0u);  // 004E021B push 0x00
    c.eax = c.esp + 0x28u;  // 004E021D lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 004E0221 push 0xD786B4C
    Push(c, c.eax);  // 004E0226 push eax
    W32(c.esp + 0x6Cu, 0x7u);  // 004E0227 mov dword ptr [esp+0x6C], 0x07
    CallAt(c, R32(0x9221C4u), 0x004E0235);  // 004E022F call [0x009221C4]
    c.esi = c.eax;  // 004E0235 mov esi, eax
    c.esp = c.esp + 0x14u;  // 004E0237 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 004E023A lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, c.esi);  // 004E023E mov [esp+0x10], esi
    W32(c.esp + 0x58u, c.edi);  // 004E0242 mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x004E024B);  // 004E0246 call 0x0011D640
    Push(c, c.esi);  // 004E024B push esi
    CallAt(c, R32(0x922214u), 0x004E0252);  // 004E024C call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004E0252 add esp, 0x04
    if (c.eax != 0) {  // 004E0257 jz 0x004E0414
        Push(c, 0x7F49D4u);  // 004E025D push 0x7F49D4
        c.ecx = c.esp + 0x18u;  // 004E0262 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x004E026B);  // 004E0266 call 0x0011EB50
        Push(c, 0x7FF604u);  // 004E026B push 0x7FF604
        c.ecx = c.esp + 0x1Cu;  // 004E0270 lea ecx, [esp+0x1C]
        W32(c.esp + 0x5Cu, 0x8u);  // 004E0274 mov dword ptr [esp+0x5C], 0x08
        CallAt(c, 0x0011EB50, 0x004E0281);  // 004E027C call 0x0011EB50
        SetLow8(c.ebx, 0x9u);  // 004E0281 mov bl, 0x09
        Push(c, 0x7F49D4u);  // 004E0283 push 0x7F49D4
        c.ecx = c.esp + 0x20u;  // 004E0288 lea ecx, [esp+0x20]
        W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 004E028C mov byte ptr [esp+0x5C], bl
        CallAt(c, 0x0011EB50, 0x004E0295);  // 004E0290 call 0x0011EB50
        c.ecx = c.esp + 0x44u;  // 004E0295 lea ecx, [esp+0x44]
        Push(c, c.esi);  // 004E0299 push esi
        Push(c, c.ecx);  // 004E029A push ecx
        W8(c.esp + 0x60u, uint8_t(0xAu));  // 004E029B mov byte ptr [esp+0x60], 0x0A
        CallAt(c, R32(0x922BA0u), 0x004E02A6);  // 004E02A0 call [0x00922BA0]
        c.edx = R32(c.eax);  // 004E02A6 mov edx, [eax]
        W32(c.esp + 0x34u, c.edx);  // 004E02A8 mov [esp+0x34], edx
        c.ecx = R32(c.eax + 0x4u);  // 004E02AC mov ecx, [eax+0x04]
        W32(c.esp + 0x38u, c.ecx);  // 004E02AF mov [esp+0x38], ecx
        c.edx = R32(c.eax + 0x8u);  // 004E02B3 mov edx, [eax+0x08]
        c.eax = c.esp + 0x40u;  // 004E02B6 lea eax, [esp+0x40]
        Push(c, c.esi);  // 004E02BA push esi
        Push(c, c.eax);  // 004E02BB push eax
        W32(c.esp + 0x44u, c.edx);  // 004E02BC mov [esp+0x44], edx
        CallAt(c, R32(0x922B20u), 0x004E02C6);  // 004E02C0 call [0x00922B20]
        c.ecx = R32(c.eax);  // 004E02C6 mov ecx, [eax]
        W32(c.esp + 0x30u, c.ecx);  // 004E02C8 mov [esp+0x30], ecx
        c.edx = R32(c.eax + 0x4u);  // 004E02CC mov edx, [eax+0x04]
        Push(c, 0x0u);  // 004E02CF push 0x00
        W32(c.esp + 0x38u, c.edx);  // 004E02D1 mov [esp+0x38], edx
        c.eax = R32(c.eax + 0x8u);  // 004E02D5 mov eax, [eax+0x08]
        c.ecx = c.esp + 0x40u;  // 004E02D8 lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 004E02DC push ecx
        c.edx = c.esp + 0x38u;  // 004E02DD lea edx, [esp+0x38]
        Push(c, c.edx);  // 004E02E1 push edx
        W32(c.esp + 0x44u, c.eax);  // 004E02E2 mov [esp+0x44], eax
        c.eax = c.esp + 0x30u;  // 004E02E6 lea eax, [esp+0x30]
        Push(c, c.eax);  // 004E02EA push eax
        c.ecx = c.esp + 0x38u;  // 004E02EB lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 004E02EF push ecx
        c.edx = c.esp + 0x40u;  // 004E02F0 lea edx, [esp+0x40]
        Push(c, c.edx);  // 004E02F4 push edx
        CallAt(c, R32(0x9222FCu), 0x004E02FB);  // 004E02F5 call [0x009222FC]
        c.esp = c.esp + 0x28u;  // 004E02FB add esp, 0x28
        c.ecx = c.esp + 0x1Cu;  // 004E02FE lea ecx, [esp+0x1C]
        c.esi = c.eax;  // 004E0302 mov esi, eax
        W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 004E0304 mov byte ptr [esp+0x58], bl
        CallAt(c, 0x0011D640, 0x004E030D);  // 004E0308 call 0x0011D640
        c.ecx = c.esp + 0x18u;  // 004E030D lea ecx, [esp+0x18]
        W8(c.esp + 0x58u, uint8_t(0x8u));  // 004E0311 mov byte ptr [esp+0x58], 0x08
        CallAt(c, 0x0011D640, 0x004E031B);  // 004E0316 call 0x0011D640
        c.ecx = c.esp + 0x14u;  // 004E031B lea ecx, [esp+0x14]
        W32(c.esp + 0x58u, c.edi);  // 004E031F mov [esp+0x58], edi
        CallAt(c, 0x0011D640, 0x004E0328);  // 004E0323 call 0x0011D640
        Push(c, 0x7FE3ACu);  // 004E0328 push 0x7FE3AC
        c.ecx = c.esp + 0x20u;  // 004E032D lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x004E0336);  // 004E0331 call 0x0011EB50
        Push(c, c.ecx);  // 004E0336 push ecx
        c.eax = c.esp + 0x20u;  // 004E0337 lea eax, [esp+0x20]
        c.ecx = c.esp;  // 004E033B mov ecx, esp
        W32(c.esp + 0x1Cu, c.esp);  // 004E033D mov [esp+0x1C], esp
        Push(c, c.eax);  // 004E0341 push eax
        W32(c.esp + 0x60u, 0xBu);  // 004E0342 mov dword ptr [esp+0x60], 0x0B
        CallAt(c, 0x0011D5E0, 0x004E034F);  // 004E034A call 0x0011D5E0
        Push(c, c.esi);  // 004E034F push esi
        CallAt(c, R32(0x922C1Cu), 0x004E0356);  // 004E0350 call [0x00922C1C]
        c.esp = c.esp + 0x8u;  // 004E0356 add esp, 0x08
        c.ecx = c.esp + 0x1Cu;  // 004E0359 lea ecx, [esp+0x1C]
        W32(c.esp + 0x58u, c.edi);  // 004E035D mov [esp+0x58], edi
        CallAt(c, 0x0011D640, 0x004E0366);  // 004E0361 call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 004E0366 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 004E036A push ecx
        c.ecx = c.esp + 0x14u;  // 004E036B lea ecx, [esp+0x14]
        CallAt(c, 0x00119E50, 0x004E0374);  // 004E036F call 0x00119E50
        Push(c, c.ecx);  // 004E0374 push ecx
        c.ecx = c.esp;  // 004E0375 mov ecx, esp
        W32(c.esp + 0x1Cu, c.esp);  // 004E0377 mov [esp+0x1C], esp
        Push(c, c.eax);  // 004E037B push eax
        W32(c.esp + 0x60u, 0xCu);  // 004E037C mov dword ptr [esp+0x60], 0x0C
        CallAt(c, 0x0011D5E0, 0x004E0389);  // 004E0384 call 0x0011D5E0
        Push(c, c.esi);  // 004E0389 push esi
        CallAt(c, R32(0x922B4Cu), 0x004E0390);  // 004E038A call [0x00922B4C]
        c.esp = c.esp + 0x8u;  // 004E0390 add esp, 0x08
        c.ecx = c.esp + 0x1Cu;  // 004E0393 lea ecx, [esp+0x1C]
        W32(c.esp + 0x58u, c.edi);  // 004E0397 mov [esp+0x58], edi
        CallAt(c, 0x0011D640, 0x004E03A0);  // 004E039B call 0x0011D640
        c.edx = R32(0x921D6Cu);  // 004E03A0 mov edx, [0x00921D6C]
        Push(c, 0x3E8u);  // 004E03A6 push 0x3E8
        Push(c, c.esi);  // 004E03AB push esi
        W32(c.edx + 0x8F4u, c.esi);  // 004E03AC mov [edx+0x8F4], esi
        CallAt(c, R32(0x922B94u), 0x004E03B8);  // 004E03B2 call [0x00922B94]
        c.eax = R32(0x922E88u);  // 004E03B8 mov eax, [0x00922E88]
        c.esp = c.esp + 0x8u;  // 004E03BD add esp, 0x08
        Push(c, c.eax);  // 004E03C0 push eax
        Push(c, c.ecx);  // 004E03C1 push ecx
        c.eax = c.esp;  // 004E03C2 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 004E03C4 mov [esp+0x24], esp
        W32(c.eax, c.esi);  // 004E03C8 mov [eax], esi
        CallAt(c, 0x004DC0A0, 0x004E03CF);  // 004E03CA call 0x004DC0A0
        c.esp = c.esp + 0x8u;  // 004E03CF add esp, 0x08
        Push(c, 0x7FDB60u);  // 004E03D2 push 0x7FDB60
        c.ecx = c.esp + 0x20u;  // 004E03D7 lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x004E03E0);  // 004E03DB call 0x0011EB50
        Push(c, c.eax);  // 004E03E0 push eax
        Push(c, c.ecx);  // 004E03E1 push ecx
        c.eax = c.esp;  // 004E03E2 mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 004E03E4 mov [esp+0x20], esp
        Push(c, 0x4DC750u);  // 004E03E8 push 0x4DC750
        Push(c, 0x0u);  // 004E03ED push 0x00
        Push(c, 0x0u);  // 004E03EF push 0x00
        Push(c, 0x0u);  // 004E03F1 push 0x00
        Push(c, 0x0u);  // 004E03F3 push 0x00
        W32(c.esp + 0x74u, 0xDu);  // 004E03F5 mov dword ptr [esp+0x74], 0x0D
        W32(c.eax, c.esi);  // 004E03FD mov [eax], esi
        CallAt(c, 0x0045A7C0, 0x004E0404);  // 004E03FF call 0x0045A7C0
        c.esp = c.esp + 0x1Cu;  // 004E0404 add esp, 0x1C
        c.ecx = c.esp + 0x1Cu;  // 004E0407 lea ecx, [esp+0x1C]
        W32(c.esp + 0x58u, c.edi);  // 004E040B mov [esp+0x58], edi
        CallAt(c, 0x0011D640, 0x004E0414);  // 004E040F call 0x0011D640
    }
    Push(c, 0x7FF5F4u);  // 004E0414 push 0x7FF5F4
    c.ecx = c.esp + 0x20u;  // 004E0419 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004E0422);  // 004E041D call 0x0011EB50
    Push(c, 0x0u);  // 004E0422 push 0x00
    Push(c, 0x0u);  // 004E0424 push 0x00
    Push(c, 0x0u);  // 004E0426 push 0x00
    c.ecx = c.esp + 0x28u;  // 004E0428 lea ecx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 004E042C push 0xD786B4C
    Push(c, c.ecx);  // 004E0431 push ecx
    W32(c.esp + 0x6Cu, 0xEu);  // 004E0432 mov dword ptr [esp+0x6C], 0x0E
    CallAt(c, R32(0x9221C4u), 0x004E0440);  // 004E043A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004E0440 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 004E0443 lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 004E0447 mov esi, eax
    W32(c.esp + 0x58u, c.edi);  // 004E0449 mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x004E0452);  // 004E044D call 0x0011D640
    Push(c, 0x7FF5E4u);  // 004E0452 push 0x7FF5E4
    c.ecx = c.esp + 0x20u;  // 004E0457 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004E0460);  // 004E045B call 0x0011EB50
    Push(c, 0x0u);  // 004E0460 push 0x00
    Push(c, 0x0u);  // 004E0462 push 0x00
    Push(c, 0x0u);  // 004E0464 push 0x00
    c.edx = c.esp + 0x28u;  // 004E0466 lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 004E046A push 0xD786B4C
    Push(c, c.edx);  // 004E046F push edx
    W32(c.esp + 0x6Cu, 0xFu);  // 004E0470 mov dword ptr [esp+0x6C], 0x0F
    CallAt(c, R32(0x9221C4u), 0x004E047E);  // 004E0478 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004E047E add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 004E0481 lea ecx, [esp+0x1C]
    c.ebx = c.eax;  // 004E0485 mov ebx, eax
    W32(c.esp + 0x58u, c.edi);  // 004E0487 mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x004E0490);  // 004E048B call 0x0011D640
    Push(c, c.esi);  // 004E0490 push esi
    CallAt(c, R32(0x922214u), 0x004E0497);  // 004E0491 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004E0497 add esp, 0x04
    if (c.eax == 0) goto loc_004E0515;  // 004E049C jz 0x004E0515
    Push(c, c.esi);  // 004E049E push esi
    CallAt(c, R32(0x922214u), 0x004E04A5);  // 004E049F call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004E04A5 add esp, 0x04
    if (c.eax == 0) goto loc_004E0515;  // 004E04AA jz 0x004E0515
    Push(c, 0xCu);  // 004E04AC push 0x0C
    CallAt(c, R32(0x922928u), 0x004E04B4);  // 004E04AE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004E04B4 add esp, 0x04
    if (c.eax != 0) {  // 004E04B9 jz 0x004E04CD
        W32(c.eax, 0x7F5BA0u);  // 004E04BB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4B4E30u);  // 004E04C1 mov dword ptr [eax+0x04], 0x4B4E30
        W32(c.eax + 0x8u, c.esi);  // 004E04C8 mov [eax+0x08], esi
        goto loc_004E04CF;  // 004E04CB jmp 0x004E04CF
    }
    c.eax = 0u;  // 004E04CD xor eax, eax
loc_004E04CF:
    Push(c, 0x0u);  // 004E04CF push 0x00
    Push(c, c.eax);  // 004E04D1 push eax
    Push(c, c.esi);  // 004E04D2 push esi
    Push(c, 0x0u);  // 004E04D3 push 0x00
    Push(c, 0x0u);  // 004E04D5 push 0x00
    Push(c, 0x0u);  // 004E04D7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004E04DF);  // 004E04D9 call [0x0092216C]
    Push(c, 0xCu);  // 004E04DF push 0x0C
    CallAt(c, R32(0x922928u), 0x004E04E7);  // 004E04E1 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 004E04E7 add esp, 0x1C
    if (c.eax != 0) {  // 004E04EC jz 0x004E0500
        W32(c.eax, 0x7F5BA0u);  // 004E04EE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4B4E30u);  // 004E04F4 mov dword ptr [eax+0x04], 0x4B4E30
        W32(c.eax + 0x8u, c.ebx);  // 004E04FB mov [eax+0x08], ebx
        goto loc_004E0502;  // 004E04FE jmp 0x004E0502
    }
    c.eax = 0u;  // 004E0500 xor eax, eax
loc_004E0502:
    Push(c, 0x0u);  // 004E0502 push 0x00
    Push(c, c.eax);  // 004E0504 push eax
    Push(c, c.ebx);  // 004E0505 push ebx
    Push(c, 0x0u);  // 004E0506 push 0x00
    Push(c, 0x0u);  // 004E0508 push 0x00
    Push(c, 0x0u);  // 004E050A push 0x00
    CallAt(c, R32(0x92216Cu), 0x004E0512);  // 004E050C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004E0512 add esp, 0x18
loc_004E0515:
    Push(c, 0x7FF5CCu);  // 004E0515 push 0x7FF5CC
    c.ecx = c.esp + 0x20u;  // 004E051A lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004E0523);  // 004E051E call 0x0011EB50
    Push(c, 0x0u);  // 004E0523 push 0x00
    Push(c, 0x0u);  // 004E0525 push 0x00
    Push(c, 0x0u);  // 004E0527 push 0x00
    c.eax = c.esp + 0x28u;  // 004E0529 lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 004E052D push 0xD786B4C
    Push(c, c.eax);  // 004E0532 push eax
    W32(c.esp + 0x6Cu, 0x10u);  // 004E0533 mov dword ptr [esp+0x6C], 0x10
    CallAt(c, R32(0x9221C4u), 0x004E0541);  // 004E053B call [0x009221C4]
    Push(c, 0x0u);  // 004E0541 push 0x00
    Push(c, c.eax);  // 004E0543 push eax
    CallAt(c, R32(0x922520u), 0x004E054A);  // 004E0544 call [0x00922520]
    c.esp = c.esp + 0x1Cu;  // 004E054A add esp, 0x1C
    c.ecx = c.esp + 0x1Cu;  // 004E054D lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 004E0551 mov esi, eax
    W32(c.esp + 0x58u, c.edi);  // 004E0553 mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x004E055C);  // 004E0557 call 0x0011D640
    Push(c, c.esi);  // 004E055C push esi
    CallAt(c, R32(0x922214u), 0x004E0563);  // 004E055D call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004E0563 add esp, 0x04
    if (c.eax != 0) {  // 004E0568 jz 0x004E05A8
        Push(c, 0x7FEB80u);  // 004E056A push 0x7FEB80
        c.ecx = c.esp + 0x20u;  // 004E056F lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x004E0578);  // 004E0573 call 0x0011EB50
        Push(c, c.ecx);  // 004E0578 push ecx
        c.edx = c.esp + 0x20u;  // 004E0579 lea edx, [esp+0x20]
        c.ecx = c.esp;  // 004E057D mov ecx, esp
        W32(c.esp + 0x1Cu, c.esp);  // 004E057F mov [esp+0x1C], esp
        Push(c, c.edx);  // 004E0583 push edx
        W32(c.esp + 0x60u, 0x11u);  // 004E0584 mov dword ptr [esp+0x60], 0x11
        CallAt(c, 0x0011D5E0, 0x004E0591);  // 004E058C call 0x0011D5E0
        Push(c, c.esi);  // 004E0591 push esi
        CallAt(c, R32(0x922B54u), 0x004E0598);  // 004E0592 call [0x00922B54]
        c.esp = c.esp + 0x8u;  // 004E0598 add esp, 0x08
        c.ecx = c.esp + 0x1Cu;  // 004E059B lea ecx, [esp+0x1C]
        W32(c.esp + 0x58u, c.edi);  // 004E059F mov [esp+0x58], edi
        CallAt(c, 0x0011D640, 0x004E05A8);  // 004E05A3 call 0x0011D640
    }
    c.eax = R32(0x921D6Cu);  // 004E05A8 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004E05AF jz 0x004E05B6
        c.eax = c.eax + 0x4u;  // 004E05B1 add eax, 0x04
        goto loc_004E05B8;  // 004E05B4 jmp 0x004E05B8
    }
    c.eax = 0u;  // 004E05B6 xor eax, eax
loc_004E05B8:
    c.esi = R32(c.eax);  // 004E05B8 mov esi, [eax]
    Push(c, 0xCu);  // 004E05BA push 0x0C
    CallAt(c, R32(0x922928u), 0x004E05C2);  // 004E05BC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004E05C2 add esp, 0x04
    if (c.eax != 0) {  // 004E05C7 jz 0x004E05DB
        W32(c.eax, 0x7F5BA0u);  // 004E05C9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4DDB50u);  // 004E05CF mov dword ptr [eax+0x04], 0x4DDB50
        W32(c.eax + 0x8u, c.esi);  // 004E05D6 mov [eax+0x08], esi
        goto loc_004E05DD;  // 004E05D9 jmp 0x004E05DD
    }
    c.eax = 0u;  // 004E05DB xor eax, eax
loc_004E05DD:
    Push(c, 0x0u);  // 004E05DD push 0x00
    Push(c, c.eax);  // 004E05DF push eax
    Push(c, c.esi);  // 004E05E0 push esi
    Push(c, 0x0u);  // 004E05E1 push 0x00
    Push(c, 0x0u);  // 004E05E3 push 0x00
    Push(c, 0x0u);  // 004E05E5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004E05ED);  // 004E05E7 call [0x0092216C]
    Push(c, 0xCu);  // 004E05ED push 0x0C
    CallAt(c, R32(0x922928u), 0x004E05F5);  // 004E05EF call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 004E05F5 add esp, 0x1C
    if (c.eax != 0) {  // 004E05FA jz 0x004E060E
        W32(c.eax, 0x7F5BA0u);  // 004E05FC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4C1930u);  // 004E0602 mov dword ptr [eax+0x04], 0x4C1930
        W32(c.eax + 0x8u, c.ebp);  // 004E0609 mov [eax+0x08], ebp
        goto loc_004E0610;  // 004E060C jmp 0x004E0610
    }
    c.eax = 0u;  // 004E060E xor eax, eax
loc_004E0610:
    Push(c, 0x0u);  // 004E0610 push 0x00
    Push(c, c.eax);  // 004E0612 push eax
    Push(c, c.ebp);  // 004E0613 push ebp
    Push(c, 0x0u);  // 004E0614 push 0x00
    Push(c, 0x0u);  // 004E0616 push 0x00
    Push(c, 0x0u);  // 004E0618 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004E0620);  // 004E061A call [0x0092216C]
    c.eax = R32(0x921D6Cu);  // 004E0620 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004E0625 add esp, 0x18
    if (c.eax != 0) {  // 004E062A jz 0x004E0631
        c.ecx = c.eax + 0x4u;  // 004E062C lea ecx, [eax+0x04]
        goto loc_004E0633;  // 004E062F jmp 0x004E0633
    }
    c.ecx = 0u;  // 004E0631 xor ecx, ecx
loc_004E0633:
    c.eax = 0x22C35715u;  // 004E0633 mov eax, 0x22C35715
    Push(c, c.eax);  // 004E0638 push eax
    Push(c, c.ecx);  // 004E0639 push ecx
    c.ecx = R32(c.ecx);  // 004E063A mov ecx, [ecx]
    c.eax = c.esp;  // 004E063C mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004E063E mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 004E0642 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004E0649);  // 004E0644 call 0x0011E570
    c.eax = R32(0x921D6Cu);  // 004E0649 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E064E add esp, 0x08
    if (c.eax != 0) {  // 004E0653 jz 0x004E065A
        c.eax = c.eax + 0x4u;  // 004E0655 add eax, 0x04
        goto loc_004E065C;  // 004E0658 jmp 0x004E065C
    }
    c.eax = 0u;  // 004E065A xor eax, eax
loc_004E065C:
    c.edx = R32(c.eax);  // 004E065C mov edx, [eax]
    Push(c, 0xB2CD278Eu);  // 004E065E push 0xB2CD278E
    Push(c, c.edx);  // 004E0663 push edx
    CallAt(c, R32(0x9221A4u), 0x004E066A);  // 004E0664 call [0x009221A4]
    Push(c, 0x40000000u);  // 004E066A push 0x40000000
    CallAt(c, 0x0011E4F0, 0x004E0674);  // 004E066F call 0x0011E4F0
    c.eax = R32(0x921D6Cu);  // 004E0674 mov eax, [0x00921D6C]
    c.esp = c.esp + 0xCu;  // 004E0679 add esp, 0x0C
    if (c.eax != 0) {  // 004E067E jz 0x004E0685
        c.eax = c.eax + 0x4u;  // 004E0680 add eax, 0x04
        goto loc_004E0687;  // 004E0683 jmp 0x004E0687
    }
    c.eax = 0u;  // 004E0685 xor eax, eax
loc_004E0687:
    c.eax = R32(c.eax);  // 004E0687 mov eax, [eax]
    Push(c, 0x30406B07u);  // 004E0689 push 0x30406B07
    Push(c, c.eax);  // 004E068E push eax
    CallAt(c, R32(0x9221A4u), 0x004E0695);  // 004E068F call [0x009221A4]
    c.eax = R32(0x921D6Cu);  // 004E0695 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E069A add esp, 0x08
    if (c.eax != 0) {  // 004E069F jz 0x004E06A6
        c.eax = c.eax + 0x4u;  // 004E06A1 add eax, 0x04
        goto loc_004E06A8;  // 004E06A4 jmp 0x004E06A8
    }
    c.eax = 0u;  // 004E06A6 xor eax, eax
loc_004E06A8:
    c.esi = R32(c.eax);  // 004E06A8 mov esi, [eax]
    Push(c, 0xCu);  // 004E06AA push 0x0C
    CallAt(c, R32(0x922928u), 0x004E06B2);  // 004E06AC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004E06B2 add esp, 0x04
    if (c.eax != 0) {  // 004E06B7 jz 0x004E06CB
        W32(c.eax, 0x7F5BA0u);  // 004E06B9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4C1970u);  // 004E06BF mov dword ptr [eax+0x04], 0x4C1970
        W32(c.eax + 0x8u, c.esi);  // 004E06C6 mov [eax+0x08], esi
        goto loc_004E06CD;  // 004E06C9 jmp 0x004E06CD
    }
    c.eax = 0u;  // 004E06CB xor eax, eax
loc_004E06CD:
    Push(c, 0x0u);  // 004E06CD push 0x00
    Push(c, c.eax);  // 004E06CF push eax
    Push(c, c.esi);  // 004E06D0 push esi
    Push(c, 0x0u);  // 004E06D1 push 0x00
    Push(c, 0x0u);  // 004E06D3 push 0x00
    Push(c, 0x0u);  // 004E06D5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004E06DD);  // 004E06D7 call [0x0092216C]
    c.ecx = R32(c.esp + 0x68u);  // 004E06DD mov ecx, [esp+0x68]
    c.esp = c.esp + 0x18u;  // 004E06E1 add esp, 0x18
    c.edi = Pop(c);  // 004E06E4 pop edi
    c.esi = Pop(c);  // 004E06E5 pop esi
    c.ebp = Pop(c);  // 004E06E6 pop ebp
    W32(c.fs_base, c.ecx);  // 004E06E7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004E06EE pop ebx
    c.esp = c.esp + 0x4Cu;  // 004E06EF add esp, 0x4C
    return Ret(c);  // 004E06F2 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004C8230) { decomp::BroLvl_tunisia_Event7FlakObjective_WaitLoop_4C8230(ctx); }
DECOMP_FUNC(004C834D) { decomp::BroLvl_tunisia_Event7FlakObjective_WaitLoop_4C834D(ctx); }
DECOMP_FUNC(004CF3ED) { decomp::BroLvl_tunisia_TurretThink_WaitLoop_4CF3ED(ctx); }
DECOMP_FUNC(004D3310) { decomp::BroLvl_tunisia_Event7Panzers_WaitTillLoop_4D3310(ctx); }
DECOMP_FUNC(004D3D20) { decomp::BroLvl_tunisia_Event7Panzers_WaitTillLoop_4D3D20(ctx); }
DECOMP_FUNC(004D4850) { decomp::BroLvl_tunisia__event6_EnemyReinforcements_WaitFrames_4D4850(ctx); }
DECOMP_FUNC(004D7A90) { decomp::BroLvl_tunisia_SkipToDropoff2_WaitOnObject_4D7A90(ctx); }
DECOMP_FUNC(004D8F70) { decomp::BroLvl_tunisia_SkipToDropoff4_WaitTillLoop_4D8F70(ctx); }
DECOMP_FUNC(004D9389) { decomp::BroLvl_tunisia_SkipToDropoff4_WaitLoop_4D9389(ctx); }
DECOMP_FUNC(004DE2A0) { decomp::BroLvl_tunisia_SkipToEvent7_WaitOnObject_4DE2A0(ctx); }
DECOMP_FUNC(004DFF40) { decomp::BroLvl_tunisia_WaitTill_4DFF40(ctx); }
