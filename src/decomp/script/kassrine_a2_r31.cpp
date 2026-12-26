// script / KASSRINE mission section, agent 2 round 31: kassrine level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape: the lead generates the identical copies in other sections),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_kasserine_Event2OverwatchGroup (0054A0A0): calls the script interface's GScr_GetEntArray ("ev02_overwatch_group", "_00_spawner"), the script interface's 0x17710, the script interface's GScr_GetEntArray ("_spawner"), DynArray_Resize (2 times), the script interface's GScr_ForceSpawn, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the bytes +0x44, +0x38, +0x38, +0x38 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasserine_Event2OverwatchGroup(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0054A0A0 push 0xFFFFFFFF
    Push(c, 0x34ACC1u);  // 0054A0A2 push 0x34ACC1
    c.eax = R32(c.fs_base);  // 0054A0A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0054A0AD push eax
    W32(c.fs_base, c.esp);  // 0054A0AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 0054A0B5 sub esp, 0x20
    Push(c, c.ebx);  // 0054A0B8 push ebx
    Push(c, c.ebp);  // 0054A0B9 push ebp
    Push(c, c.esi);  // 0054A0BA push esi
    c.esi = R32(c.esp + 0x40u);  // 0054A0BB mov esi, [esp+0x40]
    Push(c, c.edi);  // 0054A0BF push edi
    Push(c, c.esi);  // 0054A0C0 push esi
    c.eax = c.esp + 0x1Cu;  // 0054A0C1 lea eax, [esp+0x1C]
    Push(c, 0x803EF0u);  // 0054A0C5 push 0x803EF0
    Push(c, c.eax);  // 0054A0CA push eax
    CallAt(c, 0x0011A7D0, 0x0054A0D0);  // 0054A0CB call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 0054A0D0 add esp, 0x0C
    c.ebp = 0u;  // 0054A0D3 xor ebp, ebp
    Push(c, c.ebp);  // 0054A0D5 push ebp
    c.ecx = c.esp + 0x18u;  // 0054A0D6 lea ecx, [esp+0x18]
    W32(c.esp + 0x3Cu, c.ebp);  // 0054A0DA mov [esp+0x3C], ebp
    CallAt(c, 0x0011D5D0, 0x0054A0E3);  // 0054A0DE call 0x0011D5D0
    Push(c, 0x803EE4u);  // 0054A0E3 push 0x803EE4
    c.ecx = c.esp + 0x1Cu;  // 0054A0E8 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0054A0EC push ecx
    c.edx = c.esp + 0x18u;  // 0054A0ED lea edx, [esp+0x18]
    Push(c, c.edx);  // 0054A0F1 push edx
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 0054A0F2 mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011EEC0, 0x0054A0FC);  // 0054A0F7 call 0x0011EEC0
    Push(c, c.ebp);  // 0054A0FC push ebp
    Push(c, c.ebp);  // 0054A0FD push ebp
    Push(c, c.ebp);  // 0054A0FE push ebp
    Push(c, 0xD786B4Cu);  // 0054A0FF push 0xD786B4C
    Push(c, c.eax);  // 0054A104 push eax
    W8(c.esp + 0x58u, uint8_t(0x2u));  // 0054A105 mov byte ptr [esp+0x58], 0x02
    CallAt(c, R32(0x9221C4u), 0x0054A110);  // 0054A10A call [0x009221C4]
    c.esp = c.esp + 0x20u;  // 0054A110 add esp, 0x20
    c.ecx = c.esp + 0x10u;  // 0054A113 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0054A117 mov edi, eax
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 0054A119 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D640, 0x0054A123);  // 0054A11E call 0x0011D640
    Push(c, c.edi);  // 0054A123 push edi
    CallAt(c, R32(0x922B88u), 0x0054A12A);  // 0054A124 call [0x00922B88]
    c.esp = c.esp + 0x4u;  // 0054A12A add esp, 0x04
    if (c.eax == c.ebp) goto loc_0054A467;  // 0054A12F jz 0x0054A467
    c.eax = R32(0x921E04u);  // 0054A135 mov eax, [0x00921E04]
    W32(c.eax + c.esi * 4 + 0x840u, c.ebp);  // 0054A13A mov [eax+esi*4+0x840], ebp
    c.ecx = R32(0x921E04u);  // 0054A141 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x93Cu);  // 0054A147 mov eax, [ecx+0x93C]
    c.ecx = c.eax;  // 0054A14D mov ecx, eax
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(c.esi));  // 0054A14F imul ecx, esi
    c.eax = c.eax + c.ecx;  // 0054A152 add eax, ecx
    c.edx = 0u;  // 0054A154 xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 0054A158 setl dl
    W32(c.esp + 0x2Cu, c.ecx);  // 0054A15B mov [esp+0x2C], ecx
    c.eax = c.edx;  // 0054A15F mov eax, edx
    if (c.eax == c.ebp) goto loc_0054A467;  // 0054A163 jz 0x0054A467
    c.eax = c.ecx * 4;  // 0054A169 lea eax, [ecx*4]
    W32(c.esp + 0x10u, c.eax);  // 0054A170 mov [esp+0x10], eax
    c.eax = 0xFFFFFFFCu;  // 0054A174 mov eax, 0xFFFFFFFC
    c.eax = c.eax - c.ecx;  // 0054A179 sub eax, ecx
    c.esi = c.ecx + 0x4u;  // 0054A17B lea esi, [ecx+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 0054A17E mov [esp+0x1C], eax
    goto loc_0054A188;  // 0054A182 jmp 0x0054A188
loc_0054A184:
    c.eax = R32(c.esp + 0x1Cu);  // 0054A184 mov eax, [esp+0x1C]
loc_0054A188:
    c.eax = c.eax + c.esi;  // 0054A188 add eax, esi
    Push(c, c.eax);  // 0054A18A push eax
    c.ecx = c.esp + 0x28u;  // 0054A18B lea ecx, [esp+0x28]
    Push(c, 0x803C38u);  // 0054A18F push 0x803C38
    Push(c, c.ecx);  // 0054A194 push ecx
    CallAt(c, 0x0011A7D0, 0x0054A19A);  // 0054A195 call 0x0011A7D0
    Push(c, 0x803ED8u);  // 0054A19A push 0x803ED8
    Push(c, c.eax);  // 0054A19F push eax
    c.edx = c.esp + 0x34u;  // 0054A1A0 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0054A1A4 push edx
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 0054A1A5 mov byte ptr [esp+0x50], 0x03
    CallAt(c, 0x0011EEC0, 0x0054A1AF);  // 0054A1AA call 0x0011EEC0
    c.esp = c.esp + 0x18u;  // 0054A1AF add esp, 0x18
    Push(c, c.eax);  // 0054A1B2 push eax
    c.ecx = c.esp + 0x18u;  // 0054A1B3 lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 0054A1B7 mov byte ptr [esp+0x3C], 0x04
    CallAt(c, 0x0011D600, 0x0054A1C1);  // 0054A1BC call 0x0011D600
    c.ecx = c.esp + 0x20u;  // 0054A1C1 lea ecx, [esp+0x20]
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 0054A1C5 mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011D640, 0x0054A1CF);  // 0054A1CA call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 0054A1CF lea ecx, [esp+0x24]
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 0054A1D3 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D640, 0x0054A1DD);  // 0054A1D8 call 0x0011D640
    c.eax = c.esp + 0x14u;  // 0054A1DD lea eax, [esp+0x14]
    Push(c, c.eax);  // 0054A1E1 push eax
    c.ecx = c.esp + 0x1Cu;  // 0054A1E2 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0054A1E6 push ecx
    c.edx = c.esp + 0x30u;  // 0054A1E7 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0054A1EB push edx
    CallAt(c, 0x0011E340, 0x0054A1F1);  // 0054A1EC call 0x0011E340
    Push(c, 0x0u);  // 0054A1F1 push 0x00
    Push(c, 0x0u);  // 0054A1F3 push 0x00
    Push(c, 0x0u);  // 0054A1F5 push 0x00
    Push(c, 0xD786B4Cu);  // 0054A1F7 push 0xD786B4C
    Push(c, c.eax);  // 0054A1FC push eax
    W8(c.esp + 0x58u, uint8_t(0x5u));  // 0054A1FD mov byte ptr [esp+0x58], 0x05
    CallAt(c, R32(0x9221C4u), 0x0054A208);  // 0054A202 call [0x009221C4]
    c.edi = R32(0x921E04u);  // 0054A208 mov edi, [0x00921E04]
    c.edi = c.edi + 0x8CCu;  // 0054A20E add edi, 0x8CC
    c.ebx = c.eax;  // 0054A214 mov ebx, eax
    c.eax = R32(c.edi + 0x8u);  // 0054A216 mov eax, [edi+0x08]
    c.ebp = c.esi - 0x4u;  // 0054A219 lea ebp, [esi-0x04]
    c.esp = c.esp + 0x20u;  // 0054A21C add esp, 0x20
    if (c.ebp >= c.eax) {  // 0054A221 jb 0x0054A22F
        Push(c, c.esi);  // 0054A223 push esi
        c.eax = c.esi - 0x3u;  // 0054A224 lea eax, [esi-0x03]
        Push(c, c.eax);  // 0054A227 push eax
        c.ecx = c.edi;  // 0054A228 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0054A22F);  // 0054A22A call 0x00015A90
    }
    c.edi = R32(c.edi);  // 0054A22F mov edi, [edi]
    c.edi = c.edi + R32(c.esp + 0x10u);  // 0054A231 add edi, [esp+0x10]
    c.ecx = c.esp + 0x28u;  // 0054A235 lea ecx, [esp+0x28]
    W32(c.edi, c.ebx);  // 0054A239 mov [edi], ebx
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 0054A23B mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D640, 0x0054A245);  // 0054A240 call 0x0011D640
    c.edi = R32(0x921E04u);  // 0054A245 mov edi, [0x00921E04]
    c.eax = R32(c.edi + 0x8D4u);  // 0054A24B mov eax, [edi+0x8D4]
    c.edi = c.edi + 0x8CCu;  // 0054A251 add edi, 0x8CC
    if (c.ebp < c.eax) {  // 0054A259 jnb 0x0054A265
        c.eax = R32(c.edi);  // 0054A25B mov eax, [edi]
        c.ebx = R32(c.esp + 0x10u);  // 0054A25D mov ebx, [esp+0x10]
        c.eax = c.eax + c.ebx;  // 0054A261 add eax, ebx
        goto loc_0054A27B;  // 0054A263 jmp 0x0054A27B
    }
    Push(c, c.esi);  // 0054A265 push esi
    c.ecx = c.esi - 0x3u;  // 0054A266 lea ecx, [esi-0x03]
    Push(c, c.ecx);  // 0054A269 push ecx
    c.ecx = c.edi;  // 0054A26A mov ecx, edi
    CallAt(c, 0x00015A90, 0x0054A271);  // 0054A26C call 0x00015A90
    c.ecx = R32(c.esp + 0x10u);  // 0054A271 mov ecx, [esp+0x10]
    c.eax = R32(c.edi);  // 0054A275 mov eax, [edi]
    c.eax = c.eax + c.ecx;  // 0054A277 add eax, ecx
    c.ebx = c.ecx;  // 0054A279 mov ebx, ecx
loc_0054A27B:
    c.eax = R32(c.eax);  // 0054A27B mov eax, [eax]
    Push(c, 0x0u);  // 0054A27D push 0x00
    Push(c, c.eax);  // 0054A27F push eax
    CallAt(c, R32(0x922520u), 0x0054A286);  // 0054A280 call [0x00922520]
    c.edi = R32(0x921E04u);  // 0054A286 mov edi, [0x00921E04]
    c.edi = c.edi + 0x8CCu;  // 0054A28C add edi, 0x8CC
    W32(c.esp + 0x18u, c.eax);  // 0054A292 mov [esp+0x18], eax
    c.eax = R32(c.edi + 0x8u);  // 0054A296 mov eax, [edi+0x08]
    c.esp = c.esp + 0x8u;  // 0054A299 add esp, 0x08
    if (c.ebp >= c.eax) {  // 0054A29E jb 0x0054A2AC
        Push(c, c.esi);  // 0054A2A0 push esi
        c.edx = c.esi - 0x3u;  // 0054A2A1 lea edx, [esi-0x03]
        Push(c, c.edx);  // 0054A2A4 push edx
        c.ecx = c.edi;  // 0054A2A5 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0054A2AC);  // 0054A2A7 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0054A2AC mov eax, [edi]
    c.ecx = R32(c.esp + 0x10u);  // 0054A2AE mov ecx, [esp+0x10]
    c.eax = c.eax + c.ebx;  // 0054A2B2 add eax, ebx
    W32(c.eax, c.ecx);  // 0054A2B4 mov [eax], ecx
    c.edi = R32(0x921E04u);  // 0054A2B6 mov edi, [0x00921E04]
    c.eax = R32(c.edi + 0x8D4u);  // 0054A2BC mov eax, [edi+0x8D4]
    c.edi = c.edi + 0x8CCu;  // 0054A2C2 add edi, 0x8CC
    if (c.ebp >= c.eax) {  // 0054A2CA jb 0x0054A2D8
        Push(c, c.esi);  // 0054A2CC push esi
        c.edx = c.esi - 0x3u;  // 0054A2CD lea edx, [esi-0x03]
        Push(c, c.edx);  // 0054A2D0 push edx
        c.ecx = c.edi;  // 0054A2D1 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0054A2D8);  // 0054A2D3 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0054A2D8 mov eax, [edi]
    c.edi = R32(c.eax + c.ebx * 1);  // 0054A2DA mov edi, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0054A2DD add eax, ebx
    Push(c, 0x10u);  // 0054A2DF push 0x10
    CallAt(c, R32(0x922928u), 0x0054A2E7);  // 0054A2E1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0054A2E7 add esp, 0x04
    if (c.eax != 0) {  // 0054A2EC jz 0x0054A307
        c.ecx = R32(c.esp + 0x44u);  // 0054A2EE mov ecx, [esp+0x44]
        W32(c.eax, 0x7F4A1Cu);  // 0054A2F2 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x534070u);  // 0054A2F8 mov dword ptr [eax+0x04], 0x534070
        W32(c.eax + 0x8u, c.edi);  // 0054A2FF mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ecx);  // 0054A302 mov [eax+0x0C], ecx
        goto loc_0054A309;  // 0054A305 jmp 0x0054A309
    }
    c.eax = 0u;  // 0054A307 xor eax, eax
loc_0054A309:
    Push(c, 0x0u);  // 0054A309 push 0x00
    Push(c, c.eax);  // 0054A30B push eax
    Push(c, c.edi);  // 0054A30C push edi
    Push(c, 0x0u);  // 0054A30D push 0x00
    Push(c, 0x0u);  // 0054A30F push 0x00
    Push(c, 0x0u);  // 0054A311 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054A319);  // 0054A313 call [0x0092216C]
    c.edi = R32(0x921E04u);  // 0054A319 mov edi, [0x00921E04]
    c.eax = R32(c.edi + 0x8D4u);  // 0054A31F mov eax, [edi+0x8D4]
    c.edi = c.edi + 0x8CCu;  // 0054A325 add edi, 0x8CC
    c.esp = c.esp + 0x18u;  // 0054A32B add esp, 0x18
    if (c.ebp >= c.eax) {  // 0054A330 jb 0x0054A33E
        Push(c, c.esi);  // 0054A332 push esi
        c.edx = c.esi - 0x3u;  // 0054A333 lea edx, [esi-0x03]
        Push(c, c.edx);  // 0054A336 push edx
        c.ecx = c.edi;  // 0054A337 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0054A33E);  // 0054A339 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0054A33E mov eax, [edi]
    c.edi = R32(c.eax + c.ebx * 1);  // 0054A340 mov edi, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0054A343 add eax, ebx
    Push(c, 0xCu);  // 0054A345 push 0x0C
    CallAt(c, R32(0x922928u), 0x0054A34D);  // 0054A347 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0054A34D add esp, 0x04
    if (c.eax != 0) {  // 0054A352 jz 0x0054A366
        W32(c.eax, 0x7F5BA0u);  // 0054A354 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x549FD0u);  // 0054A35A mov dword ptr [eax+0x04], 0x549FD0
        W32(c.eax + 0x8u, c.edi);  // 0054A361 mov [eax+0x08], edi
        goto loc_0054A368;  // 0054A364 jmp 0x0054A368
    }
    c.eax = 0u;  // 0054A366 xor eax, eax
loc_0054A368:
    Push(c, 0x0u);  // 0054A368 push 0x00
    Push(c, c.eax);  // 0054A36A push eax
    Push(c, c.edi);  // 0054A36B push edi
    Push(c, 0x0u);  // 0054A36C push 0x00
    Push(c, 0x0u);  // 0054A36E push 0x00
    Push(c, 0x0u);  // 0054A370 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054A378);  // 0054A372 call [0x0092216C]
    c.edi = R32(0x921E04u);  // 0054A378 mov edi, [0x00921E04]
    c.eax = R32(c.edi + 0x8D4u);  // 0054A37E mov eax, [edi+0x8D4]
    c.edi = c.edi + 0x8CCu;  // 0054A384 add edi, 0x8CC
    c.esp = c.esp + 0x18u;  // 0054A38A add esp, 0x18
    if (c.ebp >= c.eax) {  // 0054A38F jb 0x0054A39D
        Push(c, c.esi);  // 0054A391 push esi
        c.eax = c.esi - 0x3u;  // 0054A392 lea eax, [esi-0x03]
        Push(c, c.eax);  // 0054A395 push eax
        c.ecx = c.edi;  // 0054A396 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0054A39D);  // 0054A398 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0054A39D mov eax, [edi]
    c.edi = R32(c.eax + c.ebx * 1);  // 0054A39F mov edi, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0054A3A2 add eax, ebx
    Push(c, 0xCu);  // 0054A3A4 push 0x0C
    CallAt(c, R32(0x922928u), 0x0054A3AC);  // 0054A3A6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0054A3AC add esp, 0x04
    if (c.eax != 0) {  // 0054A3B1 jz 0x0054A3C5
        W32(c.eax, 0x7F5BA0u);  // 0054A3B3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x534290u);  // 0054A3B9 mov dword ptr [eax+0x04], 0x534290
        W32(c.eax + 0x8u, c.edi);  // 0054A3C0 mov [eax+0x08], edi
        goto loc_0054A3C7;  // 0054A3C3 jmp 0x0054A3C7
    }
    c.eax = 0u;  // 0054A3C5 xor eax, eax
loc_0054A3C7:
    Push(c, 0x0u);  // 0054A3C7 push 0x00
    Push(c, c.eax);  // 0054A3C9 push eax
    Push(c, c.edi);  // 0054A3CA push edi
    Push(c, 0x0u);  // 0054A3CB push 0x00
    Push(c, 0x0u);  // 0054A3CD push 0x00
    Push(c, 0x0u);  // 0054A3CF push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054A3D7);  // 0054A3D1 call [0x0092216C]
    c.edi = R32(0x921E04u);  // 0054A3D7 mov edi, [0x00921E04]
    c.eax = R32(c.edi + 0x8D4u);  // 0054A3DD mov eax, [edi+0x8D4]
    c.edi = c.edi + 0x8CCu;  // 0054A3E3 add edi, 0x8CC
    c.esp = c.esp + 0x18u;  // 0054A3E9 add esp, 0x18
    if (c.ebp >= c.eax) {  // 0054A3EE jb 0x0054A3FC
        Push(c, c.esi);  // 0054A3F0 push esi
        c.ecx = c.esi - 0x3u;  // 0054A3F1 lea ecx, [esi-0x03]
        Push(c, c.ecx);  // 0054A3F4 push ecx
        c.ecx = c.edi;  // 0054A3F5 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0054A3FC);  // 0054A3F7 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0054A3FC mov eax, [edi]
    c.edi = R32(c.eax + c.ebx * 1);  // 0054A3FE mov edi, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0054A401 add eax, ebx
    Push(c, 0xCu);  // 0054A403 push 0x0C
    CallAt(c, R32(0x922928u), 0x0054A40B);  // 0054A405 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0054A40B add esp, 0x04
    if (c.eax != 0) {  // 0054A410 jz 0x0054A424
        W32(c.eax, 0x7F5BA0u);  // 0054A412 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x534240u);  // 0054A418 mov dword ptr [eax+0x04], 0x534240
        W32(c.eax + 0x8u, c.edi);  // 0054A41F mov [eax+0x08], edi
        goto loc_0054A426;  // 0054A422 jmp 0x0054A426
    }
    c.eax = 0u;  // 0054A424 xor eax, eax
loc_0054A426:
    Push(c, 0x0u);  // 0054A426 push 0x00
    Push(c, c.eax);  // 0054A428 push eax
    Push(c, c.edi);  // 0054A429 push edi
    Push(c, 0x0u);  // 0054A42A push 0x00
    Push(c, 0x0u);  // 0054A42C push 0x00
    Push(c, 0x0u);  // 0054A42E push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054A436);  // 0054A430 call [0x0092216C]
    c.edx = R32(0x921E04u);  // 0054A436 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x93Cu);  // 0054A43C mov eax, [edx+0x93C]
    c.ecx = R32(c.esp + 0x44u);  // 0054A442 mov ecx, [esp+0x44]
    c.esp = c.esp + 0x18u;  // 0054A446 add esp, 0x18
    c.esi = c.esi + 1u;  // 0054A449 inc esi
    c.eax = c.eax + c.ecx;  // 0054A44A add eax, ecx
    c.ecx = 0u;  // 0054A44C xor ecx, ecx
    c.ebx = c.ebx + 0x4u;  // 0054A44E add ebx, 0x04
    c.edx = c.esi - 0x4u;  // 0054A451 lea edx, [esi-0x04]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 0054A456 setl cl
    W32(c.esp + 0x10u, c.ebx);  // 0054A459 mov [esp+0x10], ebx
    c.eax = c.ecx;  // 0054A45D mov eax, ecx
    if (c.eax != 0) goto loc_0054A184;  // 0054A461 jnz 0x0054A184
loc_0054A467:
    c.ecx = c.esp + 0x14u;  // 0054A467 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 0054A46B mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x0054A475);  // 0054A470 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0054A475 lea ecx, [esp+0x18]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0054A479 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0054A486);  // 0054A481 call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 0054A486 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 0054A48A pop edi
    c.esi = Pop(c);  // 0054A48B pop esi
    c.ebp = Pop(c);  // 0054A48C pop ebp
    W32(c.fs_base, c.ecx);  // 0054A48D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0054A494 pop ebx
    c.esp = c.esp + 0x2Cu;  // 0054A495 add esp, 0x2C
    return Ret(c);  // 0054A498 ret
}

// BroLvl_kassrine_SpawnHanomagDudes (00553C4D): calls the script interface's GScr_GetEntArray ("hanomag_dude"), the script interface's GScr_ForceSpawn, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrEnt_SetAnimname ("passenger1"), the script interface's ScrEnt_SetAnimname ("passenger2"), the script interface's ScrEnt_SetAnimname ("passenger3"), the script interface's ScrEnt_SetAnimname ("passenger4"), the script interface's ScrEnt_SetAnimname ("passenger5"), the script interface's ScrEnt_SetAnimname ("passenger6"), ScrField_Slot_B6ABDC5E ("tag_passenger1"), ScrField_Slot_B6ABDC5E ("tag_passenger2"), ScrField_Slot_B6ABDC5E ("tag_passenger3"), ScrField_Slot_B6ABDC5E ("tag_passenger4"), ScrField_Slot_B6ABDC5E ("tag_passenger5"), ScrField_Slot_B6ABDC5E ("tag_passenger6"), ScrField_hasweapon, BroScr_PutGunInHand, ScrField_Slot_B6ABDC5E, the script interface's GScr_LinkToTagWithOffset, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroScr_MagicBulletShieldDefault, BroLvl_kasserine_JumpOff; in an SEH frame, its script strings released
void BroLvl_kassrine_SpawnHanomagDudes(X86Context& c) {
    c.ecx = c.ecx;  // 00553C4D lea ecx, [ecx]
loc_00553C50:
    Push(c, c.edi);  // 00553C50 push edi
    c.eax = c.esp + 0x14u;  // 00553C51 lea eax, [esp+0x14]
    Push(c, 0x8043D8u);  // 00553C55 push 0x8043D8
    Push(c, c.eax);  // 00553C5A push eax
    CallAt(c, 0x0011A7D0, 0x00553C60);  // 00553C5B call 0x0011A7D0
    Push(c, c.ebp);  // 00553C60 push ebp
    Push(c, c.ebp);  // 00553C61 push ebp
    Push(c, c.ebp);  // 00553C62 push ebp
    Push(c, 0xD786B4Cu);  // 00553C63 push 0xD786B4C
    Push(c, c.eax);  // 00553C68 push eax
    W32(c.esp + 0x70u, c.ebp);  // 00553C69 mov [esp+0x70], ebp
    CallAt(c, R32(0x9221C4u), 0x00553C73);  // 00553C6D call [0x009221C4]
    c.esp = c.esp + 0x20u;  // 00553C73 add esp, 0x20
    c.ecx = c.esp + 0x10u;  // 00553C76 lea ecx, [esp+0x10]
    W32(c.esp + c.edi * 4 + 0x30u, c.eax);  // 00553C7A mov [esp+edi*4+0x30], eax
    W32(c.esp + 0x50u, c.esi);  // 00553C7E mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00553C87);  // 00553C82 call 0x0011D640
    c.eax = R32(c.esp + c.edi * 4 + 0x30u);  // 00553C87 mov eax, [esp+edi*4+0x30]
    Push(c, c.ebp);  // 00553C8B push ebp
    Push(c, c.eax);  // 00553C8C push eax
    CallAt(c, R32(0x922520u), 0x00553C93);  // 00553C8D call [0x00922520]
    Push(c, 0xCu);  // 00553C93 push 0x0C
    W32(c.esp + c.edi * 4 + 0x3Cu, c.eax);  // 00553C95 mov [esp+edi*4+0x3C], eax
    c.ebx = c.eax;  // 00553C99 mov ebx, eax
    CallAt(c, R32(0x922928u), 0x00553CA1);  // 00553C9B call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00553CA1 add esp, 0x0C
    if (c.eax != c.ebp) {  // 00553CA6 jz 0x00553CBA
        W32(c.eax, 0x7F5BA0u);  // 00553CA8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x531FB0u);  // 00553CAE mov dword ptr [eax+0x04], 0x531FB0
        W32(c.eax + 0x8u, c.ebx);  // 00553CB5 mov [eax+0x08], ebx
        goto loc_00553CBC;  // 00553CB8 jmp 0x00553CBC
    }
    c.eax = 0u;  // 00553CBA xor eax, eax
loc_00553CBC:
    Push(c, c.ebp);  // 00553CBC push ebp
    Push(c, c.eax);  // 00553CBD push eax
    Push(c, c.ebx);  // 00553CBE push ebx
    Push(c, c.ebp);  // 00553CBF push ebp
    Push(c, c.ebp);  // 00553CC0 push ebp
    Push(c, c.ebp);  // 00553CC1 push ebp
    CallAt(c, R32(0x92216Cu), 0x00553CC8);  // 00553CC2 call [0x0092216C]
    c.ebx = R32(c.esp + c.edi * 4 + 0x48u);  // 00553CC8 mov ebx, [esp+edi*4+0x48]
    Push(c, 0xCu);  // 00553CCC push 0x0C
    CallAt(c, R32(0x922928u), 0x00553CD4);  // 00553CCE call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00553CD4 add esp, 0x1C
    if (c.eax != c.ebp) {  // 00553CD9 jz 0x00553CED
        W32(c.eax, 0x7F5BA0u);  // 00553CDB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 00553CE1 mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.ebx);  // 00553CE8 mov [eax+0x08], ebx
        goto loc_00553CEF;  // 00553CEB jmp 0x00553CEF
    }
    c.eax = 0u;  // 00553CED xor eax, eax
loc_00553CEF:
    Push(c, c.ebp);  // 00553CEF push ebp
    Push(c, c.eax);  // 00553CF0 push eax
    Push(c, c.ebx);  // 00553CF1 push ebx
    Push(c, c.ebp);  // 00553CF2 push ebp
    Push(c, c.ebp);  // 00553CF3 push ebp
    Push(c, c.ebp);  // 00553CF4 push ebp
    CallAt(c, R32(0x92216Cu), 0x00553CFB);  // 00553CF5 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00553CFB add esp, 0x18
    c.edi = c.edi + 1u;  // 00553CFE inc edi
    c.eax = 0u;  // 00553CFF xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(0x6u)) ? 1u : 0u);  // 00553D04 setl al
    if (c.eax != c.ebp) goto loc_00553C50;  // 00553D09 jnz 0x00553C50
    Push(c, 0x7FC0B0u);  // 00553D0F push 0x7FC0B0
    c.ecx = c.esp + 0x14u;  // 00553D14 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00553D1D);  // 00553D18 call 0x0011EB50
    Push(c, c.ecx);  // 00553D1D push ecx
    c.edx = c.esp + 0x14u;  // 00553D1E lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00553D22 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00553D24 mov [esp+0x18], esp
    Push(c, c.edx);  // 00553D28 push edx
    W32(c.esp + 0x58u, 0x1u);  // 00553D29 mov dword ptr [esp+0x58], 0x01
    CallAt(c, 0x0011D5E0, 0x00553D36);  // 00553D31 call 0x0011D5E0
    c.edi = R32(c.esp + 0x34u);  // 00553D36 mov edi, [esp+0x34]
    Push(c, c.edi);  // 00553D3A push edi
    CallAt(c, R32(0x922C44u), 0x00553D41);  // 00553D3B call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00553D41 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00553D44 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.esi);  // 00553D48 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00553D51);  // 00553D4C call 0x0011D640
    Push(c, 0x7FC0A4u);  // 00553D51 push 0x7FC0A4
    c.ecx = c.esp + 0x14u;  // 00553D56 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00553D5F);  // 00553D5A call 0x0011EB50
    Push(c, c.ecx);  // 00553D5F push ecx
    c.eax = c.esp + 0x14u;  // 00553D60 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 00553D64 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00553D66 mov [esp+0x18], esp
    Push(c, c.eax);  // 00553D6A push eax
    W32(c.esp + 0x58u, 0x2u);  // 00553D6B mov dword ptr [esp+0x58], 0x02
    CallAt(c, 0x0011D5E0, 0x00553D78);  // 00553D73 call 0x0011D5E0
    c.ebx = R32(c.esp + 0x38u);  // 00553D78 mov ebx, [esp+0x38]
    Push(c, c.ebx);  // 00553D7C push ebx
    CallAt(c, R32(0x922C44u), 0x00553D83);  // 00553D7D call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00553D83 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00553D86 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.esi);  // 00553D8A mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00553D93);  // 00553D8E call 0x0011D640
    Push(c, 0x7FC088u);  // 00553D93 push 0x7FC088
    c.ecx = c.esp + 0x14u;  // 00553D98 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00553DA1);  // 00553D9C call 0x0011EB50
    Push(c, c.ecx);  // 00553DA1 push ecx
    c.edx = c.esp + 0x14u;  // 00553DA2 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00553DA6 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00553DA8 mov [esp+0x18], esp
    Push(c, c.edx);  // 00553DAC push edx
    W32(c.esp + 0x58u, 0x3u);  // 00553DAD mov dword ptr [esp+0x58], 0x03
    CallAt(c, 0x0011D5E0, 0x00553DBA);  // 00553DB5 call 0x0011D5E0
    c.ebp = R32(c.esp + 0x3Cu);  // 00553DBA mov ebp, [esp+0x3C]
    Push(c, c.ebp);  // 00553DBE push ebp
    CallAt(c, R32(0x922C44u), 0x00553DC5);  // 00553DBF call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00553DC5 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00553DC8 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.esi);  // 00553DCC mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00553DD5);  // 00553DD0 call 0x0011D640
    Push(c, 0x7FC07Cu);  // 00553DD5 push 0x7FC07C
    c.ecx = c.esp + 0x14u;  // 00553DDA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00553DE3);  // 00553DDE call 0x0011EB50
    Push(c, c.ecx);  // 00553DE3 push ecx
    c.eax = c.esp + 0x14u;  // 00553DE4 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 00553DE8 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00553DEA mov [esp+0x18], esp
    Push(c, c.eax);  // 00553DEE push eax
    W32(c.esp + 0x58u, 0x4u);  // 00553DEF mov dword ptr [esp+0x58], 0x04
    CallAt(c, 0x0011D5E0, 0x00553DFC);  // 00553DF7 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x40u);  // 00553DFC mov ecx, [esp+0x40]
    Push(c, c.ecx);  // 00553E00 push ecx
    CallAt(c, R32(0x922C44u), 0x00553E07);  // 00553E01 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00553E07 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00553E0A lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.esi);  // 00553E0E mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00553E17);  // 00553E12 call 0x0011D640
    Push(c, 0x7FC070u);  // 00553E17 push 0x7FC070
    c.ecx = c.esp + 0x14u;  // 00553E1C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00553E25);  // 00553E20 call 0x0011EB50
    Push(c, c.ecx);  // 00553E25 push ecx
    W32(c.esp + 0x54u, 0x5u);  // 00553E26 mov dword ptr [esp+0x54], 0x05
    c.ecx = c.esp;  // 00553E2E mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00553E30 mov [esp+0x18], esp
    c.edx = c.esp + 0x14u;  // 00553E34 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00553E38 push edx
    CallAt(c, 0x0011D5E0, 0x00553E3E);  // 00553E39 call 0x0011D5E0
    c.eax = R32(c.esp + 0x44u);  // 00553E3E mov eax, [esp+0x44]
    Push(c, c.eax);  // 00553E42 push eax
    CallAt(c, R32(0x922C44u), 0x00553E49);  // 00553E43 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00553E49 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00553E4C lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.esi);  // 00553E50 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00553E59);  // 00553E54 call 0x0011D640
    Push(c, 0x8043CCu);  // 00553E59 push 0x8043CC
    c.ecx = c.esp + 0x14u;  // 00553E5E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00553E67);  // 00553E62 call 0x0011EB50
    Push(c, c.ecx);  // 00553E67 push ecx
    c.edx = c.esp + 0x14u;  // 00553E68 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00553E6C mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00553E6E mov [esp+0x18], esp
    Push(c, c.edx);  // 00553E72 push edx
    W32(c.esp + 0x58u, 0x6u);  // 00553E73 mov dword ptr [esp+0x58], 0x06
    CallAt(c, 0x0011D5E0, 0x00553E80);  // 00553E7B call 0x0011D5E0
    c.eax = R32(c.esp + 0x48u);  // 00553E80 mov eax, [esp+0x48]
    Push(c, c.eax);  // 00553E84 push eax
    CallAt(c, R32(0x922C44u), 0x00553E8B);  // 00553E85 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00553E8B add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00553E8E lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.esi);  // 00553E92 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00553E9B);  // 00553E96 call 0x0011D640
    Push(c, 0x7FC0BCu);  // 00553E9B push 0x7FC0BC
    Push(c, c.ecx);  // 00553EA0 push ecx
    c.eax = c.esp;  // 00553EA1 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00553EA3 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 00553EA7 mov [eax], edi
    CallAt(c, 0x0012AD40, 0x00553EAE);  // 00553EA9 call 0x0012AD40
    c.esp = c.esp + 0x4u;  // 00553EAE add esp, 0x04
    c.ecx = c.eax;  // 00553EB1 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00553EB8);  // 00553EB3 call 0x0011DD20
    Push(c, 0x7F5C08u);  // 00553EB8 push 0x7F5C08
    Push(c, c.ecx);  // 00553EBD push ecx
    c.eax = c.esp;  // 00553EBE mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00553EC0 mov [esp+0x1C], esp
    W32(c.eax, c.ebx);  // 00553EC4 mov [eax], ebx
    CallAt(c, 0x0012AD40, 0x00553ECB);  // 00553EC6 call 0x0012AD40
    c.esp = c.esp + 0x4u;  // 00553ECB add esp, 0x04
    c.ecx = c.eax;  // 00553ECE mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00553ED5);  // 00553ED0 call 0x0011DD20
    Push(c, 0x7FC094u);  // 00553ED5 push 0x7FC094
    Push(c, c.ecx);  // 00553EDA push ecx
    c.eax = c.esp;  // 00553EDB mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00553EDD mov [esp+0x1C], esp
    W32(c.eax, c.ebp);  // 00553EE1 mov [eax], ebp
    CallAt(c, 0x0012AD40, 0x00553EE8);  // 00553EE3 call 0x0012AD40
    c.esp = c.esp + 0x4u;  // 00553EE8 add esp, 0x04
    c.ecx = c.eax;  // 00553EEB mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00553EF2);  // 00553EED call 0x0011DD20
    Push(c, 0x7F5BF8u);  // 00553EF2 push 0x7F5BF8
    Push(c, c.ecx);  // 00553EF7 push ecx
    c.ecx = R32(c.esp + 0x44u);  // 00553EF8 mov ecx, [esp+0x44]
    c.eax = c.esp;  // 00553EFC mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00553EFE mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00553F02 mov [eax], ecx
    CallAt(c, 0x0012AD40, 0x00553F09);  // 00553F04 call 0x0012AD40
    c.esp = c.esp + 0x4u;  // 00553F09 add esp, 0x04
    c.ecx = c.eax;  // 00553F0C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00553F13);  // 00553F0E call 0x0011DD20
    c.edx = R32(c.esp + 0x40u);  // 00553F13 mov edx, [esp+0x40]
    Push(c, 0x7F5BE8u);  // 00553F17 push 0x7F5BE8
    Push(c, c.ecx);  // 00553F1C push ecx
    c.eax = c.esp;  // 00553F1D mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00553F1F mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00553F23 mov [eax], edx
    CallAt(c, 0x0012AD40, 0x00553F2A);  // 00553F25 call 0x0012AD40
    c.esp = c.esp + 0x4u;  // 00553F2A add esp, 0x04
    c.ecx = c.eax;  // 00553F2D mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00553F34);  // 00553F2F call 0x0011DD20
    Push(c, 0x7F5BD8u);  // 00553F34 push 0x7F5BD8
    Push(c, c.ecx);  // 00553F39 push ecx
    c.ecx = R32(c.esp + 0x4Cu);  // 00553F3A mov ecx, [esp+0x4C]
    c.eax = c.esp;  // 00553F3E mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00553F40 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00553F44 mov [eax], ecx
    CallAt(c, 0x0012AD40, 0x00553F4B);  // 00553F46 call 0x0012AD40
    c.esp = c.esp + 0x4u;  // 00553F4B add esp, 0x04
    c.ecx = c.eax;  // 00553F4E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00553F55);  // 00553F50 call 0x0011DD20
    c.ebx = R32(c.esp + 0x58u);  // 00553F55 mov ebx, [esp+0x58]
    c.esi = 0u;  // 00553F59 xor esi, esi
    c.ebp = 0x36B1A5u;  // 00553F5B mov ebp, 0x36B1A5
loc_00553F60:
    c.edx = R32(c.esp + c.esi * 4 + 0x30u);  // 00553F60 mov edx, [esp+esi*4+0x30]
    Push(c, c.ecx);  // 00553F64 push ecx
    c.eax = c.esp;  // 00553F65 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00553F67 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00553F6B mov [eax], edx
    CallAt(c, 0x001951F0, 0x00553F72);  // 00553F6D call 0x001951F0
    c.esp = c.esp + 0x4u;  // 00553F72 add esp, 0x04
    Push(c, c.ebp);  // 00553F75 push ebp
    Push(c, c.ecx);  // 00553F76 push ecx
    c.ecx = R32(c.esp + c.esi * 4 + 0x38u);  // 00553F77 mov ecx, [esp+esi*4+0x38]
    W32(c.eax, 0x0u);  // 00553F7B mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 00553F81 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00553F83 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00553F87 mov [eax], ecx
    CallAt(c, 0x001AD3F0, 0x00553F8E);  // 00553F89 call 0x001AD3F0
    c.xmm[0] = X86Xmm{};  // 00553F8E xorps xmm0, xmm0
    c.edx = R32(c.esp + c.esi * 4 + 0x38u);  // 00553F91 mov edx, [esp+esi*4+0x38]
    c.esp = c.esp + 0x4u;  // 00553F95 add esp, 0x04
    c.eax = c.esp;  // 00553F98 mov eax, esp
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00553F9A movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00553FA0 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00553FA6 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00553FAC movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00553FB2 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00553FB8 movss [esp+0x30], xmm0
    W32(c.esp + 0x18u, c.esp);  // 00553FBE mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00553FC2 mov [eax], edx
    CallAt(c, 0x0012AD40, 0x00553FC9);  // 00553FC4 call 0x0012AD40
    Push(c, 0x0u);  // 00553FC9 push 0x00
    c.ecx = c.esp + 0x20u;  // 00553FCB lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00553FCF push ecx
    c.edx = c.esp + 0x30u;  // 00553FD0 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00553FD4 push edx
    Push(c, c.eax);  // 00553FD5 push eax
    c.eax = R32(c.esp + c.esi * 4 + 0x44u);  // 00553FD6 mov eax, [esp+esi*4+0x44]
    Push(c, c.ebx);  // 00553FDA push ebx
    Push(c, c.eax);  // 00553FDB push eax
    CallAt(c, R32(0x9224F4u), 0x00553FE2);  // 00553FDC call [0x009224F4]
    c.edi = R32(c.esp + c.esi * 4 + 0x4Cu);  // 00553FE2 mov edi, [esp+esi*4+0x4C]
    Push(c, 0x14u);  // 00553FE6 push 0x14
    CallAt(c, R32(0x922928u), 0x00553FEE);  // 00553FE8 call [0x00922928]
    c.esp = c.esp + 0x20u;  // 00553FEE add esp, 0x20
    if (c.eax != 0) {  // 00553FF3 jz 0x0055400D
        W32(c.eax, 0x7F4C8Cu);  // 00553FF5 mov dword ptr [eax], 0x7F4C8C
        W32(c.eax + 0x4u, 0x550560u);  // 00553FFB mov dword ptr [eax+0x04], 0x550560
        W32(c.eax + 0x8u, c.edi);  // 00554002 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 00554005 mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.ebx);  // 00554008 mov [eax+0x10], ebx
        goto loc_0055400F;  // 0055400B jmp 0x0055400F
    }
    c.eax = 0u;  // 0055400D xor eax, eax
loc_0055400F:
    Push(c, 0x0u);  // 0055400F push 0x00
    Push(c, c.eax);  // 00554011 push eax
    Push(c, c.edi);  // 00554012 push edi
    Push(c, 0x0u);  // 00554013 push 0x00
    Push(c, 0x0u);  // 00554015 push 0x00
    Push(c, 0x0u);  // 00554017 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055401F);  // 00554019 call [0x0092216C]
    c.ecx = R32(0x921E04u);  // 0055401F mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x8C0u);  // 00554025 mov eax, [ecx+0x8C0]
    c.esp = c.esp + 0x18u;  // 0055402B add esp, 0x18
    if (c.eax != 0x2u) goto loc_0055406D;  // 00554031 jnz 0x0055406D
    c.edi = R32(c.esp + c.esi * 4 + 0x30u);  // 00554033 mov edi, [esp+esi*4+0x30]
    Push(c, 0xCu);  // 00554037 push 0x0C
    CallAt(c, R32(0x922928u), 0x0055403F);  // 00554039 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055403F add esp, 0x04
    if (c.eax != 0) {  // 00554044 jz 0x00554058
        W32(c.eax, 0x7F5BA0u);  // 00554046 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5324E0u);  // 0055404C mov dword ptr [eax+0x04], 0x5324E0
        W32(c.eax + 0x8u, c.edi);  // 00554053 mov [eax+0x08], edi
        goto loc_0055405A;  // 00554056 jmp 0x0055405A
    }
    c.eax = 0u;  // 00554058 xor eax, eax
loc_0055405A:
    Push(c, 0x0u);  // 0055405A push 0x00
    Push(c, c.eax);  // 0055405C push eax
    Push(c, c.edi);  // 0055405D push edi
    Push(c, 0x0u);  // 0055405E push 0x00
    Push(c, 0x0u);  // 00554060 push 0x00
    Push(c, 0x0u);  // 00554062 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055406A);  // 00554064 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055406A add esp, 0x18
loc_0055406D:
    c.esi = c.esi + 1u;  // 0055406D inc esi
    if (int32_t(c.esi) < int32_t(0x6u)) goto loc_00553F60;  // 00554071 jl 0x00553F60
    c.ecx = R32(c.esp + 0x48u);  // 00554077 mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 0055407B pop edi
    c.esi = Pop(c);  // 0055407C pop esi
    c.ebp = Pop(c);  // 0055407D pop ebp
    W32(c.fs_base, c.ecx);  // 0055407E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00554085 pop ebx
    c.esp = c.esp + 0x44u;  // 00554086 add esp, 0x44
    return Ret(c);  // 00554089 ret
}

}  // namespace
}  // namespace decomp

namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// LevelScript_kasserine_AnimHandles_generic_human (00537020): no calls: works on its arguments and the words they point to
static void LevelScript_kasserine_AnimHandles_generic_human(X86Context& c) {
    if (c.ecx <= 0x41980071u) {  // 00537026 jnbe 0x0053725D
        if (c.ecx != 0x41980071u) {  // 0053702C jz 0x00537242
            if (c.ecx <= 0x2EFA699Bu) {  // 00537038 jnbe 0x00537162
                if (c.ecx != 0x2EFA699Bu) {  // 0053703E jz 0x00537147
                    if (c.ecx <= 0xBDBEC2Cu) {  // 0053704A jnbe 0x005370DA
                        if (c.ecx != 0xBDBEC2Cu) {  // 00537050 jz 0x005370BF
                            if (c.ecx != 0xB58F6u) {  // 00537058 jz 0x005370A4
                                if (c.ecx != 0x1D5F0BEu) {  // 00537060 jz 0x00537089
                                    if (c.ecx != 0x5E488CEu) goto loc_0053740C;  // 00537068 jnz 0x0053740C
                                    if (c.eax != 0) {  // 00537070 jz 0x00537080
                                        c.ecx = R32(0x8C8ED4u);  // 00537072 mov ecx, [0x008C8ED4]
                                        W32(c.eax, c.ecx);  // 00537078 mov [eax], ecx
                                        c.eax = R32(0x8C8ED4u);  // 0053707A mov eax, [0x008C8ED4]
                                        return Ret(c);  // 0053707F ret
                                    }
                                    W32(0x8C8ED4u, c.edx);  // 00537080 mov [0x008C8ED4], edx
                                    c.eax = c.edx;  // 00537086 mov eax, edx
                                    return Ret(c);  // 00537088 ret
                                }
                                if (c.eax != 0) {  // 0053708B jz 0x0053709B
                                    c.edx = R32(0x8C8E50u);  // 0053708D mov edx, [0x008C8E50]
                                    W32(c.eax, c.edx);  // 00537093 mov [eax], edx
                                    c.eax = R32(0x8C8E50u);  // 00537095 mov eax, [0x008C8E50]
                                    return Ret(c);  // 0053709A ret
                                }
                                W32(0x8C8E50u, c.edx);  // 0053709B mov [0x008C8E50], edx
                                c.eax = c.edx;  // 005370A1 mov eax, edx
                                return Ret(c);  // 005370A3 ret
                            }
                            if (c.eax != 0) {  // 005370A6 jz 0x005370B6
                                c.ecx = R32(0x8C8F04u);  // 005370A8 mov ecx, [0x008C8F04]
                                W32(c.eax, c.ecx);  // 005370AE mov [eax], ecx
                                c.eax = R32(0x8C8F04u);  // 005370B0 mov eax, [0x008C8F04]
                                return Ret(c);  // 005370B5 ret
                            }
                            W32(0x8C8F04u, c.edx);  // 005370B6 mov [0x008C8F04], edx
                            c.eax = c.edx;  // 005370BC mov eax, edx
                            return Ret(c);  // 005370BE ret
                        }
                        if (c.eax != 0) {  // 005370C1 jz 0x005370D1
                            c.edx = R32(0x8C8EF8u);  // 005370C3 mov edx, [0x008C8EF8]
                            W32(c.eax, c.edx);  // 005370C9 mov [eax], edx
                            c.eax = R32(0x8C8EF8u);  // 005370CB mov eax, [0x008C8EF8]
                            return Ret(c);  // 005370D0 ret
                        }
                        W32(0x8C8EF8u, c.edx);  // 005370D1 mov [0x008C8EF8], edx
                        c.eax = c.edx;  // 005370D7 mov eax, edx
                        return Ret(c);  // 005370D9 ret
                    }
                    if (c.ecx != 0x2288E7E5u) {  // 005370E0 jz 0x0053712C
                        if (c.ecx != 0x2958533Fu) {  // 005370E8 jz 0x00537111
                            if (c.ecx != 0x2EFA689Bu) goto loc_0053740C;  // 005370F0 jnz 0x0053740C
                            if (c.eax != 0) {  // 005370F8 jz 0x00537108
                                c.ecx = R32(0x8C8E74u);  // 005370FA mov ecx, [0x008C8E74]
                                W32(c.eax, c.ecx);  // 00537100 mov [eax], ecx
                                c.eax = R32(0x8C8E74u);  // 00537102 mov eax, [0x008C8E74]
                                return Ret(c);  // 00537107 ret
                            }
                            W32(0x8C8E74u, c.edx);  // 00537108 mov [0x008C8E74], edx
                            c.eax = c.edx;  // 0053710E mov eax, edx
                            return Ret(c);  // 00537110 ret
                        }
                        if (c.eax != 0) {  // 00537113 jz 0x00537123
                            c.edx = R32(0x8C8F34u);  // 00537115 mov edx, [0x008C8F34]
                            W32(c.eax, c.edx);  // 0053711B mov [eax], edx
                            c.eax = R32(0x8C8F34u);  // 0053711D mov eax, [0x008C8F34]
                            return Ret(c);  // 00537122 ret
                        }
                        W32(0x8C8F34u, c.edx);  // 00537123 mov [0x008C8F34], edx
                        c.eax = c.edx;  // 00537129 mov eax, edx
                        return Ret(c);  // 0053712B ret
                    }
                    if (c.eax != 0) {  // 0053712E jz 0x0053713E
                        c.ecx = R32(0x8C8F10u);  // 00537130 mov ecx, [0x008C8F10]
                        W32(c.eax, c.ecx);  // 00537136 mov [eax], ecx
                        c.eax = R32(0x8C8F10u);  // 00537138 mov eax, [0x008C8F10]
                        return Ret(c);  // 0053713D ret
                    }
                    W32(0x8C8F10u, c.edx);  // 0053713E mov [0x008C8F10], edx
                    c.eax = c.edx;  // 00537144 mov eax, edx
                    return Ret(c);  // 00537146 ret
                }
                if (c.eax != 0) {  // 00537149 jz 0x00537159
                    c.edx = R32(0x8C8E80u);  // 0053714B mov edx, [0x008C8E80]
                    W32(c.eax, c.edx);  // 00537151 mov [eax], edx
                    c.eax = R32(0x8C8E80u);  // 00537153 mov eax, [0x008C8E80]
                    return Ret(c);  // 00537158 ret
                }
                W32(0x8C8E80u, c.edx);  // 00537159 mov [0x008C8E80], edx
                c.eax = c.edx;  // 0053715F mov eax, edx
                return Ret(c);  // 00537161 ret
            }
            if (c.ecx <= 0x2EFA6F9Bu) {  // 00537168 jnbe 0x005371F8
                if (c.ecx != 0x2EFA6F9Bu) {  // 0053716E jz 0x005371DD
                    if (c.ecx != 0x2EFA6B9Bu) {  // 00537176 jz 0x005371C2
                        if (c.ecx != 0x2EFA6C9Bu) {  // 0053717E jz 0x005371A7
                            if (c.ecx != 0x2EFA6E9Bu) goto loc_0053740C;  // 00537186 jnz 0x0053740C
                            if (c.eax != 0) {  // 0053718E jz 0x0053719E
                                c.ecx = R32(0x8C8E8Cu);  // 00537190 mov ecx, [0x008C8E8C]
                                W32(c.eax, c.ecx);  // 00537196 mov [eax], ecx
                                c.eax = R32(0x8C8E8Cu);  // 00537198 mov eax, [0x008C8E8C]
                                return Ret(c);  // 0053719D ret
                            }
                            W32(0x8C8E8Cu, c.edx);  // 0053719E mov [0x008C8E8C], edx
                            c.eax = c.edx;  // 005371A4 mov eax, edx
                            return Ret(c);  // 005371A6 ret
                        }
                        if (c.eax != 0) {  // 005371A9 jz 0x005371B9
                            c.edx = R32(0x8C8EA4u);  // 005371AB mov edx, [0x008C8EA4]
                            W32(c.eax, c.edx);  // 005371B1 mov [eax], edx
                            c.eax = R32(0x8C8EA4u);  // 005371B3 mov eax, [0x008C8EA4]
                            return Ret(c);  // 005371B8 ret
                        }
                        W32(0x8C8EA4u, c.edx);  // 005371B9 mov [0x008C8EA4], edx
                        c.eax = c.edx;  // 005371BF mov eax, edx
                        return Ret(c);  // 005371C1 ret
                    }
                    if (c.eax != 0) {  // 005371C4 jz 0x005371D4
                        c.ecx = R32(0x8C8E68u);  // 005371C6 mov ecx, [0x008C8E68]
                        W32(c.eax, c.ecx);  // 005371CC mov [eax], ecx
                        c.eax = R32(0x8C8E68u);  // 005371CE mov eax, [0x008C8E68]
                        return Ret(c);  // 005371D3 ret
                    }
                    W32(0x8C8E68u, c.edx);  // 005371D4 mov [0x008C8E68], edx
                    c.eax = c.edx;  // 005371DA mov eax, edx
                    return Ret(c);  // 005371DC ret
                }
                if (c.eax != 0) {  // 005371DF jz 0x005371EF
                    c.edx = R32(0x8C8E98u);  // 005371E1 mov edx, [0x008C8E98]
                    W32(c.eax, c.edx);  // 005371E7 mov [eax], edx
                    c.eax = R32(0x8C8E98u);  // 005371E9 mov eax, [0x008C8E98]
                    return Ret(c);  // 005371EE ret
                }
                W32(0x8C8E98u, c.edx);  // 005371EF mov [0x008C8E98], edx
                c.eax = c.edx;  // 005371F5 mov eax, edx
                return Ret(c);  // 005371F7 ret
            }
            if (c.ecx != 0x318F3039u) {  // 005371FE jz 0x00537227
                if (c.ecx != 0x318FB590u) goto loc_0053740C;  // 00537206 jnz 0x0053740C
                if (c.eax != 0) {  // 0053720E jz 0x0053721E
                    c.ecx = R32(0x8C8EC8u);  // 00537210 mov ecx, [0x008C8EC8]
                    W32(c.eax, c.ecx);  // 00537216 mov [eax], ecx
                    c.eax = R32(0x8C8EC8u);  // 00537218 mov eax, [0x008C8EC8]
                    return Ret(c);  // 0053721D ret
                }
                W32(0x8C8EC8u, c.edx);  // 0053721E mov [0x008C8EC8], edx
                c.eax = c.edx;  // 00537224 mov eax, edx
                return Ret(c);  // 00537226 ret
            }
            if (c.eax != 0) {  // 00537229 jz 0x00537239
                c.edx = R32(0x8C8EBCu);  // 0053722B mov edx, [0x008C8EBC]
                W32(c.eax, c.edx);  // 00537231 mov [eax], edx
                c.eax = R32(0x8C8EBCu);  // 00537233 mov eax, [0x008C8EBC]
                return Ret(c);  // 00537238 ret
            }
            W32(0x8C8EBCu, c.edx);  // 00537239 mov [0x008C8EBC], edx
            c.eax = c.edx;  // 0053723F mov eax, edx
            return Ret(c);  // 00537241 ret
        }
        if (c.eax != 0) {  // 00537244 jz 0x00537254
            c.ecx = R32(0x8C8F70u);  // 00537246 mov ecx, [0x008C8F70]
            W32(c.eax, c.ecx);  // 0053724C mov [eax], ecx
            c.eax = R32(0x8C8F70u);  // 0053724E mov eax, [0x008C8F70]
            return Ret(c);  // 00537253 ret
        }
        W32(0x8C8F70u, c.edx);  // 00537254 mov [0x008C8F70], edx
        c.eax = c.edx;  // 0053725A mov eax, edx
        return Ret(c);  // 0053725C ret
    }
    if (c.ecx <= 0xA03FA138u) {  // 00537263 jnbe 0x0053736A
        if (c.ecx != 0xA03FA138u) {  // 00537269 jz 0x0053734F
            if (c.ecx <= 0x6886086Bu) {  // 00537275 jnbe 0x00537305
                if (c.ecx != 0x6886086Bu) {  // 0053727B jz 0x005372EA
                    if (c.ecx != 0x57A2225Bu) {  // 00537283 jz 0x005372CF
                        if (c.ecx != 0x6356BCB1u) {  // 0053728B jz 0x005372B4
                            if (c.ecx != 0x63D89DF5u) goto loc_0053740C;  // 00537293 jnz 0x0053740C
                            if (c.eax != 0) {  // 0053729B jz 0x005372AB
                                c.edx = R32(0x8C8E5Cu);  // 0053729D mov edx, [0x008C8E5C]
                                W32(c.eax, c.edx);  // 005372A3 mov [eax], edx
                                c.eax = R32(0x8C8E5Cu);  // 005372A5 mov eax, [0x008C8E5C]
                                return Ret(c);  // 005372AA ret
                            }
                            W32(0x8C8E5Cu, c.edx);  // 005372AB mov [0x008C8E5C], edx
                            c.eax = c.edx;  // 005372B1 mov eax, edx
                            return Ret(c);  // 005372B3 ret
                        }
                        if (c.eax != 0) {  // 005372B6 jz 0x005372C6
                            c.ecx = R32(0x8C8EE0u);  // 005372B8 mov ecx, [0x008C8EE0]
                            W32(c.eax, c.ecx);  // 005372BE mov [eax], ecx
                            c.eax = R32(0x8C8EE0u);  // 005372C0 mov eax, [0x008C8EE0]
                            return Ret(c);  // 005372C5 ret
                        }
                        W32(0x8C8EE0u, c.edx);  // 005372C6 mov [0x008C8EE0], edx
                        c.eax = c.edx;  // 005372CC mov eax, edx
                        return Ret(c);  // 005372CE ret
                    }
                    if (c.eax != 0) {  // 005372D1 jz 0x005372E1
                        c.edx = R32(0x8C8F1Cu);  // 005372D3 mov edx, [0x008C8F1C]
                        W32(c.eax, c.edx);  // 005372D9 mov [eax], edx
                        c.eax = R32(0x8C8F1Cu);  // 005372DB mov eax, [0x008C8F1C]
                        return Ret(c);  // 005372E0 ret
                    }
                    W32(0x8C8F1Cu, c.edx);  // 005372E1 mov [0x008C8F1C], edx
                    c.eax = c.edx;  // 005372E7 mov eax, edx
                    return Ret(c);  // 005372E9 ret
                }
                if (c.eax != 0) {  // 005372EC jz 0x005372FC
                    c.ecx = R32(0x8C8EECu);  // 005372EE mov ecx, [0x008C8EEC]
                    W32(c.eax, c.ecx);  // 005372F4 mov [eax], ecx
                    c.eax = R32(0x8C8EECu);  // 005372F6 mov eax, [0x008C8EEC]
                    return Ret(c);  // 005372FB ret
                }
                W32(0x8C8EECu, c.edx);  // 005372FC mov [0x008C8EEC], edx
                c.eax = c.edx;  // 00537302 mov eax, edx
                return Ret(c);  // 00537304 ret
            }
            if (c.ecx != 0x743FFDECu) {  // 0053730B jz 0x00537334
                if (c.ecx != 0x95CE7243u) goto loc_0053740C;  // 00537313 jnz 0x0053740C
                if (c.eax != 0) {  // 0053731B jz 0x0053732B
                    c.edx = R32(0x8C8F58u);  // 0053731D mov edx, [0x008C8F58]
                    W32(c.eax, c.edx);  // 00537323 mov [eax], edx
                    c.eax = R32(0x8C8F58u);  // 00537325 mov eax, [0x008C8F58]
                    return Ret(c);  // 0053732A ret
                }
                W32(0x8C8F58u, c.edx);  // 0053732B mov [0x008C8F58], edx
                c.eax = c.edx;  // 00537331 mov eax, edx
                return Ret(c);  // 00537333 ret
            }
            if (c.eax != 0) {  // 00537336 jz 0x00537346
                c.ecx = R32(0x8C8F7Cu);  // 00537338 mov ecx, [0x008C8F7C]
                W32(c.eax, c.ecx);  // 0053733E mov [eax], ecx
                c.eax = R32(0x8C8F7Cu);  // 00537340 mov eax, [0x008C8F7C]
                return Ret(c);  // 00537345 ret
            }
            W32(0x8C8F7Cu, c.edx);  // 00537346 mov [0x008C8F7C], edx
            c.eax = c.edx;  // 0053734C mov eax, edx
            return Ret(c);  // 0053734E ret
        }
        if (c.eax != 0) {  // 00537351 jz 0x00537361
            c.edx = R32(0x8C8F94u);  // 00537353 mov edx, [0x008C8F94]
            W32(c.eax, c.edx);  // 00537359 mov [eax], edx
            c.eax = R32(0x8C8F94u);  // 0053735B mov eax, [0x008C8F94]
            return Ret(c);  // 00537360 ret
        }
        W32(0x8C8F94u, c.edx);  // 00537361 mov [0x008C8F94], edx
        c.eax = c.edx;  // 00537367 mov eax, edx
        return Ret(c);  // 00537369 ret
    }
    if (c.ecx <= 0xE59CE6A0u) {  // 00537370 jnbe 0x005373FC
        if (c.ecx != 0xE59CE6A0u) {  // 00537376 jz 0x005373E1
            if (c.ecx != 0xA5AD0D31u) {  // 0053737E jz 0x005373C6
                if (c.ecx != 0xA946429Du) {  // 00537386 jz 0x005373AB
                    if (c.ecx != 0xBA483175u) goto loc_0053740C;  // 0053738E jnz 0x0053740C
                    if (c.eax != 0) {  // 00537392 jz 0x005373A2
                        c.ecx = R32(0x8C8F88u);  // 00537394 mov ecx, [0x008C8F88]
                        W32(c.eax, c.ecx);  // 0053739A mov [eax], ecx
                        c.eax = R32(0x8C8F88u);  // 0053739C mov eax, [0x008C8F88]
                        return Ret(c);  // 005373A1 ret
                    }
                    W32(0x8C8F88u, c.edx);  // 005373A2 mov [0x008C8F88], edx
                    c.eax = c.edx;  // 005373A8 mov eax, edx
                    return Ret(c);  // 005373AA ret
                }
                if (c.eax != 0) {  // 005373AD jz 0x005373BD
                    c.edx = R32(0x8C8F4Cu);  // 005373AF mov edx, [0x008C8F4C]
                    W32(c.eax, c.edx);  // 005373B5 mov [eax], edx
                    c.eax = R32(0x8C8F4Cu);  // 005373B7 mov eax, [0x008C8F4C]
                    return Ret(c);  // 005373BC ret
                }
                W32(0x8C8F4Cu, c.edx);  // 005373BD mov [0x008C8F4C], edx
                c.eax = c.edx;  // 005373C3 mov eax, edx
                return Ret(c);  // 005373C5 ret
            }
            if (c.eax != 0) {  // 005373C8 jz 0x005373D8
                c.ecx = R32(0x8C8F28u);  // 005373CA mov ecx, [0x008C8F28]
                W32(c.eax, c.ecx);  // 005373D0 mov [eax], ecx
                c.eax = R32(0x8C8F28u);  // 005373D2 mov eax, [0x008C8F28]
                return Ret(c);  // 005373D7 ret
            }
            W32(0x8C8F28u, c.edx);  // 005373D8 mov [0x008C8F28], edx
            c.eax = c.edx;  // 005373DE mov eax, edx
            return Ret(c);  // 005373E0 ret
        }
        if (c.eax != 0) {  // 005373E3 jz 0x005373F3
            c.edx = R32(0x8C8EB0u);  // 005373E5 mov edx, [0x008C8EB0]
            W32(c.eax, c.edx);  // 005373EB mov [eax], edx
            c.eax = R32(0x8C8EB0u);  // 005373ED mov eax, [0x008C8EB0]
            return Ret(c);  // 005373F2 ret
        }
        W32(0x8C8EB0u, c.edx);  // 005373F3 mov [0x008C8EB0], edx
        c.eax = c.edx;  // 005373F9 mov eax, edx
        return Ret(c);  // 005373FB ret
    }
    if (c.ecx == 0xF5D44BE0u) goto loc_0053742A;  // 00537402 jz 0x0053742A
    if (c.ecx == 0xFE04FF3Au) goto loc_0053740F;  // 0053740A jz 0x0053740F
loc_0053740C:
    c.eax = 0u;  // 0053740C xor eax, eax
    return Ret(c);  // 0053740E ret
loc_0053740F:
    if (c.eax != 0) {  // 00537411 jz 0x00537421
        c.ecx = R32(0x8C8F40u);  // 00537413 mov ecx, [0x008C8F40]
        W32(c.eax, c.ecx);  // 00537419 mov [eax], ecx
        c.eax = R32(0x8C8F40u);  // 0053741B mov eax, [0x008C8F40]
        return Ret(c);  // 00537420 ret
    }
    W32(0x8C8F40u, c.edx);  // 00537421 mov [0x008C8F40], edx
    c.eax = c.edx;  // 00537427 mov eax, edx
    return Ret(c);  // 00537429 ret
loc_0053742A:
    if (c.eax != 0) {  // 0053742C jz 0x0053743C
        c.edx = R32(0x8C8F64u);  // 0053742E mov edx, [0x008C8F64]
        W32(c.eax, c.edx);  // 00537434 mov [eax], edx
        c.eax = R32(0x8C8F64u);  // 00537436 mov eax, [0x008C8F64]
        return Ret(c);  // 0053743B ret
    }
    W32(0x8C8F64u, c.edx);  // 0053743C mov [0x008C8F64], edx
    c.eax = c.edx;  // 00537442 mov eax, edx
    return Ret(c);  // 00537444 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00537020) { decomp::exact::LevelScript_kasserine_AnimHandles_generic_human(ctx); }
DECOMP_FUNC(0054A0A0) { decomp::BroLvl_kasserine_Event2OverwatchGroup(ctx); }
DECOMP_FUNC(00553C4D) { decomp::BroLvl_kassrine_SpawnHanomagDudes(ctx); }
