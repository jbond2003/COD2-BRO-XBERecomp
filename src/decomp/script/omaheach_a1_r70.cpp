// script / OMAHEACH mission section, agent 1 round 70: omaheach level script functions (one per code shape; the functions of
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

// BroLvl_omaha_beach_SetupSquadArrays (006B81F0): calls ScrHandle_GetString2B48, ScriptString_Release, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, DynArray_Reserve12_PROLOGUE, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, Vec3_SetScaled; the script interface's 0x922B20, 0x9221C4, 0x922214, 0x922268, 0x922284, 0x922290, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_omaha_beach_SetupSquadArrays(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, 0xFFFFFFFFu);  // 006B81F0 push 0xFFFFFFFF
    Push(c, 0x35E296u);  // 006B81F2 push 0x35E296
    c.eax = R32(c.fs_base);  // 006B81F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006B81FD push eax
    W32(c.fs_base, c.esp);  // 006B81FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x138u;  // 006B8205 sub esp, 0x138
    Push(c, c.ebx);  // 006B820B push ebx
    Push(c, c.ebp);  // 006B820C push ebp
    Push(c, c.esi);  // 006B820D push esi
    Push(c, c.edi);  // 006B820E push edi
    c.eax = c.esp + 0x1Cu;  // 006B820F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006B8213 push eax
    c.ecx = c.esp + 0x15Cu;  // 006B8214 lea ecx, [esp+0x15C]
    CallAt(c, 0x00119E50, 0x006B8220);  // 006B821B call 0x00119E50
    c.ecx = R32(c.eax);  // 006B8220 mov ecx, [eax]
    c.ebx = 0u;  // 006B8222 xor ebx, ebx
    ua = c.ecx; ub = c.ebx;
    c.ecx = c.esp + 0x1Cu;  // 006B8226 lea ecx, [esp+0x1C]
    W8(c.esp + 0x13u, uint8_t((ua == ub) ? 1u : 0u));  // 006B822A setz byte ptr [esp+0x13]
    CallAt(c, 0x0011D640, 0x006B8234);  // 006B822F call 0x0011D640
    if (uint32_t(R8(c.esp + 0x13u)) != (c.ebx & 0xFF)) goto loc_006B8BD1;  // 006B8238 jnz 0x006B8BD1
    c.esi = R32(c.esp + 0x158u);  // 006B823E mov esi, [esp+0x158]
    c.ecx = c.esp + 0x90u;  // 006B8245 lea ecx, [esp+0x90]
    Push(c, c.esi);  // 006B824C push esi
    Push(c, c.ecx);  // 006B824D push ecx
    CallAt(c, R32(0x922B20u), 0x006B8254);  // 006B824E call [0x00922B20]
    c.edx = R32(c.eax + 0x8u);  // 006B8254 mov edx, [eax+0x08]
    c.edi = R32(c.eax);  // 006B8257 mov edi, [eax]
    c.ebp = R32(c.eax + 0x4u);  // 006B8259 mov ebp, [eax+0x04]
    Push(c, c.esi);  // 006B825C push esi
    W32(c.esp + 0x80u, c.edx);  // 006B825D mov [esp+0x80], edx
    CallAt(c, 0x0011DB20, 0x006B8269);  // 006B8264 call 0x0011DB20
    c.esp = c.esp + 0xCu;  // 006B8269 add esp, 0x0C
    if (c.eax == c.ebx) {  // 006B826E jnz 0x006B8275
        c.eax = 0x922E94u;  // 006B8270 mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006B8275 push 0x1CD93
    c.ecx = c.eax;  // 006B827A mov ecx, eax
    CallAt(c, 0x00602A40, 0x006B8281);  // 006B827C call 0x00602A40
    c.esi = c.eax;  // 006B8281 mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 006B8286 jnbe 0x006B8293
        Push(c, 0x4u);  // 006B8288 push 0x04
        Push(c, 0x1u);  // 006B828A push 0x01
        c.ecx = c.esi;  // 006B828C mov ecx, esi
        CallAt(c, 0x0045CDE0, 0x006B8293);  // 006B828E call 0x0045CDE0
    }
    c.eax = R32(c.esi);  // 006B8293 mov eax, [esi]
    c.ecx = R32(c.esp + 0x74u);  // 006B8295 mov ecx, [esp+0x74]
    W32(c.eax, c.edi);  // 006B8299 mov [eax], edi
    W32(c.eax + 0x4u, c.ebp);  // 006B829B mov [eax+0x04], ebp
    c.edx = c.esp + 0x1Cu;  // 006B829E lea edx, [esp+0x1C]
    W32(c.eax + 0x8u, c.ecx);  // 006B82A2 mov [eax+0x08], ecx
    Push(c, c.edx);  // 006B82A5 push edx
    c.ecx = c.esp + 0x15Cu;  // 006B82A6 lea ecx, [esp+0x15C]
    CallAt(c, 0x00119E50, 0x006B82B2);  // 006B82AD call 0x00119E50
    Push(c, c.ebx);  // 006B82B2 push ebx
    Push(c, c.ebx);  // 006B82B3 push ebx
    Push(c, c.ebx);  // 006B82B4 push ebx
    Push(c, 0xD786B4Cu);  // 006B82B5 push 0xD786B4C
    Push(c, c.eax);  // 006B82BA push eax
    W32(c.esp + 0x164u, c.ebx);  // 006B82BB mov [esp+0x164], ebx
    CallAt(c, R32(0x9221C4u), 0x006B82C8);  // 006B82C2 call [0x009221C4]
    c.esi = c.eax;  // 006B82C8 mov esi, eax
    c.esp = c.esp + 0x14u;  // 006B82CA add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 006B82CD lea ecx, [esp+0x1C]
    W32(c.esp + 0x18u, c.esi);  // 006B82D1 mov [esp+0x18], esi
    W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 006B82D5 mov dword ptr [esp+0x150], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006B82E5);  // 006B82E0 call 0x0011D640
    LoadSS(c, 0, R32(0x922EB8u));  // 006B82E5 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 006B82ED push esi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006B82EE movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006B82F4 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006B82FA movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922214u), 0x006B8306);  // 006B8300 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006B8306 add esp, 0x04
    if (c.eax == 0) goto loc_006B8B91;  // 006B830B jz 0x006B8B91
loc_006B8311:
    c.edi = R32(c.esp + 0x158u);  // 006B8311 mov edi, [esp+0x158]
    Push(c, c.edi);  // 006B8318 push edi
    CallAt(c, 0x0011DB20, 0x006B831E);  // 006B8319 call 0x0011DB20
    c.esi = c.eax;  // 006B831E mov esi, eax
    c.esp = c.esp + 0x4u;  // 006B8320 add esp, 0x04
    if (c.esi == c.ebx) {  // 006B8325 jnz 0x006B832C
        c.esi = 0x922E94u;  // 006B8327 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006B832C push 0x1CD93
    c.ecx = c.esi;  // 006B8331 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006B8338);  // 006B8333 call 0x0011DB70
    if (c.eax != c.ebx) goto loc_006B8380;  // 006B833A jnz 0x006B8380
    W32(c.esp + 0xCCu, c.ebx);  // 006B833C mov [esp+0xCC], ebx
    W32(c.esp + 0xD0u, c.ebx);  // 006B8343 mov [esp+0xD0], ebx
    W32(c.esp + 0xD4u, c.ebx);  // 006B834A mov [esp+0xD4], ebx
    c.eax = c.esp + 0xCCu;  // 006B8351 lea eax, [esp+0xCC]
    Push(c, c.eax);  // 006B8358 push eax
    Push(c, 0x1CD93u);  // 006B8359 push 0x1CD93
    c.ecx = c.esi;  // 006B835E mov ecx, esi
    W32(c.esp + 0x158u, 0x1u);  // 006B8360 mov dword ptr [esp+0x158], 0x01
    CallAt(c, 0x006029C0, 0x006B8370);  // 006B836B call 0x006029C0
    W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 006B8370 mov dword ptr [esp+0x150], 0xFFFFFFFF
    goto loc_006B8380;  // 006B837B jmp 0x006B8380
loc_006B8380:
    c.eax = R32(c.eax);  // 006B8380 mov eax, [eax]
    c.ebp = R32(c.eax + 0x8u);  // 006B8382 mov ebp, [eax+0x08]
    Push(c, c.edi);  // 006B8385 push edi
    CallAt(c, 0x0011DB20, 0x006B838B);  // 006B8386 call 0x0011DB20
    c.esi = c.eax;  // 006B838B mov esi, eax
    c.esp = c.esp + 0x4u;  // 006B838D add esp, 0x04
    if (c.esi == c.ebx) {  // 006B8392 jnz 0x006B8399
        c.esi = 0x922E94u;  // 006B8394 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006B8399 push 0x1CD93
    c.ecx = c.esi;  // 006B839E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006B83A5);  // 006B83A0 call 0x0011DB70
    if (c.eax == c.ebx) {  // 006B83A7 jnz 0x006B83E8
        W32(c.esp + 0xE4u, c.ebx);  // 006B83A9 mov [esp+0xE4], ebx
        W32(c.esp + 0xE8u, c.ebx);  // 006B83B0 mov [esp+0xE8], ebx
        W32(c.esp + 0xECu, c.ebx);  // 006B83B7 mov [esp+0xEC], ebx
        c.ecx = c.esp + 0xE4u;  // 006B83BE lea ecx, [esp+0xE4]
        Push(c, c.ecx);  // 006B83C5 push ecx
        Push(c, 0x1CD93u);  // 006B83C6 push 0x1CD93
        c.ecx = c.esi;  // 006B83CB mov ecx, esi
        W32(c.esp + 0x158u, 0x2u);  // 006B83CD mov dword ptr [esp+0x158], 0x02
        CallAt(c, 0x006029C0, 0x006B83DD);  // 006B83D8 call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 006B83DD mov dword ptr [esp+0x150], 0xFFFFFFFF
    }
    c.edi = R32(c.eax);  // 006B83E8 mov edi, [eax]
    c.eax = R32(c.edi + 0x8u);  // 006B83EA mov eax, [edi+0x08]
    c.esi = c.ebp - 0x1u;  // 006B83ED lea esi, [ebp-0x01]
    if (c.esi < c.eax) {  // 006B83F2 jnb 0x006B83FE
        c.eax = R32(c.edi);  // 006B83F4 mov eax, [edi]
        c.edx = c.esi + c.esi * 2;  // 006B83F6 lea edx, [esi+esi*2]
        c.esi = c.eax + c.edx * 4;  // 006B83F9 lea esi, [eax+edx*4]
        goto loc_006B8415;  // 006B83FC jmp 0x006B8415
    }
    c.ecx = c.esi + 0x4u;  // 006B83FE lea ecx, [esi+0x04]
    Push(c, c.ecx);  // 006B8401 push ecx
    c.edx = c.esi + 0x1u;  // 006B8402 lea edx, [esi+0x01]
    Push(c, c.edx);  // 006B8405 push edx
    c.ecx = c.edi;  // 006B8406 mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x006B840D);  // 006B8408 call 0x0045CDE0
    c.ecx = R32(c.edi);  // 006B840D mov ecx, [edi]
    c.eax = c.esi + c.esi * 2;  // 006B840F lea eax, [esi+esi*2]
    c.esi = c.ecx + c.eax * 4;  // 006B8412 lea esi, [ecx+eax*4]
loc_006B8415:
    c.edx = R32(c.esp + 0x18u);  // 006B8415 mov edx, [esp+0x18]
    Push(c, c.edx);  // 006B8419 push edx
    c.eax = c.esp + 0x11Cu;  // 006B841A lea eax, [esp+0x11C]
    Push(c, c.eax);  // 006B8421 push eax
    CallAt(c, R32(0x922B20u), 0x006B8428);  // 006B8422 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006B8428 mov ecx, [eax]
    W32(c.esp + 0x110u, c.ecx);  // 006B842A mov [esp+0x110], ecx
    c.edx = R32(c.eax + 0x4u);  // 006B8431 mov edx, [eax+0x04]
    W32(c.esp + 0x114u, c.edx);  // 006B8434 mov [esp+0x114], edx
    c.eax = R32(c.eax + 0x8u);  // 006B843B mov eax, [eax+0x08]
    c.ecx = c.esp + 0x110u;  // 006B843E lea ecx, [esp+0x110]
    Push(c, c.esi);  // 006B8445 push esi
    Push(c, c.ecx);  // 006B8446 push ecx
    W32(c.esp + 0x120u, c.eax);  // 006B8447 mov [esp+0x120], eax
    CallAt(c, R32(0x922268u), 0x006B8454);  // 006B844E call [0x00922268]
    c.edx = R32(c.esp + 0x168u);  // 006B8454 mov edx, [esp+0x168]
    FstpF(c, c.esp + 0x48u);  // 006B845B fstp [esp+0x48]
    Push(c, c.edx);  // 006B845F push edx
    CallAt(c, 0x0011DB20, 0x006B8465);  // 006B8460 call 0x0011DB20
    c.esi = c.eax;  // 006B8465 mov esi, eax
    c.esp = c.esp + 0x14u;  // 006B8467 add esp, 0x14
    if (c.esi == c.ebx) {  // 006B846C jnz 0x006B8473
        c.esi = 0x922E94u;  // 006B846E mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006B8473 push 0x1CD93
    c.ecx = c.esi;  // 006B8478 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006B847F);  // 006B847A call 0x0011DB70
    if (c.eax == c.ebx) {  // 006B8481 jnz 0x006B84C2
        W32(c.esp + 0xC0u, c.ebx);  // 006B8483 mov [esp+0xC0], ebx
        W32(c.esp + 0xC4u, c.ebx);  // 006B848A mov [esp+0xC4], ebx
        W32(c.esp + 0xC8u, c.ebx);  // 006B8491 mov [esp+0xC8], ebx
        c.eax = c.esp + 0xC0u;  // 006B8498 lea eax, [esp+0xC0]
        Push(c, c.eax);  // 006B849F push eax
        Push(c, 0x1CD93u);  // 006B84A0 push 0x1CD93
        c.ecx = c.esi;  // 006B84A5 mov ecx, esi
        W32(c.esp + 0x158u, 0x3u);  // 006B84A7 mov dword ptr [esp+0x158], 0x03
        CallAt(c, 0x006029C0, 0x006B84B7);  // 006B84B2 call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 006B84B7 mov dword ptr [esp+0x150], 0xFFFFFFFF
    }
    c.ecx = R32(c.esp + 0x158u);  // 006B84C2 mov ecx, [esp+0x158]
    c.eax = R32(c.eax);  // 006B84C9 mov eax, [eax]
    c.ebp = R32(c.eax + 0x8u);  // 006B84CB mov ebp, [eax+0x08]
    Push(c, c.ecx);  // 006B84CE push ecx
    CallAt(c, 0x0011DB20, 0x006B84D4);  // 006B84CF call 0x0011DB20
    c.esi = c.eax;  // 006B84D4 mov esi, eax
    c.esp = c.esp + 0x4u;  // 006B84D6 add esp, 0x04
    if (c.esi == c.ebx) {  // 006B84DB jnz 0x006B84E2
        c.esi = 0x922E94u;  // 006B84DD mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006B84E2 push 0x1CD93
    c.ecx = c.esi;  // 006B84E7 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006B84EE);  // 006B84E9 call 0x0011DB70
    if (c.eax == c.ebx) {  // 006B84F0 jnz 0x006B8531
        W32(c.esp + 0x9Cu, c.ebx);  // 006B84F2 mov [esp+0x9C], ebx
        W32(c.esp + 0xA0u, c.ebx);  // 006B84F9 mov [esp+0xA0], ebx
        W32(c.esp + 0xA4u, c.ebx);  // 006B8500 mov [esp+0xA4], ebx
        c.edx = c.esp + 0x9Cu;  // 006B8507 lea edx, [esp+0x9C]
        Push(c, c.edx);  // 006B850E push edx
        Push(c, 0x1CD93u);  // 006B850F push 0x1CD93
        c.ecx = c.esi;  // 006B8514 mov ecx, esi
        W32(c.esp + 0x158u, 0x4u);  // 006B8516 mov dword ptr [esp+0x158], 0x04
        CallAt(c, 0x006029C0, 0x006B8526);  // 006B8521 call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 006B8526 mov dword ptr [esp+0x150], 0xFFFFFFFF
    }
    c.edi = R32(c.eax);  // 006B8531 mov edi, [eax]
    c.eax = R32(c.edi + 0x8u);  // 006B8533 mov eax, [edi+0x08]
    c.esi = c.ebp - 0x1u;  // 006B8536 lea esi, [ebp-0x01]
    if (c.esi < c.eax) {  // 006B853B jnb 0x006B8547
        c.ecx = R32(c.edi);  // 006B853D mov ecx, [edi]
        c.eax = c.esi + c.esi * 2;  // 006B853F lea eax, [esi+esi*2]
        c.eax = c.ecx + c.eax * 4;  // 006B8542 lea eax, [ecx+eax*4]
        goto loc_006B855E;  // 006B8545 jmp 0x006B855E
    }
    c.edx = c.esi + 0x4u;  // 006B8547 lea edx, [esi+0x04]
    Push(c, c.edx);  // 006B854A push edx
    c.eax = c.esi + 0x1u;  // 006B854B lea eax, [esi+0x01]
    Push(c, c.eax);  // 006B854E push eax
    c.ecx = c.edi;  // 006B854F mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x006B8556);  // 006B8551 call 0x0045CDE0
    c.edx = R32(c.edi);  // 006B8556 mov edx, [edi]
    c.ecx = c.esi + c.esi * 2;  // 006B8558 lea ecx, [esi+esi*2]
    c.eax = c.edx + c.ecx * 4;  // 006B855B lea eax, [edx+ecx*4]
loc_006B855E:
    c.ecx = R32(c.eax);  // 006B855E mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006B8560 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006B8563 mov eax, [eax+0x08]
    W32(c.esp + 0x2Cu, c.ecx);  // 006B8566 mov [esp+0x2C], ecx
    c.ecx = R32(c.esp + 0x38u);  // 006B856A mov ecx, [esp+0x38]
    W32(c.esp + 0x14u, c.ecx);  // 006B856E mov [esp+0x14], ecx
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 006B8572 movss xmm0, dword ptr [esp+0x14]
    fa = c.xmm[0].f[0]; fb = F(0x83EBB8u);
    W32(c.esp + 0x30u, c.edx);  // 006B857F mov [esp+0x30], edx
    W32(c.esp + 0x34u, c.eax);  // 006B8583 mov [esp+0x34], eax
    if (fa > fb) {  // 006B8587 jbe 0x006B8590
        c.eax = 0x1u;  // 006B8589 mov eax, 0x01
        goto loc_006B8592;  // 006B858E jmp 0x006B8592
    }
    c.eax = 0u;  // 006B8590 xor eax, eax
loc_006B8592:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006B8592 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 006B859D lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006B89CD;  // 006B85A1 jnp 0x006B89CD
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 006B85A7 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F028u));  // 006B85AD mulss xmm0, [0x0083F028]
    c.ecx = R32(0x922EC0u);  // 006B85B5 mov ecx, [0x00922EC0]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 006B85BB cvttss2si eax, xmm0
    ua = c.eax; ub = c.ecx;
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006B85C1 cvtsi2ss xmm0, eax
    if (ua == ub) {  // 006B85C5 jnz 0x006B85CF
        LoadSS(c, 0, R32(0x922EACu));  // 006B85C7 movss xmm0, dword ptr [0x00922EAC]
    }
    c.edx = R32(c.esp + 0x18u);  // 006B85CF mov edx, [esp+0x18]
    Push(c, c.edx);  // 006B85D3 push edx
    c.eax = c.esp + 0x134u;  // 006B85D4 lea eax, [esp+0x134]
    Push(c, c.eax);  // 006B85DB push eax
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006B85DC movss [esp+0x24], xmm0
    CallAt(c, R32(0x922B20u), 0x006B85E8);  // 006B85E2 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006B85E8 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006B85EA mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006B85ED mov eax, [eax+0x08]
    W32(c.esp + 0x84u, c.ecx);  // 006B85F0 mov [esp+0x84], ecx
    LoadSS(c, 2, R32(c.esp + 0x84u));  // 006B85F7 movss xmm2, dword ptr [esp+0x84]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x34u);  // 006B8600 subss xmm2, [esp+0x34]
    W32(c.esp + 0x88u, c.edx);  // 006B8606 mov [esp+0x88], edx
    LoadSS(c, 1, R32(c.esp + 0x88u));  // 006B860D movss xmm1, dword ptr [esp+0x88]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x38u);  // 006B8616 subss xmm1, [esp+0x38]
    W32(c.esp + 0x8Cu, c.eax);  // 006B861C mov [esp+0x8C], eax
    LoadSS(c, 0, R32(c.esp + 0x8Cu));  // 006B8623 movss xmm0, dword ptr [esp+0x8C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x3Cu);  // 006B862C subss xmm0, [esp+0x3C]
    c.ecx = c.esp + 0xE0u;  // 006B8632 lea ecx, [esp+0xE0]
    Push(c, c.ecx);  // 006B8639 push ecx
    c.edx = c.esp + 0x48u;  // 006B863A lea edx, [esp+0x48]
    W32(c.esp + 0xECu, c.xmm[0].u[0]);  // 006B863E movss [esp+0xEC], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 006B8647 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 006B864F push edx
    W32(c.esp + 0xE8u, c.xmm[2].u[0]);  // 006B8650 movss [esp+0xE8], xmm2
    W32(c.esp + 0xECu, c.xmm[1].u[0]);  // 006B8659 movss [esp+0xEC], xmm1
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006B8662 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 006B8668 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 006B866E movss [esp+0x54], xmm0
    CallAt(c, R32(0x922284u), 0x006B867A);  // 006B8674 call [0x00922284]
    c.eax = R32(c.esp + 0x4Cu);  // 006B867A mov eax, [esp+0x4C]
    c.ecx = R32(c.esp + 0x50u);  // 006B867E mov ecx, [esp+0x50]
    LoadSS(c, 0, R32(0x922EB8u));  // 006B8682 movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0x54u);  // 006B868A mov edx, [esp+0x54]
    W32(c.esp + 0x30u, c.eax);  // 006B868E mov [esp+0x30], eax
    c.eax = c.esp + 0x30u;  // 006B8692 lea eax, [esp+0x30]
    W32(c.esp + 0x34u, c.ecx);  // 006B8696 mov [esp+0x34], ecx
    Push(c, c.eax);  // 006B869A push eax
    c.ecx = c.esp + 0x5Cu;  // 006B869B lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 006B869F push ecx
    W32(c.esp + 0x40u, c.edx);  // 006B86A0 mov [esp+0x40], edx
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 006B86A4 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 006B86AA movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 006B86B0 movss [esp+0x68], xmm0
    CallAt(c, R32(0x922290u), 0x006B86BC);  // 006B86B6 call [0x00922290]
    c.edx = R32(c.esp + 0x60u);  // 006B86BC mov edx, [esp+0x60]
    c.eax = R32(c.esp + 0x64u);  // 006B86C0 mov eax, [esp+0x64]
    c.ecx = R32(c.esp + 0x68u);  // 006B86C4 mov ecx, [esp+0x68]
    W32(c.esp + 0x38u, c.edx);  // 006B86C8 mov [esp+0x38], edx
    c.edx = R32(c.esp + 0x34u);  // 006B86CC mov edx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 006B86D0 add esp, 0x18
    W32(c.esp + 0x24u, c.eax);  // 006B86D3 mov [esp+0x24], eax
    W32(c.esp + 0x28u, c.ecx);  // 006B86D7 mov [esp+0x28], ecx
    W32(c.esp + 0x14u, c.ebx);  // 006B86DB mov [esp+0x14], ebx
    W32(c.esp + 0x78u, c.edx);  // 006B86DF mov [esp+0x78], edx
    goto loc_006B86F0;  // 006B86E3 jmp 0x006B86F0
loc_006B86F0:
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x14u)));  // 006B86F0 cvtsi2ss xmm0, [esp+0x14]
    LoadSS(c, 1, R32(c.esp + 0x78u));  // 006B86F6 movss xmm1, dword ptr [esp+0x78]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 006B86FF jbe 0x006B8708
        c.eax = 0x1u;  // 006B8701 mov eax, 0x01
        goto loc_006B870A;  // 006B8706 jmp 0x006B870A
    }
    c.eax = 0u;  // 006B8708 xor eax, eax
loc_006B870A:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006B870A cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 006B8715 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006B89CD;  // 006B8719 jnp 0x006B89CD
    c.eax = R32(c.esp + 0x158u);  // 006B871F mov eax, [esp+0x158]
    Push(c, c.eax);  // 006B8726 push eax
    CallAt(c, 0x0011DB20, 0x006B872C);  // 006B8727 call 0x0011DB20
    c.esi = c.eax;  // 006B872C mov esi, eax
    c.esp = c.esp + 0x4u;  // 006B872E add esp, 0x04
    if (c.esi == c.ebx) {  // 006B8733 jnz 0x006B873A
        c.esi = 0x922E94u;  // 006B8735 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006B873A push 0x1CD93
    c.ecx = c.esi;  // 006B873F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006B8746);  // 006B8741 call 0x0011DB70
    if (c.eax == c.ebx) {  // 006B8748 jnz 0x006B8790
        W32(c.esp + 0xFCu, c.ebx);  // 006B874A mov [esp+0xFC], ebx
        W32(c.esp + 0x100u, c.ebx);  // 006B8751 mov [esp+0x100], ebx
        W32(c.esp + 0x104u, c.ebx);  // 006B8758 mov [esp+0x104], ebx
        c.ecx = c.esp + 0xFCu;  // 006B875F lea ecx, [esp+0xFC]
        Push(c, c.ecx);  // 006B8766 push ecx
        Push(c, 0x1CD93u);  // 006B8767 push 0x1CD93
        c.ecx = c.esi;  // 006B876C mov ecx, esi
        W32(c.esp + 0x158u, 0x5u);  // 006B876E mov dword ptr [esp+0x158], 0x05
        CallAt(c, 0x006029C0, 0x006B877E);  // 006B8779 call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 006B877E mov dword ptr [esp+0x150], 0xFFFFFFFF
        c.esp = c.esp;  // 006B8789 lea esp, [esp]
    }
    c.edx = R32(c.esp + 0x158u);  // 006B8790 mov edx, [esp+0x158]
    c.eax = R32(c.eax);  // 006B8797 mov eax, [eax]
    c.ebp = R32(c.eax + 0x8u);  // 006B8799 mov ebp, [eax+0x08]
    Push(c, c.edx);  // 006B879C push edx
    CallAt(c, 0x0011DB20, 0x006B87A2);  // 006B879D call 0x0011DB20
    c.esi = c.eax;  // 006B87A2 mov esi, eax
    c.esp = c.esp + 0x4u;  // 006B87A4 add esp, 0x04
    if (c.esi == c.ebx) {  // 006B87A9 jnz 0x006B87B0
        c.esi = 0x922E94u;  // 006B87AB mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006B87B0 push 0x1CD93
    c.ecx = c.esi;  // 006B87B5 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006B87BC);  // 006B87B7 call 0x0011DB70
    if (c.eax == c.ebx) {  // 006B87BE jnz 0x006B8800
        W32(c.esp + 0xF0u, c.ebx);  // 006B87C0 mov [esp+0xF0], ebx
        W32(c.esp + 0xF4u, c.ebx);  // 006B87C7 mov [esp+0xF4], ebx
        W32(c.esp + 0xF8u, c.ebx);  // 006B87CE mov [esp+0xF8], ebx
        c.eax = c.esp + 0xF0u;  // 006B87D5 lea eax, [esp+0xF0]
        Push(c, c.eax);  // 006B87DC push eax
        Push(c, 0x1CD93u);  // 006B87DD push 0x1CD93
        c.ecx = c.esi;  // 006B87E2 mov ecx, esi
        W32(c.esp + 0x158u, 0x6u);  // 006B87E4 mov dword ptr [esp+0x158], 0x06
        CallAt(c, 0x006029C0, 0x006B87F4);  // 006B87EF call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 006B87F4 mov dword ptr [esp+0x150], 0xFFFFFFFF
    }
    c.edi = R32(c.eax);  // 006B8800 mov edi, [eax]
    c.eax = R32(c.edi + 0x8u);  // 006B8802 mov eax, [edi+0x08]
    c.esi = c.ebp - 0x1u;  // 006B8805 lea esi, [ebp-0x01]
    if (c.esi < c.eax) {  // 006B880A jnb 0x006B8816
        c.edx = R32(c.edi);  // 006B880C mov edx, [edi]
        c.ecx = c.esi + c.esi * 2;  // 006B880E lea ecx, [esi+esi*2]
        c.eax = c.edx + c.ecx * 4;  // 006B8811 lea eax, [edx+ecx*4]
        goto loc_006B882D;  // 006B8814 jmp 0x006B882D
    }
    c.eax = c.esi + 0x4u;  // 006B8816 lea eax, [esi+0x04]
    Push(c, c.eax);  // 006B8819 push eax
    c.ecx = c.esi + 0x1u;  // 006B881A lea ecx, [esi+0x01]
    Push(c, c.ecx);  // 006B881D push ecx
    c.ecx = c.edi;  // 006B881E mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x006B8825);  // 006B8820 call 0x0045CDE0
    c.eax = R32(c.edi);  // 006B8825 mov eax, [edi]
    c.edx = c.esi + c.esi * 2;  // 006B8827 lea edx, [esi+esi*2]
    c.eax = c.eax + c.edx * 4;  // 006B882A lea eax, [eax+edx*4]
loc_006B882D:
    c.ecx = R32(c.eax);  // 006B882D mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006B882F mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006B8832 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x83EBB8u));  // 006B8835 movss xmm0, dword ptr [0x0083EBB8]
    Push(c, c.ecx);  // 006B883D push ecx
    W32(c.esp + 0x38u, c.eax);  // 006B883E mov [esp+0x38], eax
    c.eax = c.esp;  // 006B8842 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 006B8844 movss [eax], xmm0
    c.eax = R32(c.esp + 0x28u);  // 006B8848 mov eax, [esp+0x28]
    W32(c.esp + 0x30u, c.ecx);  // 006B884C mov [esp+0x30], ecx
    W32(c.esp + 0x118u, c.esp);  // 006B8850 mov [esp+0x118], esp
    W32(c.esp + 0x34u, c.edx);  // 006B8857 mov [esp+0x34], edx
    c.edx = R32(c.esp + 0x24u);  // 006B885B mov edx, [esp+0x24]
    c.esp = c.esp - 0xCu;  // 006B885F sub esp, 0x0C
    c.ecx = c.esp;  // 006B8862 mov ecx, esp
    W32(c.ecx, c.edx);  // 006B8864 mov [ecx], edx
    c.edx = R32(c.esp + 0x38u);  // 006B8866 mov edx, [esp+0x38]
    W32(c.ecx + 0x4u, c.eax);  // 006B886A mov [ecx+0x04], eax
    c.eax = c.esp + 0x134u;  // 006B886D lea eax, [esp+0x134]
    Push(c, c.eax);  // 006B8874 push eax
    W32(c.ecx + 0x8u, c.edx);  // 006B8875 mov [ecx+0x08], edx
    CallAt(c, 0x00182090, 0x006B887D);  // 006B8878 call 0x00182090
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 006B887D movss xmm0, dword ptr [eax+0x08]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 006B8882 movss xmm1, dword ptr [eax+0x04]
    LoadSS(c, 2, R32(c.eax));  // 006B8887 movss xmm2, dword ptr [eax]
    c.ebp = R32(c.esp + 0x16Cu);  // 006B888B mov ebp, [esp+0x16C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x48u));  // 006B8892 addss xmm0, [esp+0x48]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x44u));  // 006B8898 addss xmm1, [esp+0x44]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x40u));  // 006B889E addss xmm2, [esp+0x40]
    Push(c, c.ebp);  // 006B88A4 push ebp
    W32(c.esp + 0x78u, c.xmm[2].u[0]);  // 006B88A5 movss [esp+0x78], xmm2
    W32(c.esp + 0x7Cu, c.xmm[1].u[0]);  // 006B88AB movss [esp+0x7C], xmm1
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 006B88B1 movss [esp+0x80], xmm0
    CallAt(c, 0x0011DB20, 0x006B88BF);  // 006B88BA call 0x0011DB20
    c.esi = c.eax;  // 006B88BF mov esi, eax
    c.esp = c.esp + 0x18u;  // 006B88C1 add esp, 0x18
    if (c.esi == c.ebx) {  // 006B88C6 jnz 0x006B88CD
        c.esi = 0x922E94u;  // 006B88C8 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006B88CD push 0x1CD93
    c.ecx = c.esi;  // 006B88D2 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006B88D9);  // 006B88D4 call 0x0011DB70
    if (c.eax == c.ebx) {  // 006B88DB jnz 0x006B8920
        W32(c.esp + 0xA8u, c.ebx);  // 006B88DD mov [esp+0xA8], ebx
        W32(c.esp + 0xACu, c.ebx);  // 006B88E4 mov [esp+0xAC], ebx
        W32(c.esp + 0xB0u, c.ebx);  // 006B88EB mov [esp+0xB0], ebx
        c.ecx = c.esp + 0xA8u;  // 006B88F2 lea ecx, [esp+0xA8]
        Push(c, c.ecx);  // 006B88F9 push ecx
        Push(c, 0x1CD93u);  // 006B88FA push 0x1CD93
        c.ecx = c.esi;  // 006B88FF mov ecx, esi
        W32(c.esp + 0x158u, 0x7u);  // 006B8901 mov dword ptr [esp+0x158], 0x07
        CallAt(c, 0x006029C0, 0x006B8911);  // 006B890C call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 006B8911 mov dword ptr [esp+0x150], 0xFFFFFFFF
        c.esp = c.esp;  // 006B891C lea esp, [esp]
    }
    c.eax = R32(c.eax);  // 006B8920 mov eax, [eax]
    c.edi = R32(c.eax + 0x8u);  // 006B8922 mov edi, [eax+0x08]
    Push(c, c.ebp);  // 006B8925 push ebp
    CallAt(c, 0x0011DB20, 0x006B892B);  // 006B8926 call 0x0011DB20
    c.esi = c.eax;  // 006B892B mov esi, eax
    c.esp = c.esp + 0x4u;  // 006B892D add esp, 0x04
    if (c.esi == c.ebx) {  // 006B8932 jnz 0x006B8939
        c.esi = 0x922E94u;  // 006B8934 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006B8939 push 0x1CD93
    c.ecx = c.esi;  // 006B893E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006B8945);  // 006B8940 call 0x0011DB70
    if (c.eax == c.ebx) {  // 006B8947 jnz 0x006B8988
        W32(c.esp + 0xB4u, c.ebx);  // 006B8949 mov [esp+0xB4], ebx
        W32(c.esp + 0xB8u, c.ebx);  // 006B8950 mov [esp+0xB8], ebx
        W32(c.esp + 0xBCu, c.ebx);  // 006B8957 mov [esp+0xBC], ebx
        c.edx = c.esp + 0xB4u;  // 006B895E lea edx, [esp+0xB4]
        Push(c, c.edx);  // 006B8965 push edx
        Push(c, 0x1CD93u);  // 006B8966 push 0x1CD93
        c.ecx = c.esi;  // 006B896B mov ecx, esi
        W32(c.esp + 0x158u, 0x8u);  // 006B896D mov dword ptr [esp+0x158], 0x08
        CallAt(c, 0x006029C0, 0x006B897D);  // 006B8978 call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 006B897D mov dword ptr [esp+0x150], 0xFFFFFFFF
    }
    c.esi = R32(c.eax);  // 006B8988 mov esi, [eax]
    if (c.edi < R32(c.esi + 0x8u)) {  // 006B898D jnb 0x006B8999
        c.ecx = R32(c.esi);  // 006B898F mov ecx, [esi]
        c.eax = c.edi + c.edi * 2;  // 006B8991 lea eax, [edi+edi*2]
        c.eax = c.ecx + c.eax * 4;  // 006B8994 lea eax, [ecx+eax*4]
        goto loc_006B89B0;  // 006B8997 jmp 0x006B89B0
    }
    c.edx = c.edi + 0x4u;  // 006B8999 lea edx, [edi+0x04]
    Push(c, c.edx);  // 006B899C push edx
    c.eax = c.edi + 0x1u;  // 006B899D lea eax, [edi+0x01]
    Push(c, c.eax);  // 006B89A0 push eax
    c.ecx = c.esi;  // 006B89A1 mov ecx, esi
    CallAt(c, 0x0045CDE0, 0x006B89A8);  // 006B89A3 call 0x0045CDE0
    c.edx = R32(c.esi);  // 006B89A8 mov edx, [esi]
    c.ecx = c.edi + c.edi * 2;  // 006B89AA lea ecx, [edi+edi*2]
    c.eax = c.edx + c.ecx * 4;  // 006B89AD lea eax, [edx+ecx*4]
loc_006B89B0:
    c.ecx = R32(c.esp + 0x60u);  // 006B89B0 mov ecx, [esp+0x60]
    c.edx = R32(c.esp + 0x64u);  // 006B89B4 mov edx, [esp+0x64]
    W32(c.eax, c.ecx);  // 006B89B8 mov [eax], ecx
    c.ecx = R32(c.esp + 0x68u);  // 006B89BA mov ecx, [esp+0x68]
    W32(c.eax + 0x4u, c.edx);  // 006B89BE mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 006B89C1 mov [eax+0x08], ecx
    W32(c.esp + 0x14u, R32(c.esp + 0x14u) + 1u);  // 006B89C4 inc [esp+0x14]
    goto loc_006B86F0;  // 006B89C8 jmp 0x006B86F0
loc_006B89CD:
    c.edx = R32(c.esp + 0x18u);  // 006B89CD mov edx, [esp+0x18]
    Push(c, c.edx);  // 006B89D1 push edx
    c.eax = c.esp + 0x140u;  // 006B89D2 lea eax, [esp+0x140]
    Push(c, c.eax);  // 006B89D9 push eax
    CallAt(c, R32(0x922B20u), 0x006B89E0);  // 006B89DA call [0x00922B20]
    c.ecx = R32(c.eax);  // 006B89E0 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006B89E2 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006B89E5 mov eax, [eax+0x08]
    c.ebp = R32(c.esp + 0x160u);  // 006B89E8 mov ebp, [esp+0x160]
    Push(c, c.ebp);  // 006B89EF push ebp
    W32(c.esp + 0x60u, c.ecx);  // 006B89F0 mov [esp+0x60], ecx
    W32(c.esp + 0x64u, c.edx);  // 006B89F4 mov [esp+0x64], edx
    W32(c.esp + 0x68u, c.eax);  // 006B89F8 mov [esp+0x68], eax
    CallAt(c, 0x0011DB20, 0x006B8A01);  // 006B89FC call 0x0011DB20
    c.esi = c.eax;  // 006B8A01 mov esi, eax
    c.esp = c.esp + 0xCu;  // 006B8A03 add esp, 0x0C
    if (c.esi == c.ebx) {  // 006B8A08 jnz 0x006B8A0F
        c.esi = 0x922E94u;  // 006B8A0A mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006B8A0F push 0x1CD93
    c.ecx = c.esi;  // 006B8A14 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006B8A1B);  // 006B8A16 call 0x0011DB70
    if (c.eax == c.ebx) {  // 006B8A1D jnz 0x006B8A60
        W32(c.esp + 0x90u, c.ebx);  // 006B8A1F mov [esp+0x90], ebx
        W32(c.esp + 0x94u, c.ebx);  // 006B8A26 mov [esp+0x94], ebx
        W32(c.esp + 0x98u, c.ebx);  // 006B8A2D mov [esp+0x98], ebx
        c.ecx = c.esp + 0x90u;  // 006B8A34 lea ecx, [esp+0x90]
        Push(c, c.ecx);  // 006B8A3B push ecx
        Push(c, 0x1CD93u);  // 006B8A3C push 0x1CD93
        c.ecx = c.esi;  // 006B8A41 mov ecx, esi
        W32(c.esp + 0x158u, 0x9u);  // 006B8A43 mov dword ptr [esp+0x158], 0x09
        CallAt(c, 0x006029C0, 0x006B8A53);  // 006B8A4E call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 006B8A53 mov dword ptr [esp+0x150], 0xFFFFFFFF
        c.edi = c.edi;  // 006B8A5E mov edi, edi
    }
    c.eax = R32(c.eax);  // 006B8A60 mov eax, [eax]
    c.edi = R32(c.eax + 0x8u);  // 006B8A62 mov edi, [eax+0x08]
    Push(c, c.ebp);  // 006B8A65 push ebp
    CallAt(c, 0x0011DB20, 0x006B8A6B);  // 006B8A66 call 0x0011DB20
    c.esi = c.eax;  // 006B8A6B mov esi, eax
    c.esp = c.esp + 0x4u;  // 006B8A6D add esp, 0x04
    if (c.esi == c.ebx) {  // 006B8A72 jnz 0x006B8A79
        c.esi = 0x922E94u;  // 006B8A74 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006B8A79 push 0x1CD93
    c.ecx = c.esi;  // 006B8A7E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006B8A85);  // 006B8A80 call 0x0011DB70
    if (c.eax == c.ebx) {  // 006B8A87 jnz 0x006B8AC0
        W32(c.esp + 0x6Cu, c.ebx);  // 006B8A89 mov [esp+0x6C], ebx
        W32(c.esp + 0x70u, c.ebx);  // 006B8A8D mov [esp+0x70], ebx
        W32(c.esp + 0x74u, c.ebx);  // 006B8A91 mov [esp+0x74], ebx
        c.edx = c.esp + 0x6Cu;  // 006B8A95 lea edx, [esp+0x6C]
        Push(c, c.edx);  // 006B8A99 push edx
        Push(c, 0x1CD93u);  // 006B8A9A push 0x1CD93
        c.ecx = c.esi;  // 006B8A9F mov ecx, esi
        W32(c.esp + 0x158u, 0xAu);  // 006B8AA1 mov dword ptr [esp+0x158], 0x0A
        CallAt(c, 0x006029C0, 0x006B8AB1);  // 006B8AAC call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 006B8AB1 mov dword ptr [esp+0x150], 0xFFFFFFFF
        c.esp = c.esp;  // 006B8ABC lea esp, [esp]
    }
    c.esi = R32(c.eax);  // 006B8AC0 mov esi, [eax]
    if (c.edi < R32(c.esi + 0x8u)) {  // 006B8AC5 jnb 0x006B8AD1
        c.ecx = R32(c.esi);  // 006B8AC7 mov ecx, [esi]
        c.eax = c.edi + c.edi * 2;  // 006B8AC9 lea eax, [edi+edi*2]
        c.eax = c.ecx + c.eax * 4;  // 006B8ACC lea eax, [ecx+eax*4]
        goto loc_006B8AE8;  // 006B8ACF jmp 0x006B8AE8
    }
    c.edx = c.edi + 0x4u;  // 006B8AD1 lea edx, [edi+0x04]
    Push(c, c.edx);  // 006B8AD4 push edx
    c.eax = c.edi + 0x1u;  // 006B8AD5 lea eax, [edi+0x01]
    Push(c, c.eax);  // 006B8AD8 push eax
    c.ecx = c.esi;  // 006B8AD9 mov ecx, esi
    CallAt(c, 0x0045CDE0, 0x006B8AE0);  // 006B8ADB call 0x0045CDE0
    c.edx = R32(c.esi);  // 006B8AE0 mov edx, [esi]
    c.ecx = c.edi + c.edi * 2;  // 006B8AE2 lea ecx, [edi+edi*2]
    c.eax = c.edx + c.ecx * 4;  // 006B8AE5 lea eax, [edx+ecx*4]
loc_006B8AE8:
    c.ecx = R32(c.esp + 0x54u);  // 006B8AE8 mov ecx, [esp+0x54]
    c.edx = R32(c.esp + 0x58u);  // 006B8AEC mov edx, [esp+0x58]
    W32(c.eax, c.ecx);  // 006B8AF0 mov [eax], ecx
    c.ecx = R32(c.esp + 0x5Cu);  // 006B8AF2 mov ecx, [esp+0x5C]
    W32(c.eax + 0x4u, c.edx);  // 006B8AF6 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x18u);  // 006B8AF9 mov edx, [esp+0x18]
    W32(c.eax + 0x8u, c.ecx);  // 006B8AFD mov [eax+0x08], ecx
    c.eax = c.esp + 0x88u;  // 006B8B00 lea eax, [esp+0x88]
    Push(c, c.eax);  // 006B8B07 push eax
    c.ecx = c.esp + 0x18u;  // 006B8B08 lea ecx, [esp+0x18]
    W32(c.esp + 0x18u, c.edx);  // 006B8B0C mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.ebx);  // 006B8B10 mov [esp+0x1C], ebx
    CallAt(c, 0x00119E50, 0x006B8B19);  // 006B8B14 call 0x00119E50
    ua = R32(c.eax); ub = c.ebx;
    c.ecx = c.esp + 0x88u;  // 006B8B1B lea ecx, [esp+0x88]
    W8(c.esp + 0x13u, uint8_t((ua != ub) ? 1u : 0u));  // 006B8B22 setnz byte ptr [esp+0x13]
    CallAt(c, 0x0011D640, 0x006B8B2C);  // 006B8B27 call 0x0011D640
    if (uint32_t(R8(c.esp + 0x13u)) != (c.ebx & 0xFF)) {  // 006B8B30 jz 0x006B8B7B
        c.ecx = c.esp + 0x8Cu;  // 006B8B32 lea ecx, [esp+0x8C]
        Push(c, c.ecx);  // 006B8B39 push ecx
        c.ecx = c.esp + 0x18u;  // 006B8B3A lea ecx, [esp+0x18]
        CallAt(c, 0x00119E50, 0x006B8B43);  // 006B8B3E call 0x00119E50
        Push(c, c.ebx);  // 006B8B43 push ebx
        Push(c, c.ebx);  // 006B8B44 push ebx
        Push(c, c.ebx);  // 006B8B45 push ebx
        Push(c, 0xD786B4Cu);  // 006B8B46 push 0xD786B4C
        Push(c, c.eax);  // 006B8B4B push eax
        W32(c.esp + 0x164u, 0xBu);  // 006B8B4C mov dword ptr [esp+0x164], 0x0B
        CallAt(c, R32(0x9221C4u), 0x006B8B5D);  // 006B8B57 call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 006B8B5D add esp, 0x14
        c.ecx = c.esp + 0x8Cu;  // 006B8B60 lea ecx, [esp+0x8C]
        W32(c.esp + 0x18u, c.eax);  // 006B8B67 mov [esp+0x18], eax
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 006B8B6B mov dword ptr [esp+0x150], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x006B8B7B);  // 006B8B76 call 0x0011D640
    }
    c.edx = R32(c.esp + 0x18u);  // 006B8B7B mov edx, [esp+0x18]
    Push(c, c.edx);  // 006B8B7F push edx
    CallAt(c, R32(0x922214u), 0x006B8B86);  // 006B8B80 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006B8B86 add esp, 0x04
    if (c.eax != 0) goto loc_006B8311;  // 006B8B8B jnz 0x006B8311
loc_006B8B91:
    Push(c, 0xCu);  // 006B8B91 push 0x0C
    CallAt(c, R32(0x922928u), 0x006B8B99);  // 006B8B93 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006B8B99 add esp, 0x04
    if (c.eax != c.ebx) {  // 006B8B9E jz 0x006B8BB9
        c.ecx = R32(c.esp + 0x158u);  // 006B8BA0 mov ecx, [esp+0x158]
        W32(c.eax, 0x7F5BA0u);  // 006B8BA7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6B4CC0u);  // 006B8BAD mov dword ptr [eax+0x04], 0x6B4CC0
        W32(c.eax + 0x8u, c.ecx);  // 006B8BB4 mov [eax+0x08], ecx
        goto loc_006B8BBB;  // 006B8BB7 jmp 0x006B8BBB
    }
    c.eax = 0u;  // 006B8BB9 xor eax, eax
loc_006B8BBB:
    c.edx = R32(c.esp + 0x158u);  // 006B8BBB mov edx, [esp+0x158]
    Push(c, c.ebx);  // 006B8BC2 push ebx
    Push(c, c.eax);  // 006B8BC3 push eax
    Push(c, c.edx);  // 006B8BC4 push edx
    Push(c, c.ebx);  // 006B8BC5 push ebx
    Push(c, c.ebx);  // 006B8BC6 push ebx
    Push(c, c.ebx);  // 006B8BC7 push ebx
    CallAt(c, R32(0x92216Cu), 0x006B8BCE);  // 006B8BC8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006B8BCE add esp, 0x18
loc_006B8BD1:
    c.ecx = R32(c.esp + 0x148u);  // 006B8BD1 mov ecx, [esp+0x148]
    c.edi = Pop(c);  // 006B8BD8 pop edi
    c.esi = Pop(c);  // 006B8BD9 pop esi
    c.ebp = Pop(c);  // 006B8BDA pop ebp
    W32(c.fs_base, c.ecx);  // 006B8BDB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006B8BE2 pop ebx
    c.esp = c.esp + 0x144u;  // 006B8BE3 add esp, 0x144
    return Ret(c);  // 006B8BE9 ret
}

// BroLvl_omaha_beach_SquadArraysTail (006B86E5): a piece of FUN_006b81f0 (+0x4F5); calls ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, DynArray_Reserve12_PROLOGUE, Vec3_SetScaled, ScrHandle_GetString2B48, ScriptString_Release; the script interface's 0x922B20, 0x922268, 0x922284, 0x922290, 0x9221C4, 0x922214, 0x922928, 0x92216C; a loop
void BroLvl_omaha_beach_SquadArraysTail(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    goto loc_006B86E5;
loc_006B8311:
    c.edi = R32(c.esp + 0x158u);  // 006B8311 mov edi, [esp+0x158]
    Push(c, c.edi);  // 006B8318 push edi
    CallAt(c, 0x0011DB20, 0x006B831E);  // 006B8319 call 0x0011DB20
    c.esi = c.eax;  // 006B831E mov esi, eax
    c.esp = c.esp + 0x4u;  // 006B8320 add esp, 0x04
    if (c.esi == c.ebx) {  // 006B8325 jnz 0x006B832C
        c.esi = 0x922E94u;  // 006B8327 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006B832C push 0x1CD93
    c.ecx = c.esi;  // 006B8331 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006B8338);  // 006B8333 call 0x0011DB70
    if (c.eax != c.ebx) goto loc_006B8380;  // 006B833A jnz 0x006B8380
    W32(c.esp + 0xCCu, c.ebx);  // 006B833C mov [esp+0xCC], ebx
    W32(c.esp + 0xD0u, c.ebx);  // 006B8343 mov [esp+0xD0], ebx
    W32(c.esp + 0xD4u, c.ebx);  // 006B834A mov [esp+0xD4], ebx
    c.eax = c.esp + 0xCCu;  // 006B8351 lea eax, [esp+0xCC]
    Push(c, c.eax);  // 006B8358 push eax
    Push(c, 0x1CD93u);  // 006B8359 push 0x1CD93
    c.ecx = c.esi;  // 006B835E mov ecx, esi
    W32(c.esp + 0x158u, 0x1u);  // 006B8360 mov dword ptr [esp+0x158], 0x01
    CallAt(c, 0x006029C0, 0x006B8370);  // 006B836B call 0x006029C0
    W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 006B8370 mov dword ptr [esp+0x150], 0xFFFFFFFF
    goto loc_006B8380;  // 006B837B jmp 0x006B8380
loc_006B8380:
    c.eax = R32(c.eax);  // 006B8380 mov eax, [eax]
    c.ebp = R32(c.eax + 0x8u);  // 006B8382 mov ebp, [eax+0x08]
    Push(c, c.edi);  // 006B8385 push edi
    CallAt(c, 0x0011DB20, 0x006B838B);  // 006B8386 call 0x0011DB20
    c.esi = c.eax;  // 006B838B mov esi, eax
    c.esp = c.esp + 0x4u;  // 006B838D add esp, 0x04
    if (c.esi == c.ebx) {  // 006B8392 jnz 0x006B8399
        c.esi = 0x922E94u;  // 006B8394 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006B8399 push 0x1CD93
    c.ecx = c.esi;  // 006B839E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006B83A5);  // 006B83A0 call 0x0011DB70
    if (c.eax == c.ebx) {  // 006B83A7 jnz 0x006B83E8
        W32(c.esp + 0xE4u, c.ebx);  // 006B83A9 mov [esp+0xE4], ebx
        W32(c.esp + 0xE8u, c.ebx);  // 006B83B0 mov [esp+0xE8], ebx
        W32(c.esp + 0xECu, c.ebx);  // 006B83B7 mov [esp+0xEC], ebx
        c.ecx = c.esp + 0xE4u;  // 006B83BE lea ecx, [esp+0xE4]
        Push(c, c.ecx);  // 006B83C5 push ecx
        Push(c, 0x1CD93u);  // 006B83C6 push 0x1CD93
        c.ecx = c.esi;  // 006B83CB mov ecx, esi
        W32(c.esp + 0x158u, 0x2u);  // 006B83CD mov dword ptr [esp+0x158], 0x02
        CallAt(c, 0x006029C0, 0x006B83DD);  // 006B83D8 call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 006B83DD mov dword ptr [esp+0x150], 0xFFFFFFFF
    }
    c.edi = R32(c.eax);  // 006B83E8 mov edi, [eax]
    c.eax = R32(c.edi + 0x8u);  // 006B83EA mov eax, [edi+0x08]
    c.esi = c.ebp - 0x1u;  // 006B83ED lea esi, [ebp-0x01]
    if (c.esi < c.eax) {  // 006B83F2 jnb 0x006B83FE
        c.eax = R32(c.edi);  // 006B83F4 mov eax, [edi]
        c.edx = c.esi + c.esi * 2;  // 006B83F6 lea edx, [esi+esi*2]
        c.esi = c.eax + c.edx * 4;  // 006B83F9 lea esi, [eax+edx*4]
        goto loc_006B8415;  // 006B83FC jmp 0x006B8415
    }
    c.ecx = c.esi + 0x4u;  // 006B83FE lea ecx, [esi+0x04]
    Push(c, c.ecx);  // 006B8401 push ecx
    c.edx = c.esi + 0x1u;  // 006B8402 lea edx, [esi+0x01]
    Push(c, c.edx);  // 006B8405 push edx
    c.ecx = c.edi;  // 006B8406 mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x006B840D);  // 006B8408 call 0x0045CDE0
    c.ecx = R32(c.edi);  // 006B840D mov ecx, [edi]
    c.eax = c.esi + c.esi * 2;  // 006B840F lea eax, [esi+esi*2]
    c.esi = c.ecx + c.eax * 4;  // 006B8412 lea esi, [ecx+eax*4]
loc_006B8415:
    c.edx = R32(c.esp + 0x18u);  // 006B8415 mov edx, [esp+0x18]
    Push(c, c.edx);  // 006B8419 push edx
    c.eax = c.esp + 0x11Cu;  // 006B841A lea eax, [esp+0x11C]
    Push(c, c.eax);  // 006B8421 push eax
    CallAt(c, R32(0x922B20u), 0x006B8428);  // 006B8422 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006B8428 mov ecx, [eax]
    W32(c.esp + 0x110u, c.ecx);  // 006B842A mov [esp+0x110], ecx
    c.edx = R32(c.eax + 0x4u);  // 006B8431 mov edx, [eax+0x04]
    W32(c.esp + 0x114u, c.edx);  // 006B8434 mov [esp+0x114], edx
    c.eax = R32(c.eax + 0x8u);  // 006B843B mov eax, [eax+0x08]
    c.ecx = c.esp + 0x110u;  // 006B843E lea ecx, [esp+0x110]
    Push(c, c.esi);  // 006B8445 push esi
    Push(c, c.ecx);  // 006B8446 push ecx
    W32(c.esp + 0x120u, c.eax);  // 006B8447 mov [esp+0x120], eax
    CallAt(c, R32(0x922268u), 0x006B8454);  // 006B844E call [0x00922268]
    c.edx = R32(c.esp + 0x168u);  // 006B8454 mov edx, [esp+0x168]
    FstpF(c, c.esp + 0x48u);  // 006B845B fstp [esp+0x48]
    Push(c, c.edx);  // 006B845F push edx
    CallAt(c, 0x0011DB20, 0x006B8465);  // 006B8460 call 0x0011DB20
    c.esi = c.eax;  // 006B8465 mov esi, eax
    c.esp = c.esp + 0x14u;  // 006B8467 add esp, 0x14
    if (c.esi == c.ebx) {  // 006B846C jnz 0x006B8473
        c.esi = 0x922E94u;  // 006B846E mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006B8473 push 0x1CD93
    c.ecx = c.esi;  // 006B8478 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006B847F);  // 006B847A call 0x0011DB70
    if (c.eax == c.ebx) {  // 006B8481 jnz 0x006B84C2
        W32(c.esp + 0xC0u, c.ebx);  // 006B8483 mov [esp+0xC0], ebx
        W32(c.esp + 0xC4u, c.ebx);  // 006B848A mov [esp+0xC4], ebx
        W32(c.esp + 0xC8u, c.ebx);  // 006B8491 mov [esp+0xC8], ebx
        c.eax = c.esp + 0xC0u;  // 006B8498 lea eax, [esp+0xC0]
        Push(c, c.eax);  // 006B849F push eax
        Push(c, 0x1CD93u);  // 006B84A0 push 0x1CD93
        c.ecx = c.esi;  // 006B84A5 mov ecx, esi
        W32(c.esp + 0x158u, 0x3u);  // 006B84A7 mov dword ptr [esp+0x158], 0x03
        CallAt(c, 0x006029C0, 0x006B84B7);  // 006B84B2 call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 006B84B7 mov dword ptr [esp+0x150], 0xFFFFFFFF
    }
    c.ecx = R32(c.esp + 0x158u);  // 006B84C2 mov ecx, [esp+0x158]
    c.eax = R32(c.eax);  // 006B84C9 mov eax, [eax]
    c.ebp = R32(c.eax + 0x8u);  // 006B84CB mov ebp, [eax+0x08]
    Push(c, c.ecx);  // 006B84CE push ecx
    CallAt(c, 0x0011DB20, 0x006B84D4);  // 006B84CF call 0x0011DB20
    c.esi = c.eax;  // 006B84D4 mov esi, eax
    c.esp = c.esp + 0x4u;  // 006B84D6 add esp, 0x04
    if (c.esi == c.ebx) {  // 006B84DB jnz 0x006B84E2
        c.esi = 0x922E94u;  // 006B84DD mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006B84E2 push 0x1CD93
    c.ecx = c.esi;  // 006B84E7 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006B84EE);  // 006B84E9 call 0x0011DB70
    if (c.eax == c.ebx) {  // 006B84F0 jnz 0x006B8531
        W32(c.esp + 0x9Cu, c.ebx);  // 006B84F2 mov [esp+0x9C], ebx
        W32(c.esp + 0xA0u, c.ebx);  // 006B84F9 mov [esp+0xA0], ebx
        W32(c.esp + 0xA4u, c.ebx);  // 006B8500 mov [esp+0xA4], ebx
        c.edx = c.esp + 0x9Cu;  // 006B8507 lea edx, [esp+0x9C]
        Push(c, c.edx);  // 006B850E push edx
        Push(c, 0x1CD93u);  // 006B850F push 0x1CD93
        c.ecx = c.esi;  // 006B8514 mov ecx, esi
        W32(c.esp + 0x158u, 0x4u);  // 006B8516 mov dword ptr [esp+0x158], 0x04
        CallAt(c, 0x006029C0, 0x006B8526);  // 006B8521 call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 006B8526 mov dword ptr [esp+0x150], 0xFFFFFFFF
    }
    c.edi = R32(c.eax);  // 006B8531 mov edi, [eax]
    c.eax = R32(c.edi + 0x8u);  // 006B8533 mov eax, [edi+0x08]
    c.esi = c.ebp - 0x1u;  // 006B8536 lea esi, [ebp-0x01]
    if (c.esi < c.eax) {  // 006B853B jnb 0x006B8547
        c.ecx = R32(c.edi);  // 006B853D mov ecx, [edi]
        c.eax = c.esi + c.esi * 2;  // 006B853F lea eax, [esi+esi*2]
        c.eax = c.ecx + c.eax * 4;  // 006B8542 lea eax, [ecx+eax*4]
        goto loc_006B855E;  // 006B8545 jmp 0x006B855E
    }
    c.edx = c.esi + 0x4u;  // 006B8547 lea edx, [esi+0x04]
    Push(c, c.edx);  // 006B854A push edx
    c.eax = c.esi + 0x1u;  // 006B854B lea eax, [esi+0x01]
    Push(c, c.eax);  // 006B854E push eax
    c.ecx = c.edi;  // 006B854F mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x006B8556);  // 006B8551 call 0x0045CDE0
    c.edx = R32(c.edi);  // 006B8556 mov edx, [edi]
    c.ecx = c.esi + c.esi * 2;  // 006B8558 lea ecx, [esi+esi*2]
    c.eax = c.edx + c.ecx * 4;  // 006B855B lea eax, [edx+ecx*4]
loc_006B855E:
    c.ecx = R32(c.eax);  // 006B855E mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006B8560 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006B8563 mov eax, [eax+0x08]
    W32(c.esp + 0x2Cu, c.ecx);  // 006B8566 mov [esp+0x2C], ecx
    c.ecx = R32(c.esp + 0x38u);  // 006B856A mov ecx, [esp+0x38]
    W32(c.esp + 0x14u, c.ecx);  // 006B856E mov [esp+0x14], ecx
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 006B8572 movss xmm0, dword ptr [esp+0x14]
    fa = c.xmm[0].f[0]; fb = F(0x83EBB8u);
    W32(c.esp + 0x30u, c.edx);  // 006B857F mov [esp+0x30], edx
    W32(c.esp + 0x34u, c.eax);  // 006B8583 mov [esp+0x34], eax
    if (fa > fb) {  // 006B8587 jbe 0x006B8590
        c.eax = 0x1u;  // 006B8589 mov eax, 0x01
        goto loc_006B8592;  // 006B858E jmp 0x006B8592
    }
    c.eax = 0u;  // 006B8590 xor eax, eax
loc_006B8592:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006B8592 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 006B859D lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006B89CD;  // 006B85A1 jnp 0x006B89CD
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 006B85A7 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F028u));  // 006B85AD mulss xmm0, [0x0083F028]
    c.ecx = R32(0x922EC0u);  // 006B85B5 mov ecx, [0x00922EC0]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 006B85BB cvttss2si eax, xmm0
    ua = c.eax; ub = c.ecx;
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006B85C1 cvtsi2ss xmm0, eax
    if (ua == ub) {  // 006B85C5 jnz 0x006B85CF
        LoadSS(c, 0, R32(0x922EACu));  // 006B85C7 movss xmm0, dword ptr [0x00922EAC]
    }
    c.edx = R32(c.esp + 0x18u);  // 006B85CF mov edx, [esp+0x18]
    Push(c, c.edx);  // 006B85D3 push edx
    c.eax = c.esp + 0x134u;  // 006B85D4 lea eax, [esp+0x134]
    Push(c, c.eax);  // 006B85DB push eax
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006B85DC movss [esp+0x24], xmm0
    CallAt(c, R32(0x922B20u), 0x006B85E8);  // 006B85E2 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006B85E8 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006B85EA mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006B85ED mov eax, [eax+0x08]
    W32(c.esp + 0x84u, c.ecx);  // 006B85F0 mov [esp+0x84], ecx
    LoadSS(c, 2, R32(c.esp + 0x84u));  // 006B85F7 movss xmm2, dword ptr [esp+0x84]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x34u);  // 006B8600 subss xmm2, [esp+0x34]
    W32(c.esp + 0x88u, c.edx);  // 006B8606 mov [esp+0x88], edx
    LoadSS(c, 1, R32(c.esp + 0x88u));  // 006B860D movss xmm1, dword ptr [esp+0x88]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x38u);  // 006B8616 subss xmm1, [esp+0x38]
    W32(c.esp + 0x8Cu, c.eax);  // 006B861C mov [esp+0x8C], eax
    LoadSS(c, 0, R32(c.esp + 0x8Cu));  // 006B8623 movss xmm0, dword ptr [esp+0x8C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x3Cu);  // 006B862C subss xmm0, [esp+0x3C]
    c.ecx = c.esp + 0xE0u;  // 006B8632 lea ecx, [esp+0xE0]
    Push(c, c.ecx);  // 006B8639 push ecx
    c.edx = c.esp + 0x48u;  // 006B863A lea edx, [esp+0x48]
    W32(c.esp + 0xECu, c.xmm[0].u[0]);  // 006B863E movss [esp+0xEC], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 006B8647 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 006B864F push edx
    W32(c.esp + 0xE8u, c.xmm[2].u[0]);  // 006B8650 movss [esp+0xE8], xmm2
    W32(c.esp + 0xECu, c.xmm[1].u[0]);  // 006B8659 movss [esp+0xEC], xmm1
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006B8662 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 006B8668 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 006B866E movss [esp+0x54], xmm0
    CallAt(c, R32(0x922284u), 0x006B867A);  // 006B8674 call [0x00922284]
    c.eax = R32(c.esp + 0x4Cu);  // 006B867A mov eax, [esp+0x4C]
    c.ecx = R32(c.esp + 0x50u);  // 006B867E mov ecx, [esp+0x50]
    LoadSS(c, 0, R32(0x922EB8u));  // 006B8682 movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0x54u);  // 006B868A mov edx, [esp+0x54]
    W32(c.esp + 0x30u, c.eax);  // 006B868E mov [esp+0x30], eax
    c.eax = c.esp + 0x30u;  // 006B8692 lea eax, [esp+0x30]
    W32(c.esp + 0x34u, c.ecx);  // 006B8696 mov [esp+0x34], ecx
    Push(c, c.eax);  // 006B869A push eax
    c.ecx = c.esp + 0x5Cu;  // 006B869B lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 006B869F push ecx
    W32(c.esp + 0x40u, c.edx);  // 006B86A0 mov [esp+0x40], edx
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 006B86A4 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 006B86AA movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 006B86B0 movss [esp+0x68], xmm0
    CallAt(c, R32(0x922290u), 0x006B86BC);  // 006B86B6 call [0x00922290]
    c.edx = R32(c.esp + 0x60u);  // 006B86BC mov edx, [esp+0x60]
    c.eax = R32(c.esp + 0x64u);  // 006B86C0 mov eax, [esp+0x64]
    c.ecx = R32(c.esp + 0x68u);  // 006B86C4 mov ecx, [esp+0x68]
    W32(c.esp + 0x38u, c.edx);  // 006B86C8 mov [esp+0x38], edx
    c.edx = R32(c.esp + 0x34u);  // 006B86CC mov edx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 006B86D0 add esp, 0x18
    W32(c.esp + 0x24u, c.eax);  // 006B86D3 mov [esp+0x24], eax
    W32(c.esp + 0x28u, c.ecx);  // 006B86D7 mov [esp+0x28], ecx
    W32(c.esp + 0x14u, c.ebx);  // 006B86DB mov [esp+0x14], ebx
    W32(c.esp + 0x78u, c.edx);  // 006B86DF mov [esp+0x78], edx
    goto loc_006B86F0;  // 006B86E3 jmp 0x006B86F0
loc_006B86E5:
    c.esp = c.esp;  // 006B86E5 lea esp, [esp]
    c.esp = c.esp;  // 006B86EC lea esp, [esp]
loc_006B86F0:
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x14u)));  // 006B86F0 cvtsi2ss xmm0, [esp+0x14]
    LoadSS(c, 1, R32(c.esp + 0x78u));  // 006B86F6 movss xmm1, dword ptr [esp+0x78]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 006B86FF jbe 0x006B8708
        c.eax = 0x1u;  // 006B8701 mov eax, 0x01
        goto loc_006B870A;  // 006B8706 jmp 0x006B870A
    }
    c.eax = 0u;  // 006B8708 xor eax, eax
loc_006B870A:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006B870A cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 006B8715 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006B89CD;  // 006B8719 jnp 0x006B89CD
    c.eax = R32(c.esp + 0x158u);  // 006B871F mov eax, [esp+0x158]
    Push(c, c.eax);  // 006B8726 push eax
    CallAt(c, 0x0011DB20, 0x006B872C);  // 006B8727 call 0x0011DB20
    c.esi = c.eax;  // 006B872C mov esi, eax
    c.esp = c.esp + 0x4u;  // 006B872E add esp, 0x04
    if (c.esi == c.ebx) {  // 006B8733 jnz 0x006B873A
        c.esi = 0x922E94u;  // 006B8735 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006B873A push 0x1CD93
    c.ecx = c.esi;  // 006B873F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006B8746);  // 006B8741 call 0x0011DB70
    if (c.eax == c.ebx) {  // 006B8748 jnz 0x006B8790
        W32(c.esp + 0xFCu, c.ebx);  // 006B874A mov [esp+0xFC], ebx
        W32(c.esp + 0x100u, c.ebx);  // 006B8751 mov [esp+0x100], ebx
        W32(c.esp + 0x104u, c.ebx);  // 006B8758 mov [esp+0x104], ebx
        c.ecx = c.esp + 0xFCu;  // 006B875F lea ecx, [esp+0xFC]
        Push(c, c.ecx);  // 006B8766 push ecx
        Push(c, 0x1CD93u);  // 006B8767 push 0x1CD93
        c.ecx = c.esi;  // 006B876C mov ecx, esi
        W32(c.esp + 0x158u, 0x5u);  // 006B876E mov dword ptr [esp+0x158], 0x05
        CallAt(c, 0x006029C0, 0x006B877E);  // 006B8779 call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 006B877E mov dword ptr [esp+0x150], 0xFFFFFFFF
        c.esp = c.esp;  // 006B8789 lea esp, [esp]
    }
    c.edx = R32(c.esp + 0x158u);  // 006B8790 mov edx, [esp+0x158]
    c.eax = R32(c.eax);  // 006B8797 mov eax, [eax]
    c.ebp = R32(c.eax + 0x8u);  // 006B8799 mov ebp, [eax+0x08]
    Push(c, c.edx);  // 006B879C push edx
    CallAt(c, 0x0011DB20, 0x006B87A2);  // 006B879D call 0x0011DB20
    c.esi = c.eax;  // 006B87A2 mov esi, eax
    c.esp = c.esp + 0x4u;  // 006B87A4 add esp, 0x04
    if (c.esi == c.ebx) {  // 006B87A9 jnz 0x006B87B0
        c.esi = 0x922E94u;  // 006B87AB mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006B87B0 push 0x1CD93
    c.ecx = c.esi;  // 006B87B5 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006B87BC);  // 006B87B7 call 0x0011DB70
    if (c.eax == c.ebx) {  // 006B87BE jnz 0x006B8800
        W32(c.esp + 0xF0u, c.ebx);  // 006B87C0 mov [esp+0xF0], ebx
        W32(c.esp + 0xF4u, c.ebx);  // 006B87C7 mov [esp+0xF4], ebx
        W32(c.esp + 0xF8u, c.ebx);  // 006B87CE mov [esp+0xF8], ebx
        c.eax = c.esp + 0xF0u;  // 006B87D5 lea eax, [esp+0xF0]
        Push(c, c.eax);  // 006B87DC push eax
        Push(c, 0x1CD93u);  // 006B87DD push 0x1CD93
        c.ecx = c.esi;  // 006B87E2 mov ecx, esi
        W32(c.esp + 0x158u, 0x6u);  // 006B87E4 mov dword ptr [esp+0x158], 0x06
        CallAt(c, 0x006029C0, 0x006B87F4);  // 006B87EF call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 006B87F4 mov dword ptr [esp+0x150], 0xFFFFFFFF
    }
    c.edi = R32(c.eax);  // 006B8800 mov edi, [eax]
    c.eax = R32(c.edi + 0x8u);  // 006B8802 mov eax, [edi+0x08]
    c.esi = c.ebp - 0x1u;  // 006B8805 lea esi, [ebp-0x01]
    if (c.esi < c.eax) {  // 006B880A jnb 0x006B8816
        c.edx = R32(c.edi);  // 006B880C mov edx, [edi]
        c.ecx = c.esi + c.esi * 2;  // 006B880E lea ecx, [esi+esi*2]
        c.eax = c.edx + c.ecx * 4;  // 006B8811 lea eax, [edx+ecx*4]
        goto loc_006B882D;  // 006B8814 jmp 0x006B882D
    }
    c.eax = c.esi + 0x4u;  // 006B8816 lea eax, [esi+0x04]
    Push(c, c.eax);  // 006B8819 push eax
    c.ecx = c.esi + 0x1u;  // 006B881A lea ecx, [esi+0x01]
    Push(c, c.ecx);  // 006B881D push ecx
    c.ecx = c.edi;  // 006B881E mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x006B8825);  // 006B8820 call 0x0045CDE0
    c.eax = R32(c.edi);  // 006B8825 mov eax, [edi]
    c.edx = c.esi + c.esi * 2;  // 006B8827 lea edx, [esi+esi*2]
    c.eax = c.eax + c.edx * 4;  // 006B882A lea eax, [eax+edx*4]
loc_006B882D:
    c.ecx = R32(c.eax);  // 006B882D mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006B882F mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006B8832 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x83EBB8u));  // 006B8835 movss xmm0, dword ptr [0x0083EBB8]
    Push(c, c.ecx);  // 006B883D push ecx
    W32(c.esp + 0x38u, c.eax);  // 006B883E mov [esp+0x38], eax
    c.eax = c.esp;  // 006B8842 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 006B8844 movss [eax], xmm0
    c.eax = R32(c.esp + 0x28u);  // 006B8848 mov eax, [esp+0x28]
    W32(c.esp + 0x30u, c.ecx);  // 006B884C mov [esp+0x30], ecx
    W32(c.esp + 0x118u, c.esp);  // 006B8850 mov [esp+0x118], esp
    W32(c.esp + 0x34u, c.edx);  // 006B8857 mov [esp+0x34], edx
    c.edx = R32(c.esp + 0x24u);  // 006B885B mov edx, [esp+0x24]
    c.esp = c.esp - 0xCu;  // 006B885F sub esp, 0x0C
    c.ecx = c.esp;  // 006B8862 mov ecx, esp
    W32(c.ecx, c.edx);  // 006B8864 mov [ecx], edx
    c.edx = R32(c.esp + 0x38u);  // 006B8866 mov edx, [esp+0x38]
    W32(c.ecx + 0x4u, c.eax);  // 006B886A mov [ecx+0x04], eax
    c.eax = c.esp + 0x134u;  // 006B886D lea eax, [esp+0x134]
    Push(c, c.eax);  // 006B8874 push eax
    W32(c.ecx + 0x8u, c.edx);  // 006B8875 mov [ecx+0x08], edx
    CallAt(c, 0x00182090, 0x006B887D);  // 006B8878 call 0x00182090
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 006B887D movss xmm0, dword ptr [eax+0x08]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 006B8882 movss xmm1, dword ptr [eax+0x04]
    LoadSS(c, 2, R32(c.eax));  // 006B8887 movss xmm2, dword ptr [eax]
    c.ebp = R32(c.esp + 0x16Cu);  // 006B888B mov ebp, [esp+0x16C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x48u));  // 006B8892 addss xmm0, [esp+0x48]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x44u));  // 006B8898 addss xmm1, [esp+0x44]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x40u));  // 006B889E addss xmm2, [esp+0x40]
    Push(c, c.ebp);  // 006B88A4 push ebp
    W32(c.esp + 0x78u, c.xmm[2].u[0]);  // 006B88A5 movss [esp+0x78], xmm2
    W32(c.esp + 0x7Cu, c.xmm[1].u[0]);  // 006B88AB movss [esp+0x7C], xmm1
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 006B88B1 movss [esp+0x80], xmm0
    CallAt(c, 0x0011DB20, 0x006B88BF);  // 006B88BA call 0x0011DB20
    c.esi = c.eax;  // 006B88BF mov esi, eax
    c.esp = c.esp + 0x18u;  // 006B88C1 add esp, 0x18
    if (c.esi == c.ebx) {  // 006B88C6 jnz 0x006B88CD
        c.esi = 0x922E94u;  // 006B88C8 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006B88CD push 0x1CD93
    c.ecx = c.esi;  // 006B88D2 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006B88D9);  // 006B88D4 call 0x0011DB70
    if (c.eax == c.ebx) {  // 006B88DB jnz 0x006B8920
        W32(c.esp + 0xA8u, c.ebx);  // 006B88DD mov [esp+0xA8], ebx
        W32(c.esp + 0xACu, c.ebx);  // 006B88E4 mov [esp+0xAC], ebx
        W32(c.esp + 0xB0u, c.ebx);  // 006B88EB mov [esp+0xB0], ebx
        c.ecx = c.esp + 0xA8u;  // 006B88F2 lea ecx, [esp+0xA8]
        Push(c, c.ecx);  // 006B88F9 push ecx
        Push(c, 0x1CD93u);  // 006B88FA push 0x1CD93
        c.ecx = c.esi;  // 006B88FF mov ecx, esi
        W32(c.esp + 0x158u, 0x7u);  // 006B8901 mov dword ptr [esp+0x158], 0x07
        CallAt(c, 0x006029C0, 0x006B8911);  // 006B890C call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 006B8911 mov dword ptr [esp+0x150], 0xFFFFFFFF
        c.esp = c.esp;  // 006B891C lea esp, [esp]
    }
    c.eax = R32(c.eax);  // 006B8920 mov eax, [eax]
    c.edi = R32(c.eax + 0x8u);  // 006B8922 mov edi, [eax+0x08]
    Push(c, c.ebp);  // 006B8925 push ebp
    CallAt(c, 0x0011DB20, 0x006B892B);  // 006B8926 call 0x0011DB20
    c.esi = c.eax;  // 006B892B mov esi, eax
    c.esp = c.esp + 0x4u;  // 006B892D add esp, 0x04
    if (c.esi == c.ebx) {  // 006B8932 jnz 0x006B8939
        c.esi = 0x922E94u;  // 006B8934 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006B8939 push 0x1CD93
    c.ecx = c.esi;  // 006B893E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006B8945);  // 006B8940 call 0x0011DB70
    if (c.eax == c.ebx) {  // 006B8947 jnz 0x006B8988
        W32(c.esp + 0xB4u, c.ebx);  // 006B8949 mov [esp+0xB4], ebx
        W32(c.esp + 0xB8u, c.ebx);  // 006B8950 mov [esp+0xB8], ebx
        W32(c.esp + 0xBCu, c.ebx);  // 006B8957 mov [esp+0xBC], ebx
        c.edx = c.esp + 0xB4u;  // 006B895E lea edx, [esp+0xB4]
        Push(c, c.edx);  // 006B8965 push edx
        Push(c, 0x1CD93u);  // 006B8966 push 0x1CD93
        c.ecx = c.esi;  // 006B896B mov ecx, esi
        W32(c.esp + 0x158u, 0x8u);  // 006B896D mov dword ptr [esp+0x158], 0x08
        CallAt(c, 0x006029C0, 0x006B897D);  // 006B8978 call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 006B897D mov dword ptr [esp+0x150], 0xFFFFFFFF
    }
    c.esi = R32(c.eax);  // 006B8988 mov esi, [eax]
    if (c.edi < R32(c.esi + 0x8u)) {  // 006B898D jnb 0x006B8999
        c.ecx = R32(c.esi);  // 006B898F mov ecx, [esi]
        c.eax = c.edi + c.edi * 2;  // 006B8991 lea eax, [edi+edi*2]
        c.eax = c.ecx + c.eax * 4;  // 006B8994 lea eax, [ecx+eax*4]
        goto loc_006B89B0;  // 006B8997 jmp 0x006B89B0
    }
    c.edx = c.edi + 0x4u;  // 006B8999 lea edx, [edi+0x04]
    Push(c, c.edx);  // 006B899C push edx
    c.eax = c.edi + 0x1u;  // 006B899D lea eax, [edi+0x01]
    Push(c, c.eax);  // 006B89A0 push eax
    c.ecx = c.esi;  // 006B89A1 mov ecx, esi
    CallAt(c, 0x0045CDE0, 0x006B89A8);  // 006B89A3 call 0x0045CDE0
    c.edx = R32(c.esi);  // 006B89A8 mov edx, [esi]
    c.ecx = c.edi + c.edi * 2;  // 006B89AA lea ecx, [edi+edi*2]
    c.eax = c.edx + c.ecx * 4;  // 006B89AD lea eax, [edx+ecx*4]
loc_006B89B0:
    c.ecx = R32(c.esp + 0x60u);  // 006B89B0 mov ecx, [esp+0x60]
    c.edx = R32(c.esp + 0x64u);  // 006B89B4 mov edx, [esp+0x64]
    W32(c.eax, c.ecx);  // 006B89B8 mov [eax], ecx
    c.ecx = R32(c.esp + 0x68u);  // 006B89BA mov ecx, [esp+0x68]
    W32(c.eax + 0x4u, c.edx);  // 006B89BE mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 006B89C1 mov [eax+0x08], ecx
    W32(c.esp + 0x14u, R32(c.esp + 0x14u) + 1u);  // 006B89C4 inc [esp+0x14]
    goto loc_006B86F0;  // 006B89C8 jmp 0x006B86F0
loc_006B89CD:
    c.edx = R32(c.esp + 0x18u);  // 006B89CD mov edx, [esp+0x18]
    Push(c, c.edx);  // 006B89D1 push edx
    c.eax = c.esp + 0x140u;  // 006B89D2 lea eax, [esp+0x140]
    Push(c, c.eax);  // 006B89D9 push eax
    CallAt(c, R32(0x922B20u), 0x006B89E0);  // 006B89DA call [0x00922B20]
    c.ecx = R32(c.eax);  // 006B89E0 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006B89E2 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006B89E5 mov eax, [eax+0x08]
    c.ebp = R32(c.esp + 0x160u);  // 006B89E8 mov ebp, [esp+0x160]
    Push(c, c.ebp);  // 006B89EF push ebp
    W32(c.esp + 0x60u, c.ecx);  // 006B89F0 mov [esp+0x60], ecx
    W32(c.esp + 0x64u, c.edx);  // 006B89F4 mov [esp+0x64], edx
    W32(c.esp + 0x68u, c.eax);  // 006B89F8 mov [esp+0x68], eax
    CallAt(c, 0x0011DB20, 0x006B8A01);  // 006B89FC call 0x0011DB20
    c.esi = c.eax;  // 006B8A01 mov esi, eax
    c.esp = c.esp + 0xCu;  // 006B8A03 add esp, 0x0C
    if (c.esi == c.ebx) {  // 006B8A08 jnz 0x006B8A0F
        c.esi = 0x922E94u;  // 006B8A0A mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006B8A0F push 0x1CD93
    c.ecx = c.esi;  // 006B8A14 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006B8A1B);  // 006B8A16 call 0x0011DB70
    if (c.eax == c.ebx) {  // 006B8A1D jnz 0x006B8A60
        W32(c.esp + 0x90u, c.ebx);  // 006B8A1F mov [esp+0x90], ebx
        W32(c.esp + 0x94u, c.ebx);  // 006B8A26 mov [esp+0x94], ebx
        W32(c.esp + 0x98u, c.ebx);  // 006B8A2D mov [esp+0x98], ebx
        c.ecx = c.esp + 0x90u;  // 006B8A34 lea ecx, [esp+0x90]
        Push(c, c.ecx);  // 006B8A3B push ecx
        Push(c, 0x1CD93u);  // 006B8A3C push 0x1CD93
        c.ecx = c.esi;  // 006B8A41 mov ecx, esi
        W32(c.esp + 0x158u, 0x9u);  // 006B8A43 mov dword ptr [esp+0x158], 0x09
        CallAt(c, 0x006029C0, 0x006B8A53);  // 006B8A4E call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 006B8A53 mov dword ptr [esp+0x150], 0xFFFFFFFF
        c.edi = c.edi;  // 006B8A5E mov edi, edi
    }
    c.eax = R32(c.eax);  // 006B8A60 mov eax, [eax]
    c.edi = R32(c.eax + 0x8u);  // 006B8A62 mov edi, [eax+0x08]
    Push(c, c.ebp);  // 006B8A65 push ebp
    CallAt(c, 0x0011DB20, 0x006B8A6B);  // 006B8A66 call 0x0011DB20
    c.esi = c.eax;  // 006B8A6B mov esi, eax
    c.esp = c.esp + 0x4u;  // 006B8A6D add esp, 0x04
    if (c.esi == c.ebx) {  // 006B8A72 jnz 0x006B8A79
        c.esi = 0x922E94u;  // 006B8A74 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006B8A79 push 0x1CD93
    c.ecx = c.esi;  // 006B8A7E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006B8A85);  // 006B8A80 call 0x0011DB70
    if (c.eax == c.ebx) {  // 006B8A87 jnz 0x006B8AC0
        W32(c.esp + 0x6Cu, c.ebx);  // 006B8A89 mov [esp+0x6C], ebx
        W32(c.esp + 0x70u, c.ebx);  // 006B8A8D mov [esp+0x70], ebx
        W32(c.esp + 0x74u, c.ebx);  // 006B8A91 mov [esp+0x74], ebx
        c.edx = c.esp + 0x6Cu;  // 006B8A95 lea edx, [esp+0x6C]
        Push(c, c.edx);  // 006B8A99 push edx
        Push(c, 0x1CD93u);  // 006B8A9A push 0x1CD93
        c.ecx = c.esi;  // 006B8A9F mov ecx, esi
        W32(c.esp + 0x158u, 0xAu);  // 006B8AA1 mov dword ptr [esp+0x158], 0x0A
        CallAt(c, 0x006029C0, 0x006B8AB1);  // 006B8AAC call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 006B8AB1 mov dword ptr [esp+0x150], 0xFFFFFFFF
        c.esp = c.esp;  // 006B8ABC lea esp, [esp]
    }
    c.esi = R32(c.eax);  // 006B8AC0 mov esi, [eax]
    if (c.edi < R32(c.esi + 0x8u)) {  // 006B8AC5 jnb 0x006B8AD1
        c.ecx = R32(c.esi);  // 006B8AC7 mov ecx, [esi]
        c.eax = c.edi + c.edi * 2;  // 006B8AC9 lea eax, [edi+edi*2]
        c.eax = c.ecx + c.eax * 4;  // 006B8ACC lea eax, [ecx+eax*4]
        goto loc_006B8AE8;  // 006B8ACF jmp 0x006B8AE8
    }
    c.edx = c.edi + 0x4u;  // 006B8AD1 lea edx, [edi+0x04]
    Push(c, c.edx);  // 006B8AD4 push edx
    c.eax = c.edi + 0x1u;  // 006B8AD5 lea eax, [edi+0x01]
    Push(c, c.eax);  // 006B8AD8 push eax
    c.ecx = c.esi;  // 006B8AD9 mov ecx, esi
    CallAt(c, 0x0045CDE0, 0x006B8AE0);  // 006B8ADB call 0x0045CDE0
    c.edx = R32(c.esi);  // 006B8AE0 mov edx, [esi]
    c.ecx = c.edi + c.edi * 2;  // 006B8AE2 lea ecx, [edi+edi*2]
    c.eax = c.edx + c.ecx * 4;  // 006B8AE5 lea eax, [edx+ecx*4]
loc_006B8AE8:
    c.ecx = R32(c.esp + 0x54u);  // 006B8AE8 mov ecx, [esp+0x54]
    c.edx = R32(c.esp + 0x58u);  // 006B8AEC mov edx, [esp+0x58]
    W32(c.eax, c.ecx);  // 006B8AF0 mov [eax], ecx
    c.ecx = R32(c.esp + 0x5Cu);  // 006B8AF2 mov ecx, [esp+0x5C]
    W32(c.eax + 0x4u, c.edx);  // 006B8AF6 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x18u);  // 006B8AF9 mov edx, [esp+0x18]
    W32(c.eax + 0x8u, c.ecx);  // 006B8AFD mov [eax+0x08], ecx
    c.eax = c.esp + 0x88u;  // 006B8B00 lea eax, [esp+0x88]
    Push(c, c.eax);  // 006B8B07 push eax
    c.ecx = c.esp + 0x18u;  // 006B8B08 lea ecx, [esp+0x18]
    W32(c.esp + 0x18u, c.edx);  // 006B8B0C mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.ebx);  // 006B8B10 mov [esp+0x1C], ebx
    CallAt(c, 0x00119E50, 0x006B8B19);  // 006B8B14 call 0x00119E50
    ua = R32(c.eax); ub = c.ebx;
    c.ecx = c.esp + 0x88u;  // 006B8B1B lea ecx, [esp+0x88]
    W8(c.esp + 0x13u, uint8_t((ua != ub) ? 1u : 0u));  // 006B8B22 setnz byte ptr [esp+0x13]
    CallAt(c, 0x0011D640, 0x006B8B2C);  // 006B8B27 call 0x0011D640
    if (uint32_t(R8(c.esp + 0x13u)) != (c.ebx & 0xFF)) {  // 006B8B30 jz 0x006B8B7B
        c.ecx = c.esp + 0x8Cu;  // 006B8B32 lea ecx, [esp+0x8C]
        Push(c, c.ecx);  // 006B8B39 push ecx
        c.ecx = c.esp + 0x18u;  // 006B8B3A lea ecx, [esp+0x18]
        CallAt(c, 0x00119E50, 0x006B8B43);  // 006B8B3E call 0x00119E50
        Push(c, c.ebx);  // 006B8B43 push ebx
        Push(c, c.ebx);  // 006B8B44 push ebx
        Push(c, c.ebx);  // 006B8B45 push ebx
        Push(c, 0xD786B4Cu);  // 006B8B46 push 0xD786B4C
        Push(c, c.eax);  // 006B8B4B push eax
        W32(c.esp + 0x164u, 0xBu);  // 006B8B4C mov dword ptr [esp+0x164], 0x0B
        CallAt(c, R32(0x9221C4u), 0x006B8B5D);  // 006B8B57 call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 006B8B5D add esp, 0x14
        c.ecx = c.esp + 0x8Cu;  // 006B8B60 lea ecx, [esp+0x8C]
        W32(c.esp + 0x18u, c.eax);  // 006B8B67 mov [esp+0x18], eax
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 006B8B6B mov dword ptr [esp+0x150], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x006B8B7B);  // 006B8B76 call 0x0011D640
    }
    c.edx = R32(c.esp + 0x18u);  // 006B8B7B mov edx, [esp+0x18]
    Push(c, c.edx);  // 006B8B7F push edx
    CallAt(c, R32(0x922214u), 0x006B8B86);  // 006B8B80 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006B8B86 add esp, 0x04
    if (c.eax != 0) goto loc_006B8311;  // 006B8B8B jnz 0x006B8311
    Push(c, 0xCu);  // 006B8B91 push 0x0C
    CallAt(c, R32(0x922928u), 0x006B8B99);  // 006B8B93 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006B8B99 add esp, 0x04
    if (c.eax != c.ebx) {  // 006B8B9E jz 0x006B8BB9
        c.ecx = R32(c.esp + 0x158u);  // 006B8BA0 mov ecx, [esp+0x158]
        W32(c.eax, 0x7F5BA0u);  // 006B8BA7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6B4CC0u);  // 006B8BAD mov dword ptr [eax+0x04], 0x6B4CC0
        W32(c.eax + 0x8u, c.ecx);  // 006B8BB4 mov [eax+0x08], ecx
        goto loc_006B8BBB;  // 006B8BB7 jmp 0x006B8BBB
    }
    c.eax = 0u;  // 006B8BB9 xor eax, eax
loc_006B8BBB:
    c.edx = R32(c.esp + 0x158u);  // 006B8BBB mov edx, [esp+0x158]
    Push(c, c.ebx);  // 006B8BC2 push ebx
    Push(c, c.eax);  // 006B8BC3 push eax
    Push(c, c.edx);  // 006B8BC4 push edx
    Push(c, c.ebx);  // 006B8BC5 push ebx
    Push(c, c.ebx);  // 006B8BC6 push ebx
    Push(c, c.ebx);  // 006B8BC7 push ebx
    CallAt(c, R32(0x92216Cu), 0x006B8BCE);  // 006B8BC8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006B8BCE add esp, 0x18
    c.ecx = R32(c.esp + 0x148u);  // 006B8BD1 mov ecx, [esp+0x148]
    c.edi = Pop(c);  // 006B8BD8 pop edi
    c.esi = Pop(c);  // 006B8BD9 pop esi
    c.ebp = Pop(c);  // 006B8BDA pop ebp
    W32(c.fs_base, c.ecx);  // 006B8BDB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006B8BE2 pop ebx
    c.esp = c.esp + 0x144u;  // 006B8BE3 add esp, 0x144
    return Ret(c);  // 006B8BE9 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006B81F0) { decomp::BroLvl_omaha_beach_SetupSquadArrays(ctx); }
DECOMP_FUNC(006B86E5) { decomp::BroLvl_omaha_beach_SquadArraysTail(ctx); }
