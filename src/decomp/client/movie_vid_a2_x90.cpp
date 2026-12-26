// client/movie_vid: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"
#include "decomp/mmx.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;
using namespace decomp::mmx;

// MovieVid_Idct (000CFB20): (stack the block of 64 words) the inverse cosine transform of one 8 by 8 block of the
// movie video in MMX: the rows with 15 bit rounding (0x8C0090), then the columns; the result in place
void MovieVid_Idct(X86Context& c) {
    Push(c, c.esi);  // 000CFB20 push esi
    c.ecx = R32(c.esp + 0x8u);  // 000CFB21 mov ecx, [esp+0x08]
    c.edx = c.ecx;  // 000CFB25 mov edx, ecx
    c.mm[0] = R64(c.ecx);  // 000CFB27 movq mm0, [ecx]
    c.mm[1] = R64(c.ecx + 0x8u);  // 000CFB2A movq mm1, [ecx+0x08]
    c.esi = 0x8C0100u;  // 000CFB2E lea esi, [0x008C0100]
    c.mm[2] = c.mm[0];  // 000CFB34 movq mm2, mm0
    c.mm[3] = R64(c.esi);  // 000CFB37 movq mm3, [esi]
    c.mm[0] = ShufW(c.mm[0], 0x88);  // 000CFB3A pshufw mm0, mm0, 0x88
    c.mm[4] = R64(c.esi + 0x8u);  // 000CFB3E movq mm4, [esi+0x08]
    c.mm[5] = c.mm[1];  // 000CFB42 movq mm5, mm1
    c.mm[3] = MaddWD(c.mm[3], c.mm[0]);  // 000CFB45 pmaddwd mm3, mm0
    c.mm[6] = R64(c.esi + 0x20u);  // 000CFB48 movq mm6, [esi+0x20]
    c.mm[1] = ShufW(c.mm[1], 0x88);  // 000CFB4C pshufw mm1, mm1, 0x88
    c.mm[4] = MaddWD(c.mm[4], c.mm[1]);  // 000CFB50 pmaddwd mm4, mm1
    c.mm[7] = R64(c.esi + 0x28u);  // 000CFB53 movq mm7, [esi+0x28]
    c.mm[2] = ShufW(c.mm[2], 0xDD);  // 000CFB57 pshufw mm2, mm2, 0xDD
    c.mm[6] = MaddWD(c.mm[6], c.mm[2]);  // 000CFB5B pmaddwd mm6, mm2
    c.mm[5] = ShufW(c.mm[5], 0xDD);  // 000CFB5E pshufw mm5, mm5, 0xDD
    c.mm[7] = MaddWD(c.mm[7], c.mm[5]);  // 000CFB62 pmaddwd mm7, mm5
    c.mm[3] = AddD(c.mm[3], R64(0x8C0090u));  // 000CFB65 paddd mm3, [0x008C0090]
    c.mm[0] = MaddWD(c.mm[0], R64(c.esi + 0x10u));  // 000CFB6C pmaddwd mm0, [esi+0x10]
    c.mm[3] = AddD(c.mm[3], c.mm[4]);  // 000CFB70 paddd mm3, mm4
    c.mm[1] = MaddWD(c.mm[1], R64(c.esi + 0x18u));  // 000CFB73 pmaddwd mm1, [esi+0x18]
    c.mm[4] = c.mm[3];  // 000CFB77 movq mm4, mm3
    c.mm[2] = MaddWD(c.mm[2], R64(c.esi + 0x30u));  // 000CFB7A pmaddwd mm2, [esi+0x30]
    c.mm[6] = AddD(c.mm[6], c.mm[7]);  // 000CFB7E paddd mm6, mm7
    c.mm[5] = MaddWD(c.mm[5], R64(c.esi + 0x38u));  // 000CFB81 pmaddwd mm5, [esi+0x38]
    c.mm[3] = AddD(c.mm[3], c.mm[6]);  // 000CFB85 paddd mm3, mm6
    c.mm[0] = AddD(c.mm[0], R64(0x8C0090u));  // 000CFB88 paddd mm0, [0x008C0090]
    c.mm[3] = SarD(c.mm[3], 15);  // 000CFB8F psrad mm3, 0x0F
    c.mm[0] = AddD(c.mm[0], c.mm[1]);  // 000CFB93 paddd mm0, mm1
    c.mm[4] = SubD(c.mm[4], c.mm[6]);  // 000CFB96 psubd mm4, mm6
    c.mm[7] = c.mm[0];  // 000CFB99 movq mm7, mm0
    c.mm[2] = AddD(c.mm[2], c.mm[5]);  // 000CFB9C paddd mm2, mm5
    c.mm[0] = AddD(c.mm[0], c.mm[2]);  // 000CFB9F paddd mm0, mm2
    c.mm[4] = SarD(c.mm[4], 15);  // 000CFBA2 psrad mm4, 0x0F
    c.mm[7] = SubD(c.mm[7], c.mm[2]);  // 000CFBA6 psubd mm7, mm2
    c.mm[0] = SarD(c.mm[0], 15);  // 000CFBA9 psrad mm0, 0x0F
    c.mm[7] = SarD(c.mm[7], 15);  // 000CFBAD psrad mm7, 0x0F
    c.mm[3] = PackSSDW(c.mm[3], c.mm[0]);  // 000CFBB1 packssdw mm3, mm0
    c.mm[7] = PackSSDW(c.mm[7], c.mm[4]);  // 000CFBB4 packssdw mm7, mm4
    c.mm[7] = ShufW(c.mm[7], 0xB1);  // 000CFBB7 pshufw mm7, mm7, 0xB1
    c.mm[0] = R64(c.ecx + 0x10u);  // 000CFBBB movq mm0, [ecx+0x10]
    W64(c.edx, c.mm[3]);  // 000CFBBF movq [edx], mm3
    c.mm[1] = R64(c.ecx + 0x18u);  // 000CFBC2 movq mm1, [ecx+0x18]
    W64(c.edx + 0x8u, c.mm[7]);  // 000CFBC6 movq [edx+0x08], mm7
    c.esi = 0x8C0140u;  // 000CFBCA lea esi, [0x008C0140]
    c.mm[2] = c.mm[0];  // 000CFBD0 movq mm2, mm0
    c.mm[3] = R64(c.esi);  // 000CFBD3 movq mm3, [esi]
    c.mm[0] = ShufW(c.mm[0], 0x88);  // 000CFBD6 pshufw mm0, mm0, 0x88
    c.mm[4] = R64(c.esi + 0x8u);  // 000CFBDA movq mm4, [esi+0x08]
    c.mm[5] = c.mm[1];  // 000CFBDE movq mm5, mm1
    c.mm[3] = MaddWD(c.mm[3], c.mm[0]);  // 000CFBE1 pmaddwd mm3, mm0
    c.mm[6] = R64(c.esi + 0x20u);  // 000CFBE4 movq mm6, [esi+0x20]
    c.mm[1] = ShufW(c.mm[1], 0x88);  // 000CFBE8 pshufw mm1, mm1, 0x88
    c.mm[4] = MaddWD(c.mm[4], c.mm[1]);  // 000CFBEC pmaddwd mm4, mm1
    c.mm[7] = R64(c.esi + 0x28u);  // 000CFBEF movq mm7, [esi+0x28]
    c.mm[2] = ShufW(c.mm[2], 0xDD);  // 000CFBF3 pshufw mm2, mm2, 0xDD
    c.mm[6] = MaddWD(c.mm[6], c.mm[2]);  // 000CFBF7 pmaddwd mm6, mm2
    c.mm[5] = ShufW(c.mm[5], 0xDD);  // 000CFBFA pshufw mm5, mm5, 0xDD
    c.mm[7] = MaddWD(c.mm[7], c.mm[5]);  // 000CFBFE pmaddwd mm7, mm5
    c.mm[3] = AddD(c.mm[3], R64(0x8C0090u));  // 000CFC01 paddd mm3, [0x008C0090]
    c.mm[0] = MaddWD(c.mm[0], R64(c.esi + 0x10u));  // 000CFC08 pmaddwd mm0, [esi+0x10]
    c.mm[3] = AddD(c.mm[3], c.mm[4]);  // 000CFC0C paddd mm3, mm4
    c.mm[1] = MaddWD(c.mm[1], R64(c.esi + 0x18u));  // 000CFC0F pmaddwd mm1, [esi+0x18]
    c.mm[4] = c.mm[3];  // 000CFC13 movq mm4, mm3
    c.mm[2] = MaddWD(c.mm[2], R64(c.esi + 0x30u));  // 000CFC16 pmaddwd mm2, [esi+0x30]
    c.mm[6] = AddD(c.mm[6], c.mm[7]);  // 000CFC1A paddd mm6, mm7
    c.mm[5] = MaddWD(c.mm[5], R64(c.esi + 0x38u));  // 000CFC1D pmaddwd mm5, [esi+0x38]
    c.mm[3] = AddD(c.mm[3], c.mm[6]);  // 000CFC21 paddd mm3, mm6
    c.mm[0] = AddD(c.mm[0], R64(0x8C0090u));  // 000CFC24 paddd mm0, [0x008C0090]
    c.mm[3] = SarD(c.mm[3], 15);  // 000CFC2B psrad mm3, 0x0F
    c.mm[0] = AddD(c.mm[0], c.mm[1]);  // 000CFC2F paddd mm0, mm1
    c.mm[4] = SubD(c.mm[4], c.mm[6]);  // 000CFC32 psubd mm4, mm6
    c.mm[7] = c.mm[0];  // 000CFC35 movq mm7, mm0
    c.mm[2] = AddD(c.mm[2], c.mm[5]);  // 000CFC38 paddd mm2, mm5
    c.mm[0] = AddD(c.mm[0], c.mm[2]);  // 000CFC3B paddd mm0, mm2
    c.mm[4] = SarD(c.mm[4], 15);  // 000CFC3E psrad mm4, 0x0F
    c.mm[7] = SubD(c.mm[7], c.mm[2]);  // 000CFC42 psubd mm7, mm2
    c.mm[0] = SarD(c.mm[0], 15);  // 000CFC45 psrad mm0, 0x0F
    c.mm[7] = SarD(c.mm[7], 15);  // 000CFC49 psrad mm7, 0x0F
    c.mm[3] = PackSSDW(c.mm[3], c.mm[0]);  // 000CFC4D packssdw mm3, mm0
    c.mm[7] = PackSSDW(c.mm[7], c.mm[4]);  // 000CFC50 packssdw mm7, mm4
    c.mm[7] = ShufW(c.mm[7], 0xB1);  // 000CFC53 pshufw mm7, mm7, 0xB1
    c.mm[0] = R64(c.ecx + 0x20u);  // 000CFC57 movq mm0, [ecx+0x20]
    W64(c.edx + 0x10u, c.mm[3]);  // 000CFC5B movq [edx+0x10], mm3
    c.mm[1] = R64(c.ecx + 0x28u);  // 000CFC5F movq mm1, [ecx+0x28]
    W64(c.edx + 0x18u, c.mm[7]);  // 000CFC63 movq [edx+0x18], mm7
    c.esi = 0x8C0180u;  // 000CFC67 lea esi, [0x008C0180]
    c.mm[2] = c.mm[0];  // 000CFC6D movq mm2, mm0
    c.mm[3] = R64(c.esi);  // 000CFC70 movq mm3, [esi]
    c.mm[0] = ShufW(c.mm[0], 0x88);  // 000CFC73 pshufw mm0, mm0, 0x88
    c.mm[4] = R64(c.esi + 0x8u);  // 000CFC77 movq mm4, [esi+0x08]
    c.mm[5] = c.mm[1];  // 000CFC7B movq mm5, mm1
    c.mm[3] = MaddWD(c.mm[3], c.mm[0]);  // 000CFC7E pmaddwd mm3, mm0
    c.mm[6] = R64(c.esi + 0x20u);  // 000CFC81 movq mm6, [esi+0x20]
    c.mm[1] = ShufW(c.mm[1], 0x88);  // 000CFC85 pshufw mm1, mm1, 0x88
    c.mm[4] = MaddWD(c.mm[4], c.mm[1]);  // 000CFC89 pmaddwd mm4, mm1
    c.mm[7] = R64(c.esi + 0x28u);  // 000CFC8C movq mm7, [esi+0x28]
    c.mm[2] = ShufW(c.mm[2], 0xDD);  // 000CFC90 pshufw mm2, mm2, 0xDD
    c.mm[6] = MaddWD(c.mm[6], c.mm[2]);  // 000CFC94 pmaddwd mm6, mm2
    c.mm[5] = ShufW(c.mm[5], 0xDD);  // 000CFC97 pshufw mm5, mm5, 0xDD
    c.mm[7] = MaddWD(c.mm[7], c.mm[5]);  // 000CFC9B pmaddwd mm7, mm5
    c.mm[3] = AddD(c.mm[3], R64(0x8C0090u));  // 000CFC9E paddd mm3, [0x008C0090]
    c.mm[0] = MaddWD(c.mm[0], R64(c.esi + 0x10u));  // 000CFCA5 pmaddwd mm0, [esi+0x10]
    c.mm[3] = AddD(c.mm[3], c.mm[4]);  // 000CFCA9 paddd mm3, mm4
    c.mm[1] = MaddWD(c.mm[1], R64(c.esi + 0x18u));  // 000CFCAC pmaddwd mm1, [esi+0x18]
    c.mm[4] = c.mm[3];  // 000CFCB0 movq mm4, mm3
    c.mm[2] = MaddWD(c.mm[2], R64(c.esi + 0x30u));  // 000CFCB3 pmaddwd mm2, [esi+0x30]
    c.mm[6] = AddD(c.mm[6], c.mm[7]);  // 000CFCB7 paddd mm6, mm7
    c.mm[5] = MaddWD(c.mm[5], R64(c.esi + 0x38u));  // 000CFCBA pmaddwd mm5, [esi+0x38]
    c.mm[3] = AddD(c.mm[3], c.mm[6]);  // 000CFCBE paddd mm3, mm6
    c.mm[0] = AddD(c.mm[0], R64(0x8C0090u));  // 000CFCC1 paddd mm0, [0x008C0090]
    c.mm[3] = SarD(c.mm[3], 15);  // 000CFCC8 psrad mm3, 0x0F
    c.mm[0] = AddD(c.mm[0], c.mm[1]);  // 000CFCCC paddd mm0, mm1
    c.mm[4] = SubD(c.mm[4], c.mm[6]);  // 000CFCCF psubd mm4, mm6
    c.mm[7] = c.mm[0];  // 000CFCD2 movq mm7, mm0
    c.mm[2] = AddD(c.mm[2], c.mm[5]);  // 000CFCD5 paddd mm2, mm5
    c.mm[0] = AddD(c.mm[0], c.mm[2]);  // 000CFCD8 paddd mm0, mm2
    c.mm[4] = SarD(c.mm[4], 15);  // 000CFCDB psrad mm4, 0x0F
    c.mm[7] = SubD(c.mm[7], c.mm[2]);  // 000CFCDF psubd mm7, mm2
    c.mm[0] = SarD(c.mm[0], 15);  // 000CFCE2 psrad mm0, 0x0F
    c.mm[7] = SarD(c.mm[7], 15);  // 000CFCE6 psrad mm7, 0x0F
    c.mm[3] = PackSSDW(c.mm[3], c.mm[0]);  // 000CFCEA packssdw mm3, mm0
    c.mm[7] = PackSSDW(c.mm[7], c.mm[4]);  // 000CFCED packssdw mm7, mm4
    c.mm[7] = ShufW(c.mm[7], 0xB1);  // 000CFCF0 pshufw mm7, mm7, 0xB1
    c.mm[0] = R64(c.ecx + 0x30u);  // 000CFCF4 movq mm0, [ecx+0x30]
    W64(c.edx + 0x20u, c.mm[3]);  // 000CFCF8 movq [edx+0x20], mm3
    c.mm[1] = R64(c.ecx + 0x38u);  // 000CFCFC movq mm1, [ecx+0x38]
    W64(c.edx + 0x28u, c.mm[7]);  // 000CFD00 movq [edx+0x28], mm7
    c.esi = 0x8C01C0u;  // 000CFD04 lea esi, [0x008C01C0]
    c.mm[2] = c.mm[0];  // 000CFD0A movq mm2, mm0
    c.mm[3] = R64(c.esi);  // 000CFD0D movq mm3, [esi]
    c.mm[0] = ShufW(c.mm[0], 0x88);  // 000CFD10 pshufw mm0, mm0, 0x88
    c.mm[4] = R64(c.esi + 0x8u);  // 000CFD14 movq mm4, [esi+0x08]
    c.mm[5] = c.mm[1];  // 000CFD18 movq mm5, mm1
    c.mm[3] = MaddWD(c.mm[3], c.mm[0]);  // 000CFD1B pmaddwd mm3, mm0
    c.mm[6] = R64(c.esi + 0x20u);  // 000CFD1E movq mm6, [esi+0x20]
    c.mm[1] = ShufW(c.mm[1], 0x88);  // 000CFD22 pshufw mm1, mm1, 0x88
    c.mm[4] = MaddWD(c.mm[4], c.mm[1]);  // 000CFD26 pmaddwd mm4, mm1
    c.mm[7] = R64(c.esi + 0x28u);  // 000CFD29 movq mm7, [esi+0x28]
    c.mm[2] = ShufW(c.mm[2], 0xDD);  // 000CFD2D pshufw mm2, mm2, 0xDD
    c.mm[6] = MaddWD(c.mm[6], c.mm[2]);  // 000CFD31 pmaddwd mm6, mm2
    c.mm[5] = ShufW(c.mm[5], 0xDD);  // 000CFD34 pshufw mm5, mm5, 0xDD
    c.mm[7] = MaddWD(c.mm[7], c.mm[5]);  // 000CFD38 pmaddwd mm7, mm5
    c.mm[3] = AddD(c.mm[3], R64(0x8C0090u));  // 000CFD3B paddd mm3, [0x008C0090]
    c.mm[0] = MaddWD(c.mm[0], R64(c.esi + 0x10u));  // 000CFD42 pmaddwd mm0, [esi+0x10]
    c.mm[3] = AddD(c.mm[3], c.mm[4]);  // 000CFD46 paddd mm3, mm4
    c.mm[1] = MaddWD(c.mm[1], R64(c.esi + 0x18u));  // 000CFD49 pmaddwd mm1, [esi+0x18]
    c.mm[4] = c.mm[3];  // 000CFD4D movq mm4, mm3
    c.mm[2] = MaddWD(c.mm[2], R64(c.esi + 0x30u));  // 000CFD50 pmaddwd mm2, [esi+0x30]
    c.mm[6] = AddD(c.mm[6], c.mm[7]);  // 000CFD54 paddd mm6, mm7
    c.mm[5] = MaddWD(c.mm[5], R64(c.esi + 0x38u));  // 000CFD57 pmaddwd mm5, [esi+0x38]
    c.mm[3] = AddD(c.mm[3], c.mm[6]);  // 000CFD5B paddd mm3, mm6
    c.mm[0] = AddD(c.mm[0], R64(0x8C0090u));  // 000CFD5E paddd mm0, [0x008C0090]
    c.mm[3] = SarD(c.mm[3], 15);  // 000CFD65 psrad mm3, 0x0F
    c.mm[0] = AddD(c.mm[0], c.mm[1]);  // 000CFD69 paddd mm0, mm1
    c.mm[4] = SubD(c.mm[4], c.mm[6]);  // 000CFD6C psubd mm4, mm6
    c.mm[7] = c.mm[0];  // 000CFD6F movq mm7, mm0
    c.mm[2] = AddD(c.mm[2], c.mm[5]);  // 000CFD72 paddd mm2, mm5
    c.mm[0] = AddD(c.mm[0], c.mm[2]);  // 000CFD75 paddd mm0, mm2
    c.mm[4] = SarD(c.mm[4], 15);  // 000CFD78 psrad mm4, 0x0F
    c.mm[7] = SubD(c.mm[7], c.mm[2]);  // 000CFD7C psubd mm7, mm2
    c.mm[0] = SarD(c.mm[0], 15);  // 000CFD7F psrad mm0, 0x0F
    c.mm[7] = SarD(c.mm[7], 15);  // 000CFD83 psrad mm7, 0x0F
    c.mm[3] = PackSSDW(c.mm[3], c.mm[0]);  // 000CFD87 packssdw mm3, mm0
    c.mm[7] = PackSSDW(c.mm[7], c.mm[4]);  // 000CFD8A packssdw mm7, mm4
    c.mm[7] = ShufW(c.mm[7], 0xB1);  // 000CFD8D pshufw mm7, mm7, 0xB1
    c.mm[0] = R64(c.ecx + 0x40u);  // 000CFD91 movq mm0, [ecx+0x40]
    W64(c.edx + 0x30u, c.mm[3]);  // 000CFD95 movq [edx+0x30], mm3
    c.mm[1] = R64(c.ecx + 0x48u);  // 000CFD99 movq mm1, [ecx+0x48]
    W64(c.edx + 0x38u, c.mm[7]);  // 000CFD9D movq [edx+0x38], mm7
    c.esi = 0x8C0100u;  // 000CFDA1 lea esi, [0x008C0100]
    c.mm[2] = c.mm[0];  // 000CFDA7 movq mm2, mm0
    c.mm[3] = R64(c.esi);  // 000CFDAA movq mm3, [esi]
    c.mm[0] = ShufW(c.mm[0], 0x88);  // 000CFDAD pshufw mm0, mm0, 0x88
    c.mm[4] = R64(c.esi + 0x8u);  // 000CFDB1 movq mm4, [esi+0x08]
    c.mm[5] = c.mm[1];  // 000CFDB5 movq mm5, mm1
    c.mm[3] = MaddWD(c.mm[3], c.mm[0]);  // 000CFDB8 pmaddwd mm3, mm0
    c.mm[6] = R64(c.esi + 0x20u);  // 000CFDBB movq mm6, [esi+0x20]
    c.mm[1] = ShufW(c.mm[1], 0x88);  // 000CFDBF pshufw mm1, mm1, 0x88
    c.mm[4] = MaddWD(c.mm[4], c.mm[1]);  // 000CFDC3 pmaddwd mm4, mm1
    c.mm[7] = R64(c.esi + 0x28u);  // 000CFDC6 movq mm7, [esi+0x28]
    c.mm[2] = ShufW(c.mm[2], 0xDD);  // 000CFDCA pshufw mm2, mm2, 0xDD
    c.mm[6] = MaddWD(c.mm[6], c.mm[2]);  // 000CFDCE pmaddwd mm6, mm2
    c.mm[5] = ShufW(c.mm[5], 0xDD);  // 000CFDD1 pshufw mm5, mm5, 0xDD
    c.mm[7] = MaddWD(c.mm[7], c.mm[5]);  // 000CFDD5 pmaddwd mm7, mm5
    c.mm[3] = AddD(c.mm[3], R64(0x8C0090u));  // 000CFDD8 paddd mm3, [0x008C0090]
    c.mm[0] = MaddWD(c.mm[0], R64(c.esi + 0x10u));  // 000CFDDF pmaddwd mm0, [esi+0x10]
    c.mm[3] = AddD(c.mm[3], c.mm[4]);  // 000CFDE3 paddd mm3, mm4
    c.mm[1] = MaddWD(c.mm[1], R64(c.esi + 0x18u));  // 000CFDE6 pmaddwd mm1, [esi+0x18]
    c.mm[4] = c.mm[3];  // 000CFDEA movq mm4, mm3
    c.mm[2] = MaddWD(c.mm[2], R64(c.esi + 0x30u));  // 000CFDED pmaddwd mm2, [esi+0x30]
    c.mm[6] = AddD(c.mm[6], c.mm[7]);  // 000CFDF1 paddd mm6, mm7
    c.mm[5] = MaddWD(c.mm[5], R64(c.esi + 0x38u));  // 000CFDF4 pmaddwd mm5, [esi+0x38]
    c.mm[3] = AddD(c.mm[3], c.mm[6]);  // 000CFDF8 paddd mm3, mm6
    c.mm[0] = AddD(c.mm[0], R64(0x8C0090u));  // 000CFDFB paddd mm0, [0x008C0090]
    c.mm[3] = SarD(c.mm[3], 15);  // 000CFE02 psrad mm3, 0x0F
    c.mm[0] = AddD(c.mm[0], c.mm[1]);  // 000CFE06 paddd mm0, mm1
    c.mm[4] = SubD(c.mm[4], c.mm[6]);  // 000CFE09 psubd mm4, mm6
    c.mm[7] = c.mm[0];  // 000CFE0C movq mm7, mm0
    c.mm[2] = AddD(c.mm[2], c.mm[5]);  // 000CFE0F paddd mm2, mm5
    c.mm[0] = AddD(c.mm[0], c.mm[2]);  // 000CFE12 paddd mm0, mm2
    c.mm[4] = SarD(c.mm[4], 15);  // 000CFE15 psrad mm4, 0x0F
    c.mm[7] = SubD(c.mm[7], c.mm[2]);  // 000CFE19 psubd mm7, mm2
    c.mm[0] = SarD(c.mm[0], 15);  // 000CFE1C psrad mm0, 0x0F
    c.mm[7] = SarD(c.mm[7], 15);  // 000CFE20 psrad mm7, 0x0F
    c.mm[3] = PackSSDW(c.mm[3], c.mm[0]);  // 000CFE24 packssdw mm3, mm0
    c.mm[7] = PackSSDW(c.mm[7], c.mm[4]);  // 000CFE27 packssdw mm7, mm4
    c.mm[7] = ShufW(c.mm[7], 0xB1);  // 000CFE2A pshufw mm7, mm7, 0xB1
    c.mm[0] = R64(c.ecx + 0x50u);  // 000CFE2E movq mm0, [ecx+0x50]
    W64(c.edx + 0x40u, c.mm[3]);  // 000CFE32 movq [edx+0x40], mm3
    c.mm[1] = R64(c.ecx + 0x58u);  // 000CFE36 movq mm1, [ecx+0x58]
    W64(c.edx + 0x48u, c.mm[7]);  // 000CFE3A movq [edx+0x48], mm7
    c.esi = 0x8C01C0u;  // 000CFE3E lea esi, [0x008C01C0]
    c.mm[2] = c.mm[0];  // 000CFE44 movq mm2, mm0
    c.mm[3] = R64(c.esi);  // 000CFE47 movq mm3, [esi]
    c.mm[0] = ShufW(c.mm[0], 0x88);  // 000CFE4A pshufw mm0, mm0, 0x88
    c.mm[4] = R64(c.esi + 0x8u);  // 000CFE4E movq mm4, [esi+0x08]
    c.mm[5] = c.mm[1];  // 000CFE52 movq mm5, mm1
    c.mm[3] = MaddWD(c.mm[3], c.mm[0]);  // 000CFE55 pmaddwd mm3, mm0
    c.mm[6] = R64(c.esi + 0x20u);  // 000CFE58 movq mm6, [esi+0x20]
    c.mm[1] = ShufW(c.mm[1], 0x88);  // 000CFE5C pshufw mm1, mm1, 0x88
    c.mm[4] = MaddWD(c.mm[4], c.mm[1]);  // 000CFE60 pmaddwd mm4, mm1
    c.mm[7] = R64(c.esi + 0x28u);  // 000CFE63 movq mm7, [esi+0x28]
    c.mm[2] = ShufW(c.mm[2], 0xDD);  // 000CFE67 pshufw mm2, mm2, 0xDD
    c.mm[6] = MaddWD(c.mm[6], c.mm[2]);  // 000CFE6B pmaddwd mm6, mm2
    c.mm[5] = ShufW(c.mm[5], 0xDD);  // 000CFE6E pshufw mm5, mm5, 0xDD
    c.mm[7] = MaddWD(c.mm[7], c.mm[5]);  // 000CFE72 pmaddwd mm7, mm5
    c.mm[3] = AddD(c.mm[3], R64(0x8C0090u));  // 000CFE75 paddd mm3, [0x008C0090]
    c.mm[0] = MaddWD(c.mm[0], R64(c.esi + 0x10u));  // 000CFE7C pmaddwd mm0, [esi+0x10]
    c.mm[3] = AddD(c.mm[3], c.mm[4]);  // 000CFE80 paddd mm3, mm4
    c.mm[1] = MaddWD(c.mm[1], R64(c.esi + 0x18u));  // 000CFE83 pmaddwd mm1, [esi+0x18]
    c.mm[4] = c.mm[3];  // 000CFE87 movq mm4, mm3
    c.mm[2] = MaddWD(c.mm[2], R64(c.esi + 0x30u));  // 000CFE8A pmaddwd mm2, [esi+0x30]
    c.mm[6] = AddD(c.mm[6], c.mm[7]);  // 000CFE8E paddd mm6, mm7
    c.mm[5] = MaddWD(c.mm[5], R64(c.esi + 0x38u));  // 000CFE91 pmaddwd mm5, [esi+0x38]
    c.mm[3] = AddD(c.mm[3], c.mm[6]);  // 000CFE95 paddd mm3, mm6
    c.mm[0] = AddD(c.mm[0], R64(0x8C0090u));  // 000CFE98 paddd mm0, [0x008C0090]
    c.mm[3] = SarD(c.mm[3], 15);  // 000CFE9F psrad mm3, 0x0F
    c.mm[0] = AddD(c.mm[0], c.mm[1]);  // 000CFEA3 paddd mm0, mm1
    c.mm[4] = SubD(c.mm[4], c.mm[6]);  // 000CFEA6 psubd mm4, mm6
    c.mm[7] = c.mm[0];  // 000CFEA9 movq mm7, mm0
    c.mm[2] = AddD(c.mm[2], c.mm[5]);  // 000CFEAC paddd mm2, mm5
    c.mm[0] = AddD(c.mm[0], c.mm[2]);  // 000CFEAF paddd mm0, mm2
    c.mm[4] = SarD(c.mm[4], 15);  // 000CFEB2 psrad mm4, 0x0F
    c.mm[7] = SubD(c.mm[7], c.mm[2]);  // 000CFEB6 psubd mm7, mm2
    c.mm[0] = SarD(c.mm[0], 15);  // 000CFEB9 psrad mm0, 0x0F
    c.mm[7] = SarD(c.mm[7], 15);  // 000CFEBD psrad mm7, 0x0F
    c.mm[3] = PackSSDW(c.mm[3], c.mm[0]);  // 000CFEC1 packssdw mm3, mm0
    c.mm[7] = PackSSDW(c.mm[7], c.mm[4]);  // 000CFEC4 packssdw mm7, mm4
    c.mm[7] = ShufW(c.mm[7], 0xB1);  // 000CFEC7 pshufw mm7, mm7, 0xB1
    c.mm[0] = R64(c.ecx + 0x60u);  // 000CFECB movq mm0, [ecx+0x60]
    W64(c.edx + 0x50u, c.mm[3]);  // 000CFECF movq [edx+0x50], mm3
    c.mm[1] = R64(c.ecx + 0x68u);  // 000CFED3 movq mm1, [ecx+0x68]
    W64(c.edx + 0x58u, c.mm[7]);  // 000CFED7 movq [edx+0x58], mm7
    c.esi = 0x8C0180u;  // 000CFEDB lea esi, [0x008C0180]
    c.mm[2] = c.mm[0];  // 000CFEE1 movq mm2, mm0
    c.mm[3] = R64(c.esi);  // 000CFEE4 movq mm3, [esi]
    c.mm[0] = ShufW(c.mm[0], 0x88);  // 000CFEE7 pshufw mm0, mm0, 0x88
    c.mm[4] = R64(c.esi + 0x8u);  // 000CFEEB movq mm4, [esi+0x08]
    c.mm[5] = c.mm[1];  // 000CFEEF movq mm5, mm1
    c.mm[3] = MaddWD(c.mm[3], c.mm[0]);  // 000CFEF2 pmaddwd mm3, mm0
    c.mm[6] = R64(c.esi + 0x20u);  // 000CFEF5 movq mm6, [esi+0x20]
    c.mm[1] = ShufW(c.mm[1], 0x88);  // 000CFEF9 pshufw mm1, mm1, 0x88
    c.mm[4] = MaddWD(c.mm[4], c.mm[1]);  // 000CFEFD pmaddwd mm4, mm1
    c.mm[7] = R64(c.esi + 0x28u);  // 000CFF00 movq mm7, [esi+0x28]
    c.mm[2] = ShufW(c.mm[2], 0xDD);  // 000CFF04 pshufw mm2, mm2, 0xDD
    c.mm[6] = MaddWD(c.mm[6], c.mm[2]);  // 000CFF08 pmaddwd mm6, mm2
    c.mm[5] = ShufW(c.mm[5], 0xDD);  // 000CFF0B pshufw mm5, mm5, 0xDD
    c.mm[7] = MaddWD(c.mm[7], c.mm[5]);  // 000CFF0F pmaddwd mm7, mm5
    c.mm[3] = AddD(c.mm[3], R64(0x8C0090u));  // 000CFF12 paddd mm3, [0x008C0090]
    c.mm[0] = MaddWD(c.mm[0], R64(c.esi + 0x10u));  // 000CFF19 pmaddwd mm0, [esi+0x10]
    c.mm[3] = AddD(c.mm[3], c.mm[4]);  // 000CFF1D paddd mm3, mm4
    c.mm[1] = MaddWD(c.mm[1], R64(c.esi + 0x18u));  // 000CFF20 pmaddwd mm1, [esi+0x18]
    c.mm[4] = c.mm[3];  // 000CFF24 movq mm4, mm3
    c.mm[2] = MaddWD(c.mm[2], R64(c.esi + 0x30u));  // 000CFF27 pmaddwd mm2, [esi+0x30]
    c.mm[6] = AddD(c.mm[6], c.mm[7]);  // 000CFF2B paddd mm6, mm7
    c.mm[5] = MaddWD(c.mm[5], R64(c.esi + 0x38u));  // 000CFF2E pmaddwd mm5, [esi+0x38]
    c.mm[3] = AddD(c.mm[3], c.mm[6]);  // 000CFF32 paddd mm3, mm6
    c.mm[0] = AddD(c.mm[0], R64(0x8C0090u));  // 000CFF35 paddd mm0, [0x008C0090]
    c.mm[3] = SarD(c.mm[3], 15);  // 000CFF3C psrad mm3, 0x0F
    c.mm[0] = AddD(c.mm[0], c.mm[1]);  // 000CFF40 paddd mm0, mm1
    c.mm[4] = SubD(c.mm[4], c.mm[6]);  // 000CFF43 psubd mm4, mm6
    c.mm[7] = c.mm[0];  // 000CFF46 movq mm7, mm0
    c.mm[2] = AddD(c.mm[2], c.mm[5]);  // 000CFF49 paddd mm2, mm5
    c.mm[0] = AddD(c.mm[0], c.mm[2]);  // 000CFF4C paddd mm0, mm2
    c.mm[4] = SarD(c.mm[4], 15);  // 000CFF4F psrad mm4, 0x0F
    c.mm[7] = SubD(c.mm[7], c.mm[2]);  // 000CFF53 psubd mm7, mm2
    c.mm[0] = SarD(c.mm[0], 15);  // 000CFF56 psrad mm0, 0x0F
    c.mm[7] = SarD(c.mm[7], 15);  // 000CFF5A psrad mm7, 0x0F
    c.mm[3] = PackSSDW(c.mm[3], c.mm[0]);  // 000CFF5E packssdw mm3, mm0
    c.mm[7] = PackSSDW(c.mm[7], c.mm[4]);  // 000CFF61 packssdw mm7, mm4
    c.mm[7] = ShufW(c.mm[7], 0xB1);  // 000CFF64 pshufw mm7, mm7, 0xB1
    c.mm[0] = R64(c.ecx + 0x70u);  // 000CFF68 movq mm0, [ecx+0x70]
    W64(c.edx + 0x60u, c.mm[3]);  // 000CFF6C movq [edx+0x60], mm3
    c.mm[1] = R64(c.ecx + 0x78u);  // 000CFF70 movq mm1, [ecx+0x78]
    W64(c.edx + 0x68u, c.mm[7]);  // 000CFF74 movq [edx+0x68], mm7
    c.esi = 0x8C0140u;  // 000CFF78 lea esi, [0x008C0140]
    c.mm[2] = c.mm[0];  // 000CFF7E movq mm2, mm0
    c.mm[3] = R64(c.esi);  // 000CFF81 movq mm3, [esi]
    c.mm[0] = ShufW(c.mm[0], 0x88);  // 000CFF84 pshufw mm0, mm0, 0x88
    c.mm[4] = R64(c.esi + 0x8u);  // 000CFF88 movq mm4, [esi+0x08]
    c.mm[5] = c.mm[1];  // 000CFF8C movq mm5, mm1
    c.mm[3] = MaddWD(c.mm[3], c.mm[0]);  // 000CFF8F pmaddwd mm3, mm0
    c.mm[6] = R64(c.esi + 0x20u);  // 000CFF92 movq mm6, [esi+0x20]
    c.mm[1] = ShufW(c.mm[1], 0x88);  // 000CFF96 pshufw mm1, mm1, 0x88
    c.mm[4] = MaddWD(c.mm[4], c.mm[1]);  // 000CFF9A pmaddwd mm4, mm1
    c.mm[7] = R64(c.esi + 0x28u);  // 000CFF9D movq mm7, [esi+0x28]
    c.mm[2] = ShufW(c.mm[2], 0xDD);  // 000CFFA1 pshufw mm2, mm2, 0xDD
    c.mm[6] = MaddWD(c.mm[6], c.mm[2]);  // 000CFFA5 pmaddwd mm6, mm2
    c.mm[5] = ShufW(c.mm[5], 0xDD);  // 000CFFA8 pshufw mm5, mm5, 0xDD
    c.mm[7] = MaddWD(c.mm[7], c.mm[5]);  // 000CFFAC pmaddwd mm7, mm5
    c.mm[3] = AddD(c.mm[3], R64(0x8C0090u));  // 000CFFAF paddd mm3, [0x008C0090]
    c.mm[0] = MaddWD(c.mm[0], R64(c.esi + 0x10u));  // 000CFFB6 pmaddwd mm0, [esi+0x10]
    c.mm[3] = AddD(c.mm[3], c.mm[4]);  // 000CFFBA paddd mm3, mm4
    c.mm[1] = MaddWD(c.mm[1], R64(c.esi + 0x18u));  // 000CFFBD pmaddwd mm1, [esi+0x18]
    c.mm[4] = c.mm[3];  // 000CFFC1 movq mm4, mm3
    c.mm[2] = MaddWD(c.mm[2], R64(c.esi + 0x30u));  // 000CFFC4 pmaddwd mm2, [esi+0x30]
    c.mm[6] = AddD(c.mm[6], c.mm[7]);  // 000CFFC8 paddd mm6, mm7
    c.mm[5] = MaddWD(c.mm[5], R64(c.esi + 0x38u));  // 000CFFCB pmaddwd mm5, [esi+0x38]
    c.mm[3] = AddD(c.mm[3], c.mm[6]);  // 000CFFCF paddd mm3, mm6
    c.mm[0] = AddD(c.mm[0], R64(0x8C0090u));  // 000CFFD2 paddd mm0, [0x008C0090]
    c.mm[3] = SarD(c.mm[3], 15);  // 000CFFD9 psrad mm3, 0x0F
    c.mm[0] = AddD(c.mm[0], c.mm[1]);  // 000CFFDD paddd mm0, mm1
    c.mm[4] = SubD(c.mm[4], c.mm[6]);  // 000CFFE0 psubd mm4, mm6
    c.mm[7] = c.mm[0];  // 000CFFE3 movq mm7, mm0
    c.mm[2] = AddD(c.mm[2], c.mm[5]);  // 000CFFE6 paddd mm2, mm5
    c.mm[0] = AddD(c.mm[0], c.mm[2]);  // 000CFFE9 paddd mm0, mm2
    c.mm[4] = SarD(c.mm[4], 15);  // 000CFFEC psrad mm4, 0x0F
    c.mm[7] = SubD(c.mm[7], c.mm[2]);  // 000CFFF0 psubd mm7, mm2
    c.mm[0] = SarD(c.mm[0], 15);  // 000CFFF3 psrad mm0, 0x0F
    c.mm[7] = SarD(c.mm[7], 15);  // 000CFFF7 psrad mm7, 0x0F
    c.mm[3] = PackSSDW(c.mm[3], c.mm[0]);  // 000CFFFB packssdw mm3, mm0
    c.mm[7] = PackSSDW(c.mm[7], c.mm[4]);  // 000CFFFE packssdw mm7, mm4
    c.mm[7] = ShufW(c.mm[7], 0xB1);  // 000D0001 pshufw mm7, mm7, 0xB1
    W64(c.edx + 0x70u, c.mm[3]);  // 000D0005 movq [edx+0x70], mm3
    c.mm[0] = R64(c.edx + 0x50u);  // 000D0009 movq mm0, [edx+0x50]
    W64(c.edx + 0x78u, c.mm[7]);  // 000D000D movq [edx+0x78], mm7
    c.mm[1] = R64(0x8C00E0u);  // 000D0011 movq mm1, [0x008C00E0]
    c.mm[2] = c.mm[0];  // 000D0018 movq mm2, mm0
    c.mm[3] = R64(c.edx + 0x30u);  // 000D001B movq mm3, [edx+0x30]
    c.mm[0] = MulHW(c.mm[0], c.mm[1]);  // 000D001F pmulhw mm0, mm1
    c.mm[4] = R64(c.edx + 0x70u);  // 000D0022 movq mm4, [edx+0x70]
    c.mm[1] = MulHW(c.mm[1], c.mm[3]);  // 000D0026 pmulhw mm1, mm3
    c.mm[5] = R64(0x8C00C0u);  // 000D0029 movq mm5, [0x008C00C0]
    c.mm[6] = c.mm[4];  // 000D0030 movq mm6, mm4
    c.mm[4] = MulHW(c.mm[4], c.mm[5]);  // 000D0033 pmulhw mm4, mm5
    c.mm[0] = AddSW(c.mm[0], c.mm[2]);  // 000D0036 paddsw mm0, mm2
    c.mm[5] = MulHW(c.mm[5], R64(c.edx + 0x10u));  // 000D0039 pmulhw mm5, [edx+0x10]
    c.mm[1] = AddSW(c.mm[1], c.mm[3]);  // 000D003D paddsw mm1, mm3
    c.mm[7] = R64(c.edx + 0x60u);  // 000D0040 movq mm7, [edx+0x60]
    c.mm[0] = AddSW(c.mm[0], c.mm[3]);  // 000D0044 paddsw mm0, mm3
    c.mm[3] = R64(0x8C00D0u);  // 000D0047 movq mm3, [0x008C00D0]
    c.mm[2] = SubSW(c.mm[2], c.mm[1]);  // 000D004E psubsw mm2, mm1
    c.mm[7] = MulHW(c.mm[7], c.mm[3]);  // 000D0051 pmulhw mm7, mm3
    c.mm[1] = c.mm[0];  // 000D0054 movq mm1, mm0
    c.mm[3] = MulHW(c.mm[3], R64(c.edx + 0x20u));  // 000D0057 pmulhw mm3, [edx+0x20]
    c.mm[5] = SubSW(c.mm[5], c.mm[6]);  // 000D005B psubsw mm5, mm6
    c.mm[4] = AddSW(c.mm[4], R64(c.edx + 0x10u));  // 000D005E paddsw mm4, [edx+0x10]
    c.mm[0] = AddSW(c.mm[0], c.mm[4]);  // 000D0062 paddsw mm0, mm4
    c.mm[0] = AddSW(c.mm[0], R64(0x8C0080u));  // 000D0065 paddsw mm0, [0x008C0080]
    c.mm[4] = SubSW(c.mm[4], c.mm[1]);  // 000D006C psubsw mm4, mm1
    c.mm[7] = AddSW(c.mm[7], R64(c.edx + 0x20u));  // 000D006F paddsw mm7, [edx+0x20]
    c.mm[6] = c.mm[5];  // 000D0073 movq mm6, mm5
    c.mm[3] = SubSW(c.mm[3], R64(c.edx + 0x60u));  // 000D0076 psubsw mm3, [edx+0x60]
    c.mm[5] = SubSW(c.mm[5], c.mm[2]);  // 000D007A psubsw mm5, mm2
    c.mm[5] = AddSW(c.mm[5], R64(0x8C0080u));  // 000D007D paddsw mm5, [0x008C0080]
    c.mm[6] = AddSW(c.mm[6], c.mm[2]);  // 000D0084 paddsw mm6, mm2
    W64(c.edx + 0x70u, c.mm[0]);  // 000D0087 movq [edx+0x70], mm0
    c.mm[1] = c.mm[4];  // 000D008B movq mm1, mm4
    c.mm[2] = R64(0x8C00F0u);  // 000D008E movq mm2, [0x008C00F0]
    c.mm[4] = AddSW(c.mm[4], c.mm[5]);  // 000D0095 paddsw mm4, mm5
    c.mm[0] = R64(0x8C00F0u);  // 000D0098 movq mm0, [0x008C00F0]
    c.mm[2] = MulHW(c.mm[2], c.mm[4]);  // 000D009F pmulhw mm2, mm4
    W64(c.edx + 0x30u, c.mm[6]);  // 000D00A2 movq [edx+0x30], mm6
    c.mm[1] = SubSW(c.mm[1], c.mm[5]);  // 000D00A6 psubsw mm1, mm5
    c.mm[6] = R64(c.edx);  // 000D00A9 movq mm6, [edx]
    c.mm[0] = MulHW(c.mm[0], c.mm[1]);  // 000D00AC pmulhw mm0, mm1
    c.mm[5] = R64(c.edx + 0x40u);  // 000D00AF movq mm5, [edx+0x40]
    c.mm[4] = AddSW(c.mm[4], c.mm[2]);  // 000D00B3 paddsw mm4, mm2
    c.mm[4] = c.mm[4] | R64(0x8C0080u);  // 000D00B6 por mm4, [0x008C0080]
    c.mm[5] = AddSW(c.mm[5], c.mm[6]);  // 000D00BD paddsw mm5, mm6
    c.mm[6] = SubSW(c.mm[6], R64(c.edx + 0x40u));  // 000D00C0 psubsw mm6, [edx+0x40]
    c.mm[0] = AddSW(c.mm[0], c.mm[1]);  // 000D00C4 paddsw mm0, mm1
    c.mm[0] = c.mm[0] | R64(0x8C0080u);  // 000D00C7 por mm0, [0x008C0080]
    c.mm[2] = c.mm[5];  // 000D00CE movq mm2, mm5
    c.mm[5] = AddSW(c.mm[5], c.mm[7]);  // 000D00D1 paddsw mm5, mm7
    c.mm[1] = c.mm[6];  // 000D00D4 movq mm1, mm6
    c.mm[5] = AddSW(c.mm[5], R64(0x8C00A0u));  // 000D00D7 paddsw mm5, [0x008C00A0]
    c.mm[2] = SubSW(c.mm[2], c.mm[7]);  // 000D00DE psubsw mm2, mm7
    c.mm[7] = R64(c.edx + 0x70u);  // 000D00E1 movq mm7, [edx+0x70]
    c.mm[6] = AddSW(c.mm[6], c.mm[3]);  // 000D00E5 paddsw mm6, mm3
    c.mm[6] = AddSW(c.mm[6], R64(0x8C00A0u));  // 000D00E8 paddsw mm6, [0x008C00A0]
    c.mm[7] = AddSW(c.mm[7], c.mm[5]);  // 000D00EF paddsw mm7, mm5
    c.mm[7] = SarW(c.mm[7], 6);  // 000D00F2 psraw mm7, 0x06
    c.mm[1] = SubSW(c.mm[1], c.mm[3]);  // 000D00F6 psubsw mm1, mm3
    c.mm[2] = AddSW(c.mm[2], R64(0x8C00B0u));  // 000D00F9 paddsw mm2, [0x008C00B0]
    c.mm[3] = c.mm[6];  // 000D0100 movq mm3, mm6
    c.mm[1] = AddSW(c.mm[1], R64(0x8C00B0u));  // 000D0103 paddsw mm1, [0x008C00B0]
    c.mm[6] = AddSW(c.mm[6], c.mm[4]);  // 000D010A paddsw mm6, mm4
    W64(c.edx, c.mm[7]);  // 000D010D movq [edx], mm7
    c.mm[6] = SarW(c.mm[6], 6);  // 000D0110 psraw mm6, 0x06
    c.mm[7] = c.mm[1];  // 000D0114 movq mm7, mm1
    c.mm[1] = AddSW(c.mm[1], c.mm[0]);  // 000D0117 paddsw mm1, mm0
    W64(c.edx + 0x10u, c.mm[6]);  // 000D011A movq [edx+0x10], mm6
    c.mm[1] = SarW(c.mm[1], 6);  // 000D011E psraw mm1, 0x06
    c.mm[6] = R64(c.edx + 0x30u);  // 000D0122 movq mm6, [edx+0x30]
    c.mm[7] = SubSW(c.mm[7], c.mm[0]);  // 000D0126 psubsw mm7, mm0
    c.mm[6] = AddSW(c.mm[6], c.mm[2]);  // 000D0129 paddsw mm6, mm2
    c.mm[2] = SubSW(c.mm[2], R64(c.edx + 0x30u));  // 000D012C psubsw mm2, [edx+0x30]
    c.mm[7] = SarW(c.mm[7], 6);  // 000D0130 psraw mm7, 0x06
    W64(c.edx + 0x20u, c.mm[1]);  // 000D0134 movq [edx+0x20], mm1
    c.mm[6] = SarW(c.mm[6], 6);  // 000D0138 psraw mm6, 0x06
    c.mm[5] = SubSW(c.mm[5], R64(c.edx + 0x70u));  // 000D013C psubsw mm5, [edx+0x70]
    c.mm[2] = SarW(c.mm[2], 6);  // 000D0140 psraw mm2, 0x06
    W64(c.edx + 0x30u, c.mm[6]);  // 000D0144 movq [edx+0x30], mm6
    c.mm[3] = SubSW(c.mm[3], c.mm[4]);  // 000D0148 psubsw mm3, mm4
    W64(c.edx + 0x40u, c.mm[2]);  // 000D014B movq [edx+0x40], mm2
    c.mm[3] = SarW(c.mm[3], 6);  // 000D014F psraw mm3, 0x06
    W64(c.edx + 0x50u, c.mm[7]);  // 000D0153 movq [edx+0x50], mm7
    c.mm[5] = SarW(c.mm[5], 6);  // 000D0157 psraw mm5, 0x06
    W64(c.edx + 0x60u, c.mm[3]);  // 000D015B movq [edx+0x60], mm3
    W64(c.edx + 0x70u, c.mm[5]);  // 000D015F movq [edx+0x70], mm5
    c.mm[0] = R64(c.edx + 0x58u);  // 000D0163 movq mm0, [edx+0x58]
    c.edx = c.edx + 0x8u;  // 000D0167 add edx, 0x08
    c.mm[1] = R64(0x8C00E0u);  // 000D016A movq mm1, [0x008C00E0]
    c.mm[2] = c.mm[0];  // 000D0171 movq mm2, mm0
    c.mm[3] = R64(c.edx + 0x30u);  // 000D0174 movq mm3, [edx+0x30]
    c.mm[0] = MulHW(c.mm[0], c.mm[1]);  // 000D0178 pmulhw mm0, mm1
    c.mm[4] = R64(c.edx + 0x70u);  // 000D017B movq mm4, [edx+0x70]
    c.mm[1] = MulHW(c.mm[1], c.mm[3]);  // 000D017F pmulhw mm1, mm3
    c.mm[5] = R64(0x8C00C0u);  // 000D0182 movq mm5, [0x008C00C0]
    c.mm[6] = c.mm[4];  // 000D0189 movq mm6, mm4
    c.mm[4] = MulHW(c.mm[4], c.mm[5]);  // 000D018C pmulhw mm4, mm5
    c.mm[0] = AddSW(c.mm[0], c.mm[2]);  // 000D018F paddsw mm0, mm2
    c.mm[5] = MulHW(c.mm[5], R64(c.edx + 0x10u));  // 000D0192 pmulhw mm5, [edx+0x10]
    c.mm[1] = AddSW(c.mm[1], c.mm[3]);  // 000D0196 paddsw mm1, mm3
    c.mm[7] = R64(c.edx + 0x60u);  // 000D0199 movq mm7, [edx+0x60]
    c.mm[0] = AddSW(c.mm[0], c.mm[3]);  // 000D019D paddsw mm0, mm3
    c.mm[3] = R64(0x8C00D0u);  // 000D01A0 movq mm3, [0x008C00D0]
    c.mm[2] = SubSW(c.mm[2], c.mm[1]);  // 000D01A7 psubsw mm2, mm1
    c.mm[7] = MulHW(c.mm[7], c.mm[3]);  // 000D01AA pmulhw mm7, mm3
    c.mm[1] = c.mm[0];  // 000D01AD movq mm1, mm0
    c.mm[3] = MulHW(c.mm[3], R64(c.edx + 0x20u));  // 000D01B0 pmulhw mm3, [edx+0x20]
    c.mm[5] = SubSW(c.mm[5], c.mm[6]);  // 000D01B4 psubsw mm5, mm6
    c.mm[4] = AddSW(c.mm[4], R64(c.edx + 0x10u));  // 000D01B7 paddsw mm4, [edx+0x10]
    c.mm[0] = AddSW(c.mm[0], c.mm[4]);  // 000D01BB paddsw mm0, mm4
    c.mm[0] = AddSW(c.mm[0], R64(0x8C0080u));  // 000D01BE paddsw mm0, [0x008C0080]
    c.mm[4] = SubSW(c.mm[4], c.mm[1]);  // 000D01C5 psubsw mm4, mm1
    c.mm[7] = AddSW(c.mm[7], R64(c.edx + 0x20u));  // 000D01C8 paddsw mm7, [edx+0x20]
    c.mm[6] = c.mm[5];  // 000D01CC movq mm6, mm5
    c.mm[3] = SubSW(c.mm[3], R64(c.edx + 0x60u));  // 000D01CF psubsw mm3, [edx+0x60]
    c.mm[5] = SubSW(c.mm[5], c.mm[2]);  // 000D01D3 psubsw mm5, mm2
    c.mm[5] = AddSW(c.mm[5], R64(0x8C0080u));  // 000D01D6 paddsw mm5, [0x008C0080]
    c.mm[6] = AddSW(c.mm[6], c.mm[2]);  // 000D01DD paddsw mm6, mm2
    W64(c.edx + 0x70u, c.mm[0]);  // 000D01E0 movq [edx+0x70], mm0
    c.mm[1] = c.mm[4];  // 000D01E4 movq mm1, mm4
    c.mm[2] = R64(0x8C00F0u);  // 000D01E7 movq mm2, [0x008C00F0]
    c.mm[4] = AddSW(c.mm[4], c.mm[5]);  // 000D01EE paddsw mm4, mm5
    c.mm[0] = R64(0x8C00F0u);  // 000D01F1 movq mm0, [0x008C00F0]
    c.mm[2] = MulHW(c.mm[2], c.mm[4]);  // 000D01F8 pmulhw mm2, mm4
    W64(c.edx + 0x30u, c.mm[6]);  // 000D01FB movq [edx+0x30], mm6
    c.mm[1] = SubSW(c.mm[1], c.mm[5]);  // 000D01FF psubsw mm1, mm5
    c.mm[6] = R64(c.edx);  // 000D0202 movq mm6, [edx]
    c.mm[0] = MulHW(c.mm[0], c.mm[1]);  // 000D0205 pmulhw mm0, mm1
    c.mm[5] = R64(c.edx + 0x40u);  // 000D0208 movq mm5, [edx+0x40]
    c.mm[4] = AddSW(c.mm[4], c.mm[2]);  // 000D020C paddsw mm4, mm2
    c.mm[4] = c.mm[4] | R64(0x8C0080u);  // 000D020F por mm4, [0x008C0080]
    c.mm[5] = AddSW(c.mm[5], c.mm[6]);  // 000D0216 paddsw mm5, mm6
    c.mm[6] = SubSW(c.mm[6], R64(c.edx + 0x40u));  // 000D0219 psubsw mm6, [edx+0x40]
    c.mm[0] = AddSW(c.mm[0], c.mm[1]);  // 000D021D paddsw mm0, mm1
    c.mm[0] = c.mm[0] | R64(0x8C0080u);  // 000D0220 por mm0, [0x008C0080]
    c.mm[2] = c.mm[5];  // 000D0227 movq mm2, mm5
    c.mm[5] = AddSW(c.mm[5], c.mm[7]);  // 000D022A paddsw mm5, mm7
    c.mm[1] = c.mm[6];  // 000D022D movq mm1, mm6
    c.mm[5] = AddSW(c.mm[5], R64(0x8C00A0u));  // 000D0230 paddsw mm5, [0x008C00A0]
    c.mm[2] = SubSW(c.mm[2], c.mm[7]);  // 000D0237 psubsw mm2, mm7
    c.mm[7] = R64(c.edx + 0x70u);  // 000D023A movq mm7, [edx+0x70]
    c.mm[6] = AddSW(c.mm[6], c.mm[3]);  // 000D023E paddsw mm6, mm3
    c.mm[6] = AddSW(c.mm[6], R64(0x8C00A0u));  // 000D0241 paddsw mm6, [0x008C00A0]
    c.mm[7] = AddSW(c.mm[7], c.mm[5]);  // 000D0248 paddsw mm7, mm5
    c.mm[7] = SarW(c.mm[7], 6);  // 000D024B psraw mm7, 0x06
    c.mm[1] = SubSW(c.mm[1], c.mm[3]);  // 000D024F psubsw mm1, mm3
    c.mm[2] = AddSW(c.mm[2], R64(0x8C00B0u));  // 000D0252 paddsw mm2, [0x008C00B0]
    c.mm[3] = c.mm[6];  // 000D0259 movq mm3, mm6
    c.mm[1] = AddSW(c.mm[1], R64(0x8C00B0u));  // 000D025C paddsw mm1, [0x008C00B0]
    c.mm[6] = AddSW(c.mm[6], c.mm[4]);  // 000D0263 paddsw mm6, mm4
    W64(c.edx, c.mm[7]);  // 000D0266 movq [edx], mm7
    c.mm[6] = SarW(c.mm[6], 6);  // 000D0269 psraw mm6, 0x06
    c.mm[7] = c.mm[1];  // 000D026D movq mm7, mm1
    c.mm[1] = AddSW(c.mm[1], c.mm[0]);  // 000D0270 paddsw mm1, mm0
    W64(c.edx + 0x10u, c.mm[6]);  // 000D0273 movq [edx+0x10], mm6
    c.mm[1] = SarW(c.mm[1], 6);  // 000D0277 psraw mm1, 0x06
    c.mm[6] = R64(c.edx + 0x30u);  // 000D027B movq mm6, [edx+0x30]
    c.mm[7] = SubSW(c.mm[7], c.mm[0]);  // 000D027F psubsw mm7, mm0
    c.mm[6] = AddSW(c.mm[6], c.mm[2]);  // 000D0282 paddsw mm6, mm2
    c.mm[2] = SubSW(c.mm[2], R64(c.edx + 0x30u));  // 000D0285 psubsw mm2, [edx+0x30]
    c.mm[7] = SarW(c.mm[7], 6);  // 000D0289 psraw mm7, 0x06
    W64(c.edx + 0x20u, c.mm[1]);  // 000D028D movq [edx+0x20], mm1
    c.mm[6] = SarW(c.mm[6], 6);  // 000D0291 psraw mm6, 0x06
    c.mm[5] = SubSW(c.mm[5], R64(c.edx + 0x70u));  // 000D0295 psubsw mm5, [edx+0x70]
    c.mm[2] = SarW(c.mm[2], 6);  // 000D0299 psraw mm2, 0x06
    W64(c.edx + 0x30u, c.mm[6]);  // 000D029D movq [edx+0x30], mm6
    c.mm[3] = SubSW(c.mm[3], c.mm[4]);  // 000D02A1 psubsw mm3, mm4
    W64(c.edx + 0x40u, c.mm[2]);  // 000D02A4 movq [edx+0x40], mm2
    c.mm[3] = SarW(c.mm[3], 6);  // 000D02A8 psraw mm3, 0x06
    W64(c.edx + 0x50u, c.mm[7]);  // 000D02AC movq [edx+0x50], mm7
    c.mm[5] = SarW(c.mm[5], 6);  // 000D02B0 psraw mm5, 0x06
    W64(c.edx + 0x60u, c.mm[3]);  // 000D02B4 movq [edx+0x60], mm3
    W64(c.edx + 0x70u, c.mm[5]);  // 000D02B8 movq [edx+0x70], mm5
    c.esi = Pop(c);  // 000D02BC pop esi
    return Ret(c);  // 000D02BD ret
}

// MovieVid_ConvertYuv8 (000D0860): (stack pointers to eight luma and four of each chroma bytes) eight pixels of the movie picture turned
// from YUV to blue, green and red bytes, left in mm0, mm1 and mm2
void MovieVid_ConvertYuv8(X86Context& c) {
    Push(c, c.ebx);  // 000D0860 push ebx
    c.eax = R32(c.esp + 0xCu);  // 000D0861 mov eax, [esp+0x0C]
    c.mm[2] = R64(c.eax);  // 000D0865 movq mm2, [eax]
    c.ebx = R32(c.esp + 0x10u);  // 000D0868 mov ebx, [esp+0x10]
    c.mm[0] = R64(c.ebx);  // 000D086C movq mm0, [ebx]
    c.eax = R32(c.esp + 0x8u);  // 000D086F mov eax, [esp+0x08]
    c.mm[6] = R64(c.eax);  // 000D0873 movq mm6, [eax]
    c.mm[3] = 0;  // 000D0876 pxor mm3, mm3
    c.mm[2] = UnpackLBW(c.mm[2], c.mm[3]);  // 000D0879 punpcklbw mm2, mm3
    c.mm[0] = UnpackLBW(c.mm[0], c.mm[3]);  // 000D087C punpcklbw mm0, mm3
    c.mm[2] = SubSW(c.mm[2], R64(0x8C0288u));  // 000D087F psubsw mm2, [0x008C0288]
    c.mm[0] = SubSW(c.mm[0], R64(0x8C0288u));  // 000D0886 psubsw mm0, [0x008C0288]
    c.mm[2] = ShlW(c.mm[2], 3);  // 000D088D psllw mm2, 0x03
    c.mm[0] = ShlW(c.mm[0], 3);  // 000D0891 psllw mm0, 0x03
    c.mm[1] = c.mm[2];  // 000D0895 movq mm1, mm2
    c.mm[5] = c.mm[0];  // 000D0898 movq mm5, mm0
    c.mm[1] = MulHW(c.mm[1], R64(0x8C02B0u));  // 000D089B pmulhw mm1, [0x008C02B0]
    c.mm[5] = MulHW(c.mm[5], R64(0x8C02A8u));  // 000D08A2 pmulhw mm5, [0x008C02A8]
    c.mm[0] = MulHW(c.mm[0], R64(0x8C02A0u));  // 000D08A9 pmulhw mm0, [0x008C02A0]
    c.mm[1] = AddSW(c.mm[1], c.mm[5]);  // 000D08B0 paddsw mm1, mm5
    c.mm[2] = MulHW(c.mm[2], R64(0x8C02B8u));  // 000D08B3 pmulhw mm2, [0x008C02B8]
    c.mm[6] = SubUSB(c.mm[6], R64(0x8C0290u));  // 000D08BA psubusb mm6, [0x008C0290]
    c.mm[7] = c.mm[6];  // 000D08C1 movq mm7, mm6
    c.mm[6] = c.mm[6] & R64(0x8C0280u);  // 000D08C4 pand mm6, [0x008C0280]
    c.mm[7] = ShrW(c.mm[7], 8);  // 000D08CB psrlw mm7, 0x08
    c.mm[6] = ShlW(c.mm[6], 3);  // 000D08CF psllw mm6, 0x03
    c.mm[7] = ShlW(c.mm[7], 3);  // 000D08D3 psllw mm7, 0x03
    c.mm[6] = MulHW(c.mm[6], R64(0x8C0298u));  // 000D08D7 pmulhw mm6, [0x008C0298]
    c.mm[7] = MulHW(c.mm[7], R64(0x8C0298u));  // 000D08DE pmulhw mm7, [0x008C0298]
    c.mm[3] = c.mm[0];  // 000D08E5 movq mm3, mm0
    c.mm[4] = c.mm[1];  // 000D08E8 movq mm4, mm1
    c.mm[5] = c.mm[2];  // 000D08EB movq mm5, mm2
    c.mm[0] = AddSW(c.mm[0], c.mm[6]);  // 000D08EE paddsw mm0, mm6
    c.mm[3] = AddSW(c.mm[3], c.mm[7]);  // 000D08F1 paddsw mm3, mm7
    c.mm[1] = AddSW(c.mm[1], c.mm[6]);  // 000D08F4 paddsw mm1, mm6
    c.mm[4] = AddSW(c.mm[4], c.mm[7]);  // 000D08F7 paddsw mm4, mm7
    c.mm[2] = AddSW(c.mm[2], c.mm[6]);  // 000D08FA paddsw mm2, mm6
    c.mm[5] = AddSW(c.mm[5], c.mm[7]);  // 000D08FD paddsw mm5, mm7
    c.mm[0] = PackUSWB(c.mm[0], c.mm[0]);  // 000D0900 packuswb mm0, mm0
    c.mm[1] = PackUSWB(c.mm[1], c.mm[1]);  // 000D0903 packuswb mm1, mm1
    c.mm[2] = PackUSWB(c.mm[2], c.mm[2]);  // 000D0906 packuswb mm2, mm2
    c.mm[3] = PackUSWB(c.mm[3], c.mm[3]);  // 000D0909 packuswb mm3, mm3
    c.mm[4] = PackUSWB(c.mm[4], c.mm[4]);  // 000D090C packuswb mm4, mm4
    c.mm[5] = PackUSWB(c.mm[5], c.mm[5]);  // 000D090F packuswb mm5, mm5
    c.mm[0] = UnpackLBW(c.mm[0], c.mm[3]);  // 000D0912 punpcklbw mm0, mm3
    c.mm[1] = UnpackLBW(c.mm[1], c.mm[4]);  // 000D0915 punpcklbw mm1, mm4
    c.mm[2] = UnpackLBW(c.mm[2], c.mm[5]);  // 000D0918 punpcklbw mm2, mm5
    c.ebx = Pop(c);  // 000D091B pop ebx
    return Ret(c);  // 000D091C ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000CFB20) { decomp::exact::MovieVid_Idct(ctx); }
DECOMP_FUNC(000D0860) { decomp::exact::MovieVid_ConvertYuv8(ctx); }
