// qcommon / stream, agent 2 round 57: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
// tools/decomp/draft.py (each line keeps the instruction it comes from): the same registers, pushes and return addresses as
// the game. How each was checked is in its row of the batch table.
#include <cmath>

#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;


// Stream_FileKind (0028D920): (eax a file name) the stream's kind number for the name's ending (.ifl, .dds, .xbmesh and the others, compared one after another), a debug break when none fits
void Stream_FileKind(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R8(c.eax)); ub = 0x0u;
    Push(c, c.esi);  // 0028D923 push esi
    c.esi = c.eax;  // 0028D924 mov esi, eax
    if (ua == ub) goto loc_0028D930;  // 0028D926 jz 0x0028D930
loc_0028D928:
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x1u)));  // 0028D928 mov cl, byte ptr [esi+0x01]
    c.esi = c.esi + 1u;  // 0028D92B inc esi
    if ((c.ecx & 0xFF) != 0) goto loc_0028D928;  // 0028D92E jnz 0x0028D928
loc_0028D930:
    if (uint32_t(R8(c.esi)) == 0x2Eu) goto loc_0028D942;  // 0028D933 jz 0x0028D942
loc_0028D935:
    if (c.esi <= c.eax) goto loc_0028D942;  // 0028D937 jbe 0x0028D942
    SetLow8(c.ecx, uint32_t(R8(c.esi - 0x1u)));  // 0028D939 mov cl, byte ptr [esi-0x01]
    c.esi = c.esi - 1u;  // 0028D93C dec esi
    if ((c.ecx & 0xFF) != 0x2Eu) goto loc_0028D935;  // 0028D940 jnz 0x0028D935
loc_0028D942:
    Push(c, 0x83870Cu);  // 0028D942 push 0x83870C
    Push(c, c.esi);  // 0028D947 push esi
    CallAt(c, 0x001F1443, 0x0028D94D);  // 0028D948 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028D94D add esp, 0x08
    if (c.eax == 0) goto loc_0028DFB7;  // 0028D952 jz 0x0028DFB7
    Push(c, 0x838704u);  // 0028D958 push 0x838704
    Push(c, c.esi);  // 0028D95D push esi
    CallAt(c, 0x001F1443, 0x0028D963);  // 0028D95E call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028D963 add esp, 0x08
    if (c.eax == 0) goto loc_0028DFB7;  // 0028D968 jz 0x0028DFB7
    Push(c, 0x8386FCu);  // 0028D96E push 0x8386FC
    Push(c, c.esi);  // 0028D973 push esi
    CallAt(c, 0x001F1443, 0x0028D979);  // 0028D974 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028D979 add esp, 0x08
    if (c.eax == 0) goto loc_0028DFB7;  // 0028D97E jz 0x0028DFB7
    Push(c, 0x8386F4u);  // 0028D984 push 0x8386F4
    Push(c, c.esi);  // 0028D989 push esi
    CallAt(c, 0x001F1443, 0x0028D98F);  // 0028D98A call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028D98F add esp, 0x08
    if (c.eax == 0) goto loc_0028DFB7;  // 0028D994 jz 0x0028DFB7
    Push(c, 0x8386ECu);  // 0028D99A push 0x8386EC
    Push(c, c.esi);  // 0028D99F push esi
    CallAt(c, 0x001F1443, 0x0028D9A5);  // 0028D9A0 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028D9A5 add esp, 0x08
    if (c.eax == 0) goto loc_0028DFB7;  // 0028D9AA jz 0x0028DFB7
    Push(c, 0x8386E4u);  // 0028D9B0 push 0x8386E4
    Push(c, c.esi);  // 0028D9B5 push esi
    CallAt(c, 0x001F1443, 0x0028D9BB);  // 0028D9B6 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028D9BB add esp, 0x08
    if (c.eax == 0) goto loc_0028DFB7;  // 0028D9C0 jz 0x0028DFB7
    Push(c, 0x8386DCu);  // 0028D9C6 push 0x8386DC
    Push(c, c.esi);  // 0028D9CB push esi
    CallAt(c, 0x001F1443, 0x0028D9D1);  // 0028D9CC call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028D9D1 add esp, 0x08
    if (c.eax == 0) goto loc_0028DFB7;  // 0028D9D6 jz 0x0028DFB7
    Push(c, 0x8386D4u);  // 0028D9DC push 0x8386D4
    Push(c, c.esi);  // 0028D9E1 push esi
    CallAt(c, 0x001F1443, 0x0028D9E7);  // 0028D9E2 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028D9E7 add esp, 0x08
    if (c.eax == 0) goto loc_0028DFB7;  // 0028D9EC jz 0x0028DFB7
    Push(c, 0x8386CCu);  // 0028D9F2 push 0x8386CC
    Push(c, c.esi);  // 0028D9F7 push esi
    CallAt(c, 0x001F1443, 0x0028D9FD);  // 0028D9F8 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028D9FD add esp, 0x08
    if (c.eax == 0) goto loc_0028DFB7;  // 0028DA02 jz 0x0028DFB7
    Push(c, 0x8386C0u);  // 0028DA08 push 0x8386C0
    Push(c, c.esi);  // 0028DA0D push esi
    CallAt(c, 0x001F1443, 0x0028DA13);  // 0028DA0E call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DA13 add esp, 0x08
    if (c.eax == 0) goto loc_0028DFB7;  // 0028DA18 jz 0x0028DFB7
    Push(c, 0x8386B8u);  // 0028DA1E push 0x8386B8
    Push(c, c.esi);  // 0028DA23 push esi
    CallAt(c, 0x001F1443, 0x0028DA29);  // 0028DA24 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DA29 add esp, 0x08
    if (c.eax == 0) goto loc_0028DFB7;  // 0028DA2E jz 0x0028DFB7
    Push(c, 0x8386B0u);  // 0028DA34 push 0x8386B0
    Push(c, c.esi);  // 0028DA39 push esi
    CallAt(c, 0x001F1443, 0x0028DA3F);  // 0028DA3A call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DA3F add esp, 0x08
    if (c.eax == 0) goto loc_0028DFB7;  // 0028DA44 jz 0x0028DFB7
    Push(c, 0x8386A8u);  // 0028DA4A push 0x8386A8
    Push(c, c.esi);  // 0028DA4F push esi
    CallAt(c, 0x001F1443, 0x0028DA55);  // 0028DA50 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DA55 add esp, 0x08
    if (c.eax == 0) goto loc_0028DEF0;  // 0028DA5A jz 0x0028DEF0
    Push(c, 0x83869Cu);  // 0028DA60 push 0x83869C
    Push(c, c.esi);  // 0028DA65 push esi
    CallAt(c, 0x001F1443, 0x0028DA6B);  // 0028DA66 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DA6B add esp, 0x08
    if (c.eax == 0) goto loc_0028DEF0;  // 0028DA70 jz 0x0028DEF0
    Push(c, 0x838694u);  // 0028DA76 push 0x838694
    Push(c, c.esi);  // 0028DA7B push esi
    CallAt(c, 0x001F1443, 0x0028DA81);  // 0028DA7C call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DA81 add esp, 0x08
    if (c.eax == 0) goto loc_0028DEF0;  // 0028DA86 jz 0x0028DEF0
    Push(c, 0x83868Cu);  // 0028DA8C push 0x83868C
    Push(c, c.esi);  // 0028DA91 push esi
    CallAt(c, 0x001F1443, 0x0028DA97);  // 0028DA92 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DA97 add esp, 0x08
    if (c.eax == 0) goto loc_0028DEF0;  // 0028DA9C jz 0x0028DEF0
    Push(c, 0x838680u);  // 0028DAA2 push 0x838680
    Push(c, c.esi);  // 0028DAA7 push esi
    CallAt(c, 0x001F1443, 0x0028DAAD);  // 0028DAA8 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DAAD add esp, 0x08
    if (c.eax == 0) goto loc_0028DFB7;  // 0028DAB2 jz 0x0028DFB7
    Push(c, 0x838674u);  // 0028DAB8 push 0x838674
    Push(c, c.esi);  // 0028DABD push esi
    CallAt(c, 0x001F1443, 0x0028DAC3);  // 0028DABE call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DAC3 add esp, 0x08
    if (c.eax == 0) goto loc_0028DFB7;  // 0028DAC8 jz 0x0028DFB7
    Push(c, 0x838668u);  // 0028DACE push 0x838668
    Push(c, c.esi);  // 0028DAD3 push esi
    CallAt(c, 0x001F1443, 0x0028DAD9);  // 0028DAD4 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DAD9 add esp, 0x08
    if (c.eax == 0) goto loc_0028DFB7;  // 0028DADE jz 0x0028DFB7
    Push(c, 0x83865Cu);  // 0028DAE4 push 0x83865C
    Push(c, c.esi);  // 0028DAE9 push esi
    CallAt(c, 0x001F1443, 0x0028DAEF);  // 0028DAEA call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DAEF add esp, 0x08
    if (c.eax == 0) goto loc_0028DFB7;  // 0028DAF4 jz 0x0028DFB7
    Push(c, 0x838654u);  // 0028DAFA push 0x838654
    Push(c, c.esi);  // 0028DAFF push esi
    CallAt(c, 0x001F1443, 0x0028DB05);  // 0028DB00 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DB05 add esp, 0x08
    if (c.eax == 0) goto loc_0028DFB7;  // 0028DB0A jz 0x0028DFB7
    Push(c, 0x838648u);  // 0028DB10 push 0x838648
    Push(c, c.esi);  // 0028DB15 push esi
    CallAt(c, 0x001F1443, 0x0028DB1B);  // 0028DB16 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DB1B add esp, 0x08
    if (c.eax == 0) goto loc_0028DFB7;  // 0028DB20 jz 0x0028DFB7
    Push(c, 0x838640u);  // 0028DB26 push 0x838640
    Push(c, c.esi);  // 0028DB2B push esi
    CallAt(c, 0x001F1443, 0x0028DB31);  // 0028DB2C call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DB31 add esp, 0x08
    if (c.eax == 0) goto loc_0028DFB7;  // 0028DB36 jz 0x0028DFB7
    Push(c, 0x838638u);  // 0028DB3C push 0x838638
    Push(c, c.esi);  // 0028DB41 push esi
    CallAt(c, 0x001F1443, 0x0028DB47);  // 0028DB42 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DB47 add esp, 0x08
    if (c.eax == 0) goto loc_0028DFB7;  // 0028DB4C jz 0x0028DFB7
    Push(c, 0x83862Cu);  // 0028DB52 push 0x83862C
    Push(c, c.esi);  // 0028DB57 push esi
    CallAt(c, 0x001F1443, 0x0028DB5D);  // 0028DB58 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DB5D add esp, 0x08
    if (c.eax == 0) goto loc_0028DFB7;  // 0028DB62 jz 0x0028DFB7
    Push(c, 0x838620u);  // 0028DB68 push 0x838620
    Push(c, c.esi);  // 0028DB6D push esi
    CallAt(c, 0x001F1443, 0x0028DB73);  // 0028DB6E call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DB73 add esp, 0x08
    if (c.eax == 0) goto loc_0028DFB7;  // 0028DB78 jz 0x0028DFB7
    Push(c, 0x838614u);  // 0028DB7E push 0x838614
    Push(c, c.esi);  // 0028DB83 push esi
    CallAt(c, 0x001F1443, 0x0028DB89);  // 0028DB84 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DB89 add esp, 0x08
    if (c.eax == 0) goto loc_0028DFB7;  // 0028DB8E jz 0x0028DFB7
    Push(c, 0x838608u);  // 0028DB94 push 0x838608
    Push(c, c.esi);  // 0028DB99 push esi
    CallAt(c, 0x001F1443, 0x0028DB9F);  // 0028DB9A call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DB9F add esp, 0x08
    if (c.eax == 0) goto loc_0028DFB7;  // 0028DBA4 jz 0x0028DFB7
    Push(c, 0x838600u);  // 0028DBAA push 0x838600
    Push(c, c.esi);  // 0028DBAF push esi
    CallAt(c, 0x001F1443, 0x0028DBB5);  // 0028DBB0 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DBB5 add esp, 0x08
    if (c.eax == 0) goto loc_0028DFB7;  // 0028DBBA jz 0x0028DFB7
    Push(c, 0x8385F4u);  // 0028DBC0 push 0x8385F4
    Push(c, c.esi);  // 0028DBC5 push esi
    CallAt(c, 0x001F1443, 0x0028DBCB);  // 0028DBC6 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DBCB add esp, 0x08
    if (c.eax == 0) goto loc_0028DFB7;  // 0028DBD0 jz 0x0028DFB7
    Push(c, 0x8385ECu);  // 0028DBD6 push 0x8385EC
    Push(c, c.esi);  // 0028DBDB push esi
    CallAt(c, 0x001F1443, 0x0028DBE1);  // 0028DBDC call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DBE1 add esp, 0x08
    if (c.eax == 0) goto loc_0028DFB7;  // 0028DBE6 jz 0x0028DFB7
    Push(c, 0x8385E4u);  // 0028DBEC push 0x8385E4
    Push(c, c.esi);  // 0028DBF1 push esi
    CallAt(c, 0x001F1443, 0x0028DBF7);  // 0028DBF2 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DBF7 add esp, 0x08
    if (c.eax == 0) goto loc_0028DFB7;  // 0028DBFC jz 0x0028DFB7
    Push(c, 0x8385E0u);  // 0028DC02 push 0x8385E0
    Push(c, c.esi);  // 0028DC07 push esi
    CallAt(c, 0x001F1443, 0x0028DC0D);  // 0028DC08 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DC0D add esp, 0x08
    if (c.eax == 0) goto loc_0028DFC3;  // 0028DC12 jz 0x0028DFC3
    Push(c, 0x8385D8u);  // 0028DC18 push 0x8385D8
    Push(c, c.esi);  // 0028DC1D push esi
    CallAt(c, 0x001F1443, 0x0028DC23);  // 0028DC1E call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DC23 add esp, 0x08
    if (c.eax == 0) goto loc_0028DFC3;  // 0028DC28 jz 0x0028DFC3
    Push(c, 0x8385D0u);  // 0028DC2E push 0x8385D0
    Push(c, c.esi);  // 0028DC33 push esi
    CallAt(c, 0x001F1443, 0x0028DC39);  // 0028DC34 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DC39 add esp, 0x08
    if (c.eax == 0) goto loc_0028DFC3;  // 0028DC3E jz 0x0028DFC3
    Push(c, 0x8385C8u);  // 0028DC44 push 0x8385C8
    Push(c, c.esi);  // 0028DC49 push esi
    CallAt(c, 0x001F1443, 0x0028DC4F);  // 0028DC4A call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DC4F add esp, 0x08
    if (c.eax == 0) goto loc_0028DFC3;  // 0028DC54 jz 0x0028DFC3
    Push(c, 0x8385C0u);  // 0028DC5A push 0x8385C0
    Push(c, c.esi);  // 0028DC5F push esi
    CallAt(c, 0x001F1443, 0x0028DC65);  // 0028DC60 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DC65 add esp, 0x08
    if (c.eax == 0) goto loc_0028DFC3;  // 0028DC6A jz 0x0028DFC3
    Push(c, 0x8385B8u);  // 0028DC70 push 0x8385B8
    Push(c, c.esi);  // 0028DC75 push esi
    CallAt(c, 0x001F1443, 0x0028DC7B);  // 0028DC76 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DC7B add esp, 0x08
    if (c.eax == 0) goto loc_0028DFC3;  // 0028DC80 jz 0x0028DFC3
    Push(c, 0x8385B0u);  // 0028DC86 push 0x8385B0
    Push(c, c.esi);  // 0028DC8B push esi
    CallAt(c, 0x001F1443, 0x0028DC91);  // 0028DC8C call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DC91 add esp, 0x08
    if (c.eax == 0) goto loc_0028DFC3;  // 0028DC96 jz 0x0028DFC3
    Push(c, 0x8385ACu);  // 0028DC9C push 0x8385AC
    Push(c, c.esi);  // 0028DCA1 push esi
    CallAt(c, 0x001F1443, 0x0028DCA7);  // 0028DCA2 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DCA7 add esp, 0x08
    if (c.eax == 0) goto loc_0028DFC3;  // 0028DCAC jz 0x0028DFC3
    Push(c, 0x8385A4u);  // 0028DCB2 push 0x8385A4
    Push(c, c.esi);  // 0028DCB7 push esi
    CallAt(c, 0x001F1443, 0x0028DCBD);  // 0028DCB8 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DCBD add esp, 0x08
    if (c.eax == 0) goto loc_0028DFC3;  // 0028DCC2 jz 0x0028DFC3
    Push(c, 0x83859Cu);  // 0028DCC8 push 0x83859C
    Push(c, c.esi);  // 0028DCCD push esi
    CallAt(c, 0x001F1443, 0x0028DCD3);  // 0028DCCE call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DCD3 add esp, 0x08
    if (c.eax == 0) goto loc_0028DFC3;  // 0028DCD8 jz 0x0028DFC3
    Push(c, 0x838594u);  // 0028DCDE push 0x838594
    Push(c, c.esi);  // 0028DCE3 push esi
    CallAt(c, 0x001F1443, 0x0028DCE9);  // 0028DCE4 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DCE9 add esp, 0x08
    if (c.eax == 0) goto loc_0028DFC3;  // 0028DCEE jz 0x0028DFC3
    Push(c, 0x83858Cu);  // 0028DCF4 push 0x83858C
    Push(c, c.esi);  // 0028DCF9 push esi
    CallAt(c, 0x001F1443, 0x0028DCFF);  // 0028DCFA call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DCFF add esp, 0x08
    if (c.eax == 0) goto loc_0028DFC3;  // 0028DD04 jz 0x0028DFC3
    Push(c, 0x838584u);  // 0028DD0A push 0x838584
    Push(c, c.esi);  // 0028DD0F push esi
    CallAt(c, 0x001F1443, 0x0028DD15);  // 0028DD10 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DD15 add esp, 0x08
    if (c.eax == 0) goto loc_0028DFC3;  // 0028DD1A jz 0x0028DFC3
    Push(c, 0x83857Cu);  // 0028DD20 push 0x83857C
    Push(c, c.esi);  // 0028DD25 push esi
    CallAt(c, 0x001F1443, 0x0028DD2B);  // 0028DD26 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DD2B add esp, 0x08
    if (c.eax == 0) goto loc_0028DFC3;  // 0028DD30 jz 0x0028DFC3
    Push(c, 0x838574u);  // 0028DD36 push 0x838574
    Push(c, c.esi);  // 0028DD3B push esi
    CallAt(c, 0x001F1443, 0x0028DD41);  // 0028DD3C call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DD41 add esp, 0x08
    if (c.eax == 0) goto loc_0028DFC3;  // 0028DD46 jz 0x0028DFC3
    Push(c, 0x83856Cu);  // 0028DD4C push 0x83856C
    Push(c, c.esi);  // 0028DD51 push esi
    CallAt(c, 0x001F1443, 0x0028DD57);  // 0028DD52 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DD57 add esp, 0x08
    if (c.eax == 0) goto loc_0028DFC3;  // 0028DD5C jz 0x0028DFC3
    Push(c, 0x838564u);  // 0028DD62 push 0x838564
    Push(c, c.esi);  // 0028DD67 push esi
    CallAt(c, 0x001F1443, 0x0028DD6D);  // 0028DD68 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DD6D add esp, 0x08
    if (c.eax == 0) goto loc_0028DFC3;  // 0028DD72 jz 0x0028DFC3
    Push(c, 0x83855Cu);  // 0028DD78 push 0x83855C
    Push(c, c.esi);  // 0028DD7D push esi
    CallAt(c, 0x001F1443, 0x0028DD83);  // 0028DD7E call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DD83 add esp, 0x08
    if (c.eax == 0) goto loc_0028DFB7;  // 0028DD88 jz 0x0028DFB7
    Push(c, 0x838554u);  // 0028DD8E push 0x838554
    Push(c, c.esi);  // 0028DD93 push esi
    CallAt(c, 0x001F1443, 0x0028DD99);  // 0028DD94 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DD99 add esp, 0x08
    if (c.eax == 0) goto loc_0028DFC3;  // 0028DD9E jz 0x0028DFC3
    Push(c, 0x838548u);  // 0028DDA4 push 0x838548
    Push(c, c.esi);  // 0028DDA9 push esi
    CallAt(c, 0x001F1443, 0x0028DDAF);  // 0028DDAA call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DDAF add esp, 0x08
    if (c.eax == 0) goto loc_0028DFC3;  // 0028DDB4 jz 0x0028DFC3
    Push(c, 0x838540u);  // 0028DDBA push 0x838540
    Push(c, c.esi);  // 0028DDBF push esi
    CallAt(c, 0x001F1443, 0x0028DDC5);  // 0028DDC0 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DDC5 add esp, 0x08
    if (c.eax == 0) goto loc_0028DFC3;  // 0028DDCA jz 0x0028DFC3
    Push(c, 0x838538u);  // 0028DDD0 push 0x838538
    Push(c, c.esi);  // 0028DDD5 push esi
    CallAt(c, 0x001F1443, 0x0028DDDB);  // 0028DDD6 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DDDB add esp, 0x08
    if (c.eax == 0) goto loc_0028DFC3;  // 0028DDE0 jz 0x0028DFC3
    Push(c, 0x838530u);  // 0028DDE6 push 0x838530
    Push(c, c.esi);  // 0028DDEB push esi
    CallAt(c, 0x001F1443, 0x0028DDF1);  // 0028DDEC call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DDF1 add esp, 0x08
    if (c.eax == 0) goto loc_0028DEF0;  // 0028DDF6 jz 0x0028DEF0
    Push(c, 0x838528u);  // 0028DDFC push 0x838528
    Push(c, c.esi);  // 0028DE01 push esi
    CallAt(c, 0x001F1443, 0x0028DE07);  // 0028DE02 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DE07 add esp, 0x08
    if (c.eax == 0) goto loc_0028DEF0;  // 0028DE0C jz 0x0028DEF0
    Push(c, 0x838520u);  // 0028DE12 push 0x838520
    Push(c, c.esi);  // 0028DE17 push esi
    CallAt(c, 0x001F1443, 0x0028DE1D);  // 0028DE18 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DE1D add esp, 0x08
    if (c.eax == 0) goto loc_0028DFC3;  // 0028DE22 jz 0x0028DFC3
    Push(c, 0x838518u);  // 0028DE28 push 0x838518
    Push(c, c.esi);  // 0028DE2D push esi
    CallAt(c, 0x001F1443, 0x0028DE33);  // 0028DE2E call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DE33 add esp, 0x08
    if (c.eax == 0) goto loc_0028DEF0;  // 0028DE38 jz 0x0028DEF0
    Push(c, 0x838510u);  // 0028DE3E push 0x838510
    Push(c, c.esi);  // 0028DE43 push esi
    CallAt(c, 0x001F1443, 0x0028DE49);  // 0028DE44 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DE49 add esp, 0x08
    if (c.eax == 0) goto loc_0028DEF0;  // 0028DE4E jz 0x0028DEF0
    Push(c, 0x838508u);  // 0028DE54 push 0x838508
    Push(c, c.esi);  // 0028DE59 push esi
    CallAt(c, 0x001F1443, 0x0028DE5F);  // 0028DE5A call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DE5F add esp, 0x08
    if (c.eax == 0) goto loc_0028DFB7;  // 0028DE64 jz 0x0028DFB7
    Push(c, 0x838500u);  // 0028DE6A push 0x838500
    Push(c, c.esi);  // 0028DE6F push esi
    CallAt(c, 0x001F1443, 0x0028DE75);  // 0028DE70 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DE75 add esp, 0x08
    if (c.eax == 0) goto loc_0028DFC3;  // 0028DE7A jz 0x0028DFC3
    Push(c, 0x8384F8u);  // 0028DE80 push 0x8384F8
    Push(c, c.esi);  // 0028DE85 push esi
    CallAt(c, 0x001F1443, 0x0028DE8B);  // 0028DE86 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DE8B add esp, 0x08
    if (c.eax == 0) goto loc_0028DFC3;  // 0028DE90 jz 0x0028DFC3
    Push(c, 0x8384F0u);  // 0028DE96 push 0x8384F0
    Push(c, c.esi);  // 0028DE9B push esi
    CallAt(c, 0x001F1443, 0x0028DEA1);  // 0028DE9C call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DEA1 add esp, 0x08
    if (c.eax == 0) goto loc_0028DEF0;  // 0028DEA6 jz 0x0028DEF0
    Push(c, 0x8384E8u);  // 0028DEA8 push 0x8384E8
    Push(c, c.esi);  // 0028DEAD push esi
    CallAt(c, 0x001F1443, 0x0028DEB3);  // 0028DEAE call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DEB3 add esp, 0x08
    if (c.eax == 0) goto loc_0028DEF0;  // 0028DEB8 jz 0x0028DEF0
    Push(c, 0x8384E0u);  // 0028DEBA push 0x8384E0
    Push(c, c.esi);  // 0028DEBF push esi
    CallAt(c, 0x001F1443, 0x0028DEC5);  // 0028DEC0 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DEC5 add esp, 0x08
    if (c.eax == 0) goto loc_0028DEF0;  // 0028DECA jz 0x0028DEF0
    Push(c, 0x8384D8u);  // 0028DECC push 0x8384D8
    Push(c, c.esi);  // 0028DED1 push esi
    CallAt(c, 0x001F1443, 0x0028DED7);  // 0028DED2 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DED7 add esp, 0x08
    if (c.eax == 0) goto loc_0028DEF0;  // 0028DEDC jz 0x0028DEF0
    Push(c, 0x8384D0u);  // 0028DEDE push 0x8384D0
    Push(c, c.esi);  // 0028DEE3 push esi
    CallAt(c, 0x001F1443, 0x0028DEE9);  // 0028DEE4 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DEE9 add esp, 0x08
    if (c.eax != 0) goto loc_0028DEF7;  // 0028DEEE jnz 0x0028DEF7
loc_0028DEF0:
    c.eax = 0xAu;  // 0028DEF0 mov eax, 0x0A
    c.esi = Pop(c);  // 0028DEF5 pop esi
    return Ret(c);  // 0028DEF6 ret
loc_0028DEF7:
    Push(c, 0x8384C8u);  // 0028DEF7 push 0x8384C8
    Push(c, c.esi);  // 0028DEFC push esi
    CallAt(c, 0x001F1443, 0x0028DF02);  // 0028DEFD call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DF02 add esp, 0x08
    if (c.eax == 0) goto loc_0028DFC3;  // 0028DF07 jz 0x0028DFC3
    Push(c, 0x8384C0u);  // 0028DF0D push 0x8384C0
    Push(c, c.esi);  // 0028DF12 push esi
    CallAt(c, 0x001F1443, 0x0028DF18);  // 0028DF13 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DF18 add esp, 0x08
    if (c.eax == 0) goto loc_0028DFC3;  // 0028DF1D jz 0x0028DFC3
    Push(c, 0x8384B8u);  // 0028DF23 push 0x8384B8
    Push(c, c.esi);  // 0028DF28 push esi
    CallAt(c, 0x001F1443, 0x0028DF2E);  // 0028DF29 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DF2E add esp, 0x08
    if (c.eax == 0) goto loc_0028DFC3;  // 0028DF33 jz 0x0028DFC3
    Push(c, 0x8384B0u);  // 0028DF39 push 0x8384B0
    Push(c, c.esi);  // 0028DF3E push esi
    CallAt(c, 0x001F1443, 0x0028DF44);  // 0028DF3F call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DF44 add esp, 0x08
    if (c.eax == 0) goto loc_0028DFC3;  // 0028DF49 jz 0x0028DFC3
    Push(c, 0x8384A8u);  // 0028DF4B push 0x8384A8
    Push(c, c.esi);  // 0028DF50 push esi
    CallAt(c, 0x001F1443, 0x0028DF56);  // 0028DF51 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DF56 add esp, 0x08
    if (c.eax == 0) goto loc_0028DFC3;  // 0028DF5B jz 0x0028DFC3
    Push(c, 0x8384A0u);  // 0028DF5D push 0x8384A0
    Push(c, c.esi);  // 0028DF62 push esi
    CallAt(c, 0x001F1443, 0x0028DF68);  // 0028DF63 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DF68 add esp, 0x08
    if (c.eax == 0) goto loc_0028DFC3;  // 0028DF6D jz 0x0028DFC3
    Push(c, 0x83849Cu);  // 0028DF6F push 0x83849C
    Push(c, c.esi);  // 0028DF74 push esi
    CallAt(c, 0x001F1443, 0x0028DF7A);  // 0028DF75 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DF7A add esp, 0x08
    if (c.eax == 0) goto loc_0028DFB7;  // 0028DF7F jz 0x0028DFB7
    Push(c, 0x838494u);  // 0028DF81 push 0x838494
    Push(c, c.esi);  // 0028DF86 push esi
    CallAt(c, 0x001F1443, 0x0028DF8C);  // 0028DF87 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DF8C add esp, 0x08
    if (c.eax == 0) goto loc_0028DFB7;  // 0028DF91 jz 0x0028DFB7
    Push(c, 0x83848Cu);  // 0028DF93 push 0x83848C
    Push(c, c.esi);  // 0028DF98 push esi
    CallAt(c, 0x001F1443, 0x0028DF9E);  // 0028DF99 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DF9E add esp, 0x08
    if (c.eax == 0) goto loc_0028DFB7;  // 0028DFA3 jz 0x0028DFB7
    Push(c, 0x838484u);  // 0028DFA5 push 0x838484
    Push(c, c.esi);  // 0028DFAA push esi
    CallAt(c, 0x001F1443, 0x0028DFB0);  // 0028DFAB call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028DFB0 add esp, 0x08
    if (c.eax != 0) goto loc_0028DFBE;  // 0028DFB5 jnz 0x0028DFBE
loc_0028DFB7:
    c.eax = 0x1u;  // 0028DFB7 mov eax, 0x01
    c.esi = Pop(c);  // 0028DFBC pop esi
    return Ret(c);  // 0028DFBD ret
loc_0028DFBE:
    CallAt(c, 0x00042460, 0x0028DFC3);  // 0028DFBE call 0x00042460
loc_0028DFC3:
    c.eax = 0u;  // 0028DFC3 xor eax, eax
    c.esi = Pop(c);  // 0028DFC5 pop esi
    return Ret(c);  // 0028DFC6 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0028D920) { decomp::Stream_FileKind(ctx); }
