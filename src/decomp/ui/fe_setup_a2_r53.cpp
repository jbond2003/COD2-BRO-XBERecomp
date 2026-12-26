// ui / fe_setup, agent 2 round 53: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
// tools/decomp/draft.py (each line keeps the instruction it comes from): the same registers, pushes and return addresses as
// the game. How each was checked is in its row of the batch table.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// FE_SetupControllerConfigMenu (00328210): the controller setup page put together: title, choice buttons, their texts and the help bar found in the panel by name, the words set and the text boxes built
void FE_SetupControllerConfigMenu(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00328210 push ecx
    Push(c, c.ebx);  // 00328211 push ebx
    Push(c, c.ebp);  // 00328212 push ebp
    Push(c, c.edi);  // 00328213 push edi
    c.edi = c.eax;  // 00328214 mov edi, eax
    Push(c, 0x2u);  // 00328216 push 0x02
    W32(c.esi + 0x34u, c.edi);  // 00328218 mov [esi+0x34], edi
    CallAt(c, 0x00310070, 0x00328220);  // 0032821B call 0x00310070
    c.eax = R32(c.esi + 0x34u);  // 00328220 mov eax, [esi+0x34]
    c.edi = R32(c.esi);  // 00328223 mov edi, [esi]
    Push(c, 0x0u);  // 00328225 push 0x00
    Push(c, c.eax);  // 00328227 push eax
    c.ebx = 0x82C858u;  // 00328228 mov ebx, 0x82C858
    CallAt(c, 0x003215C0, 0x00328232);  // 0032822D call 0x003215C0
    Push(c, c.eax);  // 00328232 push eax
    Push(c, 0x0u);  // 00328233 push 0x00
    c.ecx = c.esi;  // 00328235 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x0032823A);  // 00328237 call [edi+0x04]
    c.ecx = R32(c.esi + 0x34u);  // 0032823A mov ecx, [esi+0x34]
    c.edi = R32(c.esi);  // 0032823D mov edi, [esi]
    Push(c, 0x0u);  // 0032823F push 0x00
    Push(c, c.ecx);  // 00328241 push ecx
    c.ebx = 0x82C84Cu;  // 00328242 mov ebx, 0x82C84C
    CallAt(c, 0x003215C0, 0x0032824C);  // 00328247 call 0x003215C0
    Push(c, c.eax);  // 0032824C push eax
    Push(c, 0x1u);  // 0032824D push 0x01
    c.ecx = c.esi;  // 0032824F mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00328254);  // 00328251 call [edi+0x04]
    c.edx = R32(c.esi + 0x34u);  // 00328254 mov edx, [esi+0x34]
    c.edi = R32(c.esi);  // 00328257 mov edi, [esi]
    Push(c, 0x0u);  // 00328259 push 0x00
    Push(c, c.edx);  // 0032825B push edx
    c.ebx = 0x82C83Cu;  // 0032825C mov ebx, 0x82C83C
    CallAt(c, 0x003215C0, 0x00328266);  // 00328261 call 0x003215C0
    Push(c, c.eax);  // 00328266 push eax
    Push(c, 0x2u);  // 00328267 push 0x02
    c.ecx = c.esi;  // 00328269 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x0032826E);  // 0032826B call [edi+0x04]
    c.eax = R32(c.esi + 0x34u);  // 0032826E mov eax, [esi+0x34]
    c.edi = R32(c.esi);  // 00328271 mov edi, [esi]
    Push(c, 0x0u);  // 00328273 push 0x00
    Push(c, c.eax);  // 00328275 push eax
    c.ebx = 0x82C1B4u;  // 00328276 mov ebx, 0x82C1B4
    CallAt(c, 0x003215C0, 0x00328280);  // 0032827B call 0x003215C0
    Push(c, c.eax);  // 00328280 push eax
    Push(c, 0x3u);  // 00328281 push 0x03
    c.ecx = c.esi;  // 00328283 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00328288);  // 00328285 call [edi+0x04]
    c.ecx = R32(c.esi + 0x34u);  // 00328288 mov ecx, [esi+0x34]
    c.edi = R32(c.esi);  // 0032828B mov edi, [esi]
    Push(c, 0x0u);  // 0032828D push 0x00
    Push(c, c.ecx);  // 0032828F push ecx
    c.ebx = 0x82C1A4u;  // 00328290 mov ebx, 0x82C1A4
    CallAt(c, 0x003215C0, 0x0032829A);  // 00328295 call 0x003215C0
    Push(c, c.eax);  // 0032829A push eax
    Push(c, 0x4u);  // 0032829B push 0x04
    c.ecx = c.esi;  // 0032829D mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x003282A2);  // 0032829F call [edi+0x04]
    c.edx = R32(c.esi + 0x34u);  // 003282A2 mov edx, [esi+0x34]
    c.edi = R32(c.esi);  // 003282A5 mov edi, [esi]
    Push(c, 0x0u);  // 003282A7 push 0x00
    Push(c, c.edx);  // 003282A9 push edx
    c.ebx = 0x82C2DCu;  // 003282AA mov ebx, 0x82C2DC
    CallAt(c, 0x003215C0, 0x003282B4);  // 003282AF call 0x003215C0
    Push(c, c.eax);  // 003282B4 push eax
    Push(c, 0x5u);  // 003282B5 push 0x05
    c.ecx = c.esi;  // 003282B7 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x003282BC);  // 003282B9 call [edi+0x04]
    c.eax = R32(c.esi + 0x34u);  // 003282BC mov eax, [esi+0x34]
    c.edi = R32(c.esi);  // 003282BF mov edi, [esi]
    Push(c, 0x0u);  // 003282C1 push 0x00
    Push(c, c.eax);  // 003282C3 push eax
    c.ebx = 0x82C2D0u;  // 003282C4 mov ebx, 0x82C2D0
    CallAt(c, 0x003215C0, 0x003282CE);  // 003282C9 call 0x003215C0
    Push(c, c.eax);  // 003282CE push eax
    Push(c, 0x6u);  // 003282CF push 0x06
    c.ecx = c.esi;  // 003282D1 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x003282D6);  // 003282D3 call [edi+0x04]
    c.ecx = R32(c.esi + 0x4u);  // 003282D6 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx);  // 003282D9 mov ecx, [ecx]
    c.edx = R32(c.ecx);  // 003282DB mov edx, [ecx]
    Push(c, 0x82C7B0u);  // 003282DD push 0x82C7B0
    CallAt(c, R32(c.edx + 0x30u), 0x003282E5);  // 003282E2 call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 003282E5 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 003282E8 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx);  // 003282EB mov edx, [ecx]
    Push(c, 0x82C798u);  // 003282ED push 0x82C798
    CallAt(c, R32(c.edx + 0x30u), 0x003282F5);  // 003282F2 call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 003282F5 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 003282F8 mov ecx, [eax+0x08]
    c.edx = R32(c.ecx);  // 003282FB mov edx, [ecx]
    Push(c, 0x82C780u);  // 003282FD push 0x82C780
    CallAt(c, R32(c.edx + 0x30u), 0x00328305);  // 00328302 call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00328305 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0xCu);  // 00328308 mov ecx, [eax+0x0C]
    c.edx = R32(c.ecx);  // 0032830B mov edx, [ecx]
    Push(c, 0x82C768u);  // 0032830D push 0x82C768
    CallAt(c, R32(c.edx + 0x30u), 0x00328315);  // 00328312 call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00328315 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x10u);  // 00328318 mov ecx, [eax+0x10]
    c.edx = R32(c.ecx);  // 0032831B mov edx, [ecx]
    Push(c, 0x82C190u);  // 0032831D push 0x82C190
    CallAt(c, R32(c.edx + 0x30u), 0x00328325);  // 00328322 call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00328325 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x14u);  // 00328328 mov ecx, [eax+0x14]
    c.edx = R32(c.ecx);  // 0032832B mov edx, [ecx]
    Push(c, 0x82C2B0u);  // 0032832D push 0x82C2B0
    CallAt(c, R32(c.edx + 0x30u), 0x00328335);  // 00328332 call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00328335 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x18u);  // 00328338 mov ecx, [eax+0x18]
    c.edx = R32(c.ecx);  // 0032833B mov edx, [ecx]
    Push(c, 0x82C294u);  // 0032833D push 0x82C294
    CallAt(c, R32(c.edx + 0x30u), 0x00328345);  // 00328342 call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 00328345 mov eax, [esi+0x34]
    Push(c, c.eax);  // 00328348 push eax
    c.ebx = 0x82C178u;  // 00328349 mov ebx, 0x82C178
    CallAt(c, 0x003215C0, 0x00328353);  // 0032834E call 0x003215C0
    c.edx = R32(c.eax);  // 00328353 mov edx, [eax]
    Push(c, 0x82C164u);  // 00328355 push 0x82C164
    c.ecx = c.eax;  // 0032835A mov ecx, eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x0032835F);  // 0032835C call [edx+0x6C]
    c.eax = R32(c.esi + 0x34u);  // 0032835F mov eax, [esi+0x34]
    Push(c, c.eax);  // 00328362 push eax
    CallAt(c, 0x003215C0, 0x00328368);  // 00328363 call 0x003215C0
    c.edx = R32(c.eax);  // 00328368 mov edx, [eax]
    W8(c.esp + 0xCu, uint8_t(0x19u));  // 0032836A mov byte ptr [esp+0x0C], 0x19
    W8(c.esp + 0xDu, uint8_t(0x21u));  // 0032836F mov byte ptr [esp+0x0D], 0x21
    W8(c.esp + 0xEu, uint8_t(0x28u));  // 00328374 mov byte ptr [esp+0x0E], 0x28
    W8(c.esp + 0xFu, uint8_t(0xFFu));  // 00328379 mov byte ptr [esp+0x0F], 0xFF
    c.ecx = R32(c.esp + 0xCu);  // 0032837E mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00328382 push ecx
    c.ecx = c.eax;  // 00328383 mov ecx, eax
    CallAt(c, R32(c.edx + 0x90u), 0x0032838B);  // 00328385 call [edx+0x90]
    c.edx = R32(c.esi + 0x34u);  // 0032838B mov edx, [esi+0x34]
    Push(c, c.edx);  // 0032838E push edx
    c.ebx = 0x82C69Cu;  // 0032838F mov ebx, 0x82C69C
    CallAt(c, 0x003215C0, 0x00328399);  // 00328394 call 0x003215C0
    W32(c.esi + 0x3Cu, c.eax);  // 00328399 mov [esi+0x3C], eax
    c.eax = R32(c.esi + 0x34u);  // 0032839C mov eax, [esi+0x34]
    Push(c, c.eax);  // 0032839F push eax
    c.ebx = 0x82C68Cu;  // 003283A0 mov ebx, 0x82C68C
    CallAt(c, 0x003215C0, 0x003283AA);  // 003283A5 call 0x003215C0
    c.ecx = R32(c.esi + 0x34u);  // 003283AA mov ecx, [esi+0x34]
    Push(c, c.ecx);  // 003283AD push ecx
    c.ebx = 0x82C158u;  // 003283AE mov ebx, 0x82C158
    W32(c.esi + 0x40u, c.eax);  // 003283B3 mov [esi+0x40], eax
    CallAt(c, 0x003215C0, 0x003283BB);  // 003283B6 call 0x003215C0
    W32(c.esi + 0x44u, c.eax);  // 003283BB mov [esi+0x44], eax
    c.eax = R32(c.esi + 0x34u);  // 003283BE mov eax, [esi+0x34]
    Push(c, 0x82C150u);  // 003283C1 push 0x82C150
    CallAt(c, 0x00321650, 0x003283CB);  // 003283C6 call 0x00321650
    W32(c.esi + 0x48u, c.eax);  // 003283CB mov [esi+0x48], eax
    c.eax = R32(c.esi + 0x34u);  // 003283CE mov eax, [esi+0x34]
    Push(c, 0x82C144u);  // 003283D1 push 0x82C144
    CallAt(c, 0x00321650, 0x003283DB);  // 003283D6 call 0x00321650
    W32(c.esi + 0x50u, c.eax);  // 003283DB mov [esi+0x50], eax
    c.eax = R32(c.esi + 0x34u);  // 003283DE mov eax, [esi+0x34]
    Push(c, 0x82C138u);  // 003283E1 push 0x82C138
    CallAt(c, 0x00321650, 0x003283EB);  // 003283E6 call 0x00321650
    W32(c.esi + 0x58u, c.eax);  // 003283EB mov [esi+0x58], eax
    c.eax = R32(c.esi + 0x34u);  // 003283EE mov eax, [esi+0x34]
    Push(c, 0x82C130u);  // 003283F1 push 0x82C130
    CallAt(c, 0x00321650, 0x003283FB);  // 003283F6 call 0x00321650
    W32(c.esi + 0x4Cu, c.eax);  // 003283FB mov [esi+0x4C], eax
    c.eax = R32(c.esi + 0x34u);  // 003283FE mov eax, [esi+0x34]
    Push(c, 0x82C124u);  // 00328401 push 0x82C124
    CallAt(c, 0x00321650, 0x0032840B);  // 00328406 call 0x00321650
    W32(c.esi + 0x54u, c.eax);  // 0032840B mov [esi+0x54], eax
    c.eax = R32(c.esi + 0x34u);  // 0032840E mov eax, [esi+0x34]
    Push(c, 0x82C118u);  // 00328411 push 0x82C118
    CallAt(c, 0x00321650, 0x0032841B);  // 00328416 call 0x00321650
    c.ecx = R32(c.esi + 0x48u);  // 0032841B mov ecx, [esi+0x48]
    W32(c.esi + 0x5Cu, c.eax);  // 0032841E mov [esi+0x5C], eax
    c.edx = R32(c.ecx);  // 00328421 mov edx, [ecx]
    c.eax = c.esp + 0xCu;  // 00328423 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00328427 push eax
    CallAt(c, R32(c.edx + 0xACu), 0x0032842E);  // 00328428 call [edx+0xAC]
    c.ecx = R32(c.eax);  // 0032842E mov ecx, [eax]
    W32(c.esi + 0xC4u, c.ecx);  // 00328430 mov [esi+0xC4], ecx
    c.eax = R32(c.esi + 0x34u);  // 00328436 mov eax, [esi+0x34]
    Push(c, 0x82C100u);  // 00328439 push 0x82C100
    CallAt(c, 0x00321650, 0x00328443);  // 0032843E call 0x00321650
    W32(c.esi + 0x60u, c.eax);  // 00328443 mov [esi+0x60], eax
    c.eax = R32(c.esi + 0x34u);  // 00328446 mov eax, [esi+0x34]
    Push(c, 0x82C0E8u);  // 00328449 push 0x82C0E8
    CallAt(c, 0x00321650, 0x00328453);  // 0032844E call 0x00321650
    c.edx = R32(c.esi + 0x34u);  // 00328453 mov edx, [esi+0x34]
    Push(c, c.edx);  // 00328456 push edx
    c.ebx = 0x82C0E0u;  // 00328457 mov ebx, 0x82C0E0
    W32(c.esi + 0x64u, c.eax);  // 0032845C mov [esi+0x64], eax
    CallAt(c, 0x003215C0, 0x00328464);  // 0032845F call 0x003215C0
    W32(c.esi + 0x68u, c.eax);  // 00328464 mov [esi+0x68], eax
    c.eax = R32(c.esi + 0x34u);  // 00328467 mov eax, [esi+0x34]
    Push(c, c.eax);  // 0032846A push eax
    c.ebx = 0x82C0D8u;  // 0032846B mov ebx, 0x82C0D8
    CallAt(c, 0x003215C0, 0x00328475);  // 00328470 call 0x003215C0
    c.ecx = R32(c.esi + 0x34u);  // 00328475 mov ecx, [esi+0x34]
    Push(c, c.ecx);  // 00328478 push ecx
    c.ebx = 0x82C0D0u;  // 00328479 mov ebx, 0x82C0D0
    W32(c.esi + 0x6Cu, c.eax);  // 0032847E mov [esi+0x6C], eax
    CallAt(c, 0x003215C0, 0x00328486);  // 00328481 call 0x003215C0
    c.edx = R32(c.esi + 0x34u);  // 00328486 mov edx, [esi+0x34]
    Push(c, c.edx);  // 00328489 push edx
    c.ebx = 0x82C0C4u;  // 0032848A mov ebx, 0x82C0C4
    W32(c.esi + 0x70u, c.eax);  // 0032848F mov [esi+0x70], eax
    CallAt(c, 0x003215C0, 0x00328497);  // 00328492 call 0x003215C0
    W32(c.esi + 0x74u, c.eax);  // 00328497 mov [esi+0x74], eax
    c.eax = R32(c.esi + 0x34u);  // 0032849A mov eax, [esi+0x34]
    Push(c, c.eax);  // 0032849D push eax
    c.ebx = 0x82C0B4u;  // 0032849E mov ebx, 0x82C0B4
    CallAt(c, 0x003215C0, 0x003284A8);  // 003284A3 call 0x003215C0
    c.ecx = R32(c.esi + 0x34u);  // 003284A8 mov ecx, [esi+0x34]
    Push(c, c.ecx);  // 003284AB push ecx
    c.ebx = 0x82C0A4u;  // 003284AC mov ebx, 0x82C0A4
    W32(c.esi + 0x78u, c.eax);  // 003284B1 mov [esi+0x78], eax
    CallAt(c, 0x003215C0, 0x003284B9);  // 003284B4 call 0x003215C0
    c.edx = R32(c.esi + 0x34u);  // 003284B9 mov edx, [esi+0x34]
    Push(c, c.edx);  // 003284BC push edx
    c.ebx = 0x82C09Cu;  // 003284BD mov ebx, 0x82C09C
    W32(c.esi + 0x7Cu, c.eax);  // 003284C2 mov [esi+0x7C], eax
    CallAt(c, 0x003215C0, 0x003284CA);  // 003284C5 call 0x003215C0
    W32(c.esi + 0x80u, c.eax);  // 003284CA mov [esi+0x80], eax
    c.eax = R32(c.esi + 0x34u);  // 003284D0 mov eax, [esi+0x34]
    Push(c, c.eax);  // 003284D3 push eax
    c.ebx = 0x82C098u;  // 003284D4 mov ebx, 0x82C098
    CallAt(c, 0x003215C0, 0x003284DE);  // 003284D9 call 0x003215C0
    c.ecx = R32(c.esi + 0x34u);  // 003284DE mov ecx, [esi+0x34]
    Push(c, c.ecx);  // 003284E1 push ecx
    c.ebx = 0x82C08Cu;  // 003284E2 mov ebx, 0x82C08C
    W32(c.esi + 0x84u, c.eax);  // 003284E7 mov [esi+0x84], eax
    CallAt(c, 0x003215C0, 0x003284F2);  // 003284ED call 0x003215C0
    c.edx = R32(c.esi + 0x34u);  // 003284F2 mov edx, [esi+0x34]
    Push(c, c.edx);  // 003284F5 push edx
    c.ebx = 0x82C080u;  // 003284F6 mov ebx, 0x82C080
    W32(c.esi + 0x88u, c.eax);  // 003284FB mov [esi+0x88], eax
    CallAt(c, 0x003215C0, 0x00328506);  // 00328501 call 0x003215C0
    W32(c.esi + 0x8Cu, c.eax);  // 00328506 mov [esi+0x8C], eax
    c.eax = R32(c.esi + 0x34u);  // 0032850C mov eax, [esi+0x34]
    Push(c, c.eax);  // 0032850F push eax
    c.ebx = 0x82C078u;  // 00328510 mov ebx, 0x82C078
    CallAt(c, 0x003215C0, 0x0032851A);  // 00328515 call 0x003215C0
    c.ecx = R32(c.esi + 0x34u);  // 0032851A mov ecx, [esi+0x34]
    W32(c.esi + 0x90u, c.eax);  // 0032851D mov [esi+0x90], eax
    Push(c, c.ecx);  // 00328523 push ecx
    c.ebx = 0x82C070u;  // 00328524 mov ebx, 0x82C070
    CallAt(c, 0x003215C0, 0x0032852E);  // 00328529 call 0x003215C0
    c.edx = R32(c.esi + 0x34u);  // 0032852E mov edx, [esi+0x34]
    Push(c, c.edx);  // 00328531 push edx
    c.ebx = 0x82C060u;  // 00328532 mov ebx, 0x82C060
    W32(c.esi + 0x94u, c.eax);  // 00328537 mov [esi+0x94], eax
    CallAt(c, 0x003215C0, 0x00328542);  // 0032853D call 0x003215C0
    W32(c.esi + 0x98u, c.eax);  // 00328542 mov [esi+0x98], eax
    c.eax = R32(c.esi + 0x34u);  // 00328548 mov eax, [esi+0x34]
    Push(c, c.eax);  // 0032854B push eax
    c.ebx = 0x82C054u;  // 0032854C mov ebx, 0x82C054
    CallAt(c, 0x003215C0, 0x00328556);  // 00328551 call 0x003215C0
    c.ecx = R32(c.esi + 0x34u);  // 00328556 mov ecx, [esi+0x34]
    Push(c, c.ecx);  // 00328559 push ecx
    c.ebx = 0x82C048u;  // 0032855A mov ebx, 0x82C048
    W32(c.esi + 0x9Cu, c.eax);  // 0032855F mov [esi+0x9C], eax
    CallAt(c, 0x003215C0, 0x0032856A);  // 00328565 call 0x003215C0
    c.edx = R32(c.esi + 0x34u);  // 0032856A mov edx, [esi+0x34]
    Push(c, c.edx);  // 0032856D push edx
    c.ebx = 0x82C03Cu;  // 0032856E mov ebx, 0x82C03C
    W32(c.esi + 0xA0u, c.eax);  // 00328573 mov [esi+0xA0], eax
    CallAt(c, 0x003215C0, 0x0032857E);  // 00328579 call 0x003215C0
    W32(c.esi + 0xA4u, c.eax);  // 0032857E mov [esi+0xA4], eax
    c.eax = R32(c.esi + 0x34u);  // 00328584 mov eax, [esi+0x34]
    Push(c, c.eax);  // 00328587 push eax
    c.ebx = 0x82C034u;  // 00328588 mov ebx, 0x82C034
    CallAt(c, 0x003215C0, 0x00328592);  // 0032858D call 0x003215C0
    c.ecx = R32(c.esi + 0x34u);  // 00328592 mov ecx, [esi+0x34]
    Push(c, c.ecx);  // 00328595 push ecx
    c.ebx = 0x82C030u;  // 00328596 mov ebx, 0x82C030
    W32(c.esi + 0xA8u, c.eax);  // 0032859B mov [esi+0xA8], eax
    CallAt(c, 0x003215C0, 0x003285A6);  // 003285A1 call 0x003215C0
    c.edx = R32(c.esi + 0x34u);  // 003285A6 mov edx, [esi+0x34]
    Push(c, c.edx);  // 003285A9 push edx
    c.ebx = 0x82C028u;  // 003285AA mov ebx, 0x82C028
    W32(c.esi + 0xACu, c.eax);  // 003285AF mov [esi+0xAC], eax
    CallAt(c, 0x003215C0, 0x003285BA);  // 003285B5 call 0x003215C0
    W32(c.esi + 0xB0u, c.eax);  // 003285BA mov [esi+0xB0], eax
    c.eax = R32(c.esi + 0x34u);  // 003285C0 mov eax, [esi+0x34]
    Push(c, c.eax);  // 003285C3 push eax
    c.ebx = 0x82C020u;  // 003285C4 mov ebx, 0x82C020
    CallAt(c, 0x003215C0, 0x003285CE);  // 003285C9 call 0x003215C0
    c.ecx = R32(c.esi + 0xB0u);  // 003285CE mov ecx, [esi+0xB0]
    W32(c.esi + 0xB4u, c.eax);  // 003285D4 mov [esi+0xB4], eax
    c.edx = R32(c.ecx);  // 003285DA mov edx, [ecx]
    Push(c, 0x82C00Cu);  // 003285DC push 0x82C00C
    CallAt(c, R32(c.edx + 0x6Cu), 0x003285E4);  // 003285E1 call [edx+0x6C]
    c.ecx = R32(c.esi + 0xB4u);  // 003285E4 mov ecx, [esi+0xB4]
    c.eax = R32(c.ecx);  // 003285EA mov eax, [ecx]
    Push(c, 0x82C00Cu);  // 003285EC push 0x82C00C
    CallAt(c, R32(c.eax + 0x6Cu), 0x003285F4);  // 003285F1 call [eax+0x6C]
    c.ecx = R32(c.esi + 0xB0u);  // 003285F4 mov ecx, [esi+0xB0]
    c.edx = R32(c.ecx);  // 003285FA mov edx, [ecx]
    c.ebx = 0u;  // 003285FC xor ebx, ebx
    W8(c.esp + 0xCu, uint8_t((c.ebx & 0xFF)));  // 003285FE mov byte ptr [esp+0x0C], bl
    W8(c.esp + 0xDu, uint8_t((c.ebx & 0xFF)));  // 00328602 mov byte ptr [esp+0x0D], bl
    W8(c.esp + 0xEu, uint8_t((c.ebx & 0xFF)));  // 00328606 mov byte ptr [esp+0x0E], bl
    W8(c.esp + 0xFu, uint8_t(0xFFu));  // 0032860A mov byte ptr [esp+0x0F], 0xFF
    c.eax = R32(c.esp + 0xCu);  // 0032860F mov eax, [esp+0x0C]
    Push(c, c.eax);  // 00328613 push eax
    CallAt(c, R32(c.edx + 0x90u), 0x0032861A);  // 00328614 call [edx+0x90]
    c.ecx = R32(c.esi + 0xB4u);  // 0032861A mov ecx, [esi+0xB4]
    c.edx = R32(c.ecx);  // 00328620 mov edx, [ecx]
    W8(c.esp + 0xCu, uint8_t((c.ebx & 0xFF)));  // 00328622 mov byte ptr [esp+0x0C], bl
    W8(c.esp + 0xDu, uint8_t((c.ebx & 0xFF)));  // 00328626 mov byte ptr [esp+0x0D], bl
    W8(c.esp + 0xEu, uint8_t((c.ebx & 0xFF)));  // 0032862A mov byte ptr [esp+0x0E], bl
    W8(c.esp + 0xFu, uint8_t(0xFFu));  // 0032862E mov byte ptr [esp+0x0F], 0xFF
    c.eax = R32(c.esp + 0xCu);  // 00328633 mov eax, [esp+0x0C]
    Push(c, c.eax);  // 00328637 push eax
    CallAt(c, R32(c.edx + 0x90u), 0x0032863E);  // 00328638 call [edx+0x90]
    c.eax = R32(c.esi + 0x34u);  // 0032863E mov eax, [esi+0x34]
    Push(c, 0x82C31Cu);  // 00328641 push 0x82C31C
    CallAt(c, 0x00321650, 0x0032864B);  // 00328646 call 0x00321650
    c.edi = c.eax;  // 0032864B mov edi, eax
    c.eax = R32(c.esi + 0x34u);  // 0032864D mov eax, [esi+0x34]
    Push(c, 0x82C314u);  // 00328650 push 0x82C314
    CallAt(c, 0x00321650, 0x0032865A);  // 00328655 call 0x00321650
    ua = c.edi; ub = c.ebx;
    c.ebp = c.eax;  // 0032865C mov ebp, eax
    if (ua != ub) {  // 0032865E jz 0x00328668
        c.edx = R32(c.edi);  // 00328660 mov edx, [edi]
        Push(c, c.ebx);  // 00328662 push ebx
        c.ecx = c.edi;  // 00328663 mov ecx, edi
        CallAt(c, R32(c.edx + 0x7Cu), 0x00328668);  // 00328665 call [edx+0x7C]
    }
    if (c.ebp != c.ebx) {  // 0032866A jz 0x00328675
        c.eax = R32(c.ebp);  // 0032866C mov eax, [ebp]
        Push(c, c.ebx);  // 0032866F push ebx
        c.ecx = c.ebp;  // 00328670 mov ecx, ebp
        CallAt(c, R32(c.eax + 0x7Cu), 0x00328675);  // 00328672 call [eax+0x7C]
    }
    c.ecx = R32(c.esi + 0x34u);  // 00328675 mov ecx, [esi+0x34]
    Push(c, c.ecx);  // 00328678 push ecx
    c.ebx = 0x82CBD0u;  // 00328679 mov ebx, 0x82CBD0
    CallAt(c, 0x003215C0, 0x00328683);  // 0032867E call 0x003215C0
    Push(c, 0x98u);  // 00328683 push 0x98
    c.edi = c.eax;  // 00328688 mov edi, eax
    CallAt(c, 0x00042C10, 0x0032868F);  // 0032868A call 0x00042C10
    c.ebx = c.eax;  // 0032868F mov ebx, eax
    c.esp = c.esp + 0x4u;  // 00328691 add esp, 0x04
    if (c.ebx != 0) {  // 00328696 jz 0x003286EF
        c.edx = R32(c.edi);  // 00328698 mov edx, [edi]
        c.eax = c.esp + 0xCu;  // 0032869A lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0032869E push eax
        c.ecx = c.edi;  // 0032869F mov ecx, edi
        CallAt(c, R32(c.edx + 0xB4u), 0x003286A7);  // 003286A1 call [edx+0xB4]
        c.ecx = R32(c.eax);  // 003286A7 mov ecx, [eax]
        c.edx = R32(c.edi);  // 003286A9 mov edx, [edi]
        Push(c, c.ecx);  // 003286AB push ecx
        c.ecx = c.edi;  // 003286AC mov ecx, edi
        CallAt(c, R32(c.edx + 0xA4u), 0x003286B4);  // 003286AE call [edx+0xA4]
        c.eax = R32(c.edi);  // 003286B4 mov eax, [edi]
        Push(c, c.ecx);  // 003286B6 push ecx
        FstpF(c, c.esp);  // 003286B7 fstp [esp]
        Push(c, 0x0u);  // 003286BA push 0x00
        Push(c, 0x0u);  // 003286BC push 0x00
        c.ecx = c.edi;  // 003286BE mov ecx, edi
        CallAt(c, R32(c.eax + 0xCCu), 0x003286C6);  // 003286C0 call [eax+0xCC]
        c.edx = R32(c.edi);  // 003286C6 mov edx, [edi]
        Push(c, c.ecx);  // 003286C8 push ecx
        c.ecx = c.edi;  // 003286C9 mov ecx, edi
        FstpF(c, c.esp);  // 003286CB fstp [esp]
        CallAt(c, R32(c.edx + 0xC8u), 0x003286D4);  // 003286CE call [edx+0xC8]
        c.eax = R32(c.edi);  // 003286D4 mov eax, [edi]
        Push(c, c.ecx);  // 003286D6 push ecx
        c.ecx = c.edi;  // 003286D7 mov ecx, edi
        FstpF(c, c.esp);  // 003286D9 fstp [esp]
        CallAt(c, R32(c.eax + 0xB0u), 0x003286E2);  // 003286DC call [eax+0xB0]
        Push(c, c.eax);  // 003286E2 push eax
        Push(c, c.ebx);  // 003286E3 push ebx
        c.ecx = 0u;  // 003286E4 xor ecx, ecx
        c.edx = 0u;  // 003286E6 xor edx, edx
        CallAt(c, 0x00320690, 0x003286ED);  // 003286E8 call 0x00320690
        goto loc_003286F1;  // 003286ED jmp 0x003286F1
    }
    c.eax = 0u;  // 003286EF xor eax, eax
loc_003286F1:
    W32(c.esi + 0x38u, c.eax);  // 003286F1 mov [esi+0x38], eax
    c.edx = R32(c.eax);  // 003286F4 mov edx, [eax]
    Push(c, 0x1u);  // 003286F6 push 0x01
    c.ecx = c.eax;  // 003286F8 mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x00328700);  // 003286FA call [edx+0x13C]
    c.ecx = R32(c.esi + 0x38u);  // 00328700 mov ecx, [esi+0x38]
    c.eax = R32(c.ecx);  // 00328703 mov eax, [ecx]
    Push(c, 0x82C37Cu);  // 00328705 push 0x82C37C
    CallAt(c, R32(c.eax + 0x6Cu), 0x0032870D);  // 0032870A call [eax+0x6C]
    c.edi = Pop(c);  // 0032870D pop edi
    c.ebp = Pop(c);  // 0032870E pop ebp
    c.ebx = Pop(c);  // 0032870F pop ebx
    c.ecx = Pop(c);  // 00328710 pop ecx
    return Ret(c);  // 00328711 ret
}

// FE_SetupBonusVehiclesMenu (00326460): the bonus vehicles page put together: title, the choice for each vehicle, their stamps, the help bar, name, stats and history texts and the picture's quad
void FE_SetupBonusVehiclesMenu(X86Context& c) {
    Push(c, c.ecx);  // 00326460 push ecx
    Push(c, c.ebx);  // 00326461 push ebx
    Push(c, c.esi);  // 00326462 push esi
    Push(c, c.edi);  // 00326463 push edi
    c.edi = c.eax;  // 00326464 mov edi, eax
    c.esi = c.ecx;  // 00326466 mov esi, ecx
    Push(c, 0x2u);  // 00326468 push 0x02
    W32(c.esi + 0x34u, c.edi);  // 0032646A mov [esi+0x34], edi
    CallAt(c, 0x00310070, 0x00326472);  // 0032646D call 0x00310070
    c.eax = R32(c.esi + 0x34u);  // 00326472 mov eax, [esi+0x34]
    Push(c, c.eax);  // 00326475 push eax
    c.ebx = 0x82B4C4u;  // 00326476 mov ebx, 0x82B4C4
    CallAt(c, 0x003215C0, 0x00326480);  // 0032647B call 0x003215C0
    c.edx = R32(c.eax);  // 00326480 mov edx, [eax]
    Push(c, 0x82BBA8u);  // 00326482 push 0x82BBA8
    c.ecx = c.eax;  // 00326487 mov ecx, eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x0032648C);  // 00326489 call [edx+0x6C]
    c.eax = R32(c.esi + 0x34u);  // 0032648C mov eax, [esi+0x34]
    Push(c, c.eax);  // 0032648F push eax
    CallAt(c, 0x003215C0, 0x00326495);  // 00326490 call 0x003215C0
    c.edx = R32(c.eax);  // 00326495 mov edx, [eax]
    W8(c.esp + 0xCu, uint8_t(0x19u));  // 00326497 mov byte ptr [esp+0x0C], 0x19
    W8(c.esp + 0xDu, uint8_t(0x21u));  // 0032649C mov byte ptr [esp+0x0D], 0x21
    W8(c.esp + 0xEu, uint8_t(0x28u));  // 003264A1 mov byte ptr [esp+0x0E], 0x28
    W8(c.esp + 0xFu, uint8_t(0xFFu));  // 003264A6 mov byte ptr [esp+0x0F], 0xFF
    c.ecx = R32(c.esp + 0xCu);  // 003264AB mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 003264AF push ecx
    c.ecx = c.eax;  // 003264B0 mov ecx, eax
    CallAt(c, R32(c.edx + 0x90u), 0x003264B8);  // 003264B2 call [edx+0x90]
    c.edx = R32(c.esi + 0x34u);  // 003264B8 mov edx, [esi+0x34]
    c.edi = R32(c.esi);  // 003264BB mov edi, [esi]
    Push(c, 0x0u);  // 003264BD push 0x00
    Push(c, c.edx);  // 003264BF push edx
    c.ebx = 0x82B4BCu;  // 003264C0 mov ebx, 0x82B4BC
    CallAt(c, 0x003215C0, 0x003264CA);  // 003264C5 call 0x003215C0
    Push(c, c.eax);  // 003264CA push eax
    Push(c, 0x0u);  // 003264CB push 0x00
    c.ecx = c.esi;  // 003264CD mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x003264D2);  // 003264CF call [edi+0x04]
    c.eax = R32(c.esi + 0x34u);  // 003264D2 mov eax, [esi+0x34]
    c.edi = R32(c.esi);  // 003264D5 mov edi, [esi]
    Push(c, 0x0u);  // 003264D7 push 0x00
    Push(c, c.eax);  // 003264D9 push eax
    c.ebx = 0x82B4B8u;  // 003264DA mov ebx, 0x82B4B8
    CallAt(c, 0x003215C0, 0x003264E4);  // 003264DF call 0x003215C0
    Push(c, c.eax);  // 003264E4 push eax
    Push(c, 0x1u);  // 003264E5 push 0x01
    c.ecx = c.esi;  // 003264E7 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x003264EC);  // 003264E9 call [edi+0x04]
    c.ecx = R32(c.esi + 0x34u);  // 003264EC mov ecx, [esi+0x34]
    c.edi = R32(c.esi);  // 003264EF mov edi, [esi]
    Push(c, 0x0u);  // 003264F1 push 0x00
    Push(c, c.ecx);  // 003264F3 push ecx
    c.ebx = 0x82B4B4u;  // 003264F4 mov ebx, 0x82B4B4
    CallAt(c, 0x003215C0, 0x003264FE);  // 003264F9 call 0x003215C0
    Push(c, c.eax);  // 003264FE push eax
    Push(c, 0x2u);  // 003264FF push 0x02
    c.ecx = c.esi;  // 00326501 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00326506);  // 00326503 call [edi+0x04]
    c.edx = R32(c.esi + 0x34u);  // 00326506 mov edx, [esi+0x34]
    c.edi = R32(c.esi);  // 00326509 mov edi, [esi]
    Push(c, 0x0u);  // 0032650B push 0x00
    Push(c, c.edx);  // 0032650D push edx
    c.ebx = 0x82B4A8u;  // 0032650E mov ebx, 0x82B4A8
    CallAt(c, 0x003215C0, 0x00326518);  // 00326513 call 0x003215C0
    Push(c, c.eax);  // 00326518 push eax
    Push(c, 0x3u);  // 00326519 push 0x03
    c.ecx = c.esi;  // 0032651B mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00326520);  // 0032651D call [edi+0x04]
    c.eax = R32(c.esi + 0x34u);  // 00326520 mov eax, [esi+0x34]
    c.edi = R32(c.esi);  // 00326523 mov edi, [esi]
    Push(c, 0x0u);  // 00326525 push 0x00
    Push(c, c.eax);  // 00326527 push eax
    c.ebx = 0x82B4A0u;  // 00326528 mov ebx, 0x82B4A0
    CallAt(c, 0x003215C0, 0x00326532);  // 0032652D call 0x003215C0
    Push(c, c.eax);  // 00326532 push eax
    Push(c, 0x4u);  // 00326533 push 0x04
    c.ecx = c.esi;  // 00326535 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x0032653A);  // 00326537 call [edi+0x04]
    c.edi = R32(c.esi);  // 0032653A mov edi, [esi]
    c.ecx = R32(c.esi + 0x34u);  // 0032653C mov ecx, [esi+0x34]
    Push(c, 0x0u);  // 0032653F push 0x00
    Push(c, c.ecx);  // 00326541 push ecx
    c.ebx = 0x82B498u;  // 00326542 mov ebx, 0x82B498
    CallAt(c, 0x003215C0, 0x0032654C);  // 00326547 call 0x003215C0
    Push(c, c.eax);  // 0032654C push eax
    Push(c, 0x5u);  // 0032654D push 0x05
    c.ecx = c.esi;  // 0032654F mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00326554);  // 00326551 call [edi+0x04]
    c.edx = R32(c.esi + 0x4u);  // 00326554 mov edx, [esi+0x04]
    c.ecx = R32(c.edx);  // 00326557 mov ecx, [edx]
    c.eax = R32(c.ecx);  // 00326559 mov eax, [ecx]
    Push(c, 0x82B538u);  // 0032655B push 0x82B538
    CallAt(c, R32(c.eax + 0x30u), 0x00326563);  // 00326560 call [eax+0x30]
    c.ecx = R32(c.esi + 0x4u);  // 00326563 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + 0x4u);  // 00326566 mov ecx, [ecx+0x04]
    c.edx = R32(c.ecx);  // 00326569 mov edx, [ecx]
    Push(c, 0x82B528u);  // 0032656B push 0x82B528
    CallAt(c, R32(c.edx + 0x30u), 0x00326573);  // 00326570 call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00326573 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 00326576 mov ecx, [eax+0x08]
    c.edx = R32(c.ecx);  // 00326579 mov edx, [ecx]
    Push(c, 0x82B4E8u);  // 0032657B push 0x82B4E8
    CallAt(c, R32(c.edx + 0x30u), 0x00326583);  // 00326580 call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00326583 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0xCu);  // 00326586 mov ecx, [eax+0x0C]
    c.edx = R32(c.ecx);  // 00326589 mov edx, [ecx]
    Push(c, 0x82B500u);  // 0032658B push 0x82B500
    CallAt(c, R32(c.edx + 0x30u), 0x00326593);  // 00326590 call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00326593 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x10u);  // 00326596 mov ecx, [eax+0x10]
    c.edx = R32(c.ecx);  // 00326599 mov edx, [ecx]
    Push(c, 0x82B518u);  // 0032659B push 0x82B518
    CallAt(c, R32(c.edx + 0x30u), 0x003265A3);  // 003265A0 call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 003265A3 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x14u);  // 003265A6 mov ecx, [eax+0x14]
    c.edx = R32(c.ecx);  // 003265A9 mov edx, [ecx]
    Push(c, 0x82B4D4u);  // 003265AB push 0x82B4D4
    CallAt(c, R32(c.edx + 0x30u), 0x003265B3);  // 003265B0 call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 003265B3 mov eax, [esi+0x34]
    Push(c, 0x82BA98u);  // 003265B6 push 0x82BA98
    c.edi = c.esi + 0x50u;  // 003265BB lea edi, [esi+0x50]
    CallAt(c, 0x00321650, 0x003265C3);  // 003265BE call 0x00321650
    W32(c.edi, c.eax);  // 003265C3 mov [edi], eax
    c.eax = R32(c.esi + 0x34u);  // 003265C5 mov eax, [esi+0x34]
    Push(c, 0x82B8A8u);  // 003265C8 push 0x82B8A8
    CallAt(c, 0x00321650, 0x003265D2);  // 003265CD call 0x00321650
    W32(c.esi + 0x54u, c.eax);  // 003265D2 mov [esi+0x54], eax
    c.eax = R32(c.esi + 0x34u);  // 003265D5 mov eax, [esi+0x34]
    Push(c, 0x82B89Cu);  // 003265D8 push 0x82B89C
    CallAt(c, 0x00321650, 0x003265E2);  // 003265DD call 0x00321650
    W32(c.esi + 0x58u, c.eax);  // 003265E2 mov [esi+0x58], eax
    c.eax = R32(c.esi + 0x34u);  // 003265E5 mov eax, [esi+0x34]
    Push(c, 0x82B890u);  // 003265E8 push 0x82B890
    CallAt(c, 0x00321650, 0x003265F2);  // 003265ED call 0x00321650
    W32(c.esi + 0x5Cu, c.eax);  // 003265F2 mov [esi+0x5C], eax
    c.eax = R32(c.esi + 0x34u);  // 003265F5 mov eax, [esi+0x34]
    Push(c, 0x82B884u);  // 003265F8 push 0x82B884
    CallAt(c, 0x00321650, 0x00326602);  // 003265FD call 0x00321650
    W32(c.esi + 0x60u, c.eax);  // 00326602 mov [esi+0x60], eax
    c.eax = R32(c.esi + 0x34u);  // 00326605 mov eax, [esi+0x34]
    Push(c, 0x82B878u);  // 00326608 push 0x82B878
    CallAt(c, 0x00321650, 0x00326612);  // 0032660D call 0x00321650
    W32(c.esi + 0x64u, c.eax);  // 00326612 mov [esi+0x64], eax
    c.ebx = 0x6u;  // 00326615 mov ebx, 0x06
    c.ebx = c.ebx;  // 0032661A lea ebx, [ebx]
loc_00326620:
    c.ecx = R32(c.edi);  // 00326620 mov ecx, [edi]
    c.eax = R32(c.ecx);  // 00326622 mov eax, [ecx]
    Push(c, 0x0u);  // 00326624 push 0x00
    CallAt(c, R32(c.eax + 0x7Cu), 0x00326629);  // 00326626 call [eax+0x7C]
    c.edi = c.edi + 0x4u;  // 00326629 add edi, 0x04
    c.ebx = c.ebx - 1u;  // 0032662C dec ebx
    if (c.ebx != 0) goto loc_00326620;  // 0032662D jnz 0x00326620
    c.ecx = R32(c.esi + 0x34u);  // 0032662F mov ecx, [esi+0x34]
    Push(c, c.ecx);  // 00326632 push ecx
    c.ebx = 0x82CBD0u;  // 00326633 mov ebx, 0x82CBD0
    CallAt(c, 0x003215C0, 0x0032663D);  // 00326638 call 0x003215C0
    Push(c, 0x98u);  // 0032663D push 0x98
    c.edi = c.eax;  // 00326642 mov edi, eax
    CallAt(c, 0x00042C10, 0x00326649);  // 00326644 call 0x00042C10
    c.ebx = c.eax;  // 00326649 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 0032664B add esp, 0x04
    if (c.ebx != 0) {  // 00326650 jz 0x003266A9
        c.edx = R32(c.edi);  // 00326652 mov edx, [edi]
        c.eax = c.esp + 0xCu;  // 00326654 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 00326658 push eax
        c.ecx = c.edi;  // 00326659 mov ecx, edi
        CallAt(c, R32(c.edx + 0xB4u), 0x00326661);  // 0032665B call [edx+0xB4]
        c.ecx = R32(c.eax);  // 00326661 mov ecx, [eax]
        c.edx = R32(c.edi);  // 00326663 mov edx, [edi]
        Push(c, c.ecx);  // 00326665 push ecx
        c.ecx = c.edi;  // 00326666 mov ecx, edi
        CallAt(c, R32(c.edx + 0xA4u), 0x0032666E);  // 00326668 call [edx+0xA4]
        c.eax = R32(c.edi);  // 0032666E mov eax, [edi]
        Push(c, c.ecx);  // 00326670 push ecx
        FstpF(c, c.esp);  // 00326671 fstp [esp]
        Push(c, 0x0u);  // 00326674 push 0x00
        Push(c, 0x0u);  // 00326676 push 0x00
        c.ecx = c.edi;  // 00326678 mov ecx, edi
        CallAt(c, R32(c.eax + 0xCCu), 0x00326680);  // 0032667A call [eax+0xCC]
        c.edx = R32(c.edi);  // 00326680 mov edx, [edi]
        Push(c, c.ecx);  // 00326682 push ecx
        c.ecx = c.edi;  // 00326683 mov ecx, edi
        FstpF(c, c.esp);  // 00326685 fstp [esp]
        CallAt(c, R32(c.edx + 0xC8u), 0x0032668E);  // 00326688 call [edx+0xC8]
        c.eax = R32(c.edi);  // 0032668E mov eax, [edi]
        Push(c, c.ecx);  // 00326690 push ecx
        c.ecx = c.edi;  // 00326691 mov ecx, edi
        FstpF(c, c.esp);  // 00326693 fstp [esp]
        CallAt(c, R32(c.eax + 0xB0u), 0x0032669C);  // 00326696 call [eax+0xB0]
        Push(c, c.eax);  // 0032669C push eax
        Push(c, c.ebx);  // 0032669D push ebx
        c.ecx = 0u;  // 0032669E xor ecx, ecx
        c.edx = 0u;  // 003266A0 xor edx, edx
        CallAt(c, 0x00320690, 0x003266A7);  // 003266A2 call 0x00320690
        goto loc_003266AB;  // 003266A7 jmp 0x003266AB
    }
    c.eax = 0u;  // 003266A9 xor eax, eax
loc_003266AB:
    W32(c.esi + 0x38u, c.eax);  // 003266AB mov [esi+0x38], eax
    c.edx = R32(c.eax);  // 003266AE mov edx, [eax]
    Push(c, 0x1u);  // 003266B0 push 0x01
    c.ecx = c.eax;  // 003266B2 mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x003266BA);  // 003266B4 call [edx+0x13C]
    c.ecx = R32(c.esi + 0x38u);  // 003266BA mov ecx, [esi+0x38]
    c.eax = R32(c.ecx);  // 003266BD mov eax, [ecx]
    Push(c, 0x82B618u);  // 003266BF push 0x82B618
    CallAt(c, R32(c.eax + 0x6Cu), 0x003266C7);  // 003266C4 call [eax+0x6C]
    c.ecx = R32(c.esi + 0x34u);  // 003266C7 mov ecx, [esi+0x34]
    Push(c, c.ecx);  // 003266CA push ecx
    c.ebx = 0x82B488u;  // 003266CB mov ebx, 0x82B488
    CallAt(c, 0x003215C0, 0x003266D5);  // 003266D0 call 0x003215C0
    W32(c.esi + 0x3Cu, c.eax);  // 003266D5 mov [esi+0x3C], eax
    c.edx = R32(c.eax);  // 003266D8 mov edx, [eax]
    Push(c, 0x82B474u);  // 003266DA push 0x82B474
    c.ecx = c.eax;  // 003266DF mov ecx, eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x003266E4);  // 003266E1 call [edx+0x6C]
    c.ecx = R32(c.esi + 0x3Cu);  // 003266E4 mov ecx, [esi+0x3C]
    c.eax = R32(c.ecx);  // 003266E7 mov eax, [ecx]
    W8(c.esp + 0xCu, uint8_t(0x19u));  // 003266E9 mov byte ptr [esp+0x0C], 0x19
    W8(c.esp + 0xDu, uint8_t(0x21u));  // 003266EE mov byte ptr [esp+0x0D], 0x21
    W8(c.esp + 0xEu, uint8_t(0x28u));  // 003266F3 mov byte ptr [esp+0x0E], 0x28
    W8(c.esp + 0xFu, uint8_t(0xFFu));  // 003266F8 mov byte ptr [esp+0x0F], 0xFF
    c.edx = R32(c.esp + 0xCu);  // 003266FD mov edx, [esp+0x0C]
    Push(c, c.edx);  // 00326701 push edx
    CallAt(c, R32(c.eax + 0x90u), 0x00326708);  // 00326702 call [eax+0x90]
    c.eax = R32(c.esi + 0x34u);  // 00326708 mov eax, [esi+0x34]
    Push(c, c.eax);  // 0032670B push eax
    c.ebx = 0x82BA30u;  // 0032670C mov ebx, 0x82BA30
    CallAt(c, 0x003215C0, 0x00326716);  // 00326711 call 0x003215C0
    W8(c.esp + 0xCu, uint8_t(0x19u));  // 00326716 mov byte ptr [esp+0x0C], 0x19
    W8(c.esp + 0xDu, uint8_t(0x21u));  // 0032671B mov byte ptr [esp+0x0D], 0x21
    W8(c.esp + 0xEu, uint8_t(0x28u));  // 00326720 mov byte ptr [esp+0x0E], 0x28
    W8(c.esp + 0xFu, uint8_t(0xFFu));  // 00326725 mov byte ptr [esp+0x0F], 0xFF
    c.ecx = R32(c.esp + 0xCu);  // 0032672A mov ecx, [esp+0x0C]
    W32(c.esi + 0x40u, c.eax);  // 0032672E mov [esi+0x40], eax
    c.edx = R32(c.eax);  // 00326731 mov edx, [eax]
    Push(c, c.ecx);  // 00326733 push ecx
    c.ecx = c.eax;  // 00326734 mov ecx, eax
    CallAt(c, R32(c.edx + 0x90u), 0x0032673C);  // 00326736 call [edx+0x90]
    c.edx = R32(c.esi + 0x34u);  // 0032673C mov edx, [esi+0x34]
    Push(c, c.edx);  // 0032673F push edx
    c.ebx = 0x82B464u;  // 00326740 mov ebx, 0x82B464
    CallAt(c, 0x003215C0, 0x0032674A);  // 00326745 call 0x003215C0
    Push(c, 0x98u);  // 0032674A push 0x98
    c.edi = c.eax;  // 0032674F mov edi, eax
    CallAt(c, 0x00042C10, 0x00326756);  // 00326751 call 0x00042C10
    c.ebx = c.eax;  // 00326756 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 00326758 add esp, 0x04
    if (c.ebx != 0) {  // 0032675D jz 0x003267BC
        c.eax = R32(c.edi);  // 0032675F mov eax, [edi]
        c.ecx = c.esp + 0xCu;  // 00326761 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 00326765 push ecx
        c.ecx = c.edi;  // 00326766 mov ecx, edi
        CallAt(c, R32(c.eax + 0xB4u), 0x0032676E);  // 00326768 call [eax+0xB4]
        c.edx = R32(c.eax);  // 0032676E mov edx, [eax]
        c.eax = R32(c.edi);  // 00326770 mov eax, [edi]
        Push(c, c.edx);  // 00326772 push edx
        c.ecx = c.edi;  // 00326773 mov ecx, edi
        CallAt(c, R32(c.eax + 0xA4u), 0x0032677B);  // 00326775 call [eax+0xA4]
        c.edx = R32(c.edi);  // 0032677B mov edx, [edi]
        Push(c, c.ecx);  // 0032677D push ecx
        FstpF(c, c.esp);  // 0032677E fstp [esp]
        Push(c, 0x0u);  // 00326781 push 0x00
        Push(c, 0x0u);  // 00326783 push 0x00
        c.ecx = c.edi;  // 00326785 mov ecx, edi
        CallAt(c, R32(c.edx + 0xCCu), 0x0032678D);  // 00326787 call [edx+0xCC]
        c.eax = R32(c.edi);  // 0032678D mov eax, [edi]
        Push(c, c.ecx);  // 0032678F push ecx
        c.ecx = c.edi;  // 00326790 mov ecx, edi
        FstpF(c, c.esp);  // 00326792 fstp [esp]
        CallAt(c, R32(c.eax + 0xC8u), 0x0032679B);  // 00326795 call [eax+0xC8]
        c.edx = R32(c.edi);  // 0032679B mov edx, [edi]
        Push(c, c.ecx);  // 0032679D push ecx
        c.ecx = c.edi;  // 0032679E mov ecx, edi
        FstpF(c, c.esp);  // 003267A0 fstp [esp]
        CallAt(c, R32(c.edx + 0xB0u), 0x003267A9);  // 003267A3 call [edx+0xB0]
        Push(c, c.eax);  // 003267A9 push eax
        Push(c, c.ebx);  // 003267AA push ebx
        c.ecx = 0x40u;  // 003267AB mov ecx, 0x40
        c.edx = 0x10u;  // 003267B0 mov edx, 0x10
        CallAt(c, 0x00320690, 0x003267BA);  // 003267B5 call 0x00320690
        goto loc_003267BE;  // 003267BA jmp 0x003267BE
    }
    c.eax = 0u;  // 003267BC xor eax, eax
loc_003267BE:
    W32(c.esi + 0x44u, c.eax);  // 003267BE mov [esi+0x44], eax
    c.edx = R32(c.eax);  // 003267C1 mov edx, [eax]
    Push(c, 0x6u);  // 003267C3 push 0x06
    c.ecx = c.eax;  // 003267C5 mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x003267CD);  // 003267C7 call [edx+0x13C]
    c.ecx = R32(c.esi + 0x44u);  // 003267CD mov ecx, [esi+0x44]
    c.eax = R32(c.ecx);  // 003267D0 mov eax, [ecx]
    Push(c, 0xBF800000u);  // 003267D2 push 0xBF800000
    Push(c, 0x12Cu);  // 003267D7 push 0x12C
    Push(c, 0x82B450u);  // 003267DC push 0x82B450
    CallAt(c, R32(c.eax + 0x140u), 0x003267E7);  // 003267E1 call [eax+0x140]
    c.ecx = R32(c.esi + 0x44u);  // 003267E7 mov ecx, [esi+0x44]
    c.edx = R32(c.ecx);  // 003267EA mov edx, [ecx]
    W8(c.esp + 0xCu, uint8_t(0x19u));  // 003267EC mov byte ptr [esp+0x0C], 0x19
    W8(c.esp + 0xDu, uint8_t(0x21u));  // 003267F1 mov byte ptr [esp+0x0D], 0x21
    W8(c.esp + 0xEu, uint8_t(0x28u));  // 003267F6 mov byte ptr [esp+0x0E], 0x28
    W8(c.esp + 0xFu, uint8_t(0xFFu));  // 003267FB mov byte ptr [esp+0x0F], 0xFF
    c.eax = R32(c.esp + 0xCu);  // 00326800 mov eax, [esp+0x0C]
    Push(c, c.eax);  // 00326804 push eax
    CallAt(c, R32(c.edx + 0x90u), 0x0032680B);  // 00326805 call [edx+0x90]
    c.eax = R32(c.esi + 0x34u);  // 0032680B mov eax, [esi+0x34]
    Push(c, 0x82BA40u);  // 0032680E push 0x82BA40
    CallAt(c, 0x00321650, 0x00326818);  // 00326813 call 0x00321650
    c.edi = c.eax;  // 00326818 mov edi, eax
    c.edx = R32(c.edi);  // 0032681A mov edx, [edi]
    c.ecx = c.edi;  // 0032681C mov ecx, edi
    CallAt(c, R32(c.edx + 0xB0u), 0x00326824);  // 0032681E call [edx+0xB0]
    CallAt(c, 0x001F0BF4, 0x00326829);  // 00326824 call 0x001F0BF4
    W32(c.esi + 0x1C4u, c.eax);  // 00326829 mov [esi+0x1C4], eax
    c.eax = R32(c.edi);  // 0032682F mov eax, [edi]
    c.ecx = c.edi;  // 00326831 mov ecx, edi
    CallAt(c, R32(c.eax + 0xB4u), 0x00326839);  // 00326833 call [eax+0xB4]
    CallAt(c, 0x001F0BF4, 0x0032683E);  // 00326839 call 0x001F0BF4
    W32(c.esi + 0x1C8u, c.eax);  // 0032683E mov [esi+0x1C8], eax
    c.edx = R32(c.edi);  // 00326844 mov edx, [edi]
    c.ecx = c.edi;  // 00326846 mov ecx, edi
    CallAt(c, R32(c.edx + 0x9Cu), 0x0032684E);  // 00326848 call [edx+0x9C]
    { uint32_t ea = (uint32_t)(c.esi + 0x1C4u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0032684E fild [esi+0x1C4]
    { uint32_t ea = (uint32_t)(0x83ECB0u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint64_t>(ea)))); }  // 00326854 fmul [0x0083ECB0]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Sub(d, s)); x87_pop(c); }  // 0032685A fsubp st1, st0
    CallAt(c, 0x001F0BF4, 0x00326861);  // 0032685C call 0x001F0BF4
    W32(c.esi + 0x1CCu, c.eax);  // 00326861 mov [esi+0x1CC], eax
    c.eax = R32(c.edi);  // 00326867 mov eax, [edi]
    c.ecx = c.edi;  // 00326869 mov ecx, edi
    CallAt(c, R32(c.eax + 0xA0u), 0x00326871);  // 0032686B call [eax+0xA0]
    { uint32_t ea = (uint32_t)(c.esi + 0x1C8u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00326871 fild [esi+0x1C8]
    { uint32_t ea = (uint32_t)(0x83ECB0u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint64_t>(ea)))); }  // 00326877 fmul [0x0083ECB0]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Sub(d, s)); x87_pop(c); }  // 0032687D fsubp st1, st0
    CallAt(c, 0x001F0BF4, 0x00326884);  // 0032687F call 0x001F0BF4
    W32(c.esi + 0x1D0u, c.eax);  // 00326884 mov [esi+0x1D0], eax
    c.edx = R32(c.edi);  // 0032688A mov edx, [edi]
    Push(c, 0x0u);  // 0032688C push 0x00
    c.ecx = c.edi;  // 0032688E mov ecx, edi
    CallAt(c, R32(c.edx + 0x7Cu), 0x00326893);  // 00326890 call [edx+0x7C]
    c.edi = c.esi + 0x98u;  // 00326893 lea edi, [esi+0x98]
    Push(c, c.edi);  // 00326899 push edi
    CallAt(c, 0x0005DDB0, 0x0032689F);  // 0032689A call 0x0005DDB0
    c.eax = R32(c.esi + 0x1D0u);  // 0032689F mov eax, [esi+0x1D0]
    c.edx = R32(c.esi + 0x1C8u);  // 003268A5 mov edx, [esi+0x1C8]
    c.ecx = R32(c.esi + 0x1CCu);  // 003268AB mov ecx, [esi+0x1CC]
    c.edx = c.edx + c.eax;  // 003268B1 add edx, eax
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 003268B3 cvtsi2ss xmm0, edx
    c.edx = R32(c.esi + 0x1C4u);  // 003268B7 mov edx, [esi+0x1C4]
    W32(c.esp, c.xmm[0].u[0]);  // 003268BD movss [esp], xmm0
    c.esp = c.esp - 0xCu;  // 003268C2 sub esp, 0x0C
    c.edx = c.edx + c.ecx;  // 003268C5 add edx, ecx
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 003268C7 cvtsi2ss xmm0, edx
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 003268CB movss [esp+0x08], xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 003268D1 cvtsi2ss xmm0, eax
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 003268D5 movss [esp+0x04], xmm0
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 003268DB cvtsi2ss xmm0, ecx
    W32(c.esp, c.xmm[0].u[0]);  // 003268DF movss [esp], xmm0
    Push(c, c.edi);  // 003268E4 push edi
    CallAt(c, 0x0005DED0, 0x003268EA);  // 003268E5 call 0x0005DED0
    Push(c, 0x0u);  // 003268EA push 0x00
    Push(c, c.edi);  // 003268EC push edi
    CallAt(c, 0x0005DF20, 0x003268F2);  // 003268ED call 0x0005DF20
    c.edi = c.esi + 0xFCu;  // 003268F2 lea edi, [esi+0xFC]
    Push(c, c.edi);  // 003268F8 push edi
    CallAt(c, 0x0005DDB0, 0x003268FE);  // 003268F9 call 0x0005DDB0
    Push(c, 0x43D70000u);  // 003268FE push 0x43D70000
    Push(c, 0x44098000u);  // 00326903 push 0x44098000
    Push(c, 0x42200000u);  // 00326908 push 0x42200000
    Push(c, 0x42C80000u);  // 0032690D push 0x42C80000
    Push(c, c.edi);  // 00326912 push edi
    CallAt(c, 0x0005DED0, 0x00326918);  // 00326913 call 0x0005DED0
    Push(c, 0x0u);  // 00326918 push 0x00
    Push(c, c.edi);  // 0032691A push edi
    CallAt(c, 0x0005DF20, 0x00326920);  // 0032691B call 0x0005DF20
    c.esi = c.esi + 0x160u;  // 00326920 add esi, 0x160
    Push(c, c.esi);  // 00326926 push esi
    CallAt(c, 0x0005DDB0, 0x0032692C);  // 00326927 call 0x0005DDB0
    c.esp = c.esp + 0x40u;  // 0032692C add esp, 0x40
    Push(c, 0x43F00000u);  // 0032692F push 0x43F00000
    Push(c, 0x44200000u);  // 00326934 push 0x44200000
    Push(c, 0x0u);  // 00326939 push 0x00
    Push(c, 0x0u);  // 0032693B push 0x00
    Push(c, c.esi);  // 0032693D push esi
    CallAt(c, 0x0005DED0, 0x00326943);  // 0032693E call 0x0005DED0
    Push(c, 0xFF000000u);  // 00326943 push 0xFF000000
    Push(c, c.esi);  // 00326948 push esi
    CallAt(c, 0x0005DEB0, 0x0032694E);  // 00326949 call 0x0005DEB0
    Push(c, 0x3F800000u);  // 0032694E push 0x3F800000
    Push(c, c.esi);  // 00326953 push esi
    CallAt(c, 0x0005DF20, 0x00326959);  // 00326954 call 0x0005DF20
    c.esp = c.esp + 0x24u;  // 00326959 add esp, 0x24
    c.edi = Pop(c);  // 0032695C pop edi
    c.esi = Pop(c);  // 0032695D pop esi
    c.ebx = Pop(c);  // 0032695E pop ebx
    c.ecx = Pop(c);  // 0032695F pop ecx
    return Ret(c);  // 00326960 ret
}

// FE_SetupBonusCharactersMenu (00326F20): the bonus characters page put together: title, the choices for the seven characters, their stamps, the help bar, name, stats and story texts and the picture's quad
void FE_SetupBonusCharactersMenu(X86Context& c) {
    Push(c, c.ecx);  // 00326F20 push ecx
    Push(c, c.ebx);  // 00326F21 push ebx
    Push(c, c.edi);  // 00326F22 push edi
    c.edi = c.eax;  // 00326F23 mov edi, eax
    Push(c, 0x2u);  // 00326F25 push 0x02
    W32(c.esi + 0x34u, c.edi);  // 00326F27 mov [esi+0x34], edi
    CallAt(c, 0x00310070, 0x00326F2F);  // 00326F2A call 0x00310070
    c.eax = R32(c.esi + 0x34u);  // 00326F2F mov eax, [esi+0x34]
    Push(c, c.eax);  // 00326F32 push eax
    c.ebx = 0x82B91Cu;  // 00326F33 mov ebx, 0x82B91C
    CallAt(c, 0x003215C0, 0x00326F3D);  // 00326F38 call 0x003215C0
    c.edx = R32(c.eax);  // 00326F3D mov edx, [eax]
    Push(c, 0x82BBC8u);  // 00326F3F push 0x82BBC8
    c.ecx = c.eax;  // 00326F44 mov ecx, eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x00326F49);  // 00326F46 call [edx+0x6C]
    c.eax = R32(c.esi + 0x34u);  // 00326F49 mov eax, [esi+0x34]
    Push(c, c.eax);  // 00326F4C push eax
    CallAt(c, 0x003215C0, 0x00326F52);  // 00326F4D call 0x003215C0
    c.edx = R32(c.eax);  // 00326F52 mov edx, [eax]
    W8(c.esp + 0x8u, uint8_t(0x19u));  // 00326F54 mov byte ptr [esp+0x08], 0x19
    W8(c.esp + 0x9u, uint8_t(0x21u));  // 00326F59 mov byte ptr [esp+0x09], 0x21
    W8(c.esp + 0xAu, uint8_t(0x28u));  // 00326F5E mov byte ptr [esp+0x0A], 0x28
    W8(c.esp + 0xBu, uint8_t(0xFFu));  // 00326F63 mov byte ptr [esp+0x0B], 0xFF
    c.ecx = R32(c.esp + 0x8u);  // 00326F68 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 00326F6C push ecx
    c.ecx = c.eax;  // 00326F6D mov ecx, eax
    CallAt(c, R32(c.edx + 0x90u), 0x00326F75);  // 00326F6F call [edx+0x90]
    c.edx = R32(c.esi + 0x34u);  // 00326F75 mov edx, [esi+0x34]
    c.edi = R32(c.esi);  // 00326F78 mov edi, [esi]
    Push(c, 0x0u);  // 00326F7A push 0x00
    Push(c, c.edx);  // 00326F7C push edx
    c.ebx = 0x82B908u;  // 00326F7D mov ebx, 0x82B908
    CallAt(c, 0x003215C0, 0x00326F87);  // 00326F82 call 0x003215C0
    Push(c, c.eax);  // 00326F87 push eax
    Push(c, 0x0u);  // 00326F88 push 0x00
    c.ecx = c.esi;  // 00326F8A mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00326F8F);  // 00326F8C call [edi+0x04]
    c.eax = R32(c.esi + 0x34u);  // 00326F8F mov eax, [esi+0x34]
    c.edi = R32(c.esi);  // 00326F92 mov edi, [esi]
    Push(c, 0x0u);  // 00326F94 push 0x00
    Push(c, c.eax);  // 00326F96 push eax
    c.ebx = 0x82B8F8u;  // 00326F97 mov ebx, 0x82B8F8
    CallAt(c, 0x003215C0, 0x00326FA1);  // 00326F9C call 0x003215C0
    Push(c, c.eax);  // 00326FA1 push eax
    Push(c, 0x1u);  // 00326FA2 push 0x01
    c.ecx = c.esi;  // 00326FA4 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00326FA9);  // 00326FA6 call [edi+0x04]
    c.ecx = R32(c.esi + 0x34u);  // 00326FA9 mov ecx, [esi+0x34]
    c.edi = R32(c.esi);  // 00326FAC mov edi, [esi]
    Push(c, 0x0u);  // 00326FAE push 0x00
    Push(c, c.ecx);  // 00326FB0 push ecx
    c.ebx = 0x82B8E8u;  // 00326FB1 mov ebx, 0x82B8E8
    CallAt(c, 0x003215C0, 0x00326FBB);  // 00326FB6 call 0x003215C0
    Push(c, c.eax);  // 00326FBB push eax
    Push(c, 0x2u);  // 00326FBC push 0x02
    c.ecx = c.esi;  // 00326FBE mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00326FC3);  // 00326FC0 call [edi+0x04]
    c.edx = R32(c.esi + 0x34u);  // 00326FC3 mov edx, [esi+0x34]
    c.edi = R32(c.esi);  // 00326FC6 mov edi, [esi]
    Push(c, 0x0u);  // 00326FC8 push 0x00
    Push(c, c.edx);  // 00326FCA push edx
    c.ebx = 0x82B8E0u;  // 00326FCB mov ebx, 0x82B8E0
    CallAt(c, 0x003215C0, 0x00326FD5);  // 00326FD0 call 0x003215C0
    Push(c, c.eax);  // 00326FD5 push eax
    Push(c, 0x3u);  // 00326FD6 push 0x03
    c.ecx = c.esi;  // 00326FD8 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00326FDD);  // 00326FDA call [edi+0x04]
    c.eax = R32(c.esi + 0x34u);  // 00326FDD mov eax, [esi+0x34]
    c.edi = R32(c.esi);  // 00326FE0 mov edi, [esi]
    Push(c, 0x0u);  // 00326FE2 push 0x00
    Push(c, c.eax);  // 00326FE4 push eax
    c.ebx = 0x82B8D4u;  // 00326FE5 mov ebx, 0x82B8D4
    CallAt(c, 0x003215C0, 0x00326FEF);  // 00326FEA call 0x003215C0
    Push(c, c.eax);  // 00326FEF push eax
    Push(c, 0x4u);  // 00326FF0 push 0x04
    c.ecx = c.esi;  // 00326FF2 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00326FF7);  // 00326FF4 call [edi+0x04]
    c.ecx = R32(c.esi + 0x34u);  // 00326FF7 mov ecx, [esi+0x34]
    c.edi = R32(c.esi);  // 00326FFA mov edi, [esi]
    Push(c, 0x0u);  // 00326FFC push 0x00
    Push(c, c.ecx);  // 00326FFE push ecx
    c.ebx = 0x82B8C4u;  // 00326FFF mov ebx, 0x82B8C4
    CallAt(c, 0x003215C0, 0x00327009);  // 00327004 call 0x003215C0
    Push(c, c.eax);  // 00327009 push eax
    Push(c, 0x5u);  // 0032700A push 0x05
    c.ecx = c.esi;  // 0032700C mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00327011);  // 0032700E call [edi+0x04]
    c.edx = R32(c.esi + 0x34u);  // 00327011 mov edx, [esi+0x34]
    c.edi = R32(c.esi);  // 00327014 mov edi, [esi]
    Push(c, 0x0u);  // 00327016 push 0x00
    Push(c, c.edx);  // 00327018 push edx
    c.ebx = 0x82B8B4u;  // 00327019 mov ebx, 0x82B8B4
    CallAt(c, 0x003215C0, 0x00327023);  // 0032701E call 0x003215C0
    Push(c, c.eax);  // 00327023 push eax
    Push(c, 0x6u);  // 00327024 push 0x06
    c.ecx = c.esi;  // 00327026 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x0032702B);  // 00327028 call [edi+0x04]
    c.eax = R32(c.esi + 0x4u);  // 0032702B mov eax, [esi+0x04]
    c.ecx = R32(c.eax);  // 0032702E mov ecx, [eax]
    c.edx = R32(c.ecx);  // 00327030 mov edx, [ecx]
    Push(c, 0x82B9A8u);  // 00327032 push 0x82B9A8
    CallAt(c, R32(c.edx + 0x30u), 0x0032703A);  // 00327037 call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 0032703A mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 0032703D mov ecx, [eax+0x04]
    c.edx = R32(c.ecx);  // 00327040 mov edx, [ecx]
    Push(c, 0x82B994u);  // 00327042 push 0x82B994
    CallAt(c, R32(c.edx + 0x30u), 0x0032704A);  // 00327047 call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 0032704A mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 0032704D mov ecx, [eax+0x08]
    c.edx = R32(c.ecx);  // 00327050 mov edx, [ecx]
    Push(c, 0x82B980u);  // 00327052 push 0x82B980
    CallAt(c, R32(c.edx + 0x30u), 0x0032705A);  // 00327057 call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 0032705A mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0xCu);  // 0032705D mov ecx, [eax+0x0C]
    c.edx = R32(c.ecx);  // 00327060 mov edx, [ecx]
    Push(c, 0x82B96Cu);  // 00327062 push 0x82B96C
    CallAt(c, R32(c.edx + 0x30u), 0x0032706A);  // 00327067 call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 0032706A mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x10u);  // 0032706D mov ecx, [eax+0x10]
    c.edx = R32(c.ecx);  // 00327070 mov edx, [ecx]
    Push(c, 0x82B958u);  // 00327072 push 0x82B958
    CallAt(c, R32(c.edx + 0x30u), 0x0032707A);  // 00327077 call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 0032707A mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x14u);  // 0032707D mov ecx, [eax+0x14]
    c.edx = R32(c.ecx);  // 00327080 mov edx, [ecx]
    Push(c, 0x82B944u);  // 00327082 push 0x82B944
    CallAt(c, R32(c.edx + 0x30u), 0x0032708A);  // 00327087 call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 0032708A mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x18u);  // 0032708D mov ecx, [eax+0x18]
    c.edx = R32(c.ecx);  // 00327090 mov edx, [ecx]
    Push(c, 0x82B930u);  // 00327092 push 0x82B930
    CallAt(c, R32(c.edx + 0x30u), 0x0032709A);  // 00327097 call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 0032709A mov eax, [esi+0x34]
    Push(c, 0x82BA98u);  // 0032709D push 0x82BA98
    c.edi = c.esi + 0x44u;  // 003270A2 lea edi, [esi+0x44]
    CallAt(c, 0x00321650, 0x003270AA);  // 003270A5 call 0x00321650
    W32(c.edi, c.eax);  // 003270AA mov [edi], eax
    c.eax = R32(c.esi + 0x34u);  // 003270AC mov eax, [esi+0x34]
    Push(c, 0x82B8A8u);  // 003270AF push 0x82B8A8
    CallAt(c, 0x00321650, 0x003270B9);  // 003270B4 call 0x00321650
    W32(c.esi + 0x48u, c.eax);  // 003270B9 mov [esi+0x48], eax
    c.eax = R32(c.esi + 0x34u);  // 003270BC mov eax, [esi+0x34]
    Push(c, 0x82B89Cu);  // 003270BF push 0x82B89C
    CallAt(c, 0x00321650, 0x003270C9);  // 003270C4 call 0x00321650
    W32(c.esi + 0x4Cu, c.eax);  // 003270C9 mov [esi+0x4C], eax
    c.eax = R32(c.esi + 0x34u);  // 003270CC mov eax, [esi+0x34]
    Push(c, 0x82B890u);  // 003270CF push 0x82B890
    CallAt(c, 0x00321650, 0x003270D9);  // 003270D4 call 0x00321650
    W32(c.esi + 0x50u, c.eax);  // 003270D9 mov [esi+0x50], eax
    c.eax = R32(c.esi + 0x34u);  // 003270DC mov eax, [esi+0x34]
    Push(c, 0x82B884u);  // 003270DF push 0x82B884
    CallAt(c, 0x00321650, 0x003270E9);  // 003270E4 call 0x00321650
    W32(c.esi + 0x54u, c.eax);  // 003270E9 mov [esi+0x54], eax
    c.eax = R32(c.esi + 0x34u);  // 003270EC mov eax, [esi+0x34]
    Push(c, 0x82B878u);  // 003270EF push 0x82B878
    CallAt(c, 0x00321650, 0x003270F9);  // 003270F4 call 0x00321650
    W32(c.esi + 0x58u, c.eax);  // 003270F9 mov [esi+0x58], eax
    c.eax = R32(c.esi + 0x34u);  // 003270FC mov eax, [esi+0x34]
    Push(c, 0x82B86Cu);  // 003270FF push 0x82B86C
    CallAt(c, 0x00321650, 0x00327109);  // 00327104 call 0x00321650
    W32(c.esi + 0x5Cu, c.eax);  // 00327109 mov [esi+0x5C], eax
    c.ebx = 0x7u;  // 0032710C mov ebx, 0x07
loc_00327111:
    c.ecx = R32(c.edi);  // 00327111 mov ecx, [edi]
    c.eax = R32(c.ecx);  // 00327113 mov eax, [ecx]
    Push(c, 0x0u);  // 00327115 push 0x00
    CallAt(c, R32(c.eax + 0x7Cu), 0x0032711A);  // 00327117 call [eax+0x7C]
    c.edi = c.edi + 0x4u;  // 0032711A add edi, 0x04
    c.ebx = c.ebx - 1u;  // 0032711D dec ebx
    if (c.ebx != 0) goto loc_00327111;  // 0032711E jnz 0x00327111
    c.ecx = R32(c.esi + 0x34u);  // 00327120 mov ecx, [esi+0x34]
    Push(c, c.ecx);  // 00327123 push ecx
    c.ebx = 0x82CBD0u;  // 00327124 mov ebx, 0x82CBD0
    CallAt(c, 0x003215C0, 0x0032712E);  // 00327129 call 0x003215C0
    Push(c, 0x98u);  // 0032712E push 0x98
    c.edi = c.eax;  // 00327133 mov edi, eax
    CallAt(c, 0x00042C10, 0x0032713A);  // 00327135 call 0x00042C10
    c.ebx = c.eax;  // 0032713A mov ebx, eax
    c.esp = c.esp + 0x4u;  // 0032713C add esp, 0x04
    if (c.ebx != 0) {  // 00327141 jz 0x0032719A
        c.edx = R32(c.edi);  // 00327143 mov edx, [edi]
        c.eax = c.esp + 0x8u;  // 00327145 lea eax, [esp+0x08]
        Push(c, c.eax);  // 00327149 push eax
        c.ecx = c.edi;  // 0032714A mov ecx, edi
        CallAt(c, R32(c.edx + 0xB4u), 0x00327152);  // 0032714C call [edx+0xB4]
        c.ecx = R32(c.eax);  // 00327152 mov ecx, [eax]
        c.edx = R32(c.edi);  // 00327154 mov edx, [edi]
        Push(c, c.ecx);  // 00327156 push ecx
        c.ecx = c.edi;  // 00327157 mov ecx, edi
        CallAt(c, R32(c.edx + 0xA4u), 0x0032715F);  // 00327159 call [edx+0xA4]
        c.eax = R32(c.edi);  // 0032715F mov eax, [edi]
        Push(c, c.ecx);  // 00327161 push ecx
        FstpF(c, c.esp);  // 00327162 fstp [esp]
        Push(c, 0x0u);  // 00327165 push 0x00
        Push(c, 0x0u);  // 00327167 push 0x00
        c.ecx = c.edi;  // 00327169 mov ecx, edi
        CallAt(c, R32(c.eax + 0xCCu), 0x00327171);  // 0032716B call [eax+0xCC]
        c.edx = R32(c.edi);  // 00327171 mov edx, [edi]
        Push(c, c.ecx);  // 00327173 push ecx
        c.ecx = c.edi;  // 00327174 mov ecx, edi
        FstpF(c, c.esp);  // 00327176 fstp [esp]
        CallAt(c, R32(c.edx + 0xC8u), 0x0032717F);  // 00327179 call [edx+0xC8]
        c.eax = R32(c.edi);  // 0032717F mov eax, [edi]
        Push(c, c.ecx);  // 00327181 push ecx
        c.ecx = c.edi;  // 00327182 mov ecx, edi
        FstpF(c, c.esp);  // 00327184 fstp [esp]
        CallAt(c, R32(c.eax + 0xB0u), 0x0032718D);  // 00327187 call [eax+0xB0]
        Push(c, c.eax);  // 0032718D push eax
        Push(c, c.ebx);  // 0032718E push ebx
        c.ecx = 0u;  // 0032718F xor ecx, ecx
        c.edx = 0u;  // 00327191 xor edx, edx
        CallAt(c, 0x00320690, 0x00327198);  // 00327193 call 0x00320690
        goto loc_0032719C;  // 00327198 jmp 0x0032719C
    }
    c.eax = 0u;  // 0032719A xor eax, eax
loc_0032719C:
    W32(c.esi + 0x38u, c.eax);  // 0032719C mov [esi+0x38], eax
    c.edx = R32(c.eax);  // 0032719F mov edx, [eax]
    Push(c, 0x1u);  // 003271A1 push 0x01
    c.ecx = c.eax;  // 003271A3 mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x003271AB);  // 003271A5 call [edx+0x13C]
    c.ecx = R32(c.esi + 0x38u);  // 003271AB mov ecx, [esi+0x38]
    c.eax = R32(c.ecx);  // 003271AE mov eax, [ecx]
    Push(c, 0x82B854u);  // 003271B0 push 0x82B854
    CallAt(c, R32(c.eax + 0x6Cu), 0x003271B8);  // 003271B5 call [eax+0x6C]
    c.ecx = R32(c.esi + 0x34u);  // 003271B8 mov ecx, [esi+0x34]
    Push(c, c.ecx);  // 003271BB push ecx
    c.ebx = 0x82B844u;  // 003271BC mov ebx, 0x82B844
    CallAt(c, 0x003215C0, 0x003271C6);  // 003271C1 call 0x003215C0
    W32(c.esi + 0x68u, c.eax);  // 003271C6 mov [esi+0x68], eax
    c.edx = R32(c.eax);  // 003271C9 mov edx, [eax]
    Push(c, 0x82B830u);  // 003271CB push 0x82B830
    c.ecx = c.eax;  // 003271D0 mov ecx, eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x003271D5);  // 003271D2 call [edx+0x6C]
    c.ecx = R32(c.esi + 0x68u);  // 003271D5 mov ecx, [esi+0x68]
    c.eax = R32(c.ecx);  // 003271D8 mov eax, [ecx]
    W8(c.esp + 0x8u, uint8_t(0x19u));  // 003271DA mov byte ptr [esp+0x08], 0x19
    W8(c.esp + 0x9u, uint8_t(0x21u));  // 003271DF mov byte ptr [esp+0x09], 0x21
    W8(c.esp + 0xAu, uint8_t(0x28u));  // 003271E4 mov byte ptr [esp+0x0A], 0x28
    W8(c.esp + 0xBu, uint8_t(0xFFu));  // 003271E9 mov byte ptr [esp+0x0B], 0xFF
    c.edx = R32(c.esp + 0x8u);  // 003271EE mov edx, [esp+0x08]
    Push(c, c.edx);  // 003271F2 push edx
    CallAt(c, R32(c.eax + 0x90u), 0x003271F9);  // 003271F3 call [eax+0x90]
    c.eax = R32(c.esi + 0x34u);  // 003271F9 mov eax, [esi+0x34]
    Push(c, c.eax);  // 003271FC push eax
    c.ebx = 0x82B820u;  // 003271FD mov ebx, 0x82B820
    CallAt(c, 0x003215C0, 0x00327207);  // 00327202 call 0x003215C0
    Push(c, 0x98u);  // 00327207 push 0x98
    c.edi = c.eax;  // 0032720C mov edi, eax
    CallAt(c, 0x00042C10, 0x00327213);  // 0032720E call 0x00042C10
    c.ebx = c.eax;  // 00327213 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 00327215 add esp, 0x04
    if (c.ebx != 0) {  // 0032721A jz 0x00327279
        c.edx = R32(c.edi);  // 0032721C mov edx, [edi]
        c.eax = c.esp + 0x8u;  // 0032721E lea eax, [esp+0x08]
        Push(c, c.eax);  // 00327222 push eax
        c.ecx = c.edi;  // 00327223 mov ecx, edi
        CallAt(c, R32(c.edx + 0xB4u), 0x0032722B);  // 00327225 call [edx+0xB4]
        c.ecx = R32(c.eax);  // 0032722B mov ecx, [eax]
        c.edx = R32(c.edi);  // 0032722D mov edx, [edi]
        Push(c, c.ecx);  // 0032722F push ecx
        c.ecx = c.edi;  // 00327230 mov ecx, edi
        CallAt(c, R32(c.edx + 0xA4u), 0x00327238);  // 00327232 call [edx+0xA4]
        c.eax = R32(c.edi);  // 00327238 mov eax, [edi]
        Push(c, c.ecx);  // 0032723A push ecx
        FstpF(c, c.esp);  // 0032723B fstp [esp]
        Push(c, 0x0u);  // 0032723E push 0x00
        Push(c, 0x0u);  // 00327240 push 0x00
        c.ecx = c.edi;  // 00327242 mov ecx, edi
        CallAt(c, R32(c.eax + 0xCCu), 0x0032724A);  // 00327244 call [eax+0xCC]
        c.edx = R32(c.edi);  // 0032724A mov edx, [edi]
        Push(c, c.ecx);  // 0032724C push ecx
        c.ecx = c.edi;  // 0032724D mov ecx, edi
        FstpF(c, c.esp);  // 0032724F fstp [esp]
        CallAt(c, R32(c.edx + 0xC8u), 0x00327258);  // 00327252 call [edx+0xC8]
        c.eax = R32(c.edi);  // 00327258 mov eax, [edi]
        Push(c, c.ecx);  // 0032725A push ecx
        c.ecx = c.edi;  // 0032725B mov ecx, edi
        FstpF(c, c.esp);  // 0032725D fstp [esp]
        CallAt(c, R32(c.eax + 0xB0u), 0x00327266);  // 00327260 call [eax+0xB0]
        Push(c, c.eax);  // 00327266 push eax
        Push(c, c.ebx);  // 00327267 push ebx
        c.ecx = 0x40u;  // 00327268 mov ecx, 0x40
        c.edx = 0x10u;  // 0032726D mov edx, 0x10
        CallAt(c, 0x00320690, 0x00327277);  // 00327272 call 0x00320690
        goto loc_0032727B;  // 00327277 jmp 0x0032727B
    }
    c.eax = 0u;  // 00327279 xor eax, eax
loc_0032727B:
    W32(c.esi + 0x6Cu, c.eax);  // 0032727B mov [esi+0x6C], eax
    c.edx = R32(c.eax);  // 0032727E mov edx, [eax]
    Push(c, 0x6u);  // 00327280 push 0x06
    c.ecx = c.eax;  // 00327282 mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x0032728A);  // 00327284 call [edx+0x13C]
    c.ecx = R32(c.esi + 0x6Cu);  // 0032728A mov ecx, [esi+0x6C]
    c.eax = R32(c.ecx);  // 0032728D mov eax, [ecx]
    Push(c, 0xBF800000u);  // 0032728F push 0xBF800000
    Push(c, 0x12Cu);  // 00327294 push 0x12C
    Push(c, 0x82B80Cu);  // 00327299 push 0x82B80C
    CallAt(c, R32(c.eax + 0x140u), 0x003272A4);  // 0032729E call [eax+0x140]
    c.ecx = R32(c.esi + 0x6Cu);  // 003272A4 mov ecx, [esi+0x6C]
    c.edx = R32(c.ecx);  // 003272A7 mov edx, [ecx]
    W8(c.esp + 0x8u, uint8_t(0x19u));  // 003272A9 mov byte ptr [esp+0x08], 0x19
    W8(c.esp + 0x9u, uint8_t(0x21u));  // 003272AE mov byte ptr [esp+0x09], 0x21
    W8(c.esp + 0xAu, uint8_t(0x28u));  // 003272B3 mov byte ptr [esp+0x0A], 0x28
    W8(c.esp + 0xBu, uint8_t(0xFFu));  // 003272B8 mov byte ptr [esp+0x0B], 0xFF
    c.eax = R32(c.esp + 0x8u);  // 003272BD mov eax, [esp+0x08]
    Push(c, c.eax);  // 003272C1 push eax
    CallAt(c, R32(c.edx + 0x90u), 0x003272C8);  // 003272C2 call [edx+0x90]
    c.ecx = R32(c.esi + 0x34u);  // 003272C8 mov ecx, [esi+0x34]
    Push(c, c.ecx);  // 003272CB push ecx
    c.ebx = 0x82B7FCu;  // 003272CC mov ebx, 0x82B7FC
    CallAt(c, 0x003215C0, 0x003272D6);  // 003272D1 call 0x003215C0
    Push(c, 0x98u);  // 003272D6 push 0x98
    c.edi = c.eax;  // 003272DB mov edi, eax
    CallAt(c, 0x00042C10, 0x003272E2);  // 003272DD call 0x00042C10
    c.ebx = c.eax;  // 003272E2 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 003272E4 add esp, 0x04
    if (c.ebx != 0) {  // 003272E9 jz 0x00327348
        c.edx = R32(c.edi);  // 003272EB mov edx, [edi]
        c.eax = c.esp + 0x8u;  // 003272ED lea eax, [esp+0x08]
        Push(c, c.eax);  // 003272F1 push eax
        c.ecx = c.edi;  // 003272F2 mov ecx, edi
        CallAt(c, R32(c.edx + 0xB4u), 0x003272FA);  // 003272F4 call [edx+0xB4]
        c.ecx = R32(c.eax);  // 003272FA mov ecx, [eax]
        c.edx = R32(c.edi);  // 003272FC mov edx, [edi]
        Push(c, c.ecx);  // 003272FE push ecx
        c.ecx = c.edi;  // 003272FF mov ecx, edi
        CallAt(c, R32(c.edx + 0xA4u), 0x00327307);  // 00327301 call [edx+0xA4]
        c.eax = R32(c.edi);  // 00327307 mov eax, [edi]
        Push(c, c.ecx);  // 00327309 push ecx
        FstpF(c, c.esp);  // 0032730A fstp [esp]
        Push(c, 0x0u);  // 0032730D push 0x00
        Push(c, 0x0u);  // 0032730F push 0x00
        c.ecx = c.edi;  // 00327311 mov ecx, edi
        CallAt(c, R32(c.eax + 0xCCu), 0x00327319);  // 00327313 call [eax+0xCC]
        c.edx = R32(c.edi);  // 00327319 mov edx, [edi]
        Push(c, c.ecx);  // 0032731B push ecx
        c.ecx = c.edi;  // 0032731C mov ecx, edi
        FstpF(c, c.esp);  // 0032731E fstp [esp]
        CallAt(c, R32(c.edx + 0xC8u), 0x00327327);  // 00327321 call [edx+0xC8]
        c.eax = R32(c.edi);  // 00327327 mov eax, [edi]
        Push(c, c.ecx);  // 00327329 push ecx
        c.ecx = c.edi;  // 0032732A mov ecx, edi
        FstpF(c, c.esp);  // 0032732C fstp [esp]
        CallAt(c, R32(c.eax + 0xB0u), 0x00327335);  // 0032732F call [eax+0xB0]
        Push(c, c.eax);  // 00327335 push eax
        Push(c, c.ebx);  // 00327336 push ebx
        c.ecx = 0x40u;  // 00327337 mov ecx, 0x40
        c.edx = 0x10u;  // 0032733C mov edx, 0x10
        CallAt(c, 0x00320690, 0x00327346);  // 00327341 call 0x00320690
        goto loc_0032734A;  // 00327346 jmp 0x0032734A
    }
    c.eax = 0u;  // 00327348 xor eax, eax
loc_0032734A:
    W32(c.esi + 0x70u, c.eax);  // 0032734A mov [esi+0x70], eax
    c.edx = R32(c.eax);  // 0032734D mov edx, [eax]
    Push(c, 0x6u);  // 0032734F push 0x06
    c.ecx = c.eax;  // 00327351 mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x00327359);  // 00327353 call [edx+0x13C]
    c.ecx = R32(c.esi + 0x70u);  // 00327359 mov ecx, [esi+0x70]
    c.eax = R32(c.ecx);  // 0032735C mov eax, [ecx]
    Push(c, 0xBF800000u);  // 0032735E push 0xBF800000
    Push(c, 0x12Cu);  // 00327363 push 0x12C
    Push(c, 0x82B7E8u);  // 00327368 push 0x82B7E8
    CallAt(c, R32(c.eax + 0x140u), 0x00327373);  // 0032736D call [eax+0x140]
    c.ecx = R32(c.esi + 0x70u);  // 00327373 mov ecx, [esi+0x70]
    c.edx = R32(c.ecx);  // 00327376 mov edx, [ecx]
    W8(c.esp + 0x8u, uint8_t(0x19u));  // 00327378 mov byte ptr [esp+0x08], 0x19
    W8(c.esp + 0x9u, uint8_t(0x21u));  // 0032737D mov byte ptr [esp+0x09], 0x21
    W8(c.esp + 0xAu, uint8_t(0x28u));  // 00327382 mov byte ptr [esp+0x0A], 0x28
    W8(c.esp + 0xBu, uint8_t(0xFFu));  // 00327387 mov byte ptr [esp+0x0B], 0xFF
    c.eax = R32(c.esp + 0x8u);  // 0032738C mov eax, [esp+0x08]
    Push(c, c.eax);  // 00327390 push eax
    CallAt(c, R32(c.edx + 0x90u), 0x00327397);  // 00327391 call [edx+0x90]
    c.eax = R32(c.esi + 0x34u);  // 00327397 mov eax, [esi+0x34]
    Push(c, 0x82BA40u);  // 0032739A push 0x82BA40
    CallAt(c, 0x00321650, 0x003273A4);  // 0032739F call 0x00321650
    c.edi = c.eax;  // 003273A4 mov edi, eax
    c.edx = R32(c.edi);  // 003273A6 mov edx, [edi]
    c.ecx = c.edi;  // 003273A8 mov ecx, edi
    CallAt(c, R32(c.edx + 0xB0u), 0x003273B0);  // 003273AA call [edx+0xB0]
    CallAt(c, 0x001F0BF4, 0x003273B5);  // 003273B0 call 0x001F0BF4
    W32(c.esi + 0xE4u, c.eax);  // 003273B5 mov [esi+0xE4], eax
    c.eax = R32(c.edi);  // 003273BB mov eax, [edi]
    c.ecx = c.edi;  // 003273BD mov ecx, edi
    CallAt(c, R32(c.eax + 0xB4u), 0x003273C5);  // 003273BF call [eax+0xB4]
    CallAt(c, 0x001F0BF4, 0x003273CA);  // 003273C5 call 0x001F0BF4
    W32(c.esi + 0xE8u, c.eax);  // 003273CA mov [esi+0xE8], eax
    c.edx = R32(c.edi);  // 003273D0 mov edx, [edi]
    c.ecx = c.edi;  // 003273D2 mov ecx, edi
    CallAt(c, R32(c.edx + 0x9Cu), 0x003273DA);  // 003273D4 call [edx+0x9C]
    { uint32_t ea = (uint32_t)(c.esi + 0xE4u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 003273DA fild [esi+0xE4]
    { uint32_t ea = (uint32_t)(0x83ECB0u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint64_t>(ea)))); }  // 003273E0 fmul [0x0083ECB0]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Sub(d, s)); x87_pop(c); }  // 003273E6 fsubp st1, st0
    CallAt(c, 0x001F0BF4, 0x003273ED);  // 003273E8 call 0x001F0BF4
    W32(c.esi + 0xECu, c.eax);  // 003273ED mov [esi+0xEC], eax
    c.eax = R32(c.edi);  // 003273F3 mov eax, [edi]
    c.ecx = c.edi;  // 003273F5 mov ecx, edi
    CallAt(c, R32(c.eax + 0xA0u), 0x003273FD);  // 003273F7 call [eax+0xA0]
    { uint32_t ea = (uint32_t)(c.esi + 0xE8u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 003273FD fild [esi+0xE8]
    { uint32_t ea = (uint32_t)(0x83ECB0u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint64_t>(ea)))); }  // 00327403 fmul [0x0083ECB0]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Sub(d, s)); x87_pop(c); }  // 00327409 fsubp st1, st0
    CallAt(c, 0x001F0BF4, 0x00327410);  // 0032740B call 0x001F0BF4
    W32(c.esi + 0xF0u, c.eax);  // 00327410 mov [esi+0xF0], eax
    c.edx = R32(c.edi);  // 00327416 mov edx, [edi]
    Push(c, 0x0u);  // 00327418 push 0x00
    c.ecx = c.edi;  // 0032741A mov ecx, edi
    CallAt(c, R32(c.edx + 0x7Cu), 0x0032741F);  // 0032741C call [edx+0x7C]
    c.edi = c.esi + 0x80u;  // 0032741F lea edi, [esi+0x80]
    Push(c, c.edi);  // 00327425 push edi
    CallAt(c, 0x0005DDB0, 0x0032742B);  // 00327426 call 0x0005DDB0
    c.eax = R32(c.esi + 0xF0u);  // 0032742B mov eax, [esi+0xF0]
    c.edx = R32(c.esi + 0xE8u);  // 00327431 mov edx, [esi+0xE8]
    c.ecx = R32(c.esi + 0xECu);  // 00327437 mov ecx, [esi+0xEC]
    c.edx = c.edx + c.eax;  // 0032743D add edx, eax
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 0032743F cvtsi2ss xmm0, edx
    c.edx = R32(c.esi + 0xE4u);  // 00327443 mov edx, [esi+0xE4]
    W32(c.esp, c.xmm[0].u[0]);  // 00327449 movss [esp], xmm0
    c.esp = c.esp - 0xCu;  // 0032744E sub esp, 0x0C
    c.edx = c.edx + c.ecx;  // 00327451 add edx, ecx
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 00327453 cvtsi2ss xmm0, edx
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00327457 movss [esp+0x08], xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0032745D cvtsi2ss xmm0, eax
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00327461 movss [esp+0x04], xmm0
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 00327467 cvtsi2ss xmm0, ecx
    W32(c.esp, c.xmm[0].u[0]);  // 0032746B movss [esp], xmm0
    Push(c, c.edi);  // 00327470 push edi
    CallAt(c, 0x0005DED0, 0x00327476);  // 00327471 call 0x0005DED0
    Push(c, 0x0u);  // 00327476 push 0x00
    Push(c, c.edi);  // 00327478 push edi
    CallAt(c, 0x0005DF20, 0x0032747E);  // 00327479 call 0x0005DF20
    c.esp = c.esp + 0x1Cu;  // 0032747E add esp, 0x1C
    c.edi = Pop(c);  // 00327481 pop edi
    c.ebx = Pop(c);  // 00327482 pop ebx
    c.ecx = Pop(c);  // 00327483 pop ecx
    return Ret(c);  // 00327484 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00328210) { decomp::FE_SetupControllerConfigMenu(ctx); }
DECOMP_FUNC(00326460) { decomp::FE_SetupBonusVehiclesMenu(ctx); }
DECOMP_FUNC(00326F20) { decomp::FE_SetupBonusCharactersMenu(ctx); }
