// script / g_scr_runtime, agent 1 round 89: the constant strings' table and a script class' destructor
// Drafted by tools/decomp/draft.py and reviewed against the game's listing (each line keeps the instruction it comes
// from): the same registers, pushes, frames and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// ScrConstStrings_Construct (000270E0): (esi the table) the constant script strings' table (0x984AC0) built: 136 empty script string slots, one ScriptString_FromRep each
void ScrConstStrings_Construct(X86Context& c) {
    Push(c, 0x0u);  // 000270E0 push 0x00
    c.ecx = c.esi;  // 000270E2 mov ecx, esi
    CallAt(c, 0x0011D5D0, 0x000270E9);  // 000270E4 call 0x0011D5D0
    Push(c, 0x0u);  // 000270E9 push 0x00
    c.ecx = c.esi + 0x4u;  // 000270EB lea ecx, [esi+0x04]
    CallAt(c, 0x0011D5D0, 0x000270F3);  // 000270EE call 0x0011D5D0
    Push(c, 0x0u);  // 000270F3 push 0x00
    c.ecx = c.esi + 0x8u;  // 000270F5 lea ecx, [esi+0x08]
    CallAt(c, 0x0011D5D0, 0x000270FD);  // 000270F8 call 0x0011D5D0
    Push(c, 0x0u);  // 000270FD push 0x00
    c.ecx = c.esi + 0xCu;  // 000270FF lea ecx, [esi+0x0C]
    CallAt(c, 0x0011D5D0, 0x00027107);  // 00027102 call 0x0011D5D0
    Push(c, 0x0u);  // 00027107 push 0x00
    c.ecx = c.esi + 0x10u;  // 00027109 lea ecx, [esi+0x10]
    CallAt(c, 0x0011D5D0, 0x00027111);  // 0002710C call 0x0011D5D0
    Push(c, 0x0u);  // 00027111 push 0x00
    c.ecx = c.esi + 0x14u;  // 00027113 lea ecx, [esi+0x14]
    CallAt(c, 0x0011D5D0, 0x0002711B);  // 00027116 call 0x0011D5D0
    Push(c, 0x0u);  // 0002711B push 0x00
    c.ecx = c.esi + 0x18u;  // 0002711D lea ecx, [esi+0x18]
    CallAt(c, 0x0011D5D0, 0x00027125);  // 00027120 call 0x0011D5D0
    Push(c, 0x0u);  // 00027125 push 0x00
    c.ecx = c.esi + 0x1Cu;  // 00027127 lea ecx, [esi+0x1C]
    CallAt(c, 0x0011D5D0, 0x0002712F);  // 0002712A call 0x0011D5D0
    Push(c, 0x0u);  // 0002712F push 0x00
    c.ecx = c.esi + 0x20u;  // 00027131 lea ecx, [esi+0x20]
    CallAt(c, 0x0011D5D0, 0x00027139);  // 00027134 call 0x0011D5D0
    Push(c, 0x0u);  // 00027139 push 0x00
    c.ecx = c.esi + 0x24u;  // 0002713B lea ecx, [esi+0x24]
    CallAt(c, 0x0011D5D0, 0x00027143);  // 0002713E call 0x0011D5D0
    Push(c, 0x0u);  // 00027143 push 0x00
    c.ecx = c.esi + 0x28u;  // 00027145 lea ecx, [esi+0x28]
    CallAt(c, 0x0011D5D0, 0x0002714D);  // 00027148 call 0x0011D5D0
    Push(c, 0x0u);  // 0002714D push 0x00
    c.ecx = c.esi + 0x2Cu;  // 0002714F lea ecx, [esi+0x2C]
    CallAt(c, 0x0011D5D0, 0x00027157);  // 00027152 call 0x0011D5D0
    Push(c, 0x0u);  // 00027157 push 0x00
    c.ecx = c.esi + 0x30u;  // 00027159 lea ecx, [esi+0x30]
    CallAt(c, 0x0011D5D0, 0x00027161);  // 0002715C call 0x0011D5D0
    Push(c, 0x0u);  // 00027161 push 0x00
    c.ecx = c.esi + 0x34u;  // 00027163 lea ecx, [esi+0x34]
    CallAt(c, 0x0011D5D0, 0x0002716B);  // 00027166 call 0x0011D5D0
    Push(c, 0x0u);  // 0002716B push 0x00
    c.ecx = c.esi + 0x38u;  // 0002716D lea ecx, [esi+0x38]
    CallAt(c, 0x0011D5D0, 0x00027175);  // 00027170 call 0x0011D5D0
    Push(c, 0x0u);  // 00027175 push 0x00
    c.ecx = c.esi + 0x3Cu;  // 00027177 lea ecx, [esi+0x3C]
    CallAt(c, 0x0011D5D0, 0x0002717F);  // 0002717A call 0x0011D5D0
    Push(c, 0x0u);  // 0002717F push 0x00
    c.ecx = c.esi + 0x40u;  // 00027181 lea ecx, [esi+0x40]
    CallAt(c, 0x0011D5D0, 0x00027189);  // 00027184 call 0x0011D5D0
    Push(c, 0x0u);  // 00027189 push 0x00
    c.ecx = c.esi + 0x44u;  // 0002718B lea ecx, [esi+0x44]
    CallAt(c, 0x0011D5D0, 0x00027193);  // 0002718E call 0x0011D5D0
    Push(c, 0x0u);  // 00027193 push 0x00
    c.ecx = c.esi + 0x48u;  // 00027195 lea ecx, [esi+0x48]
    CallAt(c, 0x0011D5D0, 0x0002719D);  // 00027198 call 0x0011D5D0
    Push(c, 0x0u);  // 0002719D push 0x00
    c.ecx = c.esi + 0x4Cu;  // 0002719F lea ecx, [esi+0x4C]
    CallAt(c, 0x0011D5D0, 0x000271A7);  // 000271A2 call 0x0011D5D0
    Push(c, 0x0u);  // 000271A7 push 0x00
    c.ecx = c.esi + 0x50u;  // 000271A9 lea ecx, [esi+0x50]
    CallAt(c, 0x0011D5D0, 0x000271B1);  // 000271AC call 0x0011D5D0
    Push(c, 0x0u);  // 000271B1 push 0x00
    c.ecx = c.esi + 0x54u;  // 000271B3 lea ecx, [esi+0x54]
    CallAt(c, 0x0011D5D0, 0x000271BB);  // 000271B6 call 0x0011D5D0
    Push(c, 0x0u);  // 000271BB push 0x00
    c.ecx = c.esi + 0x58u;  // 000271BD lea ecx, [esi+0x58]
    CallAt(c, 0x0011D5D0, 0x000271C5);  // 000271C0 call 0x0011D5D0
    Push(c, 0x0u);  // 000271C5 push 0x00
    c.ecx = c.esi + 0x5Cu;  // 000271C7 lea ecx, [esi+0x5C]
    CallAt(c, 0x0011D5D0, 0x000271CF);  // 000271CA call 0x0011D5D0
    Push(c, 0x0u);  // 000271CF push 0x00
    c.ecx = c.esi + 0x60u;  // 000271D1 lea ecx, [esi+0x60]
    CallAt(c, 0x0011D5D0, 0x000271D9);  // 000271D4 call 0x0011D5D0
    Push(c, 0x0u);  // 000271D9 push 0x00
    c.ecx = c.esi + 0x64u;  // 000271DB lea ecx, [esi+0x64]
    CallAt(c, 0x0011D5D0, 0x000271E3);  // 000271DE call 0x0011D5D0
    Push(c, 0x0u);  // 000271E3 push 0x00
    c.ecx = c.esi + 0x68u;  // 000271E5 lea ecx, [esi+0x68]
    CallAt(c, 0x0011D5D0, 0x000271ED);  // 000271E8 call 0x0011D5D0
    Push(c, 0x0u);  // 000271ED push 0x00
    c.ecx = c.esi + 0x6Cu;  // 000271EF lea ecx, [esi+0x6C]
    CallAt(c, 0x0011D5D0, 0x000271F7);  // 000271F2 call 0x0011D5D0
    Push(c, 0x0u);  // 000271F7 push 0x00
    c.ecx = c.esi + 0x70u;  // 000271F9 lea ecx, [esi+0x70]
    CallAt(c, 0x0011D5D0, 0x00027201);  // 000271FC call 0x0011D5D0
    Push(c, 0x0u);  // 00027201 push 0x00
    c.ecx = c.esi + 0x74u;  // 00027203 lea ecx, [esi+0x74]
    CallAt(c, 0x0011D5D0, 0x0002720B);  // 00027206 call 0x0011D5D0
    Push(c, 0x0u);  // 0002720B push 0x00
    c.ecx = c.esi + 0x78u;  // 0002720D lea ecx, [esi+0x78]
    CallAt(c, 0x0011D5D0, 0x00027215);  // 00027210 call 0x0011D5D0
    Push(c, 0x0u);  // 00027215 push 0x00
    c.ecx = c.esi + 0x7Cu;  // 00027217 lea ecx, [esi+0x7C]
    CallAt(c, 0x0011D5D0, 0x0002721F);  // 0002721A call 0x0011D5D0
    Push(c, 0x0u);  // 0002721F push 0x00
    c.ecx = c.esi + 0x80u;  // 00027221 lea ecx, [esi+0x80]
    CallAt(c, 0x0011D5D0, 0x0002722C);  // 00027227 call 0x0011D5D0
    Push(c, 0x0u);  // 0002722C push 0x00
    c.ecx = c.esi + 0x84u;  // 0002722E lea ecx, [esi+0x84]
    CallAt(c, 0x0011D5D0, 0x00027239);  // 00027234 call 0x0011D5D0
    Push(c, 0x0u);  // 00027239 push 0x00
    c.ecx = c.esi + 0x88u;  // 0002723B lea ecx, [esi+0x88]
    CallAt(c, 0x0011D5D0, 0x00027246);  // 00027241 call 0x0011D5D0
    Push(c, 0x0u);  // 00027246 push 0x00
    c.ecx = c.esi + 0x8Cu;  // 00027248 lea ecx, [esi+0x8C]
    CallAt(c, 0x0011D5D0, 0x00027253);  // 0002724E call 0x0011D5D0
    Push(c, 0x0u);  // 00027253 push 0x00
    c.ecx = c.esi + 0x90u;  // 00027255 lea ecx, [esi+0x90]
    CallAt(c, 0x0011D5D0, 0x00027260);  // 0002725B call 0x0011D5D0
    Push(c, 0x0u);  // 00027260 push 0x00
    c.ecx = c.esi + 0x94u;  // 00027262 lea ecx, [esi+0x94]
    CallAt(c, 0x0011D5D0, 0x0002726D);  // 00027268 call 0x0011D5D0
    Push(c, 0x0u);  // 0002726D push 0x00
    c.ecx = c.esi + 0x98u;  // 0002726F lea ecx, [esi+0x98]
    CallAt(c, 0x0011D5D0, 0x0002727A);  // 00027275 call 0x0011D5D0
    Push(c, 0x0u);  // 0002727A push 0x00
    c.ecx = c.esi + 0x9Cu;  // 0002727C lea ecx, [esi+0x9C]
    CallAt(c, 0x0011D5D0, 0x00027287);  // 00027282 call 0x0011D5D0
    Push(c, 0x0u);  // 00027287 push 0x00
    c.ecx = c.esi + 0xA0u;  // 00027289 lea ecx, [esi+0xA0]
    CallAt(c, 0x0011D5D0, 0x00027294);  // 0002728F call 0x0011D5D0
    Push(c, 0x0u);  // 00027294 push 0x00
    c.ecx = c.esi + 0xA4u;  // 00027296 lea ecx, [esi+0xA4]
    CallAt(c, 0x0011D5D0, 0x000272A1);  // 0002729C call 0x0011D5D0
    Push(c, 0x0u);  // 000272A1 push 0x00
    c.ecx = c.esi + 0xA8u;  // 000272A3 lea ecx, [esi+0xA8]
    CallAt(c, 0x0011D5D0, 0x000272AE);  // 000272A9 call 0x0011D5D0
    Push(c, 0x0u);  // 000272AE push 0x00
    c.ecx = c.esi + 0xACu;  // 000272B0 lea ecx, [esi+0xAC]
    CallAt(c, 0x0011D5D0, 0x000272BB);  // 000272B6 call 0x0011D5D0
    Push(c, 0x0u);  // 000272BB push 0x00
    c.ecx = c.esi + 0xB0u;  // 000272BD lea ecx, [esi+0xB0]
    CallAt(c, 0x0011D5D0, 0x000272C8);  // 000272C3 call 0x0011D5D0
    Push(c, 0x0u);  // 000272C8 push 0x00
    c.ecx = c.esi + 0xB4u;  // 000272CA lea ecx, [esi+0xB4]
    CallAt(c, 0x0011D5D0, 0x000272D5);  // 000272D0 call 0x0011D5D0
    Push(c, 0x0u);  // 000272D5 push 0x00
    c.ecx = c.esi + 0xB8u;  // 000272D7 lea ecx, [esi+0xB8]
    CallAt(c, 0x0011D5D0, 0x000272E2);  // 000272DD call 0x0011D5D0
    Push(c, 0x0u);  // 000272E2 push 0x00
    c.ecx = c.esi + 0xBCu;  // 000272E4 lea ecx, [esi+0xBC]
    CallAt(c, 0x0011D5D0, 0x000272EF);  // 000272EA call 0x0011D5D0
    Push(c, 0x0u);  // 000272EF push 0x00
    c.ecx = c.esi + 0xC0u;  // 000272F1 lea ecx, [esi+0xC0]
    CallAt(c, 0x0011D5D0, 0x000272FC);  // 000272F7 call 0x0011D5D0
    Push(c, 0x0u);  // 000272FC push 0x00
    c.ecx = c.esi + 0xC4u;  // 000272FE lea ecx, [esi+0xC4]
    CallAt(c, 0x0011D5D0, 0x00027309);  // 00027304 call 0x0011D5D0
    Push(c, 0x0u);  // 00027309 push 0x00
    c.ecx = c.esi + 0xC8u;  // 0002730B lea ecx, [esi+0xC8]
    CallAt(c, 0x0011D5D0, 0x00027316);  // 00027311 call 0x0011D5D0
    Push(c, 0x0u);  // 00027316 push 0x00
    c.ecx = c.esi + 0xCCu;  // 00027318 lea ecx, [esi+0xCC]
    CallAt(c, 0x0011D5D0, 0x00027323);  // 0002731E call 0x0011D5D0
    Push(c, 0x0u);  // 00027323 push 0x00
    c.ecx = c.esi + 0xD0u;  // 00027325 lea ecx, [esi+0xD0]
    CallAt(c, 0x0011D5D0, 0x00027330);  // 0002732B call 0x0011D5D0
    Push(c, 0x0u);  // 00027330 push 0x00
    c.ecx = c.esi + 0xD4u;  // 00027332 lea ecx, [esi+0xD4]
    CallAt(c, 0x0011D5D0, 0x0002733D);  // 00027338 call 0x0011D5D0
    Push(c, 0x0u);  // 0002733D push 0x00
    c.ecx = c.esi + 0xD8u;  // 0002733F lea ecx, [esi+0xD8]
    CallAt(c, 0x0011D5D0, 0x0002734A);  // 00027345 call 0x0011D5D0
    Push(c, 0x0u);  // 0002734A push 0x00
    c.ecx = c.esi + 0xDCu;  // 0002734C lea ecx, [esi+0xDC]
    CallAt(c, 0x0011D5D0, 0x00027357);  // 00027352 call 0x0011D5D0
    Push(c, 0x0u);  // 00027357 push 0x00
    c.ecx = c.esi + 0xE0u;  // 00027359 lea ecx, [esi+0xE0]
    CallAt(c, 0x0011D5D0, 0x00027364);  // 0002735F call 0x0011D5D0
    Push(c, 0x0u);  // 00027364 push 0x00
    c.ecx = c.esi + 0xE4u;  // 00027366 lea ecx, [esi+0xE4]
    CallAt(c, 0x0011D5D0, 0x00027371);  // 0002736C call 0x0011D5D0
    Push(c, 0x0u);  // 00027371 push 0x00
    c.ecx = c.esi + 0xE8u;  // 00027373 lea ecx, [esi+0xE8]
    CallAt(c, 0x0011D5D0, 0x0002737E);  // 00027379 call 0x0011D5D0
    Push(c, 0x0u);  // 0002737E push 0x00
    c.ecx = c.esi + 0xECu;  // 00027380 lea ecx, [esi+0xEC]
    CallAt(c, 0x0011D5D0, 0x0002738B);  // 00027386 call 0x0011D5D0
    Push(c, 0x0u);  // 0002738B push 0x00
    c.ecx = c.esi + 0xF0u;  // 0002738D lea ecx, [esi+0xF0]
    CallAt(c, 0x0011D5D0, 0x00027398);  // 00027393 call 0x0011D5D0
    Push(c, 0x0u);  // 00027398 push 0x00
    c.ecx = c.esi + 0xF4u;  // 0002739A lea ecx, [esi+0xF4]
    CallAt(c, 0x0011D5D0, 0x000273A5);  // 000273A0 call 0x0011D5D0
    Push(c, 0x0u);  // 000273A5 push 0x00
    c.ecx = c.esi + 0xF8u;  // 000273A7 lea ecx, [esi+0xF8]
    CallAt(c, 0x0011D5D0, 0x000273B2);  // 000273AD call 0x0011D5D0
    Push(c, 0x0u);  // 000273B2 push 0x00
    c.ecx = c.esi + 0xFCu;  // 000273B4 lea ecx, [esi+0xFC]
    CallAt(c, 0x0011D5D0, 0x000273BF);  // 000273BA call 0x0011D5D0
    Push(c, 0x0u);  // 000273BF push 0x00
    c.ecx = c.esi + 0x100u;  // 000273C1 lea ecx, [esi+0x100]
    CallAt(c, 0x0011D5D0, 0x000273CC);  // 000273C7 call 0x0011D5D0
    Push(c, 0x0u);  // 000273CC push 0x00
    c.ecx = c.esi + 0x104u;  // 000273CE lea ecx, [esi+0x104]
    CallAt(c, 0x0011D5D0, 0x000273D9);  // 000273D4 call 0x0011D5D0
    Push(c, 0x0u);  // 000273D9 push 0x00
    c.ecx = c.esi + 0x108u;  // 000273DB lea ecx, [esi+0x108]
    CallAt(c, 0x0011D5D0, 0x000273E6);  // 000273E1 call 0x0011D5D0
    Push(c, 0x0u);  // 000273E6 push 0x00
    c.ecx = c.esi + 0x10Cu;  // 000273E8 lea ecx, [esi+0x10C]
    CallAt(c, 0x0011D5D0, 0x000273F3);  // 000273EE call 0x0011D5D0
    Push(c, 0x0u);  // 000273F3 push 0x00
    c.ecx = c.esi + 0x110u;  // 000273F5 lea ecx, [esi+0x110]
    CallAt(c, 0x0011D5D0, 0x00027400);  // 000273FB call 0x0011D5D0
    Push(c, 0x0u);  // 00027400 push 0x00
    c.ecx = c.esi + 0x114u;  // 00027402 lea ecx, [esi+0x114]
    CallAt(c, 0x0011D5D0, 0x0002740D);  // 00027408 call 0x0011D5D0
    Push(c, 0x0u);  // 0002740D push 0x00
    c.ecx = c.esi + 0x118u;  // 0002740F lea ecx, [esi+0x118]
    CallAt(c, 0x0011D5D0, 0x0002741A);  // 00027415 call 0x0011D5D0
    Push(c, 0x0u);  // 0002741A push 0x00
    c.ecx = c.esi + 0x11Cu;  // 0002741C lea ecx, [esi+0x11C]
    CallAt(c, 0x0011D5D0, 0x00027427);  // 00027422 call 0x0011D5D0
    Push(c, 0x0u);  // 00027427 push 0x00
    c.ecx = c.esi + 0x120u;  // 00027429 lea ecx, [esi+0x120]
    CallAt(c, 0x0011D5D0, 0x00027434);  // 0002742F call 0x0011D5D0
    Push(c, 0x0u);  // 00027434 push 0x00
    c.ecx = c.esi + 0x124u;  // 00027436 lea ecx, [esi+0x124]
    CallAt(c, 0x0011D5D0, 0x00027441);  // 0002743C call 0x0011D5D0
    Push(c, 0x0u);  // 00027441 push 0x00
    c.ecx = c.esi + 0x128u;  // 00027443 lea ecx, [esi+0x128]
    CallAt(c, 0x0011D5D0, 0x0002744E);  // 00027449 call 0x0011D5D0
    Push(c, 0x0u);  // 0002744E push 0x00
    c.ecx = c.esi + 0x12Cu;  // 00027450 lea ecx, [esi+0x12C]
    CallAt(c, 0x0011D5D0, 0x0002745B);  // 00027456 call 0x0011D5D0
    Push(c, 0x0u);  // 0002745B push 0x00
    c.ecx = c.esi + 0x130u;  // 0002745D lea ecx, [esi+0x130]
    CallAt(c, 0x0011D5D0, 0x00027468);  // 00027463 call 0x0011D5D0
    Push(c, 0x0u);  // 00027468 push 0x00
    c.ecx = c.esi + 0x134u;  // 0002746A lea ecx, [esi+0x134]
    CallAt(c, 0x0011D5D0, 0x00027475);  // 00027470 call 0x0011D5D0
    Push(c, 0x0u);  // 00027475 push 0x00
    c.ecx = c.esi + 0x138u;  // 00027477 lea ecx, [esi+0x138]
    CallAt(c, 0x0011D5D0, 0x00027482);  // 0002747D call 0x0011D5D0
    Push(c, 0x0u);  // 00027482 push 0x00
    c.ecx = c.esi + 0x13Cu;  // 00027484 lea ecx, [esi+0x13C]
    CallAt(c, 0x0011D5D0, 0x0002748F);  // 0002748A call 0x0011D5D0
    Push(c, 0x0u);  // 0002748F push 0x00
    c.ecx = c.esi + 0x140u;  // 00027491 lea ecx, [esi+0x140]
    CallAt(c, 0x0011D5D0, 0x0002749C);  // 00027497 call 0x0011D5D0
    Push(c, 0x0u);  // 0002749C push 0x00
    c.ecx = c.esi + 0x144u;  // 0002749E lea ecx, [esi+0x144]
    CallAt(c, 0x0011D5D0, 0x000274A9);  // 000274A4 call 0x0011D5D0
    Push(c, 0x0u);  // 000274A9 push 0x00
    c.ecx = c.esi + 0x148u;  // 000274AB lea ecx, [esi+0x148]
    CallAt(c, 0x0011D5D0, 0x000274B6);  // 000274B1 call 0x0011D5D0
    Push(c, 0x0u);  // 000274B6 push 0x00
    c.ecx = c.esi + 0x14Cu;  // 000274B8 lea ecx, [esi+0x14C]
    CallAt(c, 0x0011D5D0, 0x000274C3);  // 000274BE call 0x0011D5D0
    Push(c, 0x0u);  // 000274C3 push 0x00
    c.ecx = c.esi + 0x150u;  // 000274C5 lea ecx, [esi+0x150]
    CallAt(c, 0x0011D5D0, 0x000274D0);  // 000274CB call 0x0011D5D0
    Push(c, 0x0u);  // 000274D0 push 0x00
    c.ecx = c.esi + 0x154u;  // 000274D2 lea ecx, [esi+0x154]
    CallAt(c, 0x0011D5D0, 0x000274DD);  // 000274D8 call 0x0011D5D0
    Push(c, 0x0u);  // 000274DD push 0x00
    c.ecx = c.esi + 0x158u;  // 000274DF lea ecx, [esi+0x158]
    CallAt(c, 0x0011D5D0, 0x000274EA);  // 000274E5 call 0x0011D5D0
    Push(c, 0x0u);  // 000274EA push 0x00
    c.ecx = c.esi + 0x15Cu;  // 000274EC lea ecx, [esi+0x15C]
    CallAt(c, 0x0011D5D0, 0x000274F7);  // 000274F2 call 0x0011D5D0
    Push(c, 0x0u);  // 000274F7 push 0x00
    c.ecx = c.esi + 0x160u;  // 000274F9 lea ecx, [esi+0x160]
    CallAt(c, 0x0011D5D0, 0x00027504);  // 000274FF call 0x0011D5D0
    Push(c, 0x0u);  // 00027504 push 0x00
    c.ecx = c.esi + 0x164u;  // 00027506 lea ecx, [esi+0x164]
    CallAt(c, 0x0011D5D0, 0x00027511);  // 0002750C call 0x0011D5D0
    Push(c, 0x0u);  // 00027511 push 0x00
    c.ecx = c.esi + 0x168u;  // 00027513 lea ecx, [esi+0x168]
    CallAt(c, 0x0011D5D0, 0x0002751E);  // 00027519 call 0x0011D5D0
    Push(c, 0x0u);  // 0002751E push 0x00
    c.ecx = c.esi + 0x16Cu;  // 00027520 lea ecx, [esi+0x16C]
    CallAt(c, 0x0011D5D0, 0x0002752B);  // 00027526 call 0x0011D5D0
    Push(c, 0x0u);  // 0002752B push 0x00
    c.ecx = c.esi + 0x170u;  // 0002752D lea ecx, [esi+0x170]
    CallAt(c, 0x0011D5D0, 0x00027538);  // 00027533 call 0x0011D5D0
    Push(c, 0x0u);  // 00027538 push 0x00
    c.ecx = c.esi + 0x174u;  // 0002753A lea ecx, [esi+0x174]
    CallAt(c, 0x0011D5D0, 0x00027545);  // 00027540 call 0x0011D5D0
    Push(c, 0x0u);  // 00027545 push 0x00
    c.ecx = c.esi + 0x178u;  // 00027547 lea ecx, [esi+0x178]
    CallAt(c, 0x0011D5D0, 0x00027552);  // 0002754D call 0x0011D5D0
    Push(c, 0x0u);  // 00027552 push 0x00
    c.ecx = c.esi + 0x17Cu;  // 00027554 lea ecx, [esi+0x17C]
    CallAt(c, 0x0011D5D0, 0x0002755F);  // 0002755A call 0x0011D5D0
    Push(c, 0x0u);  // 0002755F push 0x00
    c.ecx = c.esi + 0x180u;  // 00027561 lea ecx, [esi+0x180]
    CallAt(c, 0x0011D5D0, 0x0002756C);  // 00027567 call 0x0011D5D0
    Push(c, 0x0u);  // 0002756C push 0x00
    c.ecx = c.esi + 0x184u;  // 0002756E lea ecx, [esi+0x184]
    CallAt(c, 0x0011D5D0, 0x00027579);  // 00027574 call 0x0011D5D0
    Push(c, 0x0u);  // 00027579 push 0x00
    c.ecx = c.esi + 0x188u;  // 0002757B lea ecx, [esi+0x188]
    CallAt(c, 0x0011D5D0, 0x00027586);  // 00027581 call 0x0011D5D0
    Push(c, 0x0u);  // 00027586 push 0x00
    c.ecx = c.esi + 0x18Cu;  // 00027588 lea ecx, [esi+0x18C]
    CallAt(c, 0x0011D5D0, 0x00027593);  // 0002758E call 0x0011D5D0
    Push(c, 0x0u);  // 00027593 push 0x00
    c.ecx = c.esi + 0x190u;  // 00027595 lea ecx, [esi+0x190]
    CallAt(c, 0x0011D5D0, 0x000275A0);  // 0002759B call 0x0011D5D0
    Push(c, 0x0u);  // 000275A0 push 0x00
    c.ecx = c.esi + 0x194u;  // 000275A2 lea ecx, [esi+0x194]
    CallAt(c, 0x0011D5D0, 0x000275AD);  // 000275A8 call 0x0011D5D0
    Push(c, 0x0u);  // 000275AD push 0x00
    c.ecx = c.esi + 0x198u;  // 000275AF lea ecx, [esi+0x198]
    CallAt(c, 0x0011D5D0, 0x000275BA);  // 000275B5 call 0x0011D5D0
    Push(c, 0x0u);  // 000275BA push 0x00
    c.ecx = c.esi + 0x19Cu;  // 000275BC lea ecx, [esi+0x19C]
    CallAt(c, 0x0011D5D0, 0x000275C7);  // 000275C2 call 0x0011D5D0
    Push(c, 0x0u);  // 000275C7 push 0x00
    c.ecx = c.esi + 0x1A0u;  // 000275C9 lea ecx, [esi+0x1A0]
    CallAt(c, 0x0011D5D0, 0x000275D4);  // 000275CF call 0x0011D5D0
    Push(c, 0x0u);  // 000275D4 push 0x00
    c.ecx = c.esi + 0x1A4u;  // 000275D6 lea ecx, [esi+0x1A4]
    CallAt(c, 0x0011D5D0, 0x000275E1);  // 000275DC call 0x0011D5D0
    Push(c, 0x0u);  // 000275E1 push 0x00
    c.ecx = c.esi + 0x1A8u;  // 000275E3 lea ecx, [esi+0x1A8]
    CallAt(c, 0x0011D5D0, 0x000275EE);  // 000275E9 call 0x0011D5D0
    Push(c, 0x0u);  // 000275EE push 0x00
    c.ecx = c.esi + 0x1ACu;  // 000275F0 lea ecx, [esi+0x1AC]
    CallAt(c, 0x0011D5D0, 0x000275FB);  // 000275F6 call 0x0011D5D0
    Push(c, 0x0u);  // 000275FB push 0x00
    c.ecx = c.esi + 0x1B0u;  // 000275FD lea ecx, [esi+0x1B0]
    CallAt(c, 0x0011D5D0, 0x00027608);  // 00027603 call 0x0011D5D0
    Push(c, 0x0u);  // 00027608 push 0x00
    c.ecx = c.esi + 0x1B4u;  // 0002760A lea ecx, [esi+0x1B4]
    CallAt(c, 0x0011D5D0, 0x00027615);  // 00027610 call 0x0011D5D0
    Push(c, 0x0u);  // 00027615 push 0x00
    c.ecx = c.esi + 0x1B8u;  // 00027617 lea ecx, [esi+0x1B8]
    CallAt(c, 0x0011D5D0, 0x00027622);  // 0002761D call 0x0011D5D0
    Push(c, 0x0u);  // 00027622 push 0x00
    c.ecx = c.esi + 0x1BCu;  // 00027624 lea ecx, [esi+0x1BC]
    CallAt(c, 0x0011D5D0, 0x0002762F);  // 0002762A call 0x0011D5D0
    Push(c, 0x0u);  // 0002762F push 0x00
    c.ecx = c.esi + 0x1C0u;  // 00027631 lea ecx, [esi+0x1C0]
    CallAt(c, 0x0011D5D0, 0x0002763C);  // 00027637 call 0x0011D5D0
    Push(c, 0x0u);  // 0002763C push 0x00
    c.ecx = c.esi + 0x1C4u;  // 0002763E lea ecx, [esi+0x1C4]
    CallAt(c, 0x0011D5D0, 0x00027649);  // 00027644 call 0x0011D5D0
    Push(c, 0x0u);  // 00027649 push 0x00
    c.ecx = c.esi + 0x1C8u;  // 0002764B lea ecx, [esi+0x1C8]
    CallAt(c, 0x0011D5D0, 0x00027656);  // 00027651 call 0x0011D5D0
    Push(c, 0x0u);  // 00027656 push 0x00
    c.ecx = c.esi + 0x1CCu;  // 00027658 lea ecx, [esi+0x1CC]
    CallAt(c, 0x0011D5D0, 0x00027663);  // 0002765E call 0x0011D5D0
    Push(c, 0x0u);  // 00027663 push 0x00
    c.ecx = c.esi + 0x1D0u;  // 00027665 lea ecx, [esi+0x1D0]
    CallAt(c, 0x0011D5D0, 0x00027670);  // 0002766B call 0x0011D5D0
    Push(c, 0x0u);  // 00027670 push 0x00
    c.ecx = c.esi + 0x1D4u;  // 00027672 lea ecx, [esi+0x1D4]
    CallAt(c, 0x0011D5D0, 0x0002767D);  // 00027678 call 0x0011D5D0
    Push(c, 0x0u);  // 0002767D push 0x00
    c.ecx = c.esi + 0x1D8u;  // 0002767F lea ecx, [esi+0x1D8]
    CallAt(c, 0x0011D5D0, 0x0002768A);  // 00027685 call 0x0011D5D0
    Push(c, 0x0u);  // 0002768A push 0x00
    c.ecx = c.esi + 0x1DCu;  // 0002768C lea ecx, [esi+0x1DC]
    CallAt(c, 0x0011D5D0, 0x00027697);  // 00027692 call 0x0011D5D0
    Push(c, 0x0u);  // 00027697 push 0x00
    c.ecx = c.esi + 0x1E0u;  // 00027699 lea ecx, [esi+0x1E0]
    CallAt(c, 0x0011D5D0, 0x000276A4);  // 0002769F call 0x0011D5D0
    Push(c, 0x0u);  // 000276A4 push 0x00
    c.ecx = c.esi + 0x1E4u;  // 000276A6 lea ecx, [esi+0x1E4]
    CallAt(c, 0x0011D5D0, 0x000276B1);  // 000276AC call 0x0011D5D0
    Push(c, 0x0u);  // 000276B1 push 0x00
    c.ecx = c.esi + 0x1E8u;  // 000276B3 lea ecx, [esi+0x1E8]
    CallAt(c, 0x0011D5D0, 0x000276BE);  // 000276B9 call 0x0011D5D0
    Push(c, 0x0u);  // 000276BE push 0x00
    c.ecx = c.esi + 0x1ECu;  // 000276C0 lea ecx, [esi+0x1EC]
    CallAt(c, 0x0011D5D0, 0x000276CB);  // 000276C6 call 0x0011D5D0
    Push(c, 0x0u);  // 000276CB push 0x00
    c.ecx = c.esi + 0x1F0u;  // 000276CD lea ecx, [esi+0x1F0]
    CallAt(c, 0x0011D5D0, 0x000276D8);  // 000276D3 call 0x0011D5D0
    Push(c, 0x0u);  // 000276D8 push 0x00
    c.ecx = c.esi + 0x1F4u;  // 000276DA lea ecx, [esi+0x1F4]
    CallAt(c, 0x0011D5D0, 0x000276E5);  // 000276E0 call 0x0011D5D0
    Push(c, 0x0u);  // 000276E5 push 0x00
    c.ecx = c.esi + 0x1F8u;  // 000276E7 lea ecx, [esi+0x1F8]
    CallAt(c, 0x0011D5D0, 0x000276F2);  // 000276ED call 0x0011D5D0
    Push(c, 0x0u);  // 000276F2 push 0x00
    c.ecx = c.esi + 0x1FCu;  // 000276F4 lea ecx, [esi+0x1FC]
    CallAt(c, 0x0011D5D0, 0x000276FF);  // 000276FA call 0x0011D5D0
    Push(c, 0x0u);  // 000276FF push 0x00
    c.ecx = c.esi + 0x200u;  // 00027701 lea ecx, [esi+0x200]
    CallAt(c, 0x0011D5D0, 0x0002770C);  // 00027707 call 0x0011D5D0
    Push(c, 0x0u);  // 0002770C push 0x00
    c.ecx = c.esi + 0x204u;  // 0002770E lea ecx, [esi+0x204]
    CallAt(c, 0x0011D5D0, 0x00027719);  // 00027714 call 0x0011D5D0
    Push(c, 0x0u);  // 00027719 push 0x00
    c.ecx = c.esi + 0x208u;  // 0002771B lea ecx, [esi+0x208]
    CallAt(c, 0x0011D5D0, 0x00027726);  // 00027721 call 0x0011D5D0
    Push(c, 0x0u);  // 00027726 push 0x00
    c.ecx = c.esi + 0x20Cu;  // 00027728 lea ecx, [esi+0x20C]
    CallAt(c, 0x0011D5D0, 0x00027733);  // 0002772E call 0x0011D5D0
    Push(c, 0x0u);  // 00027733 push 0x00
    c.ecx = c.esi + 0x210u;  // 00027735 lea ecx, [esi+0x210]
    CallAt(c, 0x0011D5D0, 0x00027740);  // 0002773B call 0x0011D5D0
    Push(c, 0x0u);  // 00027740 push 0x00
    c.ecx = c.esi + 0x214u;  // 00027742 lea ecx, [esi+0x214]
    CallAt(c, 0x0011D5D0, 0x0002774D);  // 00027748 call 0x0011D5D0
    Push(c, 0x0u);  // 0002774D push 0x00
    c.ecx = c.esi + 0x218u;  // 0002774F lea ecx, [esi+0x218]
    CallAt(c, 0x0011D5D0, 0x0002775A);  // 00027755 call 0x0011D5D0
    Push(c, 0x0u);  // 0002775A push 0x00
    c.ecx = c.esi + 0x21Cu;  // 0002775C lea ecx, [esi+0x21C]
    CallAt(c, 0x0011D5D0, 0x00027767);  // 00027762 call 0x0011D5D0
    c.eax = c.esi;  // 00027767 mov eax, esi
    return Ret(c);  // 00027769 ret
}

// ScrClass_0080873c_Dtor (0011C1D0): (ecx the object) a script class' destructor: its script strings, arrays and hash maps freed in the reverse order, then its base's (ScrSystemBase_Dtor)
void ScrClass_0080873c_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0011C1D0 push 0xFFFFFFFF
    Push(c, 0x34E8F6u);  // 0011C1D2 push 0x34E8F6
    c.eax = R32(c.fs_base);  // 0011C1D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011C1DD push eax
    W32(c.fs_base, c.esp);  // 0011C1DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0011C1E5 push ecx
    Push(c, c.esi);  // 0011C1E6 push esi
    c.esi = c.ecx;  // 0011C1E7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0011C1E9 mov [esp+0x04], esi
    W32(c.esi, 0x80873Cu);  // 0011C1ED mov dword ptr [esi], 0x80873C
    c.eax = R32(c.esi + 0xDE8u);  // 0011C1F3 mov eax, [esi+0xDE8]
    ua = c.eax;
    W32(c.esp + 0x10u, 0x41u);  // 0011C1FB mov dword ptr [esp+0x10], 0x41
    if (ua != 0) {  // 0011C203 jz 0x0011C20E
        Push(c, c.eax);  // 0011C205 push eax
        CallAt(c, 0x002F5E10, 0x0011C20B);  // 0011C206 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C20B add esp, 0x04
    }
    c.eax = R32(c.esi + 0xDD8u);  // 0011C20E mov eax, [esi+0xDD8]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x40u));  // 0011C216 mov byte ptr [esp+0x10], 0x40
    if (ua != 0) {  // 0011C21B jz 0x0011C226
        Push(c, c.eax);  // 0011C21D push eax
        CallAt(c, 0x002F5E10, 0x0011C223);  // 0011C21E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C223 add esp, 0x04
    }
    c.eax = R32(c.esi + 0xDC8u);  // 0011C226 mov eax, [esi+0xDC8]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x3Fu));  // 0011C22E mov byte ptr [esp+0x10], 0x3F
    if (ua != 0) {  // 0011C233 jz 0x0011C23E
        Push(c, c.eax);  // 0011C235 push eax
        CallAt(c, 0x002F5E10, 0x0011C23B);  // 0011C236 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C23B add esp, 0x04
    }
    c.eax = R32(c.esi + 0xDB4u);  // 0011C23E mov eax, [esi+0xDB4]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x3Eu));  // 0011C246 mov byte ptr [esp+0x10], 0x3E
    if (ua != 0) {  // 0011C24B jz 0x0011C256
        Push(c, c.eax);  // 0011C24D push eax
        CallAt(c, 0x002F5E10, 0x0011C253);  // 0011C24E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C253 add esp, 0x04
    }
    Push(c, c.ebx);  // 0011C256 push ebx
    Push(c, c.edi);  // 0011C257 push edi
    c.edi = R32(c.esi + 0xDA4u);  // 0011C258 mov edi, [esi+0xDA4]
    ua = c.edi;
    W8(c.esp + 0x18u, uint8_t(0x3Du));  // 0011C260 mov byte ptr [esp+0x18], 0x3D
    if (ua == 0) goto loc_0011C291;  // 0011C265 jz 0x0011C291
    c.eax = R32(c.esi + 0xDACu);  // 0011C267 mov eax, [esi+0xDAC]
    c.ebx = c.edi + c.eax * 4;  // 0011C26D lea ebx, [edi+eax*4]
    if (c.edi == c.ebx) goto loc_0011C282;  // 0011C272 jz 0x0011C282
loc_0011C274:
    c.ecx = c.edi;  // 0011C274 mov ecx, edi
    CallAt(c, 0x0011D640, 0x0011C27B);  // 0011C276 call 0x0011D640
    c.edi = c.edi + 0x4u;  // 0011C27B add edi, 0x04
    if (c.edi != c.ebx) goto loc_0011C274;  // 0011C280 jnz 0x0011C274
loc_0011C282:
    c.ecx = R32(c.esi + 0xDA4u);  // 0011C282 mov ecx, [esi+0xDA4]
    Push(c, c.ecx);  // 0011C288 push ecx
    CallAt(c, 0x002F5E10, 0x0011C28E);  // 0011C289 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0011C28E add esp, 0x04
loc_0011C291:
    c.eax = R32(c.esi + 0xD90u);  // 0011C291 mov eax, [esi+0xD90]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x3Cu));  // 0011C299 mov byte ptr [esp+0x18], 0x3C
    if (ua != 0) {  // 0011C29E jz 0x0011C2A9
        Push(c, c.eax);  // 0011C2A0 push eax
        CallAt(c, 0x002F5E10, 0x0011C2A6);  // 0011C2A1 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C2A6 add esp, 0x04
    }
    c.edi = R32(c.esi + 0xD84u);  // 0011C2A9 mov edi, [esi+0xD84]
    ua = c.edi;
    W8(c.esp + 0x18u, uint8_t(0x3Bu));  // 0011C2B1 mov byte ptr [esp+0x18], 0x3B
    if (ua == 0) goto loc_0011C2E2;  // 0011C2B6 jz 0x0011C2E2
    c.edx = R32(c.esi + 0xD8Cu);  // 0011C2B8 mov edx, [esi+0xD8C]
    c.ebx = c.edi + c.edx * 4;  // 0011C2BE lea ebx, [edi+edx*4]
    if (c.edi == c.ebx) goto loc_0011C2D3;  // 0011C2C3 jz 0x0011C2D3
loc_0011C2C5:
    c.ecx = c.edi;  // 0011C2C5 mov ecx, edi
    CallAt(c, 0x0011D640, 0x0011C2CC);  // 0011C2C7 call 0x0011D640
    c.edi = c.edi + 0x4u;  // 0011C2CC add edi, 0x04
    if (c.edi != c.ebx) goto loc_0011C2C5;  // 0011C2D1 jnz 0x0011C2C5
loc_0011C2D3:
    c.eax = R32(c.esi + 0xD84u);  // 0011C2D3 mov eax, [esi+0xD84]
    Push(c, c.eax);  // 0011C2D9 push eax
    CallAt(c, 0x002F5E10, 0x0011C2DF);  // 0011C2DA call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0011C2DF add esp, 0x04
loc_0011C2E2:
    c.ecx = c.esi + 0xD80u;  // 0011C2E2 lea ecx, [esi+0xD80]
    W8(c.esp + 0x18u, uint8_t(0x3Au));  // 0011C2E8 mov byte ptr [esp+0x18], 0x3A
    CallAt(c, 0x0011D640, 0x0011C2F2);  // 0011C2ED call 0x0011D640
    c.ecx = c.esi + 0xD54u;  // 0011C2F2 lea ecx, [esi+0xD54]
    W8(c.esp + 0x18u, uint8_t(0x39u));  // 0011C2F8 mov byte ptr [esp+0x18], 0x39
    CallAt(c, 0x005B5D00, 0x0011C302);  // 0011C2FD call 0x005B5D00
    c.eax = R32(c.esi + 0xD40u);  // 0011C302 mov eax, [esi+0xD40]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x38u));  // 0011C30A mov byte ptr [esp+0x18], 0x38
    if (ua != 0) {  // 0011C30F jz 0x0011C31A
        Push(c, c.eax);  // 0011C311 push eax
        CallAt(c, 0x002F5E10, 0x0011C317);  // 0011C312 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C317 add esp, 0x04
    }
    c.edi = R32(c.esi + 0xD28u);  // 0011C31A mov edi, [esi+0xD28]
    ua = c.edi;
    W8(c.esp + 0x18u, uint8_t(0x37u));  // 0011C322 mov byte ptr [esp+0x18], 0x37
    if (ua == 0) goto loc_0011C353;  // 0011C327 jz 0x0011C353
    c.ecx = R32(c.esi + 0xD30u);  // 0011C329 mov ecx, [esi+0xD30]
    c.ebx = c.edi + c.ecx * 4;  // 0011C32F lea ebx, [edi+ecx*4]
    if (c.edi == c.ebx) goto loc_0011C344;  // 0011C334 jz 0x0011C344
loc_0011C336:
    c.ecx = c.edi;  // 0011C336 mov ecx, edi
    CallAt(c, 0x0011D640, 0x0011C33D);  // 0011C338 call 0x0011D640
    c.edi = c.edi + 0x4u;  // 0011C33D add edi, 0x04
    if (c.edi != c.ebx) goto loc_0011C336;  // 0011C342 jnz 0x0011C336
loc_0011C344:
    c.edx = R32(c.esi + 0xD28u);  // 0011C344 mov edx, [esi+0xD28]
    Push(c, c.edx);  // 0011C34A push edx
    CallAt(c, 0x002F5E10, 0x0011C350);  // 0011C34B call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0011C350 add esp, 0x04
loc_0011C353:
    c.edi = R32(c.esi + 0xD0Cu);  // 0011C353 mov edi, [esi+0xD0C]
    ua = c.edi;
    W8(c.esp + 0x18u, uint8_t(0x36u));  // 0011C35B mov byte ptr [esp+0x18], 0x36
    if (ua == 0) goto loc_0011C38D;  // 0011C360 jz 0x0011C38D
    c.eax = R32(c.esi + 0xD14u);  // 0011C362 mov eax, [esi+0xD14]
    c.ebx = c.edi + c.eax * 4;  // 0011C368 lea ebx, [edi+eax*4]
    if (c.edi == c.ebx) goto loc_0011C37E;  // 0011C36D jz 0x0011C37E
loc_0011C370:
    c.ecx = c.edi;  // 0011C370 mov ecx, edi
    CallAt(c, 0x0011D640, 0x0011C377);  // 0011C372 call 0x0011D640
    c.edi = c.edi + 0x4u;  // 0011C377 add edi, 0x04
    if (c.edi != c.ebx) goto loc_0011C370;  // 0011C37C jnz 0x0011C370
loc_0011C37E:
    c.ecx = R32(c.esi + 0xD0Cu);  // 0011C37E mov ecx, [esi+0xD0C]
    Push(c, c.ecx);  // 0011C384 push ecx
    CallAt(c, 0x002F5E10, 0x0011C38A);  // 0011C385 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0011C38A add esp, 0x04
loc_0011C38D:
    c.ecx = c.esi + 0xD08u;  // 0011C38D lea ecx, [esi+0xD08]
    W8(c.esp + 0x18u, uint8_t(0x35u));  // 0011C393 mov byte ptr [esp+0x18], 0x35
    CallAt(c, 0x0011D640, 0x0011C39D);  // 0011C398 call 0x0011D640
    c.eax = R32(c.esi + 0xCFCu);  // 0011C39D mov eax, [esi+0xCFC]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x34u));  // 0011C3A5 mov byte ptr [esp+0x18], 0x34
    if (ua != 0) {  // 0011C3AA jz 0x0011C3B5
        Push(c, c.eax);  // 0011C3AC push eax
        CallAt(c, 0x002F5E10, 0x0011C3B2);  // 0011C3AD call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C3B2 add esp, 0x04
    }
    c.eax = R32(c.esi + 0xCECu);  // 0011C3B5 mov eax, [esi+0xCEC]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x33u));  // 0011C3BD mov byte ptr [esp+0x18], 0x33
    if (ua != 0) {  // 0011C3C2 jz 0x0011C3CD
        Push(c, c.eax);  // 0011C3C4 push eax
        CallAt(c, 0x002F5E10, 0x0011C3CA);  // 0011C3C5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C3CA add esp, 0x04
    }
    c.edi = R32(c.esi + 0xCDCu);  // 0011C3CD mov edi, [esi+0xCDC]
    ua = c.edi;
    W8(c.esp + 0x18u, uint8_t(0x32u));  // 0011C3D5 mov byte ptr [esp+0x18], 0x32
    if (ua == 0) goto loc_0011C40D;  // 0011C3DA jz 0x0011C40D
    c.edx = R32(c.esi + 0xCE4u);  // 0011C3DC mov edx, [esi+0xCE4]
    c.ebx = c.edi + c.edx * 4;  // 0011C3E2 lea ebx, [edi+edx*4]
    if (c.edi == c.ebx) goto loc_0011C3FE;  // 0011C3E7 jz 0x0011C3FE
    // 0011C3E9 lea esp, [esp] (filler)
loc_0011C3F0:
    c.ecx = c.edi;  // 0011C3F0 mov ecx, edi
    CallAt(c, 0x0011D640, 0x0011C3F7);  // 0011C3F2 call 0x0011D640
    c.edi = c.edi + 0x4u;  // 0011C3F7 add edi, 0x04
    if (c.edi != c.ebx) goto loc_0011C3F0;  // 0011C3FC jnz 0x0011C3F0
loc_0011C3FE:
    c.eax = R32(c.esi + 0xCDCu);  // 0011C3FE mov eax, [esi+0xCDC]
    Push(c, c.eax);  // 0011C404 push eax
    CallAt(c, 0x002F5E10, 0x0011C40A);  // 0011C405 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0011C40A add esp, 0x04
loc_0011C40D:
    c.ecx = c.esi + 0xCA4u;  // 0011C40D lea ecx, [esi+0xCA4]
    W8(c.esp + 0x18u, uint8_t(0x31u));  // 0011C413 mov byte ptr [esp+0x18], 0x31
    CallAt(c, 0x005B5D00, 0x0011C41D);  // 0011C418 call 0x005B5D00
    c.eax = R32(c.esi + 0xC94u);  // 0011C41D mov eax, [esi+0xC94]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x30u));  // 0011C425 mov byte ptr [esp+0x18], 0x30
    if (ua != 0) {  // 0011C42A jz 0x0011C435
        Push(c, c.eax);  // 0011C42C push eax
        CallAt(c, 0x002F5E10, 0x0011C432);  // 0011C42D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C432 add esp, 0x04
    }
    c.eax = R32(c.esi + 0xC84u);  // 0011C435 mov eax, [esi+0xC84]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x2Fu));  // 0011C43D mov byte ptr [esp+0x18], 0x2F
    if (ua != 0) {  // 0011C442 jz 0x0011C44D
        Push(c, c.eax);  // 0011C444 push eax
        CallAt(c, 0x002F5E10, 0x0011C44A);  // 0011C445 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C44A add esp, 0x04
    }
    c.eax = R32(c.esi + 0xC60u);  // 0011C44D mov eax, [esi+0xC60]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x2Eu));  // 0011C455 mov byte ptr [esp+0x18], 0x2E
    if (ua != 0) {  // 0011C45A jz 0x0011C465
        Push(c, c.eax);  // 0011C45C push eax
        CallAt(c, 0x002F5E10, 0x0011C462);  // 0011C45D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C462 add esp, 0x04
    }
    c.eax = R32(c.esi + 0xC44u);  // 0011C465 mov eax, [esi+0xC44]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x2Du));  // 0011C46D mov byte ptr [esp+0x18], 0x2D
    if (ua != 0) {  // 0011C472 jz 0x0011C47D
        Push(c, c.eax);  // 0011C474 push eax
        CallAt(c, 0x002F5E10, 0x0011C47A);  // 0011C475 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C47A add esp, 0x04
    }
    c.edi = R32(c.esi + 0xC34u);  // 0011C47D mov edi, [esi+0xC34]
    ua = c.edi;
    W8(c.esp + 0x18u, uint8_t(0x2Cu));  // 0011C485 mov byte ptr [esp+0x18], 0x2C
    if (ua == 0) goto loc_0011C4BD;  // 0011C48A jz 0x0011C4BD
    c.ecx = R32(c.esi + 0xC3Cu);  // 0011C48C mov ecx, [esi+0xC3C]
    c.ebx = c.edi + c.ecx * 4;  // 0011C492 lea ebx, [edi+ecx*4]
    if (c.edi == c.ebx) goto loc_0011C4AE;  // 0011C497 jz 0x0011C4AE
    // 0011C499 lea esp, [esp] (filler)
loc_0011C4A0:
    c.ecx = c.edi;  // 0011C4A0 mov ecx, edi
    CallAt(c, 0x0011D640, 0x0011C4A7);  // 0011C4A2 call 0x0011D640
    c.edi = c.edi + 0x4u;  // 0011C4A7 add edi, 0x04
    if (c.edi != c.ebx) goto loc_0011C4A0;  // 0011C4AC jnz 0x0011C4A0
loc_0011C4AE:
    c.edx = R32(c.esi + 0xC34u);  // 0011C4AE mov edx, [esi+0xC34]
    Push(c, c.edx);  // 0011C4B4 push edx
    CallAt(c, 0x002F5E10, 0x0011C4BA);  // 0011C4B5 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0011C4BA add esp, 0x04
loc_0011C4BD:
    c.edi = R32(c.esi + 0xC28u);  // 0011C4BD mov edi, [esi+0xC28]
    ua = c.edi;
    W8(c.esp + 0x18u, uint8_t(0x2Bu));  // 0011C4C5 mov byte ptr [esp+0x18], 0x2B
    if (ua == 0) goto loc_0011C4FD;  // 0011C4CA jz 0x0011C4FD
    c.eax = R32(c.esi + 0xC30u);  // 0011C4CC mov eax, [esi+0xC30]
    c.ebx = c.edi + c.eax * 4;  // 0011C4D2 lea ebx, [edi+eax*4]
    if (c.edi == c.ebx) goto loc_0011C4EE;  // 0011C4D7 jz 0x0011C4EE
    // 0011C4D9 lea esp, [esp] (filler)
loc_0011C4E0:
    c.ecx = c.edi;  // 0011C4E0 mov ecx, edi
    CallAt(c, 0x0011D640, 0x0011C4E7);  // 0011C4E2 call 0x0011D640
    c.edi = c.edi + 0x4u;  // 0011C4E7 add edi, 0x04
    if (c.edi != c.ebx) goto loc_0011C4E0;  // 0011C4EC jnz 0x0011C4E0
loc_0011C4EE:
    c.ecx = R32(c.esi + 0xC28u);  // 0011C4EE mov ecx, [esi+0xC28]
    Push(c, c.ecx);  // 0011C4F4 push ecx
    CallAt(c, 0x002F5E10, 0x0011C4FA);  // 0011C4F5 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0011C4FA add esp, 0x04
loc_0011C4FD:
    c.eax = R32(c.esi + 0xC0Cu);  // 0011C4FD mov eax, [esi+0xC0C]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x2Au));  // 0011C505 mov byte ptr [esp+0x18], 0x2A
    if (ua != 0) {  // 0011C50A jz 0x0011C515
        Push(c, c.eax);  // 0011C50C push eax
        CallAt(c, 0x002F5E10, 0x0011C512);  // 0011C50D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C512 add esp, 0x04
    }
    c.ecx = c.esi + 0xBE0u;  // 0011C515 lea ecx, [esi+0xBE0]
    W8(c.esp + 0x18u, uint8_t(0x29u));  // 0011C51B mov byte ptr [esp+0x18], 0x29
    CallAt(c, 0x005B5D00, 0x0011C525);  // 0011C520 call 0x005B5D00
    c.eax = R32(c.esi + 0xBCCu);  // 0011C525 mov eax, [esi+0xBCC]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x28u));  // 0011C52D mov byte ptr [esp+0x18], 0x28
    if (ua != 0) {  // 0011C532 jz 0x0011C53D
        Push(c, c.eax);  // 0011C534 push eax
        CallAt(c, 0x002F5E10, 0x0011C53A);  // 0011C535 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C53A add esp, 0x04
    }
    c.eax = R32(c.esi + 0xBC0u);  // 0011C53D mov eax, [esi+0xBC0]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x27u));  // 0011C545 mov byte ptr [esp+0x18], 0x27
    if (ua != 0) {  // 0011C54A jz 0x0011C555
        Push(c, c.eax);  // 0011C54C push eax
        CallAt(c, 0x002F5E10, 0x0011C552);  // 0011C54D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C552 add esp, 0x04
    }
    c.edi = R32(c.esi + 0xB94u);  // 0011C555 mov edi, [esi+0xB94]
    ua = c.edi;
    W8(c.esp + 0x18u, uint8_t(0x26u));  // 0011C55D mov byte ptr [esp+0x18], 0x26
    if (ua == 0) goto loc_0011C58E;  // 0011C562 jz 0x0011C58E
    c.edx = R32(c.esi + 0xB9Cu);  // 0011C564 mov edx, [esi+0xB9C]
    c.ebx = c.edi + c.edx * 4;  // 0011C56A lea ebx, [edi+edx*4]
    if (c.edi == c.ebx) goto loc_0011C57F;  // 0011C56F jz 0x0011C57F
loc_0011C571:
    c.ecx = c.edi;  // 0011C571 mov ecx, edi
    CallAt(c, 0x0011D640, 0x0011C578);  // 0011C573 call 0x0011D640
    c.edi = c.edi + 0x4u;  // 0011C578 add edi, 0x04
    if (c.edi != c.ebx) goto loc_0011C571;  // 0011C57D jnz 0x0011C571
loc_0011C57F:
    c.eax = R32(c.esi + 0xB94u);  // 0011C57F mov eax, [esi+0xB94]
    Push(c, c.eax);  // 0011C585 push eax
    CallAt(c, 0x002F5E10, 0x0011C58B);  // 0011C586 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0011C58B add esp, 0x04
loc_0011C58E:
    c.edi = R32(c.esi + 0xB74u);  // 0011C58E mov edi, [esi+0xB74]
    ua = c.edi;
    W8(c.esp + 0x18u, uint8_t(0x25u));  // 0011C596 mov byte ptr [esp+0x18], 0x25
    if (ua == 0) goto loc_0011C5CD;  // 0011C59B jz 0x0011C5CD
    c.ecx = R32(c.esi + 0xB7Cu);  // 0011C59D mov ecx, [esi+0xB7C]
    c.ebx = c.edi + c.ecx * 4;  // 0011C5A3 lea ebx, [edi+ecx*4]
    if (c.edi == c.ebx) goto loc_0011C5BE;  // 0011C5A8 jz 0x0011C5BE
    // 0011C5AA lea ebx, [ebx] (filler)
loc_0011C5B0:
    c.ecx = c.edi;  // 0011C5B0 mov ecx, edi
    CallAt(c, 0x0011D640, 0x0011C5B7);  // 0011C5B2 call 0x0011D640
    c.edi = c.edi + 0x4u;  // 0011C5B7 add edi, 0x04
    if (c.edi != c.ebx) goto loc_0011C5B0;  // 0011C5BC jnz 0x0011C5B0
loc_0011C5BE:
    c.edx = R32(c.esi + 0xB74u);  // 0011C5BE mov edx, [esi+0xB74]
    Push(c, c.edx);  // 0011C5C4 push edx
    CallAt(c, 0x002F5E10, 0x0011C5CA);  // 0011C5C5 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0011C5CA add esp, 0x04
loc_0011C5CD:
    c.eax = R32(c.esi + 0xB5Cu);  // 0011C5CD mov eax, [esi+0xB5C]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x24u));  // 0011C5D5 mov byte ptr [esp+0x18], 0x24
    if (ua != 0) {  // 0011C5DA jz 0x0011C5E5
        Push(c, c.eax);  // 0011C5DC push eax
        CallAt(c, 0x002F5E10, 0x0011C5E2);  // 0011C5DD call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C5E2 add esp, 0x04
    }
    c.edi = R32(c.esi + 0xB50u);  // 0011C5E5 mov edi, [esi+0xB50]
    ua = c.edi;
    W8(c.esp + 0x18u, uint8_t(0x23u));  // 0011C5ED mov byte ptr [esp+0x18], 0x23
    if (ua == 0) goto loc_0011C61E;  // 0011C5F2 jz 0x0011C61E
    c.eax = R32(c.esi + 0xB58u);  // 0011C5F4 mov eax, [esi+0xB58]
    c.ebx = c.edi + c.eax * 4;  // 0011C5FA lea ebx, [edi+eax*4]
    if (c.edi == c.ebx) goto loc_0011C60F;  // 0011C5FF jz 0x0011C60F
loc_0011C601:
    c.ecx = c.edi;  // 0011C601 mov ecx, edi
    CallAt(c, 0x0011D640, 0x0011C608);  // 0011C603 call 0x0011D640
    c.edi = c.edi + 0x4u;  // 0011C608 add edi, 0x04
    if (c.edi != c.ebx) goto loc_0011C601;  // 0011C60D jnz 0x0011C601
loc_0011C60F:
    c.ecx = R32(c.esi + 0xB50u);  // 0011C60F mov ecx, [esi+0xB50]
    Push(c, c.ecx);  // 0011C615 push ecx
    CallAt(c, 0x002F5E10, 0x0011C61B);  // 0011C616 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0011C61B add esp, 0x04
loc_0011C61E:
    c.eax = R32(c.esi + 0xB38u);  // 0011C61E mov eax, [esi+0xB38]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x22u));  // 0011C626 mov byte ptr [esp+0x18], 0x22
    if (ua != 0) {  // 0011C62B jz 0x0011C636
        Push(c, c.eax);  // 0011C62D push eax
        CallAt(c, 0x002F5E10, 0x0011C633);  // 0011C62E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C633 add esp, 0x04
    }
    c.edi = R32(c.esi + 0xB18u);  // 0011C636 mov edi, [esi+0xB18]
    ua = c.edi;
    W8(c.esp + 0x18u, uint8_t(0x21u));  // 0011C63E mov byte ptr [esp+0x18], 0x21
    if (ua == 0) goto loc_0011C66F;  // 0011C643 jz 0x0011C66F
    c.edx = R32(c.esi + 0xB20u);  // 0011C645 mov edx, [esi+0xB20]
    c.ebx = c.edi + c.edx * 4;  // 0011C64B lea ebx, [edi+edx*4]
    if (c.edi == c.ebx) goto loc_0011C660;  // 0011C650 jz 0x0011C660
loc_0011C652:
    c.ecx = c.edi;  // 0011C652 mov ecx, edi
    CallAt(c, 0x0011D640, 0x0011C659);  // 0011C654 call 0x0011D640
    c.edi = c.edi + 0x4u;  // 0011C659 add edi, 0x04
    if (c.edi != c.ebx) goto loc_0011C652;  // 0011C65E jnz 0x0011C652
loc_0011C660:
    c.eax = R32(c.esi + 0xB18u);  // 0011C660 mov eax, [esi+0xB18]
    Push(c, c.eax);  // 0011C666 push eax
    CallAt(c, 0x002F5E10, 0x0011C66C);  // 0011C667 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0011C66C add esp, 0x04
loc_0011C66F:
    c.edi = R32(c.esi + 0xB0Cu);  // 0011C66F mov edi, [esi+0xB0C]
    ua = c.edi;
    W8(c.esp + 0x18u, uint8_t(0x20u));  // 0011C677 mov byte ptr [esp+0x18], 0x20
    if (ua == 0) goto loc_0011C6AD;  // 0011C67C jz 0x0011C6AD
    c.ecx = R32(c.esi + 0xB14u);  // 0011C67E mov ecx, [esi+0xB14]
    c.ebx = c.edi + c.ecx * 4;  // 0011C684 lea ebx, [edi+ecx*4]
    if (c.edi == c.ebx) goto loc_0011C69E;  // 0011C689 jz 0x0011C69E
    goto loc_0011C690;  // 0011C68B jmp 0x0011C690
loc_0011C690:
    c.ecx = c.edi;  // 0011C690 mov ecx, edi
    CallAt(c, 0x0011D640, 0x0011C697);  // 0011C692 call 0x0011D640
    c.edi = c.edi + 0x4u;  // 0011C697 add edi, 0x04
    if (c.edi != c.ebx) goto loc_0011C690;  // 0011C69C jnz 0x0011C690
loc_0011C69E:
    c.edx = R32(c.esi + 0xB0Cu);  // 0011C69E mov edx, [esi+0xB0C]
    Push(c, c.edx);  // 0011C6A4 push edx
    CallAt(c, 0x002F5E10, 0x0011C6AA);  // 0011C6A5 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0011C6AA add esp, 0x04
loc_0011C6AD:
    c.eax = R32(c.esi + 0xAF8u);  // 0011C6AD mov eax, [esi+0xAF8]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x1Fu));  // 0011C6B5 mov byte ptr [esp+0x18], 0x1F
    if (ua != 0) {  // 0011C6BA jz 0x0011C6C5
        Push(c, c.eax);  // 0011C6BC push eax
        CallAt(c, 0x002F5E10, 0x0011C6C2);  // 0011C6BD call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C6C2 add esp, 0x04
    }
    c.eax = R32(c.esi + 0xAECu);  // 0011C6C5 mov eax, [esi+0xAEC]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x1Eu));  // 0011C6CD mov byte ptr [esp+0x18], 0x1E
    if (ua != 0) {  // 0011C6D2 jz 0x0011C6DD
        Push(c, c.eax);  // 0011C6D4 push eax
        CallAt(c, 0x002F5E10, 0x0011C6DA);  // 0011C6D5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C6DA add esp, 0x04
    }
    c.eax = R32(c.esi + 0xAE0u);  // 0011C6DD mov eax, [esi+0xAE0]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x1Du));  // 0011C6E5 mov byte ptr [esp+0x18], 0x1D
    if (ua != 0) {  // 0011C6EA jz 0x0011C6F5
        Push(c, c.eax);  // 0011C6EC push eax
        CallAt(c, 0x002F5E10, 0x0011C6F2);  // 0011C6ED call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C6F2 add esp, 0x04
    }
    c.eax = R32(c.esi + 0xAD0u);  // 0011C6F5 mov eax, [esi+0xAD0]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x1Cu));  // 0011C6FD mov byte ptr [esp+0x18], 0x1C
    if (ua != 0) {  // 0011C702 jz 0x0011C70D
        Push(c, c.eax);  // 0011C704 push eax
        CallAt(c, 0x002F5E10, 0x0011C70A);  // 0011C705 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C70A add esp, 0x04
    }
    c.eax = R32(c.esi + 0xAC0u);  // 0011C70D mov eax, [esi+0xAC0]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x1Bu));  // 0011C715 mov byte ptr [esp+0x18], 0x1B
    if (ua != 0) {  // 0011C71A jz 0x0011C725
        Push(c, c.eax);  // 0011C71C push eax
        CallAt(c, 0x002F5E10, 0x0011C722);  // 0011C71D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C722 add esp, 0x04
    }
    c.eax = R32(c.esi + 0xAB4u);  // 0011C725 mov eax, [esi+0xAB4]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x1Au));  // 0011C72D mov byte ptr [esp+0x18], 0x1A
    if (ua != 0) {  // 0011C732 jz 0x0011C73D
        Push(c, c.eax);  // 0011C734 push eax
        CallAt(c, 0x002F5E10, 0x0011C73A);  // 0011C735 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C73A add esp, 0x04
    }
    c.eax = R32(c.esi + 0xA94u);  // 0011C73D mov eax, [esi+0xA94]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x19u));  // 0011C745 mov byte ptr [esp+0x18], 0x19
    if (ua != 0) {  // 0011C74A jz 0x0011C755
        Push(c, c.eax);  // 0011C74C push eax
        CallAt(c, 0x002F5E10, 0x0011C752);  // 0011C74D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C752 add esp, 0x04
    }
    c.eax = R32(c.esi + 0xA58u);  // 0011C755 mov eax, [esi+0xA58]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x18u));  // 0011C75D mov byte ptr [esp+0x18], 0x18
    if (ua != 0) {  // 0011C762 jz 0x0011C76D
        Push(c, c.eax);  // 0011C764 push eax
        CallAt(c, 0x002F5E10, 0x0011C76A);  // 0011C765 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C76A add esp, 0x04
    }
    c.eax = R32(c.esi + 0xA34u);  // 0011C76D mov eax, [esi+0xA34]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x17u));  // 0011C775 mov byte ptr [esp+0x18], 0x17
    if (ua != 0) {  // 0011C77A jz 0x0011C785
        Push(c, c.eax);  // 0011C77C push eax
        CallAt(c, 0x002F5E10, 0x0011C782);  // 0011C77D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C782 add esp, 0x04
    }
    c.eax = R32(c.esi + 0xA08u);  // 0011C785 mov eax, [esi+0xA08]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x16u));  // 0011C78D mov byte ptr [esp+0x18], 0x16
    if (ua != 0) {  // 0011C792 jz 0x0011C79D
        Push(c, c.eax);  // 0011C794 push eax
        CallAt(c, 0x002F5E10, 0x0011C79A);  // 0011C795 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C79A add esp, 0x04
    }
    c.eax = R32(c.esi + 0x9FCu);  // 0011C79D mov eax, [esi+0x9FC]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x15u));  // 0011C7A5 mov byte ptr [esp+0x18], 0x15
    if (ua != 0) {  // 0011C7AA jz 0x0011C7B5
        Push(c, c.eax);  // 0011C7AC push eax
        CallAt(c, 0x002F5E10, 0x0011C7B2);  // 0011C7AD call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C7B2 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x9E8u);  // 0011C7B5 mov eax, [esi+0x9E8]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x14u));  // 0011C7BD mov byte ptr [esp+0x18], 0x14
    if (ua != 0) {  // 0011C7C2 jz 0x0011C7CD
        Push(c, c.eax);  // 0011C7C4 push eax
        CallAt(c, 0x002F5E10, 0x0011C7CA);  // 0011C7C5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C7CA add esp, 0x04
    }
    c.eax = R32(c.esi + 0x9DCu);  // 0011C7CD mov eax, [esi+0x9DC]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x13u));  // 0011C7D5 mov byte ptr [esp+0x18], 0x13
    if (ua != 0) {  // 0011C7DA jz 0x0011C7E5
        Push(c, c.eax);  // 0011C7DC push eax
        CallAt(c, 0x002F5E10, 0x0011C7E2);  // 0011C7DD call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C7E2 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x9BCu);  // 0011C7E5 mov eax, [esi+0x9BC]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x12u));  // 0011C7ED mov byte ptr [esp+0x18], 0x12
    if (ua != 0) {  // 0011C7F2 jz 0x0011C7FD
        Push(c, c.eax);  // 0011C7F4 push eax
        CallAt(c, 0x002F5E10, 0x0011C7FA);  // 0011C7F5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C7FA add esp, 0x04
    }
    c.eax = R32(c.esi + 0x9B0u);  // 0011C7FD mov eax, [esi+0x9B0]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x11u));  // 0011C805 mov byte ptr [esp+0x18], 0x11
    if (ua != 0) {  // 0011C80A jz 0x0011C815
        Push(c, c.eax);  // 0011C80C push eax
        CallAt(c, 0x002F5E10, 0x0011C812);  // 0011C80D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C812 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x9A4u);  // 0011C815 mov eax, [esi+0x9A4]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x10u));  // 0011C81D mov byte ptr [esp+0x18], 0x10
    if (ua != 0) {  // 0011C822 jz 0x0011C82D
        Push(c, c.eax);  // 0011C824 push eax
        CallAt(c, 0x002F5E10, 0x0011C82A);  // 0011C825 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C82A add esp, 0x04
    }
    c.eax = R32(c.esi + 0x998u);  // 0011C82D mov eax, [esi+0x998]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0xFu));  // 0011C835 mov byte ptr [esp+0x18], 0x0F
    if (ua != 0) {  // 0011C83A jz 0x0011C845
        Push(c, c.eax);  // 0011C83C push eax
        CallAt(c, 0x002F5E10, 0x0011C842);  // 0011C83D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C842 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x980u);  // 0011C845 mov eax, [esi+0x980]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0xEu));  // 0011C84D mov byte ptr [esp+0x18], 0x0E
    if (ua != 0) {  // 0011C852 jz 0x0011C85D
        Push(c, c.eax);  // 0011C854 push eax
        CallAt(c, 0x002F5E10, 0x0011C85A);  // 0011C855 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C85A add esp, 0x04
    }
    c.eax = R32(c.esi + 0x974u);  // 0011C85D mov eax, [esi+0x974]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0xDu));  // 0011C865 mov byte ptr [esp+0x18], 0x0D
    if (ua != 0) {  // 0011C86A jz 0x0011C875
        Push(c, c.eax);  // 0011C86C push eax
        CallAt(c, 0x002F5E10, 0x0011C872);  // 0011C86D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C872 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x964u);  // 0011C875 mov eax, [esi+0x964]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0xCu));  // 0011C87D mov byte ptr [esp+0x18], 0x0C
    if (ua != 0) {  // 0011C882 jz 0x0011C88D
        Push(c, c.eax);  // 0011C884 push eax
        CallAt(c, 0x002F5E10, 0x0011C88A);  // 0011C885 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C88A add esp, 0x04
    }
    c.eax = R32(c.esi + 0x944u);  // 0011C88D mov eax, [esi+0x944]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0xBu));  // 0011C895 mov byte ptr [esp+0x18], 0x0B
    if (ua != 0) {  // 0011C89A jz 0x0011C8A5
        Push(c, c.eax);  // 0011C89C push eax
        CallAt(c, 0x002F5E10, 0x0011C8A2);  // 0011C89D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C8A2 add esp, 0x04
    }
    c.ecx = c.esi + 0x91Cu;  // 0011C8A5 lea ecx, [esi+0x91C]
    W8(c.esp + 0x18u, uint8_t(0xAu));  // 0011C8AB mov byte ptr [esp+0x18], 0x0A
    CallAt(c, 0x005B5C90, 0x0011C8B5);  // 0011C8B0 call 0x005B5C90
    c.eax = R32(c.esi + 0x910u);  // 0011C8B5 mov eax, [esi+0x910]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x9u));  // 0011C8BD mov byte ptr [esp+0x18], 0x09
    if (ua != 0) {  // 0011C8C2 jz 0x0011C8CD
        Push(c, c.eax);  // 0011C8C4 push eax
        CallAt(c, 0x002F5E10, 0x0011C8CA);  // 0011C8C5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C8CA add esp, 0x04
    }
    c.eax = R32(c.esi + 0x904u);  // 0011C8CD mov eax, [esi+0x904]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x8u));  // 0011C8D5 mov byte ptr [esp+0x18], 0x08
    if (ua != 0) {  // 0011C8DA jz 0x0011C8E5
        Push(c, c.eax);  // 0011C8DC push eax
        CallAt(c, 0x002F5E10, 0x0011C8E2);  // 0011C8DD call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C8E2 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x8ECu);  // 0011C8E5 mov eax, [esi+0x8EC]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x7u));  // 0011C8ED mov byte ptr [esp+0x18], 0x07
    if (ua != 0) {  // 0011C8F2 jz 0x0011C8FD
        Push(c, c.eax);  // 0011C8F4 push eax
        CallAt(c, 0x002F5E10, 0x0011C8FA);  // 0011C8F5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C8FA add esp, 0x04
    }
    c.ecx = c.esi + 0x8B0u;  // 0011C8FD lea ecx, [esi+0x8B0]
    W8(c.esp + 0x18u, uint8_t(0x6u));  // 0011C903 mov byte ptr [esp+0x18], 0x06
    CallAt(c, 0x005B5C90, 0x0011C90D);  // 0011C908 call 0x005B5C90
    c.eax = R32(c.esi + 0x894u);  // 0011C90D mov eax, [esi+0x894]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x5u));  // 0011C915 mov byte ptr [esp+0x18], 0x05
    if (ua != 0) {  // 0011C91A jz 0x0011C925
        Push(c, c.eax);  // 0011C91C push eax
        CallAt(c, 0x002F5E10, 0x0011C922);  // 0011C91D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C922 add esp, 0x04
    }
    c.ecx = c.esi + 0x88Cu;  // 0011C925 lea ecx, [esi+0x88C]
    W8(c.esp + 0x18u, uint8_t(0x4u));  // 0011C92B mov byte ptr [esp+0x18], 0x04
    CallAt(c, 0x0011D640, 0x0011C935);  // 0011C930 call 0x0011D640
    c.edi = R32(c.esi + 0x878u);  // 0011C935 mov edi, [esi+0x878]
    ua = c.edi;
    W8(c.esp + 0x18u, uint8_t(0x3u));  // 0011C93D mov byte ptr [esp+0x18], 0x03
    if (ua == 0) goto loc_0011C96E;  // 0011C942 jz 0x0011C96E
    c.eax = R32(c.esi + 0x880u);  // 0011C944 mov eax, [esi+0x880]
    c.ebx = c.edi + c.eax * 4;  // 0011C94A lea ebx, [edi+eax*4]
    if (c.edi == c.ebx) goto loc_0011C95F;  // 0011C94F jz 0x0011C95F
loc_0011C951:
    c.ecx = c.edi;  // 0011C951 mov ecx, edi
    CallAt(c, 0x0011D640, 0x0011C958);  // 0011C953 call 0x0011D640
    c.edi = c.edi + 0x4u;  // 0011C958 add edi, 0x04
    if (c.edi != c.ebx) goto loc_0011C951;  // 0011C95D jnz 0x0011C951
loc_0011C95F:
    c.ecx = R32(c.esi + 0x878u);  // 0011C95F mov ecx, [esi+0x878]
    Push(c, c.ecx);  // 0011C965 push ecx
    CallAt(c, 0x002F5E10, 0x0011C96B);  // 0011C966 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0011C96B add esp, 0x04
loc_0011C96E:
    c.eax = R32(c.esi + 0x864u);  // 0011C96E mov eax, [esi+0x864]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x2u));  // 0011C976 mov byte ptr [esp+0x18], 0x02
    if (ua != 0) {  // 0011C97B jz 0x0011C986
        Push(c, c.eax);  // 0011C97D push eax
        CallAt(c, 0x002F5E10, 0x0011C983);  // 0011C97E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C983 add esp, 0x04
    }
    c.edi = R32(c.esi + 0x84Cu);  // 0011C986 mov edi, [esi+0x84C]
    ua = c.edi;
    W8(c.esp + 0x18u, uint8_t(0x1u));  // 0011C98E mov byte ptr [esp+0x18], 0x01
    if (ua == 0) goto loc_0011C9BF;  // 0011C993 jz 0x0011C9BF
    c.edx = R32(c.esi + 0x854u);  // 0011C995 mov edx, [esi+0x854]
    c.ebx = c.edi + c.edx * 4;  // 0011C99B lea ebx, [edi+edx*4]
    if (c.edi == c.ebx) goto loc_0011C9B0;  // 0011C9A0 jz 0x0011C9B0
loc_0011C9A2:
    c.ecx = c.edi;  // 0011C9A2 mov ecx, edi
    CallAt(c, 0x0011D640, 0x0011C9A9);  // 0011C9A4 call 0x0011D640
    c.edi = c.edi + 0x4u;  // 0011C9A9 add edi, 0x04
    if (c.edi != c.ebx) goto loc_0011C9A2;  // 0011C9AE jnz 0x0011C9A2
loc_0011C9B0:
    c.eax = R32(c.esi + 0x84Cu);  // 0011C9B0 mov eax, [esi+0x84C]
    Push(c, c.eax);  // 0011C9B6 push eax
    CallAt(c, 0x002F5E10, 0x0011C9BC);  // 0011C9B7 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0011C9BC add esp, 0x04
loc_0011C9BF:
    c.eax = R32(c.esi + 0x840u);  // 0011C9BF mov eax, [esi+0x840]
    ua = c.eax;
    c.edi = Pop(c);  // 0011C9C7 pop edi
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0011C9C8 mov byte ptr [esp+0x14], 0x00
    c.ebx = Pop(c);  // 0011C9CD pop ebx
    if (ua != 0) {  // 0011C9CE jz 0x0011C9D9
        Push(c, c.eax);  // 0011C9D0 push eax
        CallAt(c, 0x002F5E10, 0x0011C9D6);  // 0011C9D1 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011C9D6 add esp, 0x04
    }
    c.ecx = c.esi;  // 0011C9D9 mov ecx, esi
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0011C9DB mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011AD40, 0x0011C9E8);  // 0011C9E3 call 0x0011AD40
    c.ecx = R32(c.esp + 0x8u);  // 0011C9E8 mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0011C9EC pop esi
    W32(c.fs_base, c.ecx);  // 0011C9ED mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0011C9F4 add esp, 0x10
    return Ret(c);  // 0011C9F7 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(000270E0) { decomp::ScrConstStrings_Construct(ctx); }
DECOMP_FUNC(0011C1D0) { decomp::ScrClass_0080873c_Dtor(ctx); }
