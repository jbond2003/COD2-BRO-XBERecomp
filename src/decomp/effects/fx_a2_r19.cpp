// agent 2, round 19: the particle actions' type tags, drafted by tools/decomp/draft.py and reviewed against the
// game's listing, register for register (src/decomp/regs.h); checked with made-up cases (tools/decomp/tests/a2_r19.h)
// and autotest.py.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// FxActionTag_ExSc (000A4900): (): the tag 'ExSc' (0x45785363)
void FxActionTag_ExSc(X86Context& c) {
    c.eax = 0x45785363u;  // 000A4900 mov eax, 0x45785363
    return Ret(c);  // 000A4905 ret
}

// FxActionTag_ESCW (000A4920): (): the tag 'ESCW' (0x45536357)
void FxActionTag_ESCW(X86Context& c) {
    c.eax = 0x45536357u;  // 000A4920 mov eax, 0x45536357
    return Ret(c);  // 000A4925 ret
}

// FxActionTag_ESCH (000A4940): (): the tag 'ESCH' (0x45536348)
void FxActionTag_ESCH(X86Context& c) {
    c.eax = 0x45536348u;  // 000A4940 mov eax, 0x45536348
    return Ret(c);  // 000A4945 ret
}

// FxActionTag_PsMv (000A4970): (): the tag 'PsMv' (0x50734d76)
void FxActionTag_PsMv(X86Context& c) {
    c.eax = 0x50734D76u;  // 000A4970 mov eax, 0x50734D76
    return Ret(c);  // 000A4975 ret
}

// FxAction_GetOne (000A4980): (): 1.0 ([0x83eb20]) on the x87 stack
void FxAction_GetOne(X86Context& c) {
    x87_push(c, double(F(0x83EB20u)));  // 000A4980 fld [0x0083EB20]
    return Ret(c);  // 000A4986 ret
}

// FxActionTag_MFxV (000A4990): (): the tag 'MFxV' (0x4d467856)
void FxActionTag_MFxV(X86Context& c) {
    c.eax = 0x4D467856u;  // 000A4990 mov eax, 0x4D467856
    return Ret(c);  // 000A4995 ret
}

// FxActionTag_VAVD (000A49E0): (): the tag 'VAVD' (0x56415644)
void FxActionTag_VAVD(X86Context& c) {
    c.eax = 0x56415644u;  // 000A49E0 mov eax, 0x56415644
    return Ret(c);  // 000A49E5 ret
}

// FxActionTag_WPRf (000A49F0): (): the tag 'WPRf' (0x57505266)
void FxActionTag_WPRf(X86Context& c) {
    c.eax = 0x57505266u;  // 000A49F0 mov eax, 0x57505266
    return Ret(c);  // 000A49F5 ret
}

// FxActionTag_ATEX (000A4A20): (): the tag 'ATEX' (0x41544558)
void FxActionTag_ATEX(X86Context& c) {
    c.eax = 0x41544558u;  // 000A4A20 mov eax, 0x41544558
    return Ret(c);  // 000A4A25 ret
}

// FxActionTag_ATEY (000A4A30): (): the tag 'ATEY' (0x41544559)
void FxActionTag_ATEY(X86Context& c) {
    c.eax = 0x41544559u;  // 000A4A30 mov eax, 0x41544559
    return Ret(c);  // 000A4A35 ret
}

// FxActionTag_ATEZ (000A4A40): (): the tag 'ATEZ' (0x4154455a)
void FxActionTag_ATEZ(X86Context& c) {
    c.eax = 0x4154455Au;  // 000A4A40 mov eax, 0x4154455A
    return Ret(c);  // 000A4A45 ret
}

// FxActionTag_PAtr (000A4A50): (): the tag 'PAtr' (0x50417472)
void FxActionTag_PAtr(X86Context& c) {
    c.eax = 0x50417472u;  // 000A4A50 mov eax, 0x50417472
    return Ret(c);  // 000A4A55 ret
}

// FxActionTag_LAtr (000A4A60): (): the tag 'LAtr' (0x4c417472)
void FxActionTag_LAtr(X86Context& c) {
    c.eax = 0x4C417472u;  // 000A4A60 mov eax, 0x4C417472
    return Ret(c);  // 000A4A65 ret
}

// FxActionTag_DLAt (000A4A70): (): the tag 'DLAt' (0x444c4174)
void FxActionTag_DLAt(X86Context& c) {
    c.eax = 0x444C4174u;  // 000A4A70 mov eax, 0x444C4174
    return Ret(c);  // 000A4A75 ret
}

// FxActionTag_KTau (000A4A80): (): the tag 'KTau' (0x4b546175)
void FxActionTag_KTau(X86Context& c) {
    c.eax = 0x4B546175u;  // 000A4A80 mov eax, 0x4B546175
    return Ret(c);  // 000A4A85 ret
}

// FxActionTag_SpDe (000A4AA0): (): the tag 'SpDe' (0x53704465)
void FxActionTag_SpDe(X86Context& c) {
    c.eax = 0x53704465u;  // 000A4AA0 mov eax, 0x53704465
    return Ret(c);  // 000A4AA5 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(000A4900) { decomp::FxActionTag_ExSc(ctx); }
DECOMP_FUNC(000A4920) { decomp::FxActionTag_ESCW(ctx); }
DECOMP_FUNC(000A4940) { decomp::FxActionTag_ESCH(ctx); }
DECOMP_FUNC(000A4970) { decomp::FxActionTag_PsMv(ctx); }
DECOMP_FUNC(000A4980) { decomp::FxAction_GetOne(ctx); }
DECOMP_FUNC(000A4990) { decomp::FxActionTag_MFxV(ctx); }
DECOMP_FUNC(000A49E0) { decomp::FxActionTag_VAVD(ctx); }
DECOMP_FUNC(000A49F0) { decomp::FxActionTag_WPRf(ctx); }
DECOMP_FUNC(000A4A20) { decomp::FxActionTag_ATEX(ctx); }
DECOMP_FUNC(000A4A30) { decomp::FxActionTag_ATEY(ctx); }
DECOMP_FUNC(000A4A40) { decomp::FxActionTag_ATEZ(ctx); }
DECOMP_FUNC(000A4A50) { decomp::FxActionTag_PAtr(ctx); }
DECOMP_FUNC(000A4A60) { decomp::FxActionTag_LAtr(ctx); }
DECOMP_FUNC(000A4A70) { decomp::FxActionTag_DLAt(ctx); }
DECOMP_FUNC(000A4A80) { decomp::FxActionTag_KTau(ctx); }
DECOMP_FUNC(000A4AA0) { decomp::FxActionTag_SpDe(ctx); }
