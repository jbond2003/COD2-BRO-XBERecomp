// script / EILEDORF mission section, agent 2 round 42: eiledorf level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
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

// BroLvl_eilendorf_SetupRaftGuys (0073FCF0): calls the script interface's GScr_GetEntArray ("genguyaraftb"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("genguyaraftc"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("genguybraftc"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("genguycraftc"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("redshirtsergeant"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("genguyaraftd"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("genguybraftd"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("genguycraftd"), the script interface's GScr_Delete, Scr_WaitOnObject, the script interface's GScr_GetEntArray ("raft"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("raftb"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("raftc"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("paddle_a_raft_b"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("paddle_redshirt_sergeant"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("paddle_smith"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("paddle_b_raft_c"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("paddle_c_raft_c"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("paddle_b_raft_d"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("paddle_c_raft_d"), the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_eilendorf_SetupRaftGuys(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0073FCF0 push 0xFFFFFFFF
    Push(c, 0x3657DEu);  // 0073FCF2 push 0x3657DE
    c.eax = R32(c.fs_base);  // 0073FCF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073FCFD push eax
    W32(c.fs_base, c.esp);  // 0073FCFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0073FD05 sub esp, 0x08
    Push(c, c.esi);  // 0073FD08 push esi
    Push(c, 0x81E558u);  // 0073FD09 push 0x81E558
    c.ecx = c.esp + 0x8u;  // 0073FD0E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0073FD17);  // 0073FD12 call 0x0011EB50
    Push(c, 0x0u);  // 0073FD17 push 0x00
    Push(c, 0x0u);  // 0073FD19 push 0x00
    Push(c, 0x0u);  // 0073FD1B push 0x00
    c.eax = c.esp + 0x10u;  // 0073FD1D lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0073FD21 push 0xD786B4C
    Push(c, c.eax);  // 0073FD26 push eax
    W32(c.esp + 0x28u, 0x0u);  // 0073FD27 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x0073FD35);  // 0073FD2F call [0x009221C4]
    Push(c, c.eax);  // 0073FD35 push eax
    CallAt(c, R32(0x922540u), 0x0073FD3C);  // 0073FD36 call [0x00922540]
    c.esi = c.esi | 0xFFFFFFFFu;  // 0073FD3C or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x18u;  // 0073FD3F add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 0073FD42 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 0073FD46 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x0073FD4F);  // 0073FD4A call 0x0011D640
    Push(c, 0x81E548u);  // 0073FD4F push 0x81E548
    c.ecx = c.esp + 0x8u;  // 0073FD54 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0073FD5D);  // 0073FD58 call 0x0011EB50
    Push(c, 0x0u);  // 0073FD5D push 0x00
    Push(c, 0x0u);  // 0073FD5F push 0x00
    Push(c, 0x0u);  // 0073FD61 push 0x00
    c.ecx = c.esp + 0x10u;  // 0073FD63 lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0073FD67 push 0xD786B4C
    Push(c, c.ecx);  // 0073FD6C push ecx
    W32(c.esp + 0x28u, 0x1u);  // 0073FD6D mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221C4u), 0x0073FD7B);  // 0073FD75 call [0x009221C4]
    Push(c, c.eax);  // 0073FD7B push eax
    CallAt(c, R32(0x922540u), 0x0073FD82);  // 0073FD7C call [0x00922540]
    c.esp = c.esp + 0x18u;  // 0073FD82 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 0073FD85 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 0073FD89 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x0073FD92);  // 0073FD8D call 0x0011D640
    Push(c, 0x81E538u);  // 0073FD92 push 0x81E538
    c.ecx = c.esp + 0x8u;  // 0073FD97 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0073FDA0);  // 0073FD9B call 0x0011EB50
    Push(c, 0x0u);  // 0073FDA0 push 0x00
    Push(c, 0x0u);  // 0073FDA2 push 0x00
    Push(c, 0x0u);  // 0073FDA4 push 0x00
    c.edx = c.esp + 0x10u;  // 0073FDA6 lea edx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0073FDAA push 0xD786B4C
    Push(c, c.edx);  // 0073FDAF push edx
    W32(c.esp + 0x28u, 0x2u);  // 0073FDB0 mov dword ptr [esp+0x28], 0x02
    CallAt(c, R32(0x9221C4u), 0x0073FDBE);  // 0073FDB8 call [0x009221C4]
    Push(c, c.eax);  // 0073FDBE push eax
    CallAt(c, R32(0x922540u), 0x0073FDC5);  // 0073FDBF call [0x00922540]
    c.esp = c.esp + 0x18u;  // 0073FDC5 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 0073FDC8 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 0073FDCC mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x0073FDD5);  // 0073FDD0 call 0x0011D640
    Push(c, 0x81E528u);  // 0073FDD5 push 0x81E528
    c.ecx = c.esp + 0x8u;  // 0073FDDA lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0073FDE3);  // 0073FDDE call 0x0011EB50
    Push(c, 0x0u);  // 0073FDE3 push 0x00
    Push(c, 0x0u);  // 0073FDE5 push 0x00
    Push(c, 0x0u);  // 0073FDE7 push 0x00
    c.eax = c.esp + 0x10u;  // 0073FDE9 lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0073FDED push 0xD786B4C
    Push(c, c.eax);  // 0073FDF2 push eax
    W32(c.esp + 0x28u, 0x3u);  // 0073FDF3 mov dword ptr [esp+0x28], 0x03
    CallAt(c, R32(0x9221C4u), 0x0073FE01);  // 0073FDFB call [0x009221C4]
    Push(c, c.eax);  // 0073FE01 push eax
    CallAt(c, R32(0x922540u), 0x0073FE08);  // 0073FE02 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 0073FE08 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 0073FE0B lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 0073FE0F mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x0073FE18);  // 0073FE13 call 0x0011D640
    Push(c, 0x81E514u);  // 0073FE18 push 0x81E514
    c.ecx = c.esp + 0x8u;  // 0073FE1D lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0073FE26);  // 0073FE21 call 0x0011EB50
    Push(c, 0x0u);  // 0073FE26 push 0x00
    W32(c.esp + 0x18u, 0x4u);  // 0073FE28 mov dword ptr [esp+0x18], 0x04
    Push(c, 0x0u);  // 0073FE30 push 0x00
    Push(c, 0x0u);  // 0073FE32 push 0x00
    c.ecx = c.esp + 0x10u;  // 0073FE34 lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0073FE38 push 0xD786B4C
    Push(c, c.ecx);  // 0073FE3D push ecx
    CallAt(c, R32(0x9221C4u), 0x0073FE44);  // 0073FE3E call [0x009221C4]
    Push(c, c.eax);  // 0073FE44 push eax
    CallAt(c, R32(0x922540u), 0x0073FE4B);  // 0073FE45 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 0073FE4B add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 0073FE4E lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 0073FE52 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x0073FE5B);  // 0073FE56 call 0x0011D640
    Push(c, 0x81E504u);  // 0073FE5B push 0x81E504
    c.ecx = c.esp + 0x8u;  // 0073FE60 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0073FE69);  // 0073FE64 call 0x0011EB50
    Push(c, 0x0u);  // 0073FE69 push 0x00
    Push(c, 0x0u);  // 0073FE6B push 0x00
    Push(c, 0x0u);  // 0073FE6D push 0x00
    c.edx = c.esp + 0x10u;  // 0073FE6F lea edx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0073FE73 push 0xD786B4C
    Push(c, c.edx);  // 0073FE78 push edx
    W32(c.esp + 0x28u, 0x5u);  // 0073FE79 mov dword ptr [esp+0x28], 0x05
    CallAt(c, R32(0x9221C4u), 0x0073FE87);  // 0073FE81 call [0x009221C4]
    Push(c, c.eax);  // 0073FE87 push eax
    CallAt(c, R32(0x922540u), 0x0073FE8E);  // 0073FE88 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 0073FE8E add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 0073FE91 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 0073FE95 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x0073FE9E);  // 0073FE99 call 0x0011D640
    Push(c, 0x81E4F4u);  // 0073FE9E push 0x81E4F4
    c.ecx = c.esp + 0x8u;  // 0073FEA3 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0073FEAC);  // 0073FEA7 call 0x0011EB50
    Push(c, 0x0u);  // 0073FEAC push 0x00
    Push(c, 0x0u);  // 0073FEAE push 0x00
    Push(c, 0x0u);  // 0073FEB0 push 0x00
    c.eax = c.esp + 0x10u;  // 0073FEB2 lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0073FEB6 push 0xD786B4C
    Push(c, c.eax);  // 0073FEBB push eax
    W32(c.esp + 0x28u, 0x6u);  // 0073FEBC mov dword ptr [esp+0x28], 0x06
    CallAt(c, R32(0x9221C4u), 0x0073FECA);  // 0073FEC4 call [0x009221C4]
    Push(c, c.eax);  // 0073FECA push eax
    CallAt(c, R32(0x922540u), 0x0073FED1);  // 0073FECB call [0x00922540]
    c.esp = c.esp + 0x18u;  // 0073FED1 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 0073FED4 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 0073FED8 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x0073FEE1);  // 0073FEDC call 0x0011D640
    Push(c, 0x81E4E4u);  // 0073FEE1 push 0x81E4E4
    c.ecx = c.esp + 0x8u;  // 0073FEE6 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0073FEEF);  // 0073FEEA call 0x0011EB50
    Push(c, 0x0u);  // 0073FEEF push 0x00
    Push(c, 0x0u);  // 0073FEF1 push 0x00
    Push(c, 0x0u);  // 0073FEF3 push 0x00
    c.ecx = c.esp + 0x10u;  // 0073FEF5 lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0073FEF9 push 0xD786B4C
    Push(c, c.ecx);  // 0073FEFE push ecx
    W32(c.esp + 0x28u, 0x7u);  // 0073FEFF mov dword ptr [esp+0x28], 0x07
    CallAt(c, R32(0x9221C4u), 0x0073FF0D);  // 0073FF07 call [0x009221C4]
    Push(c, c.eax);  // 0073FF0D push eax
    CallAt(c, R32(0x922540u), 0x0073FF14);  // 0073FF0E call [0x00922540]
    c.esp = c.esp + 0x18u;  // 0073FF14 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 0073FF17 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 0073FF1B mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x0073FF24);  // 0073FF1F call 0x0011D640
    c.edx = R32(0x922030u);  // 0073FF24 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x880u);  // 0073FF2A mov eax, [edx+0x880]
    Push(c, c.eax);  // 0073FF30 push eax
    CallAt(c, 0x0011E780, 0x0073FF36);  // 0073FF31 call 0x0011E780
    c.esp = c.esp + 0x4u;  // 0073FF36 add esp, 0x04
    Push(c, 0x815EC8u);  // 0073FF39 push 0x815EC8
    c.ecx = c.esp + 0x8u;  // 0073FF3E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0073FF47);  // 0073FF42 call 0x0011EB50
    Push(c, 0x0u);  // 0073FF47 push 0x00
    Push(c, 0x0u);  // 0073FF49 push 0x00
    Push(c, 0x0u);  // 0073FF4B push 0x00
    Push(c, 0xD786B4Cu);  // 0073FF4D push 0xD786B4C
    c.ecx = c.esp + 0x14u;  // 0073FF52 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, 0x8u);  // 0073FF56 mov dword ptr [esp+0x24], 0x08
    Push(c, c.ecx);  // 0073FF5E push ecx
    CallAt(c, R32(0x9221C4u), 0x0073FF65);  // 0073FF5F call [0x009221C4]
    Push(c, c.eax);  // 0073FF65 push eax
    CallAt(c, R32(0x922540u), 0x0073FF6C);  // 0073FF66 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 0073FF6C add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 0073FF6F lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 0073FF73 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x0073FF7C);  // 0073FF77 call 0x0011D640
    Push(c, 0x81E4DCu);  // 0073FF7C push 0x81E4DC
    c.ecx = c.esp + 0x8u;  // 0073FF81 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0073FF8A);  // 0073FF85 call 0x0011EB50
    Push(c, 0x0u);  // 0073FF8A push 0x00
    Push(c, 0x0u);  // 0073FF8C push 0x00
    Push(c, 0x0u);  // 0073FF8E push 0x00
    c.edx = c.esp + 0x10u;  // 0073FF90 lea edx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0073FF94 push 0xD786B4C
    Push(c, c.edx);  // 0073FF99 push edx
    W32(c.esp + 0x28u, 0x9u);  // 0073FF9A mov dword ptr [esp+0x28], 0x09
    CallAt(c, R32(0x9221C4u), 0x0073FFA8);  // 0073FFA2 call [0x009221C4]
    Push(c, c.eax);  // 0073FFA8 push eax
    CallAt(c, R32(0x922540u), 0x0073FFAF);  // 0073FFA9 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 0073FFAF add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 0073FFB2 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 0073FFB6 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x0073FFBF);  // 0073FFBA call 0x0011D640
    Push(c, 0x81E4D4u);  // 0073FFBF push 0x81E4D4
    c.ecx = c.esp + 0x8u;  // 0073FFC4 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0073FFCD);  // 0073FFC8 call 0x0011EB50
    Push(c, 0x0u);  // 0073FFCD push 0x00
    Push(c, 0x0u);  // 0073FFCF push 0x00
    Push(c, 0x0u);  // 0073FFD1 push 0x00
    c.eax = c.esp + 0x10u;  // 0073FFD3 lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0073FFD7 push 0xD786B4C
    Push(c, c.eax);  // 0073FFDC push eax
    W32(c.esp + 0x28u, 0xAu);  // 0073FFDD mov dword ptr [esp+0x28], 0x0A
    CallAt(c, R32(0x9221C4u), 0x0073FFEB);  // 0073FFE5 call [0x009221C4]
    Push(c, c.eax);  // 0073FFEB push eax
    CallAt(c, R32(0x922540u), 0x0073FFF2);  // 0073FFEC call [0x00922540]
    c.esp = c.esp + 0x18u;  // 0073FFF2 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 0073FFF5 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 0073FFF9 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00740002);  // 0073FFFD call 0x0011D640
    Push(c, 0x81E4C4u);  // 00740002 push 0x81E4C4
    c.ecx = c.esp + 0x8u;  // 00740007 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00740010);  // 0074000B call 0x0011EB50
    Push(c, 0x0u);  // 00740010 push 0x00
    Push(c, 0x0u);  // 00740012 push 0x00
    Push(c, 0x0u);  // 00740014 push 0x00
    c.ecx = c.esp + 0x10u;  // 00740016 lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0074001A push 0xD786B4C
    Push(c, c.ecx);  // 0074001F push ecx
    W32(c.esp + 0x28u, 0xBu);  // 00740020 mov dword ptr [esp+0x28], 0x0B
    CallAt(c, R32(0x9221C4u), 0x0074002E);  // 00740028 call [0x009221C4]
    Push(c, c.eax);  // 0074002E push eax
    CallAt(c, R32(0x922540u), 0x00740035);  // 0074002F call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00740035 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00740038 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 0074003C mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00740045);  // 00740040 call 0x0011D640
    Push(c, 0x81E4A8u);  // 00740045 push 0x81E4A8
    c.ecx = c.esp + 0x8u;  // 0074004A lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00740053);  // 0074004E call 0x0011EB50
    Push(c, 0x0u);  // 00740053 push 0x00
    Push(c, 0x0u);  // 00740055 push 0x00
    Push(c, 0x0u);  // 00740057 push 0x00
    c.edx = c.esp + 0x10u;  // 00740059 lea edx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0074005D push 0xD786B4C
    Push(c, c.edx);  // 00740062 push edx
    W32(c.esp + 0x28u, 0xCu);  // 00740063 mov dword ptr [esp+0x28], 0x0C
    CallAt(c, R32(0x9221C4u), 0x00740071);  // 0074006B call [0x009221C4]
    Push(c, c.eax);  // 00740071 push eax
    CallAt(c, R32(0x922540u), 0x00740078);  // 00740072 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00740078 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 0074007B lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 0074007F mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00740088);  // 00740083 call 0x0011D640
    Push(c, 0x81E498u);  // 00740088 push 0x81E498
    c.ecx = c.esp + 0x8u;  // 0074008D lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00740096);  // 00740091 call 0x0011EB50
    Push(c, 0x0u);  // 00740096 push 0x00
    Push(c, 0x0u);  // 00740098 push 0x00
    Push(c, 0x0u);  // 0074009A push 0x00
    c.eax = c.esp + 0x10u;  // 0074009C lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 007400A0 push 0xD786B4C
    Push(c, c.eax);  // 007400A5 push eax
    W32(c.esp + 0x28u, 0xDu);  // 007400A6 mov dword ptr [esp+0x28], 0x0D
    CallAt(c, R32(0x9221C4u), 0x007400B4);  // 007400AE call [0x009221C4]
    Push(c, c.eax);  // 007400B4 push eax
    CallAt(c, R32(0x922540u), 0x007400BB);  // 007400B5 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 007400BB add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 007400BE lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 007400C2 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x007400CB);  // 007400C6 call 0x0011D640
    Push(c, 0x81E488u);  // 007400CB push 0x81E488
    c.ecx = c.esp + 0x8u;  // 007400D0 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x007400D9);  // 007400D4 call 0x0011EB50
    Push(c, 0x0u);  // 007400D9 push 0x00
    Push(c, 0x0u);  // 007400DB push 0x00
    Push(c, 0x0u);  // 007400DD push 0x00
    c.ecx = c.esp + 0x10u;  // 007400DF lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 007400E3 push 0xD786B4C
    Push(c, c.ecx);  // 007400E8 push ecx
    W32(c.esp + 0x28u, 0xEu);  // 007400E9 mov dword ptr [esp+0x28], 0x0E
    CallAt(c, R32(0x9221C4u), 0x007400F7);  // 007400F1 call [0x009221C4]
    Push(c, c.eax);  // 007400F7 push eax
    CallAt(c, R32(0x922540u), 0x007400FE);  // 007400F8 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 007400FE add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00740101 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00740105 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x0074010E);  // 00740109 call 0x0011D640
    Push(c, 0x81E478u);  // 0074010E push 0x81E478
    c.ecx = c.esp + 0x8u;  // 00740113 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0074011C);  // 00740117 call 0x0011EB50
    Push(c, 0x0u);  // 0074011C push 0x00
    Push(c, 0x0u);  // 0074011E push 0x00
    Push(c, 0x0u);  // 00740120 push 0x00
    c.edx = c.esp + 0x10u;  // 00740122 lea edx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00740126 push 0xD786B4C
    Push(c, c.edx);  // 0074012B push edx
    W32(c.esp + 0x28u, 0xFu);  // 0074012C mov dword ptr [esp+0x28], 0x0F
    CallAt(c, R32(0x9221C4u), 0x0074013A);  // 00740134 call [0x009221C4]
    Push(c, c.eax);  // 0074013A push eax
    CallAt(c, R32(0x922540u), 0x00740141);  // 0074013B call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00740141 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00740144 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00740148 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00740151);  // 0074014C call 0x0011D640
    Push(c, 0x81E468u);  // 00740151 push 0x81E468
    c.ecx = c.esp + 0x8u;  // 00740156 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0074015F);  // 0074015A call 0x0011EB50
    Push(c, 0x0u);  // 0074015F push 0x00
    Push(c, 0x0u);  // 00740161 push 0x00
    Push(c, 0x0u);  // 00740163 push 0x00
    c.eax = c.esp + 0x10u;  // 00740165 lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00740169 push 0xD786B4C
    Push(c, c.eax);  // 0074016E push eax
    W32(c.esp + 0x28u, 0x10u);  // 0074016F mov dword ptr [esp+0x28], 0x10
    CallAt(c, R32(0x9221C4u), 0x0074017D);  // 00740177 call [0x009221C4]
    Push(c, c.eax);  // 0074017D push eax
    CallAt(c, R32(0x922540u), 0x00740184);  // 0074017E call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00740184 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00740187 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 0074018B mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00740194);  // 0074018F call 0x0011D640
    Push(c, 0x81E458u);  // 00740194 push 0x81E458
    c.ecx = c.esp + 0xCu;  // 00740199 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x007401A2);  // 0074019D call 0x0011EB50
    Push(c, 0x0u);  // 007401A2 push 0x00
    Push(c, 0x0u);  // 007401A4 push 0x00
    Push(c, 0x0u);  // 007401A6 push 0x00
    Push(c, 0xD786B4Cu);  // 007401A8 push 0xD786B4C
    c.ecx = c.esp + 0x18u;  // 007401AD lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, 0x11u);  // 007401B1 mov dword ptr [esp+0x24], 0x11
    Push(c, c.ecx);  // 007401B9 push ecx
    CallAt(c, R32(0x9221C4u), 0x007401C0);  // 007401BA call [0x009221C4]
    Push(c, c.eax);  // 007401C0 push eax
    CallAt(c, R32(0x922540u), 0x007401C7);  // 007401C1 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 007401C7 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 007401CA lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, c.esi);  // 007401CE mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x007401D7);  // 007401D2 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 007401D7 mov ecx, [esp+0x0C]
    c.esi = Pop(c);  // 007401DB pop esi
    W32(c.fs_base, c.ecx);  // 007401DC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 007401E3 add esp, 0x14
    return Ret(c);  // 007401E6 ret
}

// BroLvl_eilendorf_BoatDrones (00748BC0): calls the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo, Scr_Wait, the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's GScr_SetModel ("c_1stInffall_Multi_4"), the script interface's ScrEnt_SetTargetname ("boatdrone"), DynArray_PushBack, the script interface's GScr_DetachEx ("tag_weapon_right", "p_lvl_paddle"), Scr_StartThread_ent_str_f_f_KASSPASS_52C9B0 ("tag_rearposition"), the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's GScr_SetModel ("c_1stInffall_Multi_4"), the script interface's ScrEnt_SetTargetname ("boatdrone"), DynArray_PushBack, Scr_StartThread_ent_str_f_f_KASSPASS_52C9B0 ("tag_middleposition"), ScrCall_ScrEnt_GetTarget, the script interface's GScr_GetEntArray, the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo, Scr_Wait, the script interface's GScr_Delete, DynArray_Resize, the script interface's GScr_Delete, Scr_Free; sets to 1 the bytes +0x60, +0x33 of an object it holds (the level object for a notify); threads of BroLvl_eilendorf_BoatDronePositions; in an SEH frame, its script strings released
void BroLvl_eilendorf_BoatDrones(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00748BC0 push 0xFFFFFFFF
    Push(c, 0x366362u);  // 00748BC2 push 0x366362
    c.eax = R32(c.fs_base);  // 00748BC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00748BCD push eax
    W32(c.fs_base, c.esp);  // 00748BCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 00748BD5 sub esp, 0x40
    Push(c, c.ebx);  // 00748BD8 push ebx
    Push(c, c.ebp);  // 00748BD9 push ebp
    c.ebx = 0u;  // 00748BDA xor ebx, ebx
    Push(c, c.esi);  // 00748BDC push esi
    c.ebp = 0u;  // 00748BDD xor ebp, ebp
    Push(c, c.edi);  // 00748BDF push edi
    W32(c.esp + 0x20u, c.ebx);  // 00748BE0 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 00748BE4 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebp);  // 00748BE8 mov [esp+0x28], ebp
    c.edi = R32(c.esp + 0x60u);  // 00748BEC mov edi, [esp+0x60]
    c.eax = c.esp + 0x44u;  // 00748BF0 lea eax, [esp+0x44]
    Push(c, c.edi);  // 00748BF4 push edi
    Push(c, c.eax);  // 00748BF5 push eax
    W32(c.esp + 0x60u, c.ebx);  // 00748BF6 mov [esp+0x60], ebx
    CallAt(c, R32(0x922B20u), 0x00748C00);  // 00748BFA call [0x00922B20]
    c.ecx = R32(c.eax);  // 00748C00 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00748C02 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00748C05 mov eax, [eax+0x08]
    Push(c, c.ebx);  // 00748C08 push ebx
    Push(c, c.ebx);  // 00748C09 push ebx
    W32(c.esp + 0x3Cu, c.ecx);  // 00748C0A mov [esp+0x3C], ecx
    LoadSS(c, 2, R32(c.esp + 0x3Cu));  // 00748C0E movss xmm2, dword ptr [esp+0x3C]
    Push(c, 0x3D4CCCCDu);  // 00748C14 push 0x3D4CCCCD
    c.ecx = c.esp + 0x4Cu;  // 00748C19 lea ecx, [esp+0x4C]
    W32(c.esp + 0x48u, c.eax);  // 00748C1D mov [esp+0x48], eax
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 00748C21 movss xmm0, dword ptr [esp+0x48]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7E5BF0u));  // 00748C27 addss xmm0, [0x007E5BF0]
    Push(c, c.ecx);  // 00748C2F push ecx
    W32(c.esp + 0x48u, c.edx);  // 00748C30 mov [esp+0x48], edx
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 00748C34 movss xmm1, dword ptr [esp+0x48]
    Push(c, c.edi);  // 00748C3A push edi
    W32(c.esp + 0x54u, c.xmm[2].u[0]);  // 00748C3B movss [esp+0x54], xmm2
    W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 00748C41 movss [esp+0x58], xmm1
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00748C47 movss [esp+0x5C], xmm0
    CallAt(c, R32(0x922794u), 0x00748C53);  // 00748C4D call [0x00922794]
    Push(c, 0x3D4CCCCDu);  // 00748C53 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x00748C5D);  // 00748C58 call 0x0011E4F0
    c.esp = c.esp + 0x20u;  // 00748C5D add esp, 0x20
    Push(c, 0x83AB98u);  // 00748C60 push 0x83AB98
    c.ecx = c.esp + 0x1Cu;  // 00748C65 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00748C6E);  // 00748C69 call 0x0011EB50
    c.edx = c.esp + 0x44u;  // 00748C6E lea edx, [esp+0x44]
    Push(c, c.edi);  // 00748C72 push edi
    Push(c, c.edx);  // 00748C73 push edx
    W8(c.esp + 0x60u, uint8_t(0x1u));  // 00748C74 mov byte ptr [esp+0x60], 0x01
    CallAt(c, R32(0x922B20u), 0x00748C7F);  // 00748C79 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00748C7F mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 00748C81 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 00748C85 mov edx, [eax+0x04]
    c.ecx = R32(0x922030u);  // 00748C88 mov ecx, [0x00922030]
    W32(c.esp + 0x44u, c.edx);  // 00748C8E mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 00748C92 mov eax, [eax+0x08]
    W32(c.esp + 0x48u, c.eax);  // 00748C95 mov [esp+0x48], eax
    c.eax = R32(c.ecx + 0x880u);  // 00748C99 mov eax, [ecx+0x880]
    Push(c, c.eax);  // 00748C9F push eax
    c.edx = c.esp + 0x44u;  // 00748CA0 lea edx, [esp+0x44]
    Push(c, c.edx);  // 00748CA4 push edx
    c.eax = c.esp + 0x28u;  // 00748CA5 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00748CA9 push eax
    CallAt(c, R32(0x9222F0u), 0x00748CB0);  // 00748CAA call [0x009222F0]
    c.esi = c.eax;  // 00748CB0 mov esi, eax
    c.esp = c.esp + 0x14u;  // 00748CB2 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00748CB5 lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.esi);  // 00748CB9 mov [esp+0x14], esi
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 00748CBD mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x00748CC6);  // 00748CC1 call 0x0011D640
    Push(c, c.esi);  // 00748CC6 push esi
    CallAt(c, R32(0x922214u), 0x00748CCD);  // 00748CC7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00748CCD add esp, 0x04
    if (c.eax != 0) {  // 00748CD2 jz 0x00748E01
        Push(c, 0x81E9F4u);  // 00748CD8 push 0x81E9F4
        c.ecx = c.esp + 0x1Cu;  // 00748CDD lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x00748CE6);  // 00748CE1 call 0x0011EB50
        Push(c, c.ebx);  // 00748CE6 push ebx
        c.ecx = c.esp + 0x1Cu;  // 00748CE7 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 00748CEB push ecx
        Push(c, c.esi);  // 00748CEC push esi
        W8(c.esp + 0x64u, uint8_t(0x2u));  // 00748CED mov byte ptr [esp+0x64], 0x02
        CallAt(c, R32(0x922548u), 0x00748CF8);  // 00748CF2 call [0x00922548]
        c.esp = c.esp + 0xCu;  // 00748CF8 add esp, 0x0C
        c.ecx = c.esp + 0x18u;  // 00748CFB lea ecx, [esp+0x18]
        W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 00748CFF mov byte ptr [esp+0x58], bl
        CallAt(c, 0x0011D640, 0x00748D08);  // 00748D03 call 0x0011D640
        Push(c, 0x81EE08u);  // 00748D08 push 0x81EE08
        c.ecx = c.esp + 0x1Cu;  // 00748D0D lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x00748D16);  // 00748D11 call 0x0011EB50
        Push(c, c.ecx);  // 00748D16 push ecx
        c.edx = c.esp + 0x1Cu;  // 00748D17 lea edx, [esp+0x1C]
        c.ecx = c.esp;  // 00748D1B mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 00748D1D mov [esp+0x20], esp
        Push(c, c.edx);  // 00748D21 push edx
        W8(c.esp + 0x60u, uint8_t(0x3u));  // 00748D22 mov byte ptr [esp+0x60], 0x03
        CallAt(c, 0x0011D5E0, 0x00748D2C);  // 00748D27 call 0x0011D5E0
        Push(c, c.esi);  // 00748D2C push esi
        CallAt(c, R32(0x922B54u), 0x00748D33);  // 00748D2D call [0x00922B54]
        c.esp = c.esp + 0x8u;  // 00748D33 add esp, 0x08
        c.ecx = c.esp + 0x18u;  // 00748D36 lea ecx, [esp+0x18]
        W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 00748D3A mov byte ptr [esp+0x58], bl
        CallAt(c, 0x0011D640, 0x00748D43);  // 00748D3E call 0x0011D640
        c.eax = c.esp + 0x14u;  // 00748D43 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00748D47 push eax
        c.ecx = c.esp + 0x24u;  // 00748D48 lea ecx, [esp+0x24]
        CallAt(c, 0x00015B50, 0x00748D51);  // 00748D4C call 0x00015B50
        Push(c, 0x831E14u);  // 00748D51 push 0x831E14
        c.ecx = c.esp + 0x18u;  // 00748D56 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x00748D5F);  // 00748D5A call 0x0011EB50
        Push(c, 0x81EDF8u);  // 00748D5F push 0x81EDF8
        c.ecx = c.esp + 0x1Cu;  // 00748D64 lea ecx, [esp+0x1C]
        W8(c.esp + 0x5Cu, uint8_t(0x4u));  // 00748D68 mov byte ptr [esp+0x5C], 0x04
        CallAt(c, 0x0011EB50, 0x00748D72);  // 00748D6D call 0x0011EB50
        c.ecx = R32(0x922030u);  // 00748D72 mov ecx, [0x00922030]
        c.eax = R32(c.ecx + 0x880u);  // 00748D78 mov eax, [ecx+0x880]
        Push(c, c.eax);  // 00748D7E push eax
        c.edx = c.esp + 0x18u;  // 00748D7F lea edx, [esp+0x18]
        Push(c, c.edx);  // 00748D83 push edx
        c.eax = c.esp + 0x20u;  // 00748D84 lea eax, [esp+0x20]
        Push(c, c.eax);  // 00748D88 push eax
        Push(c, c.esi);  // 00748D89 push esi
        W8(c.esp + 0x68u, uint8_t(0x5u));  // 00748D8A mov byte ptr [esp+0x68], 0x05
        CallAt(c, R32(0x9224D0u), 0x00748D95);  // 00748D8F call [0x009224D0]
        c.esp = c.esp + 0x10u;  // 00748D95 add esp, 0x10
        c.ecx = c.esp + 0x18u;  // 00748D98 lea ecx, [esp+0x18]
        W8(c.esp + 0x58u, uint8_t(0x4u));  // 00748D9C mov byte ptr [esp+0x58], 0x04
        CallAt(c, 0x0011D640, 0x00748DA6);  // 00748DA1 call 0x0011D640
        c.ecx = c.esp + 0x14u;  // 00748DA6 lea ecx, [esp+0x14]
        W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 00748DAA mov byte ptr [esp+0x58], bl
        CallAt(c, 0x0011D640, 0x00748DB3);  // 00748DAE call 0x0011D640
        Push(c, 0x81EA48u);  // 00748DB3 push 0x81EA48
        c.ecx = c.esp + 0x1Cu;  // 00748DB8 lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x00748DC1);  // 00748DBC call 0x0011EB50
        c.ecx = c.esp + 0x13u;  // 00748DC1 lea ecx, [esp+0x13]
        Push(c, c.ecx);  // 00748DC5 push ecx
        Push(c, c.eax);  // 00748DC6 push eax
        c.edx = c.esp + 0x68u;  // 00748DC7 lea edx, [esp+0x68]
        Push(c, c.edx);  // 00748DCB push edx
        Push(c, c.ecx);  // 00748DCC push ecx
        c.eax = c.esp;  // 00748DCD mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 00748DCF mov [esp+0x2C], esp
        Push(c, 0x7423F0u);  // 00748DD3 push 0x7423F0
        Push(c, c.ebx);  // 00748DD8 push ebx
        Push(c, c.ebx);  // 00748DD9 push ebx
        Push(c, c.ebx);  // 00748DDA push ebx
        W8(c.esp + 0x78u, uint8_t(0x6u));  // 00748DDB mov byte ptr [esp+0x78], 0x06
        W8(c.esp + 0x33u, uint8_t(0x1u));  // 00748DE0 mov byte ptr [esp+0x33], 0x01
        W32(c.eax, c.esi);  // 00748DE5 mov [eax], esi
        Push(c, c.ebx);  // 00748DE7 push ebx
        CallAt(c, 0x0052C9B0, 0x00748DED);  // 00748DE8 call 0x0052C9B0
        c.esp = c.esp + 0x24u;  // 00748DED add esp, 0x24
        c.ecx = c.esp + 0x18u;  // 00748DF0 lea ecx, [esp+0x18]
        W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 00748DF4 mov byte ptr [esp+0x58], bl
        CallAt(c, 0x0011D640, 0x00748DFD);  // 00748DF8 call 0x0011D640
        c.ebp = R32(c.esp + 0x28u);  // 00748DFD mov ebp, [esp+0x28]
    }
    Push(c, 0x83AB98u);  // 00748E01 push 0x83AB98
    c.ecx = c.esp + 0x1Cu;  // 00748E06 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00748E0F);  // 00748E0A call 0x0011EB50
    c.eax = c.esp + 0x44u;  // 00748E0F lea eax, [esp+0x44]
    Push(c, c.edi);  // 00748E13 push edi
    Push(c, c.eax);  // 00748E14 push eax
    W8(c.esp + 0x60u, uint8_t(0x7u));  // 00748E15 mov byte ptr [esp+0x60], 0x07
    CallAt(c, R32(0x922B20u), 0x00748E20);  // 00748E1A call [0x00922B20]
    c.ecx = R32(c.eax);  // 00748E20 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 00748E22 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 00748E26 mov edx, [eax+0x04]
    c.ecx = R32(0x922030u);  // 00748E29 mov ecx, [0x00922030]
    W32(c.esp + 0x44u, c.edx);  // 00748E2F mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 00748E33 mov eax, [eax+0x08]
    W32(c.esp + 0x48u, c.eax);  // 00748E36 mov [esp+0x48], eax
    c.eax = R32(c.ecx + 0x880u);  // 00748E3A mov eax, [ecx+0x880]
    Push(c, c.eax);  // 00748E40 push eax
    c.edx = c.esp + 0x44u;  // 00748E41 lea edx, [esp+0x44]
    Push(c, c.edx);  // 00748E45 push edx
    c.eax = c.esp + 0x28u;  // 00748E46 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00748E4A push eax
    CallAt(c, R32(0x9222F0u), 0x00748E51);  // 00748E4B call [0x009222F0]
    c.esi = c.eax;  // 00748E51 mov esi, eax
    c.esp = c.esp + 0x14u;  // 00748E53 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00748E56 lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.esi);  // 00748E5A mov [esp+0x14], esi
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 00748E5E mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x00748E67);  // 00748E62 call 0x0011D640
    Push(c, c.esi);  // 00748E67 push esi
    CallAt(c, R32(0x922214u), 0x00748E6E);  // 00748E68 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00748E6E add esp, 0x04
    if (c.eax != 0) {  // 00748E73 jz 0x00748F3F
        Push(c, 0x81E9F4u);  // 00748E79 push 0x81E9F4
        c.ecx = c.esp + 0x1Cu;  // 00748E7E lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x00748E87);  // 00748E82 call 0x0011EB50
        Push(c, c.ebx);  // 00748E87 push ebx
        c.ecx = c.esp + 0x1Cu;  // 00748E88 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 00748E8C push ecx
        Push(c, c.esi);  // 00748E8D push esi
        W8(c.esp + 0x64u, uint8_t(0x8u));  // 00748E8E mov byte ptr [esp+0x64], 0x08
        CallAt(c, R32(0x922548u), 0x00748E99);  // 00748E93 call [0x00922548]
        c.esp = c.esp + 0xCu;  // 00748E99 add esp, 0x0C
        c.ecx = c.esp + 0x18u;  // 00748E9C lea ecx, [esp+0x18]
        W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 00748EA0 mov byte ptr [esp+0x58], bl
        CallAt(c, 0x0011D640, 0x00748EA9);  // 00748EA4 call 0x0011D640
        Push(c, 0x81EE08u);  // 00748EA9 push 0x81EE08
        c.ecx = c.esp + 0x1Cu;  // 00748EAE lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x00748EB7);  // 00748EB2 call 0x0011EB50
        Push(c, c.ecx);  // 00748EB7 push ecx
        c.edx = c.esp + 0x1Cu;  // 00748EB8 lea edx, [esp+0x1C]
        c.ecx = c.esp;  // 00748EBC mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 00748EBE mov [esp+0x20], esp
        Push(c, c.edx);  // 00748EC2 push edx
        W8(c.esp + 0x60u, uint8_t(0x9u));  // 00748EC3 mov byte ptr [esp+0x60], 0x09
        CallAt(c, 0x0011D5E0, 0x00748ECD);  // 00748EC8 call 0x0011D5E0
        Push(c, c.esi);  // 00748ECD push esi
        CallAt(c, R32(0x922B54u), 0x00748ED4);  // 00748ECE call [0x00922B54]
        c.esp = c.esp + 0x8u;  // 00748ED4 add esp, 0x08
        c.ecx = c.esp + 0x18u;  // 00748ED7 lea ecx, [esp+0x18]
        W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 00748EDB mov byte ptr [esp+0x58], bl
        CallAt(c, 0x0011D640, 0x00748EE4);  // 00748EDF call 0x0011D640
        c.eax = c.esp + 0x14u;  // 00748EE4 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00748EE8 push eax
        c.ecx = c.esp + 0x24u;  // 00748EE9 lea ecx, [esp+0x24]
        CallAt(c, 0x00015B50, 0x00748EF2);  // 00748EED call 0x00015B50
        Push(c, 0x81EA5Cu);  // 00748EF2 push 0x81EA5C
        c.ecx = c.esp + 0x1Cu;  // 00748EF7 lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x00748F00);  // 00748EFB call 0x0011EB50
        c.ecx = c.esp + 0x13u;  // 00748F00 lea ecx, [esp+0x13]
        Push(c, c.ecx);  // 00748F04 push ecx
        Push(c, c.eax);  // 00748F05 push eax
        c.edx = c.esp + 0x68u;  // 00748F06 lea edx, [esp+0x68]
        Push(c, c.edx);  // 00748F0A push edx
        Push(c, c.ecx);  // 00748F0B push ecx
        c.eax = c.esp;  // 00748F0C mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 00748F0E mov [esp+0x2C], esp
        Push(c, 0x7423F0u);  // 00748F12 push 0x7423F0
        Push(c, c.ebx);  // 00748F17 push ebx
        Push(c, c.ebx);  // 00748F18 push ebx
        Push(c, c.ebx);  // 00748F19 push ebx
        Push(c, c.ebx);  // 00748F1A push ebx
        W8(c.esp + 0x7Cu, uint8_t(0xAu));  // 00748F1B mov byte ptr [esp+0x7C], 0x0A
        W8(c.esp + 0x37u, uint8_t((c.ebx & 0xFF)));  // 00748F20 mov byte ptr [esp+0x37], bl
        W32(c.eax, c.esi);  // 00748F24 mov [eax], esi
        CallAt(c, 0x0052C9B0, 0x00748F2B);  // 00748F26 call 0x0052C9B0
        c.esp = c.esp + 0x24u;  // 00748F2B add esp, 0x24
        c.ecx = c.esp + 0x18u;  // 00748F2E lea ecx, [esp+0x18]
        W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 00748F32 mov byte ptr [esp+0x58], bl
        CallAt(c, 0x0011D640, 0x00748F3B);  // 00748F36 call 0x0011D640
        c.ebp = R32(c.esp + 0x28u);  // 00748F3B mov ebp, [esp+0x28]
    }
    c.eax = c.esp + 0x18u;  // 00748F3F lea eax, [esp+0x18]
    Push(c, c.eax);  // 00748F43 push eax
    c.ecx = c.esp + 0x64u;  // 00748F44 lea ecx, [esp+0x64]
    CallAt(c, 0x00119E50, 0x00748F4D);  // 00748F48 call 0x00119E50
    Push(c, c.ebx);  // 00748F4D push ebx
    Push(c, c.ebx);  // 00748F4E push ebx
    Push(c, c.ebx);  // 00748F4F push ebx
    Push(c, 0xD786B4Cu);  // 00748F50 push 0xD786B4C
    Push(c, c.eax);  // 00748F55 push eax
    W8(c.esp + 0x6Cu, uint8_t(0xBu));  // 00748F56 mov byte ptr [esp+0x6C], 0x0B
    CallAt(c, R32(0x9221C4u), 0x00748F61);  // 00748F5B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00748F61 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00748F64 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 00748F68 mov esi, eax
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 00748F6A mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x00748F73);  // 00748F6E call 0x0011D640
    c.ecx = c.esp + 0x44u;  // 00748F73 lea ecx, [esp+0x44]
    Push(c, c.esi);  // 00748F77 push esi
    Push(c, c.ecx);  // 00748F78 push ecx
    CallAt(c, R32(0x922B20u), 0x00748F7F);  // 00748F79 call [0x00922B20]
    c.edx = R32(c.eax);  // 00748F7F mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 00748F81 mov [esp+0x40], edx
    c.ecx = R32(c.eax + 0x4u);  // 00748F85 mov ecx, [eax+0x04]
    Push(c, c.ebx);  // 00748F88 push ebx
    Push(c, c.ebx);  // 00748F89 push ebx
    W32(c.esp + 0x4Cu, c.ecx);  // 00748F8A mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00748F8E mov edx, [eax+0x08]
    Push(c, 0x42340000u);  // 00748F91 push 0x42340000
    c.eax = c.esp + 0x4Cu;  // 00748F96 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 00748F9A push eax
    Push(c, c.edi);  // 00748F9B push edi
    W32(c.esp + 0x5Cu, c.edx);  // 00748F9C mov [esp+0x5C], edx
    CallAt(c, R32(0x922794u), 0x00748FA6);  // 00748FA0 call [0x00922794]
    Push(c, 0x42340000u);  // 00748FA6 push 0x42340000
    CallAt(c, 0x0011E4F0, 0x00748FB0);  // 00748FAB call 0x0011E4F0
    Push(c, c.edi);  // 00748FB0 push edi
    CallAt(c, R32(0x922540u), 0x00748FB7);  // 00748FB1 call [0x00922540]
    c.eax = 0u;  // 00748FB7 xor eax, eax
    c.esp = c.esp + 0x24u;  // 00748FB9 add esp, 0x24
    c.esi = 0u;  // 00748FBC xor esi, esi
    SetLow8(c.eax, (int32_t(c.ebp) > int32_t(c.ebx)) ? 1u : 0u);  // 00748FC0 setnle al
    if (c.eax == c.ebx) goto loc_00749008;  // 00748FC5 jz 0x00749008
loc_00748FC7:
    if (c.esi < c.ebp) {  // 00748FC9 jnb 0x00748FD4
        c.ecx = R32(c.esp + 0x20u);  // 00748FCB mov ecx, [esp+0x20]
        c.eax = c.ecx + c.esi * 4;  // 00748FCF lea eax, [ecx+esi*4]
        goto loc_00748FF0;  // 00748FD2 jmp 0x00748FF0
    }
    c.eax = c.esi + 0x1u;  // 00748FD4 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 00748FD7 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00748FDA push edx
    Push(c, c.eax);  // 00748FDB push eax
    c.ecx = c.esp + 0x28u;  // 00748FDC lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00748FE5);  // 00748FE0 call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 00748FE5 mov eax, [esp+0x20]
    c.ebp = R32(c.esp + 0x28u);  // 00748FE9 mov ebp, [esp+0x28]
    c.eax = c.eax + c.esi * 4;  // 00748FED lea eax, [eax+esi*4]
loc_00748FF0:
    c.eax = R32(c.eax);  // 00748FF0 mov eax, [eax]
    Push(c, c.eax);  // 00748FF2 push eax
    CallAt(c, R32(0x922540u), 0x00748FF9);  // 00748FF3 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 00748FF9 add esp, 0x04
    c.esi = c.esi + 1u;  // 00748FFC inc esi
    c.eax = 0u;  // 00748FFD xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebp)) ? 1u : 0u);  // 00749001 setl al
    if (c.eax != c.ebx) goto loc_00748FC7;  // 00749006 jnz 0x00748FC7
loc_00749008:
    c.eax = R32(c.esp + 0x20u);  // 00749008 mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 0074900E mov dword ptr [esp+0x58], 0xFFFFFFFF
    if (ua != ub) {  // 00749016 jz 0x00749021
        Push(c, c.eax);  // 00749018 push eax
        CallAt(c, 0x002F5E10, 0x0074901E);  // 00749019 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0074901E add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x50u);  // 00749021 mov ecx, [esp+0x50]
    c.edi = Pop(c);  // 00749025 pop edi
    c.esi = Pop(c);  // 00749026 pop esi
    c.ebp = Pop(c);  // 00749027 pop ebp
    W32(c.fs_base, c.ecx);  // 00749028 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0074902F pop ebx
    c.esp = c.esp + 0x4Cu;  // 00749030 add esp, 0x4C
    return Ret(c);  // 00749033 ret
}

// BroLvl_eilendorf_NebelIncoming (00749F10): calls the script interface's Scr_EndOn, Scr_GetEntArray, Scr_Free (2 times), the script interface's Scr_RandomInt, DynArray_Resize, DynArray_Resize ("nebel_incoming"), the script interface's GScr_PlaySound, Scr_Wait, DynArray_Resize ("artillery_generic"), the script interface's GScr_PlaySound, DynArray_Resize, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, Scr_GetEntArray, the script interface's Scr_RandomInt, DynArray_Resize, DynArray_Resize ("dust_ceiling_lg"), the script interface's GScr_PlaySound, DynArray_Resize, DynArray_Resize ("dust_ceiling_lg"), the script interface's GScr_PlaySound, the script interface's Scr_RandomFloatRange, Scr_Wait; sets to 1 the byte +0x64 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_eilendorf_NebelIncoming(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00749F10 push 0xFFFFFFFF
    Push(c, 0x3664E2u);  // 00749F12 push 0x3664E2
    c.eax = R32(c.fs_base);  // 00749F17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00749F1D push eax
    W32(c.fs_base, c.esp);  // 00749F1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x4Cu;  // 00749F25 sub esp, 0x4C
    Push(c, c.ebx);  // 00749F28 push ebx
    Push(c, c.ebp);  // 00749F29 push ebp
    Push(c, c.esi);  // 00749F2A push esi
    Push(c, c.edi);  // 00749F2B push edi
    c.ebx = 0u;  // 00749F2C xor ebx, ebx
    W32(c.esp + 0x64u, c.ebx);  // 00749F2E mov [esp+0x64], ebx
    W32(c.esp + 0x38u, c.ebx);  // 00749F32 mov [esp+0x38], ebx
    W32(c.esp + 0x3Cu, c.ebx);  // 00749F36 mov [esp+0x3C], ebx
    W32(c.esp + 0x40u, c.ebx);  // 00749F3A mov [esp+0x40], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 00749F3E mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 00749F42 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 00749F46 mov [esp+0x34], ebx
    c.eax = R32(0x922030u);  // 00749F4A mov eax, [0x00922030]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 00749F51 mov byte ptr [esp+0x64], 0x02
    if (ua != ub) {  // 00749F56 jz 0x00749F5D
        c.eax = c.eax + 0x4u;  // 00749F58 add eax, 0x04
        goto loc_00749F5F;  // 00749F5B jmp 0x00749F5F
    }
    c.eax = 0u;  // 00749F5D xor eax, eax
loc_00749F5F:
    c.eax = R32(c.eax);  // 00749F5F mov eax, [eax]
    Push(c, 0x799F38C6u);  // 00749F61 push 0x799F38C6
    Push(c, c.eax);  // 00749F66 push eax
    CallAt(c, R32(0x922188u), 0x00749F6D);  // 00749F67 call [0x00922188]
    Push(c, c.ebx);  // 00749F6D push ebx
    c.ecx = c.esp + 0x38u;  // 00749F6E lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00749F72 push ecx
    c.eax = 0x2D36ED4Eu;  // 00749F73 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00749F78 push eax
    c.edx = c.esp + 0x84u;  // 00749F79 lea edx, [esp+0x84]
    Push(c, c.edx);  // 00749F80 push edx
    CallAt(c, 0x0011F5D0, 0x00749F86);  // 00749F81 call 0x0011F5D0
    c.eax = R32(c.esp + 0x4Cu);  // 00749F86 mov eax, [esp+0x4C]
    c.ecx = 0u;  // 00749F8A xor ecx, ecx
    c.esp = c.esp + 0x18u;  // 00749F8C add esp, 0x18
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x1u)) ? 1u : 0u);  // 00749F92 setl cl
    c.ebp = c.eax;  // 00749F95 mov ebp, eax
    c.eax = c.ecx;  // 00749F97 mov eax, ecx
    if (c.eax != c.ebx) {  // 00749F9B jz 0x00749FEC
        c.eax = R32(c.esp + 0x2Cu);  // 00749F9D mov eax, [esp+0x2C]
        ua = c.eax; ub = c.ebx;
        W8(c.esp + 0x64u, uint8_t(0x1u));  // 00749FA3 mov byte ptr [esp+0x64], 0x01
        if (ua != ub) {  // 00749FA8 jz 0x00749FB3
            Push(c, c.eax);  // 00749FAA push eax
            CallAt(c, 0x002F5E10, 0x00749FB0);  // 00749FAB call 0x002F5E10
            c.esp = c.esp + 0x4u;  // 00749FB0 add esp, 0x04
        }
        c.eax = R32(c.esp + 0x38u);  // 00749FB3 mov eax, [esp+0x38]
        ua = c.eax; ub = c.ebx;
        W8(c.esp + 0x64u, uint8_t((c.ebx & 0xFF)));  // 00749FB9 mov byte ptr [esp+0x64], bl
        if (ua != ub) {  // 00749FBD jz 0x00749FC8
            Push(c, c.eax);  // 00749FBF push eax
            CallAt(c, 0x002F5E10, 0x00749FC5);  // 00749FC0 call 0x002F5E10
            c.esp = c.esp + 0x4u;  // 00749FC5 add esp, 0x04
        }
        c.ecx = c.esp + 0x70u;  // 00749FC8 lea ecx, [esp+0x70]
        W32(c.esp + 0x64u, 0xFFFFFFFFu);  // 00749FCC mov dword ptr [esp+0x64], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00749FD9);  // 00749FD4 call 0x0011D640
        c.ecx = R32(c.esp + 0x5Cu);  // 00749FD9 mov ecx, [esp+0x5C]
        c.edi = Pop(c);  // 00749FDD pop edi
        c.esi = Pop(c);  // 00749FDE pop esi
        c.ebp = Pop(c);  // 00749FDF pop ebp
        W32(c.fs_base, c.ecx);  // 00749FE0 mov fs:[0x00000000], ecx
        c.ebx = Pop(c);  // 00749FE7 pop ebx
        c.esp = c.esp + 0x58u;  // 00749FE8 add esp, 0x58
        return Ret(c);  // 00749FEB ret
    }
    c.edx = R32(0x922030u);  // 00749FEC mov edx, [0x00922030]
    LoadSS(c, 0, R32(0x83EB20u));  // 00749FF2 movss xmm0, dword ptr [0x0083EB20]
    W32(c.edx + 0x950u, c.xmm[0].u[0]);  // 00749FFA movss [edx+0x950], xmm0
loc_0074A002:
    Push(c, c.ebp);  // 0074A002 push ebp
    CallAt(c, R32(0x92222Cu), 0x0074A009);  // 0074A003 call [0x0092222C]
    c.esi = c.eax;  // 0074A009 mov esi, eax
    c.eax = R32(c.esp + 0x38u);  // 0074A00B mov eax, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 0074A00F add esp, 0x04
    if (c.esi >= c.eax) {  // 0074A014 jb 0x0074A027
        c.ecx = c.esi + 0x4u;  // 0074A016 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0074A019 push ecx
        c.edx = c.esi + 0x1u;  // 0074A01A lea edx, [esi+0x01]
        Push(c, c.edx);  // 0074A01D push edx
        c.ecx = c.esp + 0x34u;  // 0074A01E lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x0074A027);  // 0074A022 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x2Cu);  // 0074A027 mov eax, [esp+0x2C]
    c.edi = c.esi * 4;  // 0074A02B lea edi, [esi*4]
    c.ecx = R32(c.eax + c.edi * 1);  // 0074A032 mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 0074A035 add eax, edi
    Push(c, c.ecx);  // 0074A037 push ecx
    CallAt(c, R32(0x922214u), 0x0074A03E);  // 0074A038 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0074A03E add esp, 0x04
    if (c.eax == 0) goto loc_0074A2E8;  // 0074A043 jz 0x0074A2E8
    c.edx = R32(0x922030u);  // 0074A049 mov edx, [0x00922030]
    if (uint32_t(R8(c.edx + 0x99Au)) == (c.ebx & 0xFF)) {  // 0074A055 jnz 0x0074A0B6
        Push(c, 0x81EAA4u);  // 0074A057 push 0x81EAA4
        c.ecx = c.esp + 0x14u;  // 0074A05C lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x0074A065);  // 0074A060 call 0x0011EB50
        ua = c.esi; ub = R32(c.esp + 0x34u);
        W8(c.esp + 0x64u, uint8_t(0x3u));  // 0074A069 mov byte ptr [esp+0x64], 0x03
        if (ua >= ub) {  // 0074A06E jb 0x0074A081
            c.ecx = c.esi + 0x4u;  // 0074A070 lea ecx, [esi+0x04]
            Push(c, c.ecx);  // 0074A073 push ecx
            c.edx = c.esi + 0x1u;  // 0074A074 lea edx, [esi+0x01]
            Push(c, c.edx);  // 0074A077 push edx
            c.ecx = c.esp + 0x34u;  // 0074A078 lea ecx, [esp+0x34]
            CallAt(c, 0x00015A90, 0x0074A081);  // 0074A07C call 0x00015A90
        }
        c.eax = R32(c.esp + 0x2Cu);  // 0074A081 mov eax, [esp+0x2C]
        Push(c, c.ebx);  // 0074A085 push ebx
        Push(c, c.ebx);  // 0074A086 push ebx
        c.eax = c.eax + c.edi;  // 0074A087 add eax, edi
        c.eax = R32(c.eax);  // 0074A089 mov eax, [eax]
        Push(c, c.ebx);  // 0074A08B push ebx
        c.ecx = c.esp + 0x1Cu;  // 0074A08C lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0074A090 push ecx
        Push(c, c.eax);  // 0074A091 push eax
        CallAt(c, R32(0x9221DCu), 0x0074A098);  // 0074A092 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 0074A098 add esp, 0x14
        c.ecx = c.esp + 0x10u;  // 0074A09B lea ecx, [esp+0x10]
        W8(c.esp + 0x64u, uint8_t(0x2u));  // 0074A09F mov byte ptr [esp+0x64], 0x02
        CallAt(c, 0x0011D640, 0x0074A0A9);  // 0074A0A4 call 0x0011D640
        Push(c, 0x3F666666u);  // 0074A0A9 push 0x3F666666
        CallAt(c, 0x0011E4F0, 0x0074A0B3);  // 0074A0AE call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0074A0B3 add esp, 0x04
    }
    Push(c, 0x7F50F0u);  // 0074A0B6 push 0x7F50F0
    c.ecx = c.esp + 0x18u;  // 0074A0BB lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0074A0C4);  // 0074A0BF call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x34u);
    W8(c.esp + 0x64u, uint8_t(0x4u));  // 0074A0C8 mov byte ptr [esp+0x64], 0x04
    if (ua >= ub) {  // 0074A0CD jb 0x0074A0E0
        c.eax = c.esi + 0x4u;  // 0074A0CF lea eax, [esi+0x04]
        Push(c, c.eax);  // 0074A0D2 push eax
        c.ecx = c.esi + 0x1u;  // 0074A0D3 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0074A0D6 push ecx
        c.ecx = c.esp + 0x34u;  // 0074A0D7 lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x0074A0E0);  // 0074A0DB call 0x00015A90
    }
    c.edx = R32(c.esp + 0x2Cu);  // 0074A0E0 mov edx, [esp+0x2C]
    Push(c, c.ebx);  // 0074A0E4 push ebx
    Push(c, c.ebx);  // 0074A0E5 push ebx
    c.eax = c.edi + c.edx * 1;  // 0074A0E6 lea eax, [edi+edx*1]
    c.eax = R32(c.eax);  // 0074A0E9 mov eax, [eax]
    Push(c, c.ebx);  // 0074A0EB push ebx
    c.ecx = c.esp + 0x20u;  // 0074A0EC lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0074A0F0 push ecx
    Push(c, c.eax);  // 0074A0F1 push eax
    CallAt(c, R32(0x9221DCu), 0x0074A0F8);  // 0074A0F2 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0074A0F8 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0074A0FB lea ecx, [esp+0x14]
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 0074A0FF mov byte ptr [esp+0x64], 0x02
    CallAt(c, 0x0011D640, 0x0074A109);  // 0074A104 call 0x0011D640
    c.edx = R32(0x922030u);  // 0074A109 mov edx, [0x00922030]
    ua = c.esi; ub = R32(c.esp + 0x34u);
    LoadSS(c, 0, R32(c.edx + 0x97Cu));  // 0074A113 movss xmm0, dword ptr [edx+0x97C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0074A11B movss [esp+0x20], xmm0
    if (ua < ub) {  // 0074A121 jnb 0x0074A12B
        c.eax = R32(c.esp + 0x2Cu);  // 0074A123 mov eax, [esp+0x2C]
        c.eax = c.eax + c.edi;  // 0074A127 add eax, edi
        goto loc_0074A141;  // 0074A129 jmp 0x0074A141
    }
    c.ecx = c.esi + 0x4u;  // 0074A12B lea ecx, [esi+0x04]
    Push(c, c.ecx);  // 0074A12E push ecx
    c.esi = c.esi + 1u;  // 0074A12F inc esi
    Push(c, c.esi);  // 0074A130 push esi
    c.ecx = c.esp + 0x34u;  // 0074A131 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x0074A13A);  // 0074A135 call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 0074A13A mov edx, [esp+0x2C]
    c.eax = c.edi + c.edx * 1;  // 0074A13E lea eax, [edi+edx*1]
loc_0074A141:
    c.eax = R32(c.eax);  // 0074A141 mov eax, [eax]
    Push(c, c.eax);  // 0074A143 push eax
    c.ecx = c.esp + 0x54u;  // 0074A144 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 0074A148 push ecx
    CallAt(c, R32(0x922B20u), 0x0074A14F);  // 0074A149 call [0x00922B20]
    c.edx = R32(c.eax);  // 0074A14F mov edx, [eax]
    W32(c.esp + 0x4Cu, c.edx);  // 0074A151 mov [esp+0x4C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0074A155 mov ecx, [eax+0x04]
    W32(c.esp + 0x50u, c.ecx);  // 0074A158 mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x8u);  // 0074A15C mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x28u);  // 0074A15F mov eax, [esp+0x28]
    Push(c, c.eax);  // 0074A163 push eax
    c.ecx = c.esp + 0x50u;  // 0074A164 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0074A168 push ecx
    Push(c, 0x40400000u);  // 0074A169 push 0x40400000
    Push(c, 0x3F0CCCCDu);  // 0074A16E push 0x3F0CCCCD
    W32(c.esp + 0x64u, c.edx);  // 0074A173 mov [esp+0x64], edx
    CallAt(c, R32(0x922444u), 0x0074A17D);  // 0074A177 call [0x00922444]
    c.eax = R32(0x922030u);  // 0074A17D mov eax, [0x00922030]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x99Au)));  // 0074A182 mov cl, byte ptr [eax+0x99A]
    c.esp = c.esp + 0x18u;  // 0074A188 add esp, 0x18
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_0074A2ED;  // 0074A18D jz 0x0074A2ED
    Push(c, c.ebx);  // 0074A193 push ebx
    c.edx = c.esp + 0x3Cu;  // 0074A194 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0074A198 push edx
    c.ecx = 0x2D36ED4Eu;  // 0074A199 mov ecx, 0x2D36ED4E
    Push(c, c.ecx);  // 0074A19E push ecx
    c.eax = c.eax + 0x95Cu;  // 0074A19F add eax, 0x95C
    Push(c, c.eax);  // 0074A1A4 push eax
    CallAt(c, 0x0011F5D0, 0x0074A1AA);  // 0074A1A5 call 0x0011F5D0
    c.eax = R32(c.esp + 0x50u);  // 0074A1AA mov eax, [esp+0x50]
    c.ecx = 0u;  // 0074A1AE xor ecx, ecx
    c.esp = c.esp + 0x10u;  // 0074A1B0 add esp, 0x10
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 0074A1B5 setnle cl
    c.edi = c.eax;  // 0074A1B8 mov edi, eax
    if (c.ecx == c.ebx) goto loc_0074A2E8;  // 0074A1BC jz 0x0074A2E8
    Push(c, c.eax);  // 0074A1C2 push eax
    CallAt(c, R32(0x92222Cu), 0x0074A1C9);  // 0074A1C3 call [0x0092222C]
    c.esi = c.eax;  // 0074A1C9 mov esi, eax
    c.eax = R32(c.esp + 0x44u);  // 0074A1CB mov eax, [esp+0x44]
    c.esp = c.esp + 0x4u;  // 0074A1CF add esp, 0x04
    if (c.esi >= c.eax) {  // 0074A1D4 jb 0x0074A1E7
        c.ecx = c.esi + 0x4u;  // 0074A1D6 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0074A1D9 push ecx
        c.edx = c.esi + 0x1u;  // 0074A1DA lea edx, [esi+0x01]
        Push(c, c.edx);  // 0074A1DD push edx
        c.ecx = c.esp + 0x40u;  // 0074A1DE lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x0074A1E7);  // 0074A1E2 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x38u);  // 0074A1E7 mov eax, [esp+0x38]
    c.ecx = R32(c.eax + c.esi * 4);  // 0074A1EB mov ecx, [eax+esi*4]
    c.eax = c.eax + c.esi * 4;  // 0074A1EE lea eax, [eax+esi*4]
    Push(c, c.ecx);  // 0074A1F1 push ecx
    CallAt(c, R32(0x922214u), 0x0074A1F8);  // 0074A1F2 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0074A1F8 add esp, 0x04
    if (c.eax != 0) {  // 0074A1FD jz 0x0074A252
        Push(c, 0x7F6134u);  // 0074A1FF push 0x7F6134
        c.ecx = c.esp + 0x1Cu;  // 0074A204 lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x0074A20D);  // 0074A208 call 0x0011EB50
        ua = c.esi; ub = R32(c.esp + 0x40u);
        W8(c.esp + 0x64u, uint8_t(0x5u));  // 0074A211 mov byte ptr [esp+0x64], 0x05
        if (ua >= ub) {  // 0074A216 jb 0x0074A229
            c.eax = c.esi + 0x4u;  // 0074A218 lea eax, [esi+0x04]
            Push(c, c.eax);  // 0074A21B push eax
            c.ecx = c.esi + 0x1u;  // 0074A21C lea ecx, [esi+0x01]
            Push(c, c.ecx);  // 0074A21F push ecx
            c.ecx = c.esp + 0x40u;  // 0074A220 lea ecx, [esp+0x40]
            CallAt(c, 0x00015A90, 0x0074A229);  // 0074A224 call 0x00015A90
        }
        c.edx = R32(c.esp + 0x38u);  // 0074A229 mov edx, [esp+0x38]
        Push(c, c.ebx);  // 0074A22D push ebx
        Push(c, c.ebx);  // 0074A22E push ebx
        c.eax = c.edx + c.esi * 4;  // 0074A22F lea eax, [edx+esi*4]
        c.eax = R32(c.eax);  // 0074A232 mov eax, [eax]
        Push(c, c.ebx);  // 0074A234 push ebx
        c.ecx = c.esp + 0x24u;  // 0074A235 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 0074A239 push ecx
        Push(c, c.eax);  // 0074A23A push eax
        CallAt(c, R32(0x9221DCu), 0x0074A241);  // 0074A23B call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 0074A241 add esp, 0x14
        c.ecx = c.esp + 0x18u;  // 0074A244 lea ecx, [esp+0x18]
        W8(c.esp + 0x64u, uint8_t(0x2u));  // 0074A248 mov byte ptr [esp+0x64], 0x02
        CallAt(c, 0x0011D640, 0x0074A252);  // 0074A24D call 0x0011D640
    }
    c.eax = R32(c.esp + 0x40u);  // 0074A252 mov eax, [esp+0x40]
    c.esi = c.esi + 1u;  // 0074A256 inc esi
    if (int32_t(c.esi) >= int32_t(c.edi)) c.esi = c.ebx;  // 0074A257 cmp esi, edi / 0074A259 cmovnl esi, ebx
    if (c.esi >= c.eax) {  // 0074A25E jb 0x0074A271
        c.eax = c.esi + 0x4u;  // 0074A260 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0074A263 push eax
        c.ecx = c.esi + 0x1u;  // 0074A264 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0074A267 push ecx
        c.ecx = c.esp + 0x40u;  // 0074A268 lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x0074A271);  // 0074A26C call 0x00015A90
    }
    c.edx = R32(c.esp + 0x38u);  // 0074A271 mov edx, [esp+0x38]
    c.edi = c.esi * 4;  // 0074A275 lea edi, [esi*4]
    c.eax = c.edi + c.edx * 1;  // 0074A27C lea eax, [edi+edx*1]
    c.eax = R32(c.eax);  // 0074A27F mov eax, [eax]
    Push(c, c.eax);  // 0074A281 push eax
    CallAt(c, R32(0x922214u), 0x0074A288);  // 0074A282 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0074A288 add esp, 0x04
    if (c.eax == 0) goto loc_0074A2E8;  // 0074A28D jz 0x0074A2E8
    Push(c, 0x7F6134u);  // 0074A28F push 0x7F6134
    c.ecx = c.esp + 0x20u;  // 0074A294 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0074A29D);  // 0074A298 call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x40u);
    W8(c.esp + 0x64u, uint8_t(0x6u));  // 0074A2A1 mov byte ptr [esp+0x64], 0x06
    if (ua < ub) {  // 0074A2A6 jnb 0x0074A2B1
        c.ecx = R32(c.esp + 0x38u);  // 0074A2A8 mov ecx, [esp+0x38]
        c.eax = c.edi + c.ecx * 1;  // 0074A2AC lea eax, [edi+ecx*1]
        goto loc_0074A2C6;  // 0074A2AF jmp 0x0074A2C6
    }
    c.edx = c.esi + 0x4u;  // 0074A2B1 lea edx, [esi+0x04]
    Push(c, c.edx);  // 0074A2B4 push edx
    c.esi = c.esi + 1u;  // 0074A2B5 inc esi
    Push(c, c.esi);  // 0074A2B6 push esi
    c.ecx = c.esp + 0x40u;  // 0074A2B7 lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x0074A2C0);  // 0074A2BB call 0x00015A90
    c.eax = R32(c.esp + 0x38u);  // 0074A2C0 mov eax, [esp+0x38]
    c.eax = c.eax + c.edi;  // 0074A2C4 add eax, edi
loc_0074A2C6:
    c.eax = R32(c.eax);  // 0074A2C6 mov eax, [eax]
    Push(c, c.ebx);  // 0074A2C8 push ebx
    Push(c, c.ebx);  // 0074A2C9 push ebx
    Push(c, c.ebx);  // 0074A2CA push ebx
    c.ecx = c.esp + 0x28u;  // 0074A2CB lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0074A2CF push ecx
    Push(c, c.eax);  // 0074A2D0 push eax
    CallAt(c, R32(0x9221DCu), 0x0074A2D7);  // 0074A2D1 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0074A2D7 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0074A2DA lea ecx, [esp+0x1C]
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 0074A2DE mov byte ptr [esp+0x64], 0x02
    CallAt(c, 0x0011D640, 0x0074A2E8);  // 0074A2E3 call 0x0011D640
loc_0074A2E8:
    c.eax = R32(0x922030u);  // 0074A2E8 mov eax, [0x00922030]
loc_0074A2ED:
    c.edx = R32(c.eax + 0x888u);  // 0074A2ED mov edx, [eax+0x888]
    c.eax = R32(c.eax + 0x99Cu);  // 0074A2F3 mov eax, [eax+0x99C]
    c.ecx = c.edx;  // 0074A2F9 mov ecx, edx
    W32(c.esp + 0x24u, c.edx);  // 0074A2FB mov [esp+0x24], edx
    Push(c, c.ecx);  // 0074A2FF push ecx
    c.edx = c.eax;  // 0074A300 mov edx, eax
    Push(c, c.edx);  // 0074A302 push edx
    W32(c.esp + 0x30u, c.eax);  // 0074A303 mov [esp+0x30], eax
    CallAt(c, R32(0x922238u), 0x0074A30D);  // 0074A307 call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 0074A30D fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 0074A311 add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x0074A319);  // 0074A314 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0074A319 add esp, 0x04
    goto loc_0074A002;  // 0074A31C jmp 0x0074A002
}

// BroLvl_eilendorf_Trench3Germans (0074BB50): calls Scr_WaitTill, Scr_Wait, Scr_GetEntArray ("trench3a_germans"), DynArray_Resize (2 times), the script interface's GScr_ForceSpawn, DynArray_PushBack, the script interface's GScr_GetEntArray ("trench3_start"), Scr_GetEntArray ("friendly_wave"), DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, DynArray_PushBack, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, Scr_Wait, DynArray_Resize (2 times), Scr_HashName ("stop magic bullet shield"), the script interface's Scr_QueueNotify, Scr_WaitTill, BroLvl_eilendorf_SpawnGroupByTargetname ("trench3b_germans"), Scr_Free (2 times) (notify hashes 0xFFFFFFFF, 0x3DCCCCCD, 0x3F000000); sets to 1 the bytes +0x38, +0x38, +0x38, +0x38 of an object it holds (the level object for a notify); threads of BroScr_MagicBulletShieldDefault; in an SEH frame, its script strings released
void BroLvl_eilendorf_Trench3Germans(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0074BB50 push 0xFFFFFFFF
    Push(c, 0x3666DCu);  // 0074BB52 push 0x3666DC
    c.eax = R32(c.fs_base);  // 0074BB57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0074BB5D push eax
    W32(c.fs_base, c.esp);  // 0074BB5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 0074BB65 sub esp, 0x20
    Push(c, c.ebx);  // 0074BB68 push ebx
    Push(c, c.ebp);  // 0074BB69 push ebp
    c.ebx = 0u;  // 0074BB6A xor ebx, ebx
    Push(c, c.esi);  // 0074BB6C push esi
    Push(c, c.edi);  // 0074BB6D push edi
    W32(c.esp + 0x18u, c.ebx);  // 0074BB6E mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 0074BB72 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 0074BB76 mov [esp+0x20], ebx
    W32(c.esp + 0x38u, c.ebx);  // 0074BB7A mov [esp+0x38], ebx
    W32(c.esp + 0x24u, c.ebx);  // 0074BB7E mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 0074BB82 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 0074BB86 mov [esp+0x2C], ebx
    c.eax = R32(0x922030u);  // 0074BB8A mov eax, [0x00922030]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 0074BB91 mov byte ptr [esp+0x38], 0x01
    if (ua != ub) {  // 0074BB96 jz 0x0074BB9D
        c.ecx = c.eax + 0x4u;  // 0074BB98 lea ecx, [eax+0x04]
        goto loc_0074BB9F;  // 0074BB9B jmp 0x0074BB9F
    }
    c.ecx = 0u;  // 0074BB9D xor ecx, ecx
loc_0074BB9F:
    c.eax = 0xA6158348u;  // 0074BB9F mov eax, 0xA6158348
    Push(c, c.eax);  // 0074BBA4 push eax
    Push(c, c.ecx);  // 0074BBA5 push ecx
    c.ecx = R32(c.ecx);  // 0074BBA6 mov ecx, [ecx]
    c.eax = c.esp;  // 0074BBA8 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0074BBAA mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0074BBAE mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0074BBB5);  // 0074BBB0 call 0x0011E570
    Push(c, 0x3DCCCCCDu);  // 0074BBB5 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0074BBBF);  // 0074BBBA call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0074BBBF add esp, 0x0C
    Push(c, 0x81F0ECu);  // 0074BBC2 push 0x81F0EC
    c.ecx = c.esp + 0x14u;  // 0074BBC7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074BBD0);  // 0074BBCB call 0x0011EB50
    Push(c, c.ebx);  // 0074BBD0 push ebx
    c.edx = c.esp + 0x1Cu;  // 0074BBD1 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0074BBD5 push edx
    c.eax = 0x2D36ED4Eu;  // 0074BBD6 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0074BBDB push eax
    c.eax = c.esp + 0x1Cu;  // 0074BBDC lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0074BBE0 push eax
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 0074BBE1 mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011F5D0, 0x0074BBEB);  // 0074BBE6 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0074BBEB add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0074BBEE lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 0074BBF2 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D640, 0x0074BBFC);  // 0074BBF7 call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 0074BBFC mov eax, [esp+0x20]
    c.ecx = 0u;  // 0074BC00 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 0074BC04 setnle cl
    if (c.ecx == c.ebx) goto loc_0074BCB4;  // 0074BC09 jz 0x0074BCB4
    c.edi = 0u;  // 0074BC0F xor edi, edi
    c.esi = 0x1u;  // 0074BC11 mov esi, 0x01
loc_0074BC16:
    c.ebp = c.esi - 0x1u;  // 0074BC16 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 0074BC1B jnb 0x0074BC26
        c.ecx = R32(c.esp + 0x18u);  // 0074BC1D mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 0074BC21 lea eax, [edi+ecx*1]
        goto loc_0074BC3A;  // 0074BC24 jmp 0x0074BC3A
    }
    c.edx = c.esi + 0x3u;  // 0074BC26 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0074BC29 push edx
    Push(c, c.esi);  // 0074BC2A push esi
    c.ecx = c.esp + 0x20u;  // 0074BC2B lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0074BC34);  // 0074BC2F call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 0074BC34 mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 0074BC38 add eax, edi
loc_0074BC3A:
    c.ecx = R32(c.eax);  // 0074BC3A mov ecx, [eax]
    Push(c, c.ecx);  // 0074BC3C push ecx
    CallAt(c, R32(0x922214u), 0x0074BC43);  // 0074BC3D call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0074BC43 add esp, 0x04
    if (c.eax == 0) goto loc_0074BC98;  // 0074BC48 jz 0x0074BC98
    if (c.ebp < R32(c.esp + 0x20u)) {  // 0074BC4E jnb 0x0074BC59
        c.edx = R32(c.esp + 0x18u);  // 0074BC50 mov edx, [esp+0x18]
        c.eax = c.edi + c.edx * 1;  // 0074BC54 lea eax, [edi+edx*1]
        goto loc_0074BC6E;  // 0074BC57 jmp 0x0074BC6E
    }
    c.eax = c.esi + 0x3u;  // 0074BC59 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0074BC5C push eax
    Push(c, c.esi);  // 0074BC5D push esi
    c.ecx = c.esp + 0x20u;  // 0074BC5E lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0074BC67);  // 0074BC62 call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 0074BC67 mov ecx, [esp+0x18]
    c.eax = c.edi + c.ecx * 1;  // 0074BC6B lea eax, [edi+ecx*1]
loc_0074BC6E:
    c.eax = R32(c.eax);  // 0074BC6E mov eax, [eax]
    Push(c, c.ebx);  // 0074BC70 push ebx
    Push(c, c.eax);  // 0074BC71 push eax
    CallAt(c, R32(0x922520u), 0x0074BC78);  // 0074BC72 call [0x00922520]
    Push(c, c.eax);  // 0074BC78 push eax
    W32(c.esp + 0x1Cu, c.eax);  // 0074BC79 mov [esp+0x1C], eax
    CallAt(c, R32(0x922214u), 0x0074BC83);  // 0074BC7D call [0x00922214]
    c.esp = c.esp + 0xCu;  // 0074BC83 add esp, 0x0C
    if (c.eax == 0) goto loc_0074BC98;  // 0074BC88 jz 0x0074BC98
    c.edx = c.esp + 0x10u;  // 0074BC8A lea edx, [esp+0x10]
    Push(c, c.edx);  // 0074BC8E push edx
    c.ecx = c.esp + 0x28u;  // 0074BC8F lea ecx, [esp+0x28]
    CallAt(c, 0x00015B50, 0x0074BC98);  // 0074BC93 call 0x00015B50
loc_0074BC98:
    c.eax = R32(c.esp + 0x20u);  // 0074BC98 mov eax, [esp+0x20]
    c.esi = c.esi + 1u;  // 0074BC9C inc esi
    c.edx = 0u;  // 0074BC9D xor edx, edx
    c.ecx = c.esi - 0x1u;  // 0074BC9F lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 0074BCA2 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 0074BCA7 setl dl
    c.ecx = c.edx;  // 0074BCAA mov ecx, edx
    if (c.ecx != c.ebx) goto loc_0074BC16;  // 0074BCAE jnz 0x0074BC16
loc_0074BCB4:
    Push(c, 0x81E6C8u);  // 0074BCB4 push 0x81E6C8
    c.ecx = c.esp + 0x14u;  // 0074BCB9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074BCC2);  // 0074BCBD call 0x0011EB50
    Push(c, 0x1u);  // 0074BCC2 push 0x01
    Push(c, c.ebx);  // 0074BCC4 push ebx
    Push(c, c.ebx);  // 0074BCC5 push ebx
    c.eax = c.esp + 0x1Cu;  // 0074BCC6 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0074BCCA push 0xD786B4C
    Push(c, c.eax);  // 0074BCCF push eax
    W8(c.esp + 0x4Cu, uint8_t(0x3u));  // 0074BCD0 mov byte ptr [esp+0x4C], 0x03
    CallAt(c, R32(0x9221C4u), 0x0074BCDB);  // 0074BCD5 call [0x009221C4]
    c.esi = c.eax;  // 0074BCDB mov esi, eax
    c.esp = c.esp + 0x14u;  // 0074BCDD add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0074BCE0 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.esi);  // 0074BCE4 mov [esp+0x14], esi
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 0074BCE8 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D640, 0x0074BCF2);  // 0074BCED call 0x0011D640
    Push(c, c.esi);  // 0074BCF2 push esi
    CallAt(c, R32(0x922214u), 0x0074BCF9);  // 0074BCF3 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0074BCF9 add esp, 0x04
    if (c.eax == 0) goto loc_0074BF58;  // 0074BCFE jz 0x0074BF58
    Push(c, 0x81351Cu);  // 0074BD04 push 0x81351C
    c.ecx = c.esp + 0x14u;  // 0074BD09 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074BD12);  // 0074BD0D call 0x0011EB50
    Push(c, c.ebx);  // 0074BD12 push ebx
    c.ecx = c.esp + 0x1Cu;  // 0074BD13 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0074BD17 push ecx
    c.eax = 0x2D36ED4Eu;  // 0074BD18 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0074BD1D push eax
    c.edx = c.esp + 0x1Cu;  // 0074BD1E lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0074BD22 push edx
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 0074BD23 mov byte ptr [esp+0x48], 0x04
    CallAt(c, 0x0011F5D0, 0x0074BD2D);  // 0074BD28 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0074BD2D add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0074BD30 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 0074BD34 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D640, 0x0074BD3E);  // 0074BD39 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 0074BD3E mov ecx, [esp+0x20]
    c.eax = 0u;  // 0074BD42 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0074BD46 setnle al
    if (c.eax == c.ebx) goto loc_0074BE06;  // 0074BD4B jz 0x0074BE06
    c.edi = 0u;  // 0074BD51 xor edi, edi
    c.esi = 0x1u;  // 0074BD53 mov esi, 0x01
loc_0074BD58:
    c.ebp = c.esi - 0x1u;  // 0074BD58 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 0074BD5D jnb 0x0074BD67
        c.eax = R32(c.esp + 0x18u);  // 0074BD5F mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 0074BD63 add eax, edi
        goto loc_0074BD7C;  // 0074BD65 jmp 0x0074BD7C
    }
    c.ecx = c.esi + 0x3u;  // 0074BD67 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0074BD6A push ecx
    Push(c, c.esi);  // 0074BD6B push esi
    c.ecx = c.esp + 0x20u;  // 0074BD6C lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0074BD75);  // 0074BD70 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 0074BD75 mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 0074BD79 lea eax, [edi+edx*1]
loc_0074BD7C:
    c.eax = R32(c.eax);  // 0074BD7C mov eax, [eax]
    Push(c, c.eax);  // 0074BD7E push eax
    CallAt(c, R32(0x922214u), 0x0074BD85);  // 0074BD7F call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0074BD85 add esp, 0x04
    if (c.eax == 0) goto loc_0074BDEC;  // 0074BD8A jz 0x0074BDEC
    if (c.ebp < R32(c.esp + 0x20u)) {  // 0074BD90 jnb 0x0074BD9B
        c.ecx = R32(c.esp + 0x18u);  // 0074BD92 mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 0074BD96 lea eax, [edi+ecx*1]
        goto loc_0074BDAF;  // 0074BD99 jmp 0x0074BDAF
    }
    c.edx = c.esi + 0x3u;  // 0074BD9B lea edx, [esi+0x03]
    Push(c, c.edx);  // 0074BD9E push edx
    Push(c, c.esi);  // 0074BD9F push esi
    c.ecx = c.esp + 0x20u;  // 0074BDA0 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0074BDA9);  // 0074BDA4 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 0074BDA9 mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 0074BDAD add eax, edi
loc_0074BDAF:
    c.eax = R32(c.eax);  // 0074BDAF mov eax, [eax]
    Push(c, c.eax);  // 0074BDB1 push eax
    CallAt(c, R32(0x922210u), 0x0074BDB8);  // 0074BDB2 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0074BDB8 add esp, 0x04
    if (c.eax == 0) goto loc_0074BDEC;  // 0074BDBD jz 0x0074BDEC
    if (c.ebp < R32(c.esp + 0x20u)) {  // 0074BDC3 jnb 0x0074BDCE
        c.ecx = R32(c.esp + 0x18u);  // 0074BDC5 mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 0074BDC9 lea eax, [edi+ecx*1]
        goto loc_0074BDE2;  // 0074BDCC jmp 0x0074BDE2
    }
    c.edx = c.esi + 0x3u;  // 0074BDCE lea edx, [esi+0x03]
    Push(c, c.edx);  // 0074BDD1 push edx
    Push(c, c.esi);  // 0074BDD2 push esi
    c.ecx = c.esp + 0x20u;  // 0074BDD3 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0074BDDC);  // 0074BDD7 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 0074BDDC mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 0074BDE0 add eax, edi
loc_0074BDE2:
    Push(c, c.eax);  // 0074BDE2 push eax
    c.ecx = c.esp + 0x28u;  // 0074BDE3 lea ecx, [esp+0x28]
    CallAt(c, 0x00015B50, 0x0074BDEC);  // 0074BDE7 call 0x00015B50
loc_0074BDEC:
    c.ecx = R32(c.esp + 0x20u);  // 0074BDEC mov ecx, [esp+0x20]
    c.esi = c.esi + 1u;  // 0074BDF0 inc esi
    c.eax = 0u;  // 0074BDF1 xor eax, eax
    c.edi = c.edi + 0x4u;  // 0074BDF3 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 0074BDF6 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0074BDFB setl al
    if (c.eax != c.ebx) goto loc_0074BD58;  // 0074BE00 jnz 0x0074BD58
loc_0074BE06:
    c.edx = R32(c.esp + 0x2Cu);  // 0074BE06 mov edx, [esp+0x2C]
    c.eax = 0u;  // 0074BE0A xor eax, eax
    c.esi = 0u;  // 0074BE0C xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 0074BE10 setnle al
    if (c.eax == c.ebx) goto loc_0074BE87;  // 0074BE15 jz 0x0074BE87
    c.ebp = 0x1A95A0u;  // 0074BE17 mov ebp, 0x1A95A0
    c.esp = c.esp;  // 0074BE1C lea esp, [esp]
loc_0074BE20:
    if (c.esi < R32(c.esp + 0x2Cu)) {  // 0074BE24 jnb 0x0074BE2F
        c.eax = R32(c.esp + 0x24u);  // 0074BE26 mov eax, [esp+0x24]
        c.eax = c.eax + c.esi * 4;  // 0074BE2A lea eax, [eax+esi*4]
        goto loc_0074BE47;  // 0074BE2D jmp 0x0074BE47
    }
    c.eax = c.esi + 0x1u;  // 0074BE2F lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0074BE32 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0074BE35 push ecx
    Push(c, c.eax);  // 0074BE36 push eax
    c.ecx = c.esp + 0x2Cu;  // 0074BE37 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0074BE40);  // 0074BE3B call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 0074BE40 mov edx, [esp+0x24]
    c.eax = c.edx + c.esi * 4;  // 0074BE44 lea eax, [edx+esi*4]
loc_0074BE47:
    c.edi = R32(c.eax);  // 0074BE47 mov edi, [eax]
    Push(c, 0xCu);  // 0074BE49 push 0x0C
    CallAt(c, R32(0x922928u), 0x0074BE51);  // 0074BE4B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0074BE51 add esp, 0x04
    if (c.eax != c.ebx) {  // 0074BE56 jz 0x0074BE66
        W32(c.eax, 0x7F5BA0u);  // 0074BE58 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 0074BE5E mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.edi);  // 0074BE61 mov [eax+0x08], edi
        goto loc_0074BE68;  // 0074BE64 jmp 0x0074BE68
    }
    c.eax = 0u;  // 0074BE66 xor eax, eax
loc_0074BE68:
    Push(c, c.ebx);  // 0074BE68 push ebx
    Push(c, c.eax);  // 0074BE69 push eax
    Push(c, c.edi);  // 0074BE6A push edi
    Push(c, c.ebx);  // 0074BE6B push ebx
    Push(c, c.ebx);  // 0074BE6C push ebx
    Push(c, c.ebx);  // 0074BE6D push ebx
    CallAt(c, R32(0x92216Cu), 0x0074BE74);  // 0074BE6E call [0x0092216C]
    c.edx = R32(c.esp + 0x44u);  // 0074BE74 mov edx, [esp+0x44]
    c.esp = c.esp + 0x18u;  // 0074BE78 add esp, 0x18
    c.esi = c.esi + 1u;  // 0074BE7B inc esi
    c.eax = 0u;  // 0074BE7C xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 0074BE80 setl al
    if (c.eax != c.ebx) goto loc_0074BE20;  // 0074BE85 jnz 0x0074BE20
loc_0074BE87:
    c.eax = 0xE2A210CFu;  // 0074BE87 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0074BE8C push eax
    Push(c, c.ecx);  // 0074BE8D push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0074BE8E mov ecx, [esp+0x1C]
    c.eax = c.esp;  // 0074BE92 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0074BE94 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0074BE98 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0074BE9F);  // 0074BE9A call 0x0011E570
    Push(c, 0x3F000000u);  // 0074BE9F push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0074BEA9);  // 0074BEA4 call 0x0011E4F0
    c.edx = R32(c.esp + 0x38u);  // 0074BEA9 mov edx, [esp+0x38]
    c.eax = 0u;  // 0074BEAD xor eax, eax
    c.esp = c.esp + 0xCu;  // 0074BEAF add esp, 0x0C
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 0074BEB4 setnle al
    if (c.eax == c.ebx) goto loc_0074BF58;  // 0074BEB9 jz 0x0074BF58
    c.ebp = 0u;  // 0074BEBF xor ebp, ebp
    c.esi = 0x1u;  // 0074BEC1 mov esi, 0x01
loc_0074BEC6:
    c.eax = R32(c.esp + 0x2Cu);  // 0074BEC6 mov eax, [esp+0x2C]
    c.ebx = c.esi - 0x1u;  // 0074BECA lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 0074BECF jnb 0x0074BEDA
        c.edx = R32(c.esp + 0x24u);  // 0074BED1 mov edx, [esp+0x24]
        c.edi = c.edx + c.ebp * 1;  // 0074BED5 lea edi, [edx+ebp*1]
        goto loc_0074BEEF;  // 0074BED8 jmp 0x0074BEEF
    }
    c.eax = c.esi + 0x3u;  // 0074BEDA lea eax, [esi+0x03]
    Push(c, c.eax);  // 0074BEDD push eax
    Push(c, c.esi);  // 0074BEDE push esi
    c.ecx = c.esp + 0x2Cu;  // 0074BEDF lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0074BEE8);  // 0074BEE3 call 0x00015A90
    c.ecx = R32(c.esp + 0x24u);  // 0074BEE8 mov ecx, [esp+0x24]
    c.edi = c.ecx + c.ebp * 1;  // 0074BEEC lea edi, [ecx+ebp*1]
loc_0074BEEF:
    c.eax = c.edi;  // 0074BEEF mov eax, edi
    c.edx = R32(c.eax);  // 0074BEF1 mov edx, [eax]
    Push(c, c.edx);  // 0074BEF3 push edx
    CallAt(c, R32(0x922214u), 0x0074BEFA);  // 0074BEF4 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0074BEFA add esp, 0x04
    if (c.eax != 0) {  // 0074BEFF jz 0x0074BF3A
        if (c.ebx >= R32(c.esp + 0x2Cu)) {  // 0074BF05 jb 0x0074BF1C
            c.eax = c.esi + 0x3u;  // 0074BF07 lea eax, [esi+0x03]
            Push(c, c.eax);  // 0074BF0A push eax
            Push(c, c.esi);  // 0074BF0B push esi
            c.ecx = c.esp + 0x2Cu;  // 0074BF0C lea ecx, [esp+0x2C]
            CallAt(c, 0x00015A90, 0x0074BF15);  // 0074BF10 call 0x00015A90
            c.ecx = R32(c.esp + 0x24u);  // 0074BF15 mov ecx, [esp+0x24]
            c.edi = c.ecx + c.ebp * 1;  // 0074BF19 lea edi, [ecx+ebp*1]
        }
        c.edx = c.esp + 0x14u;  // 0074BF1C lea edx, [esp+0x14]
        Push(c, 0x7F64F4u);  // 0074BF20 push 0x7F64F4
        Push(c, c.edx);  // 0074BF25 push edx
        CallAt(c, 0x0011D890, 0x0074BF2B);  // 0074BF26 call 0x0011D890
        c.eax = R32(c.eax);  // 0074BF2B mov eax, [eax]
        c.edi = R32(c.edi);  // 0074BF2D mov edi, [edi]
        Push(c, c.eax);  // 0074BF2F push eax
        Push(c, c.edi);  // 0074BF30 push edi
        CallAt(c, R32(0x9221A4u), 0x0074BF37);  // 0074BF31 call [0x009221A4]
        c.esp = c.esp + 0x10u;  // 0074BF37 add esp, 0x10
    }
    c.edx = R32(c.esp + 0x2Cu);  // 0074BF3A mov edx, [esp+0x2C]
    c.esi = c.esi + 1u;  // 0074BF3E inc esi
    c.ecx = 0u;  // 0074BF3F xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 0074BF41 lea eax, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 0074BF44 add ebp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 0074BF49 setl cl
    c.eax = c.ecx;  // 0074BF4C mov eax, ecx
    if (c.eax != 0) goto loc_0074BEC6;  // 0074BF50 jnz 0x0074BEC6
    c.ebx = 0u;  // 0074BF56 xor ebx, ebx
loc_0074BF58:
    c.ecx = R32(0x922030u);  // 0074BF58 mov ecx, [0x00922030]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x8D0u)));  // 0074BF5E mov al, byte ptr [ecx+0x8D0]
    if ((c.eax & 0xFF) == 0) {  // 0074BF66 jnz 0x0074BF82
        c.edx = R32(c.ecx + 0x4u);  // 0074BF68 mov edx, [ecx+0x04]
        c.eax = 0xDD32B51Eu;  // 0074BF6B mov eax, 0xDD32B51E
        Push(c, c.eax);  // 0074BF70 push eax
        Push(c, c.ecx);  // 0074BF71 push ecx
        c.eax = c.esp;  // 0074BF72 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0074BF74 mov [esp+0x18], esp
        W32(c.eax, c.edx);  // 0074BF78 mov [eax], edx
        CallAt(c, 0x0011E570, 0x0074BF7F);  // 0074BF7A call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0074BF7F add esp, 0x08
    }
    Push(c, c.ecx);  // 0074BF82 push ecx
    W32(c.esp + 0x14u, c.esp);  // 0074BF83 mov [esp+0x14], esp
    c.eax = c.esp;  // 0074BF87 mov eax, esp
    Push(c, c.ecx);  // 0074BF89 push ecx
    c.ecx = c.esp;  // 0074BF8A mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0074BF8C mov [esp+0x18], esp
    Push(c, 0x81F0D8u);  // 0074BF90 push 0x81F0D8
    W8(c.eax, uint8_t(0x1u));  // 0074BF95 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0074BF9D);  // 0074BF98 call 0x0011EB50
    CallAt(c, 0x0074A5D0, 0x0074BFA2);  // 0074BF9D call 0x0074A5D0
    c.eax = R32(c.esp + 0x2Cu);  // 0074BFA2 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 0074BFA6 add esp, 0x08
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 0074BFAB mov byte ptr [esp+0x38], 0x00
    if (ua != ub) {  // 0074BFB0 jz 0x0074BFBB
        Push(c, c.eax);  // 0074BFB2 push eax
        CallAt(c, 0x002F5E10, 0x0074BFB8);  // 0074BFB3 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0074BFB8 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 0074BFBB mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0074BFC1 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != ub) {  // 0074BFC9 jz 0x0074BFD4
        Push(c, c.eax);  // 0074BFCB push eax
        CallAt(c, 0x002F5E10, 0x0074BFD1);  // 0074BFCC call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0074BFD1 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 0074BFD4 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 0074BFD8 pop edi
    c.esi = Pop(c);  // 0074BFD9 pop esi
    c.ebp = Pop(c);  // 0074BFDA pop ebp
    W32(c.fs_base, c.ecx);  // 0074BFDB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0074BFE2 pop ebx
    c.esp = c.esp + 0x2Cu;  // 0074BFE3 add esp, 0x2C
    return Ret(c);  // 0074BFE6 ret
}

// BroLvl_eilendorf_Flakvierling2 (0074C050): calls the script interface's GScr_GetEntArray ("post_fv1_branch"), Scr_WaitTill, the script interface's GScr_GetEntArray ("going_for_fv2"), Scr_WaitTill, BroLvl_eiledorf_DamageAliveInArray ("trench3a_germans"), BroLvl_eiledorf_DamageAliveInArray ("trench3b_germans"), the script interface's GScr_GetNode ("targetname", "pre_fv2_chain"), the script interface's GScr_SetGoalNode, the script interface's GScr_GetEntArray ("fv2_use_trig"), Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "post_fv1_chain1"), the script interface's GScr_SetGoalNode, the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("fv2_bomb"), the script interface's Ent_SetRefFlagEF, the script interface's GScr_PlaySound ("plant_bomb"), BroLvl_eiledorf_Wait_742AD0, the script interface's GScr_Delete, Scr_HashName ("killed_vierling2"), the script interface's Scr_QueueNotify, BroLvl_eilendorf_SetTargetnamesFromOrigins ("fv2_response"), BroLvl_eiledorf_FlakvierlingExplode_Wait_7478E0, the script interface's Ent_Set29C, the script interface's GScr_GetEntArray ("fv2_hurt"), the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_SetOrigin (notify hash 0xFFFFFFFF); sets to 1 the bytes +0x54, +0x83D, +0x897, +0x9A0 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_eilendorf_Flakvierling2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0074C050 push 0xFFFFFFFF
    Push(c, 0x36673Eu);  // 0074C052 push 0x36673E
    c.eax = R32(c.fs_base);  // 0074C057 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0074C05D push eax
    W32(c.fs_base, c.esp);  // 0074C05E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 0074C065 sub esp, 0x30
    Push(c, c.ebx);  // 0074C068 push ebx
    c.ebx = 0u;  // 0074C069 xor ebx, ebx
    Push(c, c.esi);  // 0074C06B push esi
    W32(c.esp + 0x20u, c.ebx);  // 0074C06C mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 0074C070 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 0074C074 mov [esp+0x28], ebx
    Push(c, 0x81E740u);  // 0074C078 push 0x81E740
    c.ecx = c.esp + 0xCu;  // 0074C07D lea ecx, [esp+0x0C]
    W32(c.esp + 0x44u, c.ebx);  // 0074C081 mov [esp+0x44], ebx
    CallAt(c, 0x0011EB50, 0x0074C08A);  // 0074C085 call 0x0011EB50
    Push(c, 0x1u);  // 0074C08A push 0x01
    Push(c, c.ebx);  // 0074C08C push ebx
    Push(c, c.ebx);  // 0074C08D push ebx
    c.eax = c.esp + 0x14u;  // 0074C08E lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0074C092 push 0xD786B4C
    Push(c, c.eax);  // 0074C097 push eax
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 0074C098 mov byte ptr [esp+0x54], 0x01
    CallAt(c, R32(0x9221C4u), 0x0074C0A3);  // 0074C09D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0074C0A3 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0074C0A6 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0074C0AA mov esi, eax
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0074C0AC mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x0074C0B5);  // 0074C0B0 call 0x0011D640
    Push(c, c.esi);  // 0074C0B5 push esi
    CallAt(c, R32(0x922214u), 0x0074C0BC);  // 0074C0B6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0074C0BC add esp, 0x04
    if (c.eax != 0) {  // 0074C0C1 jz 0x0074C0DA
        c.eax = 0xE2A210CFu;  // 0074C0C3 mov eax, 0xE2A210CF
        Push(c, c.eax);  // 0074C0C8 push eax
        Push(c, c.ecx);  // 0074C0C9 push ecx
        c.eax = c.esp;  // 0074C0CA mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0074C0CC mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 0074C0D0 mov [eax], esi
        CallAt(c, 0x0011E570, 0x0074C0D7);  // 0074C0D2 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0074C0D7 add esp, 0x08
    }
    c.ecx = R32(0x922030u);  // 0074C0DA mov ecx, [0x00922030]
    W8(c.ecx + 0x83Du, uint8_t(0x1u));  // 0074C0E0 mov byte ptr [ecx+0x83D], 0x01
    c.edx = R32(0x922030u);  // 0074C0E7 mov edx, [0x00922030]
    Push(c, 0x81E730u);  // 0074C0ED push 0x81E730
    c.ecx = c.esp + 0xCu;  // 0074C0F2 lea ecx, [esp+0x0C]
    W8(c.edx + 0x897u, uint8_t(0x1u));  // 0074C0F6 mov byte ptr [edx+0x897], 0x01
    CallAt(c, 0x0011EB50, 0x0074C102);  // 0074C0FD call 0x0011EB50
    Push(c, 0x1u);  // 0074C102 push 0x01
    Push(c, c.ebx);  // 0074C104 push ebx
    Push(c, c.ebx);  // 0074C105 push ebx
    c.eax = c.esp + 0x14u;  // 0074C106 lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0074C10A push 0xD786B4C
    Push(c, c.eax);  // 0074C10F push eax
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 0074C110 mov byte ptr [esp+0x54], 0x02
    CallAt(c, R32(0x9221C4u), 0x0074C11B);  // 0074C115 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0074C11B add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0074C11E lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0074C122 mov esi, eax
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0074C124 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x0074C12D);  // 0074C128 call 0x0011D640
    Push(c, c.esi);  // 0074C12D push esi
    CallAt(c, R32(0x922214u), 0x0074C134);  // 0074C12E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0074C134 add esp, 0x04
    if (c.eax != 0) {  // 0074C139 jz 0x0074C152
        c.eax = 0xE2A210CFu;  // 0074C13B mov eax, 0xE2A210CF
        Push(c, c.eax);  // 0074C140 push eax
        Push(c, c.ecx);  // 0074C141 push ecx
        c.eax = c.esp;  // 0074C142 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0074C144 mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 0074C148 mov [eax], esi
        CallAt(c, 0x0011E570, 0x0074C14F);  // 0074C14A call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0074C14F add esp, 0x08
    }
    Push(c, c.ecx);  // 0074C152 push ecx
    c.ecx = c.esp;  // 0074C153 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0074C155 mov [esp+0x14], esp
    Push(c, 0x81F0ECu);  // 0074C159 push 0x81F0EC
    CallAt(c, 0x0011EB50, 0x0074C163);  // 0074C15E call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x0074C168);  // 0074C163 call 0x00749AE0
    c.ecx = c.esp;  // 0074C168 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0074C16A mov [esp+0x14], esp
    Push(c, 0x81F0D8u);  // 0074C16E push 0x81F0D8
    CallAt(c, 0x0011EB50, 0x0074C178);  // 0074C173 call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x0074C17D);  // 0074C178 call 0x00749AE0
    c.esp = c.esp + 0x4u;  // 0074C17D add esp, 0x04
    Push(c, 0x82DDA8u);  // 0074C180 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0074C185 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074C18E);  // 0074C189 call 0x0011EB50
    Push(c, 0x81F194u);  // 0074C18E push 0x81F194
    c.ecx = c.esp + 0x10u;  // 0074C193 lea ecx, [esp+0x10]
    W8(c.esp + 0x44u, uint8_t(0x3u));  // 0074C197 mov byte ptr [esp+0x44], 0x03
    CallAt(c, 0x0011EB50, 0x0074C1A1);  // 0074C19C call 0x0011EB50
    Push(c, c.ebx);  // 0074C1A1 push ebx
    Push(c, c.ebx);  // 0074C1A2 push ebx
    c.ecx = c.esp + 0x18u;  // 0074C1A3 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0074C1A7 push ecx
    c.edx = c.esp + 0x18u;  // 0074C1A8 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0074C1AC push edx
    W8(c.esp + 0x50u, uint8_t(0x4u));  // 0074C1AD mov byte ptr [esp+0x50], 0x04
    CallAt(c, R32(0x9221CCu), 0x0074C1B8);  // 0074C1B2 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0074C1B8 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x8u, c.eax);  // 0074C1BE mov [esp+0x08], eax
    if (ua == ub) {  // 0074C1C2 jnz 0x0074C1C8
        W32(c.esp + 0x8u, c.ebx);  // 0074C1C4 mov [esp+0x08], ebx
    }
    c.ecx = R32(0x922044u);  // 0074C1C8 mov ecx, [0x00922044]
    c.eax = c.esp + 0x8u;  // 0074C1CE lea eax, [esp+0x08]
    Push(c, c.eax);  // 0074C1D2 push eax
    Push(c, c.ecx);  // 0074C1D3 push ecx
    CallAt(c, R32(0x922618u), 0x0074C1DA);  // 0074C1D4 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 0074C1DA add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0074C1DD lea ecx, [esp+0x0C]
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 0074C1E1 mov byte ptr [esp+0x40], 0x03
    CallAt(c, 0x0011D640, 0x0074C1EB);  // 0074C1E6 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0074C1EB lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0074C1EF mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x0074C1F8);  // 0074C1F3 call 0x0011D640
    Push(c, 0x81F184u);  // 0074C1F8 push 0x81F184
    c.ecx = c.esp + 0x14u;  // 0074C1FD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074C206);  // 0074C201 call 0x0011EB50
    Push(c, c.ebx);  // 0074C206 push ebx
    Push(c, c.ebx);  // 0074C207 push ebx
    Push(c, c.ebx);  // 0074C208 push ebx
    c.edx = c.esp + 0x1Cu;  // 0074C209 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0074C20D push 0xD786B4C
    Push(c, c.edx);  // 0074C212 push edx
    W8(c.esp + 0x54u, uint8_t(0x5u));  // 0074C213 mov byte ptr [esp+0x54], 0x05
    CallAt(c, R32(0x9221C4u), 0x0074C21E);  // 0074C218 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0074C21E add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0074C221 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0074C225 mov esi, eax
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0074C227 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x0074C230);  // 0074C22B call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0074C230 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0074C235 push eax
    Push(c, c.ecx);  // 0074C236 push ecx
    c.eax = c.esp;  // 0074C237 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0074C239 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 0074C23D mov [eax], esi
    CallAt(c, 0x0011E570, 0x0074C244);  // 0074C23F call 0x0011E570
    c.eax = R32(0x922030u);  // 0074C244 mov eax, [0x00922030]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x962u)));  // 0074C249 mov cl, byte ptr [eax+0x962]
    c.esp = c.esp + 0x8u;  // 0074C24F add esp, 0x08
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) {  // 0074C254 jnz 0x0074C2CE
        Push(c, 0x82DDA8u);  // 0074C256 push 0x82DDA8
        c.ecx = c.esp + 0xCu;  // 0074C25B lea ecx, [esp+0x0C]
        CallAt(c, 0x0011EB50, 0x0074C264);  // 0074C25F call 0x0011EB50
        Push(c, 0x81F174u);  // 0074C264 push 0x81F174
        c.ecx = c.esp + 0x10u;  // 0074C269 lea ecx, [esp+0x10]
        W8(c.esp + 0x44u, uint8_t(0x6u));  // 0074C26D mov byte ptr [esp+0x44], 0x06
        CallAt(c, 0x0011EB50, 0x0074C277);  // 0074C272 call 0x0011EB50
        Push(c, c.ebx);  // 0074C277 push ebx
        Push(c, c.ebx);  // 0074C278 push ebx
        c.ecx = c.esp + 0x10u;  // 0074C279 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0074C27D push ecx
        c.edx = c.esp + 0x18u;  // 0074C27E lea edx, [esp+0x18]
        Push(c, c.edx);  // 0074C282 push edx
        W8(c.esp + 0x50u, uint8_t(0x7u));  // 0074C283 mov byte ptr [esp+0x50], 0x07
        CallAt(c, R32(0x9221CCu), 0x0074C28E);  // 0074C288 call [0x009221CC]
        c.esp = c.esp + 0x10u;  // 0074C28E add esp, 0x10
        ua = c.eax; ub = 0xFFFFFFFFu;
        W32(c.esp + 0x10u, c.eax);  // 0074C294 mov [esp+0x10], eax
        if (ua == ub) {  // 0074C298 jnz 0x0074C29E
            W32(c.esp + 0x10u, c.ebx);  // 0074C29A mov [esp+0x10], ebx
        }
        c.ecx = R32(0x922044u);  // 0074C29E mov ecx, [0x00922044]
        c.eax = c.esp + 0x10u;  // 0074C2A4 lea eax, [esp+0x10]
        Push(c, c.eax);  // 0074C2A8 push eax
        Push(c, c.ecx);  // 0074C2A9 push ecx
        CallAt(c, R32(0x922618u), 0x0074C2B0);  // 0074C2AA call [0x00922618]
        c.esp = c.esp + 0x8u;  // 0074C2B0 add esp, 0x08
        c.ecx = c.esp + 0xCu;  // 0074C2B3 lea ecx, [esp+0x0C]
        W8(c.esp + 0x40u, uint8_t(0x6u));  // 0074C2B7 mov byte ptr [esp+0x40], 0x06
        CallAt(c, 0x0011D640, 0x0074C2C1);  // 0074C2BC call 0x0011D640
        c.ecx = c.esp + 0x8u;  // 0074C2C1 lea ecx, [esp+0x08]
        W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0074C2C5 mov byte ptr [esp+0x40], bl
        CallAt(c, 0x0011D640, 0x0074C2CE);  // 0074C2C9 call 0x0011D640
    }
    Push(c, c.esi);  // 0074C2CE push esi
    CallAt(c, R32(0x922540u), 0x0074C2D5);  // 0074C2CF call [0x00922540]
    c.esp = c.esp + 0x4u;  // 0074C2D5 add esp, 0x04
    Push(c, 0x81F168u);  // 0074C2D8 push 0x81F168
    c.ecx = c.esp + 0x14u;  // 0074C2DD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074C2E6);  // 0074C2E1 call 0x0011EB50
    Push(c, c.ebx);  // 0074C2E6 push ebx
    Push(c, c.ebx);  // 0074C2E7 push ebx
    Push(c, c.ebx);  // 0074C2E8 push ebx
    c.edx = c.esp + 0x1Cu;  // 0074C2E9 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0074C2ED push 0xD786B4C
    Push(c, c.edx);  // 0074C2F2 push edx
    W8(c.esp + 0x54u, uint8_t(0x8u));  // 0074C2F3 mov byte ptr [esp+0x54], 0x08
    CallAt(c, R32(0x9221C4u), 0x0074C2FE);  // 0074C2F8 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0074C2FE add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0074C301 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0074C305 mov esi, eax
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0074C307 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x0074C310);  // 0074C30B call 0x0011D640
    Push(c, c.ebx);  // 0074C310 push ebx
    Push(c, c.esi);  // 0074C311 push esi
    CallAt(c, R32(0x922544u), 0x0074C318);  // 0074C312 call [0x00922544]
    c.esp = c.esp + 0x8u;  // 0074C318 add esp, 0x08
    Push(c, 0x7FFCB4u);  // 0074C31B push 0x7FFCB4
    c.ecx = c.esp + 0x14u;  // 0074C320 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074C329);  // 0074C324 call 0x0011EB50
    Push(c, c.ebx);  // 0074C329 push ebx
    Push(c, c.ebx);  // 0074C32A push ebx
    Push(c, c.ebx);  // 0074C32B push ebx
    c.eax = c.esp + 0x1Cu;  // 0074C32C lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0074C330 push eax
    Push(c, c.esi);  // 0074C331 push esi
    W8(c.esp + 0x54u, uint8_t(0x9u));  // 0074C332 mov byte ptr [esp+0x54], 0x09
    CallAt(c, R32(0x9221DCu), 0x0074C33D);  // 0074C337 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0074C33D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0074C340 lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0074C344 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x0074C34D);  // 0074C348 call 0x0011D640
    Push(c, c.ecx);  // 0074C34D push ecx
    c.eax = c.esp;  // 0074C34E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0074C350 mov [esp+0x14], esp
    W32(c.eax, 0x8u);  // 0074C354 mov dword ptr [eax], 0x08
    CallAt(c, 0x00742AD0, 0x0074C35F);  // 0074C35A call 0x00742AD0
    Push(c, c.esi);  // 0074C35F push esi
    CallAt(c, R32(0x922540u), 0x0074C366);  // 0074C360 call [0x00922540]
    c.ecx = R32(0x922030u);  // 0074C366 mov ecx, [0x00922030]
    W8(c.ecx + 0x9A0u, uint8_t(0x1u));  // 0074C36C mov byte ptr [ecx+0x9A0], 0x01
    c.eax = R32(0x922030u);  // 0074C373 mov eax, [0x00922030]
    c.esp = c.esp + 0x8u;  // 0074C378 add esp, 0x08
    if (c.eax != c.ebx) {  // 0074C37D jz 0x0074C384
        c.esi = c.eax + 0x4u;  // 0074C37F lea esi, [eax+0x04]
        goto loc_0074C386;  // 0074C382 jmp 0x0074C386
    }
    c.esi = 0u;  // 0074C384 xor esi, esi
loc_0074C386:
    c.edx = c.esp + 0x10u;  // 0074C386 lea edx, [esp+0x10]
    Push(c, 0x81F154u);  // 0074C38A push 0x81F154
    Push(c, c.edx);  // 0074C38F push edx
    CallAt(c, 0x0011D890, 0x0074C395);  // 0074C390 call 0x0011D890
    c.eax = R32(c.eax);  // 0074C395 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0074C397 mov ecx, [esi]
    Push(c, c.eax);  // 0074C399 push eax
    Push(c, c.ecx);  // 0074C39A push ecx
    CallAt(c, R32(0x9221A4u), 0x0074C3A1);  // 0074C39B call [0x009221A4]
    c.eax = R32(0x922030u);  // 0074C3A1 mov eax, [0x00922030]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x998u)));  // 0074C3A6 mov cl, byte ptr [eax+0x998]
    c.esp = c.esp + 0x10u;  // 0074C3AC add esp, 0x10
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) {  // 0074C3B1 jnz 0x0074C3CC
        Push(c, c.ecx);  // 0074C3B3 push ecx
        c.ecx = c.esp;  // 0074C3B4 mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 0074C3B6 mov [esp+0x14], esp
        Push(c, 0x81F144u);  // 0074C3BA push 0x81F144
        CallAt(c, 0x0011EB50, 0x0074C3C4);  // 0074C3BF call 0x0011EB50
        CallAt(c, 0x0074A790, 0x0074C3C9);  // 0074C3C4 call 0x0074A790
        c.esp = c.esp + 0x4u;  // 0074C3C9 add esp, 0x04
    }
    Push(c, c.ecx);  // 0074C3CC push ecx
    c.ecx = R32(0x922030u);  // 0074C3CD mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x844u);  // 0074C3D3 mov edx, [ecx+0x844]
    c.eax = c.esp;  // 0074C3D9 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0074C3DB mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0074C3DF mov [eax], edx
    CallAt(c, 0x007478E0, 0x0074C3E6);  // 0074C3E1 call 0x007478E0
    c.eax = R32(0x922030u);  // 0074C3E6 mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x844u);  // 0074C3EB mov eax, [eax+0x844]
    Push(c, c.ebx);  // 0074C3F1 push ebx
    Push(c, c.eax);  // 0074C3F2 push eax
    CallAt(c, R32(0x92255Cu), 0x0074C3F9);  // 0074C3F3 call [0x0092255C]
    c.esp = c.esp + 0xCu;  // 0074C3F9 add esp, 0x0C
    Push(c, 0x81F138u);  // 0074C3FC push 0x81F138
    c.ecx = c.esp + 0x14u;  // 0074C401 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074C40A);  // 0074C405 call 0x0011EB50
    Push(c, c.ebx);  // 0074C40A push ebx
    Push(c, c.ebx);  // 0074C40B push ebx
    Push(c, c.ebx);  // 0074C40C push ebx
    c.ecx = c.esp + 0x1Cu;  // 0074C40D lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0074C411 push 0xD786B4C
    Push(c, c.ecx);  // 0074C416 push ecx
    W8(c.esp + 0x54u, uint8_t(0xAu));  // 0074C417 mov byte ptr [esp+0x54], 0x0A
    CallAt(c, R32(0x9221C4u), 0x0074C422);  // 0074C41C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0074C422 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0074C425 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0074C429 mov esi, eax
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0074C42B mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x0074C434);  // 0074C42F call 0x0011D640
    c.edx = c.esp + 0x2Cu;  // 0074C434 lea edx, [esp+0x2C]
    Push(c, c.esi);  // 0074C438 push esi
    Push(c, c.edx);  // 0074C439 push edx
    CallAt(c, R32(0x922B20u), 0x0074C440);  // 0074C43A call [0x00922B20]
    c.ecx = R32(c.eax);  // 0074C440 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0074C442 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0074C445 mov eax, [eax+0x08]
    W32(c.esp + 0x1Cu, c.ecx);  // 0074C448 mov [esp+0x1C], ecx
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 0074C44C movss xmm2, dword ptr [esp+0x1C]
    Push(c, c.ecx);  // 0074C452 push ecx
    W32(c.esp + 0x24u, c.edx);  // 0074C453 mov [esp+0x24], edx
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 0074C457 movss xmm1, dword ptr [esp+0x24]
    W32(c.esp + 0x28u, c.eax);  // 0074C45D mov [esp+0x28], eax
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0074C461 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBE8u));  // 0074C467 addss xmm0, [0x0083EBE8]
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 0074C46F movss [esp+0x20], xmm2
    c.edx = R32(c.esp + 0x20u);  // 0074C475 mov edx, [esp+0x20]
    c.ecx = c.esp;  // 0074C479 mov ecx, esp
    W32(c.ecx, c.edx);  // 0074C47B mov [ecx], edx
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0074C47D movss [esp+0x24], xmm1
    c.eax = R32(c.esp + 0x24u);  // 0074C483 mov eax, [esp+0x24]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0074C487 movss [esp+0x28], xmm0
    c.edx = R32(c.esp + 0x28u);  // 0074C48D mov edx, [esp+0x28]
    W32(c.ecx + 0x4u, c.eax);  // 0074C491 mov [ecx+0x04], eax
    Push(c, c.esi);  // 0074C494 push esi
    W32(c.ecx + 0x8u, c.edx);  // 0074C495 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x0074C49E);  // 0074C498 call [0x00922B24]
    c.ecx = R32(c.esp + 0x48u);  // 0074C49E mov ecx, [esp+0x48]
    c.esp = c.esp + 0x10u;  // 0074C4A2 add esp, 0x10
    c.esi = Pop(c);  // 0074C4A5 pop esi
    W32(c.fs_base, c.ecx);  // 0074C4A6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0074C4AD pop ebx
    c.esp = c.esp + 0x3Cu;  // 0074C4AE add esp, 0x3C
    return Ret(c);  // 0074C4B1 ret
}

// BroLvl_eiledorf_StartThread_ent_str_f_ORAN_WaitTill_right_nb_effect (0074D3E0): calls Scr_StartThread_ent_str_f_ORAN ("right_nb_effect"), Scr_WaitTill, BroLvl_eiledorf_DamageAliveInArray ("lb_down_germans2"), Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "nb_right_chain1"), the script interface's GScr_SetGoalNode, the script interface's GScr_GetNode ("targetname", "pgm590"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "pgm452"), the script interface's GScr_SetGoalPosFromNode, BroLvl_eiledorf_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_7497F0 ("nb_right_germans1"), the script interface's Scr_QueueNotify, Scr_WaitTill (2 times), the script interface's GScr_GetNode ("targetname", "nb_right_chain2"), the script interface's GScr_SetGoalNode, the script interface's GScr_GetNode ("targetname", "pgm590"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "pgm452"), the script interface's GScr_SetGoalPosFromNode, BroLvl_eiledorf_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_7497F0 ("nb_right_germans2"), the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x5AC4B87F, 0x52DF95E0); sets to 1 the bytes +0x84D, +0x30, +0x84D of an object it holds (the level object for a notify); threads of BroLvl_eilendorf_NebelFire; in an SEH frame, its script strings released
void BroLvl_eiledorf_StartThread_ent_str_f_ORAN_WaitTill_right_nb_effect(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0074D3E0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0074D3E6 push 0xFFFFFFFF
    Push(c, 0x366866u);  // 0074D3E8 push 0x366866
    Push(c, c.eax);  // 0074D3ED push eax
    W32(c.fs_base, c.esp);  // 0074D3EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 0074D3F5 sub esp, 0x18
    Push(c, c.ebx);  // 0074D3F8 push ebx
    Push(c, c.ebp);  // 0074D3F9 push ebp
    Push(c, c.esi);  // 0074D3FA push esi
    c.esi = R32(0x922030u);  // 0074D3FB mov esi, [0x00922030]
    c.ebp = 0u;  // 0074D401 xor ebp, ebp
    ua = c.esi; ub = c.ebp;
    Push(c, c.edi);  // 0074D405 push edi
    if (ua != ub) {  // 0074D406 jz 0x0074D40D
        c.esi = c.esi + 0x4u;  // 0074D408 add esi, 0x04
        goto loc_0074D40F;  // 0074D40B jmp 0x0074D40F
    }
    c.esi = 0u;  // 0074D40D xor esi, esi
loc_0074D40F:
    Push(c, 0x81F5A0u);  // 0074D40F push 0x81F5A0
    c.ecx = c.esp + 0x18u;  // 0074D414 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0074D41D);  // 0074D418 call 0x0011EB50
    c.edx = R32(c.esi);  // 0074D41D mov edx, [esi]
    c.ecx = c.esp + 0x18u;  // 0074D41F lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0074D423 push ecx
    Push(c, c.eax);  // 0074D424 push eax
    Push(c, c.ecx);  // 0074D425 push ecx
    c.eax = c.esp;  // 0074D426 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0074D428 mov [esp+0x1C], esp
    Push(c, 0x749CD0u);  // 0074D42C push 0x749CD0
    Push(c, c.ebp);  // 0074D431 push ebp
    Push(c, c.ebp);  // 0074D432 push ebp
    Push(c, c.ebp);  // 0074D433 push ebp
    Push(c, c.ebp);  // 0074D434 push ebp
    W32(c.esp + 0x50u, c.ebp);  // 0074D435 mov [esp+0x50], ebp
    W32(c.esp + 0x38u, 0x5AC4B87Fu);  // 0074D439 mov dword ptr [esp+0x38], 0x5AC4B87F
    W32(c.eax, c.edx);  // 0074D441 mov [eax], edx
    CallAt(c, 0x004B0850, 0x0074D448);  // 0074D443 call 0x004B0850
    c.edi = c.edi | 0xFFFFFFFFu;  // 0074D448 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x20u;  // 0074D44B add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 0074D44E lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.edi);  // 0074D452 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x0074D45B);  // 0074D456 call 0x0011D640
    c.eax = R32(0x922030u);  // 0074D45B mov eax, [0x00922030]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x999u)));  // 0074D460 mov cl, byte ptr [eax+0x999]
    if ((c.ecx & 0xFF) == 0) {  // 0074D468 jnz 0x0074D484
        c.eax = R32(c.eax + 0x4u);  // 0074D46A mov eax, [eax+0x04]
        c.ecx = 0x8953450Bu;  // 0074D46D mov ecx, 0x8953450B
        Push(c, c.ecx);  // 0074D472 push ecx
        Push(c, c.ecx);  // 0074D473 push ecx
        c.ecx = c.esp;  // 0074D474 mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 0074D476 mov [esp+0x20], esp
        W32(c.ecx, c.eax);  // 0074D47A mov [ecx], eax
        CallAt(c, 0x0011E570, 0x0074D481);  // 0074D47C call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0074D481 add esp, 0x08
    }
    Push(c, c.ecx);  // 0074D484 push ecx
    c.ecx = c.esp;  // 0074D485 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0074D487 mov [esp+0x1C], esp
    Push(c, 0x81F524u);  // 0074D48B push 0x81F524
    CallAt(c, 0x0011EB50, 0x0074D495);  // 0074D490 call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x0074D49A);  // 0074D495 call 0x00749AE0
    c.eax = R32(0x922030u);  // 0074D49A mov eax, [0x00922030]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x84Du)));  // 0074D49F mov cl, byte ptr [eax+0x84D]
    c.esp = c.esp + 0x4u;  // 0074D4A5 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 0074D4AA jz 0x0074D4CB
        c.edx = R32(c.eax + 0x4u);  // 0074D4AC mov edx, [eax+0x04]
        c.ecx = 0x52DF95E0u;  // 0074D4AF mov ecx, 0x52DF95E0
        Push(c, c.ecx);  // 0074D4B4 push ecx
        Push(c, c.ecx);  // 0074D4B5 push ecx
        c.ecx = c.esp;  // 0074D4B6 mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 0074D4B8 mov [esp+0x20], esp
        W32(c.ecx, c.edx);  // 0074D4BC mov [ecx], edx
        CallAt(c, 0x0011E570, 0x0074D4C3);  // 0074D4BE call 0x0011E570
        c.eax = R32(0x922030u);  // 0074D4C3 mov eax, [0x00922030]
        c.esp = c.esp + 0x8u;  // 0074D4C8 add esp, 0x08
    }
    Push(c, 0x82DDA8u);  // 0074D4CB push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0074D4D0 lea ecx, [esp+0x1C]
    W8(c.eax + 0x84Du, uint8_t(0x1u));  // 0074D4D4 mov byte ptr [eax+0x84D], 0x01
    CallAt(c, 0x0011EB50, 0x0074D4E0);  // 0074D4DB call 0x0011EB50
    Push(c, 0x81F590u);  // 0074D4E0 push 0x81F590
    c.ecx = c.esp + 0x18u;  // 0074D4E5 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, 0x1u);  // 0074D4E9 mov dword ptr [esp+0x34], 0x01
    CallAt(c, 0x0011EB50, 0x0074D4F6);  // 0074D4F1 call 0x0011EB50
    Push(c, c.ebp);  // 0074D4F6 push ebp
    Push(c, c.ebp);  // 0074D4F7 push ebp
    c.eax = c.esp + 0x20u;  // 0074D4F8 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0074D4FC push eax
    c.ecx = c.esp + 0x20u;  // 0074D4FD lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0074D501 push ecx
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 0074D502 mov byte ptr [esp+0x40], 0x02
    CallAt(c, R32(0x9221CCu), 0x0074D50D);  // 0074D507 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0074D50D add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x10u, c.eax);  // 0074D512 mov [esp+0x10], eax
    if (ua == ub) {  // 0074D516 jnz 0x0074D51C
        W32(c.esp + 0x10u, c.ebp);  // 0074D518 mov [esp+0x10], ebp
    }
    c.eax = R32(0x922044u);  // 0074D51C mov eax, [0x00922044]
    c.edx = c.esp + 0x10u;  // 0074D521 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0074D525 push edx
    Push(c, c.eax);  // 0074D526 push eax
    CallAt(c, R32(0x922618u), 0x0074D52D);  // 0074D527 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 0074D52D add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0074D530 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 0074D534 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D640, 0x0074D53E);  // 0074D539 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0074D53E lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.edi);  // 0074D542 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x0074D54B);  // 0074D546 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0074D54B push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0074D550 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074D559);  // 0074D554 call 0x0011EB50
    c.ebx = 0x3u;  // 0074D559 mov ebx, 0x03
    Push(c, 0x81F588u);  // 0074D55E push 0x81F588
    c.ecx = c.esp + 0x18u;  // 0074D563 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 0074D567 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x0074D570);  // 0074D56B call 0x0011EB50
    Push(c, c.ebp);  // 0074D570 push ebp
    Push(c, c.ebp);  // 0074D571 push ebp
    c.ecx = c.esp + 0x18u;  // 0074D572 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0074D576 push ecx
    c.edx = c.esp + 0x20u;  // 0074D577 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0074D57B push edx
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 0074D57C mov byte ptr [esp+0x40], 0x04
    CallAt(c, R32(0x9221CCu), 0x0074D587);  // 0074D581 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0074D587 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x18u, c.eax);  // 0074D58C mov [esp+0x18], eax
    if (ua == ub) {  // 0074D590 jnz 0x0074D596
        W32(c.esp + 0x18u, c.ebp);  // 0074D592 mov [esp+0x18], ebp
    }
    c.eax = R32(0x922030u);  // 0074D596 mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x848u);  // 0074D59B mov eax, [eax+0x848]
    c.ecx = c.esp + 0x18u;  // 0074D5A1 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0074D5A5 push ecx
    Push(c, c.eax);  // 0074D5A6 push eax
    CallAt(c, R32(0x922688u), 0x0074D5AD);  // 0074D5A7 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0074D5AD add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0074D5B0 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0074D5B4 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0074D5BD);  // 0074D5B8 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0074D5BD lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.edi);  // 0074D5C1 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x0074D5CA);  // 0074D5C5 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0074D5CA push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0074D5CF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074D5D8);  // 0074D5D3 call 0x0011EB50
    c.ebx = 0x5u;  // 0074D5D8 mov ebx, 0x05
    Push(c, 0x81F580u);  // 0074D5DD push 0x81F580
    c.ecx = c.esp + 0x18u;  // 0074D5E2 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 0074D5E6 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x0074D5EF);  // 0074D5EA call 0x0011EB50
    Push(c, c.ebp);  // 0074D5EF push ebp
    Push(c, c.ebp);  // 0074D5F0 push ebp
    c.edx = c.esp + 0x18u;  // 0074D5F1 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0074D5F5 push edx
    c.eax = c.esp + 0x20u;  // 0074D5F6 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0074D5FA push eax
    W8(c.esp + 0x40u, uint8_t(0x6u));  // 0074D5FB mov byte ptr [esp+0x40], 0x06
    CallAt(c, R32(0x9221CCu), 0x0074D606);  // 0074D600 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0074D606 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x18u, c.eax);  // 0074D60B mov [esp+0x18], eax
    if (ua == ub) {  // 0074D60F jnz 0x0074D615
        W32(c.esp + 0x18u, c.ebp);  // 0074D611 mov [esp+0x18], ebp
    }
    c.ecx = R32(0x922030u);  // 0074D615 mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x908u);  // 0074D61B mov eax, [ecx+0x908]
    c.edx = c.esp + 0x18u;  // 0074D621 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0074D625 push edx
    Push(c, c.eax);  // 0074D626 push eax
    CallAt(c, R32(0x922688u), 0x0074D62D);  // 0074D627 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0074D62D add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0074D630 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0074D634 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0074D63D);  // 0074D638 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0074D63D lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.edi);  // 0074D641 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x0074D64A);  // 0074D645 call 0x0011D640
    c.eax = R32(0x922030u);  // 0074D64A mov eax, [0x00922030]
    if (c.eax != c.ebp) {  // 0074D651 jz 0x0074D658
        c.esi = c.eax + 0x4u;  // 0074D653 lea esi, [eax+0x04]
        goto loc_0074D65A;  // 0074D656 jmp 0x0074D65A
    }
    c.esi = 0u;  // 0074D658 xor esi, esi
loc_0074D65A:
    c.eax = 0xA2ED52u;  // 0074D65A mov eax, 0xA2ED52
    Push(c, c.eax);  // 0074D65F push eax
    Push(c, c.ecx);  // 0074D660 push ecx
    W32(c.esp + 0x20u, c.esp);  // 0074D661 mov [esp+0x20], esp
    c.eax = c.esp;  // 0074D665 mov eax, esp
    Push(c, c.ecx);  // 0074D667 push ecx
    c.ecx = c.esp;  // 0074D668 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0074D66A mov [esp+0x24], esp
    Push(c, 0x81F56Cu);  // 0074D66E push 0x81F56C
    W32(c.eax, 0x2u);  // 0074D673 mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x0074D67E);  // 0074D679 call 0x0011EB50
    Push(c, c.ecx);  // 0074D67E push ecx
    c.ecx = R32(c.esi);  // 0074D67F mov ecx, [esi]
    c.eax = c.esp;  // 0074D681 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0074D683 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0074D687 mov [eax], ecx
    CallAt(c, 0x007497F0, 0x0074D68E);  // 0074D689 call 0x007497F0
    c.edx = R32(0x922030u);  // 0074D68E mov edx, [0x00922030]
    W8(c.edx + 0x84Du, uint8_t(0x0u));  // 0074D694 mov byte ptr [edx+0x84D], 0x00
    c.eax = R32(0x922030u);  // 0074D69B mov eax, [0x00922030]
    c.esp = c.esp + 0x10u;  // 0074D6A0 add esp, 0x10
    if (c.eax != c.ebp) {  // 0074D6A5 jz 0x0074D6AC
        c.eax = c.eax + 0x4u;  // 0074D6A7 add eax, 0x04
        goto loc_0074D6AE;  // 0074D6AA jmp 0x0074D6AE
    }
    c.eax = 0u;  // 0074D6AC xor eax, eax
loc_0074D6AE:
    c.eax = R32(c.eax);  // 0074D6AE mov eax, [eax]
    Push(c, 0x52DF95E0u);  // 0074D6B0 push 0x52DF95E0
    Push(c, c.eax);  // 0074D6B5 push eax
    CallAt(c, R32(0x9221A4u), 0x0074D6BC);  // 0074D6B6 call [0x009221A4]
    c.eax = R32(0x922030u);  // 0074D6BC mov eax, [0x00922030]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x943u)));  // 0074D6C1 mov cl, byte ptr [eax+0x943]
    c.esp = c.esp + 0x8u;  // 0074D6C7 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) {  // 0074D6CC jnz 0x0074D6ED
        c.eax = R32(c.eax + 0x4u);  // 0074D6CE mov eax, [eax+0x04]
        c.ecx = 0x2A68A143u;  // 0074D6D1 mov ecx, 0x2A68A143
        Push(c, c.ecx);  // 0074D6D6 push ecx
        Push(c, c.ecx);  // 0074D6D7 push ecx
        c.ecx = c.esp;  // 0074D6D8 mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 0074D6DA mov [esp+0x20], esp
        W32(c.ecx, c.eax);  // 0074D6DE mov [ecx], eax
        CallAt(c, 0x0011E570, 0x0074D6E5);  // 0074D6E0 call 0x0011E570
        c.eax = R32(0x922030u);  // 0074D6E5 mov eax, [0x00922030]
        c.esp = c.esp + 0x8u;  // 0074D6EA add esp, 0x08
    }
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x84Du)));  // 0074D6ED mov cl, byte ptr [eax+0x84D]
    if ((c.ecx & 0xFF) != 0) {  // 0074D6F5 jz 0x0074D716
        c.edx = R32(c.eax + 0x4u);  // 0074D6F7 mov edx, [eax+0x04]
        c.ecx = 0x52DF95E0u;  // 0074D6FA mov ecx, 0x52DF95E0
        Push(c, c.ecx);  // 0074D6FF push ecx
        Push(c, c.ecx);  // 0074D700 push ecx
        c.ecx = c.esp;  // 0074D701 mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 0074D703 mov [esp+0x20], esp
        W32(c.ecx, c.edx);  // 0074D707 mov [ecx], edx
        CallAt(c, 0x0011E570, 0x0074D70E);  // 0074D709 call 0x0011E570
        c.eax = R32(0x922030u);  // 0074D70E mov eax, [0x00922030]
        c.esp = c.esp + 0x8u;  // 0074D713 add esp, 0x08
    }
    Push(c, 0x82DDA8u);  // 0074D716 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0074D71B lea ecx, [esp+0x14]
    W8(c.eax + 0x84Du, uint8_t(0x1u));  // 0074D71F mov byte ptr [eax+0x84D], 0x01
    CallAt(c, 0x0011EB50, 0x0074D72B);  // 0074D726 call 0x0011EB50
    c.ebx = 0x7u;  // 0074D72B mov ebx, 0x07
    Push(c, 0x81F55Cu);  // 0074D730 push 0x81F55C
    c.ecx = c.esp + 0x18u;  // 0074D735 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 0074D739 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x0074D742);  // 0074D73D call 0x0011EB50
    Push(c, c.ebp);  // 0074D742 push ebp
    Push(c, c.ebp);  // 0074D743 push ebp
    c.eax = c.esp + 0x18u;  // 0074D744 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0074D748 push eax
    c.ecx = c.esp + 0x20u;  // 0074D749 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0074D74D push ecx
    W8(c.esp + 0x40u, uint8_t(0x8u));  // 0074D74E mov byte ptr [esp+0x40], 0x08
    CallAt(c, R32(0x9221CCu), 0x0074D759);  // 0074D753 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0074D759 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x18u, c.eax);  // 0074D75E mov [esp+0x18], eax
    if (ua == ub) {  // 0074D762 jnz 0x0074D768
        W32(c.esp + 0x18u, c.ebp);  // 0074D764 mov [esp+0x18], ebp
    }
    c.eax = R32(0x922044u);  // 0074D768 mov eax, [0x00922044]
    c.edx = c.esp + 0x18u;  // 0074D76D lea edx, [esp+0x18]
    Push(c, c.edx);  // 0074D771 push edx
    Push(c, c.eax);  // 0074D772 push eax
    CallAt(c, R32(0x922618u), 0x0074D779);  // 0074D773 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 0074D779 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0074D77C lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0074D780 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0074D789);  // 0074D784 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0074D789 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.edi);  // 0074D78D mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x0074D796);  // 0074D791 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0074D796 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0074D79B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074D7A4);  // 0074D79F call 0x0011EB50
    c.ebx = 0x9u;  // 0074D7A4 mov ebx, 0x09
    Push(c, 0x81F588u);  // 0074D7A9 push 0x81F588
    c.ecx = c.esp + 0x18u;  // 0074D7AE lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 0074D7B2 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x0074D7BB);  // 0074D7B6 call 0x0011EB50
    Push(c, c.ebp);  // 0074D7BB push ebp
    Push(c, c.ebp);  // 0074D7BC push ebp
    c.ecx = c.esp + 0x18u;  // 0074D7BD lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0074D7C1 push ecx
    c.edx = c.esp + 0x20u;  // 0074D7C2 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0074D7C6 push edx
    W8(c.esp + 0x40u, uint8_t(0xAu));  // 0074D7C7 mov byte ptr [esp+0x40], 0x0A
    CallAt(c, R32(0x9221CCu), 0x0074D7D2);  // 0074D7CC call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0074D7D2 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x18u, c.eax);  // 0074D7D7 mov [esp+0x18], eax
    if (ua == ub) {  // 0074D7DB jnz 0x0074D7E1
        W32(c.esp + 0x18u, c.ebp);  // 0074D7DD mov [esp+0x18], ebp
    }
    c.eax = R32(0x922030u);  // 0074D7E1 mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x848u);  // 0074D7E6 mov eax, [eax+0x848]
    c.ecx = c.esp + 0x18u;  // 0074D7EC lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0074D7F0 push ecx
    Push(c, c.eax);  // 0074D7F1 push eax
    CallAt(c, R32(0x922688u), 0x0074D7F8);  // 0074D7F2 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0074D7F8 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0074D7FB lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0074D7FF mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0074D808);  // 0074D803 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0074D808 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.edi);  // 0074D80C mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x0074D815);  // 0074D810 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0074D815 push 0x82DDA8
    c.ecx = c.esp + 0x28u;  // 0074D81A lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0074D823);  // 0074D81E call 0x0011EB50
    c.ebx = 0xBu;  // 0074D823 mov ebx, 0x0B
    Push(c, 0x81F580u);  // 0074D828 push 0x81F580
    c.ecx = c.esp + 0x24u;  // 0074D82D lea ecx, [esp+0x24]
    W32(c.esp + 0x34u, c.ebx);  // 0074D831 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x0074D83A);  // 0074D835 call 0x0011EB50
    Push(c, c.ebp);  // 0074D83A push ebp
    Push(c, c.ebp);  // 0074D83B push ebp
    c.edx = c.esp + 0x2Cu;  // 0074D83C lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0074D840 push edx
    c.eax = c.esp + 0x2Cu;  // 0074D841 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0074D845 push eax
    W8(c.esp + 0x40u, uint8_t(0xCu));  // 0074D846 mov byte ptr [esp+0x40], 0x0C
    CallAt(c, R32(0x9221CCu), 0x0074D851);  // 0074D84B call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0074D851 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x1Cu, c.eax);  // 0074D856 mov [esp+0x1C], eax
    if (ua == ub) {  // 0074D85A jnz 0x0074D860
        W32(c.esp + 0x1Cu, c.ebp);  // 0074D85C mov [esp+0x1C], ebp
    }
    c.ecx = R32(0x922030u);  // 0074D860 mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x908u);  // 0074D866 mov eax, [ecx+0x908]
    c.edx = c.esp + 0x1Cu;  // 0074D86C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0074D870 push edx
    Push(c, c.eax);  // 0074D871 push eax
    CallAt(c, R32(0x922688u), 0x0074D878);  // 0074D872 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0074D878 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 0074D87B lea ecx, [esp+0x20]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0074D87F mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0074D888);  // 0074D883 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 0074D888 lea ecx, [esp+0x24]
    W32(c.esp + 0x30u, c.edi);  // 0074D88C mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x0074D895);  // 0074D890 call 0x0011D640
    c.eax = R32(0x922030u);  // 0074D895 mov eax, [0x00922030]
    if (c.eax != c.ebp) {  // 0074D89C jz 0x0074D8A3
        c.esi = c.eax + 0x4u;  // 0074D89E lea esi, [eax+0x04]
        goto loc_0074D8A5;  // 0074D8A1 jmp 0x0074D8A5
    }
    c.esi = 0u;  // 0074D8A3 xor esi, esi
loc_0074D8A5:
    c.eax = 0xA2ED51u;  // 0074D8A5 mov eax, 0xA2ED51
    Push(c, c.eax);  // 0074D8AA push eax
    Push(c, c.ecx);  // 0074D8AB push ecx
    W32(c.esp + 0x20u, c.esp);  // 0074D8AC mov [esp+0x20], esp
    c.eax = c.esp;  // 0074D8B0 mov eax, esp
    Push(c, c.ecx);  // 0074D8B2 push ecx
    c.ecx = c.esp;  // 0074D8B3 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0074D8B5 mov [esp+0x24], esp
    Push(c, 0x81F548u);  // 0074D8B9 push 0x81F548
    W32(c.eax, 0x2u);  // 0074D8BE mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x0074D8C9);  // 0074D8C4 call 0x0011EB50
    Push(c, c.ecx);  // 0074D8C9 push ecx
    c.ecx = R32(c.esi);  // 0074D8CA mov ecx, [esi]
    c.eax = c.esp;  // 0074D8CC mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0074D8CE mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0074D8D2 mov [eax], ecx
    CallAt(c, 0x007497F0, 0x0074D8D9);  // 0074D8D4 call 0x007497F0
    c.edx = R32(0x922030u);  // 0074D8D9 mov edx, [0x00922030]
    W8(c.edx + 0x84Du, uint8_t(0x0u));  // 0074D8DF mov byte ptr [edx+0x84D], 0x00
    c.eax = R32(0x922030u);  // 0074D8E6 mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x4u);  // 0074D8EB mov ecx, [eax+0x04]
    Push(c, 0x52DF95E0u);  // 0074D8EE push 0x52DF95E0
    Push(c, c.ecx);  // 0074D8F3 push ecx
    CallAt(c, R32(0x9221A4u), 0x0074D8FA);  // 0074D8F4 call [0x009221A4]
    c.ecx = R32(c.esp + 0x40u);  // 0074D8FA mov ecx, [esp+0x40]
    c.esp = c.esp + 0x18u;  // 0074D8FE add esp, 0x18
    c.edi = Pop(c);  // 0074D901 pop edi
    c.esi = Pop(c);  // 0074D902 pop esi
    c.ebp = Pop(c);  // 0074D903 pop ebp
    W32(c.fs_base, c.ecx);  // 0074D904 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0074D90B pop ebx
    c.esp = c.esp + 0x24u;  // 0074D90C add esp, 0x24
    return Ret(c);  // 0074D90F ret
}

// BroLvl_eiledorf_WaitTill_QueueNotify_nb_left_trigger (0074F460): calls Scr_WaitTill (2 times), the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("nb_left_trigger"), Scr_WaitTill, BroLvl_eiledorf_StartLevelThreads, the script interface's GScr_GetEntArray ("nb_left_bomb"), the script interface's GScr_GetEntArray ("nb_left"), the script interface's Ent_SetRefFlagEF, the script interface's GScr_GetEntArray ("nb_left_trigger"), the script interface's GScr_Delete, the script interface's GScr_PlaySound ("plant_bomb"), BroLvl_eiledorf_Wait_742AD0, the script interface's GScr_Delete, the script interface's GScr_PlaySound ("nebelwerfer_death"), the script interface's GScr_PlaySound ("vehicle_explode"), the script interface's GScr_SetModel ("vehicles/german/nebelwerfer/nebelwerfer_d1"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, the script interface's ScrEnt_GetOrigin, BroLvl_eiledorf_GetCvarInt_RadiusDamage_g_player_maxhealth, the script interface's ScrEnt_GetOrigin, BroLvl_eiledorf_IsAlive_GetOrigin_default, the script interface's GScr_GetEntArray ("nb_left_hurt"), the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_SetOrigin, Scr_HashName ("left_nebel_killed"), the script interface's Scr_QueueNotify, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0x862AA7E3, 0x44AF0000, 0x40400000, 0x3F0CCCCD, 0x3F800000); sets to 1 the bytes +0x969, +0x968 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_eiledorf_WaitTill_QueueNotify_nb_left_trigger(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0074F460 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0074F466 push 0xFFFFFFFF
    Push(c, 0x366A10u);  // 0074F468 push 0x366A10
    Push(c, c.eax);  // 0074F46D push eax
    c.eax = R32(0x922030u);  // 0074F46E mov eax, [0x00922030]
    W32(c.fs_base, c.esp);  // 0074F473 mov fs:[0x00000000], esp
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x961u)));  // 0074F47A mov cl, byte ptr [eax+0x961]
    c.esp = c.esp - 0x28u;  // 0074F480 sub esp, 0x28
    ua = (c.ecx & 0xFF);
    Push(c, c.ebp);  // 0074F485 push ebp
    Push(c, c.esi);  // 0074F486 push esi
    Push(c, c.edi);  // 0074F487 push edi
    if (ua == 0) {  // 0074F488 jnz 0x0074F4A9
        c.eax = R32(c.eax + 0x4u);  // 0074F48A mov eax, [eax+0x04]
        c.ecx = 0x89216D97u;  // 0074F48D mov ecx, 0x89216D97
        Push(c, c.ecx);  // 0074F492 push ecx
        Push(c, c.ecx);  // 0074F493 push ecx
        c.ecx = c.esp;  // 0074F494 mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 0074F496 mov [esp+0x14], esp
        W32(c.ecx, c.eax);  // 0074F49A mov [ecx], eax
        CallAt(c, 0x0011E570, 0x0074F4A1);  // 0074F49C call 0x0011E570
        c.eax = R32(0x922030u);  // 0074F4A1 mov eax, [0x00922030]
        c.esp = c.esp + 0x8u;  // 0074F4A6 add esp, 0x08
    }
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8FCu)));  // 0074F4A9 mov cl, byte ptr [eax+0x8FC]
    if ((c.ecx & 0xFF) == 0) {  // 0074F4B1 jnz 0x0074F4D2
        c.edx = R32(c.eax + 0x4u);  // 0074F4B3 mov edx, [eax+0x04]
        c.ecx = 0x242DB2C3u;  // 0074F4B6 mov ecx, 0x242DB2C3
        Push(c, c.ecx);  // 0074F4BB push ecx
        Push(c, c.ecx);  // 0074F4BC push ecx
        c.ecx = c.esp;  // 0074F4BD mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 0074F4BF mov [esp+0x14], esp
        W32(c.ecx, c.edx);  // 0074F4C3 mov [ecx], edx
        CallAt(c, 0x0011E570, 0x0074F4CA);  // 0074F4C5 call 0x0011E570
        c.eax = R32(0x922030u);  // 0074F4CA mov eax, [0x00922030]
        c.esp = c.esp + 0x8u;  // 0074F4CF add esp, 0x08
    }
    if (c.eax != 0) {  // 0074F4D4 jz 0x0074F4DB
        c.eax = c.eax + 0x4u;  // 0074F4D6 add eax, 0x04
        goto loc_0074F4DD;  // 0074F4D9 jmp 0x0074F4DD
    }
    c.eax = 0u;  // 0074F4DB xor eax, eax
loc_0074F4DD:
    c.eax = R32(c.eax);  // 0074F4DD mov eax, [eax]
    Push(c, 0x862AA7E3u);  // 0074F4DF push 0x862AA7E3
    Push(c, c.eax);  // 0074F4E4 push eax
    CallAt(c, R32(0x9221A4u), 0x0074F4EB);  // 0074F4E5 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0074F4EB add esp, 0x08
    Push(c, 0x81F7BCu);  // 0074F4EE push 0x81F7BC
    c.ecx = c.esp + 0x10u;  // 0074F4F3 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074F4FC);  // 0074F4F7 call 0x0011EB50
    Push(c, 0x0u);  // 0074F4FC push 0x00
    Push(c, 0x0u);  // 0074F4FE push 0x00
    Push(c, 0x0u);  // 0074F500 push 0x00
    c.eax = c.esp + 0x18u;  // 0074F502 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0074F506 push 0xD786B4C
    Push(c, c.eax);  // 0074F50B push eax
    W32(c.esp + 0x50u, 0x0u);  // 0074F50C mov dword ptr [esp+0x50], 0x00
    CallAt(c, R32(0x9221C4u), 0x0074F51A);  // 0074F514 call [0x009221C4]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0074F51A or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0074F51D add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0074F520 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0074F524 mov esi, eax
    W32(c.esp + 0x3Cu, c.ebp);  // 0074F526 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x0074F52F);  // 0074F52A call 0x0011D640
    Push(c, c.esi);  // 0074F52F push esi
    CallAt(c, R32(0x922214u), 0x0074F536);  // 0074F530 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0074F536 add esp, 0x04
    if (c.eax != 0) {  // 0074F53B jz 0x0074F554
        c.eax = 0xE2A210CFu;  // 0074F53D mov eax, 0xE2A210CF
        Push(c, c.eax);  // 0074F542 push eax
        Push(c, c.ecx);  // 0074F543 push ecx
        c.eax = c.esp;  // 0074F544 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 0074F546 mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 0074F54A mov [eax], esi
        CallAt(c, 0x0011E570, 0x0074F551);  // 0074F54C call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0074F551 add esp, 0x08
    }
    c.ecx = R32(0x922030u);  // 0074F554 mov ecx, [0x00922030]
    W8(c.ecx + 0x969u, uint8_t(0x1u));  // 0074F55A mov byte ptr [ecx+0x969], 0x01
    c.eax = R32(0x922030u);  // 0074F561 mov eax, [0x00922030]
    if (c.eax != 0) {  // 0074F568 jz 0x0074F56F
        c.ecx = c.eax + 0x4u;  // 0074F56A lea ecx, [eax+0x04]
        goto loc_0074F571;  // 0074F56D jmp 0x0074F571
    }
    c.ecx = 0u;  // 0074F56F xor ecx, ecx
loc_0074F571:
    c.edx = R32(c.ecx);  // 0074F571 mov edx, [ecx]
    Push(c, c.ecx);  // 0074F573 push ecx
    c.eax = c.esp;  // 0074F574 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0074F576 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 0074F57A mov [eax], edx
    CallAt(c, 0x0074D910, 0x0074F581);  // 0074F57C call 0x0074D910
    c.esp = c.esp + 0x4u;  // 0074F581 add esp, 0x04
    Push(c, 0x81E3B8u);  // 0074F584 push 0x81E3B8
    c.ecx = c.esp + 0x10u;  // 0074F589 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074F592);  // 0074F58D call 0x0011EB50
    Push(c, 0x0u);  // 0074F592 push 0x00
    Push(c, 0x0u);  // 0074F594 push 0x00
    Push(c, 0x0u);  // 0074F596 push 0x00
    c.eax = c.esp + 0x18u;  // 0074F598 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0074F59C push 0xD786B4C
    Push(c, c.eax);  // 0074F5A1 push eax
    W32(c.esp + 0x50u, 0x1u);  // 0074F5A2 mov dword ptr [esp+0x50], 0x01
    CallAt(c, R32(0x9221C4u), 0x0074F5B0);  // 0074F5AA call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0074F5B0 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0074F5B3 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 0074F5B7 mov edi, eax
    W32(c.esp + 0x3Cu, c.ebp);  // 0074F5B9 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x0074F5C2);  // 0074F5BD call 0x0011D640
    Push(c, c.edi);  // 0074F5C2 push edi
    CallAt(c, R32(0x922214u), 0x0074F5C9);  // 0074F5C3 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0074F5C9 add esp, 0x04
    if (c.eax == 0) goto loc_0074F91F;  // 0074F5CE jz 0x0074F91F
    Push(c, 0x81E3F4u);  // 0074F5D4 push 0x81E3F4
    c.ecx = c.esp + 0x10u;  // 0074F5D9 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074F5E2);  // 0074F5DD call 0x0011EB50
    Push(c, 0x0u);  // 0074F5E2 push 0x00
    Push(c, 0x0u);  // 0074F5E4 push 0x00
    Push(c, 0x0u);  // 0074F5E6 push 0x00
    c.ecx = c.esp + 0x18u;  // 0074F5E8 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0074F5EC push 0xD786B4C
    Push(c, c.ecx);  // 0074F5F1 push ecx
    W32(c.esp + 0x50u, 0x2u);  // 0074F5F2 mov dword ptr [esp+0x50], 0x02
    CallAt(c, R32(0x9221C4u), 0x0074F600);  // 0074F5FA call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0074F600 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0074F603 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0074F607 mov esi, eax
    W32(c.esp + 0x3Cu, c.ebp);  // 0074F609 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x0074F612);  // 0074F60D call 0x0011D640
    Push(c, c.esi);  // 0074F612 push esi
    CallAt(c, R32(0x922214u), 0x0074F619);  // 0074F613 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0074F619 add esp, 0x04
    if (c.eax == 0) goto loc_0074F91F;  // 0074F61E jz 0x0074F91F
    Push(c, 0x0u);  // 0074F624 push 0x00
    Push(c, c.edi);  // 0074F626 push edi
    CallAt(c, R32(0x922544u), 0x0074F62D);  // 0074F627 call [0x00922544]
    c.esp = c.esp + 0x8u;  // 0074F62D add esp, 0x08
    Push(c, 0x81F7BCu);  // 0074F630 push 0x81F7BC
    c.ecx = c.esp + 0x10u;  // 0074F635 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074F63E);  // 0074F639 call 0x0011EB50
    Push(c, 0x0u);  // 0074F63E push 0x00
    Push(c, 0x0u);  // 0074F640 push 0x00
    Push(c, 0x0u);  // 0074F642 push 0x00
    c.edx = c.esp + 0x18u;  // 0074F644 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0074F648 push 0xD786B4C
    Push(c, c.edx);  // 0074F64D push edx
    W32(c.esp + 0x50u, 0x3u);  // 0074F64E mov dword ptr [esp+0x50], 0x03
    CallAt(c, R32(0x9221C4u), 0x0074F65C);  // 0074F656 call [0x009221C4]
    Push(c, c.eax);  // 0074F65C push eax
    CallAt(c, R32(0x922540u), 0x0074F663);  // 0074F65D call [0x00922540]
    c.esp = c.esp + 0x18u;  // 0074F663 add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 0074F666 lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, c.ebp);  // 0074F66A mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x0074F673);  // 0074F66E call 0x0011D640
    Push(c, 0x7FFCB4u);  // 0074F673 push 0x7FFCB4
    c.ecx = c.esp + 0x10u;  // 0074F678 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074F681);  // 0074F67C call 0x0011EB50
    Push(c, 0x0u);  // 0074F681 push 0x00
    Push(c, 0x0u);  // 0074F683 push 0x00
    Push(c, 0x0u);  // 0074F685 push 0x00
    c.eax = c.esp + 0x18u;  // 0074F687 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0074F68B push eax
    Push(c, c.edi);  // 0074F68C push edi
    W32(c.esp + 0x50u, 0x4u);  // 0074F68D mov dword ptr [esp+0x50], 0x04
    CallAt(c, R32(0x9221DCu), 0x0074F69B);  // 0074F695 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0074F69B add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0074F69E lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, c.ebp);  // 0074F6A2 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x0074F6AB);  // 0074F6A6 call 0x0011D640
    Push(c, c.ecx);  // 0074F6AB push ecx
    c.eax = c.esp;  // 0074F6AC mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0074F6AE mov [esp+0x10], esp
    W32(c.eax, 0x8u);  // 0074F6B2 mov dword ptr [eax], 0x08
    CallAt(c, 0x00742AD0, 0x0074F6BD);  // 0074F6B8 call 0x00742AD0
    Push(c, c.edi);  // 0074F6BD push edi
    CallAt(c, R32(0x922540u), 0x0074F6C4);  // 0074F6BE call [0x00922540]
    c.esp = c.esp + 0x8u;  // 0074F6C4 add esp, 0x08
    Push(c, 0x80280Cu);  // 0074F6C7 push 0x80280C
    c.ecx = c.esp + 0x10u;  // 0074F6CC lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074F6D5);  // 0074F6D0 call 0x0011EB50
    Push(c, 0x0u);  // 0074F6D5 push 0x00
    Push(c, 0x0u);  // 0074F6D7 push 0x00
    Push(c, 0x0u);  // 0074F6D9 push 0x00
    c.ecx = c.esp + 0x18u;  // 0074F6DB lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0074F6DF push ecx
    Push(c, c.esi);  // 0074F6E0 push esi
    W32(c.esp + 0x50u, 0x5u);  // 0074F6E1 mov dword ptr [esp+0x50], 0x05
    CallAt(c, R32(0x9221DCu), 0x0074F6EF);  // 0074F6E9 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0074F6EF add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0074F6F2 lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, c.ebp);  // 0074F6F6 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x0074F6FF);  // 0074F6FA call 0x0011D640
    Push(c, 0x7F4E40u);  // 0074F6FF push 0x7F4E40
    c.ecx = c.esp + 0x10u;  // 0074F704 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074F70D);  // 0074F708 call 0x0011EB50
    Push(c, 0x0u);  // 0074F70D push 0x00
    Push(c, 0x0u);  // 0074F70F push 0x00
    Push(c, 0x0u);  // 0074F711 push 0x00
    c.edx = c.esp + 0x18u;  // 0074F713 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0074F717 push edx
    Push(c, c.esi);  // 0074F718 push esi
    W32(c.esp + 0x50u, 0x6u);  // 0074F719 mov dword ptr [esp+0x50], 0x06
    CallAt(c, R32(0x9221DCu), 0x0074F727);  // 0074F721 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0074F727 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0074F72A lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, c.ebp);  // 0074F72E mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x0074F737);  // 0074F732 call 0x0011D640
    Push(c, 0x81E3C8u);  // 0074F737 push 0x81E3C8
    c.ecx = c.esp + 0x10u;  // 0074F73C lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074F745);  // 0074F740 call 0x0011EB50
    Push(c, 0x0u);  // 0074F745 push 0x00
    c.eax = c.esp + 0x10u;  // 0074F747 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0074F74B push eax
    Push(c, c.esi);  // 0074F74C push esi
    W32(c.esp + 0x48u, 0x7u);  // 0074F74D mov dword ptr [esp+0x48], 0x07
    CallAt(c, R32(0x922548u), 0x0074F75B);  // 0074F755 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0074F75B add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0074F75E lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, c.ebp);  // 0074F762 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x0074F76B);  // 0074F766 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0074F76B lea ecx, [esp+0x10]
    Push(c, c.esi);  // 0074F76F push esi
    Push(c, c.ecx);  // 0074F770 push ecx
    CallAt(c, R32(0x922B20u), 0x0074F777);  // 0074F771 call [0x00922B20]
    c.edx = R32(c.eax);  // 0074F777 mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 0074F779 mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 0074F77D mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 0074F780 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 0074F784 mov edx, [eax+0x08]
    Push(c, 0x44AF0000u);  // 0074F787 push 0x44AF0000
    c.eax = c.esp + 0x28u;  // 0074F78C lea eax, [esp+0x28]
    Push(c, c.eax);  // 0074F790 push eax
    Push(c, 0x40400000u);  // 0074F791 push 0x40400000
    Push(c, 0x3F0CCCCDu);  // 0074F796 push 0x3F0CCCCD
    W32(c.esp + 0x3Cu, c.edx);  // 0074F79B mov [esp+0x3C], edx
    CallAt(c, R32(0x922444u), 0x0074F7A5);  // 0074F79F call [0x00922444]
    c.ecx = c.esp + 0x34u;  // 0074F7A5 lea ecx, [esp+0x34]
    Push(c, c.esi);  // 0074F7A9 push esi
    Push(c, c.ecx);  // 0074F7AA push ecx
    CallAt(c, R32(0x922B20u), 0x0074F7B1);  // 0074F7AB call [0x00922B20]
    c.edx = R32(c.eax);  // 0074F7B1 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0074F7B3 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 0074F7B6 mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x8u);  // 0074F7BA mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 0074F7BD movss xmm2, dword ptr [esp+0x30]
    W32(c.esp + 0x34u, c.ecx);  // 0074F7C3 mov [esp+0x34], ecx
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 0074F7C7 movss xmm1, dword ptr [esp+0x34]
    W32(c.esp + 0x38u, c.edx);  // 0074F7CD mov [esp+0x38], edx
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 0074F7D1 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7E5BF4u));  // 0074F7D7 addss xmm0, [0x007E5BF4]
    c.esp = c.esp + 0x14u;  // 0074F7DF add esp, 0x14
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 0074F7E2 movss [esp+0x1C], xmm2
    c.ecx = R32(c.esp + 0x1Cu);  // 0074F7E8 mov ecx, [esp+0x1C]
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 0074F7EC movss [esp+0x20], xmm1
    c.edx = R32(c.esp + 0x20u);  // 0074F7F2 mov edx, [esp+0x20]
    c.eax = c.esp;  // 0074F7F6 mov eax, esp
    W32(c.eax, c.ecx);  // 0074F7F8 mov [eax], ecx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0074F7FA movss [esp+0x24], xmm0
    c.ecx = R32(c.esp + 0x24u);  // 0074F800 mov ecx, [esp+0x24]
    W32(c.eax + 0x4u, c.edx);  // 0074F804 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 0074F807 mov [eax+0x08], ecx
    CallAt(c, 0x00747580, 0x0074F80F);  // 0074F80A call 0x00747580
    c.eax = R32(0x922030u);  // 0074F80F mov eax, [0x00922030]
    c.esp = c.esp + 0xCu;  // 0074F814 add esp, 0x0C
    if (c.eax != 0) {  // 0074F819 jz 0x0074F820
        c.edi = c.eax + 0x4u;  // 0074F81B lea edi, [eax+0x04]
        goto loc_0074F822;  // 0074F81E jmp 0x0074F822
    }
    c.edi = 0u;  // 0074F820 xor edi, edi
loc_0074F822:
    LoadSS(c, 0, R32(0x7E5C14u));  // 0074F822 movss xmm0, dword ptr [0x007E5C14]
    Push(c, c.ecx);  // 0074F82A push ecx
    c.eax = c.esp;  // 0074F82B mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0074F82D mov [esp+0x10], esp
    Push(c, c.ecx);  // 0074F831 push ecx
    W32(c.eax, 0x5u);  // 0074F832 mov dword ptr [eax], 0x05
    c.eax = c.esp;  // 0074F838 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0074F83A mov [esp+0x14], esp
    c.edx = c.esp + 0x24u;  // 0074F83E lea edx, [esp+0x24]
    Push(c, c.esi);  // 0074F842 push esi
    Push(c, c.edx);  // 0074F843 push edx
    W32(c.eax, c.xmm[0].u[0]);  // 0074F844 movss [eax], xmm0
    CallAt(c, R32(0x922B20u), 0x0074F84E);  // 0074F848 call [0x00922B20]
    c.edx = R32(c.eax);  // 0074F84E mov edx, [eax]
    Push(c, c.ecx);  // 0074F850 push ecx
    c.ecx = c.esp;  // 0074F851 mov ecx, esp
    W32(c.ecx, c.edx);  // 0074F853 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0074F855 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0074F858 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0074F85B mov [ecx+0x04], edx
    Push(c, c.ecx);  // 0074F85E push ecx
    W32(c.ecx + 0x8u, c.eax);  // 0074F85F mov [ecx+0x08], eax
    c.ecx = R32(c.edi);  // 0074F862 mov ecx, [edi]
    c.eax = c.esp;  // 0074F864 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0074F866 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0074F86A mov [eax], ecx
    CallAt(c, 0x007450E0, 0x0074F871);  // 0074F86C call 0x007450E0
    c.esp = c.esp + 0x18u;  // 0074F871 add esp, 0x18
    Push(c, 0x81F7ACu);  // 0074F874 push 0x81F7AC
    c.ecx = c.esp + 0x10u;  // 0074F879 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074F882);  // 0074F87D call 0x0011EB50
    Push(c, 0x0u);  // 0074F882 push 0x00
    Push(c, 0x0u);  // 0074F884 push 0x00
    Push(c, 0x0u);  // 0074F886 push 0x00
    c.edx = c.esp + 0x18u;  // 0074F888 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0074F88C push 0xD786B4C
    Push(c, c.edx);  // 0074F891 push edx
    W32(c.esp + 0x50u, 0x8u);  // 0074F892 mov dword ptr [esp+0x50], 0x08
    CallAt(c, R32(0x9221C4u), 0x0074F8A0);  // 0074F89A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0074F8A0 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0074F8A3 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0074F8A7 mov esi, eax
    W32(c.esp + 0x3Cu, c.ebp);  // 0074F8A9 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x0074F8B2);  // 0074F8AD call 0x0011D640
    c.eax = c.esp + 0x28u;  // 0074F8B2 lea eax, [esp+0x28]
    Push(c, c.esi);  // 0074F8B6 push esi
    Push(c, c.eax);  // 0074F8B7 push eax
    CallAt(c, R32(0x922B20u), 0x0074F8BE);  // 0074F8B8 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0074F8BE mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0074F8C0 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0074F8C3 mov eax, [eax+0x08]
    W32(c.esp + 0x18u, c.ecx);  // 0074F8C6 mov [esp+0x18], ecx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0074F8CA movss xmm0, dword ptr [esp+0x18]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0074F8D0 movss [esp+0x24], xmm0
    Push(c, c.ecx);  // 0074F8D6 push ecx
    W32(c.esp + 0x20u, c.edx);  // 0074F8D7 mov [esp+0x20], edx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0074F8DB movss xmm0, dword ptr [esp+0x20]
    c.edx = R32(c.esp + 0x28u);  // 0074F8E1 mov edx, [esp+0x28]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0074F8E5 movss [esp+0x2C], xmm0
    W32(c.esp + 0x24u, c.eax);  // 0074F8EB mov [esp+0x24], eax
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0074F8EF movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBE8u));  // 0074F8F5 addss xmm0, [0x0083EBE8]
    c.eax = R32(c.esp + 0x2Cu);  // 0074F8FD mov eax, [esp+0x2C]
    c.ecx = c.esp;  // 0074F901 mov ecx, esp
    W32(c.ecx, c.edx);  // 0074F903 mov [ecx], edx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0074F905 movss [esp+0x30], xmm0
    c.edx = R32(c.esp + 0x30u);  // 0074F90B mov edx, [esp+0x30]
    W32(c.ecx + 0x4u, c.eax);  // 0074F90F mov [ecx+0x04], eax
    Push(c, c.esi);  // 0074F912 push esi
    W32(c.ecx + 0x8u, c.edx);  // 0074F913 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x0074F91C);  // 0074F916 call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 0074F91C add esp, 0x10
loc_0074F91F:
    c.eax = R32(0x922030u);  // 0074F91F mov eax, [0x00922030]
    W8(c.eax + 0x968u, uint8_t(0x1u));  // 0074F924 mov byte ptr [eax+0x968], 0x01
    c.esi = R32(0x922030u);  // 0074F92B mov esi, [0x00922030]
    c.ecx = c.esp + 0xCu;  // 0074F931 lea ecx, [esp+0x0C]
    Push(c, 0x81F76Cu);  // 0074F935 push 0x81F76C
    Push(c, c.ecx);  // 0074F93A push ecx
    c.esi = c.esi + 0x4u;  // 0074F93B add esi, 0x04
    CallAt(c, 0x0011D890, 0x0074F943);  // 0074F93E call 0x0011D890
    c.edx = R32(c.eax);  // 0074F943 mov edx, [eax]
    c.eax = R32(c.esi);  // 0074F945 mov eax, [esi]
    Push(c, c.edx);  // 0074F947 push edx
    Push(c, c.eax);  // 0074F948 push eax
    CallAt(c, R32(0x9221A4u), 0x0074F94F);  // 0074F949 call [0x009221A4]
    Push(c, 0x3F800000u);  // 0074F94F push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0074F959);  // 0074F954 call 0x0011E4F0
    c.eax = R32(0x922030u);  // 0074F959 mov eax, [0x00922030]
    c.esp = c.esp + 0x14u;  // 0074F95E add esp, 0x14
    if (c.eax != 0) {  // 0074F963 jz 0x0074F96A
        c.eax = c.eax + 0x4u;  // 0074F965 add eax, 0x04
        goto loc_0074F96C;  // 0074F968 jmp 0x0074F96C
    }
    c.eax = 0u;  // 0074F96A xor eax, eax
loc_0074F96C:
    c.esi = R32(c.eax);  // 0074F96C mov esi, [eax]
    Push(c, 0xCu);  // 0074F96E push 0x0C
    CallAt(c, R32(0x922928u), 0x0074F976);  // 0074F970 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0074F976 add esp, 0x04
    if (c.eax != 0) {  // 0074F97B jz 0x0074F98F
        W32(c.eax, 0x7F5BA0u);  // 0074F97D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x73DF70u);  // 0074F983 mov dword ptr [eax+0x04], 0x73DF70
        W32(c.eax + 0x8u, c.esi);  // 0074F98A mov [eax+0x08], esi
        goto loc_0074F991;  // 0074F98D jmp 0x0074F991
    }
    c.eax = 0u;  // 0074F98F xor eax, eax
loc_0074F991:
    Push(c, 0x0u);  // 0074F991 push 0x00
    Push(c, c.eax);  // 0074F993 push eax
    Push(c, c.esi);  // 0074F994 push esi
    Push(c, 0x0u);  // 0074F995 push 0x00
    Push(c, 0x0u);  // 0074F997 push 0x00
    Push(c, 0x0u);  // 0074F999 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0074F9A1);  // 0074F99B call [0x0092216C]
    c.ecx = R32(c.esp + 0x4Cu);  // 0074F9A1 mov ecx, [esp+0x4C]
    c.esp = c.esp + 0x18u;  // 0074F9A5 add esp, 0x18
    c.edi = Pop(c);  // 0074F9A8 pop edi
    c.esi = Pop(c);  // 0074F9A9 pop esi
    W32(c.fs_base, c.ecx);  // 0074F9AA mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 0074F9B1 pop ebp
    c.esp = c.esp + 0x34u;  // 0074F9B2 add esp, 0x34
    return Ret(c);  // 0074F9B5 ret
}

// BroLvl_eiledorf_StartThread_ent_str_f_ORAN_WaitTill_left_nb_effect (0074F9C0): calls Scr_StartThread_ent_str_f_ORAN ("left_nb_effect"), Scr_WaitTill, the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("nb_center_trigger"), Scr_WaitTill, BroLvl_eiledorf_StartLevelThreads, the script interface's GScr_GetEntArray ("nb_center_bomb"), the script interface's GScr_GetEntArray ("nb_center"), the script interface's Ent_SetRefFlagEF, the script interface's GScr_GetEntArray ("nb_center_trigger"), the script interface's GScr_Delete, the script interface's GScr_PlaySound ("plant_bomb"), BroLvl_eiledorf_Wait_742AD0, the script interface's GScr_Delete, the script interface's GScr_PlaySound ("nebelwerfer_death"), the script interface's GScr_PlaySound ("vehicle_explode"), the script interface's GScr_SetModel ("vehicles/german/nebelwerfer/nebelwerfer_d1"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, the script interface's ScrEnt_GetOrigin, BroLvl_eiledorf_GetCvarInt_RadiusDamage_g_player_maxhealth, the script interface's ScrEnt_GetOrigin, BroLvl_eiledorf_IsAlive_GetOrigin_default, the script interface's GScr_GetEntArray ("nb_center_hurt"), the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_SetOrigin, Scr_HashName ("center_nebel_killed"), the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0xE5F2EDC7, 0x44AF0000, 0x40400000, 0x3F0CCCCD); sets to 1 the bytes +0x944, +0x88D of an object it holds (the level object for a notify); threads of BroLvl_eilendorf_NebelFire; in an SEH frame, its script strings released
void BroLvl_eiledorf_StartThread_ent_str_f_ORAN_WaitTill_left_nb_effect(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0074F9C0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0074F9C6 push 0xFFFFFFFF
    Push(c, 0x366A6Au);  // 0074F9C8 push 0x366A6A
    Push(c, c.eax);  // 0074F9CD push eax
    c.eax = R32(0x922030u);  // 0074F9CE mov eax, [0x00922030]
    W32(c.fs_base, c.esp);  // 0074F9D3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 0074F9DA sub esp, 0x30
    ua = c.eax;
    Push(c, c.ebp);  // 0074F9DF push ebp
    Push(c, c.esi);  // 0074F9E0 push esi
    Push(c, c.edi);  // 0074F9E1 push edi
    if (ua != 0) {  // 0074F9E2 jz 0x0074F9E9
        c.esi = c.eax + 0x4u;  // 0074F9E4 lea esi, [eax+0x04]
        goto loc_0074F9EB;  // 0074F9E7 jmp 0x0074F9EB
    }
    c.esi = 0u;  // 0074F9E9 xor esi, esi
loc_0074F9EB:
    Push(c, 0x81F538u);  // 0074F9EB push 0x81F538
    c.ecx = c.esp + 0x14u;  // 0074F9F0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074F9F9);  // 0074F9F4 call 0x0011EB50
    c.edx = R32(c.esi);  // 0074F9F9 mov edx, [esi]
    c.ecx = c.esp + 0xCu;  // 0074F9FB lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0074F9FF push ecx
    Push(c, c.eax);  // 0074FA00 push eax
    Push(c, c.ecx);  // 0074FA01 push ecx
    c.eax = c.esp;  // 0074FA02 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0074FA04 mov [esp+0x20], esp
    Push(c, 0x749CD0u);  // 0074FA08 push 0x749CD0
    Push(c, 0x0u);  // 0074FA0D push 0x00
    Push(c, 0x0u);  // 0074FA0F push 0x00
    Push(c, 0x0u);  // 0074FA11 push 0x00
    Push(c, 0x0u);  // 0074FA13 push 0x00
    W32(c.esp + 0x64u, 0x0u);  // 0074FA15 mov dword ptr [esp+0x64], 0x00
    W32(c.esp + 0x2Cu, 0xE5F2EDC7u);  // 0074FA1D mov dword ptr [esp+0x2C], 0xE5F2EDC7
    W32(c.eax, c.edx);  // 0074FA25 mov [eax], edx
    CallAt(c, 0x004B0850, 0x0074FA2C);  // 0074FA27 call 0x004B0850
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0074FA2C or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x20u;  // 0074FA2F add esp, 0x20
    c.ecx = c.esp + 0x10u;  // 0074FA32 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.ebp);  // 0074FA36 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x0074FA3F);  // 0074FA3A call 0x0011D640
    c.eax = R32(0x922030u);  // 0074FA3F mov eax, [0x00922030]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x96Bu)));  // 0074FA44 mov cl, byte ptr [eax+0x96B]
    if ((c.ecx & 0xFF) == 0) {  // 0074FA4C jnz 0x0074FA6D
        c.eax = R32(c.eax + 0x4u);  // 0074FA4E mov eax, [eax+0x04]
        c.ecx = 0xE52479D1u;  // 0074FA51 mov ecx, 0xE52479D1
        Push(c, c.ecx);  // 0074FA56 push ecx
        Push(c, c.ecx);  // 0074FA57 push ecx
        c.ecx = c.esp;  // 0074FA58 mov ecx, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0074FA5A mov [esp+0x1C], esp
        W32(c.ecx, c.eax);  // 0074FA5E mov [ecx], eax
        CallAt(c, 0x0011E570, 0x0074FA65);  // 0074FA60 call 0x0011E570
        c.eax = R32(0x922030u);  // 0074FA65 mov eax, [0x00922030]
        c.esp = c.esp + 0x8u;  // 0074FA6A add esp, 0x08
    }
    if (c.eax != 0) {  // 0074FA6F jz 0x0074FA76
        c.eax = c.eax + 0x4u;  // 0074FA71 add eax, 0x04
        goto loc_0074FA78;  // 0074FA74 jmp 0x0074FA78
    }
    c.eax = 0u;  // 0074FA76 xor eax, eax
loc_0074FA78:
    c.eax = R32(c.eax);  // 0074FA78 mov eax, [eax]
    Push(c, 0xE5F2EDC7u);  // 0074FA7A push 0xE5F2EDC7
    Push(c, c.eax);  // 0074FA7F push eax
    CallAt(c, R32(0x9221A4u), 0x0074FA86);  // 0074FA80 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0074FA86 add esp, 0x08
    Push(c, 0x81F7DCu);  // 0074FA89 push 0x81F7DC
    c.ecx = c.esp + 0x10u;  // 0074FA8E lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074FA97);  // 0074FA92 call 0x0011EB50
    Push(c, 0x0u);  // 0074FA97 push 0x00
    Push(c, 0x0u);  // 0074FA99 push 0x00
    Push(c, 0x0u);  // 0074FA9B push 0x00
    c.ecx = c.esp + 0x18u;  // 0074FA9D lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0074FAA1 push 0xD786B4C
    Push(c, c.ecx);  // 0074FAA6 push ecx
    W32(c.esp + 0x58u, 0x1u);  // 0074FAA7 mov dword ptr [esp+0x58], 0x01
    CallAt(c, R32(0x9221C4u), 0x0074FAB5);  // 0074FAAF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0074FAB5 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0074FAB8 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0074FABC mov esi, eax
    W32(c.esp + 0x44u, c.ebp);  // 0074FABE mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x0074FAC7);  // 0074FAC2 call 0x0011D640
    Push(c, c.esi);  // 0074FAC7 push esi
    CallAt(c, R32(0x922214u), 0x0074FACE);  // 0074FAC8 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0074FACE add esp, 0x04
    if (c.eax != 0) {  // 0074FAD3 jz 0x0074FAEC
        c.eax = 0xE2A210CFu;  // 0074FAD5 mov eax, 0xE2A210CF
        Push(c, c.eax);  // 0074FADA push eax
        Push(c, c.ecx);  // 0074FADB push ecx
        c.eax = c.esp;  // 0074FADC mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0074FADE mov [esp+0x1C], esp
        W32(c.eax, c.esi);  // 0074FAE2 mov [eax], esi
        CallAt(c, 0x0011E570, 0x0074FAE9);  // 0074FAE4 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0074FAE9 add esp, 0x08
    }
    c.edx = R32(0x922030u);  // 0074FAEC mov edx, [0x00922030]
    W8(c.edx + 0x944u, uint8_t(0x1u));  // 0074FAF2 mov byte ptr [edx+0x944], 0x01
    c.eax = R32(0x922030u);  // 0074FAF9 mov eax, [0x00922030]
    if (c.eax != 0) {  // 0074FB00 jz 0x0074FB07
        c.ecx = c.eax + 0x4u;  // 0074FB02 lea ecx, [eax+0x04]
        goto loc_0074FB09;  // 0074FB05 jmp 0x0074FB09
    }
    c.ecx = 0u;  // 0074FB07 xor ecx, ecx
loc_0074FB09:
    Push(c, c.ecx);  // 0074FB09 push ecx
    c.ecx = R32(c.ecx);  // 0074FB0A mov ecx, [ecx]
    c.eax = c.esp;  // 0074FB0C mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0074FB0E mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0074FB12 mov [eax], ecx
    CallAt(c, 0x0074D910, 0x0074FB19);  // 0074FB14 call 0x0074D910
    c.esp = c.esp + 0x4u;  // 0074FB19 add esp, 0x04
    Push(c, 0x81E39Cu);  // 0074FB1C push 0x81E39C
    c.ecx = c.esp + 0x10u;  // 0074FB21 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074FB2A);  // 0074FB25 call 0x0011EB50
    Push(c, 0x0u);  // 0074FB2A push 0x00
    Push(c, 0x0u);  // 0074FB2C push 0x00
    Push(c, 0x0u);  // 0074FB2E push 0x00
    c.edx = c.esp + 0x18u;  // 0074FB30 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0074FB34 push 0xD786B4C
    Push(c, c.edx);  // 0074FB39 push edx
    W32(c.esp + 0x58u, 0x2u);  // 0074FB3A mov dword ptr [esp+0x58], 0x02
    CallAt(c, R32(0x9221C4u), 0x0074FB48);  // 0074FB42 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0074FB48 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0074FB4B lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 0074FB4F mov edi, eax
    W32(c.esp + 0x44u, c.ebp);  // 0074FB51 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x0074FB5A);  // 0074FB55 call 0x0011D640
    Push(c, c.edi);  // 0074FB5A push edi
    CallAt(c, R32(0x922214u), 0x0074FB61);  // 0074FB5B call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0074FB61 add esp, 0x04
    if (c.eax == 0) goto loc_0074FEB7;  // 0074FB66 jz 0x0074FEB7
    Push(c, 0x81E3ACu);  // 0074FB6C push 0x81E3AC
    c.ecx = c.esp + 0x10u;  // 0074FB71 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074FB7A);  // 0074FB75 call 0x0011EB50
    Push(c, 0x0u);  // 0074FB7A push 0x00
    Push(c, 0x0u);  // 0074FB7C push 0x00
    Push(c, 0x0u);  // 0074FB7E push 0x00
    c.eax = c.esp + 0x18u;  // 0074FB80 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0074FB84 push 0xD786B4C
    Push(c, c.eax);  // 0074FB89 push eax
    W32(c.esp + 0x58u, 0x3u);  // 0074FB8A mov dword ptr [esp+0x58], 0x03
    CallAt(c, R32(0x9221C4u), 0x0074FB98);  // 0074FB92 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0074FB98 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0074FB9B lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0074FB9F mov esi, eax
    W32(c.esp + 0x44u, c.ebp);  // 0074FBA1 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x0074FBAA);  // 0074FBA5 call 0x0011D640
    Push(c, c.esi);  // 0074FBAA push esi
    CallAt(c, R32(0x922214u), 0x0074FBB1);  // 0074FBAB call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0074FBB1 add esp, 0x04
    if (c.eax == 0) goto loc_0074FEB7;  // 0074FBB6 jz 0x0074FEB7
    Push(c, 0x0u);  // 0074FBBC push 0x00
    Push(c, c.edi);  // 0074FBBE push edi
    CallAt(c, R32(0x922544u), 0x0074FBC5);  // 0074FBBF call [0x00922544]
    c.esp = c.esp + 0x8u;  // 0074FBC5 add esp, 0x08
    Push(c, 0x81F7DCu);  // 0074FBC8 push 0x81F7DC
    c.ecx = c.esp + 0x10u;  // 0074FBCD lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074FBD6);  // 0074FBD1 call 0x0011EB50
    Push(c, 0x0u);  // 0074FBD6 push 0x00
    Push(c, 0x0u);  // 0074FBD8 push 0x00
    Push(c, 0x0u);  // 0074FBDA push 0x00
    c.ecx = c.esp + 0x18u;  // 0074FBDC lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0074FBE0 push 0xD786B4C
    Push(c, c.ecx);  // 0074FBE5 push ecx
    W32(c.esp + 0x58u, 0x4u);  // 0074FBE6 mov dword ptr [esp+0x58], 0x04
    CallAt(c, R32(0x9221C4u), 0x0074FBF4);  // 0074FBEE call [0x009221C4]
    Push(c, c.eax);  // 0074FBF4 push eax
    CallAt(c, R32(0x922540u), 0x0074FBFB);  // 0074FBF5 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 0074FBFB add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 0074FBFE lea ecx, [esp+0x0C]
    W32(c.esp + 0x44u, c.ebp);  // 0074FC02 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x0074FC0B);  // 0074FC06 call 0x0011D640
    Push(c, 0x7FFCB4u);  // 0074FC0B push 0x7FFCB4
    c.ecx = c.esp + 0x10u;  // 0074FC10 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074FC19);  // 0074FC14 call 0x0011EB50
    Push(c, 0x0u);  // 0074FC19 push 0x00
    Push(c, 0x0u);  // 0074FC1B push 0x00
    Push(c, 0x0u);  // 0074FC1D push 0x00
    c.edx = c.esp + 0x18u;  // 0074FC1F lea edx, [esp+0x18]
    Push(c, c.edx);  // 0074FC23 push edx
    Push(c, c.edi);  // 0074FC24 push edi
    W32(c.esp + 0x58u, 0x5u);  // 0074FC25 mov dword ptr [esp+0x58], 0x05
    CallAt(c, R32(0x9221DCu), 0x0074FC33);  // 0074FC2D call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0074FC33 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0074FC36 lea ecx, [esp+0x0C]
    W32(c.esp + 0x44u, c.ebp);  // 0074FC3A mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x0074FC43);  // 0074FC3E call 0x0011D640
    Push(c, c.ecx);  // 0074FC43 push ecx
    c.eax = c.esp;  // 0074FC44 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0074FC46 mov [esp+0x18], esp
    W32(c.eax, 0x8u);  // 0074FC4A mov dword ptr [eax], 0x08
    CallAt(c, 0x00742AD0, 0x0074FC55);  // 0074FC50 call 0x00742AD0
    Push(c, c.edi);  // 0074FC55 push edi
    CallAt(c, R32(0x922540u), 0x0074FC5C);  // 0074FC56 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 0074FC5C add esp, 0x08
    Push(c, 0x80280Cu);  // 0074FC5F push 0x80280C
    c.ecx = c.esp + 0x10u;  // 0074FC64 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074FC6D);  // 0074FC68 call 0x0011EB50
    Push(c, 0x0u);  // 0074FC6D push 0x00
    Push(c, 0x0u);  // 0074FC6F push 0x00
    Push(c, 0x0u);  // 0074FC71 push 0x00
    c.eax = c.esp + 0x18u;  // 0074FC73 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0074FC77 push eax
    Push(c, c.esi);  // 0074FC78 push esi
    W32(c.esp + 0x58u, 0x6u);  // 0074FC79 mov dword ptr [esp+0x58], 0x06
    CallAt(c, R32(0x9221DCu), 0x0074FC87);  // 0074FC81 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0074FC87 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0074FC8A lea ecx, [esp+0x0C]
    W32(c.esp + 0x44u, c.ebp);  // 0074FC8E mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x0074FC97);  // 0074FC92 call 0x0011D640
    Push(c, 0x7F4E40u);  // 0074FC97 push 0x7F4E40
    c.ecx = c.esp + 0x10u;  // 0074FC9C lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074FCA5);  // 0074FCA0 call 0x0011EB50
    Push(c, 0x0u);  // 0074FCA5 push 0x00
    Push(c, 0x0u);  // 0074FCA7 push 0x00
    Push(c, 0x0u);  // 0074FCA9 push 0x00
    c.ecx = c.esp + 0x18u;  // 0074FCAB lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0074FCAF push ecx
    Push(c, c.esi);  // 0074FCB0 push esi
    W32(c.esp + 0x58u, 0x7u);  // 0074FCB1 mov dword ptr [esp+0x58], 0x07
    CallAt(c, R32(0x9221DCu), 0x0074FCBF);  // 0074FCB9 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0074FCBF add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0074FCC2 lea ecx, [esp+0x0C]
    W32(c.esp + 0x44u, c.ebp);  // 0074FCC6 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x0074FCCF);  // 0074FCCA call 0x0011D640
    Push(c, 0x81E3C8u);  // 0074FCCF push 0x81E3C8
    c.ecx = c.esp + 0x10u;  // 0074FCD4 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074FCDD);  // 0074FCD8 call 0x0011EB50
    Push(c, 0x0u);  // 0074FCDD push 0x00
    c.edx = c.esp + 0x10u;  // 0074FCDF lea edx, [esp+0x10]
    Push(c, c.edx);  // 0074FCE3 push edx
    Push(c, c.esi);  // 0074FCE4 push esi
    W32(c.esp + 0x50u, 0x8u);  // 0074FCE5 mov dword ptr [esp+0x50], 0x08
    CallAt(c, R32(0x922548u), 0x0074FCF3);  // 0074FCED call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0074FCF3 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0074FCF6 lea ecx, [esp+0x0C]
    W32(c.esp + 0x44u, c.ebp);  // 0074FCFA mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x0074FD03);  // 0074FCFE call 0x0011D640
    c.eax = c.esp + 0x18u;  // 0074FD03 lea eax, [esp+0x18]
    Push(c, c.esi);  // 0074FD07 push esi
    Push(c, c.eax);  // 0074FD08 push eax
    CallAt(c, R32(0x922B20u), 0x0074FD0F);  // 0074FD09 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0074FD0F mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 0074FD11 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0074FD15 mov edx, [eax+0x04]
    Push(c, 0x44AF0000u);  // 0074FD18 push 0x44AF0000
    c.ecx = c.esp + 0x30u;  // 0074FD1D lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0074FD21 push ecx
    W32(c.esp + 0x38u, c.edx);  // 0074FD22 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 0074FD26 mov eax, [eax+0x08]
    Push(c, 0x40400000u);  // 0074FD29 push 0x40400000
    Push(c, 0x3F0CCCCDu);  // 0074FD2E push 0x3F0CCCCD
    W32(c.esp + 0x44u, c.eax);  // 0074FD33 mov [esp+0x44], eax
    CallAt(c, R32(0x922444u), 0x0074FD3D);  // 0074FD37 call [0x00922444]
    c.edx = c.esp + 0x3Cu;  // 0074FD3D lea edx, [esp+0x3C]
    Push(c, c.esi);  // 0074FD41 push esi
    Push(c, c.edx);  // 0074FD42 push edx
    CallAt(c, R32(0x922B20u), 0x0074FD49);  // 0074FD43 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0074FD49 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0074FD4B mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0074FD4E mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.ecx);  // 0074FD51 mov [esp+0x38], ecx
    LoadSS(c, 2, R32(c.esp + 0x38u));  // 0074FD55 movss xmm2, dword ptr [esp+0x38]
    W32(c.esp + 0x3Cu, c.edx);  // 0074FD5B mov [esp+0x3C], edx
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 0074FD5F movss xmm1, dword ptr [esp+0x3C]
    W32(c.esp + 0x40u, c.eax);  // 0074FD65 mov [esp+0x40], eax
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 0074FD69 movss xmm0, dword ptr [esp+0x40]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7E5BF4u));  // 0074FD6F addss xmm0, [0x007E5BF4]
    c.esp = c.esp + 0x14u;  // 0074FD77 add esp, 0x14
    W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 0074FD7A movss [esp+0x24], xmm2
    c.edx = R32(c.esp + 0x24u);  // 0074FD80 mov edx, [esp+0x24]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0074FD84 movss [esp+0x28], xmm1
    c.eax = R32(c.esp + 0x28u);  // 0074FD8A mov eax, [esp+0x28]
    c.ecx = c.esp;  // 0074FD8E mov ecx, esp
    W32(c.ecx, c.edx);  // 0074FD90 mov [ecx], edx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0074FD92 movss [esp+0x2C], xmm0
    c.edx = R32(c.esp + 0x2Cu);  // 0074FD98 mov edx, [esp+0x2C]
    W32(c.ecx + 0x4u, c.eax);  // 0074FD9C mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.edx);  // 0074FD9F mov [ecx+0x08], edx
    CallAt(c, 0x00747580, 0x0074FDA7);  // 0074FDA2 call 0x00747580
    c.eax = R32(0x922030u);  // 0074FDA7 mov eax, [0x00922030]
    c.esp = c.esp + 0xCu;  // 0074FDAC add esp, 0x0C
    if (c.eax != 0) {  // 0074FDB1 jz 0x0074FDB8
        c.edi = c.eax + 0x4u;  // 0074FDB3 lea edi, [eax+0x04]
        goto loc_0074FDBA;  // 0074FDB6 jmp 0x0074FDBA
    }
    c.edi = 0u;  // 0074FDB8 xor edi, edi
loc_0074FDBA:
    LoadSS(c, 0, R32(0x7E5C14u));  // 0074FDBA movss xmm0, dword ptr [0x007E5C14]
    Push(c, c.ecx);  // 0074FDC2 push ecx
    c.eax = c.esp;  // 0074FDC3 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0074FDC5 mov [esp+0x18], esp
    Push(c, c.ecx);  // 0074FDC9 push ecx
    W32(c.eax, 0x5u);  // 0074FDCA mov dword ptr [eax], 0x05
    c.eax = c.esp;  // 0074FDD0 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0074FDD2 mov [esp+0x1C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 0074FDD6 movss [eax], xmm0
    c.eax = c.esp + 0x2Cu;  // 0074FDDA lea eax, [esp+0x2C]
    Push(c, c.esi);  // 0074FDDE push esi
    Push(c, c.eax);  // 0074FDDF push eax
    CallAt(c, R32(0x922B20u), 0x0074FDE6);  // 0074FDE0 call [0x00922B20]
    c.edx = R32(c.eax);  // 0074FDE6 mov edx, [eax]
    Push(c, c.ecx);  // 0074FDE8 push ecx
    c.ecx = c.esp;  // 0074FDE9 mov ecx, esp
    W32(c.ecx, c.edx);  // 0074FDEB mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0074FDED mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0074FDF0 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0074FDF3 mov [ecx+0x04], edx
    Push(c, c.ecx);  // 0074FDF6 push ecx
    W32(c.ecx + 0x8u, c.eax);  // 0074FDF7 mov [ecx+0x08], eax
    c.ecx = R32(c.edi);  // 0074FDFA mov ecx, [edi]
    c.eax = c.esp;  // 0074FDFC mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0074FDFE mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 0074FE02 mov [eax], ecx
    CallAt(c, 0x007450E0, 0x0074FE09);  // 0074FE04 call 0x007450E0
    c.esp = c.esp + 0x18u;  // 0074FE09 add esp, 0x18
    Push(c, 0x81F7CCu);  // 0074FE0C push 0x81F7CC
    c.ecx = c.esp + 0x10u;  // 0074FE11 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074FE1A);  // 0074FE15 call 0x0011EB50
    Push(c, 0x0u);  // 0074FE1A push 0x00
    Push(c, 0x0u);  // 0074FE1C push 0x00
    Push(c, 0x0u);  // 0074FE1E push 0x00
    c.edx = c.esp + 0x18u;  // 0074FE20 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0074FE24 push 0xD786B4C
    Push(c, c.edx);  // 0074FE29 push edx
    W32(c.esp + 0x58u, 0x9u);  // 0074FE2A mov dword ptr [esp+0x58], 0x09
    CallAt(c, R32(0x9221C4u), 0x0074FE38);  // 0074FE32 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0074FE38 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0074FE3B lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0074FE3F mov esi, eax
    W32(c.esp + 0x44u, c.ebp);  // 0074FE41 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x0074FE4A);  // 0074FE45 call 0x0011D640
    c.eax = c.esp + 0x30u;  // 0074FE4A lea eax, [esp+0x30]
    Push(c, c.esi);  // 0074FE4E push esi
    Push(c, c.eax);  // 0074FE4F push eax
    CallAt(c, R32(0x922B20u), 0x0074FE56);  // 0074FE50 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0074FE56 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0074FE58 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0074FE5B mov eax, [eax+0x08]
    W32(c.esp + 0x20u, c.ecx);  // 0074FE5E mov [esp+0x20], ecx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0074FE62 movss xmm0, dword ptr [esp+0x20]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0074FE68 movss [esp+0x2C], xmm0
    Push(c, c.ecx);  // 0074FE6E push ecx
    W32(c.esp + 0x28u, c.edx);  // 0074FE6F mov [esp+0x28], edx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0074FE73 movss xmm0, dword ptr [esp+0x28]
    c.edx = R32(c.esp + 0x30u);  // 0074FE79 mov edx, [esp+0x30]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0074FE7D movss [esp+0x34], xmm0
    W32(c.esp + 0x2Cu, c.eax);  // 0074FE83 mov [esp+0x2C], eax
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 0074FE87 movss xmm0, dword ptr [esp+0x2C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBE8u));  // 0074FE8D addss xmm0, [0x0083EBE8]
    c.eax = R32(c.esp + 0x34u);  // 0074FE95 mov eax, [esp+0x34]
    c.ecx = c.esp;  // 0074FE99 mov ecx, esp
    W32(c.ecx, c.edx);  // 0074FE9B mov [ecx], edx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0074FE9D movss [esp+0x38], xmm0
    c.edx = R32(c.esp + 0x38u);  // 0074FEA3 mov edx, [esp+0x38]
    W32(c.ecx + 0x4u, c.eax);  // 0074FEA7 mov [ecx+0x04], eax
    Push(c, c.esi);  // 0074FEAA push esi
    W32(c.ecx + 0x8u, c.edx);  // 0074FEAB mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x0074FEB4);  // 0074FEAE call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 0074FEB4 add esp, 0x10
loc_0074FEB7:
    c.eax = R32(0x922030u);  // 0074FEB7 mov eax, [0x00922030]
    W8(c.eax + 0x88Du, uint8_t(0x1u));  // 0074FEBC mov byte ptr [eax+0x88D], 0x01
    c.esi = R32(0x922030u);  // 0074FEC3 mov esi, [0x00922030]
    c.ecx = c.esp + 0x14u;  // 0074FEC9 lea ecx, [esp+0x14]
    Push(c, 0x81F78Cu);  // 0074FECD push 0x81F78C
    Push(c, c.ecx);  // 0074FED2 push ecx
    c.esi = c.esi + 0x4u;  // 0074FED3 add esi, 0x04
    CallAt(c, 0x0011D890, 0x0074FEDB);  // 0074FED6 call 0x0011D890
    c.edx = R32(c.eax);  // 0074FEDB mov edx, [eax]
    c.eax = R32(c.esi);  // 0074FEDD mov eax, [esi]
    Push(c, c.edx);  // 0074FEDF push edx
    Push(c, c.eax);  // 0074FEE0 push eax
    CallAt(c, R32(0x9221A4u), 0x0074FEE7);  // 0074FEE1 call [0x009221A4]
    c.eax = R32(0x922030u);  // 0074FEE7 mov eax, [0x00922030]
    c.esp = c.esp + 0x10u;  // 0074FEEC add esp, 0x10
    if (c.eax != 0) {  // 0074FEF1 jz 0x0074FEF8
        c.eax = c.eax + 0x4u;  // 0074FEF3 add eax, 0x04
        goto loc_0074FEFA;  // 0074FEF6 jmp 0x0074FEFA
    }
    c.eax = 0u;  // 0074FEF8 xor eax, eax
loc_0074FEFA:
    c.esi = R32(c.eax);  // 0074FEFA mov esi, [eax]
    Push(c, 0xCu);  // 0074FEFC push 0x0C
    CallAt(c, R32(0x922928u), 0x0074FF04);  // 0074FEFE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0074FF04 add esp, 0x04
    if (c.eax != 0) {  // 0074FF09 jz 0x0074FF1D
        W32(c.eax, 0x7F5BA0u);  // 0074FF0B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x73DF70u);  // 0074FF11 mov dword ptr [eax+0x04], 0x73DF70
        W32(c.eax + 0x8u, c.esi);  // 0074FF18 mov [eax+0x08], esi
        goto loc_0074FF1F;  // 0074FF1B jmp 0x0074FF1F
    }
    c.eax = 0u;  // 0074FF1D xor eax, eax
loc_0074FF1F:
    Push(c, 0x0u);  // 0074FF1F push 0x00
    Push(c, c.eax);  // 0074FF21 push eax
    Push(c, c.esi);  // 0074FF22 push esi
    Push(c, 0x0u);  // 0074FF23 push 0x00
    Push(c, 0x0u);  // 0074FF25 push 0x00
    Push(c, 0x0u);  // 0074FF27 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0074FF2F);  // 0074FF29 call [0x0092216C]
    c.ecx = R32(c.esp + 0x54u);  // 0074FF2F mov ecx, [esp+0x54]
    c.esp = c.esp + 0x18u;  // 0074FF33 add esp, 0x18
    c.edi = Pop(c);  // 0074FF36 pop edi
    c.esi = Pop(c);  // 0074FF37 pop esi
    W32(c.fs_base, c.ecx);  // 0074FF38 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 0074FF3F pop ebp
    c.esp = c.esp + 0x3Cu;  // 0074FF40 add esp, 0x3C
    return Ret(c);  // 0074FF43 ret
}

// BroLvl_eiledorf_WaitTill_QueueNotify_nb_right_trigger (0074FF50): calls Scr_WaitTill, the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("nb_right_trigger"), Scr_WaitTill, BroLvl_eiledorf_StartLevelThreads, the script interface's GScr_GetEntArray ("nb_right_bomb"), the script interface's GScr_GetEntArray ("nb_right"), the script interface's Ent_SetRefFlagEF, the script interface's GScr_GetEntArray ("nb_right_trigger"), the script interface's GScr_Delete, the script interface's GScr_PlaySound ("plant_bomb"), BroLvl_eiledorf_Wait_742AD0, the script interface's GScr_Delete, the script interface's GScr_PlaySound ("nebelwerfer_death"), the script interface's GScr_PlaySound ("vehicle_explode"), the script interface's GScr_SetModel ("vehicles/german/nebelwerfer/nebelwerfer_d1"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, the script interface's ScrEnt_GetOrigin, BroLvl_eiledorf_GetCvarInt_RadiusDamage_g_player_maxhealth, the script interface's ScrEnt_GetOrigin, BroLvl_eiledorf_IsAlive_GetOrigin_default, the script interface's GScr_GetEntArray ("nb_right_hurt"), the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_SetOrigin, Scr_HashName ("right_nebel_killed"), the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0x5AC4B87F, 0x44AF0000, 0x40400000, 0x3F0CCCCD); sets to 1 the bytes +0x9A8, +0x994 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_eiledorf_WaitTill_QueueNotify_nb_right_trigger(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0074FF50 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0074FF56 push 0xFFFFFFFF
    Push(c, 0x366ABCu);  // 0074FF58 push 0x366ABC
    Push(c, c.eax);  // 0074FF5D push eax
    c.eax = R32(0x922030u);  // 0074FF5E mov eax, [0x00922030]
    W32(c.fs_base, c.esp);  // 0074FF63 mov fs:[0x00000000], esp
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x999u)));  // 0074FF6A mov cl, byte ptr [eax+0x999]
    c.esp = c.esp - 0x28u;  // 0074FF70 sub esp, 0x28
    ua = (c.ecx & 0xFF);
    Push(c, c.ebp);  // 0074FF75 push ebp
    Push(c, c.esi);  // 0074FF76 push esi
    Push(c, c.edi);  // 0074FF77 push edi
    if (ua == 0) {  // 0074FF78 jnz 0x0074FF99
        c.eax = R32(c.eax + 0x4u);  // 0074FF7A mov eax, [eax+0x04]
        c.ecx = 0x8953450Bu;  // 0074FF7D mov ecx, 0x8953450B
        Push(c, c.ecx);  // 0074FF82 push ecx
        Push(c, c.ecx);  // 0074FF83 push ecx
        c.ecx = c.esp;  // 0074FF84 mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 0074FF86 mov [esp+0x14], esp
        W32(c.ecx, c.eax);  // 0074FF8A mov [ecx], eax
        CallAt(c, 0x0011E570, 0x0074FF91);  // 0074FF8C call 0x0011E570
        c.eax = R32(0x922030u);  // 0074FF91 mov eax, [0x00922030]
        c.esp = c.esp + 0x8u;  // 0074FF96 add esp, 0x08
    }
    if (c.eax != 0) {  // 0074FF9B jz 0x0074FFA2
        c.eax = c.eax + 0x4u;  // 0074FF9D add eax, 0x04
        goto loc_0074FFA4;  // 0074FFA0 jmp 0x0074FFA4
    }
    c.eax = 0u;  // 0074FFA2 xor eax, eax
loc_0074FFA4:
    c.eax = R32(c.eax);  // 0074FFA4 mov eax, [eax]
    Push(c, 0x5AC4B87Fu);  // 0074FFA6 push 0x5AC4B87F
    Push(c, c.eax);  // 0074FFAB push eax
    CallAt(c, R32(0x9221A4u), 0x0074FFB2);  // 0074FFAC call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0074FFB2 add esp, 0x08
    Push(c, 0x81F800u);  // 0074FFB5 push 0x81F800
    c.ecx = c.esp + 0x10u;  // 0074FFBA lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074FFC3);  // 0074FFBE call 0x0011EB50
    Push(c, 0x0u);  // 0074FFC3 push 0x00
    Push(c, 0x0u);  // 0074FFC5 push 0x00
    Push(c, 0x0u);  // 0074FFC7 push 0x00
    c.ecx = c.esp + 0x18u;  // 0074FFC9 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0074FFCD push 0xD786B4C
    Push(c, c.ecx);  // 0074FFD2 push ecx
    W32(c.esp + 0x50u, 0x0u);  // 0074FFD3 mov dword ptr [esp+0x50], 0x00
    CallAt(c, R32(0x9221C4u), 0x0074FFE1);  // 0074FFDB call [0x009221C4]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0074FFE1 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0074FFE4 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0074FFE7 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0074FFEB mov esi, eax
    W32(c.esp + 0x3Cu, c.ebp);  // 0074FFED mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x0074FFF6);  // 0074FFF1 call 0x0011D640
    Push(c, c.esi);  // 0074FFF6 push esi
    CallAt(c, R32(0x922214u), 0x0074FFFD);  // 0074FFF7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0074FFFD add esp, 0x04
    if (c.eax != 0) {  // 00750002 jz 0x0075001B
        c.eax = 0xE2A210CFu;  // 00750004 mov eax, 0xE2A210CF
        Push(c, c.eax);  // 00750009 push eax
        Push(c, c.ecx);  // 0075000A push ecx
        c.eax = c.esp;  // 0075000B mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 0075000D mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 00750011 mov [eax], esi
        CallAt(c, 0x0011E570, 0x00750018);  // 00750013 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00750018 add esp, 0x08
    }
    c.edx = R32(0x922030u);  // 0075001B mov edx, [0x00922030]
    W8(c.edx + 0x9A8u, uint8_t(0x1u));  // 00750021 mov byte ptr [edx+0x9A8], 0x01
    c.eax = R32(0x922030u);  // 00750028 mov eax, [0x00922030]
    if (c.eax != 0) {  // 0075002F jz 0x00750036
        c.ecx = c.eax + 0x4u;  // 00750031 lea ecx, [eax+0x04]
        goto loc_00750038;  // 00750034 jmp 0x00750038
    }
    c.ecx = 0u;  // 00750036 xor ecx, ecx
loc_00750038:
    Push(c, c.ecx);  // 00750038 push ecx
    c.ecx = R32(c.ecx);  // 00750039 mov ecx, [ecx]
    c.eax = c.esp;  // 0075003B mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0075003D mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 00750041 mov [eax], ecx
    CallAt(c, 0x0074D910, 0x00750048);  // 00750043 call 0x0074D910
    c.esp = c.esp + 0x4u;  // 00750048 add esp, 0x04
    Push(c, 0x81E380u);  // 0075004B push 0x81E380
    c.ecx = c.esp + 0x10u;  // 00750050 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00750059);  // 00750054 call 0x0011EB50
    Push(c, 0x0u);  // 00750059 push 0x00
    Push(c, 0x0u);  // 0075005B push 0x00
    Push(c, 0x0u);  // 0075005D push 0x00
    c.edx = c.esp + 0x18u;  // 0075005F lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00750063 push 0xD786B4C
    Push(c, c.edx);  // 00750068 push edx
    W32(c.esp + 0x50u, 0x1u);  // 00750069 mov dword ptr [esp+0x50], 0x01
    CallAt(c, R32(0x9221C4u), 0x00750077);  // 00750071 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00750077 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0075007A lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 0075007E mov edi, eax
    W32(c.esp + 0x3Cu, c.ebp);  // 00750080 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x00750089);  // 00750084 call 0x0011D640
    Push(c, c.edi);  // 00750089 push edi
    CallAt(c, R32(0x922214u), 0x00750090);  // 0075008A call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00750090 add esp, 0x04
    if (c.eax == 0) goto loc_007503E6;  // 00750095 jz 0x007503E6
    Push(c, 0x81E390u);  // 0075009B push 0x81E390
    c.ecx = c.esp + 0x10u;  // 007500A0 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007500A9);  // 007500A4 call 0x0011EB50
    Push(c, 0x0u);  // 007500A9 push 0x00
    Push(c, 0x0u);  // 007500AB push 0x00
    Push(c, 0x0u);  // 007500AD push 0x00
    c.eax = c.esp + 0x18u;  // 007500AF lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 007500B3 push 0xD786B4C
    Push(c, c.eax);  // 007500B8 push eax
    W32(c.esp + 0x50u, 0x2u);  // 007500B9 mov dword ptr [esp+0x50], 0x02
    CallAt(c, R32(0x9221C4u), 0x007500C7);  // 007500C1 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007500C7 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 007500CA lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 007500CE mov esi, eax
    W32(c.esp + 0x3Cu, c.ebp);  // 007500D0 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x007500D9);  // 007500D4 call 0x0011D640
    Push(c, c.esi);  // 007500D9 push esi
    CallAt(c, R32(0x922214u), 0x007500E0);  // 007500DA call [0x00922214]
    c.esp = c.esp + 0x4u;  // 007500E0 add esp, 0x04
    if (c.eax == 0) goto loc_007503E6;  // 007500E5 jz 0x007503E6
    Push(c, 0x0u);  // 007500EB push 0x00
    Push(c, c.edi);  // 007500ED push edi
    CallAt(c, R32(0x922544u), 0x007500F4);  // 007500EE call [0x00922544]
    c.esp = c.esp + 0x8u;  // 007500F4 add esp, 0x08
    Push(c, 0x81F800u);  // 007500F7 push 0x81F800
    c.ecx = c.esp + 0x10u;  // 007500FC lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00750105);  // 00750100 call 0x0011EB50
    Push(c, 0x0u);  // 00750105 push 0x00
    Push(c, 0x0u);  // 00750107 push 0x00
    Push(c, 0x0u);  // 00750109 push 0x00
    c.ecx = c.esp + 0x18u;  // 0075010B lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0075010F push 0xD786B4C
    Push(c, c.ecx);  // 00750114 push ecx
    W32(c.esp + 0x50u, 0x3u);  // 00750115 mov dword ptr [esp+0x50], 0x03
    CallAt(c, R32(0x9221C4u), 0x00750123);  // 0075011D call [0x009221C4]
    Push(c, c.eax);  // 00750123 push eax
    CallAt(c, R32(0x922540u), 0x0075012A);  // 00750124 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 0075012A add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 0075012D lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, c.ebp);  // 00750131 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x0075013A);  // 00750135 call 0x0011D640
    Push(c, 0x7FFCB4u);  // 0075013A push 0x7FFCB4
    c.ecx = c.esp + 0x10u;  // 0075013F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00750148);  // 00750143 call 0x0011EB50
    Push(c, 0x0u);  // 00750148 push 0x00
    Push(c, 0x0u);  // 0075014A push 0x00
    Push(c, 0x0u);  // 0075014C push 0x00
    c.edx = c.esp + 0x18u;  // 0075014E lea edx, [esp+0x18]
    Push(c, c.edx);  // 00750152 push edx
    Push(c, c.edi);  // 00750153 push edi
    W32(c.esp + 0x50u, 0x4u);  // 00750154 mov dword ptr [esp+0x50], 0x04
    CallAt(c, R32(0x9221DCu), 0x00750162);  // 0075015C call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00750162 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00750165 lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, c.ebp);  // 00750169 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x00750172);  // 0075016D call 0x0011D640
    Push(c, c.ecx);  // 00750172 push ecx
    c.eax = c.esp;  // 00750173 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00750175 mov [esp+0x10], esp
    W32(c.eax, 0x8u);  // 00750179 mov dword ptr [eax], 0x08
    CallAt(c, 0x00742AD0, 0x00750184);  // 0075017F call 0x00742AD0
    Push(c, c.edi);  // 00750184 push edi
    CallAt(c, R32(0x922540u), 0x0075018B);  // 00750185 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 0075018B add esp, 0x08
    Push(c, 0x80280Cu);  // 0075018E push 0x80280C
    c.ecx = c.esp + 0x10u;  // 00750193 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0075019C);  // 00750197 call 0x0011EB50
    Push(c, 0x0u);  // 0075019C push 0x00
    Push(c, 0x0u);  // 0075019E push 0x00
    Push(c, 0x0u);  // 007501A0 push 0x00
    c.eax = c.esp + 0x18u;  // 007501A2 lea eax, [esp+0x18]
    Push(c, c.eax);  // 007501A6 push eax
    Push(c, c.esi);  // 007501A7 push esi
    W32(c.esp + 0x50u, 0x5u);  // 007501A8 mov dword ptr [esp+0x50], 0x05
    CallAt(c, R32(0x9221DCu), 0x007501B6);  // 007501B0 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 007501B6 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 007501B9 lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, c.ebp);  // 007501BD mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x007501C6);  // 007501C1 call 0x0011D640
    Push(c, 0x7F4E40u);  // 007501C6 push 0x7F4E40
    c.ecx = c.esp + 0x10u;  // 007501CB lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007501D4);  // 007501CF call 0x0011EB50
    Push(c, 0x0u);  // 007501D4 push 0x00
    Push(c, 0x0u);  // 007501D6 push 0x00
    Push(c, 0x0u);  // 007501D8 push 0x00
    c.ecx = c.esp + 0x18u;  // 007501DA lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 007501DE push ecx
    Push(c, c.esi);  // 007501DF push esi
    W32(c.esp + 0x50u, 0x6u);  // 007501E0 mov dword ptr [esp+0x50], 0x06
    CallAt(c, R32(0x9221DCu), 0x007501EE);  // 007501E8 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 007501EE add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 007501F1 lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, c.ebp);  // 007501F5 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x007501FE);  // 007501F9 call 0x0011D640
    Push(c, 0x81E3C8u);  // 007501FE push 0x81E3C8
    c.ecx = c.esp + 0x10u;  // 00750203 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0075020C);  // 00750207 call 0x0011EB50
    Push(c, 0x0u);  // 0075020C push 0x00
    c.edx = c.esp + 0x10u;  // 0075020E lea edx, [esp+0x10]
    Push(c, c.edx);  // 00750212 push edx
    Push(c, c.esi);  // 00750213 push esi
    W32(c.esp + 0x48u, 0x7u);  // 00750214 mov dword ptr [esp+0x48], 0x07
    CallAt(c, R32(0x922548u), 0x00750222);  // 0075021C call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00750222 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 00750225 lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, c.ebp);  // 00750229 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x00750232);  // 0075022D call 0x0011D640
    c.eax = c.esp + 0x10u;  // 00750232 lea eax, [esp+0x10]
    Push(c, c.esi);  // 00750236 push esi
    Push(c, c.eax);  // 00750237 push eax
    CallAt(c, R32(0x922B20u), 0x0075023E);  // 00750238 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0075023E mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 00750240 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 00750244 mov edx, [eax+0x04]
    Push(c, 0x44AF0000u);  // 00750247 push 0x44AF0000
    c.ecx = c.esp + 0x28u;  // 0075024C lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00750250 push ecx
    W32(c.esp + 0x30u, c.edx);  // 00750251 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 00750255 mov eax, [eax+0x08]
    Push(c, 0x40400000u);  // 00750258 push 0x40400000
    Push(c, 0x3F0CCCCDu);  // 0075025D push 0x3F0CCCCD
    W32(c.esp + 0x3Cu, c.eax);  // 00750262 mov [esp+0x3C], eax
    CallAt(c, R32(0x922444u), 0x0075026C);  // 00750266 call [0x00922444]
    c.edx = c.esp + 0x34u;  // 0075026C lea edx, [esp+0x34]
    Push(c, c.esi);  // 00750270 push esi
    Push(c, c.edx);  // 00750271 push edx
    CallAt(c, R32(0x922B20u), 0x00750278);  // 00750272 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00750278 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0075027A mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0075027D mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.ecx);  // 00750280 mov [esp+0x30], ecx
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 00750284 movss xmm2, dword ptr [esp+0x30]
    W32(c.esp + 0x34u, c.edx);  // 0075028A mov [esp+0x34], edx
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 0075028E movss xmm1, dword ptr [esp+0x34]
    W32(c.esp + 0x38u, c.eax);  // 00750294 mov [esp+0x38], eax
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 00750298 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7E5BF4u));  // 0075029E addss xmm0, [0x007E5BF4]
    c.esp = c.esp + 0x14u;  // 007502A6 add esp, 0x14
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 007502A9 movss [esp+0x1C], xmm2
    c.edx = R32(c.esp + 0x1Cu);  // 007502AF mov edx, [esp+0x1C]
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 007502B3 movss [esp+0x20], xmm1
    c.eax = R32(c.esp + 0x20u);  // 007502B9 mov eax, [esp+0x20]
    c.ecx = c.esp;  // 007502BD mov ecx, esp
    W32(c.ecx, c.edx);  // 007502BF mov [ecx], edx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 007502C1 movss [esp+0x24], xmm0
    c.edx = R32(c.esp + 0x24u);  // 007502C7 mov edx, [esp+0x24]
    W32(c.ecx + 0x4u, c.eax);  // 007502CB mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.edx);  // 007502CE mov [ecx+0x08], edx
    CallAt(c, 0x00747580, 0x007502D6);  // 007502D1 call 0x00747580
    c.eax = R32(0x922030u);  // 007502D6 mov eax, [0x00922030]
    c.esp = c.esp + 0xCu;  // 007502DB add esp, 0x0C
    if (c.eax != 0) {  // 007502E0 jz 0x007502E7
        c.edi = c.eax + 0x4u;  // 007502E2 lea edi, [eax+0x04]
        goto loc_007502E9;  // 007502E5 jmp 0x007502E9
    }
    c.edi = 0u;  // 007502E7 xor edi, edi
loc_007502E9:
    LoadSS(c, 0, R32(0x7E5C14u));  // 007502E9 movss xmm0, dword ptr [0x007E5C14]
    Push(c, c.ecx);  // 007502F1 push ecx
    c.eax = c.esp;  // 007502F2 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 007502F4 mov [esp+0x10], esp
    Push(c, c.ecx);  // 007502F8 push ecx
    W32(c.eax, 0x5u);  // 007502F9 mov dword ptr [eax], 0x05
    c.eax = c.esp;  // 007502FF mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00750301 mov [esp+0x14], esp
    W32(c.eax, c.xmm[0].u[0]);  // 00750305 movss [eax], xmm0
    c.eax = c.esp + 0x24u;  // 00750309 lea eax, [esp+0x24]
    Push(c, c.esi);  // 0075030D push esi
    Push(c, c.eax);  // 0075030E push eax
    CallAt(c, R32(0x922B20u), 0x00750315);  // 0075030F call [0x00922B20]
    c.edx = R32(c.eax);  // 00750315 mov edx, [eax]
    Push(c, c.ecx);  // 00750317 push ecx
    c.ecx = c.esp;  // 00750318 mov ecx, esp
    W32(c.ecx, c.edx);  // 0075031A mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0075031C mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0075031F mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 00750322 mov [ecx+0x04], edx
    Push(c, c.ecx);  // 00750325 push ecx
    W32(c.ecx + 0x8u, c.eax);  // 00750326 mov [ecx+0x08], eax
    c.ecx = R32(c.edi);  // 00750329 mov ecx, [edi]
    c.eax = c.esp;  // 0075032B mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0075032D mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 00750331 mov [eax], ecx
    CallAt(c, 0x007450E0, 0x00750338);  // 00750333 call 0x007450E0
    c.esp = c.esp + 0x18u;  // 00750338 add esp, 0x18
    Push(c, 0x81F7F0u);  // 0075033B push 0x81F7F0
    c.ecx = c.esp + 0x10u;  // 00750340 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00750349);  // 00750344 call 0x0011EB50
    Push(c, 0x0u);  // 00750349 push 0x00
    Push(c, 0x0u);  // 0075034B push 0x00
    Push(c, 0x0u);  // 0075034D push 0x00
    c.edx = c.esp + 0x18u;  // 0075034F lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00750353 push 0xD786B4C
    Push(c, c.edx);  // 00750358 push edx
    W32(c.esp + 0x50u, 0x8u);  // 00750359 mov dword ptr [esp+0x50], 0x08
    CallAt(c, R32(0x9221C4u), 0x00750367);  // 00750361 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00750367 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0075036A lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0075036E mov esi, eax
    W32(c.esp + 0x3Cu, c.ebp);  // 00750370 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x00750379);  // 00750374 call 0x0011D640
    c.eax = c.esp + 0x28u;  // 00750379 lea eax, [esp+0x28]
    Push(c, c.esi);  // 0075037D push esi
    Push(c, c.eax);  // 0075037E push eax
    CallAt(c, R32(0x922B20u), 0x00750385);  // 0075037F call [0x00922B20]
    c.ecx = R32(c.eax);  // 00750385 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00750387 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0075038A mov eax, [eax+0x08]
    W32(c.esp + 0x18u, c.ecx);  // 0075038D mov [esp+0x18], ecx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 00750391 movss xmm0, dword ptr [esp+0x18]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00750397 movss [esp+0x24], xmm0
    Push(c, c.ecx);  // 0075039D push ecx
    W32(c.esp + 0x20u, c.edx);  // 0075039E mov [esp+0x20], edx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 007503A2 movss xmm0, dword ptr [esp+0x20]
    c.edx = R32(c.esp + 0x28u);  // 007503A8 mov edx, [esp+0x28]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 007503AC movss [esp+0x2C], xmm0
    W32(c.esp + 0x24u, c.eax);  // 007503B2 mov [esp+0x24], eax
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 007503B6 movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBE8u));  // 007503BC addss xmm0, [0x0083EBE8]
    c.eax = R32(c.esp + 0x2Cu);  // 007503C4 mov eax, [esp+0x2C]
    c.ecx = c.esp;  // 007503C8 mov ecx, esp
    W32(c.ecx, c.edx);  // 007503CA mov [ecx], edx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 007503CC movss [esp+0x30], xmm0
    c.edx = R32(c.esp + 0x30u);  // 007503D2 mov edx, [esp+0x30]
    W32(c.ecx + 0x4u, c.eax);  // 007503D6 mov [ecx+0x04], eax
    Push(c, c.esi);  // 007503D9 push esi
    W32(c.ecx + 0x8u, c.edx);  // 007503DA mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x007503E3);  // 007503DD call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 007503E3 add esp, 0x10
loc_007503E6:
    c.eax = R32(0x922030u);  // 007503E6 mov eax, [0x00922030]
    W8(c.eax + 0x994u, uint8_t(0x1u));  // 007503EB mov byte ptr [eax+0x994], 0x01
    c.esi = R32(0x922030u);  // 007503F2 mov esi, [0x00922030]
    c.ecx = c.esp + 0xCu;  // 007503F8 lea ecx, [esp+0x0C]
    Push(c, 0x81F74Cu);  // 007503FC push 0x81F74C
    Push(c, c.ecx);  // 00750401 push ecx
    c.esi = c.esi + 0x4u;  // 00750402 add esi, 0x04
    CallAt(c, 0x0011D890, 0x0075040A);  // 00750405 call 0x0011D890
    c.edx = R32(c.eax);  // 0075040A mov edx, [eax]
    c.eax = R32(c.esi);  // 0075040C mov eax, [esi]
    Push(c, c.edx);  // 0075040E push edx
    Push(c, c.eax);  // 0075040F push eax
    CallAt(c, R32(0x9221A4u), 0x00750416);  // 00750410 call [0x009221A4]
    c.eax = R32(0x922030u);  // 00750416 mov eax, [0x00922030]
    c.esp = c.esp + 0x10u;  // 0075041B add esp, 0x10
    if (c.eax != 0) {  // 00750420 jz 0x00750427
        c.eax = c.eax + 0x4u;  // 00750422 add eax, 0x04
        goto loc_00750429;  // 00750425 jmp 0x00750429
    }
    c.eax = 0u;  // 00750427 xor eax, eax
loc_00750429:
    c.esi = R32(c.eax);  // 00750429 mov esi, [eax]
    Push(c, 0xCu);  // 0075042B push 0x0C
    CallAt(c, R32(0x922928u), 0x00750433);  // 0075042D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00750433 add esp, 0x04
    if (c.eax != 0) {  // 00750438 jz 0x0075044C
        W32(c.eax, 0x7F5BA0u);  // 0075043A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x73DF70u);  // 00750440 mov dword ptr [eax+0x04], 0x73DF70
        W32(c.eax + 0x8u, c.esi);  // 00750447 mov [eax+0x08], esi
        goto loc_0075044E;  // 0075044A jmp 0x0075044E
    }
    c.eax = 0u;  // 0075044C xor eax, eax
loc_0075044E:
    Push(c, 0x0u);  // 0075044E push 0x00
    Push(c, c.eax);  // 00750450 push eax
    Push(c, c.esi);  // 00750451 push esi
    Push(c, 0x0u);  // 00750452 push 0x00
    Push(c, 0x0u);  // 00750454 push 0x00
    Push(c, 0x0u);  // 00750456 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0075045E);  // 00750458 call [0x0092216C]
    c.ecx = R32(c.esp + 0x4Cu);  // 0075045E mov ecx, [esp+0x4C]
    c.esp = c.esp + 0x18u;  // 00750462 add esp, 0x18
    c.edi = Pop(c);  // 00750465 pop edi
    c.esi = Pop(c);  // 00750466 pop esi
    W32(c.fs_base, c.ecx);  // 00750467 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 0075046E pop ebp
    c.esp = c.esp + 0x34u;  // 0075046F add esp, 0x34
    return Ret(c);  // 00750472 ret
}

// LevelScript_eilendorf_InternalMain (0075DEB0): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetCvarInt ("artist"), the script interface's GScr_SetFogDistances, the script interface's GScr_SetFogColor, the script interface's GScr_SetCvar ("r_znear"), the script interface's GameApi_SetFloat897954, the script interface's GameApi_SetFloat897958, the script interface's GameApi_SetFloat89795C, the script interface's GameApi_SetGlobal897960, BroLvl_eiledorf_SetupAmbience_RunOn_73DB70, Bro__load_gmi__main, BroScr_Nop, the script interface's GScr_SetCvar ("enemy_radar"), the script interface's GScr_SetFogDistances, the script interface's GScr_SetFogColor, the script interface's GScr_SetCvar ("r_znear"), the script interface's GameApi_SetFloat897954, the script interface's GameApi_SetFloat897958, the script interface's GameApi_SetFloat89795C, the script interface's GameApi_SetGlobal897960, BroLvl_eilendorf_InitZones, BroLvl_eiledorf_SetOceanWaves, StringMap_Index_PROLOGUE_461120 ("artillery_dirt"), StringMap_Index_PROLOGUE_461120 ("artillery_water"), BroLvl_eiledorf_SetupAmbience_RunOn_73DB70, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, BroLvl_eilendorf_SetupSquad, 0x75CFE0, the script interface's GScr_HudFadeOverTime, the script interface's ScrHudElem_SetAlpha, the script interface's GScr_PlayerSetInt_58c, 0x75CAC0, BroLvl_eilendorf_Event14Intro, the script interface's GScr_SaveCheckpoint ("chk0"), Scr_StartThreadFunctor1; sets to 1 the bytes +0x5C, +0x895 of an object it holds (the level object for a notify); threads of BroLvl_eilendorf_SmokeFire, BroLvl_eilendorf_Event1SquadSpots; in an SEH frame, its script strings released
void LevelScript_eilendorf_InternalMain(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0075DEB0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0075DEB6 push 0xFFFFFFFF
    Push(c, 0x367810u);  // 0075DEB8 push 0x367810
    Push(c, c.eax);  // 0075DEBD push eax
    c.eax = R32(0x922030u);  // 0075DEBE mov eax, [0x00922030]
    W32(c.fs_base, c.esp);  // 0075DEC3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0075DECA sub esp, 0x10
    Push(c, c.ebx);  // 0075DECD push ebx
    c.ebx = 0u;  // 0075DECE xor ebx, ebx
    W8(c.eax + 0x93Fu, uint8_t((c.ebx & 0xFF)));  // 0075DED0 mov byte ptr [eax+0x93F], bl
    c.eax = R32(0x922030u);  // 0075DED6 mov eax, [0x00922030]
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 0075DEDD push esi
    if (ua != ub) {  // 0075DEDE jz 0x0075DEE5
        c.eax = c.eax + 0x4u;  // 0075DEE0 add eax, 0x04
        goto loc_0075DEE7;  // 0075DEE3 jmp 0x0075DEE7
    }
    c.eax = 0u;  // 0075DEE5 xor eax, eax
loc_0075DEE7:
    c.esi = R32(c.eax);  // 0075DEE7 mov esi, [eax]
    Push(c, 0xCu);  // 0075DEE9 push 0x0C
    CallAt(c, R32(0x922928u), 0x0075DEF1);  // 0075DEEB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0075DEF1 add esp, 0x04
    if (c.eax != c.ebx) {  // 0075DEF6 jz 0x0075DF0A
        W32(c.eax, 0x7F5BA0u);  // 0075DEF8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7455B0u);  // 0075DEFE mov dword ptr [eax+0x04], 0x7455B0
        W32(c.eax + 0x8u, c.esi);  // 0075DF05 mov [eax+0x08], esi
        goto loc_0075DF0C;  // 0075DF08 jmp 0x0075DF0C
    }
    c.eax = 0u;  // 0075DF0A xor eax, eax
loc_0075DF0C:
    Push(c, c.ebx);  // 0075DF0C push ebx
    Push(c, c.eax);  // 0075DF0D push eax
    Push(c, c.esi);  // 0075DF0E push esi
    Push(c, c.ebx);  // 0075DF0F push ebx
    Push(c, c.ebx);  // 0075DF10 push ebx
    Push(c, c.ebx);  // 0075DF11 push ebx
    CallAt(c, R32(0x92216Cu), 0x0075DF18);  // 0075DF12 call [0x0092216C]
    Push(c, 0x7F4CC4u);  // 0075DF18 push 0x7F4CC4
    CallAt(c, R32(0x9222DCu), 0x0075DF23);  // 0075DF1D call [0x009222DC]
    c.esp = c.esp + 0x1Cu;  // 0075DF23 add esp, 0x1C
    if (int32_t(c.eax) > 0) {  // 0075DF28 jle 0x0075DFBF
        Push(c, 0x453B8000u);  // 0075DF2E push 0x453B8000
        Push(c, 0x42C80000u);  // 0075DF33 push 0x42C80000
        CallAt(c, R32(0x922A08u), 0x0075DF3E);  // 0075DF38 call [0x00922A08]
        Push(c, 0x3E4CCCCDu);  // 0075DF3E push 0x3E4CCCCD
        Push(c, 0x3E408312u);  // 0075DF43 push 0x3E408312
        Push(c, 0x3E3126E9u);  // 0075DF48 push 0x3E3126E9
        CallAt(c, R32(0x922A10u), 0x0075DF53);  // 0075DF4D call [0x00922A10]
        Push(c, 0x820530u);  // 0075DF53 push 0x820530
        Push(c, 0x83C35Cu);  // 0075DF58 push 0x83C35C
        CallAt(c, R32(0x9222E4u), 0x0075DF63);  // 0075DF5D call [0x009222E4]
        Push(c, 0x3F400000u);  // 0075DF63 push 0x3F400000
        CallAt(c, R32(0x922A14u), 0x0075DF6E);  // 0075DF68 call [0x00922A14]
        Push(c, 0x3F8CCCCDu);  // 0075DF6E push 0x3F8CCCCD
        CallAt(c, R32(0x922A18u), 0x0075DF79);  // 0075DF73 call [0x00922A18]
        Push(c, 0x3F933333u);  // 0075DF79 push 0x3F933333
        CallAt(c, R32(0x922A1Cu), 0x0075DF84);  // 0075DF7E call [0x00922A1C]
        Push(c, 0x6u);  // 0075DF84 push 0x06
        CallAt(c, R32(0x922A20u), 0x0075DF8C);  // 0075DF86 call [0x00922A20]
        c.eax = R32(0x922030u);  // 0075DF8C mov eax, [0x00922030]
        c.esp = c.esp + 0x2Cu;  // 0075DF91 add esp, 0x2C
        if (c.eax != c.ebx) {  // 0075DF96 jz 0x0075DF9B
            c.ebx = c.eax + 0x4u;  // 0075DF98 lea ebx, [eax+0x04]
        }
        Push(c, c.ecx);  // 0075DF9B push ecx
        c.ecx = R32(c.ebx);  // 0075DF9C mov ecx, [ebx]
        c.eax = c.esp;  // 0075DF9E mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0075DFA0 mov [esp+0x18], esp
        W32(c.eax, c.ecx);  // 0075DFA4 mov [eax], ecx
        CallAt(c, 0x0073DB70, 0x0075DFAB);  // 0075DFA6 call 0x0073DB70
        c.esp = c.esp + 0x4u;  // 0075DFAB add esp, 0x04
        c.ecx = R32(c.esp + 0x18u);  // 0075DFAE mov ecx, [esp+0x18]
        W32(c.fs_base, c.ecx);  // 0075DFB2 mov fs:[0x00000000], ecx
        c.esi = Pop(c);  // 0075DFB9 pop esi
        c.ebx = Pop(c);  // 0075DFBA pop ebx
        c.esp = c.esp + 0x1Cu;  // 0075DFBB add esp, 0x1C
        return Ret(c);  // 0075DFBE ret
    }
    CallAt(c, 0x00148D10, 0x0075DFC4);  // 0075DFBF call 0x00148D10
    CallAt(c, 0x0011FF70, 0x0075DFC9);  // 0075DFC4 call 0x0011FF70
    Push(c, 0x82E058u);  // 0075DFC9 push 0x82E058
    Push(c, 0x83B5B0u);  // 0075DFCE push 0x83B5B0
    CallAt(c, R32(0x9222E4u), 0x0075DFD9);  // 0075DFD3 call [0x009222E4]
    Push(c, 0x453B8000u);  // 0075DFD9 push 0x453B8000
    Push(c, 0x42C80000u);  // 0075DFDE push 0x42C80000
    CallAt(c, R32(0x922A08u), 0x0075DFE9);  // 0075DFE3 call [0x00922A08]
    Push(c, 0x3E4CCCCDu);  // 0075DFE9 push 0x3E4CCCCD
    Push(c, 0x3E408312u);  // 0075DFEE push 0x3E408312
    Push(c, 0x3E3126E9u);  // 0075DFF3 push 0x3E3126E9
    CallAt(c, R32(0x922A10u), 0x0075DFFE);  // 0075DFF8 call [0x00922A10]
    Push(c, 0x820530u);  // 0075DFFE push 0x820530
    Push(c, 0x83C35Cu);  // 0075E003 push 0x83C35C
    CallAt(c, R32(0x9222E4u), 0x0075E00E);  // 0075E008 call [0x009222E4]
    Push(c, 0x3F400000u);  // 0075E00E push 0x3F400000
    CallAt(c, R32(0x922A14u), 0x0075E019);  // 0075E013 call [0x00922A14]
    Push(c, 0x3F8CCCCDu);  // 0075E019 push 0x3F8CCCCD
    CallAt(c, R32(0x922A18u), 0x0075E024);  // 0075E01E call [0x00922A18]
    Push(c, 0x3F933333u);  // 0075E024 push 0x3F933333
    CallAt(c, R32(0x922A1Cu), 0x0075E02F);  // 0075E029 call [0x00922A1C]
    Push(c, 0x6u);  // 0075E02F push 0x06
    CallAt(c, R32(0x922A20u), 0x0075E037);  // 0075E031 call [0x00922A20]
    c.eax = R32(0x922030u);  // 0075E037 mov eax, [0x00922030]
    c.esp = c.esp + 0x34u;  // 0075E03C add esp, 0x34
    if (c.eax != c.ebx) {  // 0075E041 jz 0x0075E048
        c.ecx = c.eax + 0x4u;  // 0075E043 lea ecx, [eax+0x04]
        goto loc_0075E04A;  // 0075E046 jmp 0x0075E04A
    }
    c.ecx = 0u;  // 0075E048 xor ecx, ecx
loc_0075E04A:
    c.edx = R32(c.ecx);  // 0075E04A mov edx, [ecx]
    Push(c, c.ecx);  // 0075E04C push ecx
    c.eax = c.esp;  // 0075E04D mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0075E04F mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0075E053 mov [eax], edx
    CallAt(c, 0x0073D7D0, 0x0075E05A);  // 0075E055 call 0x0073D7D0
    c.eax = c.esp;  // 0075E05A mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0075E05C mov [esp+0x18], esp
    W32(c.eax, c.ebx);  // 0075E060 mov [eax], ebx
    CallAt(c, 0x0073D5B0, 0x0075E067);  // 0075E062 call 0x0073D5B0
    c.eax = R32(0x922030u);  // 0075E067 mov eax, [0x00922030]
    LoadSS(c, 0, R32(0x83F1F8u));  // 0075E06C movss xmm0, dword ptr [0x0083F1F8]
    W32(c.eax + 0x158u, 0x2u);  // 0075E074 mov dword ptr [eax+0x158], 0x02
    c.ecx = R32(0x922030u);  // 0075E07E mov ecx, [0x00922030]
    W8(c.ecx + 0x5Cu, uint8_t(0x1u));  // 0075E084 mov byte ptr [ecx+0x5C], 0x01
    c.edx = R32(0x922030u);  // 0075E088 mov edx, [0x00922030]
    W32(c.edx + 0x18Cu, 0x7432A0u);  // 0075E08E mov dword ptr [edx+0x18C], 0x7432A0
    c.eax = R32(0x922030u);  // 0075E098 mov eax, [0x00922030]
    W32(c.eax + 0x99Cu, c.xmm[0].u[0]);  // 0075E09D movss [eax+0x99C], xmm0
    c.ecx = R32(0x922030u);  // 0075E0A5 mov ecx, [0x00922030]
    LoadSS(c, 0, R32(0x83ECCCu));  // 0075E0AB movss xmm0, dword ptr [0x0083ECCC]
    W32(c.ecx + 0x888u, c.xmm[0].u[0]);  // 0075E0B3 movss [ecx+0x888], xmm0
    c.edx = R32(0x922030u);  // 0075E0BB mov edx, [0x00922030]
    LoadSS(c, 0, R32(0x8137B0u));  // 0075E0C1 movss xmm0, dword ptr [0x008137B0]
    W32(c.edx + 0x97Cu, c.xmm[0].u[0]);  // 0075E0C9 movss [edx+0x97C], xmm0
    c.eax = R32(0x922030u);  // 0075E0D1 mov eax, [0x00922030]
    c.xmm[0] = X86Xmm{};  // 0075E0D6 xorps xmm0, xmm0
    c.esp = c.esp + 0x4u;  // 0075E0D9 add esp, 0x04
    Push(c, 0x7F7C7Cu);  // 0075E0DC push 0x7F7C7C
    c.ecx = c.esp + 0x14u;  // 0075E0E1 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0075E0E5 push ecx
    W32(c.eax + 0x950u, c.xmm[0].u[0]);  // 0075E0E6 movss [eax+0x950], xmm0
    c.ecx = R32(0x922030u);  // 0075E0EE mov ecx, [0x00922030]
    c.ecx = c.ecx + 0x488u;  // 0075E0F4 add ecx, 0x488
    W32(c.esp + 0x18u, 0x3A09EBu);  // 0075E0FA mov dword ptr [esp+0x18], 0x3A09EB
    CallAt(c, 0x00461120, 0x0075E107);  // 0075E102 call 0x00461120
    c.ecx = c.eax;  // 0075E107 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0075E10E);  // 0075E109 call 0x0011DD20
    c.ecx = R32(0x922030u);  // 0075E10E mov ecx, [0x00922030]
    Push(c, 0x7F7ABCu);  // 0075E114 push 0x7F7ABC
    c.edx = c.esp + 0x14u;  // 0075E119 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0075E11D push edx
    c.ecx = c.ecx + 0x488u;  // 0075E11E add ecx, 0x488
    W32(c.esp + 0x18u, 0xC3151C85u);  // 0075E124 mov dword ptr [esp+0x18], 0xC3151C85
    CallAt(c, 0x00461120, 0x0075E131);  // 0075E12C call 0x00461120
    c.ecx = c.eax;  // 0075E131 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0075E138);  // 0075E133 call 0x0011DD20
    c.eax = R32(0x922030u);  // 0075E138 mov eax, [0x00922030]
    W8(c.eax + 0x90Cu, uint8_t((c.ebx & 0xFF)));  // 0075E13D mov byte ptr [eax+0x90C], bl
    c.ecx = R32(0x922030u);  // 0075E143 mov ecx, [0x00922030]
    W8(c.ecx + 0x896u, uint8_t((c.ebx & 0xFF)));  // 0075E149 mov byte ptr [ecx+0x896], bl
    c.edx = R32(0x922030u);  // 0075E14F mov edx, [0x00922030]
    W8(c.edx + 0x88Cu, uint8_t((c.ebx & 0xFF)));  // 0075E155 mov byte ptr [edx+0x88C], bl
    c.eax = R32(0x922030u);  // 0075E15B mov eax, [0x00922030]
    W8(c.eax + 0x9A9u, uint8_t((c.ebx & 0xFF)));  // 0075E160 mov byte ptr [eax+0x9A9], bl
    c.ecx = R32(0x922030u);  // 0075E166 mov ecx, [0x00922030]
    W8(c.ecx + 0x905u, uint8_t((c.ebx & 0xFF)));  // 0075E16C mov byte ptr [ecx+0x905], bl
    c.edx = R32(0x922030u);  // 0075E172 mov edx, [0x00922030]
    W8(c.edx + 0x9B0u, uint8_t((c.ebx & 0xFF)));  // 0075E178 mov byte ptr [edx+0x9B0], bl
    c.eax = R32(0x922030u);  // 0075E17E mov eax, [0x00922030]
    W8(c.eax + 0x942u, uint8_t((c.ebx & 0xFF)));  // 0075E183 mov byte ptr [eax+0x942], bl
    c.ecx = R32(0x922030u);  // 0075E189 mov ecx, [0x00922030]
    W8(c.ecx + 0x970u, uint8_t((c.ebx & 0xFF)));  // 0075E18F mov byte ptr [ecx+0x970], bl
    c.edx = R32(0x922030u);  // 0075E195 mov edx, [0x00922030]
    W8(c.edx + 0x988u, uint8_t((c.ebx & 0xFF)));  // 0075E19B mov byte ptr [edx+0x988], bl
    c.eax = R32(0x922030u);  // 0075E1A1 mov eax, [0x00922030]
    W8(c.eax + 0x96Au, uint8_t((c.ebx & 0xFF)));  // 0075E1A6 mov byte ptr [eax+0x96A], bl
    c.ecx = R32(0x922030u);  // 0075E1AC mov ecx, [0x00922030]
    W8(c.ecx + 0x959u, uint8_t((c.ebx & 0xFF)));  // 0075E1B2 mov byte ptr [ecx+0x959], bl
    c.edx = R32(0x922030u);  // 0075E1B8 mov edx, [0x00922030]
    W8(c.edx + 0x980u, uint8_t((c.ebx & 0xFF)));  // 0075E1BE mov byte ptr [edx+0x980], bl
    c.eax = R32(0x922030u);  // 0075E1C4 mov eax, [0x00922030]
    W8(c.eax + 0x995u, uint8_t((c.ebx & 0xFF)));  // 0075E1C9 mov byte ptr [eax+0x995], bl
    c.ecx = R32(0x922030u);  // 0075E1CF mov ecx, [0x00922030]
    W8(c.ecx + 0x958u, uint8_t((c.ebx & 0xFF)));  // 0075E1D5 mov byte ptr [ecx+0x958], bl
    c.edx = R32(0x922030u);  // 0075E1DB mov edx, [0x00922030]
    W8(c.edx + 0x941u, uint8_t((c.ebx & 0xFF)));  // 0075E1E1 mov byte ptr [edx+0x941], bl
    c.eax = R32(0x922030u);  // 0075E1E7 mov eax, [0x00922030]
    W8(c.eax + 0x8D0u, uint8_t((c.ebx & 0xFF)));  // 0075E1EC mov byte ptr [eax+0x8D0], bl
    c.ecx = R32(0x922030u);  // 0075E1F2 mov ecx, [0x00922030]
    W32(c.ecx + 0x9B4u, c.ebx);  // 0075E1F8 mov [ecx+0x9B4], ebx
    c.edx = R32(0x922030u);  // 0075E1FE mov edx, [0x00922030]
    W8(c.edx + 0x895u, uint8_t(0x1u));  // 0075E204 mov byte ptr [edx+0x895], 0x01
    c.eax = R32(0x922030u);  // 0075E20B mov eax, [0x00922030]
    W8(c.eax + 0x945u, uint8_t((c.ebx & 0xFF)));  // 0075E210 mov byte ptr [eax+0x945], bl
    c.ecx = R32(0x922030u);  // 0075E216 mov ecx, [0x00922030]
    W8(c.ecx + 0x940u, uint8_t((c.ebx & 0xFF)));  // 0075E21C mov byte ptr [ecx+0x940], bl
    c.edx = R32(0x922030u);  // 0075E222 mov edx, [0x00922030]
    W8(c.edx + 0x884u, uint8_t((c.ebx & 0xFF)));  // 0075E228 mov byte ptr [edx+0x884], bl
    c.eax = R32(0x922030u);  // 0075E22E mov eax, [0x00922030]
    W8(c.eax + 0x8D1u, uint8_t((c.ebx & 0xFF)));  // 0075E233 mov byte ptr [eax+0x8D1], bl
    c.ecx = R32(0x922030u);  // 0075E239 mov ecx, [0x00922030]
    W8(c.ecx + 0x93Cu, uint8_t((c.ebx & 0xFF)));  // 0075E23F mov byte ptr [ecx+0x93C], bl
    c.edx = R32(0x922030u);  // 0075E245 mov edx, [0x00922030]
    W8(c.edx + 0x96Bu, uint8_t((c.ebx & 0xFF)));  // 0075E24B mov byte ptr [edx+0x96B], bl
    c.eax = R32(0x922030u);  // 0075E251 mov eax, [0x00922030]
    W8(c.eax + 0x961u, uint8_t((c.ebx & 0xFF)));  // 0075E256 mov byte ptr [eax+0x961], bl
    c.ecx = R32(0x922030u);  // 0075E25C mov ecx, [0x00922030]
    W8(c.ecx + 0x8FCu, uint8_t((c.ebx & 0xFF)));  // 0075E262 mov byte ptr [ecx+0x8FC], bl
    c.edx = R32(0x922030u);  // 0075E268 mov edx, [0x00922030]
    W8(c.edx + 0x999u, uint8_t((c.ebx & 0xFF)));  // 0075E26E mov byte ptr [edx+0x999], bl
    c.eax = R32(0x922030u);  // 0075E274 mov eax, [0x00922030]
    W8(c.eax + 0x943u, uint8_t((c.ebx & 0xFF)));  // 0075E279 mov byte ptr [eax+0x943], bl
    c.ecx = R32(0x922030u);  // 0075E27F mov ecx, [0x00922030]
    W8(c.ecx + 0x855u, uint8_t((c.ebx & 0xFF)));  // 0075E285 mov byte ptr [ecx+0x855], bl
    c.edx = R32(0x922030u);  // 0075E28B mov edx, [0x00922030]
    W8(c.edx + 0x962u, uint8_t((c.ebx & 0xFF)));  // 0075E291 mov byte ptr [edx+0x962], bl
    c.eax = R32(0x922030u);  // 0075E297 mov eax, [0x00922030]
    W8(c.eax + 0x998u, uint8_t((c.ebx & 0xFF)));  // 0075E29C mov byte ptr [eax+0x998], bl
    c.ecx = R32(0x922030u);  // 0075E2A2 mov ecx, [0x00922030]
    W8(c.ecx + 0x963u, uint8_t((c.ebx & 0xFF)));  // 0075E2A8 mov byte ptr [ecx+0x963], bl
    c.edx = R32(0x922030u);  // 0075E2AE mov edx, [0x00922030]
    W8(c.edx + 0x997u, uint8_t((c.ebx & 0xFF)));  // 0075E2B4 mov byte ptr [edx+0x997], bl
    c.eax = R32(0x922030u);  // 0075E2BA mov eax, [0x00922030]
    W8(c.eax + 0x894u, uint8_t((c.ebx & 0xFF)));  // 0075E2BF mov byte ptr [eax+0x894], bl
    c.ecx = R32(0x922030u);  // 0075E2C5 mov ecx, [0x00922030]
    W8(c.ecx + 0x904u, uint8_t((c.ebx & 0xFF)));  // 0075E2CB mov byte ptr [ecx+0x904], bl
    c.edx = R32(0x922030u);  // 0075E2D1 mov edx, [0x00922030]
    W8(c.edx + 0x978u, uint8_t((c.ebx & 0xFF)));  // 0075E2D7 mov byte ptr [edx+0x978], bl
    c.eax = R32(0x922030u);  // 0075E2DD mov eax, [0x00922030]
    W8(c.eax + 0x897u, uint8_t((c.ebx & 0xFF)));  // 0075E2E2 mov byte ptr [eax+0x897], bl
    c.ecx = R32(0x922030u);  // 0075E2E8 mov ecx, [0x00922030]
    W8(c.ecx + 0x960u, uint8_t((c.ebx & 0xFF)));  // 0075E2EE mov byte ptr [ecx+0x960], bl
    c.edx = R32(0x922030u);  // 0075E2F4 mov edx, [0x00922030]
    W8(c.edx + 0x83Du, uint8_t((c.ebx & 0xFF)));  // 0075E2FA mov byte ptr [edx+0x83D], bl
    c.eax = R32(0x922030u);  // 0075E300 mov eax, [0x00922030]
    W8(c.eax + 0x93Eu, uint8_t((c.ebx & 0xFF)));  // 0075E305 mov byte ptr [eax+0x93E], bl
    c.ecx = R32(0x922030u);  // 0075E30B mov ecx, [0x00922030]
    W8(c.ecx + 0x93Du, uint8_t((c.ebx & 0xFF)));  // 0075E311 mov byte ptr [ecx+0x93D], bl
    c.edx = R32(0x922030u);  // 0075E317 mov edx, [0x00922030]
    W8(c.edx + 0x9A0u, uint8_t((c.ebx & 0xFF)));  // 0075E31D mov byte ptr [edx+0x9A0], bl
    c.eax = R32(0x922030u);  // 0075E323 mov eax, [0x00922030]
    W8(c.eax + 0x89Cu, uint8_t((c.ebx & 0xFF)));  // 0075E328 mov byte ptr [eax+0x89C], bl
    c.ecx = R32(0x922030u);  // 0075E32E mov ecx, [0x00922030]
    W8(c.ecx + 0x968u, uint8_t((c.ebx & 0xFF)));  // 0075E334 mov byte ptr [ecx+0x968], bl
    c.edx = R32(0x922030u);  // 0075E33A mov edx, [0x00922030]
    W8(c.edx + 0x88Du, uint8_t((c.ebx & 0xFF)));  // 0075E340 mov byte ptr [edx+0x88D], bl
    c.eax = R32(0x922030u);  // 0075E346 mov eax, [0x00922030]
    W8(c.eax + 0x994u, uint8_t((c.ebx & 0xFF)));  // 0075E34B mov byte ptr [eax+0x994], bl
    c.ecx = R32(0x922030u);  // 0075E351 mov ecx, [0x00922030]
    W8(c.ecx + 0x969u, uint8_t((c.ebx & 0xFF)));  // 0075E357 mov byte ptr [ecx+0x969], bl
    c.edx = R32(0x922030u);  // 0075E35D mov edx, [0x00922030]
    W8(c.edx + 0x944u, uint8_t((c.ebx & 0xFF)));  // 0075E363 mov byte ptr [edx+0x944], bl
    c.eax = R32(0x922030u);  // 0075E369 mov eax, [0x00922030]
    W8(c.eax + 0x9A8u, uint8_t((c.ebx & 0xFF)));  // 0075E36E mov byte ptr [eax+0x9A8], bl
    c.ecx = R32(0x922030u);  // 0075E374 mov ecx, [0x00922030]
    W8(c.ecx + 0x84Du, uint8_t((c.ebx & 0xFF)));  // 0075E37A mov byte ptr [ecx+0x84D], bl
    c.edx = R32(0x922030u);  // 0075E380 mov edx, [0x00922030]
    W8(c.edx + 0x996u, uint8_t((c.ebx & 0xFF)));  // 0075E386 mov byte ptr [edx+0x996], bl
    c.eax = R32(0x922030u);  // 0075E38C mov eax, [0x00922030]
    W32(c.eax + 0x850u, c.ebx);  // 0075E391 mov [eax+0x850], ebx
    c.eax = R32(0x922030u);  // 0075E397 mov eax, [0x00922030]
    if (c.eax != c.ebx) {  // 0075E39E jz 0x0075E3A5
        c.ecx = c.eax + 0x4u;  // 0075E3A0 lea ecx, [eax+0x04]
        goto loc_0075E3A7;  // 0075E3A3 jmp 0x0075E3A7
    }
    c.ecx = 0u;  // 0075E3A5 xor ecx, ecx
loc_0075E3A7:
    Push(c, c.ecx);  // 0075E3A7 push ecx
    c.ecx = R32(c.ecx);  // 0075E3A8 mov ecx, [ecx]
    c.eax = c.esp;  // 0075E3AA mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0075E3AC mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0075E3B0 mov [eax], ecx
    CallAt(c, 0x0073DB70, 0x0075E3B7);  // 0075E3B2 call 0x0073DB70
    c.ecx = R32(0x922030u);  // 0075E3B7 mov ecx, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075E3BD add esp, 0x04
    c.edx = c.esp + 0x10u;  // 0075E3C0 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0075E3C4 push edx
    c.eax = c.esp + 0x18u;  // 0075E3C5 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0075E3C9 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0075E3CA add ecx, 0x19C
    W32(c.esp + 0x18u, 0x787B3873u);  // 0075E3D0 mov dword ptr [esp+0x18], 0x787B3873
    W32(c.esp + 0x1Cu, 0x18F3A8CEu);  // 0075E3D8 mov dword ptr [esp+0x1C], 0x18F3A8CE
    CallAt(c, 0x004641E0, 0x0075E3E5);  // 0075E3E0 call 0x004641E0
    c.ecx = c.eax;  // 0075E3E5 mov ecx, eax
    CallAt(c, 0x00461030, 0x0075E3EC);  // 0075E3E7 call 0x00461030
    c.ecx = R32(0x8CC350u);  // 0075E3EC mov ecx, [0x008CC350]
    W32(c.eax, c.ecx);  // 0075E3F2 mov [eax], ecx
    c.eax = R32(0x922030u);  // 0075E3F4 mov eax, [0x00922030]
    if (c.eax != c.ebx) {  // 0075E3FB jz 0x0075E402
        c.ecx = c.eax + 0x4u;  // 0075E3FD lea ecx, [eax+0x04]
        goto loc_0075E404;  // 0075E400 jmp 0x0075E404
    }
    c.ecx = 0u;  // 0075E402 xor ecx, ecx
loc_0075E404:
    c.edx = R32(c.ecx);  // 0075E404 mov edx, [ecx]
    Push(c, c.ecx);  // 0075E406 push ecx
    c.eax = c.esp;  // 0075E407 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0075E409 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0075E40D mov [eax], edx
    CallAt(c, 0x007432E0, 0x0075E414);  // 0075E40F call 0x007432E0
    c.eax = R32(0x922030u);  // 0075E414 mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075E419 add esp, 0x04
    if (c.eax != c.ebx) {  // 0075E41E jz 0x0075E425
        c.ecx = c.eax + 0x4u;  // 0075E420 lea ecx, [eax+0x04]
        goto loc_0075E427;  // 0075E423 jmp 0x0075E427
    }
    c.ecx = 0u;  // 0075E425 xor ecx, ecx
loc_0075E427:
    Push(c, c.ecx);  // 0075E427 push ecx
    c.ecx = R32(c.ecx);  // 0075E428 mov ecx, [ecx]
    c.eax = c.esp;  // 0075E42A mov eax, esp
    c.edx = c.esp + 0xFu;  // 0075E42C lea edx, [esp+0x0F]
    W32(c.esp + 0x18u, c.esp);  // 0075E430 mov [esp+0x18], esp
    Push(c, c.edx);  // 0075E434 push edx
    W32(c.eax, c.ecx);  // 0075E435 mov [eax], ecx
    CallAt(c, 0x0075CFE0, 0x0075E43C);  // 0075E437 call 0x0075CFE0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0075E43C mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0075E43E add esp, 0x08
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_0075E496;  // 0075E443 jz 0x0075E496
    c.eax = R32(0x922030u);  // 0075E445 mov eax, [0x00922030]
loc_0075E44A:
    c.eax = c.eax + 0x2E0u;  // 0075E44A add eax, 0x2E0
    Push(c, 0x3DCCCCCDu);  // 0075E44F push 0x3DCCCCCD
    Push(c, c.eax);  // 0075E454 push eax
    CallAt(c, R32(0x92290Cu), 0x0075E45B);  // 0075E455 call [0x0092290C]
    c.ecx = R32(0x922030u);  // 0075E45B mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x2E0u);  // 0075E461 mov edx, [ecx+0x2E0]
    Push(c, c.ebx);  // 0075E467 push ebx
    Push(c, c.edx);  // 0075E468 push edx
    CallAt(c, R32(0x922A78u), 0x0075E46F);  // 0075E469 call [0x00922A78]
    c.eax = R32(0x922030u);  // 0075E46F mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x7F8u);  // 0075E474 mov ecx, [eax+0x7F8]
    Push(c, c.ebx);  // 0075E47A push ebx
    Push(c, c.ecx);  // 0075E47B push ecx
    CallAt(c, R32(0x922844u), 0x0075E482);  // 0075E47C call [0x00922844]
    c.esp = c.esp + 0x18u;  // 0075E482 add esp, 0x18
    c.ecx = R32(c.esp + 0x18u);  // 0075E485 mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 0075E489 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0075E490 pop esi
    c.ebx = Pop(c);  // 0075E491 pop ebx
    c.esp = c.esp + 0x1Cu;  // 0075E492 add esp, 0x1C
    return Ret(c);  // 0075E495 ret
loc_0075E496:
    CallAt(c, 0x0075CAC0, 0x0075E49B);  // 0075E496 call 0x0075CAC0
    c.eax = R32(0x922030u);  // 0075E49B mov eax, [0x00922030]
    if (uint32_t(R8(c.eax + 0x84Cu)) != (c.ebx & 0xFF)) goto loc_0075E44A;  // 0075E4A6 jnz 0x0075E44A
    c.edx = R32(c.eax + 0x4u);  // 0075E4A8 mov edx, [eax+0x04]
    Push(c, c.ecx);  // 0075E4AB push ecx
    c.ecx = c.esp;  // 0075E4AC mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0075E4AE mov [esp+0x18], esp
    W32(c.ecx, c.edx);  // 0075E4B2 mov [ecx], edx
    CallAt(c, 0x0074D970, 0x0075E4B9);  // 0075E4B4 call 0x0074D970
    c.esp = c.esp + 0x4u;  // 0075E4B9 add esp, 0x04
    Push(c, 0x80E390u);  // 0075E4BC push 0x80E390
    c.ecx = c.esp + 0x10u;  // 0075E4C1 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0075E4CA);  // 0075E4C5 call 0x0011EB50
    c.eax = R32(c.esp + 0xCu);  // 0075E4CA mov eax, [esp+0x0C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x20u, c.ebx);  // 0075E4D0 mov [esp+0x20], ebx
    if (ua != ub) {  // 0075E4D4 jz 0x0075E4DB
        c.eax = c.eax + 0x6u;  // 0075E4D6 add eax, 0x06
        goto loc_0075E4DD;  // 0075E4D9 jmp 0x0075E4DD
    }
    c.eax = 0u;  // 0075E4DB xor eax, eax
loc_0075E4DD:
    Push(c, c.eax);  // 0075E4DD push eax
    CallAt(c, R32(0x922320u), 0x0075E4E4);  // 0075E4DE call [0x00922320]
    c.esp = c.esp + 0x4u;  // 0075E4E4 add esp, 0x04
    c.ecx = c.esp + 0xCu;  // 0075E4E7 lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0075E4EB mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0075E4F8);  // 0075E4F3 call 0x0011D640
    c.eax = R32(0x922030u);  // 0075E4F8 mov eax, [0x00922030]
    if (c.eax != c.ebx) {  // 0075E4FF jz 0x0075E506
        c.eax = c.eax + 0x4u;  // 0075E501 add eax, 0x04
        goto loc_0075E508;  // 0075E504 jmp 0x0075E508
    }
    c.eax = 0u;  // 0075E506 xor eax, eax
loc_0075E508:
    c.eax = R32(c.eax);  // 0075E508 mov eax, [eax]
    Push(c, c.ecx);  // 0075E50A push ecx
    c.ecx = c.esp;  // 0075E50B mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0075E50D mov [esp+0x18], esp
    Push(c, 0x7597F0u);  // 0075E511 push 0x7597F0
    Push(c, c.ebx);  // 0075E516 push ebx
    Push(c, c.ebx);  // 0075E517 push ebx
    Push(c, c.ebx);  // 0075E518 push ebx
    Push(c, c.ebx);  // 0075E519 push ebx
    W32(c.ecx, c.eax);  // 0075E51A mov [ecx], eax
    CallAt(c, 0x0011A910, 0x0075E521);  // 0075E51C call 0x0011A910
    c.ecx = R32(c.esp + 0x30u);  // 0075E521 mov ecx, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 0075E525 add esp, 0x18
    c.esi = Pop(c);  // 0075E528 pop esi
    W32(c.fs_base, c.ecx);  // 0075E529 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0075E530 pop ebx
    c.esp = c.esp + 0x1Cu;  // 0075E531 add esp, 0x1C
    return Ret(c);  // 0075E534 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0073FCF0) { decomp::BroLvl_eilendorf_SetupRaftGuys(ctx); }
DECOMP_FUNC(00748BC0) { decomp::BroLvl_eilendorf_BoatDrones(ctx); }
DECOMP_FUNC(00749F10) { decomp::BroLvl_eilendorf_NebelIncoming(ctx); }
DECOMP_FUNC(0074BB50) { decomp::BroLvl_eilendorf_Trench3Germans(ctx); }
DECOMP_FUNC(0074C050) { decomp::BroLvl_eilendorf_Flakvierling2(ctx); }
DECOMP_FUNC(0074D3E0) { decomp::BroLvl_eiledorf_StartThread_ent_str_f_ORAN_WaitTill_right_nb_effect(ctx); }
DECOMP_FUNC(0074F460) { decomp::BroLvl_eiledorf_WaitTill_QueueNotify_nb_left_trigger(ctx); }
DECOMP_FUNC(0074F9C0) { decomp::BroLvl_eiledorf_StartThread_ent_str_f_ORAN_WaitTill_left_nb_effect(ctx); }
DECOMP_FUNC(0074FF50) { decomp::BroLvl_eiledorf_WaitTill_QueueNotify_nb_right_trigger(ctx); }
DECOMP_FUNC(0075DEB0) { decomp::LevelScript_eilendorf_InternalMain(ctx); }
