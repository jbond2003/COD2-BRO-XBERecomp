// script / ORAN mission section, agent 1 round 82: oran level script functions (one per code shape; the functions of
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

// BroLvl_oran_WaitFramesLoop_4730AC (004730AC): a piece of FUN_00472ca0 (+0x40C); the texts door_teleport_bloomfield; calls DynArray_Resize, ScrField_h6067ece3, ScriptString_FromText, ScriptString_Release, Scr_WaitFrames, Scr_Free; the script interface's 0x922214, 0x922210, 0x9221C4, 0x922BA0, 0x922B20, 0x9226F8; a loop
void BroLvl_oran_WaitFramesLoop_4730AC(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 004730AC lea esp, [esp]
loc_004730B0:
    c.eax = R32(0x921D04u);  // 004730B0 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x8D0u);  // 004730B5 mov ecx, [eax+0x8D0]
    c.ebp = 0u;  // 004730BB xor ebp, ebp
    c.edx = 0u;  // 004730BD xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 004730C1 setnle dl
    W32(c.esp + 0x1Cu, c.ebp);  // 004730C4 mov [esp+0x1C], ebp
    c.ecx = c.edx;  // 004730C8 mov ecx, edx
    if (c.ecx == c.ebp) goto loc_0047348A;  // 004730CC jz 0x0047348A
loc_004730D2:
    c.esi = c.eax + 0x8C8u;  // 004730D2 lea esi, [eax+0x8C8]
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 004730DB jb 0x004730EC
        c.eax = c.ebp + 0x4u;  // 004730DD lea eax, [ebp+0x04]
        Push(c, c.eax);  // 004730E0 push eax
        c.ecx = c.ebp + 0x1u;  // 004730E1 lea ecx, [ebp+0x01]
        Push(c, c.ecx);  // 004730E4 push ecx
        c.ecx = c.esi;  // 004730E5 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004730EC);  // 004730E7 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004730EC mov eax, [esi]
    c.ebx = c.ebp * 4;  // 004730EE lea ebx, [ebp*4]
    c.edx = R32(c.eax + c.ebx * 1);  // 004730F5 mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 004730F8 add eax, ebx
    Push(c, c.edx);  // 004730FA push edx
    CallAt(c, R32(0x922214u), 0x00473101);  // 004730FB call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00473101 add esp, 0x04
    if (c.eax == 0) goto loc_0047346D;  // 00473106 jz 0x0047346D
    c.esi = R32(0x921D04u);  // 0047310C mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 00473112 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 00473118 add esi, 0x8C8
    if (c.ebp >= c.eax) {  // 00473120 jb 0x00473131
        c.eax = c.ebp + 0x4u;  // 00473122 lea eax, [ebp+0x04]
        Push(c, c.eax);  // 00473125 push eax
        c.ecx = c.ebp + 0x1u;  // 00473126 lea ecx, [ebp+0x01]
        Push(c, c.ecx);  // 00473129 push ecx
        c.ecx = c.esi;  // 0047312A mov ecx, esi
        CallAt(c, 0x00015A90, 0x00473131);  // 0047312C call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00473131 mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 00473133 add eax, ebx
    c.eax = R32(c.eax);  // 00473135 mov eax, [eax]
    Push(c, c.eax);  // 00473137 push eax
    CallAt(c, R32(0x922210u), 0x0047313E);  // 00473138 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0047313E add esp, 0x04
    if (c.eax == 0) goto loc_0047346D;  // 00473143 jz 0x0047346D
    c.esi = R32(0x921D04u);  // 00473149 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 0047314F mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 00473155 add esi, 0x8C8
    if (c.ebp >= c.eax) {  // 0047315D jb 0x0047316E
        c.edx = c.ebp + 0x4u;  // 0047315F lea edx, [ebp+0x04]
        Push(c, c.edx);  // 00473162 push edx
        c.eax = c.ebp + 0x1u;  // 00473163 lea eax, [ebp+0x01]
        Push(c, c.eax);  // 00473166 push eax
        c.ecx = c.esi;  // 00473167 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0047316E);  // 00473169 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0047316E mov eax, [esi]
    c.edx = R32(c.eax + c.ebx * 1);  // 00473170 mov edx, [eax+ebx*1]
    Push(c, c.ecx);  // 00473173 push ecx
    c.eax = c.eax + c.ebx;  // 00473174 add eax, ebx
    c.ecx = c.esp;  // 00473176 mov ecx, esp
    W32(c.esp + 0x68u, c.esp);  // 00473178 mov [esp+0x68], esp
    W32(c.ecx, c.edx);  // 0047317C mov [ecx], edx
    CallAt(c, 0x00191150, 0x00473183);  // 0047317E call 0x00191150
    c.eax = R32(c.eax);  // 00473183 mov eax, [eax]
    c.esi = R32(c.esp + 0xB0u);  // 00473185 mov esi, [esp+0xB0]
    c.ecx = 0u;  // 0047318C xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0047318E add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.esi)) ? 1u : 0u);  // 00473193 setl cl
    c.eax = c.ecx;  // 00473196 mov eax, ecx
    if (c.eax == 0) goto loc_00473469;  // 0047319A jz 0x00473469
    if (c.esi != 0x5u) goto loc_004732FE;  // 004731A3 jnz 0x004732FE
    if (c.ebp != 0) goto loc_004732FE;  // 004731AB jnz 0x004732FE
    Push(c, 0x7F9A8Cu);  // 004731B1 push 0x7F9A8C
    c.ecx = c.esp + 0x24u;  // 004731B6 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004731BF);  // 004731BA call 0x0011EB50
    Push(c, c.ebp);  // 004731BF push ebp
    Push(c, c.ebp);  // 004731C0 push ebp
    Push(c, c.ebp);  // 004731C1 push ebp
    c.edx = c.esp + 0x2Cu;  // 004731C2 lea edx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 004731C6 push 0xD786B4C
    Push(c, c.edx);  // 004731CB push edx
    W8(c.esp + 0xB4u, uint8_t(0x5u));  // 004731CC mov byte ptr [esp+0xB4], 0x05
    CallAt(c, R32(0x9221C4u), 0x004731DA);  // 004731D4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004731DA add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 004731DD lea ecx, [esp+0x20]
    c.edi = c.eax;  // 004731E1 mov edi, eax
    W8(c.esp + 0xA0u, uint8_t(0x1u));  // 004731E3 mov byte ptr [esp+0xA0], 0x01
    CallAt(c, 0x0011D640, 0x004731F0);  // 004731EB call 0x0011D640
loc_004731F0:
    c.esi = R32(0x921D04u);  // 004731F0 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004731F6 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004731FC add esi, 0x8C8
    if (int32_t(c.eax) == 0) {  // 00473204 jnbe 0x00473211
        Push(c, 0x4u);  // 00473206 push 0x04
        Push(c, 0x1u);  // 00473208 push 0x01
        c.ecx = c.esi;  // 0047320A mov ecx, esi
        CallAt(c, 0x00015A90, 0x00473211);  // 0047320C call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00473211 mov esi, [esi]
    c.eax = R32(c.esi);  // 00473213 mov eax, [esi]
    Push(c, c.eax);  // 00473215 push eax
    CallAt(c, R32(0x922214u), 0x0047321C);  // 00473216 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0047321C add esp, 0x04
    if (c.eax == 0) goto loc_004732EF;  // 00473221 jz 0x004732EF
    c.esi = R32(0x921D04u);  // 00473227 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 0047322D mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 00473233 add esi, 0x8C8
    if (int32_t(c.eax) == 0) {  // 0047323B jnbe 0x00473248
        Push(c, 0x4u);  // 0047323D push 0x04
        Push(c, 0x1u);  // 0047323F push 0x01
        c.ecx = c.esi;  // 00473241 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00473248);  // 00473243 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00473248 mov esi, [esi]
    c.esi = R32(c.esi);  // 0047324A mov esi, [esi]
    Push(c, c.esi);  // 0047324C push esi
    CallAt(c, R32(0x922210u), 0x00473253);  // 0047324D call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00473253 add esp, 0x04
    if (c.eax == 0) goto loc_004732EF;  // 00473258 jz 0x004732EF
    c.ecx = c.esp + 0x68u;  // 0047325E lea ecx, [esp+0x68]
    Push(c, c.edi);  // 00473262 push edi
    Push(c, c.ecx);  // 00473263 push ecx
    CallAt(c, R32(0x922BA0u), 0x0047326A);  // 00473264 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0047326A mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 0047326C mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00473270 mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 00473273 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 00473277 mov edx, [eax+0x08]
    c.eax = c.esp + 0x88u;  // 0047327A lea eax, [esp+0x88]
    Push(c, c.edi);  // 00473281 push edi
    Push(c, c.eax);  // 00473282 push eax
    W32(c.esp + 0x4Cu, c.edx);  // 00473283 mov [esp+0x4C], edx
    CallAt(c, R32(0x922B20u), 0x0047328D);  // 00473287 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0047328D mov ecx, [eax]
    c.esi = R32(0x921D04u);  // 0047328F mov esi, [0x00921D04]
    W32(c.esp + 0x68u, c.ecx);  // 00473295 mov [esp+0x68], ecx
    c.edx = R32(c.eax + 0x4u);  // 00473299 mov edx, [eax+0x04]
    W32(c.esp + 0x6Cu, c.edx);  // 0047329C mov [esp+0x6C], edx
    c.eax = R32(c.eax + 0x8u);  // 004732A0 mov eax, [eax+0x08]
    c.esi = c.esi + 0x8C8u;  // 004732A3 add esi, 0x8C8
    W32(c.esp + 0x70u, c.eax);  // 004732A9 mov [esp+0x70], eax
    c.eax = R32(c.esi + 0x8u);  // 004732AD mov eax, [esi+0x08]
    c.esp = c.esp + 0x10u;  // 004732B0 add esp, 0x10
    if (int32_t(c.eax) == 0) {  // 004732B5 jnbe 0x004732C2
        Push(c, 0x4u);  // 004732B7 push 0x04
        Push(c, 0x1u);  // 004732B9 push 0x01
        c.ecx = c.esi;  // 004732BB mov ecx, esi
        CallAt(c, 0x00015A90, 0x004732C2);  // 004732BD call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004732C2 mov esi, [esi]
    c.esi = R32(c.esi);  // 004732C4 mov esi, [esi]
    Push(c, 0x0u);  // 004732C6 push 0x00
    c.ecx = c.esp + 0x38u;  // 004732C8 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 004732CC push ecx
    c.edx = c.esp + 0x60u;  // 004732CD lea edx, [esp+0x60]
    Push(c, c.edx);  // 004732D1 push edx
    Push(c, c.esi);  // 004732D2 push esi
    CallAt(c, R32(0x9226F8u), 0x004732D9);  // 004732D3 call [0x009226F8]
    c.esp = c.esp + 0x10u;  // 004732D9 add esp, 0x10
    if ((c.eax & 0xFF) != 0) goto loc_004732EF;  // 004732DE jnz 0x004732EF
    Push(c, 0x0u);  // 004732E0 push 0x00
    CallAt(c, 0x0011E540, 0x004732E7);  // 004732E2 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 004732E7 add esp, 0x04
    goto loc_004731F0;  // 004732EA jmp 0x004731F0
loc_004732EF:
    Push(c, 0x0u);  // 004732EF push 0x00
    CallAt(c, 0x0011E540, 0x004732F6);  // 004732F1 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 004732F6 add esp, 0x04
    goto loc_0047346D;  // 004732F9 jmp 0x0047346D
loc_004732FE:
    c.eax = R32(c.esp + 0x18u);  // 004732FE mov eax, [esp+0x18]
    if (int32_t(c.ebp) >= int32_t(c.eax)) {  // 00473304 jl 0x0047330B
        c.edi = c.eax;  // 00473306 mov edi, eax
        c.edi = c.edi - 1u;  // 00473308 dec edi
        goto loc_00473310;  // 00473309 jmp 0x00473310
    }
    c.edi = c.ebp;  // 0047330B mov edi, ebp
    c.ecx = c.ecx;  // 0047330D lea ecx, [ecx]
loc_00473310:
    c.esi = R32(0x921D04u);  // 00473310 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 00473316 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 0047331C add esi, 0x8C8
    if (c.ebp >= c.eax) {  // 00473324 jb 0x00473335
        c.eax = c.ebp + 0x4u;  // 00473326 lea eax, [ebp+0x04]
        Push(c, c.eax);  // 00473329 push eax
        c.ecx = c.ebp + 0x1u;  // 0047332A lea ecx, [ebp+0x01]
        Push(c, c.ecx);  // 0047332D push ecx
        c.ecx = c.esi;  // 0047332E mov ecx, esi
        CallAt(c, 0x00015A90, 0x00473335);  // 00473330 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00473335 mov eax, [esi]
    c.edx = R32(c.eax + c.ebx * 1);  // 00473337 mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0047333A add eax, ebx
    Push(c, c.edx);  // 0047333C push edx
    CallAt(c, R32(0x922214u), 0x00473343);  // 0047333D call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00473343 add esp, 0x04
    if (c.eax == 0) goto loc_004732EF;  // 00473348 jz 0x004732EF
    c.esi = R32(0x921D04u);  // 0047334A mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 00473350 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 00473356 add esi, 0x8C8
    if (c.ebp >= c.eax) {  // 0047335E jb 0x0047336F
        c.eax = c.ebp + 0x4u;  // 00473360 lea eax, [ebp+0x04]
        Push(c, c.eax);  // 00473363 push eax
        c.ecx = c.ebp + 0x1u;  // 00473364 lea ecx, [ebp+0x01]
        Push(c, c.ecx);  // 00473367 push ecx
        c.ecx = c.esi;  // 00473368 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0047336F);  // 0047336A call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0047336F mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 00473371 add eax, ebx
    c.eax = R32(c.eax);  // 00473373 mov eax, [eax]
    Push(c, c.eax);  // 00473375 push eax
    CallAt(c, R32(0x922210u), 0x0047337C);  // 00473376 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0047337C add esp, 0x04
    if (c.eax == 0) goto loc_004732EF;  // 00473381 jz 0x004732EF
    if (c.edi >= R32(c.esp + 0x18u)) {  // 0047338B jb 0x0047339E
        c.eax = c.edi + 0x4u;  // 0047338D lea eax, [edi+0x04]
        Push(c, c.eax);  // 00473390 push eax
        c.ecx = c.edi + 0x1u;  // 00473391 lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 00473394 push ecx
        c.ecx = c.esp + 0x18u;  // 00473395 lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x0047339E);  // 00473399 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x10u);  // 0047339E mov edx, [esp+0x10]
    c.esi = c.edx + c.edi * 4;  // 004733A2 lea esi, [edx+edi*4]
    c.eax = c.esi;  // 004733A5 mov eax, esi
    c.eax = R32(c.eax);  // 004733A7 mov eax, [eax]
    Push(c, c.eax);  // 004733A9 push eax
    c.ecx = c.esp + 0x78u;  // 004733AA lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 004733AE push ecx
    CallAt(c, R32(0x922BA0u), 0x004733B5);  // 004733AF call [0x00922BA0]
    c.edx = R32(c.eax);  // 004733B5 mov edx, [eax]
    W32(c.esp + 0x54u, c.edx);  // 004733B7 mov [esp+0x54], edx
    c.ecx = R32(c.eax + 0x4u);  // 004733BB mov ecx, [eax+0x04]
    W32(c.esp + 0x58u, c.ecx);  // 004733BE mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x8u);  // 004733C2 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x20u);  // 004733C5 mov eax, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 004733C9 add esp, 0x08
    ua = c.edi; ub = c.eax;
    W32(c.esp + 0x54u, c.edx);  // 004733CE mov [esp+0x54], edx
    if (ua >= ub) {  // 004733D2 jb 0x004733EC
        c.eax = c.edi + 0x4u;  // 004733D4 lea eax, [edi+0x04]
        Push(c, c.eax);  // 004733D7 push eax
        c.ecx = c.edi + 0x1u;  // 004733D8 lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 004733DB push ecx
        c.ecx = c.esp + 0x18u;  // 004733DC lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x004733E5);  // 004733E0 call 0x00015A90
        c.edx = R32(c.esp + 0x10u);  // 004733E5 mov edx, [esp+0x10]
        c.esi = c.edx + c.edi * 4;  // 004733E9 lea esi, [edx+edi*4]
    }
    c.eax = R32(c.esi);  // 004733EC mov eax, [esi]
    Push(c, c.eax);  // 004733EE push eax
    c.ecx = c.esp + 0x90u;  // 004733EF lea ecx, [esp+0x90]
    Push(c, c.ecx);  // 004733F6 push ecx
    CallAt(c, R32(0x922B20u), 0x004733FD);  // 004733F7 call [0x00922B20]
    c.edx = R32(c.eax);  // 004733FD mov edx, [eax]
    c.esi = R32(0x921D04u);  // 004733FF mov esi, [0x00921D04]
    W32(c.esp + 0x48u, c.edx);  // 00473405 mov [esp+0x48], edx
    c.ecx = R32(c.eax + 0x4u);  // 00473409 mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.ecx);  // 0047340C mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00473410 mov edx, [eax+0x08]
    c.esi = c.esi + 0x8C8u;  // 00473413 add esi, 0x8C8
    W32(c.esp + 0x50u, c.edx);  // 00473419 mov [esp+0x50], edx
    c.eax = R32(c.esi + 0x8u);  // 0047341D mov eax, [esi+0x08]
    c.esp = c.esp + 0x8u;  // 00473420 add esp, 0x08
    if (c.ebp >= c.eax) {  // 00473425 jb 0x00473436
        c.eax = c.ebp + 0x4u;  // 00473427 lea eax, [ebp+0x04]
        Push(c, c.eax);  // 0047342A push eax
        c.ecx = c.ebp + 0x1u;  // 0047342B lea ecx, [ebp+0x01]
        Push(c, c.ecx);  // 0047342E push ecx
        c.ecx = c.esi;  // 0047342F mov ecx, esi
        CallAt(c, 0x00015A90, 0x00473436);  // 00473431 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00473436 mov eax, [esi]
    Push(c, 0x0u);  // 00473438 push 0x00
    c.edx = c.esp + 0x50u;  // 0047343A lea edx, [esp+0x50]
    Push(c, c.edx);  // 0047343E push edx
    c.eax = c.eax + c.ebx;  // 0047343F add eax, ebx
    c.eax = R32(c.eax);  // 00473441 mov eax, [eax]
    c.ecx = c.esp + 0x48u;  // 00473443 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 00473447 push ecx
    Push(c, c.eax);  // 00473448 push eax
    CallAt(c, R32(0x9226F8u), 0x0047344F);  // 00473449 call [0x009226F8]
    c.esp = c.esp + 0x10u;  // 0047344F add esp, 0x10
    if ((c.eax & 0xFF) != 0) goto loc_004732EF;  // 00473454 jnz 0x004732EF
    Push(c, 0x0u);  // 0047345A push 0x00
    CallAt(c, 0x0011E540, 0x00473461);  // 0047345C call 0x0011E540
    c.esp = c.esp + 0x4u;  // 00473461 add esp, 0x04
    goto loc_00473310;  // 00473464 jmp 0x00473310
loc_00473469:
    W32(c.esp + 0x1Cu, R32(c.esp + 0x1Cu) + 1u);  // 00473469 inc [esp+0x1C]
loc_0047346D:
    c.eax = R32(0x921D04u);  // 0047346D mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x8D0u);  // 00473472 mov ecx, [eax+0x8D0]
    c.edx = 0u;  // 00473478 xor edx, edx
    c.ebp = c.ebp + 1u;  // 0047347A inc ebp
    SetLow8(c.edx, (int32_t(c.ebp) < int32_t(c.ecx)) ? 1u : 0u);  // 0047347D setl dl
    c.ecx = c.edx;  // 00473480 mov ecx, edx
    if (c.ecx != 0) goto loc_004730D2;  // 00473484 jnz 0x004730D2
loc_0047348A:
    Push(c, 0x0u);  // 0047348A push 0x00
    CallAt(c, 0x0011E540, 0x00473491);  // 0047348C call 0x0011E540
    c.edx = R32(c.esp + 0x20u);  // 00473491 mov edx, [esp+0x20]
    c.eax = 0u;  // 00473495 xor eax, eax
    c.esp = c.esp + 0x4u;  // 00473497 add esp, 0x04
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(0x4u)) ? 1u : 0u);  // 0047349D setl al
    if (c.eax != 0) goto loc_004730B0;  // 004734A2 jnz 0x004730B0
    W8(c.esp + 0xA0u, uint8_t((c.eax & 0xFF)));  // 004734A8 mov byte ptr [esp+0xA0], al
    c.eax = R32(c.esp + 0x28u);  // 004734AF mov eax, [esp+0x28]
    if (c.eax != 0) {  // 004734B5 jz 0x004734C0
        Push(c, c.eax);  // 004734B7 push eax
        CallAt(c, 0x002F5E10, 0x004734BD);  // 004734B8 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004734BD add esp, 0x04
    }
    c.eax = R32(c.esp + 0x10u);  // 004734C0 mov eax, [esp+0x10]
    ua = c.eax;
    W32(c.esp + 0xA0u, 0xFFFFFFFFu);  // 004734C6 mov dword ptr [esp+0xA0], 0xFFFFFFFF
    if (ua != 0) {  // 004734D1 jz 0x004734DC
        Push(c, c.eax);  // 004734D3 push eax
        CallAt(c, 0x002F5E10, 0x004734D9);  // 004734D4 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004734D9 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x98u);  // 004734DC mov ecx, [esp+0x98]
    c.edi = Pop(c);  // 004734E3 pop edi
    c.esi = Pop(c);  // 004734E4 pop esi
    c.ebp = Pop(c);  // 004734E5 pop ebp
    W32(c.fs_base, c.ecx);  // 004734E6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004734ED pop ebx
    c.esp = c.esp + 0x94u;  // 004734EE add esp, 0x94
    return Ret(c);  // 004734F4 ret
}

// BroLvl_oran_WaitFrames_476F00 (00476F00): the texts friendly_bomb_explosion, mg2_2_fx_forward, mg2_2_fx_upper, mg2_2_fx_upper_forward, mg2_2_fake_target0, mg2_2_fake_target1, mg2_2_fake_target2, lower_smoke, upper_smoke, artillery_dirt, smk_mist_plume_md_black_f25; calls ScriptString_FromText, ScriptString_Release, Scr_WaitFrames, Scr_WaitTill, Scr_Wait, FUN_0046c3f0; the script interface's 0x9221C4, 0x922B20, 0x922280, 0x922890, 0x922928, 0x92216C, 0x9221E0, 0x922428, 0x9221DC, 0x922894, 0x9221A4; an SEH frame
void BroLvl_oran_WaitFrames_476F00(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00476F00 push 0xFFFFFFFF
    Push(c, 0x340348u);  // 00476F02 push 0x340348
    c.eax = R32(c.fs_base);  // 00476F07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00476F0D push eax
    W32(c.fs_base, c.esp);  // 00476F0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 00476F15 sub esp, 0x58
    Push(c, c.ebx);  // 00476F18 push ebx
    Push(c, c.ebp);  // 00476F19 push ebp
    Push(c, c.esi);  // 00476F1A push esi
    Push(c, c.edi);  // 00476F1B push edi
    Push(c, 0x7F9CF8u);  // 00476F1C push 0x7F9CF8
    c.ecx = c.esp + 0x14u;  // 00476F21 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00476F2A);  // 00476F25 call 0x0011EB50
    Push(c, 0x0u);  // 00476F2A push 0x00
    Push(c, 0x0u);  // 00476F2C push 0x00
    Push(c, 0x0u);  // 00476F2E push 0x00
    c.eax = c.esp + 0x1Cu;  // 00476F30 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00476F34 push 0xD786B4C
    Push(c, c.eax);  // 00476F39 push eax
    W32(c.esp + 0x84u, 0x0u);  // 00476F3A mov dword ptr [esp+0x84], 0x00
    CallAt(c, R32(0x9221C4u), 0x00476F4B);  // 00476F45 call [0x009221C4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00476F4B or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00476F4E add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00476F51 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00476F55 mov edi, eax
    W32(c.esp + 0x70u, c.esi);  // 00476F57 mov [esp+0x70], esi
    CallAt(c, 0x0011D640, 0x00476F60);  // 00476F5B call 0x0011D640
    Push(c, 0x7F9CE4u);  // 00476F60 push 0x7F9CE4
    c.ecx = c.esp + 0x14u;  // 00476F65 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00476F6E);  // 00476F69 call 0x0011EB50
    Push(c, 0x0u);  // 00476F6E push 0x00
    Push(c, 0x0u);  // 00476F70 push 0x00
    Push(c, 0x0u);  // 00476F72 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00476F74 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00476F78 push 0xD786B4C
    Push(c, c.ecx);  // 00476F7D push ecx
    W32(c.esp + 0x84u, 0x1u);  // 00476F7E mov dword ptr [esp+0x84], 0x01
    CallAt(c, R32(0x9221C4u), 0x00476F8F);  // 00476F89 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00476F8F add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00476F92 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 00476F96 mov ebp, eax
    W32(c.esp + 0x70u, c.esi);  // 00476F98 mov [esp+0x70], esi
    CallAt(c, 0x0011D640, 0x00476FA1);  // 00476F9C call 0x0011D640
    Push(c, 0x7F9CD4u);  // 00476FA1 push 0x7F9CD4
    c.ecx = c.esp + 0x14u;  // 00476FA6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00476FAF);  // 00476FAA call 0x0011EB50
    Push(c, 0x0u);  // 00476FAF push 0x00
    Push(c, 0x0u);  // 00476FB1 push 0x00
    Push(c, 0x0u);  // 00476FB3 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00476FB5 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00476FB9 push 0xD786B4C
    Push(c, c.edx);  // 00476FBE push edx
    W32(c.esp + 0x84u, 0x2u);  // 00476FBF mov dword ptr [esp+0x84], 0x02
    CallAt(c, R32(0x9221C4u), 0x00476FD0);  // 00476FCA call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00476FD0 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00476FD3 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 00476FD7 mov ebx, eax
    W32(c.esp + 0x70u, c.esi);  // 00476FD9 mov [esp+0x70], esi
    CallAt(c, 0x0011D640, 0x00476FE2);  // 00476FDD call 0x0011D640
    Push(c, 0x7F9CBCu);  // 00476FE2 push 0x7F9CBC
    c.ecx = c.esp + 0x14u;  // 00476FE7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00476FF0);  // 00476FEB call 0x0011EB50
    Push(c, 0x0u);  // 00476FF0 push 0x00
    Push(c, 0x0u);  // 00476FF2 push 0x00
    Push(c, 0x0u);  // 00476FF4 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00476FF6 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00476FFA push 0xD786B4C
    Push(c, c.eax);  // 00476FFF push eax
    W32(c.esp + 0x84u, 0x3u);  // 00477000 mov dword ptr [esp+0x84], 0x03
    CallAt(c, R32(0x9221C4u), 0x00477011);  // 0047700B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00477011 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00477014 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.eax);  // 00477018 mov [esp+0x14], eax
    W32(c.esp + 0x70u, c.esi);  // 0047701C mov [esp+0x70], esi
    CallAt(c, 0x0011D640, 0x00477025);  // 00477020 call 0x0011D640
    c.ecx = c.esp + 0x44u;  // 00477025 lea ecx, [esp+0x44]
    Push(c, c.edi);  // 00477029 push edi
    Push(c, c.ecx);  // 0047702A push ecx
    CallAt(c, R32(0x922B20u), 0x00477031);  // 0047702B call [0x00922B20]
    c.edx = R32(c.eax);  // 00477031 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00477033 mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 00477036 mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.ecx);  // 0047703A mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0047703E mov edx, [eax+0x08]
    c.eax = c.esp + 0x58u;  // 00477041 lea eax, [esp+0x58]
    Push(c, c.ebp);  // 00477045 push ebp
    Push(c, c.eax);  // 00477046 push eax
    W32(c.esp + 0x38u, c.edx);  // 00477047 mov [esp+0x38], edx
    CallAt(c, R32(0x922B20u), 0x00477051);  // 0047704B call [0x00922B20]
    c.ecx = R32(c.eax);  // 00477051 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00477053 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00477056 mov eax, [eax+0x08]
    W32(c.esp + 0x3Cu, c.ecx);  // 00477059 mov [esp+0x3C], ecx
    LoadSS(c, 2, R32(c.esp + 0x3Cu));  // 0047705D movss xmm2, dword ptr [esp+0x3C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x30u);  // 00477063 subss xmm2, [esp+0x30]
    W32(c.esp + 0x40u, c.edx);  // 00477069 mov [esp+0x40], edx
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 0047706D movss xmm1, dword ptr [esp+0x40]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x34u);  // 00477073 subss xmm1, [esp+0x34]
    W32(c.esp + 0x44u, c.eax);  // 00477079 mov [esp+0x44], eax
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 0047707D movss xmm0, dword ptr [esp+0x44]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x38u);  // 00477083 subss xmm0, [esp+0x38]
    c.ecx = c.esp + 0x48u;  // 00477089 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0047708D push ecx
    c.edx = c.esp + 0x34u;  // 0047708E lea edx, [esp+0x34]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00477092 movss [esp+0x54], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 00477098 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 004770A0 push edx
    W32(c.esp + 0x50u, c.xmm[2].u[0]);  // 004770A1 movss [esp+0x50], xmm2
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 004770A7 movss [esp+0x54], xmm1
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004770AD movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004770B3 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004770B9 movss [esp+0x40], xmm0
    CallAt(c, R32(0x922280u), 0x004770C5);  // 004770BF call [0x00922280]
    c.eax = c.esp + 0x68u;  // 004770C5 lea eax, [esp+0x68]
    Push(c, c.ebx);  // 004770C9 push ebx
    Push(c, c.eax);  // 004770CA push eax
    CallAt(c, R32(0x922B20u), 0x004770D1);  // 004770CB call [0x00922B20]
    c.ecx = R32(c.eax);  // 004770D1 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004770D3 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004770D6 mov eax, [eax+0x08]
    W32(c.esp + 0x58u, c.ecx);  // 004770D9 mov [esp+0x58], ecx
    c.ecx = R32(c.esp + 0x34u);  // 004770DD mov ecx, [esp+0x34]
    W32(c.esp + 0x5Cu, c.edx);  // 004770E1 mov [esp+0x5C], edx
    Push(c, c.ecx);  // 004770E5 push ecx
    c.edx = c.esp + 0x80u;  // 004770E6 lea edx, [esp+0x80]
    Push(c, c.edx);  // 004770ED push edx
    W32(c.esp + 0x68u, c.eax);  // 004770EE mov [esp+0x68], eax
    CallAt(c, R32(0x922B20u), 0x004770F8);  // 004770F2 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004770F8 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004770FA mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004770FD mov eax, [eax+0x08]
    W32(c.esp + 0x54u, c.ecx);  // 00477100 mov [esp+0x54], ecx
    LoadSS(c, 2, R32(c.esp + 0x54u));  // 00477104 movss xmm2, dword ptr [esp+0x54]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x60u);  // 0047710A subss xmm2, [esp+0x60]
    W32(c.esp + 0x58u, c.edx);  // 00477110 mov [esp+0x58], edx
    LoadSS(c, 1, R32(c.esp + 0x58u));  // 00477114 movss xmm1, dword ptr [esp+0x58]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x64u);  // 0047711A subss xmm1, [esp+0x64]
    W32(c.esp + 0x5Cu, c.eax);  // 00477120 mov [esp+0x5C], eax
    LoadSS(c, 0, R32(c.esp + 0x5Cu));  // 00477124 movss xmm0, dword ptr [esp+0x5C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x68u);  // 0047712A subss xmm0, [esp+0x68]
    c.ecx = c.esp + 0x6Cu;  // 00477130 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 00477134 push ecx
    c.edx = c.esp + 0x58u;  // 00477135 lea edx, [esp+0x58]
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 00477139 movss [esp+0x78], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0047713F movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 00477147 push edx
    W32(c.esp + 0x74u, c.xmm[2].u[0]);  // 00477148 movss [esp+0x74], xmm2
    W32(c.esp + 0x78u, c.xmm[1].u[0]);  // 0047714E movss [esp+0x78], xmm1
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00477154 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0047715A movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00477160 movss [esp+0x64], xmm0
    CallAt(c, R32(0x922280u), 0x0047716C);  // 00477166 call [0x00922280]
    c.esp = c.esp + 0x30u;  // 0047716C add esp, 0x30
    Push(c, 0x7F9CA8u);  // 0047716F push 0x7F9CA8
    c.ecx = c.esp + 0x14u;  // 00477174 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0047717D);  // 00477178 call 0x0011EB50
    Push(c, 0x0u);  // 0047717D push 0x00
    Push(c, 0x0u);  // 0047717F push 0x00
    Push(c, 0x0u);  // 00477181 push 0x00
    Push(c, 0xD786B4Cu);  // 00477183 push 0xD786B4C
    c.eax = c.esp + 0x20u;  // 00477188 lea eax, [esp+0x20]
    W32(c.esp + 0x80u, 0x4u);  // 0047718C mov dword ptr [esp+0x80], 0x04
    Push(c, c.eax);  // 00477197 push eax
    CallAt(c, R32(0x9221C4u), 0x0047719E);  // 00477198 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0047719E add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004771A1 lea ecx, [esp+0x10]
    W32(c.esp + 0x70u, c.esi);  // 004771A5 mov [esp+0x70], esi
    CallAt(c, 0x0011D640, 0x004771AE);  // 004771A9 call 0x0011D640
    Push(c, 0x7F9C94u);  // 004771AE push 0x7F9C94
    c.ecx = c.esp + 0x14u;  // 004771B3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004771BC);  // 004771B7 call 0x0011EB50
    Push(c, 0x0u);  // 004771BC push 0x00
    Push(c, 0x0u);  // 004771BE push 0x00
    Push(c, 0x0u);  // 004771C0 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 004771C2 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004771C6 push 0xD786B4C
    Push(c, c.ecx);  // 004771CB push ecx
    W32(c.esp + 0x84u, 0x5u);  // 004771CC mov dword ptr [esp+0x84], 0x05
    CallAt(c, R32(0x9221C4u), 0x004771DD);  // 004771D7 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004771DD add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004771E0 lea ecx, [esp+0x10]
    W32(c.esp + 0x70u, c.esi);  // 004771E4 mov [esp+0x70], esi
    CallAt(c, 0x0011D640, 0x004771ED);  // 004771E8 call 0x0011D640
    Push(c, 0x7F9C80u);  // 004771ED push 0x7F9C80
    c.ecx = c.esp + 0x14u;  // 004771F2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004771FB);  // 004771F6 call 0x0011EB50
    Push(c, 0x0u);  // 004771FB push 0x00
    Push(c, 0x0u);  // 004771FD push 0x00
    Push(c, 0x0u);  // 004771FF push 0x00
    c.edx = c.esp + 0x1Cu;  // 00477201 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00477205 push 0xD786B4C
    Push(c, c.edx);  // 0047720A push edx
    W32(c.esp + 0x84u, 0x6u);  // 0047720B mov dword ptr [esp+0x84], 0x06
    CallAt(c, R32(0x9221C4u), 0x0047721C);  // 00477216 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0047721C add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0047721F lea ecx, [esp+0x10]
    W32(c.esp + 0x70u, c.esi);  // 00477223 mov [esp+0x70], esi
    CallAt(c, 0x0011D640, 0x0047722C);  // 00477227 call 0x0011D640
    Push(c, 0x7F9C74u);  // 0047722C push 0x7F9C74
    c.ecx = c.esp + 0x14u;  // 00477231 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0047723A);  // 00477235 call 0x0011EB50
    Push(c, 0x0u);  // 0047723A push 0x00
    Push(c, 0x0u);  // 0047723C push 0x00
    Push(c, 0x0u);  // 0047723E push 0x00
    c.eax = c.esp + 0x1Cu;  // 00477240 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00477244 push 0xD786B4C
    Push(c, c.eax);  // 00477249 push eax
    W32(c.esp + 0x84u, 0x7u);  // 0047724A mov dword ptr [esp+0x84], 0x07
    CallAt(c, R32(0x9221C4u), 0x0047725B);  // 00477255 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0047725B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0047725E lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 00477262 mov [esp+0x18], eax
    W32(c.esp + 0x70u, c.esi);  // 00477266 mov [esp+0x70], esi
    CallAt(c, 0x0011D640, 0x0047726F);  // 0047726A call 0x0011D640
    Push(c, 0x7F9C68u);  // 0047726F push 0x7F9C68
    c.ecx = c.esp + 0x14u;  // 00477274 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0047727D);  // 00477278 call 0x0011EB50
    Push(c, 0x0u);  // 0047727D push 0x00
    Push(c, 0x0u);  // 0047727F push 0x00
    Push(c, 0x0u);  // 00477281 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00477283 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00477287 push 0xD786B4C
    Push(c, c.ecx);  // 0047728C push ecx
    W32(c.esp + 0x84u, 0x8u);  // 0047728D mov dword ptr [esp+0x84], 0x08
    CallAt(c, R32(0x9221C4u), 0x0047729E);  // 00477298 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0047729E add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004772A1 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.eax);  // 004772A5 mov [esp+0x1C], eax
    W32(c.esp + 0x70u, c.esi);  // 004772A9 mov [esp+0x70], esi
    CallAt(c, 0x0011D640, 0x004772B2);  // 004772AD call 0x0011D640
    c.ebp = R32(c.esp + 0x7Cu);  // 004772B2 mov ebp, [esp+0x7C]
    Push(c, 0x40A00000u);  // 004772B6 push 0x40A00000
    Push(c, 0x0u);  // 004772BB push 0x00
    Push(c, c.ebp);  // 004772BD push ebp
    CallAt(c, R32(0x922890u), 0x004772C4);  // 004772BE call [0x00922890]
    Push(c, 0x0u);  // 004772C4 push 0x00
    CallAt(c, 0x0011E540, 0x004772CB);  // 004772C6 call 0x0011E540
    LoadSS(c, 0, R32(0x83ECE8u));  // 004772CB movss xmm0, dword ptr [0x0083ECE8]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004772D3 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 004772D9 movss xmm0, dword ptr [0x0083EC9C]
    Push(c, 0x18u);  // 004772E1 push 0x18
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 004772E3 movss [esp+0x90], xmm0
    CallAt(c, R32(0x922928u), 0x004772F2);  // 004772EC call [0x00922928]
    c.esp = c.esp + 0x14u;  // 004772F2 add esp, 0x14
    if (c.eax != 0) {  // 004772F7 jz 0x0047731C
        c.edx = R32(c.esp + 0x7Cu);  // 004772F9 mov edx, [esp+0x7C]
        c.ecx = R32(c.esp + 0x14u);  // 004772FD mov ecx, [esp+0x14]
        W32(c.eax, 0x7F4A4Cu);  // 00477301 mov dword ptr [eax], 0x7F4A4C
        W32(c.eax + 0x4u, 0x46C200u);  // 00477307 mov dword ptr [eax+0x04], 0x46C200
        W32(c.eax + 0x8u, c.ebp);  // 0047730E mov [eax+0x08], ebp
        W32(c.eax + 0xCu, c.edi);  // 00477311 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, c.edx);  // 00477314 mov [eax+0x10], edx
        W32(c.eax + 0x14u, c.ecx);  // 00477317 mov [eax+0x14], ecx
        goto loc_0047731E;  // 0047731A jmp 0x0047731E
    }
    c.eax = 0u;  // 0047731C xor eax, eax
loc_0047731E:
    Push(c, 0x0u);  // 0047731E push 0x00
    Push(c, c.eax);  // 00477320 push eax
    Push(c, c.ebp);  // 00477321 push ebp
    Push(c, 0x0u);  // 00477322 push 0x00
    Push(c, 0x0u);  // 00477324 push 0x00
    Push(c, 0x0u);  // 00477326 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0047732E);  // 00477328 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0047732E add esp, 0x18
    c.eax = 0xAB7804BAu;  // 00477331 mov eax, 0xAB7804BA
    Push(c, c.eax);  // 00477336 push eax
    Push(c, c.ecx);  // 00477337 push ecx
    c.eax = c.esp;  // 00477338 mov eax, esp
    W32(c.esp + 0x84u, c.esp);  // 0047733A mov [esp+0x84], esp
    W32(c.eax, c.ebp);  // 00477341 mov [eax], ebp
    CallAt(c, 0x0011E570, 0x00477348);  // 00477343 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00477348 add esp, 0x08
    Push(c, 0x7F7C7Cu);  // 0047734B push 0x7F7C7C
    c.ecx = c.esp + 0x80u;  // 00477350 lea ecx, [esp+0x80]
    CallAt(c, 0x0011EB50, 0x0047735C);  // 00477357 call 0x0011EB50
    c.edx = R32(c.esp + 0x20u);  // 0047735C mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x24u);  // 00477360 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x28u);  // 00477364 mov ecx, [esp+0x28]
    Push(c, 0x0u);  // 00477368 push 0x00
    W32(c.esp + 0x48u, c.edx);  // 0047736A mov [esp+0x48], edx
    Push(c, 0x0u);  // 0047736E push 0x00
    c.edx = c.esp + 0x4Cu;  // 00477370 lea edx, [esp+0x4C]
    W32(c.esp + 0x50u, c.eax);  // 00477374 mov [esp+0x50], eax
    Push(c, c.edx);  // 00477378 push edx
    c.eax = c.esp + 0x88u;  // 00477379 lea eax, [esp+0x88]
    Push(c, c.eax);  // 00477380 push eax
    Push(c, c.edi);  // 00477381 push edi
    W32(c.esp + 0x84u, 0x9u);  // 00477382 mov dword ptr [esp+0x84], 0x09
    W32(c.esp + 0x60u, c.ecx);  // 0047738D mov [esp+0x60], ecx
    CallAt(c, R32(0x9221E0u), 0x00477397);  // 00477391 call [0x009221E0]
    c.esp = c.esp + 0x14u;  // 00477397 add esp, 0x14
    c.ecx = c.esp + 0x7Cu;  // 0047739A lea ecx, [esp+0x7C]
    W32(c.esp + 0x70u, c.esi);  // 0047739E mov [esp+0x70], esi
    CallAt(c, 0x0011D640, 0x004773A7);  // 004773A2 call 0x0011D640
    c.ecx = c.esp + 0x5Cu;  // 004773A7 lea ecx, [esp+0x5C]
    Push(c, c.edi);  // 004773AB push edi
    Push(c, c.ecx);  // 004773AC push ecx
    CallAt(c, R32(0x922B20u), 0x004773B3);  // 004773AD call [0x00922B20]
    c.edx = R32(c.eax);  // 004773B3 mov edx, [eax]
    W32(c.esp + 0x4Cu, c.edx);  // 004773B5 mov [esp+0x4C], edx
    c.ecx = R32(c.eax + 0x4u);  // 004773B9 mov ecx, [eax+0x04]
    Push(c, 0x447A0000u);  // 004773BC push 0x447A0000
    W32(c.esp + 0x54u, c.ecx);  // 004773C1 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x8u);  // 004773C5 mov edx, [eax+0x08]
    Push(c, 0x447A0000u);  // 004773C8 push 0x447A0000
    c.eax = c.esp + 0x54u;  // 004773CD lea eax, [esp+0x54]
    Push(c, 0x43800000u);  // 004773D1 push 0x43800000
    Push(c, c.eax);  // 004773D6 push eax
    W32(c.esp + 0x64u, c.edx);  // 004773D7 mov [esp+0x64], edx
    CallAt(c, R32(0x922428u), 0x004773E1);  // 004773DB call [0x00922428]
    Push(c, 0x40000000u);  // 004773E1 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x004773EB);  // 004773E6 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 004773EB add esp, 0x1C
    Push(c, 0x7F7C7Cu);  // 004773EE push 0x7F7C7C
    c.ecx = c.esp + 0x80u;  // 004773F3 lea ecx, [esp+0x80]
    CallAt(c, 0x0011EB50, 0x004773FF);  // 004773FA call 0x0011EB50
    c.ecx = R32(c.esp + 0x2Cu);  // 004773FF mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 00477403 mov edx, [esp+0x30]
    c.eax = R32(c.esp + 0x34u);  // 00477407 mov eax, [esp+0x34]
    Push(c, 0x0u);  // 0047740B push 0x00
    W32(c.esp + 0x48u, c.ecx);  // 0047740D mov [esp+0x48], ecx
    Push(c, 0x0u);  // 00477411 push 0x00
    c.ecx = c.esp + 0x4Cu;  // 00477413 lea ecx, [esp+0x4C]
    W32(c.esp + 0x50u, c.edx);  // 00477417 mov [esp+0x50], edx
    Push(c, c.ecx);  // 0047741B push ecx
    c.edx = c.esp + 0x88u;  // 0047741C lea edx, [esp+0x88]
    Push(c, c.edx);  // 00477423 push edx
    Push(c, c.ebx);  // 00477424 push ebx
    W32(c.esp + 0x84u, 0xAu);  // 00477425 mov dword ptr [esp+0x84], 0x0A
    W32(c.esp + 0x60u, c.eax);  // 00477430 mov [esp+0x60], eax
    CallAt(c, R32(0x9221E0u), 0x0047743A);  // 00477434 call [0x009221E0]
    c.esp = c.esp + 0x14u;  // 0047743A add esp, 0x14
    c.ecx = c.esp + 0x7Cu;  // 0047743D lea ecx, [esp+0x7C]
    W32(c.esp + 0x70u, c.esi);  // 00477441 mov [esp+0x70], esi
    CallAt(c, 0x0011D640, 0x0047744A);  // 00477445 call 0x0011D640
    c.eax = c.esp + 0x5Cu;  // 0047744A lea eax, [esp+0x5C]
    Push(c, c.ebx);  // 0047744E push ebx
    Push(c, c.eax);  // 0047744F push eax
    CallAt(c, R32(0x922B20u), 0x00477456);  // 00477450 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00477456 mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 00477458 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0047745C mov edx, [eax+0x04]
    Push(c, 0x447A0000u);  // 0047745F push 0x447A0000
    Push(c, 0x447A0000u);  // 00477464 push 0x447A0000
    W32(c.esp + 0x58u, c.edx);  // 00477469 mov [esp+0x58], edx
    c.eax = R32(c.eax + 0x8u);  // 0047746D mov eax, [eax+0x08]
    c.ecx = c.esp + 0x54u;  // 00477470 lea ecx, [esp+0x54]
    Push(c, 0x43800000u);  // 00477474 push 0x43800000
    Push(c, c.ecx);  // 00477479 push ecx
    W32(c.esp + 0x64u, c.eax);  // 0047747A mov [esp+0x64], eax
    CallAt(c, R32(0x922428u), 0x00477484);  // 0047747E call [0x00922428]
    c.esp = c.esp + 0x18u;  // 00477484 add esp, 0x18
    Push(c, 0x7F97F4u);  // 00477487 push 0x7F97F4
    c.ecx = c.esp + 0x80u;  // 0047748C lea ecx, [esp+0x80]
    CallAt(c, 0x0011EB50, 0x00477498);  // 00477493 call 0x0011EB50
    c.eax = R32(c.esp + 0x18u);  // 00477498 mov eax, [esp+0x18]
    Push(c, 0x0u);  // 0047749C push 0x00
    Push(c, 0x0u);  // 0047749E push 0x00
    Push(c, 0x0u);  // 004774A0 push 0x00
    c.edx = c.esp + 0x88u;  // 004774A2 lea edx, [esp+0x88]
    Push(c, c.edx);  // 004774A9 push edx
    Push(c, c.eax);  // 004774AA push eax
    W32(c.esp + 0x84u, 0xBu);  // 004774AB mov dword ptr [esp+0x84], 0x0B
    CallAt(c, R32(0x9221DCu), 0x004774BC);  // 004774B6 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004774BC add esp, 0x14
    c.ecx = c.esp + 0x7Cu;  // 004774BF lea ecx, [esp+0x7C]
    W32(c.esp + 0x70u, c.esi);  // 004774C3 mov [esp+0x70], esi
    CallAt(c, 0x0011D640, 0x004774CC);  // 004774C7 call 0x0011D640
    Push(c, 0x7F97F4u);  // 004774CC push 0x7F97F4
    c.ecx = c.esp + 0x80u;  // 004774D1 lea ecx, [esp+0x80]
    CallAt(c, 0x0011EB50, 0x004774DD);  // 004774D8 call 0x0011EB50
    c.edx = R32(c.esp + 0x1Cu);  // 004774DD mov edx, [esp+0x1C]
    Push(c, 0x0u);  // 004774E1 push 0x00
    Push(c, 0x0u);  // 004774E3 push 0x00
    Push(c, 0x0u);  // 004774E5 push 0x00
    c.ecx = c.esp + 0x88u;  // 004774E7 lea ecx, [esp+0x88]
    Push(c, c.ecx);  // 004774EE push ecx
    Push(c, c.edx);  // 004774EF push edx
    W32(c.esp + 0x84u, 0xCu);  // 004774F0 mov dword ptr [esp+0x84], 0x0C
    CallAt(c, R32(0x9221DCu), 0x00477501);  // 004774FB call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00477501 add esp, 0x14
    c.ecx = c.esp + 0x7Cu;  // 00477504 lea ecx, [esp+0x7C]
    W32(c.esp + 0x70u, c.esi);  // 00477508 mov [esp+0x70], esi
    CallAt(c, 0x0011D640, 0x00477511);  // 0047750C call 0x0011D640
    c.eax = R32(0x921D04u);  // 00477511 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 00477518 jz 0x0047751F
        c.eax = c.eax + 0x4u;  // 0047751A add eax, 0x04
        goto loc_00477521;  // 0047751D jmp 0x00477521
    }
    c.eax = 0u;  // 0047751F xor eax, eax
loc_00477521:
    c.esi = R32(c.eax);  // 00477521 mov esi, [eax]
    Push(c, 0xCu);  // 00477523 push 0x0C
    CallAt(c, R32(0x922928u), 0x0047752B);  // 00477525 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0047752B add esp, 0x04
    if (c.eax != 0) {  // 00477530 jz 0x00477544
        W32(c.eax, 0x7F5BA0u);  // 00477532 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x471B40u);  // 00477538 mov dword ptr [eax+0x04], 0x471B40
        W32(c.eax + 0x8u, c.esi);  // 0047753F mov [eax+0x08], esi
        goto loc_00477546;  // 00477542 jmp 0x00477546
    }
    c.eax = 0u;  // 00477544 xor eax, eax
loc_00477546:
    Push(c, 0x0u);  // 00477546 push 0x00
    Push(c, c.eax);  // 00477548 push eax
    Push(c, c.esi);  // 00477549 push esi
    Push(c, 0x0u);  // 0047754A push 0x00
    Push(c, 0x0u);  // 0047754C push 0x00
    Push(c, 0x0u);  // 0047754E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00477556);  // 00477550 call [0x0092216C]
    Push(c, 0x41200000u);  // 00477556 push 0x41200000
    Push(c, c.ebp);  // 0047755B push ebp
    CallAt(c, R32(0x922894u), 0x00477562);  // 0047755C call [0x00922894]
    c.esp = c.esp + 0x1Cu;  // 00477562 add esp, 0x1C
    c.eax = c.esp;  // 00477565 mov eax, esp
    W32(c.esp + 0x80u, c.esp);  // 00477567 mov [esp+0x80], esp
    W32(c.eax, c.ebp);  // 0047756E mov [eax], ebp
    CallAt(c, 0x0046C3F0, 0x00477575);  // 00477570 call 0x0046C3F0
    c.eax = R32(0x921D04u);  // 00477575 mov eax, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 0047757A add esp, 0x04
    if (c.eax != 0) {  // 0047757F jz 0x00477586
        c.eax = c.eax + 0x4u;  // 00477581 add eax, 0x04
        goto loc_00477588;  // 00477584 jmp 0x00477588
    }
    c.eax = 0u;  // 00477586 xor eax, eax
loc_00477588:
    c.eax = R32(c.eax);  // 00477588 mov eax, [eax]
    Push(c, 0x80FD56D5u);  // 0047758A push 0x80FD56D5
    Push(c, c.eax);  // 0047758F push eax
    CallAt(c, R32(0x9221A4u), 0x00477596);  // 00477590 call [0x009221A4]
    c.ecx = R32(c.esp + 0x70u);  // 00477596 mov ecx, [esp+0x70]
    c.esp = c.esp + 0x8u;  // 0047759A add esp, 0x08
    c.edi = Pop(c);  // 0047759D pop edi
    c.esi = Pop(c);  // 0047759E pop esi
    c.ebp = Pop(c);  // 0047759F pop ebp
    W32(c.fs_base, c.ecx);  // 004775A0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004775A7 pop ebx
    c.esp = c.esp + 0x64u;  // 004775A8 add esp, 0x64
    return Ret(c);  // 004775AB ret
}

// BroLvl_oran_TableFlip_WaitTill_47D170 (0047D170): the texts soldier, lift, single_anim, Table_Scrape, throw, table_Impact; calls ScrHandle_GetString2C40, ScrIface_Jump9E8, ScriptKeyTable_GetString, ScriptString_Assign, ScriptString_Release, ScriptString_FromText, ScriptString_Copy, ScrHandle_GetString2B48, BroLvl_oran_RunWithOneEntryArray, BroLvl_oran_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270, Scr_StartThread_ent_str_f_f_ORAN, Scr_HashName, Scr_WaitTillArgs, Scr_WaitTill, Scr_WaitFrames, ScriptKeyTable_Find, KeyTable_Set; the script interface's 0x922188, 0x922C44, 0x9221C4, 0x92255C, 0x9227B4, 0x9221DC, 0x922214, 0x922570, 0x922574, 0x9221A4; an SEH frame
void BroLvl_oran_TableFlip_WaitTill_47D170(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0047D170 push 0xFFFFFFFF
    Push(c, 0x3408F4u);  // 0047D172 push 0x3408F4
    c.eax = R32(c.fs_base);  // 0047D177 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047D17D push eax
    W32(c.fs_base, c.esp);  // 0047D17E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0047D185 push ecx
    Push(c, c.ebx);  // 0047D186 push ebx
    Push(c, c.ebp);  // 0047D187 push ebp
    Push(c, c.esi);  // 0047D188 push esi
    c.esi = R32(c.esp + 0x20u);  // 0047D189 mov esi, [esp+0x20]
    Push(c, c.edi);  // 0047D18D push edi
    Push(c, 0x6730AE8u);  // 0047D18E push 0x6730AE8
    Push(c, c.esi);  // 0047D193 push esi
    CallAt(c, R32(0x922188u), 0x0047D19A);  // 0047D194 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0047D19A add esp, 0x08
    c.eax = c.esp + 0x10u;  // 0047D19D lea eax, [esp+0x10]
    Push(c, c.eax);  // 0047D1A1 push eax
    c.ecx = c.esp + 0x28u;  // 0047D1A2 lea ecx, [esp+0x28]
    CallAt(c, 0x0011A170, 0x0047D1AB);  // 0047D1A6 call 0x0011A170
    Push(c, c.eax);  // 0047D1AB push eax
    c.ebp = 0u;  // 0047D1AC xor ebp, ebp
    Push(c, c.esi);  // 0047D1AE push esi
    W32(c.esp + 0x24u, c.ebp);  // 0047D1AF mov [esp+0x24], ebp
    CallAt(c, 0x0011DB20, 0x0047D1B8);  // 0047D1B3 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0047D1B8 add esp, 0x04
    if (c.eax == c.ebp) {  // 0047D1BD jnz 0x0047D1C4
        c.eax = 0x922E94u;  // 0047D1BF mov eax, 0x922E94
    }
    Push(c, 0x555635D6u);  // 0047D1C4 push 0x555635D6
    c.ecx = c.eax;  // 0047D1C9 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0047D1D0);  // 0047D1CB call 0x00458DA0
    c.ecx = c.eax;  // 0047D1D0 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0047D1D7);  // 0047D1D2 call 0x0011D600
    c.edi = c.edi | 0xFFFFFFFFu;  // 0047D1D7 or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x10u;  // 0047D1DA lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.edi);  // 0047D1DE mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0047D1E7);  // 0047D1E2 call 0x0011D640
    Push(c, 0x7FA40Cu);  // 0047D1E7 push 0x7FA40C
    c.ecx = c.esp + 0x28u;  // 0047D1EC lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0047D1F5);  // 0047D1F0 call 0x0011EB50
    Push(c, c.ecx);  // 0047D1F5 push ecx
    c.edx = c.esp + 0x28u;  // 0047D1F6 lea edx, [esp+0x28]
    c.ecx = c.esp;  // 0047D1FA mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0047D1FC mov [esp+0x14], esp
    Push(c, c.edx);  // 0047D200 push edx
    W32(c.esp + 0x24u, 0x1u);  // 0047D201 mov dword ptr [esp+0x24], 0x01
    CallAt(c, 0x0011D5E0, 0x0047D20E);  // 0047D209 call 0x0011D5E0
    Push(c, c.esi);  // 0047D20E push esi
    CallAt(c, R32(0x922C44u), 0x0047D215);  // 0047D20F call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0047D215 add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 0047D218 lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, c.edi);  // 0047D21C mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0047D225);  // 0047D220 call 0x0011D640
    c.eax = c.esp + 0x24u;  // 0047D225 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0047D229 push eax
    c.ecx = c.esp + 0x30u;  // 0047D22A lea ecx, [esp+0x30]
    CallAt(c, 0x00119E50, 0x0047D233);  // 0047D22E call 0x00119E50
    ua = R32(c.eax); ub = c.ebp;
    c.ecx = c.esp + 0x24u;  // 0047D235 lea ecx, [esp+0x24]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0047D239 setnz bl
    CallAt(c, 0x0011D640, 0x0047D241);  // 0047D23C call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0047D243 jz 0x0047D27F
        c.ecx = c.esp + 0x24u;  // 0047D245 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 0047D249 push ecx
        c.ecx = c.esp + 0x30u;  // 0047D24A lea ecx, [esp+0x30]
        CallAt(c, 0x00119E50, 0x0047D253);  // 0047D24E call 0x00119E50
        Push(c, 0x0u);  // 0047D253 push 0x00
        Push(c, 0x0u);  // 0047D255 push 0x00
        Push(c, 0x0u);  // 0047D257 push 0x00
        Push(c, 0xD786B4Cu);  // 0047D259 push 0xD786B4C
        Push(c, c.eax);  // 0047D25E push eax
        W32(c.esp + 0x30u, 0x2u);  // 0047D25F mov dword ptr [esp+0x30], 0x02
        CallAt(c, R32(0x9221C4u), 0x0047D26D);  // 0047D267 call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 0047D26D add esp, 0x14
        c.ecx = c.esp + 0x24u;  // 0047D270 lea ecx, [esp+0x24]
        c.ebp = c.eax;  // 0047D274 mov ebp, eax
        W32(c.esp + 0x1Cu, c.edi);  // 0047D276 mov [esp+0x1C], edi
        CallAt(c, 0x0011D640, 0x0047D27F);  // 0047D27A call 0x0011D640
    }
    Push(c, c.ecx);  // 0047D27F push ecx
    c.eax = c.esp;  // 0047D280 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0047D282 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 0047D286 mov [eax], esi
    CallAt(c, 0x00473870, 0x0047D28D);  // 0047D288 call 0x00473870
    c.edx = R32(c.esp + 0x2Cu);  // 0047D28D mov edx, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 0047D291 add esp, 0x04
    Push(c, c.edx);  // 0047D294 push edx
    Push(c, c.ecx);  // 0047D295 push ecx
    c.ecx = c.esp;  // 0047D296 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0047D298 mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 0047D29C push 0x922E90
    CallAt(c, 0x0011D5E0, 0x0047D2A6);  // 0047D2A1 call 0x0011D5E0
    c.eax = 0xB97DAAB1u;  // 0047D2A6 mov eax, 0xB97DAAB1
    Push(c, c.eax);  // 0047D2AB push eax
    Push(c, c.ecx);  // 0047D2AC push ecx
    c.eax = c.esp;  // 0047D2AD mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0047D2AF mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 0047D2B3 mov [eax], esi
    CallAt(c, 0x004735D0, 0x0047D2BA);  // 0047D2B5 call 0x004735D0
    c.esp = c.esp + 0xCu;  // 0047D2BA add esp, 0x0C
    c.eax = c.esp;  // 0047D2BD mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0047D2BF mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 0047D2C3 mov [eax], esi
    CallAt(c, 0x00473900, 0x0047D2CA);  // 0047D2C5 call 0x00473900
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x3Cu)));  // 0047D2CA mov al, byte ptr [esp+0x3C]
    c.esp = c.esp + 0x4u;  // 0047D2CE add esp, 0x04
    if ((c.eax & 0xFF) == 0) {  // 0047D2D3 jnz 0x0047D2E1
        Push(c, 0x0u);  // 0047D2D5 push 0x00
        Push(c, c.esi);  // 0047D2D7 push esi
        CallAt(c, R32(0x92255Cu), 0x0047D2DE);  // 0047D2D8 call [0x0092255C]
        c.esp = c.esp + 0x8u;  // 0047D2DE add esp, 0x08
    }
    c.eax = c.esp + 0x28u;  // 0047D2E1 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0047D2E5 push eax
    Push(c, 0x922E90u);  // 0047D2E6 push 0x922E90
    c.ecx = c.esp + 0x2Cu;  // 0047D2EB lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0047D2EF push ecx
    Push(c, c.ecx);  // 0047D2F0 push ecx
    c.eax = c.esp;  // 0047D2F1 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0047D2F3 mov [esp+0x20], esp
    Push(c, 0x473500u);  // 0047D2F7 push 0x473500
    Push(c, 0x0u);  // 0047D2FC push 0x00
    Push(c, 0x0u);  // 0047D2FE push 0x00
    Push(c, 0x0u);  // 0047D300 push 0x00
    Push(c, 0x0u);  // 0047D302 push 0x00
    W32(c.esp + 0x48u, 0xB97DAAB1u);  // 0047D304 mov dword ptr [esp+0x48], 0xB97DAAB1
    W32(c.eax, c.esi);  // 0047D30C mov [eax], esi
    CallAt(c, 0x004B05C0, 0x0047D313);  // 0047D30E call 0x004B05C0
    c.esp = c.esp + 0x20u;  // 0047D313 add esp, 0x20
    c.eax = c.esp;  // 0047D316 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0047D318 mov [esp+0x28], esp
    Push(c, c.ecx);  // 0047D31C push ecx
    W32(c.eax, 0x0u);  // 0047D31D mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 0047D323 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0047D325 mov [esp+0x2C], esp
    c.edx = c.esp + 0x30u;  // 0047D329 lea edx, [esp+0x30]
    Push(c, 0x7FA404u);  // 0047D32D push 0x7FA404
    Push(c, c.edx);  // 0047D332 push edx
    W32(c.eax, 0x0u);  // 0047D333 mov dword ptr [eax], 0x00
    CallAt(c, 0x0011D890, 0x0047D33E);  // 0047D339 call 0x0011D890
    c.eax = R32(c.eax);  // 0047D33E mov eax, [eax]
    c.esp = c.esp + 0x8u;  // 0047D340 add esp, 0x08
    Push(c, c.eax);  // 0047D343 push eax
    c.ecx = c.esp + 0x1Cu;  // 0047D344 lea ecx, [esp+0x1C]
    Push(c, 0x83CE88u);  // 0047D348 push 0x83CE88
    Push(c, c.ecx);  // 0047D34D push ecx
    CallAt(c, 0x0011D890, 0x0047D353);  // 0047D34E call 0x0011D890
    c.edx = R32(c.eax);  // 0047D353 mov edx, [eax]
    c.esp = c.esp + 0x8u;  // 0047D355 add esp, 0x08
    Push(c, c.edx);  // 0047D358 push edx
    Push(c, c.ecx);  // 0047D359 push ecx
    c.eax = c.esp;  // 0047D35A mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0047D35C mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 0047D360 mov [eax], esi
    CallAt(c, 0x0011E650, 0x0047D367);  // 0047D362 call 0x0011E650
    c.edi = R32(c.esp + 0x40u);  // 0047D367 mov edi, [esp+0x40]
    Push(c, 0x0u);  // 0047D36B push 0x00
    Push(c, 0x3DCCCCCDu);  // 0047D36D push 0x3DCCCCCD
    Push(c, 0x3DCCCCCDu);  // 0047D372 push 0x3DCCCCCD
    Push(c, 0xC0800000u);  // 0047D377 push 0xC0800000
    Push(c, c.edi);  // 0047D37C push edi
    CallAt(c, R32(0x9227B4u), 0x0047D383);  // 0047D37D call [0x009227B4]
    c.esp = c.esp + 0x28u;  // 0047D383 add esp, 0x28
    Push(c, 0x7FA3F4u);  // 0047D386 push 0x7FA3F4
    c.ecx = c.esp + 0x30u;  // 0047D38B lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0047D394);  // 0047D38F call 0x0011EB50
    Push(c, 0x0u);  // 0047D394 push 0x00
    Push(c, 0x0u);  // 0047D396 push 0x00
    Push(c, 0x0u);  // 0047D398 push 0x00
    c.eax = c.esp + 0x38u;  // 0047D39A lea eax, [esp+0x38]
    Push(c, c.eax);  // 0047D39E push eax
    Push(c, c.edi);  // 0047D39F push edi
    W32(c.esp + 0x30u, 0x3u);  // 0047D3A0 mov dword ptr [esp+0x30], 0x03
    CallAt(c, R32(0x9221DCu), 0x0047D3AE);  // 0047D3A8 call [0x009221DC]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 0047D3AE or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0047D3B1 add esp, 0x14
    c.ecx = c.esp + 0x2Cu;  // 0047D3B4 lea ecx, [esp+0x2C]
    W32(c.esp + 0x1Cu, c.ebx);  // 0047D3B8 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x0047D3C1);  // 0047D3BC call 0x0011D640
    Push(c, c.ecx);  // 0047D3C1 push ecx
    c.eax = c.esp;  // 0047D3C2 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0047D3C4 mov [esp+0x30], esp
    Push(c, c.ecx);  // 0047D3C8 push ecx
    W32(c.eax, 0x0u);  // 0047D3C9 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 0047D3CF mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0047D3D1 mov [esp+0x34], esp
    c.ecx = c.esp + 0x2Cu;  // 0047D3D5 lea ecx, [esp+0x2C]
    Push(c, 0x7FA3ECu);  // 0047D3D9 push 0x7FA3EC
    Push(c, c.ecx);  // 0047D3DE push ecx
    W32(c.eax, 0x0u);  // 0047D3DF mov dword ptr [eax], 0x00
    CallAt(c, 0x0011D890, 0x0047D3EA);  // 0047D3E5 call 0x0011D890
    c.esp = c.esp + 0x8u;  // 0047D3EA add esp, 0x08
    c.edx = R32(c.eax);  // 0047D3ED mov edx, [eax]
    Push(c, c.edx);  // 0047D3EF push edx
    c.eax = c.esp + 0x34u;  // 0047D3F0 lea eax, [esp+0x34]
    Push(c, 0x83CE88u);  // 0047D3F4 push 0x83CE88
    Push(c, c.eax);  // 0047D3F9 push eax
    CallAt(c, 0x0011D890, 0x0047D3FF);  // 0047D3FA call 0x0011D890
    c.ecx = R32(c.eax);  // 0047D3FF mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 0047D401 add esp, 0x08
    Push(c, c.ecx);  // 0047D404 push ecx
    Push(c, c.ecx);  // 0047D405 push ecx
    c.eax = c.esp;  // 0047D406 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0047D408 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 0047D40C mov [eax], esi
    CallAt(c, 0x0011E650, 0x0047D413);  // 0047D40E call 0x0011E650
    Push(c, c.edi);  // 0047D413 push edi
    CallAt(c, R32(0x922214u), 0x0047D41A);  // 0047D414 call [0x00922214]
    c.esp = c.esp + 0x18u;  // 0047D41A add esp, 0x18
    if (c.eax != 0) {  // 0047D41F jz 0x0047D43C
        Push(c, 0x0u);  // 0047D421 push 0x00
        Push(c, 0x3E99999Au);  // 0047D423 push 0x3E99999A
        Push(c, 0x3F333333u);  // 0047D428 push 0x3F333333
        Push(c, 0xC2AC0000u);  // 0047D42D push 0xC2AC0000
        Push(c, c.edi);  // 0047D432 push edi
        CallAt(c, R32(0x9227B4u), 0x0047D439);  // 0047D433 call [0x009227B4]
        c.esp = c.esp + 0x14u;  // 0047D439 add esp, 0x14
    }
    Push(c, c.ebp);  // 0047D43C push ebp
    CallAt(c, R32(0x922214u), 0x0047D443);  // 0047D43D call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0047D443 add esp, 0x04
    if (c.eax == 0) goto loc_0047D4E6;  // 0047D448 jz 0x0047D4E6
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x30u)));  // 0047D44E mov al, byte ptr [esp+0x30]
    ua = (c.eax & 0xFF);
    Push(c, 0x0u);  // 0047D454 push 0x00
    Push(c, 0x3E99999Au);  // 0047D456 push 0x3E99999A
    Push(c, 0x3F400000u);  // 0047D45B push 0x3F400000
    if (ua != 0) {  // 0047D460 jz 0x0047D469
        Push(c, 0x42B40000u);  // 0047D462 push 0x42B40000
        goto loc_0047D46E;  // 0047D467 jmp 0x0047D46E
    }
    Push(c, 0xC2B40000u);  // 0047D469 push 0xC2B40000
loc_0047D46E:
    Push(c, c.ebp);  // 0047D46E push ebp
    CallAt(c, R32(0x9227B4u), 0x0047D475);  // 0047D46F call [0x009227B4]
    c.esp = c.esp + 0x14u;  // 0047D475 add esp, 0x14
    c.eax = 0xAE6D9D1Du;  // 0047D478 mov eax, 0xAE6D9D1D
    Push(c, c.eax);  // 0047D47D push eax
    Push(c, c.ecx);  // 0047D47E push ecx
    c.eax = c.esp;  // 0047D47F mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0047D481 mov [esp+0x34], esp
    W32(c.eax, c.ebp);  // 0047D485 mov [eax], ebp
    CallAt(c, 0x0011E570, 0x0047D48C);  // 0047D487 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0047D48C add esp, 0x08
    Push(c, 0x7F92D8u);  // 0047D48F push 0x7F92D8
    c.ecx = c.esp + 0x30u;  // 0047D494 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0047D49D);  // 0047D498 call 0x0011EB50
    Push(c, 0x0u);  // 0047D49D push 0x00
    Push(c, 0x0u);  // 0047D49F push 0x00
    Push(c, 0x0u);  // 0047D4A1 push 0x00
    c.edx = c.esp + 0x38u;  // 0047D4A3 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0047D4A7 push edx
    Push(c, c.edi);  // 0047D4A8 push edi
    W32(c.esp + 0x30u, 0x4u);  // 0047D4A9 mov dword ptr [esp+0x30], 0x04
    CallAt(c, R32(0x9221DCu), 0x0047D4B7);  // 0047D4B1 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0047D4B7 add esp, 0x14
    c.ecx = c.esp + 0x2Cu;  // 0047D4BA lea ecx, [esp+0x2C]
    W32(c.esp + 0x1Cu, c.ebx);  // 0047D4BE mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x0047D4C7);  // 0047D4C2 call 0x0011D640
    Push(c, 0x0u);  // 0047D4C7 push 0x00
    CallAt(c, 0x0011E540, 0x0047D4CE);  // 0047D4C9 call 0x0011E540
    Push(c, c.ebp);  // 0047D4CE push ebp
    CallAt(c, R32(0x922570u), 0x0047D4D5);  // 0047D4CF call [0x00922570]
    Push(c, 0x0u);  // 0047D4D5 push 0x00
    CallAt(c, 0x0011E540, 0x0047D4DC);  // 0047D4D7 call 0x0011E540
    Push(c, c.ebp);  // 0047D4DC push ebp
    CallAt(c, R32(0x922574u), 0x0047D4E3);  // 0047D4DD call [0x00922574]
    c.esp = c.esp + 0x10u;  // 0047D4E3 add esp, 0x10
loc_0047D4E6:
    Push(c, c.esi);  // 0047D4E6 push esi
    CallAt(c, 0x0011DB20, 0x0047D4EC);  // 0047D4E7 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0047D4EC add esp, 0x04
    if (c.eax == 0) {  // 0047D4F1 jnz 0x0047D4F8
        c.eax = 0x922E94u;  // 0047D4F3 mov eax, 0x922E94
    }
    Push(c, 0x555635D6u);  // 0047D4F8 push 0x555635D6
    c.ecx = c.eax;  // 0047D4FD mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0047D504);  // 0047D4FF call 0x00458DA0
    Push(c, c.ecx);  // 0047D504 push ecx
    c.ecx = c.esp;  // 0047D505 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0047D507 mov [esp+0x30], esp
    Push(c, c.eax);  // 0047D50B push eax
    CallAt(c, 0x0011D5E0, 0x0047D511);  // 0047D50C call 0x0011D5E0
    Push(c, c.esi);  // 0047D511 push esi
    CallAt(c, R32(0x922C44u), 0x0047D518);  // 0047D512 call [0x00922C44]
    Push(c, c.edi);  // 0047D518 push edi
    CallAt(c, 0x0011DB20, 0x0047D51E);  // 0047D519 call 0x0011DB20
    c.edi = c.eax;  // 0047D51E mov edi, eax
    c.esp = c.esp + 0xCu;  // 0047D520 add esp, 0x0C
    if (c.edi == 0) {  // 0047D525 jnz 0x0047D52C
        c.edi = 0x922E94u;  // 0047D527 mov edi, 0x922E94
    }
    Push(c, 0xB9F3D493u);  // 0047D52C push 0xB9F3D493
    c.ecx = c.edi;  // 0047D531 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0047D538);  // 0047D533 call 0x0011DB70
    if (c.eax == 0) {  // 0047D53A jnz 0x0047D556
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0047D53C mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x2Cu, uint8_t((c.eax & 0xFF)));  // 0047D541 mov byte ptr [esp+0x2C], al
        c.ecx = R32(c.esp + 0x2Cu);  // 0047D545 mov ecx, [esp+0x2C]
        Push(c, c.ecx);  // 0047D549 push ecx
        Push(c, 0xB9F3D493u);  // 0047D54A push 0xB9F3D493
        c.ecx = c.edi;  // 0047D54F mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0047D556);  // 0047D551 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x1u));  // 0047D556 mov byte ptr [eax], 0x01
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x38u)));  // 0047D559 mov al, byte ptr [esp+0x38]
    if ((c.eax & 0xFF) == 0) {  // 0047D55F jnz 0x0047D56D
        Push(c, 0x1u);  // 0047D561 push 0x01
        Push(c, c.esi);  // 0047D563 push esi
        CallAt(c, R32(0x92255Cu), 0x0047D56A);  // 0047D564 call [0x0092255C]
        c.esp = c.esp + 0x8u;  // 0047D56A add esp, 0x08
    }
    c.eax = R32(0x922EB4u);  // 0047D56D mov eax, [0x00922EB4]
    c.ecx = R32(c.esp + 0x34u);  // 0047D572 mov ecx, [esp+0x34]
    ua = c.ecx; ub = c.eax;
    c.eax = R32(0x921D04u);  // 0047D578 mov eax, [0x00921D04]
    if (ua != ub) {  // 0047D57D jz 0x0047D595
        if (c.eax != 0) {  // 0047D581 jz 0x0047D58D
            c.edx = R32(c.eax + 0x4u);  // 0047D583 mov edx, [eax+0x04]
            c.eax = c.eax + 0x4u;  // 0047D586 add eax, 0x04
            Push(c, c.ecx);  // 0047D589 push ecx
            Push(c, c.edx);  // 0047D58A push edx
            goto loc_0047D5A8;  // 0047D58B jmp 0x0047D5A8
        }
        c.eax = 0u;  // 0047D58D xor eax, eax
        c.edx = R32(c.eax);  // 0047D58F mov edx, [eax]
        Push(c, c.ecx);  // 0047D591 push ecx
        Push(c, c.edx);  // 0047D592 push edx
        goto loc_0047D5A8;  // 0047D593 jmp 0x0047D5A8
    }
    if (c.eax != 0) {  // 0047D597 jz 0x0047D59E
        c.eax = c.eax + 0x4u;  // 0047D599 add eax, 0x04
        goto loc_0047D5A0;  // 0047D59C jmp 0x0047D5A0
    }
    c.eax = 0u;  // 0047D59E xor eax, eax
loc_0047D5A0:
    c.eax = R32(c.eax);  // 0047D5A0 mov eax, [eax]
    Push(c, 0x2B280FFBu);  // 0047D5A2 push 0x2B280FFB
    Push(c, c.eax);  // 0047D5A7 push eax
loc_0047D5A8:
    CallAt(c, R32(0x9221A4u), 0x0047D5AE);  // 0047D5A8 call [0x009221A4]
    c.ecx = R32(c.esp + 0x1Cu);  // 0047D5AE mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 0047D5B2 add esp, 0x08
    c.edi = Pop(c);  // 0047D5B5 pop edi
    c.esi = Pop(c);  // 0047D5B6 pop esi
    c.ebp = Pop(c);  // 0047D5B7 pop ebp
    W32(c.fs_base, c.ecx);  // 0047D5B8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0047D5BF pop ebx
    c.esp = c.esp + 0x10u;  // 0047D5C0 add esp, 0x10
    return Ret(c);  // 0047D5C3 ret
}

// BroLvl_oran_WaitLoop_487D90 (00487D90): the texts axis, finished spawning; calls BroLvl_oran_ReservePairs, Scr_GetArgStrings, DynArray_Resize, PtrPairArray_PushBack_ORAN, Scr_Wait, ScriptString_FromText, ScriptString_Release, ScrIface_Jump9E8, ScriptKeyTable_Find, ScrWait_NotifyName; the script interface's 0x922188, 0x922928, 0x92216C, 0x922238, 0x9223D0, 0x922214, 0x922210, 0x922234, 0x92222C, 0x922520, 0x922518, 0x9221A4; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_oran_WaitLoop_487D90(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00487D90 push 0xFFFFFFFF
    Push(c, 0x34121Eu);  // 00487D92 push 0x34121E
    c.eax = R32(c.fs_base);  // 00487D97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00487D9D push eax
    W32(c.fs_base, c.esp);  // 00487D9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 00487DA5 sub esp, 0x28
    Push(c, c.ebx);  // 00487DA8 push ebx
    Push(c, c.ebp);  // 00487DA9 push ebp
    Push(c, c.esi);  // 00487DAA push esi
    Push(c, c.edi);  // 00487DAB push edi
    c.eax = R32(0x921D04u);  // 00487DAC mov eax, [0x00921D04]
    c.edi = 0u;  // 00487DB1 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x40u, c.edi);  // 00487DB5 mov [esp+0x40], edi
    if (ua != ub) {  // 00487DB9 jz 0x00487DC0
        c.eax = c.eax + 0x4u;  // 00487DBB add eax, 0x04
        goto loc_00487DC2;  // 00487DBE jmp 0x00487DC2
    }
    c.eax = 0u;  // 00487DC0 xor eax, eax
loc_00487DC2:
    c.eax = R32(c.eax);  // 00487DC2 mov eax, [eax]
    Push(c, 0x1700B3A9u);  // 00487DC4 push 0x1700B3A9
    Push(c, c.eax);  // 00487DC9 push eax
    CallAt(c, R32(0x922188u), 0x00487DD0);  // 00487DCA call [0x00922188]
    c.eax = R32(0x921D04u);  // 00487DD0 mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 00487DD5 add esp, 0x08
    if (c.eax != c.edi) {  // 00487DDA jz 0x00487DE1
        c.eax = c.eax + 0x4u;  // 00487DDC add eax, 0x04
        goto loc_00487DE3;  // 00487DDF jmp 0x00487DE3
    }
    c.eax = 0u;  // 00487DE1 xor eax, eax
loc_00487DE3:
    c.esi = R32(c.eax);  // 00487DE3 mov esi, [eax]
    Push(c, 0xCu);  // 00487DE5 push 0x0C
    CallAt(c, R32(0x922928u), 0x00487DED);  // 00487DE7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00487DED add esp, 0x04
    if (c.eax != c.edi) {  // 00487DF2 jz 0x00487E06
        W32(c.eax, 0x7F5BA0u);  // 00487DF4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x483490u);  // 00487DFA mov dword ptr [eax+0x04], 0x483490
        W32(c.eax + 0x8u, c.esi);  // 00487E01 mov [eax+0x08], esi
        goto loc_00487E08;  // 00487E04 jmp 0x00487E08
    }
    c.eax = 0u;  // 00487E06 xor eax, eax
loc_00487E08:
    Push(c, c.edi);  // 00487E08 push edi
    Push(c, c.eax);  // 00487E09 push eax
    Push(c, c.esi);  // 00487E0A push esi
    Push(c, c.edi);  // 00487E0B push edi
    Push(c, c.edi);  // 00487E0C push edi
    Push(c, c.edi);  // 00487E0D push edi
    CallAt(c, R32(0x92216Cu), 0x00487E14);  // 00487E0E call [0x0092216C]
    c.ecx = R32(0x921D04u);  // 00487E14 mov ecx, [0x00921D04]
    c.esp = c.esp + 0x18u;  // 00487E1A add esp, 0x18
    Push(c, c.edi);  // 00487E1D push edi
    c.ecx = c.ecx + 0x908u;  // 00487E1E add ecx, 0x908
    Push(c, c.edi);  // 00487E24 push edi
    CallAt(c, 0x004B13E0, 0x00487E2A);  // 00487E25 call 0x004B13E0
    W32(c.esp + 0x2Cu, c.edi);  // 00487E2A mov [esp+0x2C], edi
    W32(c.esp + 0x30u, c.edi);  // 00487E2E mov [esp+0x30], edi
    W32(c.esp + 0x34u, c.edi);  // 00487E32 mov [esp+0x34], edi
    W32(c.esp + 0x20u, c.edi);  // 00487E36 mov [esp+0x20], edi
    W32(c.esp + 0x24u, c.edi);  // 00487E3A mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 00487E3E mov [esp+0x28], edi
    c.ecx = R32(c.esp + 0x50u);  // 00487E42 mov ecx, [esp+0x50]
    Push(c, c.edi);  // 00487E46 push edi
    c.eax = c.esp + 0x30u;  // 00487E47 lea eax, [esp+0x30]
    Push(c, c.eax);  // 00487E4B push eax
    Push(c, c.ecx);  // 00487E4C push ecx
    c.edx = c.esp + 0x58u;  // 00487E4D lea edx, [esp+0x58]
    Push(c, c.edx);  // 00487E51 push edx
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 00487E52 mov byte ptr [esp+0x50], 0x02
    CallAt(c, 0x0011F5D0, 0x00487E5C);  // 00487E57 call 0x0011F5D0
    c.eax = R32(c.esp + 0x44u);  // 00487E5C mov eax, [esp+0x44]
    c.ecx = 0u;  // 00487E60 xor ecx, ecx
    c.esp = c.esp + 0x10u;  // 00487E62 add esp, 0x10
    c.esi = 0u;  // 00487E65 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 00487E69 setnle cl
    if (c.ecx == c.edi) goto loc_00487EC5;  // 00487E6E jz 0x00487EC5
    W32(c.esp + 0x1Cu, c.edi);  // 00487E70 mov [esp+0x1C], edi
loc_00487E74:
    if (c.esi < c.eax) {  // 00487E76 jnb 0x00487E81
        c.eax = R32(c.esp + 0x2Cu);  // 00487E78 mov eax, [esp+0x2C]
        c.eax = c.eax + c.esi * 4;  // 00487E7C lea eax, [eax+esi*4]
        goto loc_00487E99;  // 00487E7F jmp 0x00487E99
    }
    c.eax = c.esi + 0x1u;  // 00487E81 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00487E84 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00487E87 push ecx
    Push(c, c.eax);  // 00487E88 push eax
    c.ecx = c.esp + 0x34u;  // 00487E89 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00487E92);  // 00487E8D call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 00487E92 mov edx, [esp+0x2C]
    c.eax = c.edx + c.esi * 4;  // 00487E96 lea eax, [edx+esi*4]
loc_00487E99:
    c.eax = R32(c.eax);  // 00487E99 mov eax, [eax]
    c.ecx = c.esp + 0x18u;  // 00487E9B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00487E9F push ecx
    c.ecx = R32(0x921D04u);  // 00487EA0 mov ecx, [0x00921D04]
    c.ecx = c.ecx + 0x908u;  // 00487EA6 add ecx, 0x908
    W32(c.esp + 0x1Cu, c.eax);  // 00487EAC mov [esp+0x1C], eax
    CallAt(c, 0x004B1470, 0x00487EB5);  // 00487EB0 call 0x004B1470
    c.eax = R32(c.esp + 0x34u);  // 00487EB5 mov eax, [esp+0x34]
    c.esi = c.esi + 1u;  // 00487EB9 inc esi
    c.ecx = 0u;  // 00487EBA xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 00487EBE setl cl
    if (c.ecx != c.edi) goto loc_00487E74;  // 00487EC3 jnz 0x00487E74
loc_00487EC5:
    c.eax = R32(0x921D04u);  // 00487EC5 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x900u);  // 00487ECA mov ecx, [eax+0x900]
    c.eax = R32(c.eax + 0x8B0u);  // 00487ED0 mov eax, [eax+0x8B0]
    c.esp = c.esp - 0x8u;  // 00487ED6 sub esp, 0x08
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 00487ED9 cvtsi2ss xmm0, ecx
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00487EDD movss [esp+0x04], xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00487EE3 cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 00487EE7 movss [esp], xmm0
    CallAt(c, R32(0x922238u), 0x00487EF2);  // 00487EEC call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 00487EF2 fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 00487EF6 add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x00487EFE);  // 00487EF9 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00487EFE add esp, 0x04
    Push(c, 0x83208Cu);  // 00487F01 push 0x83208C
    c.ecx = c.esp + 0x14u;  // 00487F06 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00487F0F);  // 00487F0A call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 00487F0F lea edx, [esp+0x10]
    Push(c, c.edx);  // 00487F13 push edx
    c.eax = c.esp + 0x24u;  // 00487F14 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00487F18 push eax
    W8(c.esp + 0x48u, uint8_t(0x3u));  // 00487F19 mov byte ptr [esp+0x48], 0x03
    CallAt(c, R32(0x9223D0u), 0x00487F24);  // 00487F1E call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 00487F24 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00487F27 lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 00487F2B mov byte ptr [esp+0x40], 0x02
    CallAt(c, 0x0011D640, 0x00487F35);  // 00487F30 call 0x0011D640
    c.eax = R32(c.esp + 0x28u);  // 00487F35 mov eax, [esp+0x28]
    c.ecx = 0u;  // 00487F39 xor ecx, ecx
    c.ebp = 0u;  // 00487F3B xor ebp, ebp
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 00487F3F setnle cl
    if (c.ecx == c.edi) goto loc_00487FD1;  // 00487F44 jz 0x00487FD1
    c.esi = 0x1u;  // 00487F4A mov esi, 0x01
loc_00487F50:
    c.ebx = c.esi - 0x1u;  // 00487F50 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 00487F55 jnb 0x00487F60
        c.ecx = R32(c.esp + 0x20u);  // 00487F57 mov ecx, [esp+0x20]
        c.eax = c.edi + c.ecx * 1;  // 00487F5B lea eax, [edi+ecx*1]
        goto loc_00487F74;  // 00487F5E jmp 0x00487F74
    }
    c.edx = c.esi + 0x3u;  // 00487F60 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00487F63 push edx
    Push(c, c.esi);  // 00487F64 push esi
    c.ecx = c.esp + 0x28u;  // 00487F65 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00487F6E);  // 00487F69 call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 00487F6E mov eax, [esp+0x20]
    c.eax = c.eax + c.edi;  // 00487F72 add eax, edi
loc_00487F74:
    c.ecx = R32(c.eax);  // 00487F74 mov ecx, [eax]
    Push(c, c.ecx);  // 00487F76 push ecx
    CallAt(c, R32(0x922214u), 0x00487F7D);  // 00487F77 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00487F7D add esp, 0x04
    if (c.eax == 0) goto loc_00487FB9;  // 00487F82 jz 0x00487FB9
    if (c.ebx < R32(c.esp + 0x28u)) {  // 00487F88 jnb 0x00487F93
        c.edx = R32(c.esp + 0x20u);  // 00487F8A mov edx, [esp+0x20]
        c.eax = c.edi + c.edx * 1;  // 00487F8E lea eax, [edi+edx*1]
        goto loc_00487FA8;  // 00487F91 jmp 0x00487FA8
    }
    c.eax = c.esi + 0x3u;  // 00487F93 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00487F96 push eax
    Push(c, c.esi);  // 00487F97 push esi
    c.ecx = c.esp + 0x28u;  // 00487F98 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00487FA1);  // 00487F9C call 0x00015A90
    c.ecx = R32(c.esp + 0x20u);  // 00487FA1 mov ecx, [esp+0x20]
    c.eax = c.edi + c.ecx * 1;  // 00487FA5 lea eax, [edi+ecx*1]
loc_00487FA8:
    c.eax = R32(c.eax);  // 00487FA8 mov eax, [eax]
    Push(c, c.eax);  // 00487FAA push eax
    CallAt(c, R32(0x922210u), 0x00487FB1);  // 00487FAB call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00487FB1 add esp, 0x04
    if (c.eax == 0) goto loc_00487FB9;  // 00487FB6 jz 0x00487FB9
    c.ebp = c.ebp + 1u;  // 00487FB8 inc ebp
loc_00487FB9:
    c.eax = R32(c.esp + 0x28u);  // 00487FB9 mov eax, [esp+0x28]
    c.esi = c.esi + 1u;  // 00487FBD inc esi
    c.ecx = 0u;  // 00487FBE xor ecx, ecx
    c.edi = c.edi + 0x4u;  // 00487FC0 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00487FC3 lea edx, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 00487FC8 setl cl
    if (c.ecx != 0) goto loc_00487F50;  // 00487FCD jnz 0x00487F50
    c.edi = 0u;  // 00487FCF xor edi, edi
loc_00487FD1:
    c.ecx = R32(0x921D04u);  // 00487FD1 mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x950u);  // 00487FD7 mov eax, [ecx+0x950]
    c.edx = 0u;  // 00487FDD xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(0xCu)) ? 1u : 0u);  // 00487FE2 setnle dl
    c.eax = c.edx;  // 00487FE5 mov eax, edx
    if (c.eax != c.edi) {  // 00487FE9 jz 0x00487FFB
        W32(c.ecx + 0x950u, 0xCu);  // 00487FEB mov dword ptr [ecx+0x950], 0x0C
        c.ecx = R32(0x921D04u);  // 00487FF5 mov ecx, [0x00921D04]
    }
    c.eax = R32(c.ecx + 0x950u);  // 00487FFB mov eax, [ecx+0x950]
    c.eax = c.eax - c.ebp;  // 00488001 sub eax, ebp
    c.esi = c.eax;  // 00488003 mov esi, eax
    c.eax = R32(c.ecx + 0x890u);  // 00488005 mov eax, [ecx+0x890]
    c.ecx = R32(c.ecx + 0x858u);  // 0048800B mov ecx, [ecx+0x858]
    Push(c, c.eax);  // 00488011 push eax
    Push(c, c.ecx);  // 00488012 push ecx
    CallAt(c, R32(0x922234u), 0x00488019);  // 00488013 call [0x00922234]
    c.ecx = 0u;  // 00488019 xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 0048801B add esp, 0x08
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.esi)) ? 1u : 0u);  // 00488020 setnle cl
    if (c.ecx != c.edi) c.eax = c.esi;  // 00488025 cmovnz eax, esi (flags of 00488023 cmp ecx, edi)
    c.ecx = 0u;  // 00488028 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 0048802C setnle cl
    if (c.ecx == c.edi) goto loc_0048828D;  // 00488031 jz 0x0048828D
    W32(c.esp + 0x18u, c.eax);  // 00488037 mov [esp+0x18], eax
    goto loc_00488040;  // 0048803B jmp 0x00488040
loc_0048803D:
    c.edi = 0u;  // 0048803D xor edi, edi
loc_00488040:
    W32(c.esp + 0x14u, c.edi);  // 00488040 mov [esp+0x14], edi
loc_00488044:
    c.eax = R32(0x921D04u);  // 00488044 mov eax, [0x00921D04]
    c.eax = R32(c.eax + 0x910u);  // 00488049 mov eax, [eax+0x910]
    Push(c, c.eax);  // 0048804F push eax
    CallAt(c, R32(0x92222Cu), 0x00488056);  // 00488050 call [0x0092222C]
    c.ebp = R32(0x921D04u);  // 00488056 mov ebp, [0x00921D04]
    c.ebp = c.ebp + 0x908u;  // 0048805C add ebp, 0x908
    c.esi = c.eax;  // 00488062 mov esi, eax
    c.eax = R32(c.ebp + 0x8u);  // 00488064 mov eax, [ebp+0x08]
    c.esp = c.esp + 0x4u;  // 00488067 add esp, 0x04
    if (c.esi >= c.eax) {  // 0048806C jb 0x0048807D
        c.ecx = c.esi + 0x4u;  // 0048806E lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00488071 push ecx
        c.edx = c.esi + 0x1u;  // 00488072 lea edx, [esi+0x01]
        Push(c, c.edx);  // 00488075 push edx
        c.ecx = c.ebp;  // 00488076 mov ecx, ebp
        CallAt(c, 0x004B13E0, 0x0048807D);  // 00488078 call 0x004B13E0
    }
    c.eax = R32(c.ebp);  // 0048807D mov eax, [ebp]
    c.edi = c.esi * 8;  // 00488080 lea edi, [esi*8]
    c.eax = c.eax + c.edi;  // 00488087 add eax, edi
    c.eax = R32(c.eax + 0x4u);  // 00488089 mov eax, [eax+0x04]
    Push(c, c.eax);  // 0048808C push eax
    CallAt(c, R32(0x922214u), 0x00488093);  // 0048808D call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00488093 add esp, 0x04
    if (c.eax != 0) {  // 00488098 jz 0x004880D9
        c.ebp = R32(0x921D04u);  // 0048809A mov ebp, [0x00921D04]
        c.eax = R32(c.ebp + 0x910u);  // 004880A0 mov eax, [ebp+0x910]
        c.ebp = c.ebp + 0x908u;  // 004880A6 add ebp, 0x908
        if (c.esi >= c.eax) {  // 004880AE jb 0x004880BF
            c.ecx = c.esi + 0x4u;  // 004880B0 lea ecx, [esi+0x04]
            Push(c, c.ecx);  // 004880B3 push ecx
            c.edx = c.esi + 0x1u;  // 004880B4 lea edx, [esi+0x01]
            Push(c, c.edx);  // 004880B7 push edx
            c.ecx = c.ebp;  // 004880B8 mov ecx, ebp
            CallAt(c, 0x004B13E0, 0x004880BF);  // 004880BA call 0x004B13E0
        }
        c.eax = R32(c.ebp);  // 004880BF mov eax, [ebp]
        c.eax = c.eax + c.edi;  // 004880C2 add eax, edi
        c.eax = R32(c.eax + 0x4u);  // 004880C4 mov eax, [eax+0x04]
        Push(c, c.eax);  // 004880C7 push eax
        CallAt(c, R32(0x922210u), 0x004880CE);  // 004880C8 call [0x00922210]
        c.esp = c.esp + 0x4u;  // 004880CE add esp, 0x04
        if (c.eax != 0) goto loc_00488229;  // 004880D3 jnz 0x00488229
    }
    c.ebp = R32(0x921D04u);  // 004880D9 mov ebp, [0x00921D04]
    c.eax = R32(c.ebp + 0x910u);  // 004880DF mov eax, [ebp+0x910]
    c.ebp = c.ebp + 0x908u;  // 004880E5 add ebp, 0x908
    if (c.esi >= c.eax) {  // 004880ED jb 0x004880FE
        c.eax = c.esi + 0x4u;  // 004880EF lea eax, [esi+0x04]
        Push(c, c.eax);  // 004880F2 push eax
        c.ecx = c.esi + 0x1u;  // 004880F3 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 004880F6 push ecx
        c.ecx = c.ebp;  // 004880F7 mov ecx, ebp
        CallAt(c, 0x004B13E0, 0x004880FE);  // 004880F9 call 0x004B13E0
    }
    c.eax = R32(c.ebp);  // 004880FE mov eax, [ebp]
    c.edx = R32(c.eax + c.edi * 1);  // 00488101 mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 00488104 add eax, edi
    Push(c, c.edx);  // 00488106 push edx
    CallAt(c, 0x0011DB20, 0x0048810C);  // 00488107 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0048810C add esp, 0x04
    if (c.eax == 0) {  // 00488111 jnz 0x00488118
        c.eax = 0x922E94u;  // 00488113 mov eax, 0x922E94
    }
    Push(c, 0x2D62A20u);  // 00488118 push 0x2D62A20
    c.ecx = c.eax;  // 0048811D mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00488124);  // 0048811F call 0x0011DB70
    if (c.eax == 0) goto loc_00488189;  // 00488126 jz 0x00488189
    c.eax = R32(c.eax);  // 00488128 mov eax, [eax]
    if (c.eax == R32(0x922EC0u)) goto loc_00488189;  // 00488130 jz 0x00488189
    c.ebp = R32(0x921D04u);  // 00488132 mov ebp, [0x00921D04]
    c.eax = R32(c.ebp + 0x910u);  // 00488138 mov eax, [ebp+0x910]
    c.ebp = c.ebp + 0x908u;  // 0048813E add ebp, 0x908
    if (c.esi >= c.eax) {  // 00488146 jb 0x00488157
        c.eax = c.esi + 0x4u;  // 00488148 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0048814B push eax
        c.ecx = c.esi + 0x1u;  // 0048814C lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0048814F push ecx
        c.ecx = c.ebp;  // 00488150 mov ecx, ebp
        CallAt(c, 0x004B13E0, 0x00488157);  // 00488152 call 0x004B13E0
    }
    c.eax = R32(c.ebp);  // 00488157 mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 0048815A add eax, edi
    c.eax = R32(c.eax);  // 0048815C mov eax, [eax]
    Push(c, 0x0u);  // 0048815E push 0x00
    Push(c, c.eax);  // 00488160 push eax
    CallAt(c, R32(0x922520u), 0x00488167);  // 00488161 call [0x00922520]
    c.ebp = R32(0x921D04u);  // 00488167 mov ebp, [0x00921D04]
    c.ebp = c.ebp + 0x908u;  // 0048816D add ebp, 0x908
    c.ebx = c.eax;  // 00488173 mov ebx, eax
    c.eax = R32(c.ebp + 0x8u);  // 00488175 mov eax, [ebp+0x08]
    c.esp = c.esp + 0x8u;  // 00488178 add esp, 0x08
    if (c.esi < c.eax) goto loc_004881E5;  // 0048817D jb 0x004881E5
    c.edx = c.esi + 0x4u;  // 0048817F lea edx, [esi+0x04]
    Push(c, c.edx);  // 00488182 push edx
    c.eax = c.esi + 0x1u;  // 00488183 lea eax, [esi+0x01]
    Push(c, c.eax);  // 00488186 push eax
    goto loc_004881DE;  // 00488187 jmp 0x004881DE
loc_00488189:
    c.ebp = R32(0x921D04u);  // 00488189 mov ebp, [0x00921D04]
    c.eax = R32(c.ebp + 0x910u);  // 0048818F mov eax, [ebp+0x910]
    c.ebp = c.ebp + 0x908u;  // 00488195 add ebp, 0x908
    if (c.esi >= c.eax) {  // 0048819D jb 0x004881AE
        c.ecx = c.esi + 0x4u;  // 0048819F lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 004881A2 push ecx
        c.edx = c.esi + 0x1u;  // 004881A3 lea edx, [esi+0x01]
        Push(c, c.edx);  // 004881A6 push edx
        c.ecx = c.ebp;  // 004881A7 mov ecx, ebp
        CallAt(c, 0x004B13E0, 0x004881AE);  // 004881A9 call 0x004B13E0
    }
    c.eax = R32(c.ebp);  // 004881AE mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 004881B1 add eax, edi
    c.eax = R32(c.eax);  // 004881B3 mov eax, [eax]
    Push(c, 0x0u);  // 004881B5 push 0x00
    Push(c, c.eax);  // 004881B7 push eax
    CallAt(c, R32(0x922518u), 0x004881BE);  // 004881B8 call [0x00922518]
    c.ebp = R32(0x921D04u);  // 004881BE mov ebp, [0x00921D04]
    c.ebp = c.ebp + 0x908u;  // 004881C4 add ebp, 0x908
    c.ebx = c.eax;  // 004881CA mov ebx, eax
    c.eax = R32(c.ebp + 0x8u);  // 004881CC mov eax, [ebp+0x08]
    c.esp = c.esp + 0x8u;  // 004881CF add esp, 0x08
    if (c.esi < c.eax) goto loc_004881E5;  // 004881D4 jb 0x004881E5
    c.eax = c.esi + 0x4u;  // 004881D6 lea eax, [esi+0x04]
    Push(c, c.eax);  // 004881D9 push eax
    c.ecx = c.esi + 0x1u;  // 004881DA lea ecx, [esi+0x01]
    Push(c, c.ecx);  // 004881DD push ecx
loc_004881DE:
    c.ecx = c.ebp;  // 004881DE mov ecx, ebp
    CallAt(c, 0x004B13E0, 0x004881E5);  // 004881E0 call 0x004B13E0
loc_004881E5:
    c.ebp = R32(c.ebp);  // 004881E5 mov ebp, [ebp]
    c.ebp = c.ebp + c.edi;  // 004881E8 add ebp, edi
    W32(c.ebp + 0x4u, c.ebx);  // 004881EA mov [ebp+0x04], ebx
    c.ebp = R32(0x921D04u);  // 004881ED mov ebp, [0x00921D04]
    c.eax = R32(c.ebp + 0x910u);  // 004881F3 mov eax, [ebp+0x910]
    c.ebp = c.ebp + 0x908u;  // 004881F9 add ebp, 0x908
    if (c.esi >= c.eax) {  // 00488201 jb 0x00488212
        c.edx = c.esi + 0x4u;  // 00488203 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00488206 push edx
        c.eax = c.esi + 0x1u;  // 00488207 lea eax, [esi+0x01]
        Push(c, c.eax);  // 0048820A push eax
        c.ecx = c.ebp;  // 0048820B mov ecx, ebp
        CallAt(c, 0x004B13E0, 0x00488212);  // 0048820D call 0x004B13E0
    }
    c.eax = R32(c.ebp);  // 00488212 mov eax, [ebp]
    c.ecx = R32(c.eax + c.edi * 1 + 0x4u);  // 00488215 mov ecx, [eax+edi*1+0x04]
    c.eax = c.eax + c.edi;  // 00488219 add eax, edi
    Push(c, c.ecx);  // 0048821B push ecx
    CallAt(c, R32(0x922214u), 0x00488222);  // 0048821C call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00488222 add esp, 0x04
    if (c.eax != 0) goto loc_0048823D;  // 00488227 jnz 0x0048823D
loc_00488229:
    c.eax = R32(c.esp + 0x14u);  // 00488229 mov eax, [esp+0x14]
    c.eax = c.eax + 1u;  // 0048822D inc eax
    ua = c.eax; ub = 0xAu;
    W32(c.esp + 0x14u, c.eax);  // 00488231 mov [esp+0x14], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_00488044;  // 00488235 jl 0x00488044
    goto loc_00488281;  // 0048823B jmp 0x00488281
loc_0048823D:
    c.edi = R32(0x921D04u);  // 0048823D mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x910u);  // 00488243 mov eax, [edi+0x910]
    c.edi = c.edi + 0x908u;  // 00488249 add edi, 0x908
    if (c.esi >= c.eax) {  // 00488251 jb 0x00488262
        c.eax = c.esi + 0x4u;  // 00488253 lea eax, [esi+0x04]
        Push(c, c.eax);  // 00488256 push eax
        c.ecx = c.esi + 0x1u;  // 00488257 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0048825A push ecx
        c.ecx = c.edi;  // 0048825B mov ecx, edi
        CallAt(c, 0x004B13E0, 0x00488262);  // 0048825D call 0x004B13E0
    }
    c.edx = R32(c.edi);  // 00488262 mov edx, [edi]
    Push(c, 0x7F6000u);  // 00488264 push 0x7F6000
    Push(c, c.ecx);  // 00488269 push ecx
    c.ecx = R32(c.edx + c.esi * 8 + 0x4u);  // 0048826A mov ecx, [edx+esi*8+0x04]
    c.esi = c.edx + c.esi * 8;  // 0048826E lea esi, [edx+esi*8]
    c.eax = c.esp;  // 00488271 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00488273 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00488277 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0048827E);  // 00488279 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0048827E add esp, 0x08
loc_00488281:
    W32(c.esp + 0x18u, R32(c.esp + 0x18u) - 1u);  // 00488281 dec [esp+0x18]
    if (R32(c.esp + 0x18u) != 0) goto loc_0048803D;  // 00488285 jnz 0x0048803D
    c.edi = 0u;  // 0048828B xor edi, edi
loc_0048828D:
    c.eax = R32(0x921D04u);  // 0048828D mov eax, [0x00921D04]
    if (c.eax != c.edi) {  // 00488294 jz 0x0048829B
        c.eax = c.eax + 0x4u;  // 00488296 add eax, 0x04
        goto loc_0048829D;  // 00488299 jmp 0x0048829D
    }
    c.eax = 0u;  // 0048829B xor eax, eax
loc_0048829D:
    c.edx = R32(c.eax);  // 0048829D mov edx, [eax]
    Push(c, 0x65F03996u);  // 0048829F push 0x65F03996
    Push(c, c.edx);  // 004882A4 push edx
    CallAt(c, R32(0x9221A4u), 0x004882AB);  // 004882A5 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004882AB add esp, 0x08
    goto loc_00487EC5;  // 004882AE jmp 0x00487EC5
}

// BroLvl_oran_Event5Motorpool_WaitLoop_4917E0 (004917E0): the texts door_motorpool_block, motorpoll_mg_guy, motorpoll_second_wave_spawner, targetname, node_event5_motorpool_1_0, node_event5_motorpool_2, node_event5_motorpool_1_2, node_event5_motorpool_0, motorpoll_second_wave, node_event5_motor_moveup_2_; calls ScriptString_FromText, BroLvl_oran_RotateDoorOpen_WaitTill_490FE0, ScriptString_Release, BroLvl_oran_GetEntArray_DynArray_Resize, Scr_GetArgStrings, DynArray_Resize, Scr_Wait, BroLvl_oran_SpawnFourField602384D4, BroLvl_oran_StartThread4742A0, Scr_WaitTill, Scr_Free; the script interface's 0x922928, 0x92216C, 0x9221C4, 0x922518, 0x9221CC, 0x922688; a loop; an SEH frame
void BroLvl_oran_Event5Motorpool_WaitLoop_4917E0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004917E0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004917E6 push 0xFFFFFFFF
    Push(c, 0x3419E1u);  // 004917E8 push 0x3419E1
    Push(c, c.eax);  // 004917ED push eax
    c.eax = R32(0x921D04u);  // 004917EE mov eax, [0x00921D04]
    W32(c.fs_base, c.esp);  // 004917F3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 004917FA sub esp, 0x20
    Push(c, c.ebp);  // 004917FD push ebp
    c.ebp = 0u;  // 004917FE xor ebp, ebp
    ua = c.eax; ub = c.ebp;
    Push(c, c.esi);  // 00491802 push esi
    Push(c, c.edi);  // 00491803 push edi
    if (ua != ub) {  // 00491804 jz 0x0049180B
        c.eax = c.eax + 0x4u;  // 00491806 add eax, 0x04
        goto loc_0049180D;  // 00491809 jmp 0x0049180D
    }
    c.eax = 0u;  // 0049180B xor eax, eax
loc_0049180D:
    c.esi = R32(c.eax);  // 0049180D mov esi, [eax]
    Push(c, 0xCu);  // 0049180F push 0x0C
    CallAt(c, R32(0x922928u), 0x00491817);  // 00491811 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00491817 add esp, 0x04
    if (c.eax != c.ebp) {  // 0049181C jz 0x00491830
        W32(c.eax, 0x7F5BA0u);  // 0049181E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4797B0u);  // 00491824 mov dword ptr [eax+0x04], 0x4797B0
        W32(c.eax + 0x8u, c.esi);  // 0049182B mov [eax+0x08], esi
        goto loc_00491832;  // 0049182E jmp 0x00491832
    }
    c.eax = 0u;  // 00491830 xor eax, eax
loc_00491832:
    Push(c, c.ebp);  // 00491832 push ebp
    Push(c, c.eax);  // 00491833 push eax
    Push(c, c.esi);  // 00491834 push esi
    Push(c, c.ebp);  // 00491835 push ebp
    Push(c, c.ebp);  // 00491836 push ebp
    Push(c, c.ebp);  // 00491837 push ebp
    CallAt(c, R32(0x92216Cu), 0x0049183E);  // 00491838 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0049183E add esp, 0x18
    Push(c, 0x7FAF5Cu);  // 00491841 push 0x7FAF5C
    c.ecx = c.esp + 0x10u;  // 00491846 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0049184F);  // 0049184A call 0x0011EB50
    LoadSS(c, 0, R32(0x83ED80u));  // 0049184F movss xmm0, dword ptr [0x0083ED80]
    Push(c, c.ecx);  // 00491857 push ecx
    c.eax = c.esp;  // 00491858 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0049185A mov [esp+0x20], esp
    Push(c, c.ecx);  // 0049185E push ecx
    W32(c.esp + 0x24u, c.esp);  // 0049185F mov [esp+0x24], esp
    c.esi = c.esp;  // 00491863 mov esi, esp
    Push(c, c.ebp);  // 00491865 push ebp
    Push(c, c.ebp);  // 00491866 push ebp
    Push(c, c.ebp);  // 00491867 push ebp
    W32(c.eax, c.xmm[0].u[0]);  // 00491868 movss [eax], xmm0
    c.eax = c.esp + 0x20u;  // 0049186C lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00491870 push 0xD786B4C
    Push(c, c.eax);  // 00491875 push eax
    W32(c.esp + 0x50u, c.ebp);  // 00491876 mov [esp+0x50], ebp
    CallAt(c, R32(0x9221C4u), 0x00491880);  // 0049187A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00491880 add esp, 0x14
    W32(c.esi, c.eax);  // 00491883 mov [esi], eax
    CallAt(c, 0x00490FE0, 0x0049188A);  // 00491885 call 0x00490FE0
    c.esp = c.esp + 0x8u;  // 0049188A add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0049188D lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 00491891 mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0049189E);  // 00491899 call 0x0011D640
    c.eax = 0xD786B4Cu;  // 0049189E mov eax, 0xD786B4C
    Push(c, c.eax);  // 004918A3 push eax
    Push(c, c.ecx);  // 004918A4 push ecx
    c.ecx = c.esp;  // 004918A5 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 004918A7 mov [esp+0x24], esp
    Push(c, 0x7FA1B0u);  // 004918AB push 0x7FA1B0
    CallAt(c, 0x0011EB50, 0x004918B5);  // 004918B0 call 0x0011EB50
    CallAt(c, 0x00474830, 0x004918BA);  // 004918B5 call 0x00474830
    c.esp = c.esp + 0x8u;  // 004918BA add esp, 0x08
    W32(c.esp + 0x20u, c.ebp);  // 004918BD mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 004918C1 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 004918C5 mov [esp+0x28], ebp
    c.edi = 0x1u;  // 004918C9 mov edi, 0x01
    Push(c, 0x7FAF3Cu);  // 004918CE push 0x7FAF3C
    c.ecx = c.esp + 0x10u;  // 004918D3 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.edi);  // 004918D7 mov [esp+0x38], edi
    CallAt(c, 0x0011EB50, 0x004918E0);  // 004918DB call 0x0011EB50
    Push(c, c.ebp);  // 004918E0 push ebp
    c.ecx = c.esp + 0x24u;  // 004918E1 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004918E5 push ecx
    c.eax = 0xD786B4Cu;  // 004918E6 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004918EB push eax
    c.edx = c.esp + 0x18u;  // 004918EC lea edx, [esp+0x18]
    Push(c, c.edx);  // 004918F0 push edx
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 004918F1 mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011F5D0, 0x004918FB);  // 004918F6 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004918FB add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 004918FE lea ecx, [esp+0x0C]
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 00491902 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D640, 0x0049190C);  // 00491907 call 0x0011D640
    c.eax = R32(c.esp + 0x28u);  // 0049190C mov eax, [esp+0x28]
    c.ecx = 0u;  // 00491910 xor ecx, ecx
    c.esi = 0u;  // 00491912 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 00491916 setnle cl
    if (c.ecx == c.ebp) goto loc_00491962;  // 0049191B jz 0x00491962
    c.ecx = c.ecx;  // 0049191D lea ecx, [ecx]
loc_00491920:
    if (c.esi < c.eax) {  // 00491922 jnb 0x0049192D
        c.eax = R32(c.esp + 0x20u);  // 00491924 mov eax, [esp+0x20]
        c.eax = c.eax + c.esi * 4;  // 00491928 lea eax, [eax+esi*4]
        goto loc_00491945;  // 0049192B jmp 0x00491945
    }
    c.eax = c.esi + 0x1u;  // 0049192D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00491930 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00491933 push ecx
    Push(c, c.eax);  // 00491934 push eax
    c.ecx = c.esp + 0x28u;  // 00491935 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x0049193E);  // 00491939 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 0049193E mov edx, [esp+0x20]
    c.eax = c.edx + c.esi * 4;  // 00491942 lea eax, [edx+esi*4]
loc_00491945:
    c.eax = R32(c.eax);  // 00491945 mov eax, [eax]
    Push(c, c.ebp);  // 00491947 push ebp
    Push(c, c.eax);  // 00491948 push eax
    CallAt(c, R32(0x922518u), 0x0049194F);  // 00491949 call [0x00922518]
    c.eax = R32(c.esp + 0x30u);  // 0049194F mov eax, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 00491953 add esp, 0x08
    c.esi = c.esi + 1u;  // 00491956 inc esi
    c.ecx = 0u;  // 00491957 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 0049195B setl cl
    if (c.ecx != c.ebp) goto loc_00491920;  // 00491960 jnz 0x00491920
loc_00491962:
    Push(c, 0x82DDA8u);  // 00491962 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00491967 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00491970);  // 0049196B call 0x0011EB50
    Push(c, 0x7FAF20u);  // 00491970 push 0x7FAF20
    c.ecx = c.esp + 0x14u;  // 00491975 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 00491979 mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011EB50, 0x00491983);  // 0049197E call 0x0011EB50
    Push(c, c.ebp);  // 00491983 push ebp
    Push(c, c.ebp);  // 00491984 push ebp
    c.eax = c.esp + 0x1Cu;  // 00491985 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00491989 push eax
    c.ecx = c.esp + 0x1Cu;  // 0049198A lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049198E push ecx
    W8(c.esp + 0x44u, uint8_t(0x4u));  // 0049198F mov byte ptr [esp+0x44], 0x04
    CallAt(c, R32(0x9221CCu), 0x0049199A);  // 00491994 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0049199A add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0xCu, c.eax);  // 004919A0 mov [esp+0x0C], eax
    if (ua == ub) {  // 004919A4 jnz 0x004919AA
        W32(c.esp + 0xCu, c.ebp);  // 004919A6 mov [esp+0x0C], ebp
    }
    c.esi = R32(0x921D04u);  // 004919AA mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004919B0 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004919B6 add esi, 0x8C8
    if (c.eax <= c.ebp) {  // 004919BE jnbe 0x004919CA
        Push(c, 0x4u);  // 004919C0 push 0x04
        Push(c, c.edi);  // 004919C2 push edi
        c.ecx = c.esi;  // 004919C3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004919CA);  // 004919C5 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004919CA mov eax, [esi]
    c.eax = R32(c.eax);  // 004919CC mov eax, [eax]
    c.edx = c.esp + 0xCu;  // 004919CE lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004919D2 push edx
    Push(c, c.eax);  // 004919D3 push eax
    CallAt(c, R32(0x922688u), 0x004919DA);  // 004919D4 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004919DA add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004919DD lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t(0x3u));  // 004919E1 mov byte ptr [esp+0x34], 0x03
    CallAt(c, 0x0011D640, 0x004919EB);  // 004919E6 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004919EB lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 004919EF mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D640, 0x004919F9);  // 004919F4 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004919F9 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 004919FE lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00491A07);  // 00491A02 call 0x0011EB50
    Push(c, 0x7FAF08u);  // 00491A07 push 0x7FAF08
    c.ecx = c.esp + 0x14u;  // 00491A0C lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x5u));  // 00491A10 mov byte ptr [esp+0x38], 0x05
    CallAt(c, 0x0011EB50, 0x00491A1A);  // 00491A15 call 0x0011EB50
    Push(c, c.ebp);  // 00491A1A push ebp
    Push(c, c.ebp);  // 00491A1B push ebp
    c.eax = c.esp + 0x14u;  // 00491A1C lea eax, [esp+0x14]
    Push(c, c.eax);  // 00491A20 push eax
    c.ecx = c.esp + 0x1Cu;  // 00491A21 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00491A25 push ecx
    W8(c.esp + 0x44u, uint8_t(0x6u));  // 00491A26 mov byte ptr [esp+0x44], 0x06
    CallAt(c, R32(0x9221CCu), 0x00491A31);  // 00491A2B call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00491A31 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x14u, c.eax);  // 00491A37 mov [esp+0x14], eax
    if (ua == ub) {  // 00491A3B jnz 0x00491A41
        W32(c.esp + 0x14u, c.ebp);  // 00491A3D mov [esp+0x14], ebp
    }
    c.esi = R32(0x921D04u);  // 00491A41 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 00491A47 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 00491A4D add esi, 0x8C8
    if (c.eax <= c.edi) {  // 00491A55 jnbe 0x00491A62
        Push(c, 0x5u);  // 00491A57 push 0x05
        Push(c, 0x2u);  // 00491A59 push 0x02
        c.ecx = c.esi;  // 00491A5B mov ecx, esi
        CallAt(c, 0x00015A90, 0x00491A62);  // 00491A5D call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00491A62 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 00491A64 add eax, 0x04
    c.eax = R32(c.eax);  // 00491A67 mov eax, [eax]
    c.edx = c.esp + 0x14u;  // 00491A69 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00491A6D push edx
    Push(c, c.eax);  // 00491A6E push eax
    CallAt(c, R32(0x922688u), 0x00491A75);  // 00491A6F call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00491A75 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00491A78 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t(0x5u));  // 00491A7C mov byte ptr [esp+0x34], 0x05
    CallAt(c, 0x0011D640, 0x00491A86);  // 00491A81 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00491A86 lea ecx, [esp+0x0C]
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 00491A8A mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D640, 0x00491A94);  // 00491A8F call 0x0011D640
    Push(c, 0x82DDA8u);  // 00491A94 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00491A99 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00491AA2);  // 00491A9D call 0x0011EB50
    Push(c, 0x7FAEECu);  // 00491AA2 push 0x7FAEEC
    c.ecx = c.esp + 0x14u;  // 00491AA7 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x7u));  // 00491AAB mov byte ptr [esp+0x38], 0x07
    CallAt(c, 0x0011EB50, 0x00491AB5);  // 00491AB0 call 0x0011EB50
    Push(c, c.ebp);  // 00491AB5 push ebp
    Push(c, c.ebp);  // 00491AB6 push ebp
    c.eax = c.esp + 0x14u;  // 00491AB7 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00491ABB push eax
    c.ecx = c.esp + 0x1Cu;  // 00491ABC lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00491AC0 push ecx
    W8(c.esp + 0x44u, uint8_t(0x8u));  // 00491AC1 mov byte ptr [esp+0x44], 0x08
    CallAt(c, R32(0x9221CCu), 0x00491ACC);  // 00491AC6 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00491ACC add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x14u, c.eax);  // 00491AD2 mov [esp+0x14], eax
    if (ua == ub) {  // 00491AD6 jnz 0x00491ADC
        W32(c.esp + 0x14u, c.ebp);  // 00491AD8 mov [esp+0x14], ebp
    }
    c.esi = R32(0x921D04u);  // 00491ADC mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 00491AE2 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 00491AE8 add esi, 0x8C8
    if (c.eax <= 0x2u) {  // 00491AF1 jnbe 0x00491AFE
        Push(c, 0x6u);  // 00491AF3 push 0x06
        Push(c, 0x3u);  // 00491AF5 push 0x03
        c.ecx = c.esi;  // 00491AF7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00491AFE);  // 00491AF9 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00491AFE mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 00491B00 add eax, 0x08
    c.eax = R32(c.eax);  // 00491B03 mov eax, [eax]
    c.edx = c.esp + 0x14u;  // 00491B05 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00491B09 push edx
    Push(c, c.eax);  // 00491B0A push eax
    CallAt(c, R32(0x922688u), 0x00491B11);  // 00491B0B call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00491B11 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00491B14 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t(0x7u));  // 00491B18 mov byte ptr [esp+0x34], 0x07
    CallAt(c, 0x0011D640, 0x00491B22);  // 00491B1D call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00491B22 lea ecx, [esp+0x0C]
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 00491B26 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D640, 0x00491B30);  // 00491B2B call 0x0011D640
    Push(c, 0x82DDA8u);  // 00491B30 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 00491B35 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00491B3E);  // 00491B39 call 0x0011EB50
    Push(c, 0x7FAED4u);  // 00491B3E push 0x7FAED4
    c.ecx = c.esp + 0x14u;  // 00491B43 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x9u));  // 00491B47 mov byte ptr [esp+0x38], 0x09
    CallAt(c, 0x0011EB50, 0x00491B51);  // 00491B4C call 0x0011EB50
    Push(c, c.ebp);  // 00491B51 push ebp
    Push(c, c.ebp);  // 00491B52 push ebp
    c.eax = c.esp + 0x20u;  // 00491B53 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00491B57 push eax
    c.ecx = c.esp + 0x1Cu;  // 00491B58 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00491B5C push ecx
    W8(c.esp + 0x44u, uint8_t(0xAu));  // 00491B5D mov byte ptr [esp+0x44], 0x0A
    CallAt(c, R32(0x9221CCu), 0x00491B68);  // 00491B62 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00491B68 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x14u, c.eax);  // 00491B6E mov [esp+0x14], eax
    if (ua == ub) {  // 00491B72 jnz 0x00491B78
        W32(c.esp + 0x14u, c.ebp);  // 00491B74 mov [esp+0x14], ebp
    }
    c.esi = R32(0x921D04u);  // 00491B78 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 00491B7E mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 00491B84 add esi, 0x8C8
    if (c.eax <= 0x3u) {  // 00491B8D jnbe 0x00491B9A
        Push(c, 0x7u);  // 00491B8F push 0x07
        Push(c, 0x4u);  // 00491B91 push 0x04
        c.ecx = c.esi;  // 00491B93 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00491B9A);  // 00491B95 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00491B9A mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 00491B9C add eax, 0x0C
    c.eax = R32(c.eax);  // 00491B9F mov eax, [eax]
    c.edx = c.esp + 0x14u;  // 00491BA1 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00491BA5 push edx
    Push(c, c.eax);  // 00491BA6 push eax
    CallAt(c, R32(0x922688u), 0x00491BAD);  // 00491BA7 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00491BAD add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00491BB0 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t(0x9u));  // 00491BB4 mov byte ptr [esp+0x34], 0x09
    CallAt(c, 0x0011D640, 0x00491BBE);  // 00491BB9 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00491BBE lea ecx, [esp+0x18]
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 00491BC2 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D640, 0x00491BCC);  // 00491BC7 call 0x0011D640
    Push(c, 0x3F800000u);  // 00491BCC push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00491BD6);  // 00491BD1 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00491BD6 add esp, 0x04
    c.eax = 0xD786B4Cu;  // 00491BD9 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00491BDE push eax
    Push(c, c.ecx);  // 00491BDF push ecx
    c.ecx = c.esp;  // 00491BE0 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00491BE2 mov [esp+0x24], esp
    Push(c, 0x7FAEBCu);  // 00491BE6 push 0x7FAEBC
    CallAt(c, 0x0011EB50, 0x00491BF0);  // 00491BEB call 0x0011EB50
    CallAt(c, 0x00474830, 0x00491BF5);  // 00491BF0 call 0x00474830
    c.esp = c.esp + 0x4u;  // 00491BF5 add esp, 0x04
    c.eax = c.esp;  // 00491BF8 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00491BFA mov [esp+0x20], esp
    W8(c.eax, uint8_t(0x1u));  // 00491BFE mov byte ptr [eax], 0x01
    CallAt(c, 0x004753A0, 0x00491C06);  // 00491C01 call 0x004753A0
    LoadSS(c, 0, R32(0x83EC24u));  // 00491C06 movss xmm0, dword ptr [0x0083EC24]
    W32(c.esp + 0x20u, c.esp);  // 00491C0E mov [esp+0x20], esp
    c.eax = c.esp;  // 00491C12 mov eax, esp
    Push(c, c.ecx);  // 00491C14 push ecx
    c.ecx = c.esp;  // 00491C15 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00491C17 mov [esp+0x24], esp
    Push(c, 0x7FAEA0u);  // 00491C1B push 0x7FAEA0
    W32(c.eax, c.xmm[0].u[0]);  // 00491C20 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x00491C29);  // 00491C24 call 0x0011EB50
    CallAt(c, 0x0047D7A0, 0x00491C2E);  // 00491C29 call 0x0047D7A0
    c.esi = R32(0x921D04u);  // 00491C2E mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 00491C34 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 00491C3A add esi, 0x8C8
    c.esp = c.esp + 0x8u;  // 00491C40 add esp, 0x08
    ua = c.eax; ub = c.ebp;
    c.edi = 0x32304Cu;  // 00491C45 mov edi, 0x32304C
    if (ua <= ub) {  // 00491C4A jnbe 0x00491C57
        Push(c, 0x4u);  // 00491C4C push 0x04
        Push(c, 0x1u);  // 00491C4E push 0x01
        c.ecx = c.esi;  // 00491C50 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00491C57);  // 00491C52 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00491C57 mov esi, [esi]
    Push(c, c.edi);  // 00491C59 push edi
    Push(c, c.ecx);  // 00491C5A push ecx
    c.ecx = R32(c.esi);  // 00491C5B mov ecx, [esi]
    c.eax = c.esp;  // 00491C5D mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00491C5F mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 00491C63 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00491C6A);  // 00491C65 call 0x0011E570
    c.eax = R32(c.esp + 0x28u);  // 00491C6A mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 00491C6E add esp, 0x08
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 00491C73 mov dword ptr [esp+0x34], 0xFFFFFFFF
    if (ua != ub) {  // 00491C7B jz 0x00491C86
        Push(c, c.eax);  // 00491C7D push eax
        CallAt(c, 0x002F5E10, 0x00491C83);  // 00491C7E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00491C83 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 00491C86 mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 00491C8A pop edi
    c.esi = Pop(c);  // 00491C8B pop esi
    W32(c.fs_base, c.ecx);  // 00491C8C mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 00491C93 pop ebp
    c.esp = c.esp + 0x2Cu;  // 00491C94 add esp, 0x2C
    return Ret(c);  // 00491C97 ret
}

// BroLvl_oran_Event3BarrackReinforcements_WaitTillLoop_492510 (00492510): the texts barrack_reenforcements, trigger_event3_player_in_barracks, door_barracks_1, targetname, barracks_kick_1, node_reenforcements_0, node_reenforcements_; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, Scr_WaitTill, DynArray_Resize, Scr_Wait, BroLvl_oran_SoldierOpenDoor, ScrString_AppendInt, Scr_Free; the script interface's 0x9221C4, 0x922520, 0x9221A4, 0x9221CC, 0x922710, 0x922688, 0x922210; a loop; an SEH frame
void BroLvl_oran_Event3BarrackReinforcements_WaitTillLoop_492510(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00492510 push 0xFFFFFFFF
    Push(c, 0x341ABDu);  // 00492512 push 0x341ABD
    c.eax = R32(c.fs_base);  // 00492517 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0049251D push eax
    W32(c.fs_base, c.esp);  // 0049251E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 00492525 sub esp, 0x24
    Push(c, c.ebx);  // 00492528 push ebx
    Push(c, c.ebp);  // 00492529 push ebp
    c.ebx = 0u;  // 0049252A xor ebx, ebx
    Push(c, c.esi);  // 0049252C push esi
    Push(c, c.edi);  // 0049252D push edi
    W32(c.esp + 0x28u, c.ebx);  // 0049252E mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 00492532 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 00492536 mov [esp+0x30], ebx
    c.ebp = 0u;  // 0049253A xor ebp, ebp
    W32(c.esp + 0x3Cu, c.ebx);  // 0049253C mov [esp+0x3C], ebx
    W32(c.esp + 0x1Cu, c.ebp);  // 00492540 mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebx);  // 00492544 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 00492548 mov [esp+0x24], ebx
    Push(c, 0x7FB058u);  // 0049254C push 0x7FB058
    c.ecx = c.esp + 0x14u;  // 00492551 lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 00492555 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011EB50, 0x0049255F);  // 0049255A call 0x0011EB50
    Push(c, c.ebx);  // 0049255F push ebx
    c.ecx = c.esp + 0x2Cu;  // 00492560 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00492564 push ecx
    c.eax = 0xD786B4Cu;  // 00492565 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0049256A push eax
    c.edx = c.esp + 0x1Cu;  // 0049256B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0049256F push edx
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 00492570 mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011F5D0, 0x0049257A);  // 00492575 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0049257A add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0049257D lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 00492581 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D640, 0x0049258B);  // 00492586 call 0x0011D640
    Push(c, 0x7FB034u);  // 0049258B push 0x7FB034
    c.ecx = c.esp + 0x14u;  // 00492590 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00492599);  // 00492594 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 00492599 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0049259E push eax
    Push(c, c.ecx);  // 0049259F push ecx
    W32(c.esp + 0x20u, c.esp);  // 004925A0 mov [esp+0x20], esp
    c.esi = c.esp;  // 004925A4 mov esi, esp
    Push(c, c.ebx);  // 004925A6 push ebx
    Push(c, c.ebx);  // 004925A7 push ebx
    Push(c, c.ebx);  // 004925A8 push ebx
    c.eax = c.esp + 0x24u;  // 004925A9 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004925AD push 0xD786B4C
    Push(c, c.eax);  // 004925B2 push eax
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 004925B3 mov byte ptr [esp+0x58], 0x03
    CallAt(c, R32(0x9221C4u), 0x004925BE);  // 004925B8 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004925BE add esp, 0x14
    W32(c.esi, c.eax);  // 004925C1 mov [esi], eax
    CallAt(c, 0x0011E570, 0x004925C8);  // 004925C3 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004925C8 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004925CB lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 004925CF mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D640, 0x004925D9);  // 004925D4 call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 004925D9 mov ecx, [esp+0x30]
    c.eax = 0u;  // 004925DD xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004925E1 setnle al
    if (c.eax == c.ebx) goto loc_0049265B;  // 004925E6 jz 0x0049265B
    c.edi = 0u;  // 004925E8 xor edi, edi
    c.esi = 0x1u;  // 004925EA mov esi, 0x01
loc_004925F0:
    c.eax = c.esi - 0x1u;  // 004925F0 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 004925F5 jnb 0x00492600
        c.ecx = R32(c.esp + 0x28u);  // 004925F7 mov ecx, [esp+0x28]
        c.eax = c.edi + c.ecx * 1;  // 004925FB lea eax, [edi+ecx*1]
        goto loc_00492614;  // 004925FE jmp 0x00492614
    }
    c.edx = c.esi + 0x3u;  // 00492600 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00492603 push edx
    Push(c, c.esi);  // 00492604 push esi
    c.ecx = c.esp + 0x30u;  // 00492605 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x0049260E);  // 00492609 call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 0049260E mov eax, [esp+0x28]
    c.eax = c.eax + c.edi;  // 00492612 add eax, edi
loc_00492614:
    c.eax = R32(c.eax);  // 00492614 mov eax, [eax]
    Push(c, c.ebx);  // 00492616 push ebx
    Push(c, c.eax);  // 00492617 push eax
    CallAt(c, R32(0x922520u), 0x0049261E);  // 00492618 call [0x00922520]
    c.ecx = R32(c.esp + 0x2Cu);  // 0049261E mov ecx, [esp+0x2C]
    c.ebx = c.eax;  // 00492622 mov ebx, eax
    c.eax = c.esi - 0x1u;  // 00492624 lea eax, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 00492627 add esp, 0x08
    if (c.eax >= c.ecx) {  // 0049262C jb 0x00492640
        c.ecx = c.esi + 0x3u;  // 0049262E lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 00492631 push ecx
        Push(c, c.esi);  // 00492632 push esi
        c.ecx = c.esp + 0x24u;  // 00492633 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x0049263C);  // 00492637 call 0x00015A90
        c.ebp = R32(c.esp + 0x1Cu);  // 0049263C mov ebp, [esp+0x1C]
    }
    c.esi = c.esi + 1u;  // 00492640 inc esi
    W32(c.edi + c.ebp * 1, c.ebx);  // 00492641 mov [edi+ebp*1], ebx
    c.ecx = R32(c.esp + 0x30u);  // 00492644 mov ecx, [esp+0x30]
    c.eax = 0u;  // 00492648 xor eax, eax
    c.edi = c.edi + 0x4u;  // 0049264A add edi, 0x04
    c.edx = c.esi - 0x1u;  // 0049264D lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00492652 setl al
    c.ebx = 0u;  // 00492655 xor ebx, ebx
    if (c.eax != 0) goto loc_004925F0;  // 00492659 jnz 0x004925F0
loc_0049265B:
    Push(c, 0x3F800000u);  // 0049265B push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00492665);  // 00492660 call 0x0011E4F0
    c.eax = R32(0x921D04u);  // 00492665 mov eax, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 0049266A add esp, 0x04
    if (c.eax != c.ebx) {  // 0049266F jz 0x00492676
        c.eax = c.eax + 0x4u;  // 00492671 add eax, 0x04
        goto loc_00492678;  // 00492674 jmp 0x00492678
    }
    c.eax = 0u;  // 00492676 xor eax, eax
loc_00492678:
    c.eax = R32(c.eax);  // 00492678 mov eax, [eax]
    Push(c, 0x155C97FFu);  // 0049267A push 0x155C97FF
    Push(c, c.eax);  // 0049267F push eax
    CallAt(c, R32(0x9221A4u), 0x00492686);  // 00492680 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00492686 add esp, 0x08
    Push(c, 0x7FB024u);  // 00492689 push 0x7FB024
    c.ecx = c.esp + 0x1Cu;  // 0049268E lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00492697);  // 00492692 call 0x0011EB50
    Push(c, 0x82DDA8u);  // 00492697 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0049269C lea ecx, [esp+0x18]
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 004926A0 mov byte ptr [esp+0x40], 0x04
    CallAt(c, 0x0011EB50, 0x004926AA);  // 004926A5 call 0x0011EB50
    Push(c, 0x7FB014u);  // 004926AA push 0x7FB014
    c.ecx = c.esp + 0x14u;  // 004926AF lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t(0x5u));  // 004926B3 mov byte ptr [esp+0x40], 0x05
    CallAt(c, 0x0011EB50, 0x004926BD);  // 004926B8 call 0x0011EB50
    Push(c, c.ebx);  // 004926BD push ebx
    Push(c, c.ebx);  // 004926BE push ebx
    Push(c, c.ebx);  // 004926BF push ebx
    c.eax = c.esp + 0x24u;  // 004926C0 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004926C4 push 0xD786B4C
    Push(c, c.eax);  // 004926C9 push eax
    W8(c.esp + 0x50u, uint8_t(0x6u));  // 004926CA mov byte ptr [esp+0x50], 0x06
    CallAt(c, R32(0x9221C4u), 0x004926D5);  // 004926CF call [0x009221C4]
    c.ebx = R32(0x922E84u);  // 004926D5 mov ebx, [0x00922E84]
    Push(c, 0x0u);  // 004926DB push 0x00
    Push(c, 0x0u);  // 004926DD push 0x00
    c.ecx = c.esp + 0x30u;  // 004926DF lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 004926E3 push ecx
    c.edx = c.esp + 0x30u;  // 004926E4 lea edx, [esp+0x30]
    Push(c, c.edx);  // 004926E8 push edx
    c.edi = c.eax;  // 004926E9 mov edi, eax
    CallAt(c, R32(0x9221CCu), 0x004926F1);  // 004926EB call [0x009221CC]
    c.esi = c.eax;  // 004926F1 mov esi, eax
    c.esp = c.esp + 0x24u;  // 004926F3 add esp, 0x24
    if (c.esi == 0xFFFFFFFFu) {  // 004926F9 jnz 0x004926FD
        c.esi = 0u;  // 004926FB xor esi, esi
    }
    c.eax = R32(c.esp + 0x24u);  // 004926FD mov eax, [esp+0x24]
    if (int32_t(c.eax) == 0) {  // 00492703 jnbe 0x00492716
        Push(c, 0x4u);  // 00492705 push 0x04
        Push(c, 0x1u);  // 00492707 push 0x01
        c.ecx = c.esp + 0x24u;  // 00492709 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x00492712);  // 0049270D call 0x00015A90
        c.ebp = R32(c.esp + 0x1Cu);  // 00492712 mov ebp, [esp+0x1C]
    }
    c.ecx = R32(0x922EB4u);  // 00492716 mov ecx, [0x00922EB4]
    c.eax = R32(c.ebp);  // 0049271C mov eax, [ebp]
    LoadSS(c, 0, R32(0x83EDA4u));  // 0049271F movss xmm0, dword ptr [0x0083EDA4]
    Push(c, c.ecx);  // 00492727 push ecx
    Push(c, c.ecx);  // 00492728 push ecx
    c.ecx = c.esp;  // 00492729 mov ecx, esp
    W32(c.ecx, c.xmm[0].u[0]);  // 0049272B movss [ecx], xmm0
    LoadSS(c, 0, R32(0x83EB68u));  // 0049272F movss xmm0, dword ptr [0x0083EB68]
    Push(c, c.ecx);  // 00492737 push ecx
    c.ecx = c.esp;  // 00492738 mov ecx, esp
    Push(c, c.ecx);  // 0049273A push ecx
    W32(c.ecx, c.edi);  // 0049273B mov [ecx], edi
    c.ecx = c.esp;  // 0049273D mov ecx, esp
    Push(c, c.ecx);  // 0049273F push ecx
    W32(c.ecx, c.xmm[0].u[0]);  // 00492740 movss [ecx], xmm0
    c.ecx = c.esp;  // 00492744 mov ecx, esp
    Push(c, c.esi);  // 00492746 push esi
    W32(c.ecx, c.ebx);  // 00492747 mov [ecx], ebx
    Push(c, c.ecx);  // 00492749 push ecx
    c.ecx = c.esp;  // 0049274A mov ecx, esp
    W32(c.ecx, c.eax);  // 0049274C mov [ecx], eax
    CallAt(c, 0x004906C0, 0x00492753);  // 0049274E call 0x004906C0
    c.esp = c.esp + 0x1Cu;  // 00492753 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 00492756 lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t(0x5u));  // 0049275A mov byte ptr [esp+0x3C], 0x05
    CallAt(c, 0x0011D640, 0x00492764);  // 0049275F call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00492764 lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 00492768 mov byte ptr [esp+0x3C], 0x04
    CallAt(c, 0x0011D640, 0x00492772);  // 0049276D call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00492772 lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 00492776 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D640, 0x00492780);  // 0049277B call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 00492780 mov eax, [esp+0x24]
    if (int32_t(c.eax) == 0) {  // 00492786 jnbe 0x00492799
        Push(c, 0x4u);  // 00492788 push 0x04
        Push(c, 0x1u);  // 0049278A push 0x01
        c.ecx = c.esp + 0x24u;  // 0049278C lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x00492795);  // 00492790 call 0x00015A90
        c.ebp = R32(c.esp + 0x1Cu);  // 00492795 mov ebp, [esp+0x1C]
    }
    c.eax = R32(c.ebp);  // 00492799 mov eax, [ebp]
    Push(c, 0x738B1A5u);  // 0049279C push 0x738B1A5
    Push(c, 0x738B1A5u);  // 004927A1 push 0x738B1A5
    Push(c, 0xC1165808u);  // 004927A6 push 0xC1165808
    Push(c, c.eax);  // 004927AB push eax
    CallAt(c, R32(0x922710u), 0x004927B2);  // 004927AC call [0x00922710]
    c.esp = c.esp + 0x10u;  // 004927B2 add esp, 0x10
    Push(c, 0x82DDA8u);  // 004927B5 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004927BA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004927C3);  // 004927BE call 0x0011EB50
    SetLow8(c.ebx, 0x7u);  // 004927C3 mov bl, 0x07
    Push(c, 0x7FAFFCu);  // 004927C5 push 0x7FAFFC
    c.ecx = c.esp + 0x18u;  // 004927CA lea ecx, [esp+0x18]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 004927CE mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011EB50, 0x004927D7);  // 004927D2 call 0x0011EB50
    Push(c, 0x0u);  // 004927D7 push 0x00
    Push(c, 0x0u);  // 004927D9 push 0x00
    c.edx = c.esp + 0x18u;  // 004927DB lea edx, [esp+0x18]
    Push(c, c.edx);  // 004927DF push edx
    c.eax = c.esp + 0x20u;  // 004927E0 lea eax, [esp+0x20]
    Push(c, c.eax);  // 004927E4 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x8u));  // 004927E5 mov byte ptr [esp+0x4C], 0x08
    CallAt(c, R32(0x9221CCu), 0x004927F0);  // 004927EA call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004927F0 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 004927F6 mov [esp+0x18], eax
    if (ua == ub) {  // 004927FA jnz 0x00492804
        W32(c.esp + 0x18u, 0x0u);  // 004927FC mov dword ptr [esp+0x18], 0x00
    }
    c.eax = R32(c.esp + 0x24u);  // 00492804 mov eax, [esp+0x24]
    if (int32_t(c.eax) == 0) {  // 0049280A jnbe 0x0049281D
        Push(c, 0x4u);  // 0049280C push 0x04
        Push(c, 0x1u);  // 0049280E push 0x01
        c.ecx = c.esp + 0x24u;  // 00492810 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x00492819);  // 00492814 call 0x00015A90
        c.ebp = R32(c.esp + 0x1Cu);  // 00492819 mov ebp, [esp+0x1C]
    }
    c.eax = R32(c.ebp);  // 0049281D mov eax, [ebp]
    c.ecx = c.esp + 0x18u;  // 00492820 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00492824 push ecx
    Push(c, c.eax);  // 00492825 push eax
    CallAt(c, R32(0x922688u), 0x0049282C);  // 00492826 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0049282C add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0049282F lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00492833 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x0049283C);  // 00492837 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0049283C lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 00492840 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D640, 0x0049284A);  // 00492845 call 0x0011D640
    c.esi = 0x1u;  // 0049284A mov esi, 0x01
    SetLow8(c.ebx, 0x9u);  // 0049284F mov bl, 0x09
loc_00492851:
    if (c.esi >= R32(c.esp + 0x24u)) {  // 00492855 jb 0x0049286C
        c.edx = c.esi + 0x4u;  // 00492857 lea edx, [esi+0x04]
        Push(c, c.edx);  // 0049285A push edx
        c.eax = c.esi + 0x1u;  // 0049285B lea eax, [esi+0x01]
        Push(c, c.eax);  // 0049285E push eax
        c.ecx = c.esp + 0x24u;  // 0049285F lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x00492868);  // 00492863 call 0x00015A90
        c.ebp = R32(c.esp + 0x1Cu);  // 00492868 mov ebp, [esp+0x1C]
    }
    c.edi = c.ebp + c.esi * 4;  // 0049286C lea edi, [ebp+esi*4]
    c.eax = c.edi;  // 00492870 mov eax, edi
    c.eax = R32(c.eax);  // 00492872 mov eax, [eax]
    Push(c, c.eax);  // 00492874 push eax
    CallAt(c, R32(0x922210u), 0x0049287B);  // 00492875 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0049287B add esp, 0x04
    if (c.eax != 0) {  // 00492880 jz 0x00492965
        if (c.esi >= R32(c.esp + 0x24u)) {  // 0049288A jb 0x004928A5
            c.ecx = c.esi + 0x4u;  // 0049288C lea ecx, [esi+0x04]
            Push(c, c.ecx);  // 0049288F push ecx
            c.edx = c.esi + 0x1u;  // 00492890 lea edx, [esi+0x01]
            Push(c, c.edx);  // 00492893 push edx
            c.ecx = c.esp + 0x24u;  // 00492894 lea ecx, [esp+0x24]
            CallAt(c, 0x00015A90, 0x0049289D);  // 00492898 call 0x00015A90
            c.ebp = R32(c.esp + 0x1Cu);  // 0049289D mov ebp, [esp+0x1C]
            c.edi = c.ebp + c.esi * 4;  // 004928A1 lea edi, [ebp+esi*4]
        }
        Push(c, 0x738B1A5u);  // 004928A5 push 0x738B1A5
        Push(c, 0x738B1A5u);  // 004928AA push 0x738B1A5
        c.eax = c.edi;  // 004928AF mov eax, edi
        c.eax = R32(c.eax);  // 004928B1 mov eax, [eax]
        Push(c, 0xC1165808u);  // 004928B3 push 0xC1165808
        Push(c, c.eax);  // 004928B8 push eax
        CallAt(c, R32(0x922710u), 0x004928BF);  // 004928B9 call [0x00922710]
        c.esp = c.esp + 0x10u;  // 004928BF add esp, 0x10
        Push(c, 0x82DDA8u);  // 004928C2 push 0x82DDA8
        c.ecx = c.esp + 0x18u;  // 004928C7 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x004928D0);  // 004928CB call 0x0011EB50
        Push(c, c.esi);  // 004928D0 push esi
        c.eax = c.esp + 0x14u;  // 004928D1 lea eax, [esp+0x14]
        Push(c, 0x7FAFE4u);  // 004928D5 push 0x7FAFE4
        Push(c, c.eax);  // 004928DA push eax
        W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 004928DB mov byte ptr [esp+0x48], bl
        CallAt(c, 0x0011A7D0, 0x004928E4);  // 004928DF call 0x0011A7D0
        Push(c, 0x0u);  // 004928E4 push 0x00
        Push(c, 0x0u);  // 004928E6 push 0x00
        c.ecx = c.esp + 0x28u;  // 004928E8 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 004928EC push ecx
        Push(c, c.eax);  // 004928ED push eax
        W8(c.esp + 0x58u, uint8_t(0xAu));  // 004928EE mov byte ptr [esp+0x58], 0x0A
        CallAt(c, R32(0x9221CCu), 0x004928F9);  // 004928F3 call [0x009221CC]
        c.esp = c.esp + 0x1Cu;  // 004928F9 add esp, 0x1C
        ua = c.eax; ub = 0xFFFFFFFFu;
        W32(c.esp + 0x18u, c.eax);  // 004928FF mov [esp+0x18], eax
        if (ua == ub) {  // 00492903 jnz 0x0049290D
            W32(c.esp + 0x18u, 0x0u);  // 00492905 mov dword ptr [esp+0x18], 0x00
        }
        if (c.esi >= R32(c.esp + 0x24u)) {  // 00492911 jb 0x0049292C
            c.edx = c.esi + 0x4u;  // 00492913 lea edx, [esi+0x04]
            Push(c, c.edx);  // 00492916 push edx
            c.eax = c.esi + 0x1u;  // 00492917 lea eax, [esi+0x01]
            Push(c, c.eax);  // 0049291A push eax
            c.ecx = c.esp + 0x24u;  // 0049291B lea ecx, [esp+0x24]
            CallAt(c, 0x00015A90, 0x00492924);  // 0049291F call 0x00015A90
            c.ebp = R32(c.esp + 0x1Cu);  // 00492924 mov ebp, [esp+0x1C]
            c.edi = c.ebp + c.esi * 4;  // 00492928 lea edi, [ebp+esi*4]
        }
        c.edi = R32(c.edi);  // 0049292C mov edi, [edi]
        c.ecx = c.esp + 0x18u;  // 0049292E lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00492932 push ecx
        Push(c, c.edi);  // 00492933 push edi
        CallAt(c, R32(0x922688u), 0x0049293A);  // 00492934 call [0x00922688]
        c.esp = c.esp + 0x8u;  // 0049293A add esp, 0x08
        c.ecx = c.esp + 0x10u;  // 0049293D lea ecx, [esp+0x10]
        W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00492941 mov byte ptr [esp+0x3C], bl
        CallAt(c, 0x0011D640, 0x0049294A);  // 00492945 call 0x0011D640
        c.ecx = c.esp + 0x14u;  // 0049294A lea ecx, [esp+0x14]
        W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 0049294E mov byte ptr [esp+0x3C], 0x01
        CallAt(c, 0x0011D640, 0x00492958);  // 00492953 call 0x0011D640
        Push(c, 0x40000000u);  // 00492958 push 0x40000000
        CallAt(c, 0x0011E4F0, 0x00492962);  // 0049295D call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00492962 add esp, 0x04
    }
    c.esi = c.esi + 1u;  // 00492965 inc esi
    c.eax = 0u;  // 00492966 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x4u)) ? 1u : 0u);  // 0049296B setl al
    if (c.eax != 0) goto loc_00492851;  // 00492970 jnz 0x00492851
    ua = c.ebp;
    W8(c.esp + 0x3Cu, uint8_t((c.eax & 0xFF)));  // 00492978 mov byte ptr [esp+0x3C], al
    if (ua != 0) {  // 0049297C jz 0x00492987
        Push(c, c.ebp);  // 0049297E push ebp
        CallAt(c, 0x002F5E10, 0x00492984);  // 0049297F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00492984 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x28u);  // 00492987 mov eax, [esp+0x28]
    ua = c.eax;
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 0049298D mov dword ptr [esp+0x3C], 0xFFFFFFFF
    if (ua != 0) {  // 00492995 jz 0x004929A0
        Push(c, c.eax);  // 00492997 push eax
        CallAt(c, 0x002F5E10, 0x0049299D);  // 00492998 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0049299D add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x34u);  // 004929A0 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 004929A4 pop edi
    c.esi = Pop(c);  // 004929A5 pop esi
    c.ebp = Pop(c);  // 004929A6 pop ebp
    W32(c.fs_base, c.ecx);  // 004929A7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004929AE pop ebx
    c.esp = c.esp + 0x30u;  // 004929AF add esp, 0x30
    return Ret(c);  // 004929B2 ret
}

// BroLvl_oran_HangarDismountHawkins_WaitLoop_49CAC0 (0049CAC0): the texts tag_driver, targetname, hanger_dismount_hawkins; calls Scr_Wait, ScriptString_FromText, ScriptString_Release, ScrHandle_GetString2C40, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, Scr_WaitTill, BroLvl_oran_HawkinsYellin_RunOnLoop_478EA0; the script interface's 0x9224F4, 0x922620, 0x92261C, 0x9224C0, 0x92250C, 0x922BA0, 0x922B20, 0x922DF4, 0x9221CC, 0x922688; a loop; an SEH frame
void BroLvl_oran_HangarDismountHawkins_WaitLoop_49CAC0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0049CAC0 push 0xFFFFFFFF
    Push(c, 0x341F4Bu);  // 0049CAC2 push 0x341F4B
    c.eax = R32(c.fs_base);  // 0049CAC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0049CACD push eax
    W32(c.fs_base, c.esp);  // 0049CACE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x64u;  // 0049CAD5 sub esp, 0x64
    Push(c, c.ebx);  // 0049CAD8 push ebx
    Push(c, c.ebp);  // 0049CAD9 push ebp
    Push(c, c.esi);  // 0049CADA push esi
    Push(c, c.edi);  // 0049CADB push edi
    Push(c, 0x40000000u);  // 0049CADC push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0049CAE6);  // 0049CAE1 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0049CAE6 add esp, 0x04
    Push(c, 0x7F5C28u);  // 0049CAE9 push 0x7F5C28
    c.ecx = c.esp + 0x14u;  // 0049CAEE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0049CAF7);  // 0049CAF2 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0049CAF7 xorps xmm0, xmm0
    c.eax = R32(0x921D04u);  // 0049CAFA mov eax, [0x00921D04]
    c.esi = R32(c.esp + 0x88u);  // 0049CAFF mov esi, [esp+0x88]
    c.ebp = 0u;  // 0049CB06 xor ebp, ebp
    Push(c, c.ebp);  // 0049CB08 push ebp
    c.ecx = c.esp + 0x54u;  // 0049CB09 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 0049CB0D push ecx
    c.edx = c.esp + 0x4Cu;  // 0049CB0E lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0049CB12 push edx
    c.ecx = c.esp + 0x1Cu;  // 0049CB13 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049CB17 push ecx
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0049CB18 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0049CB1E movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0049CB24 movss [esp+0x68], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0049CB2A movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0049CB30 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0049CB36 movss [esp+0x5C], xmm0
    c.eax = R32(c.eax + 0x85Cu);  // 0049CB3C mov eax, [eax+0x85C]
    Push(c, c.esi);  // 0049CB42 push esi
    Push(c, c.eax);  // 0049CB43 push eax
    W32(c.esp + 0x94u, c.ebp);  // 0049CB44 mov [esp+0x94], ebp
    CallAt(c, R32(0x9224F4u), 0x0049CB51);  // 0049CB4B call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 0049CB51 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 0049CB54 lea ecx, [esp+0x10]
    W32(c.esp + 0x7Cu, 0xFFFFFFFFu);  // 0049CB58 mov dword ptr [esp+0x7C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0049CB65);  // 0049CB60 call 0x0011D640
    W32(c.esp + 0x28u, 0xA2FB0086u);  // 0049CB65 mov dword ptr [esp+0x28], 0xA2FB0086
    c.ebx = 0x54E3B2B6u;  // 0049CB6D mov ebx, 0x54E3B2B6
loc_0049CB72:
    Push(c, 0x7F5C28u);  // 0049CB72 push 0x7F5C28
    c.ecx = c.esp + 0x1Cu;  // 0049CB77 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0049CB80);  // 0049CB7B call 0x0011EB50
    Push(c, 0x7F5C28u);  // 0049CB80 push 0x7F5C28
    c.ecx = c.esp + 0x18u;  // 0049CB85 lea ecx, [esp+0x18]
    W32(c.esp + 0x80u, 0x1u);  // 0049CB89 mov dword ptr [esp+0x80], 0x01
    CallAt(c, 0x0011EB50, 0x0049CB99);  // 0049CB94 call 0x0011EB50
    c.ecx = R32(0x921D04u);  // 0049CB99 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x2Cu;  // 0049CB9F lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0049CBA3 push edx
    c.ecx = c.ecx + 0x85Cu;  // 0049CBA4 add ecx, 0x85C
    W8(c.esp + 0x80u, uint8_t(0x2u));  // 0049CBAA mov byte ptr [esp+0x80], 0x02
    CallAt(c, 0x0011A170, 0x0049CBB7);  // 0049CBB2 call 0x0011A170
    Push(c, c.eax);  // 0049CBB7 push eax
    c.eax = c.esp + 0x34u;  // 0049CBB8 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0049CBBC push eax
    W8(c.esp + 0x84u, uint8_t(0x3u));  // 0049CBBD mov byte ptr [esp+0x84], 0x03
    CallAt(c, 0x0011D8B0, 0x0049CBCA);  // 0049CBC5 call 0x0011D8B0
    c.ecx = R32(0x921D04u);  // 0049CBCA mov ecx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0049CBD0 add esp, 0x08
    Push(c, c.eax);  // 0049CBD3 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049CBD4 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0049CBDF);  // 0049CBDA call 0x004641E0
    c.ecx = c.esp + 0x28u;  // 0049CBDF lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0049CBE3 push ecx
    c.edi = c.eax;  // 0049CBE4 mov edi, eax
    c.edx = c.esp + 0x14u;  // 0049CBE6 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0049CBEA push edx
    c.ecx = c.edi;  // 0049CBEB mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x0049CBF2);  // 0049CBED call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0049CBF2 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 0049CBF5 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 0049CBFB jnz 0x0049CC24
        c.eax = c.esp + 0x20u;  // 0049CBFD lea eax, [esp+0x20]
        Push(c, c.eax);  // 0049CC01 push eax
        c.ecx = c.esp + 0x40u;  // 0049CC02 lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 0049CC06 push ecx
        c.ecx = c.edi;  // 0049CC07 mov ecx, edi
        W32(c.esp + 0x28u, 0xA2FB0086u);  // 0049CC09 mov dword ptr [esp+0x28], 0xA2FB0086
        W32(c.esp + 0x2Cu, 0x0u);  // 0049CC11 mov dword ptr [esp+0x2C], 0x00
        CallAt(c, 0x004608A0, 0x0049CC1E);  // 0049CC19 call 0x004608A0
        c.eax = R32(c.eax);  // 0049CC1E mov eax, [eax]
        W32(c.esp + 0x10u, c.eax);  // 0049CC20 mov [esp+0x10], eax
    }
    c.edi = R32(c.eax + 0xCu);  // 0049CC24 mov edi, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 0049CC27 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x18u;  // 0049CC2F lea edx, [esp+0x18]
    Push(c, c.edx);  // 0049CC33 push edx
    c.eax = c.esp + 0x48u;  // 0049CC34 lea eax, [esp+0x48]
    Push(c, c.eax);  // 0049CC38 push eax
    Push(c, c.esi);  // 0049CC39 push esi
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0049CC3A movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0049CC40 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0049CC46 movss [esp+0x58], xmm0
    CallAt(c, R32(0x922620u), 0x0049CC52);  // 0049CC4C call [0x00922620]
    c.ecx = R32(c.esp + 0x50u);  // 0049CC52 mov ecx, [esp+0x50]
    c.edx = R32(c.esp + 0x54u);  // 0049CC56 mov edx, [esp+0x54]
    LoadSS(c, 0, R32(0x922EB8u));  // 0049CC5A movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x58u);  // 0049CC62 mov eax, [esp+0x58]
    W32(c.esp + 0x68u, c.ecx);  // 0049CC66 mov [esp+0x68], ecx
    c.ecx = c.esp + 0x20u;  // 0049CC6A lea ecx, [esp+0x20]
    W32(c.esp + 0x6Cu, c.edx);  // 0049CC6E mov [esp+0x6C], edx
    Push(c, c.ecx);  // 0049CC72 push ecx
    c.edx = c.esp + 0x60u;  // 0049CC73 lea edx, [esp+0x60]
    Push(c, c.edx);  // 0049CC77 push edx
    Push(c, c.esi);  // 0049CC78 push esi
    W32(c.esp + 0x7Cu, c.eax);  // 0049CC79 mov [esp+0x7C], eax
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0049CC7D movss [esp+0x68], xmm0
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0049CC83 movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 0049CC89 movss [esp+0x70], xmm0
    CallAt(c, R32(0x92261Cu), 0x0049CC95);  // 0049CC8F call [0x0092261C]
    c.ecx = R32(c.esp + 0x6Cu);  // 0049CC95 mov ecx, [esp+0x6C]
    c.edx = R32(c.esp + 0x70u);  // 0049CC99 mov edx, [esp+0x70]
    c.eax = R32(c.esp + 0x68u);  // 0049CC9D mov eax, [esp+0x68]
    W32(c.esp + 0x84u, c.ecx);  // 0049CCA1 mov [esp+0x84], ecx
    Push(c, c.edi);  // 0049CCA8 push edi
    W32(c.esp + 0x8Cu, c.edx);  // 0049CCA9 mov [esp+0x8C], edx
    c.ecx = c.esp + 0x78u;  // 0049CCB0 lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 0049CCB4 push ecx
    W32(c.esp + 0x88u, c.eax);  // 0049CCB5 mov [esp+0x88], eax
    c.eax = R32(0x921D04u);  // 0049CCBC mov eax, [0x00921D04]
    c.eax = R32(c.eax + 0x85Cu);  // 0049CCC1 mov eax, [eax+0x85C]
    c.edx = c.esp + 0x88u;  // 0049CCC7 lea edx, [esp+0x88]
    Push(c, c.edx);  // 0049CCCE push edx
    Push(c, 0x54E3B2B6u);  // 0049CCCF push 0x54E3B2B6
    Push(c, c.eax);  // 0049CCD4 push eax
    CallAt(c, R32(0x9224C0u), 0x0049CCDB);  // 0049CCD5 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 0049CCDB add esp, 0x2C
    c.ecx = c.esp + 0x2Cu;  // 0049CCDE lea ecx, [esp+0x2C]
    W8(c.esp + 0x7Cu, uint8_t(0x2u));  // 0049CCE2 mov byte ptr [esp+0x7C], 0x02
    CallAt(c, 0x0011D640, 0x0049CCEC);  // 0049CCE7 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0049CCEC lea ecx, [esp+0x14]
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 0049CCF0 mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x0049CCFA);  // 0049CCF5 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0049CCFA lea ecx, [esp+0x18]
    W32(c.esp + 0x7Cu, 0xFFFFFFFFu);  // 0049CCFE mov dword ptr [esp+0x7C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0049CD0B);  // 0049CD06 call 0x0011D640
    Push(c, c.ebx);  // 0049CD0B push ebx
    Push(c, c.ecx);  // 0049CD0C push ecx
    c.ecx = R32(0x921D04u);  // 0049CD0D mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x85Cu);  // 0049CD13 mov edx, [ecx+0x85C]
    c.eax = c.esp;  // 0049CD19 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0049CD1B mov [esp+0x40], esp
    W32(c.eax, c.edx);  // 0049CD1F mov [eax], edx
    CallAt(c, 0x0011E570, 0x0049CD26);  // 0049CD21 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0049CD26 add esp, 0x08
    c.ebp = c.ebp + 1u;  // 0049CD29 inc ebp
    c.eax = 0u;  // 0049CD2A xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) < int32_t(0x4u)) ? 1u : 0u);  // 0049CD2F setl al
    if (c.eax != 0) goto loc_0049CB72;  // 0049CD34 jnz 0x0049CB72
    Push(c, 0x7F5C28u);  // 0049CD3A push 0x7F5C28
    c.ecx = c.esp + 0x18u;  // 0049CD3F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0049CD48);  // 0049CD43 call 0x0011EB50
    Push(c, 0x7F5C28u);  // 0049CD48 push 0x7F5C28
    c.ecx = c.esp + 0x1Cu;  // 0049CD4D lea ecx, [esp+0x1C]
    W32(c.esp + 0x80u, 0x4u);  // 0049CD51 mov dword ptr [esp+0x80], 0x04
    CallAt(c, 0x0011EB50, 0x0049CD61);  // 0049CD5C call 0x0011EB50
    c.ecx = R32(0x921D04u);  // 0049CD61 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x10u;  // 0049CD67 lea eax, [esp+0x10]
    SetLow8(c.ebx, 0x5u);  // 0049CD6B mov bl, 0x05
    Push(c, c.eax);  // 0049CD6D push eax
    c.ecx = c.ecx + 0x85Cu;  // 0049CD6E add ecx, 0x85C
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 0049CD74 mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011A170, 0x0049CD80);  // 0049CD7B call 0x0011A170
    Push(c, c.eax);  // 0049CD80 push eax
    c.ecx = c.esp + 0x3Cu;  // 0049CD81 lea ecx, [esp+0x3C]
    c.ebp = 0xB18C7645u;  // 0049CD85 mov ebp, 0xB18C7645
    Push(c, c.ecx);  // 0049CD8A push ecx
    W8(c.esp + 0x84u, uint8_t(0x6u));  // 0049CD8B mov byte ptr [esp+0x84], 0x06
    W32(c.esp + 0x34u, c.ebp);  // 0049CD93 mov [esp+0x34], ebp
    CallAt(c, 0x0011D8B0, 0x0049CD9C);  // 0049CD97 call 0x0011D8B0
    c.ecx = R32(0x921D04u);  // 0049CD9C mov ecx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0049CDA2 add esp, 0x08
    Push(c, c.eax);  // 0049CDA5 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049CDA6 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0049CDB1);  // 0049CDAC call 0x004641E0
    c.edi = c.eax;  // 0049CDB1 mov edi, eax
    c.edx = c.esp + 0x2Cu;  // 0049CDB3 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0049CDB7 push edx
    c.eax = c.esp + 0x2Cu;  // 0049CDB8 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0049CDBC push eax
    c.ecx = c.edi;  // 0049CDBD mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x0049CDC4);  // 0049CDBF call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0049CDC4 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x28u);  // 0049CDC7 mov eax, [esp+0x28]
    if (c.eax == c.ecx) {  // 0049CDCD jnz 0x0049CDEE
        c.ecx = c.esp + 0x30u;  // 0049CDCF lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 0049CDD3 push ecx
        W32(c.esp + 0x34u, c.ebp);  // 0049CDD4 mov [esp+0x34], ebp
        c.edx = c.esp + 0x40u;  // 0049CDD8 lea edx, [esp+0x40]
        c.ebp = 0u;  // 0049CDDC xor ebp, ebp
        Push(c, c.edx);  // 0049CDDE push edx
        c.ecx = c.edi;  // 0049CDDF mov ecx, edi
        W32(c.esp + 0x3Cu, c.ebp);  // 0049CDE1 mov [esp+0x3C], ebp
        CallAt(c, 0x004608A0, 0x0049CDEA);  // 0049CDE5 call 0x004608A0
        c.eax = R32(c.eax);  // 0049CDEA mov eax, [eax]
        goto loc_0049CDF0;  // 0049CDEC jmp 0x0049CDF0
    }
    c.ebp = 0u;  // 0049CDEE xor ebp, ebp
loc_0049CDF0:
    c.edi = R32(c.eax + 0xCu);  // 0049CDF0 mov edi, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 0049CDF3 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x14u;  // 0049CDFB lea eax, [esp+0x14]
    Push(c, c.eax);  // 0049CDFF push eax
    c.ecx = c.esp + 0x54u;  // 0049CE00 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 0049CE04 push ecx
    Push(c, c.esi);  // 0049CE05 push esi
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0049CE06 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0049CE0C movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0049CE12 movss [esp+0x64], xmm0
    CallAt(c, R32(0x922620u), 0x0049CE1E);  // 0049CE18 call [0x00922620]
    c.edx = R32(c.esp + 0x5Cu);  // 0049CE1E mov edx, [esp+0x5C]
    c.eax = R32(c.esp + 0x60u);  // 0049CE22 mov eax, [esp+0x60]
    LoadSS(c, 0, R32(0x922EB8u));  // 0049CE26 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x64u);  // 0049CE2E mov ecx, [esp+0x64]
    W32(c.esp + 0x74u, c.edx);  // 0049CE32 mov [esp+0x74], edx
    c.edx = c.esp + 0x24u;  // 0049CE36 lea edx, [esp+0x24]
    W32(c.esp + 0x78u, c.eax);  // 0049CE3A mov [esp+0x78], eax
    Push(c, c.edx);  // 0049CE3E push edx
    c.eax = c.esp + 0x54u;  // 0049CE3F lea eax, [esp+0x54]
    Push(c, c.eax);  // 0049CE43 push eax
    Push(c, c.esi);  // 0049CE44 push esi
    W32(c.esp + 0x88u, c.ecx);  // 0049CE45 mov [esp+0x88], ecx
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0049CE4C movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0049CE52 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0049CE58 movss [esp+0x64], xmm0
    CallAt(c, R32(0x92261Cu), 0x0049CE64);  // 0049CE5E call [0x0092261C]
    c.ecx = R32(c.esp + 0x5Cu);  // 0049CE64 mov ecx, [esp+0x5C]
    c.edx = R32(c.esp + 0x60u);  // 0049CE68 mov edx, [esp+0x60]
    c.eax = R32(c.esp + 0x64u);  // 0049CE6C mov eax, [esp+0x64]
    W32(c.esp + 0x74u, c.ecx);  // 0049CE70 mov [esp+0x74], ecx
    c.ecx = R32(0x921D04u);  // 0049CE74 mov ecx, [0x00921D04]
    W32(c.esp + 0x78u, c.edx);  // 0049CE7A mov [esp+0x78], edx
    Push(c, c.edi);  // 0049CE7E push edi
    W32(c.esp + 0x80u, c.eax);  // 0049CE7F mov [esp+0x80], eax
    c.eax = R32(c.ecx + 0x85Cu);  // 0049CE86 mov eax, [ecx+0x85C]
    c.edx = c.esp + 0x84u;  // 0049CE8C lea edx, [esp+0x84]
    Push(c, c.edx);  // 0049CE93 push edx
    c.ecx = c.esp + 0x7Cu;  // 0049CE94 lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 0049CE98 push ecx
    Push(c, 0x54E3B2B6u);  // 0049CE99 push 0x54E3B2B6
    Push(c, c.eax);  // 0049CE9E push eax
    CallAt(c, R32(0x9224C0u), 0x0049CEA5);  // 0049CE9F call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 0049CEA5 add esp, 0x2C
    c.ecx = c.esp + 0x10u;  // 0049CEA8 lea ecx, [esp+0x10]
    W8(c.esp + 0x7Cu, uint8_t((c.ebx & 0xFF)));  // 0049CEAC mov byte ptr [esp+0x7C], bl
    CallAt(c, 0x0011D640, 0x0049CEB5);  // 0049CEB0 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0049CEB5 lea ecx, [esp+0x18]
    W8(c.esp + 0x7Cu, uint8_t(0x4u));  // 0049CEB9 mov byte ptr [esp+0x7C], 0x04
    CallAt(c, 0x0011D640, 0x0049CEC3);  // 0049CEBE call 0x0011D640
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 0049CEC3 or ebx, 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 0049CEC6 lea ecx, [esp+0x14]
    W32(c.esp + 0x7Cu, c.ebx);  // 0049CECA mov [esp+0x7C], ebx
    CallAt(c, 0x0011D640, 0x0049CED3);  // 0049CECE call 0x0011D640
    c.edx = R32(0x921D04u);  // 0049CED3 mov edx, [0x00921D04]
    c.eax = 0x54E3B2B6u;  // 0049CED9 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0049CEDE push eax
    Push(c, c.ecx);  // 0049CEDF push ecx
    c.ecx = R32(c.edx + 0x85Cu);  // 0049CEE0 mov ecx, [edx+0x85C]
    c.eax = c.esp;  // 0049CEE6 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0049CEE8 mov [esp+0x40], esp
    W32(c.eax, c.ecx);  // 0049CEEC mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0049CEF3);  // 0049CEEE call 0x0011E570
    c.edx = R32(0x921D04u);  // 0049CEF3 mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x85Cu);  // 0049CEF9 mov eax, [edx+0x85C]
    Push(c, c.eax);  // 0049CEFF push eax
    CallAt(c, R32(0x92250Cu), 0x0049CF06);  // 0049CF00 call [0x0092250C]
    c.ecx = R32(0x921D04u);  // 0049CF06 mov ecx, [0x00921D04]
    c.esp = c.esp + 0xCu;  // 0049CF0C add esp, 0x0C
    c.eax = c.esp + 0x18u;  // 0049CF0F lea eax, [esp+0x18]
    Push(c, c.eax);  // 0049CF13 push eax
    c.ecx = c.ecx + 0x85Cu;  // 0049CF14 add ecx, 0x85C
    CallAt(c, 0x0011A170, 0x0049CF1F);  // 0049CF1A call 0x0011A170
    Push(c, c.eax);  // 0049CF1F push eax
    c.ecx = c.esp + 0x3Cu;  // 0049CF20 lea ecx, [esp+0x3C]
    c.edi = 0x9C58F8DAu;  // 0049CF24 mov edi, 0x9C58F8DA
    Push(c, c.ecx);  // 0049CF29 push ecx
    W32(c.esp + 0x84u, 0x7u);  // 0049CF2A mov dword ptr [esp+0x84], 0x07
    W32(c.esp + 0x34u, c.edi);  // 0049CF35 mov [esp+0x34], edi
    CallAt(c, 0x0011D8B0, 0x0049CF3E);  // 0049CF39 call 0x0011D8B0
    c.ecx = R32(0x921D04u);  // 0049CF3E mov ecx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0049CF44 add esp, 0x08
    Push(c, c.eax);  // 0049CF47 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049CF48 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0049CF53);  // 0049CF4E call 0x004641E0
    c.esi = c.eax;  // 0049CF53 mov esi, eax
    c.edx = c.esp + 0x2Cu;  // 0049CF55 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0049CF59 push edx
    c.eax = c.esp + 0x2Cu;  // 0049CF5A lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0049CF5E push eax
    c.ecx = c.esi;  // 0049CF5F mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049CF66);  // 0049CF61 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0049CF66 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x28u);  // 0049CF69 mov eax, [esp+0x28]
    if (c.eax == c.ecx) {  // 0049CF6F jnz 0x0049CF8C
        c.ecx = c.esp + 0x30u;  // 0049CF71 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 0049CF75 push ecx
        c.edx = c.esp + 0x40u;  // 0049CF76 lea edx, [esp+0x40]
        Push(c, c.edx);  // 0049CF7A push edx
        c.ecx = c.esi;  // 0049CF7B mov ecx, esi
        W32(c.esp + 0x38u, c.edi);  // 0049CF7D mov [esp+0x38], edi
        W32(c.esp + 0x3Cu, c.ebp);  // 0049CF81 mov [esp+0x3C], ebp
        CallAt(c, 0x004608A0, 0x0049CF8A);  // 0049CF85 call 0x004608A0
        c.eax = R32(c.eax);  // 0049CF8A mov eax, [eax]
    }
    c.esi = R32(c.eax + 0xCu);  // 0049CF8C mov esi, [eax+0x0C]
    c.eax = R32(0x921D04u);  // 0049CF8F mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x85Cu);  // 0049CF94 mov ecx, [eax+0x85C]
    Push(c, c.ecx);  // 0049CF9A push ecx
    c.edx = c.esp + 0x54u;  // 0049CF9B lea edx, [esp+0x54]
    Push(c, c.edx);  // 0049CF9F push edx
    CallAt(c, R32(0x922BA0u), 0x0049CFA6);  // 0049CFA0 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0049CFA6 mov ecx, [eax]
    W32(c.esp + 0x70u, c.ecx);  // 0049CFA8 mov [esp+0x70], ecx
    c.edx = R32(c.eax + 0x4u);  // 0049CFAC mov edx, [eax+0x04]
    c.ecx = R32(0x921D04u);  // 0049CFAF mov ecx, [0x00921D04]
    W32(c.esp + 0x74u, c.edx);  // 0049CFB5 mov [esp+0x74], edx
    c.eax = R32(c.eax + 0x8u);  // 0049CFB9 mov eax, [eax+0x08]
    W32(c.esp + 0x78u, c.eax);  // 0049CFBC mov [esp+0x78], eax
    c.edx = R32(c.ecx + 0x85Cu);  // 0049CFC0 mov edx, [ecx+0x85C]
    Push(c, c.edx);  // 0049CFC6 push edx
    c.eax = c.esp + 0x50u;  // 0049CFC7 lea eax, [esp+0x50]
    Push(c, c.eax);  // 0049CFCB push eax
    CallAt(c, R32(0x922B20u), 0x0049CFD2);  // 0049CFCC call [0x00922B20]
    c.ecx = R32(c.eax);  // 0049CFD2 mov ecx, [eax]
    W32(c.esp + 0x6Cu, c.ecx);  // 0049CFD4 mov [esp+0x6C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0049CFD8 mov edx, [eax+0x04]
    c.ecx = R32(0x921D04u);  // 0049CFDB mov ecx, [0x00921D04]
    W32(c.esp + 0x70u, c.edx);  // 0049CFE1 mov [esp+0x70], edx
    c.eax = R32(c.eax + 0x8u);  // 0049CFE5 mov eax, [eax+0x08]
    Push(c, c.esi);  // 0049CFE8 push esi
    W32(c.esp + 0x78u, c.eax);  // 0049CFE9 mov [esp+0x78], eax
    c.eax = R32(c.ecx + 0x85Cu);  // 0049CFED mov eax, [ecx+0x85C]
    c.edx = c.esp + 0x7Cu;  // 0049CFF3 lea edx, [esp+0x7C]
    Push(c, c.edx);  // 0049CFF7 push edx
    c.ecx = c.esp + 0x74u;  // 0049CFF8 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 0049CFFC push ecx
    Push(c, 0x54E3B2B6u);  // 0049CFFD push 0x54E3B2B6
    Push(c, c.eax);  // 0049D002 push eax
    CallAt(c, R32(0x9224C0u), 0x0049D009);  // 0049D003 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0049D009 add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 0049D00C lea ecx, [esp+0x18]
    W32(c.esp + 0x7Cu, c.ebx);  // 0049D010 mov [esp+0x7C], ebx
    CallAt(c, 0x0011D640, 0x0049D019);  // 0049D014 call 0x0011D640
    c.edx = R32(0x921D04u);  // 0049D019 mov edx, [0x00921D04]
    c.eax = 0x54E3B2B6u;  // 0049D01F mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0049D024 push eax
    Push(c, c.ecx);  // 0049D025 push ecx
    c.ecx = R32(c.edx + 0x85Cu);  // 0049D026 mov ecx, [edx+0x85C]
    c.eax = c.esp;  // 0049D02C mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0049D02E mov [esp+0x40], esp
    W32(c.eax, c.ecx);  // 0049D032 mov [eax], ecx
    CallAt(c, 0x00478EA0, 0x0049D039);  // 0049D034 call 0x00478EA0
    c.edx = R32(0x921D04u);  // 0049D039 mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x85Cu);  // 0049D03F mov eax, [edx+0x85C]
    Push(c, 0x41800000u);  // 0049D045 push 0x41800000
    Push(c, c.eax);  // 0049D04A push eax
    CallAt(c, R32(0x922DF4u), 0x0049D051);  // 0049D04B call [0x00922DF4]
    c.esp = c.esp + 0x10u;  // 0049D051 add esp, 0x10
    Push(c, 0x82DDA8u);  // 0049D054 push 0x82DDA8
    c.ecx = c.esp + 0x2Cu;  // 0049D059 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0049D062);  // 0049D05D call 0x0011EB50
    Push(c, 0x7FB890u);  // 0049D062 push 0x7FB890
    c.ecx = c.esp + 0x24u;  // 0049D067 lea ecx, [esp+0x24]
    W32(c.esp + 0x80u, 0x8u);  // 0049D06B mov dword ptr [esp+0x80], 0x08
    CallAt(c, 0x0011EB50, 0x0049D07B);  // 0049D076 call 0x0011EB50
    Push(c, c.ebp);  // 0049D07B push ebp
    Push(c, c.ebp);  // 0049D07C push ebp
    c.ecx = c.esp + 0x30u;  // 0049D07D lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0049D081 push ecx
    c.edx = c.esp + 0x2Cu;  // 0049D082 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0049D086 push edx
    W8(c.esp + 0x8Cu, uint8_t(0x9u));  // 0049D087 mov byte ptr [esp+0x8C], 0x09
    CallAt(c, R32(0x9221CCu), 0x0049D095);  // 0049D08F call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0049D095 add esp, 0x10
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, c.eax);  // 0049D09A mov [esp+0x1C], eax
    if (ua == ub) {  // 0049D09E jnz 0x0049D0A4
        W32(c.esp + 0x1Cu, c.ebp);  // 0049D0A0 mov [esp+0x1C], ebp
    }
    c.eax = R32(0x921D04u);  // 0049D0A4 mov eax, [0x00921D04]
    c.eax = R32(c.eax + 0x85Cu);  // 0049D0A9 mov eax, [eax+0x85C]
    c.ecx = c.esp + 0x1Cu;  // 0049D0AF lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049D0B3 push ecx
    Push(c, c.eax);  // 0049D0B4 push eax
    CallAt(c, R32(0x922688u), 0x0049D0BB);  // 0049D0B5 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0049D0BB add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 0049D0BE lea ecx, [esp+0x20]
    W8(c.esp + 0x7Cu, uint8_t(0x8u));  // 0049D0C2 mov byte ptr [esp+0x7C], 0x08
    CallAt(c, 0x0011D640, 0x0049D0CC);  // 0049D0C7 call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 0049D0CC lea ecx, [esp+0x28]
    W32(c.esp + 0x7Cu, c.ebx);  // 0049D0D0 mov [esp+0x7C], ebx
    CallAt(c, 0x0011D640, 0x0049D0D9);  // 0049D0D4 call 0x0011D640
    c.ecx = R32(c.esp + 0x74u);  // 0049D0D9 mov ecx, [esp+0x74]
    c.edi = Pop(c);  // 0049D0DD pop edi
    c.esi = Pop(c);  // 0049D0DE pop esi
    c.ebp = Pop(c);  // 0049D0DF pop ebp
    W32(c.fs_base, c.ecx);  // 0049D0E0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0049D0E7 pop ebx
    c.esp = c.esp + 0x70u;  // 0049D0E8 add esp, 0x70
    return Ret(c);  // 0049D0EB ret
}

// BroLvl_oran_Event1Convoy_WaitTill_4A3490 (004A3490): the texts event1, ORA_E01_L, ORA_E01_R, convoy1, drone_gunner; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, BroLvl_oran_FindVehicleByTargetname, BroLvl_oran_AttachConvoyPassengers, ScriptString_Copy, ScrHandle_GetString2C40, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120, Scr_CallThread_ent_hash_ORAN_4B09E0; the script interface's 0x922A30, 0x9221E8, 0x922928, 0x92216C, 0x9221EC, 0x922828, 0x922824, 0x922A34, 0x922C44, 0x9225F0, 0x9221A4; an SEH frame
void BroLvl_oran_Event1Convoy_WaitTill_4A3490(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004A3490 push 0xFFFFFFFF
    Push(c, 0x3424E5u);  // 004A3492 push 0x3424E5
    c.eax = R32(c.fs_base);  // 004A3497 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004A349D push eax
    W32(c.fs_base, c.esp);  // 004A349E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 004A34A5 sub esp, 0x0C
    Push(c, c.ebx);  // 004A34A8 push ebx
    Push(c, c.ebp);  // 004A34A9 push ebp
    Push(c, c.esi);  // 004A34AA push esi
    Push(c, c.edi);  // 004A34AB push edi
    Push(c, 0x7FC0E4u);  // 004A34AC push 0x7FC0E4
    c.ecx = c.esp + 0x14u;  // 004A34B1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A34BA);  // 004A34B5 call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 004A34BA mov eax, [esp+0x10]
    ua = c.eax;
    W32(c.esp + 0x24u, 0x0u);  // 004A34C0 mov dword ptr [esp+0x24], 0x00
    if (ua != 0) {  // 004A34C8 jz 0x004A34CF
        c.eax = c.eax + 0x6u;  // 004A34CA add eax, 0x06
        goto loc_004A34D1;  // 004A34CD jmp 0x004A34D1
    }
    c.eax = 0u;  // 004A34CF xor eax, eax
loc_004A34D1:
    Push(c, 0x0u);  // 004A34D1 push 0x00
    Push(c, 0x3F000000u);  // 004A34D3 push 0x3F000000
    Push(c, 0x0u);  // 004A34D8 push 0x00
    Push(c, 0x97CFBFFBu);  // 004A34DA push 0x97CFBFFB
    Push(c, c.eax);  // 004A34DF push eax
    CallAt(c, R32(0x922A30u), 0x004A34E6);  // 004A34E0 call [0x00922A30]
    c.edi = c.edi | 0xFFFFFFFFu;  // 004A34E6 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 004A34E9 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004A34EC lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.eax);  // 004A34F0 mov [esp+0x14], eax
    W32(c.esp + 0x24u, c.edi);  // 004A34F4 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x004A34FD);  // 004A34F8 call 0x0011D640
    c.ecx = R32(0x921D04u);  // 004A34FD mov ecx, [0x00921D04]
    if (c.ecx != 0) {  // 004A3505 jz 0x004A350C
        c.ecx = c.ecx + 0x4u;  // 004A3507 add ecx, 0x04
        goto loc_004A350E;  // 004A350A jmp 0x004A350E
    }
    c.ecx = 0u;  // 004A350C xor ecx, ecx
loc_004A350E:
    c.eax = 0x97CFBFFBu;  // 004A350E mov eax, 0x97CFBFFB
    Push(c, c.eax);  // 004A3513 push eax
    Push(c, c.ecx);  // 004A3514 push ecx
    c.ecx = R32(c.ecx);  // 004A3515 mov ecx, [ecx]
    c.eax = c.esp;  // 004A3517 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004A3519 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 004A351D mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004A3524);  // 004A351F call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004A3524 add esp, 0x08
    Push(c, 0x7FC0D8u);  // 004A3527 push 0x7FC0D8
    c.ecx = c.esp + 0x14u;  // 004A352C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A3535);  // 004A3530 call 0x0011EB50
    c.edx = R32(0x921D04u);  // 004A3535 mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x850u);  // 004A353B mov eax, [edx+0x850]
    Push(c, 0x0u);  // 004A3541 push 0x00
    Push(c, 0xAC6B7235u);  // 004A3543 push 0xAC6B7235
    c.ecx = c.esp + 0x18u;  // 004A3548 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004A354C push ecx
    Push(c, c.eax);  // 004A354D push eax
    W32(c.esp + 0x34u, 0x1u);  // 004A354E mov dword ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221E8u), 0x004A355C);  // 004A3556 call [0x009221E8]
    c.esp = c.esp + 0x10u;  // 004A355C add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004A355F lea ecx, [esp+0x10]
    c.esi = c.eax;  // 004A3563 mov esi, eax
    W32(c.esp + 0x24u, c.edi);  // 004A3565 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x004A356E);  // 004A3569 call 0x0011D640
    c.edx = R32(0x921D04u);  // 004A356E mov edx, [0x00921D04]
    c.eax = 0xAC6B7235u;  // 004A3574 mov eax, 0xAC6B7235
    Push(c, c.eax);  // 004A3579 push eax
    Push(c, c.ecx);  // 004A357A push ecx
    c.ecx = R32(c.edx + 0x850u);  // 004A357B mov ecx, [edx+0x850]
    c.eax = c.esp;  // 004A3581 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004A3583 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 004A3587 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004A358E);  // 004A3589 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004A358E add esp, 0x08
    Push(c, 0x7FC0CCu);  // 004A3591 push 0x7FC0CC
    c.ecx = c.esp + 0x14u;  // 004A3596 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A359F);  // 004A359A call 0x0011EB50
    c.edx = R32(0x921D04u);  // 004A359F mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x9BCu);  // 004A35A5 mov eax, [edx+0x9BC]
    Push(c, 0x0u);  // 004A35AB push 0x00
    Push(c, 0xAC6B7236u);  // 004A35AD push 0xAC6B7236
    c.ecx = c.esp + 0x18u;  // 004A35B2 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004A35B6 push ecx
    Push(c, c.eax);  // 004A35B7 push eax
    W32(c.esp + 0x34u, 0x2u);  // 004A35B8 mov dword ptr [esp+0x34], 0x02
    CallAt(c, R32(0x9221E8u), 0x004A35C6);  // 004A35C0 call [0x009221E8]
    c.esp = c.esp + 0x10u;  // 004A35C6 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004A35C9 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 004A35CD mov ebp, eax
    W32(c.esp + 0x24u, c.edi);  // 004A35CF mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x004A35D8);  // 004A35D3 call 0x0011D640
    c.edx = R32(0x921D04u);  // 004A35D8 mov edx, [0x00921D04]
    c.eax = 0xAC6B7236u;  // 004A35DE mov eax, 0xAC6B7236
    Push(c, c.eax);  // 004A35E3 push eax
    Push(c, c.ecx);  // 004A35E4 push ecx
    c.ecx = R32(c.edx + 0x9BCu);  // 004A35E5 mov ecx, [edx+0x9BC]
    c.eax = c.esp;  // 004A35EB mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004A35ED mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 004A35F1 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004A35F8);  // 004A35F3 call 0x0011E570
    c.eax = R32(0x921D04u);  // 004A35F8 mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 004A35FD add esp, 0x08
    if (c.eax != 0) {  // 004A3602 jz 0x004A3609
        c.eax = c.eax + 0x4u;  // 004A3604 add eax, 0x04
        goto loc_004A360B;  // 004A3607 jmp 0x004A360B
    }
    c.eax = 0u;  // 004A3609 xor eax, eax
loc_004A360B:
    c.ebx = R32(c.eax);  // 004A360B mov ebx, [eax]
    Push(c, 0xCu);  // 004A360D push 0x0C
    CallAt(c, R32(0x922928u), 0x004A3615);  // 004A360F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004A3615 add esp, 0x04
    if (c.eax != 0) {  // 004A361A jz 0x004A362E
        W32(c.eax, 0x7F5BA0u);  // 004A361C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x46C6B0u);  // 004A3622 mov dword ptr [eax+0x04], 0x46C6B0
        W32(c.eax + 0x8u, c.ebx);  // 004A3629 mov [eax+0x08], ebx
        goto loc_004A3630;  // 004A362C jmp 0x004A3630
    }
    c.eax = 0u;  // 004A362E xor eax, eax
loc_004A3630:
    Push(c, 0x0u);  // 004A3630 push 0x00
    Push(c, c.eax);  // 004A3632 push eax
    Push(c, c.ebx);  // 004A3633 push ebx
    Push(c, 0x0u);  // 004A3634 push 0x00
    Push(c, 0x0u);  // 004A3636 push 0x00
    Push(c, 0x0u);  // 004A3638 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004A3640);  // 004A363A call [0x0092216C]
    c.edx = R32(0x921D04u);  // 004A3640 mov edx, [0x00921D04]
    Push(c, c.esi);  // 004A3646 push esi
    W8(c.edx + 0x260u, uint8_t(0x0u));  // 004A3647 mov byte ptr [edx+0x260], 0x00
    CallAt(c, R32(0x9221ECu), 0x004A3654);  // 004A364E call [0x009221EC]
    Push(c, c.ebp);  // 004A3654 push ebp
    CallAt(c, R32(0x9221ECu), 0x004A365B);  // 004A3655 call [0x009221EC]
    c.eax = R32(0x921D04u);  // 004A365B mov eax, [0x00921D04]
    c.eax = R32(c.eax + 0x7F8u);  // 004A3660 mov eax, [eax+0x7F8]
    Push(c, 0x0u);  // 004A3666 push 0x00
    Push(c, c.eax);  // 004A3668 push eax
    CallAt(c, R32(0x922828u), 0x004A366F);  // 004A3669 call [0x00922828]
    c.ecx = R32(0x921D04u);  // 004A366F mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x7F8u);  // 004A3675 mov eax, [ecx+0x7F8]
    Push(c, 0x0u);  // 004A367B push 0x00
    Push(c, c.eax);  // 004A367D push eax
    CallAt(c, R32(0x922824u), 0x004A3684);  // 004A367E call [0x00922824]
    c.edx = R32(c.esp + 0x44u);  // 004A3684 mov edx, [esp+0x44]
    Push(c, 0xA1817D6Cu);  // 004A3688 push 0xA1817D6C
    Push(c, 0x450F0683u);  // 004A368D push 0x450F0683
    Push(c, c.edx);  // 004A3692 push edx
    CallAt(c, R32(0x922A34u), 0x004A3699);  // 004A3693 call [0x00922A34]
    c.ecx = R32(0x921D04u);  // 004A3699 mov ecx, [0x00921D04]
    c.esp = c.esp + 0x3Cu;  // 004A369F add esp, 0x3C
    if (c.ecx != 0) {  // 004A36A4 jz 0x004A36AB
        c.ecx = c.ecx + 0x4u;  // 004A36A6 add ecx, 0x04
        goto loc_004A36AD;  // 004A36A9 jmp 0x004A36AD
    }
    c.ecx = 0u;  // 004A36AB xor ecx, ecx
loc_004A36AD:
    c.eax = 0xA1817D6Cu;  // 004A36AD mov eax, 0xA1817D6C
    Push(c, c.eax);  // 004A36B2 push eax
    Push(c, c.ecx);  // 004A36B3 push ecx
    c.ecx = R32(c.ecx);  // 004A36B4 mov ecx, [ecx]
    c.eax = c.esp;  // 004A36B6 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A36B8 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 004A36BC mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004A36C3);  // 004A36BE call 0x0011E570
    c.esp = c.esp + 0x4u;  // 004A36C3 add esp, 0x04
    c.ecx = c.esp;  // 004A36C6 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 004A36C8 mov [esp+0x18], esp
    Push(c, 0x7FA470u);  // 004A36CC push 0x7FA470
    CallAt(c, 0x0011EB50, 0x004A36D6);  // 004A36D1 call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 004A36D6 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004A36DA push edx
    CallAt(c, 0x0047CCC0, 0x004A36E0);  // 004A36DB call 0x0047CCC0
    c.ecx = R32(0x921D04u);  // 004A36E0 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x85Cu);  // 004A36E6 mov edx, [ecx+0x85C]
    c.esi = R32(c.esp + 0x1Cu);  // 004A36EC mov esi, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 004A36F0 add esp, 0x04
    c.eax = c.esp;  // 004A36F3 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004A36F5 mov [esp+0x14], esp
    Push(c, c.ecx);  // 004A36F9 push ecx
    W32(c.eax, c.edx);  // 004A36FA mov [eax], edx
    c.eax = c.esp;  // 004A36FC mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004A36FE mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004A3702 mov [eax], esi
    CallAt(c, 0x004A2E10, 0x004A3709);  // 004A3704 call 0x004A2E10
    c.ecx = R32(0x921D04u);  // 004A3709 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x850u);  // 004A370F mov edx, [ecx+0x850]
    c.esp = c.esp + 0x4u;  // 004A3715 add esp, 0x04
    c.eax = c.esp;  // 004A3718 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004A371A mov [esp+0x14], esp
    Push(c, c.ecx);  // 004A371E push ecx
    W32(c.eax, c.edx);  // 004A371F mov [eax], edx
    c.eax = c.esp;  // 004A3721 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004A3723 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004A3727 mov [eax], esi
    CallAt(c, 0x004A2E10, 0x004A372E);  // 004A3729 call 0x004A2E10
    c.ecx = R32(0x921D04u);  // 004A372E mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x84Cu);  // 004A3734 mov edx, [ecx+0x84C]
    c.esp = c.esp + 0x4u;  // 004A373A add esp, 0x04
    c.eax = c.esp;  // 004A373D mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004A373F mov [esp+0x14], esp
    Push(c, c.ecx);  // 004A3743 push ecx
    W32(c.eax, c.edx);  // 004A3744 mov [eax], edx
    c.eax = c.esp;  // 004A3746 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004A3748 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004A374C mov [eax], esi
    CallAt(c, 0x004A2E10, 0x004A3753);  // 004A374E call 0x004A2E10
    c.ecx = R32(0x921D04u);  // 004A3753 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x948u);  // 004A3759 mov edx, [ecx+0x948]
    c.esp = c.esp + 0x4u;  // 004A375F add esp, 0x04
    c.eax = c.esp;  // 004A3762 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004A3764 mov [esp+0x14], esp
    Push(c, c.ecx);  // 004A3768 push ecx
    W32(c.eax, c.edx);  // 004A3769 mov [eax], edx
    c.eax = c.esp;  // 004A376B mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004A376D mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004A3771 mov [eax], esi
    CallAt(c, 0x004A2E10, 0x004A3778);  // 004A3773 call 0x004A2E10
    c.esp = c.esp + 0x8u;  // 004A3778 add esp, 0x08
    Push(c, 0x7FC038u);  // 004A377B push 0x7FC038
    c.ecx = c.esp + 0x14u;  // 004A3780 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A3789);  // 004A3784 call 0x0011EB50
    c.esi = R32(0x921D04u);  // 004A3789 mov esi, [0x00921D04]
    Push(c, c.ecx);  // 004A378F push ecx
    c.eax = c.esp + 0x14u;  // 004A3790 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 004A3794 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A3796 mov [esp+0x1C], esp
    Push(c, c.eax);  // 004A379A push eax
    W32(c.esp + 0x2Cu, 0x3u);  // 004A379B mov dword ptr [esp+0x2C], 0x03
    c.esi = c.esi + 0x9BCu;  // 004A37A3 add esi, 0x9BC
    CallAt(c, 0x0011D5E0, 0x004A37AE);  // 004A37A9 call 0x0011D5E0
    c.ecx = R32(c.esi);  // 004A37AE mov ecx, [esi]
    Push(c, c.ecx);  // 004A37B0 push ecx
    CallAt(c, R32(0x922C44u), 0x004A37B7);  // 004A37B1 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 004A37B7 add esp, 0x08
    W32(c.esp + 0x24u, c.edi);  // 004A37BA mov [esp+0x24], edi
    c.ecx = c.esp + 0x10u;  // 004A37BE lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x004A37C7);  // 004A37C2 call 0x0011D640
    c.ecx = R32(0x921D04u);  // 004A37C7 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x10u;  // 004A37CD lea edx, [esp+0x10]
    Push(c, c.edx);  // 004A37D1 push edx
    c.ecx = c.ecx + 0x9BCu;  // 004A37D2 add ecx, 0x9BC
    CallAt(c, 0x0011A170, 0x004A37DD);  // 004A37D8 call 0x0011A170
    Push(c, c.eax);  // 004A37DD push eax
    c.eax = c.esp + 0x1Cu;  // 004A37DE lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004A37E2 push eax
    W32(c.esp + 0x2Cu, 0x4u);  // 004A37E3 mov dword ptr [esp+0x2C], 0x04
    CallAt(c, 0x0011D8B0, 0x004A37F0);  // 004A37EB call 0x0011D8B0
    c.ecx = R32(0x921D04u);  // 004A37F0 mov ecx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 004A37F6 add esp, 0x08
    Push(c, c.eax);  // 004A37F9 push eax
    c.ecx = c.ecx + 0x238u;  // 004A37FA add ecx, 0x238
    CallAt(c, 0x00461120, 0x004A3805);  // 004A3800 call 0x00461120
    c.ecx = R32(0x921D04u);  // 004A3805 mov ecx, [0x00921D04]
    c.ecx = R32(c.ecx + 0x9BCu);  // 004A380B mov ecx, [ecx+0x9BC]
    Push(c, c.eax);  // 004A3811 push eax
    Push(c, c.ecx);  // 004A3812 push ecx
    CallAt(c, R32(0x9225F0u), 0x004A3819);  // 004A3813 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 004A3819 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004A381C lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.edi);  // 004A3820 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x004A3829);  // 004A3824 call 0x0011D640
    c.edx = c.esp + 0x14u;  // 004A3829 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004A382D push edx
    Push(c, c.ecx);  // 004A382E push ecx
    c.ecx = R32(0x921D04u);  // 004A382F mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x9BCu);  // 004A3835 mov edx, [ecx+0x9BC]
    c.eax = c.esp;  // 004A383B mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004A383D mov [esp+0x20], esp
    Push(c, 0x49AC70u);  // 004A3841 push 0x49AC70
    Push(c, 0x0u);  // 004A3846 push 0x00
    Push(c, 0x0u);  // 004A3848 push 0x00
    Push(c, 0x0u);  // 004A384A push 0x00
    Push(c, 0x0u);  // 004A384C push 0x00
    W32(c.eax, c.edx);  // 004A384E mov [eax], edx
    CallAt(c, 0x004B09E0, 0x004A3855);  // 004A3850 call 0x004B09E0
    c.eax = R32(0x921D04u);  // 004A3855 mov eax, [0x00921D04]
    c.esp = c.esp + 0x1Cu;  // 004A385A add esp, 0x1C
    if (c.eax != 0) {  // 004A385F jz 0x004A3866
        c.eax = c.eax + 0x4u;  // 004A3861 add eax, 0x04
        goto loc_004A3868;  // 004A3864 jmp 0x004A3868
    }
    c.eax = 0u;  // 004A3866 xor eax, eax
loc_004A3868:
    c.eax = R32(c.eax);  // 004A3868 mov eax, [eax]
    c.ecx = 0x450F0683u;  // 004A386A mov ecx, 0x450F0683
    Push(c, c.ecx);  // 004A386F push ecx
    Push(c, c.ecx);  // 004A3870 push ecx
    c.ecx = c.esp;  // 004A3871 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004A3873 mov [esp+0x20], esp
    W32(c.ecx, c.eax);  // 004A3877 mov [ecx], eax
    CallAt(c, 0x0011E570, 0x004A387E);  // 004A3879 call 0x0011E570
    c.eax = R32(0x921D04u);  // 004A387E mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 004A3883 add esp, 0x08
    if (c.eax != 0) {  // 004A3888 jz 0x004A388F
        c.eax = c.eax + 0x4u;  // 004A388A add eax, 0x04
        goto loc_004A3891;  // 004A388D jmp 0x004A3891
    }
    c.eax = 0u;  // 004A388F xor eax, eax
loc_004A3891:
    c.ecx = R32(c.eax);  // 004A3891 mov ecx, [eax]
    Push(c, 0x5932E2F9u);  // 004A3893 push 0x5932E2F9
    Push(c, c.ecx);  // 004A3898 push ecx
    CallAt(c, R32(0x9221A4u), 0x004A389F);  // 004A3899 call [0x009221A4]
    c.eax = R32(0x921D04u);  // 004A389F mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 004A38A4 add esp, 0x08
    if (c.eax != 0) {  // 004A38A9 jz 0x004A38B0
        c.eax = c.eax + 0x4u;  // 004A38AB add eax, 0x04
        goto loc_004A38B2;  // 004A38AE jmp 0x004A38B2
    }
    c.eax = 0u;  // 004A38B0 xor eax, eax
loc_004A38B2:
    c.esi = R32(c.eax);  // 004A38B2 mov esi, [eax]
    Push(c, 0xCu);  // 004A38B4 push 0x0C
    CallAt(c, R32(0x922928u), 0x004A38BC);  // 004A38B6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004A38BC add esp, 0x04
    if (c.eax != 0) {  // 004A38C1 jz 0x004A38D5
        W32(c.eax, 0x7F5BA0u);  // 004A38C3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4847B0u);  // 004A38C9 mov dword ptr [eax+0x04], 0x4847B0
        W32(c.eax + 0x8u, c.esi);  // 004A38D0 mov [eax+0x08], esi
        goto loc_004A38D7;  // 004A38D3 jmp 0x004A38D7
    }
    c.eax = 0u;  // 004A38D5 xor eax, eax
loc_004A38D7:
    Push(c, 0x0u);  // 004A38D7 push 0x00
    Push(c, c.eax);  // 004A38D9 push eax
    Push(c, c.esi);  // 004A38DA push esi
    Push(c, 0x0u);  // 004A38DB push 0x00
    Push(c, 0x0u);  // 004A38DD push 0x00
    Push(c, 0x0u);  // 004A38DF push 0x00
    CallAt(c, R32(0x92216Cu), 0x004A38E7);  // 004A38E1 call [0x0092216C]
    c.ecx = R32(c.esp + 0x34u);  // 004A38E7 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 004A38EB add esp, 0x18
    c.edi = Pop(c);  // 004A38EE pop edi
    c.esi = Pop(c);  // 004A38EF pop esi
    c.ebp = Pop(c);  // 004A38F0 pop ebp
    W32(c.fs_base, c.ecx);  // 004A38F1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004A38F8 pop ebx
    c.esp = c.esp + 0x18u;  // 004A38F9 add esp, 0x18
    return Ret(c);  // 004A38FC ret
}

// BroLvl_oran_Event3Start_WaitTill_4AA5F0 (004AA5F0): a piece of BroLvl_oran_Event3Start (+0x7D0); the texts hawkins, denley, targetname, event4_convoy_enter_hanger_2, convoy2, v_m3a1_halftrack_troop_desert_indoor, tag_passenger2, tag_passenger3, passenger, event4_convoy_enter_hanger_3, convoy3, Hangar_Door_Close; calls ScriptString_FromText, BroLvl_oran_SpawnSquadMember_473990, ScriptString_Release, BroLvl_oran_SpawnConvoyVehicle, BroLvl_oran_AttachHalftrackCrew, FUN_0047b180, BroLvl_oran_RunOn_4A5ED0, Scr_WaitTill, Scr_Wait; the script interface's 0x9221A4, 0x9221D0, 0x922AF8, 0x922AF0, 0x922928, 0x92216C, 0x922794, 0x9221DC; an SEH frame
void BroLvl_oran_Event3Start_WaitTill_4AA5F0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004AA5F0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004AA5F6 push 0xFFFFFFFF
    Push(c, 0x342BD5u);  // 004AA5F8 push 0x342BD5
    Push(c, c.eax);  // 004AA5FD push eax
    c.eax = R32(0x921D04u);  // 004AA5FE mov eax, [0x00921D04]
    W32(c.fs_base, c.esp);  // 004AA603 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 004AA60A sub esp, 0x1C
    ua = c.eax;
    Push(c, c.ebx);  // 004AA60F push ebx
    Push(c, c.ebp);  // 004AA610 push ebp
    Push(c, c.esi);  // 004AA611 push esi
    Push(c, c.edi);  // 004AA612 push edi
    if (ua != 0) {  // 004AA613 jz 0x004AA61A
        c.eax = c.eax + 0x4u;  // 004AA615 add eax, 0x04
        goto loc_004AA61C;  // 004AA618 jmp 0x004AA61C
    }
    c.eax = 0u;  // 004AA61A xor eax, eax
loc_004AA61C:
    c.eax = R32(c.eax);  // 004AA61C mov eax, [eax]
    Push(c, 0x281292D5u);  // 004AA61E push 0x281292D5
    Push(c, c.eax);  // 004AA623 push eax
    CallAt(c, R32(0x9221A4u), 0x004AA62A);  // 004AA624 call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 004AA62A add esp, 0x04
    c.ecx = c.esp;  // 004AA62D mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 004AA62F mov [esp+0x18], esp
    Push(c, 0x7F96D8u);  // 004AA633 push 0x7F96D8
    CallAt(c, 0x0011EB50, 0x004AA63D);  // 004AA638 call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 004AA63D lea eax, [esp+0x18]
    Push(c, c.eax);  // 004AA641 push eax
    CallAt(c, 0x00473990, 0x004AA647);  // 004AA642 call 0x00473990
    c.esp = c.esp + 0x4u;  // 004AA647 add esp, 0x04
    c.ecx = c.esp;  // 004AA64A mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 004AA64C mov [esp+0x18], esp
    Push(c, 0x7F96C0u);  // 004AA650 push 0x7F96C0
    CallAt(c, 0x0011EB50, 0x004AA65A);  // 004AA655 call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 004AA65A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004AA65E push ecx
    CallAt(c, 0x00473990, 0x004AA664);  // 004AA65F call 0x00473990
    c.esp = c.esp + 0x8u;  // 004AA664 add esp, 0x08
    Push(c, 0x82DDA8u);  // 004AA667 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004AA66C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004AA675);  // 004AA670 call 0x0011EB50
    Push(c, 0x7FC898u);  // 004AA675 push 0x7FC898
    c.ecx = c.esp + 0x14u;  // 004AA67A lea ecx, [esp+0x14]
    W32(c.esp + 0x38u, 0x0u);  // 004AA67E mov dword ptr [esp+0x38], 0x00
    CallAt(c, 0x0011EB50, 0x004AA68B);  // 004AA686 call 0x0011EB50
    Push(c, 0x0u);  // 004AA68B push 0x00
    Push(c, 0x0u);  // 004AA68D push 0x00
    c.edx = c.esp + 0x1Cu;  // 004AA68F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004AA693 push edx
    c.eax = c.esp + 0x1Cu;  // 004AA694 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004AA698 push eax
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 004AA699 mov byte ptr [esp+0x44], 0x01
    CallAt(c, R32(0x9221D0u), 0x004AA6A4);  // 004AA69E call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004AA6A4 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004AA6A7 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 004AA6AB mov edi, eax
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 004AA6AD mov byte ptr [esp+0x34], 0x00
    CallAt(c, 0x0011D640, 0x004AA6B7);  // 004AA6B2 call 0x0011D640
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 004AA6B7 or ebp, 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 004AA6BA lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.ebp);  // 004AA6BE mov [esp+0x34], ebp
    CallAt(c, 0x0011D640, 0x004AA6C7);  // 004AA6C2 call 0x0011D640
    Push(c, c.ecx);  // 004AA6C7 push ecx
    c.eax = c.esp;  // 004AA6C8 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004AA6CA mov [esp+0x18], esp
    c.ecx = c.esp + 0x24u;  // 004AA6CE lea ecx, [esp+0x24]
    Push(c, c.edi);  // 004AA6D2 push edi
    Push(c, c.ecx);  // 004AA6D3 push ecx
    W8(c.eax, uint8_t(0x1u));  // 004AA6D4 mov byte ptr [eax], 0x01
    CallAt(c, R32(0x922AF8u), 0x004AA6DD);  // 004AA6D7 call [0x00922AF8]
    Push(c, c.ecx);  // 004AA6DD push ecx
    c.ecx = R32(c.eax);  // 004AA6DE mov ecx, [eax]
    c.edx = c.esp;  // 004AA6E0 mov edx, esp
    W32(c.edx, c.ecx);  // 004AA6E2 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 004AA6E4 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004AA6E7 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 004AA6EA mov [edx+0x04], ecx
    c.ecx = c.esp + 0x30u;  // 004AA6ED lea ecx, [esp+0x30]
    Push(c, c.edi);  // 004AA6F1 push edi
    Push(c, c.ecx);  // 004AA6F2 push ecx
    W32(c.edx + 0x8u, c.eax);  // 004AA6F3 mov [edx+0x08], eax
    CallAt(c, R32(0x922AF0u), 0x004AA6FC);  // 004AA6F6 call [0x00922AF0]
    Push(c, c.ecx);  // 004AA6FC push ecx
    c.ecx = R32(c.eax);  // 004AA6FD mov ecx, [eax]
    c.edx = c.esp;  // 004AA6FF mov edx, esp
    W32(c.edx, c.ecx);  // 004AA701 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 004AA703 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004AA706 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 004AA709 push ecx
    W32(c.edx + 0x4u, c.ecx);  // 004AA70A mov [edx+0x04], ecx
    c.ecx = c.esp;  // 004AA70D mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 004AA70F mov [esp+0x34], esp
    Push(c, 0x7FA264u);  // 004AA713 push 0x7FA264
    W32(c.edx + 0x8u, c.eax);  // 004AA718 mov [edx+0x08], eax
    CallAt(c, 0x0011EB50, 0x004AA720);  // 004AA71B call 0x0011EB50
    Push(c, c.ecx);  // 004AA720 push ecx
    c.ecx = c.esp;  // 004AA721 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 004AA723 mov [esp+0x34], esp
    Push(c, 0x7FC700u);  // 004AA727 push 0x7FC700
    W32(c.esp + 0x5Cu, 0x2u);  // 004AA72C mov dword ptr [esp+0x5C], 0x02
    CallAt(c, 0x0011EB50, 0x004AA739);  // 004AA734 call 0x0011EB50
    c.ecx = c.esp + 0x40u;  // 004AA739 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 004AA73D push ecx
    W32(c.esp + 0x5Cu, c.ebp);  // 004AA73E mov [esp+0x5C], ebp
    CallAt(c, 0x00489910, 0x004AA747);  // 004AA742 call 0x00489910
    c.esi = R32(c.eax);  // 004AA747 mov esi, [eax]
    c.esp = c.esp + 0x24u;  // 004AA749 add esp, 0x24
    c.eax = c.esp;  // 004AA74C mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 004AA74E mov byte ptr [eax], 0x01
    W32(c.esp + 0x20u, c.esp);  // 004AA751 mov [esp+0x20], esp
    Push(c, c.ecx);  // 004AA755 push ecx
    c.eax = c.esp;  // 004AA756 mov eax, esp
    W32(c.eax, 0x5u);  // 004AA758 mov dword ptr [eax], 0x05
    W32(c.esp + 0x24u, c.esp);  // 004AA75E mov [esp+0x24], esp
    Push(c, c.ecx);  // 004AA762 push ecx
    c.eax = c.esp;  // 004AA763 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004AA765 mov [esp+0x28], esp
    W8(c.eax, uint8_t(0x1u));  // 004AA769 mov byte ptr [eax], 0x01
    Push(c, c.ecx);  // 004AA76C push ecx
    c.eax = c.esp;  // 004AA76D mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004AA76F mov [esp+0x2C], esp
    Push(c, c.ecx);  // 004AA773 push ecx
    W8(c.eax, uint8_t(0x1u));  // 004AA774 mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 004AA777 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004AA779 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 004AA77D mov [eax], esi
    CallAt(c, 0x004A6060, 0x004AA784);  // 004AA77F call 0x004A6060
    c.esp = c.esp + 0x10u;  // 004AA784 add esp, 0x10
    c.ecx = c.esp;  // 004AA787 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004AA789 mov [esp+0x20], esp
    Push(c, 0x7F5C08u);  // 004AA78D push 0x7F5C08
    CallAt(c, 0x0011EB50, 0x004AA797);  // 004AA792 call 0x0011EB50
    Push(c, c.ecx);  // 004AA797 push ecx
    c.eax = c.esp;  // 004AA798 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004AA79A mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 004AA79E mov [eax], esi
    CallAt(c, 0x0047B180, 0x004AA7A5);  // 004AA7A0 call 0x0047B180
    c.esp = c.esp + 0x4u;  // 004AA7A5 add esp, 0x04
    c.ecx = c.esp;  // 004AA7A8 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004AA7AA mov [esp+0x20], esp
    Push(c, 0x7FC094u);  // 004AA7AE push 0x7FC094
    CallAt(c, 0x0011EB50, 0x004AA7B8);  // 004AA7B3 call 0x0011EB50
    Push(c, c.ecx);  // 004AA7B8 push ecx
    c.eax = c.esp;  // 004AA7B9 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004AA7BB mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 004AA7BF mov [eax], esi
    CallAt(c, 0x0047B180, 0x004AA7C6);  // 004AA7C1 call 0x0047B180
    c.esp = c.esp + 0x4u;  // 004AA7C6 add esp, 0x04
    W32(c.esp + 0x20u, c.esp);  // 004AA7C9 mov [esp+0x20], esp
    c.eax = c.esp;  // 004AA7CD mov eax, esp
    Push(c, c.ecx);  // 004AA7CF push ecx
    c.ecx = c.esp;  // 004AA7D0 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 004AA7D2 mov [esp+0x24], esp
    Push(c, 0x7FB8B4u);  // 004AA7D6 push 0x7FB8B4
    W32(c.eax, 0x3u);  // 004AA7DB mov dword ptr [eax], 0x03
    CallAt(c, 0x0011EB50, 0x004AA7E6);  // 004AA7E1 call 0x0011EB50
    Push(c, c.ecx);  // 004AA7E6 push ecx
    c.eax = c.esp;  // 004AA7E7 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 004AA7E9 mov byte ptr [eax], 0x00
    c.edx = R32(0x921D04u);  // 004AA7EC mov edx, [0x00921D04]
    W32(c.esp + 0x28u, c.esp);  // 004AA7F2 mov [esp+0x28], esp
    Push(c, c.ecx);  // 004AA7F6 push ecx
    c.ecx = R32(c.edx + 0x948u);  // 004AA7F7 mov ecx, [edx+0x948]
    c.eax = c.esp;  // 004AA7FD mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004AA7FF mov [esp+0x2C], esp
    Push(c, c.ecx);  // 004AA803 push ecx
    W32(c.eax, c.ecx);  // 004AA804 mov [eax], ecx
    c.eax = c.esp;  // 004AA806 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004AA808 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 004AA80C mov [eax], esi
    CallAt(c, 0x004A5ED0, 0x004AA813);  // 004AA80E call 0x004A5ED0
    c.eax = R32(0x921D04u);  // 004AA813 mov eax, [0x00921D04]
    c.esp = c.esp + 0x14u;  // 004AA818 add esp, 0x14
    if (c.eax != 0) {  // 004AA81D jz 0x004AA824
        c.eax = c.eax + 0x4u;  // 004AA81F add eax, 0x04
        goto loc_004AA826;  // 004AA822 jmp 0x004AA826
    }
    c.eax = 0u;  // 004AA824 xor eax, eax
loc_004AA826:
    c.ebx = R32(c.eax);  // 004AA826 mov ebx, [eax]
    Push(c, 0x10u);  // 004AA828 push 0x10
    CallAt(c, R32(0x922928u), 0x004AA830);  // 004AA82A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004AA830 add esp, 0x04
    if (c.eax != 0) {  // 004AA835 jz 0x004AA84C
        W32(c.eax, 0x7F4A28u);  // 004AA837 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x49CAC0u);  // 004AA83D mov dword ptr [eax+0x04], 0x49CAC0
        W32(c.eax + 0x8u, c.ebx);  // 004AA844 mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.esi);  // 004AA847 mov [eax+0x0C], esi
        goto loc_004AA84E;  // 004AA84A jmp 0x004AA84E
    }
    c.eax = 0u;  // 004AA84C xor eax, eax
loc_004AA84E:
    Push(c, 0x0u);  // 004AA84E push 0x00
    Push(c, c.eax);  // 004AA850 push eax
    Push(c, c.ebx);  // 004AA851 push ebx
    Push(c, 0x0u);  // 004AA852 push 0x00
    Push(c, 0x0u);  // 004AA854 push 0x00
    Push(c, 0x0u);  // 004AA856 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004AA85E);  // 004AA858 call [0x0092216C]
    Push(c, 0x10u);  // 004AA85E push 0x10
    CallAt(c, R32(0x922928u), 0x004AA866);  // 004AA860 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 004AA866 add esp, 0x1C
    ua = c.eax;
    c.ebx = 0x4724C0u;  // 004AA86B mov ebx, 0x4724C0
    if (ua != 0) {  // 004AA870 jz 0x004AA883
        W32(c.eax, 0x7F8F1Cu);  // 004AA872 mov dword ptr [eax], 0x7F8F1C
        W32(c.eax + 0x4u, c.ebx);  // 004AA878 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 004AA87B mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 004AA87E mov [eax+0x0C], edi
        goto loc_004AA885;  // 004AA881 jmp 0x004AA885
    }
    c.eax = 0u;  // 004AA883 xor eax, eax
loc_004AA885:
    Push(c, 0x0u);  // 004AA885 push 0x00
    Push(c, c.eax);  // 004AA887 push eax
    Push(c, c.esi);  // 004AA888 push esi
    Push(c, 0x0u);  // 004AA889 push 0x00
    Push(c, 0x0u);  // 004AA88B push 0x00
    Push(c, 0x0u);  // 004AA88D push 0x00
    CallAt(c, R32(0x92216Cu), 0x004AA895);  // 004AA88F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004AA895 add esp, 0x18
    Push(c, 0x82DDA8u);  // 004AA898 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004AA89D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004AA8A6);  // 004AA8A1 call 0x0011EB50
    Push(c, 0x7FC878u);  // 004AA8A6 push 0x7FC878
    c.ecx = c.esp + 0x18u;  // 004AA8AB lea ecx, [esp+0x18]
    W32(c.esp + 0x38u, 0x3u);  // 004AA8AF mov dword ptr [esp+0x38], 0x03
    CallAt(c, 0x0011EB50, 0x004AA8BC);  // 004AA8B7 call 0x0011EB50
    Push(c, 0x0u);  // 004AA8BC push 0x00
    Push(c, 0x0u);  // 004AA8BE push 0x00
    c.edx = c.esp + 0x18u;  // 004AA8C0 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004AA8C4 push edx
    c.eax = c.esp + 0x20u;  // 004AA8C5 lea eax, [esp+0x20]
    Push(c, c.eax);  // 004AA8C9 push eax
    W8(c.esp + 0x44u, uint8_t(0x4u));  // 004AA8CA mov byte ptr [esp+0x44], 0x04
    CallAt(c, R32(0x9221D0u), 0x004AA8D5);  // 004AA8CF call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004AA8D5 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 004AA8D8 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 004AA8DC mov esi, eax
    W8(c.esp + 0x34u, uint8_t(0x3u));  // 004AA8DE mov byte ptr [esp+0x34], 0x03
    CallAt(c, 0x0011D640, 0x004AA8E8);  // 004AA8E3 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004AA8E8 lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.ebp);  // 004AA8EC mov [esp+0x34], ebp
    CallAt(c, 0x0011D640, 0x004AA8F5);  // 004AA8F0 call 0x0011D640
    Push(c, c.ecx);  // 004AA8F5 push ecx
    c.eax = c.esp;  // 004AA8F6 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004AA8F8 mov [esp+0x20], esp
    c.ecx = c.esp + 0x24u;  // 004AA8FC lea ecx, [esp+0x24]
    Push(c, c.esi);  // 004AA900 push esi
    Push(c, c.ecx);  // 004AA901 push ecx
    W8(c.eax, uint8_t(0x1u));  // 004AA902 mov byte ptr [eax], 0x01
    CallAt(c, R32(0x922AF8u), 0x004AA90B);  // 004AA905 call [0x00922AF8]
    Push(c, c.ecx);  // 004AA90B push ecx
    c.ecx = R32(c.eax);  // 004AA90C mov ecx, [eax]
    c.edx = c.esp;  // 004AA90E mov edx, esp
    W32(c.edx, c.ecx);  // 004AA910 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 004AA912 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004AA915 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 004AA918 mov [edx+0x04], ecx
    c.ecx = c.esp + 0x30u;  // 004AA91B lea ecx, [esp+0x30]
    Push(c, c.esi);  // 004AA91F push esi
    Push(c, c.ecx);  // 004AA920 push ecx
    W32(c.edx + 0x8u, c.eax);  // 004AA921 mov [edx+0x08], eax
    CallAt(c, R32(0x922AF0u), 0x004AA92A);  // 004AA924 call [0x00922AF0]
    Push(c, c.ecx);  // 004AA92A push ecx
    c.ecx = R32(c.eax);  // 004AA92B mov ecx, [eax]
    c.edx = c.esp;  // 004AA92D mov edx, esp
    W32(c.edx, c.ecx);  // 004AA92F mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 004AA931 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004AA934 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 004AA937 push ecx
    W32(c.edx + 0x4u, c.ecx);  // 004AA938 mov [edx+0x04], ecx
    c.ecx = c.esp;  // 004AA93B mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 004AA93D mov [esp+0x3C], esp
    Push(c, 0x7FA63Cu);  // 004AA941 push 0x7FA63C
    W32(c.edx + 0x8u, c.eax);  // 004AA946 mov [edx+0x08], eax
    CallAt(c, 0x0011EB50, 0x004AA94E);  // 004AA949 call 0x0011EB50
    Push(c, c.ecx);  // 004AA94E push ecx
    c.ecx = c.esp;  // 004AA94F mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 004AA951 mov [esp+0x38], esp
    Push(c, 0x7FC700u);  // 004AA955 push 0x7FC700
    W32(c.esp + 0x5Cu, 0x5u);  // 004AA95A mov dword ptr [esp+0x5C], 0x05
    CallAt(c, 0x0011EB50, 0x004AA967);  // 004AA962 call 0x0011EB50
    c.ecx = c.esp + 0x34u;  // 004AA967 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 004AA96B push ecx
    W32(c.esp + 0x5Cu, c.ebp);  // 004AA96C mov [esp+0x5C], ebp
    CallAt(c, 0x00489910, 0x004AA975);  // 004AA970 call 0x00489910
    c.edi = R32(c.eax);  // 004AA975 mov edi, [eax]
    c.esp = c.esp + 0x24u;  // 004AA977 add esp, 0x24
    W32(c.esp + 0x20u, c.esp);  // 004AA97A mov [esp+0x20], esp
    c.eax = c.esp;  // 004AA97E mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 004AA980 mov byte ptr [eax], 0x01
    Push(c, c.ecx);  // 004AA983 push ecx
    c.eax = c.esp;  // 004AA984 mov eax, esp
    W32(c.eax, 0x5u);  // 004AA986 mov dword ptr [eax], 0x05
    W32(c.esp + 0x24u, c.esp);  // 004AA98C mov [esp+0x24], esp
    Push(c, c.ecx);  // 004AA990 push ecx
    c.eax = c.esp;  // 004AA991 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004AA993 mov [esp+0x28], esp
    W8(c.eax, uint8_t(0x1u));  // 004AA997 mov byte ptr [eax], 0x01
    Push(c, c.ecx);  // 004AA99A push ecx
    c.eax = c.esp;  // 004AA99B mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004AA99D mov [esp+0x2C], esp
    Push(c, c.ecx);  // 004AA9A1 push ecx
    W8(c.eax, uint8_t(0x1u));  // 004AA9A2 mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 004AA9A5 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004AA9A7 mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 004AA9AB mov [eax], edi
    CallAt(c, 0x004A6060, 0x004AA9B2);  // 004AA9AD call 0x004A6060
    Push(c, 0x10u);  // 004AA9B2 push 0x10
    CallAt(c, R32(0x922928u), 0x004AA9BA);  // 004AA9B4 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 004AA9BA add esp, 0x18
    if (c.eax != 0) {  // 004AA9BF jz 0x004AA9D2
        W32(c.eax, 0x7F8F1Cu);  // 004AA9C1 mov dword ptr [eax], 0x7F8F1C
        W32(c.eax + 0x4u, c.ebx);  // 004AA9C7 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.edi);  // 004AA9CA mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 004AA9CD mov [eax+0x0C], esi
        goto loc_004AA9D4;  // 004AA9D0 jmp 0x004AA9D4
    }
    c.eax = 0u;  // 004AA9D2 xor eax, eax
loc_004AA9D4:
    Push(c, 0x0u);  // 004AA9D4 push 0x00
    Push(c, c.eax);  // 004AA9D6 push eax
    Push(c, c.edi);  // 004AA9D7 push edi
    Push(c, 0x0u);  // 004AA9D8 push 0x00
    Push(c, 0x0u);  // 004AA9DA push 0x00
    Push(c, 0x0u);  // 004AA9DC push 0x00
    CallAt(c, R32(0x92216Cu), 0x004AA9E4);  // 004AA9DE call [0x0092216C]
    c.eax = R32(0x921D04u);  // 004AA9E4 mov eax, [0x00921D04]
    c.esp = c.esp + 0x18u;  // 004AA9E9 add esp, 0x18
    if (c.eax != 0) {  // 004AA9EE jz 0x004AA9F5
        c.ecx = c.eax + 0x4u;  // 004AA9F0 lea ecx, [eax+0x04]
        goto loc_004AA9F7;  // 004AA9F3 jmp 0x004AA9F7
    }
    c.ecx = 0u;  // 004AA9F5 xor ecx, ecx
loc_004AA9F7:
    c.edx = R32(c.ecx);  // 004AA9F7 mov edx, [ecx]
    c.eax = 0x404A19AEu;  // 004AA9F9 mov eax, 0x404A19AE
    Push(c, c.eax);  // 004AA9FE push eax
    Push(c, c.ecx);  // 004AA9FF push ecx
    c.eax = c.esp;  // 004AAA00 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004AAA02 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 004AAA06 mov [eax], edx
    CallAt(c, 0x0011E570, 0x004AAA0D);  // 004AAA08 call 0x0011E570
    c.eax = R32(0x921D04u);  // 004AAA0D mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 004AAA12 add esp, 0x08
    if (c.eax != 0) {  // 004AAA17 jz 0x004AAA1E
        c.ecx = c.eax + 0x4u;  // 004AAA19 lea ecx, [eax+0x04]
        goto loc_004AAA20;  // 004AAA1C jmp 0x004AAA20
    }
    c.ecx = 0u;  // 004AAA1E xor ecx, ecx
loc_004AAA20:
    c.eax = 0x404A19AEu;  // 004AAA20 mov eax, 0x404A19AE
    Push(c, c.eax);  // 004AAA25 push eax
    Push(c, c.ecx);  // 004AAA26 push ecx
    c.ecx = R32(c.ecx);  // 004AAA27 mov ecx, [ecx]
    c.eax = c.esp;  // 004AAA29 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004AAA2B mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 004AAA2F mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004AAA36);  // 004AAA31 call 0x0011E570
    c.eax = R32(0x921D04u);  // 004AAA36 mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 004AAA3B add esp, 0x08
    if (c.eax != 0) {  // 004AAA40 jz 0x004AAA47
        c.eax = c.eax + 0x4u;  // 004AAA42 add eax, 0x04
        goto loc_004AAA49;  // 004AAA45 jmp 0x004AAA49
    }
    c.eax = 0u;  // 004AAA47 xor eax, eax
loc_004AAA49:
    c.esi = R32(c.eax);  // 004AAA49 mov esi, [eax]
    Push(c, 0xCu);  // 004AAA4B push 0x0C
    CallAt(c, R32(0x922928u), 0x004AAA53);  // 004AAA4D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004AAA53 add esp, 0x04
    if (c.eax != 0) {  // 004AAA58 jz 0x004AAA6C
        W32(c.eax, 0x7F5BA0u);  // 004AAA5A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x480DE0u);  // 004AAA60 mov dword ptr [eax+0x04], 0x480DE0
        W32(c.eax + 0x8u, c.esi);  // 004AAA67 mov [eax+0x08], esi
        goto loc_004AAA6E;  // 004AAA6A jmp 0x004AAA6E
    }
    c.eax = 0u;  // 004AAA6C xor eax, eax
loc_004AAA6E:
    Push(c, 0x0u);  // 004AAA6E push 0x00
    Push(c, c.eax);  // 004AAA70 push eax
    Push(c, c.esi);  // 004AAA71 push esi
    Push(c, 0x0u);  // 004AAA72 push 0x00
    Push(c, 0x0u);  // 004AAA74 push 0x00
    Push(c, 0x0u);  // 004AAA76 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004AAA7E);  // 004AAA78 call [0x0092216C]
    c.eax = R32(0x921D04u);  // 004AAA7E mov eax, [0x00921D04]
    Push(c, 0x0u);  // 004AAA83 push 0x00
    Push(c, 0x0u);  // 004AAA85 push 0x00
    c.ecx = c.eax + 0x914u;  // 004AAA87 lea ecx, [eax+0x914]
    c.eax = R32(c.eax + 0x9B8u);  // 004AAA8D mov eax, [eax+0x9B8]
    Push(c, 0x40A00000u);  // 004AAA93 push 0x40A00000
    Push(c, c.ecx);  // 004AAA98 push ecx
    Push(c, c.eax);  // 004AAA99 push eax
    CallAt(c, R32(0x922794u), 0x004AAAA0);  // 004AAA9A call [0x00922794]
    c.eax = R32(0x921D04u);  // 004AAAA0 mov eax, [0x00921D04]
    Push(c, 0x0u);  // 004AAAA5 push 0x00
    Push(c, 0x0u);  // 004AAAA7 push 0x00
    c.ecx = c.eax + 0x894u;  // 004AAAA9 lea ecx, [eax+0x894]
    c.eax = R32(c.eax + 0x9D4u);  // 004AAAAF mov eax, [eax+0x9D4]
    Push(c, 0x40A00000u);  // 004AAAB5 push 0x40A00000
    Push(c, c.ecx);  // 004AAABA push ecx
    Push(c, c.eax);  // 004AAABB push eax
    CallAt(c, R32(0x922794u), 0x004AAAC2);  // 004AAABC call [0x00922794]
    c.esp = c.esp + 0x40u;  // 004AAAC2 add esp, 0x40
    Push(c, 0x7FC864u);  // 004AAAC5 push 0x7FC864
    c.ecx = c.esp + 0x1Cu;  // 004AAACA lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004AAAD3);  // 004AAACE call 0x0011EB50
    c.edx = R32(0x921D04u);  // 004AAAD3 mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x9D4u);  // 004AAAD9 mov eax, [edx+0x9D4]
    Push(c, 0x0u);  // 004AAADF push 0x00
    Push(c, 0x0u);  // 004AAAE1 push 0x00
    Push(c, 0x0u);  // 004AAAE3 push 0x00
    c.ecx = c.esp + 0x24u;  // 004AAAE5 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004AAAE9 push ecx
    Push(c, c.eax);  // 004AAAEA push eax
    W32(c.esp + 0x48u, 0x6u);  // 004AAAEB mov dword ptr [esp+0x48], 0x06
    CallAt(c, R32(0x9221DCu), 0x004AAAF9);  // 004AAAF3 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004AAAF9 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 004AAAFC lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebp);  // 004AAB00 mov [esp+0x34], ebp
    CallAt(c, 0x0011D640, 0x004AAB09);  // 004AAB04 call 0x0011D640
    Push(c, 0x40A00000u);  // 004AAB09 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x004AAB13);  // 004AAB0E call 0x0011E4F0
    c.eax = R32(0x921D04u);  // 004AAB13 mov eax, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 004AAB18 add esp, 0x04
    if (c.eax != 0) {  // 004AAB1D jz 0x004AAB24
        c.eax = c.eax + 0x4u;  // 004AAB1F add eax, 0x04
        goto loc_004AAB26;  // 004AAB22 jmp 0x004AAB26
    }
    c.eax = 0u;  // 004AAB24 xor eax, eax
loc_004AAB26:
    c.edx = R32(c.eax);  // 004AAB26 mov edx, [eax]
    Push(c, 0x2BA4EF1Fu);  // 004AAB28 push 0x2BA4EF1F
    Push(c, c.edx);  // 004AAB2D push edx
    CallAt(c, R32(0x9221A4u), 0x004AAB34);  // 004AAB2E call [0x009221A4]
    c.eax = R32(0x921D04u);  // 004AAB34 mov eax, [0x00921D04]
    c.ecx = R32(c.esp + 0x34u);  // 004AAB39 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 004AAB3D add esp, 0x08
    c.edi = Pop(c);  // 004AAB40 pop edi
    c.esi = Pop(c);  // 004AAB41 pop esi
    c.ebp = Pop(c);  // 004AAB42 pop ebp
    W8(c.eax + 0x960u, uint8_t(0x1u));  // 004AAB43 mov byte ptr [eax+0x960], 0x01
    W32(c.fs_base, c.ecx);  // 004AAB4A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004AAB51 pop ebx
    c.esp = c.esp + 0x28u;  // 004AAB52 add esp, 0x28
    return Ret(c);  // 004AAB55 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004730AC) { decomp::BroLvl_oran_WaitFramesLoop_4730AC(ctx); }
DECOMP_FUNC(00476F00) { decomp::BroLvl_oran_WaitFrames_476F00(ctx); }
DECOMP_FUNC(0047D170) { decomp::BroLvl_oran_TableFlip_WaitTill_47D170(ctx); }
DECOMP_FUNC(00487D90) { decomp::BroLvl_oran_WaitLoop_487D90(ctx); }
DECOMP_FUNC(004917E0) { decomp::BroLvl_oran_Event5Motorpool_WaitLoop_4917E0(ctx); }
DECOMP_FUNC(00492510) { decomp::BroLvl_oran_Event3BarrackReinforcements_WaitTillLoop_492510(ctx); }
DECOMP_FUNC(0049CAC0) { decomp::BroLvl_oran_HangarDismountHawkins_WaitLoop_49CAC0(ctx); }
DECOMP_FUNC(004A3490) { decomp::BroLvl_oran_Event1Convoy_WaitTill_4A3490(ctx); }
DECOMP_FUNC(004AA5F0) { decomp::BroLvl_oran_Event3Start_WaitTill_4AA5F0(ctx); }
