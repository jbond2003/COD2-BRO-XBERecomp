// The save system's in-memory state: the last result, the path prefix, the port (memory unit) in use, the listeners,
// the save buffer, the drive names per port, a save request's file list (up to 8 files of a name and two words), the
// device errors turned into the game's own codes, a size in bytes turned into 16 KB blocks and a port into its
// controller and slot. Nothing here touches a file.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kLastResult = 0x00920AA4;
constexpr uint32_t kPathPrefix = 0x00920AA8;   // also the save data the game gets
constexpr uint32_t kPort = 0x008C02D0;
constexpr uint32_t kListener = 0x00920AF0;
constexpr uint32_t kRemovedListener = 0x00920AF8;
constexpr uint32_t kBuffer = 0x00920AE8;
constexpr uint32_t kBufferSize = 0x00920AEC;
constexpr uint32_t kOpState = 0x00920AF4;
constexpr uint32_t kDriveNames = 0x00920860;   // 0x40 bytes a port
constexpr uint32_t kInitValue = 0x00920AFC;
constexpr uint32_t kDefaultDriveNames = 0x007CFA40;

// a save request: 8 file names of 0x40 bytes at +0, their two words at +0x200 and +0x220, the next file to read
// +0x240, the file count +0x244 and the request's own file name +0x248
constexpr uint32_t kMaxFiles = 8;

// the string at src copied byte by byte to dst (as the game's inline strcpy, so overlapping copies come out the same);
// returns the address past src's terminating zero
uint32_t CopyBytes(uint32_t dst, uint32_t src) {
    for (;;) {
        const uint8_t c = at<uint8_t>(src, 0);
        at<uint8_t>(dst, 0) = c;
        src++, dst++;
        if (c == 0) return src;
    }
}

// a register's low byte cleared, as the copy loops leave cl or dl (the terminating zero)
uint32_t LowZero(uint32_t reg) { return reg & ~0xFFu; }

}  // namespace

uint32_t Save_GetLastResult() { return title_global<uint32_t>(kLastResult); }
void Save_SetLastResult(uint32_t result) { title_global<uint32_t>(kLastResult) = result; }
void Save_SetPort(uint32_t port) { title_global<uint32_t>(kPort) = port; }
int32_t Save_FirstPort() { return 0; }
int32_t Save_LastPort() { return 8; }

// the drive name of every port copied from names (0x40 bytes each, by port); ecx's low byte the last zero copied
void Save_SetDriveNames(X86Context& c, uint32_t names) {
    for (int32_t port = Save_FirstPort(); port <= Save_LastPort(); port++) {
        CopyBytes(kDriveNames + uint32_t(port) * 0x40, names + uint32_t(port) * 0x40);
        c.ecx = LowZero(c.ecx);
    }
    c.eax = uint32_t(Save_LastPort());
}

// the save system set up: the value kept, the default drive names, no port (8) and no result; returns the result (0)
uint32_t Save_Init(X86Context& c, uint32_t value) {
    title_global<uint32_t>(kInitValue) = value;
    Save_SetDriveNames(c, kDefaultDriveNames);
    Save_SetPort(8);
    Save_SetLastResult(0);
    return Save_GetLastResult();
}

// a device error as the game's own code: none 0, 0x70 (disk full) -3, 0x55 -17, 0x48f -10, anything else -1
int32_t Save_TranslateError(int32_t error) {
    switch (error) {
    case 0: return 0;
    case 0x70: return -3;
    case 0x55: return -17;
    case 0x48F: return -10;
    default: return -1;
    }
}

// a size of bytes (64 bits, lo and hi) in 16 KB blocks, rounded up; ecx the high word, as the game leaves it
uint32_t BytesToBlocks(X86Context& c, uint32_t lo, uint32_t hi) {
    const uint64_t bytes = (uint64_t(hi) << 32 | lo) + 0x3FFF;
    const uint32_t rlo = uint32_t(bytes), rhi = uint32_t(bytes >> 32);
    c.ecx = rhi >> 14;
    return (rlo >> 14) | (rhi << 18);
}

// port 0..8 as its controller (port / 2) and slot (port % 2): 0 and both written, else -18 and nothing written. The
// game reads the controller from a table of four on its stack, so port 8 reads the word past it: the return address
// (ret, the word at the entry esp). ecx and edx as the game leaves them
int32_t Save_PortToDevice(X86Context& c, int32_t port, uint32_t controller, uint32_t slot, uint32_t ret) {
    if (port < 0 || port > 8) {
        c.ecx = uint32_t(port), c.edx = 0;
        return -18;
    }
    const uint32_t half = uint32_t(port / 2);
    at<uint32_t>(controller, 0) = half < 4 ? half : ret;
    at<uint32_t>(slot, 0) = uint32_t(port % 2);
    c.ecx = slot, c.edx = controller;
    return 0;
}

// SaveRequest_SetFileName and SaveRequest_Init: the request's file name copied from name and its file list emptied;
// returns the address past name's zero
uint32_t SaveRequest_Reset(uint32_t req, uint32_t name) {
    const uint32_t end = CopyBytes(req + 0x248, name);
    at<uint32_t>(req, 0x240) = 0;
    at<uint32_t>(req, 0x244) = 0;
    return end;
}

// a file of name and two words added to the request's list; false when it holds 8 already. eax and edx as the game
// leaves them
void SaveRequest_AddFile(X86Context& c, uint32_t req, uint32_t name, uint32_t a, uint32_t b) {
    const uint32_t count = at<uint32_t>(req, 0x244);
    if (count >= kMaxFiles) {
        c.eax = LowZero(count);
        return;
    }
    CopyBytes(req + count * 0x40, name);
    at<uint32_t>(req, at<uint32_t>(req, 0x244) * 4 + 0x200) = a;
    const uint32_t n = at<uint32_t>(req, 0x244);
    at<uint32_t>(req, n * 4 + 0x220) = b;
    at<uint32_t>(req, 0x244) += 1;
    c.eax = LowZero(n) | 1, c.edx = b;
}

// the request's next file read into name and the two words at a and b; false when none is left. eax and edx as the
// game leaves them
void SaveRequest_NextFile(X86Context& c, uint32_t req, uint32_t name, uint32_t a, uint32_t b) {
    const uint32_t next = at<uint32_t>(req, 0x240);
    if (next >= at<uint32_t>(req, 0x244)) {
        c.eax = LowZero(next);
        return;
    }
    CopyBytes(name, req + next * 0x40);
    at<uint32_t>(a, 0) = at<uint32_t>(req, at<uint32_t>(req, 0x240) * 4 + 0x200);
    const uint32_t value = at<uint32_t>(req, at<uint32_t>(req, 0x240) * 4 + 0x220);
    at<uint32_t>(b, 0) = value;
    at<uint32_t>(req, 0x240) += 1;
    c.eax = LowZero(value) | 1, c.edx = b;
}

}  // namespace decomp

using decomp::Arg;

DECOMP_FUNC(000D0C40) {
    ctx.eax = decomp::Save_GetLastResult();
    decomp::ReturnCdecl(ctx);
}

// the result on the stack
DECOMP_FUNC(000D0C50) {
    ctx.eax = Arg(ctx, 0);
    decomp::Save_SetLastResult(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// Save_SetPathPrefix: the prefix on the stack copied to 0x920aa8; eax past its zero, edx the copy's distance and cl 0,
// as the game leaves them
DECOMP_FUNC(000D0C60) {
    const uint32_t src = Arg(ctx, 0);
    ctx.edx = decomp::kPathPrefix - src;
    ctx.eax = decomp::CopyBytes(decomp::kPathPrefix, src);
    ctx.ecx = decomp::LowZero(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// Save_GetData
DECOMP_FUNC(000D0C80) {
    ctx.eax = decomp::kPathPrefix;
    decomp::ReturnCdecl(ctx);
}

// Save_SetPort: the port on the stack
DECOMP_FUNC(000D0C90) {
    ctx.eax = Arg(ctx, 0);
    decomp::Save_SetPort(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// Save_GetPort
DECOMP_FUNC(000D0CA0) {
    ctx.eax = decomp::title_global<uint32_t>(decomp::kPort);
    decomp::ReturnCdecl(ctx);
}

// Save_SetListener: the listener on the stack
DECOMP_FUNC(000D0CB0) {
    ctx.eax = Arg(ctx, 0);
    decomp::title_global<uint32_t>(decomp::kListener) = ctx.eax;
    decomp::ReturnCdecl(ctx);
}

// Save_SetDeviceRemovedListener: the listener on the stack
DECOMP_FUNC(000D0CC0) {
    ctx.eax = Arg(ctx, 0);
    decomp::title_global<uint32_t>(decomp::kRemovedListener) = ctx.eax;
    decomp::ReturnCdecl(ctx);
}

// Save_GetBuffer
DECOMP_FUNC(000D0CF0) {
    ctx.eax = decomp::title_global<uint32_t>(decomp::kBuffer);
    decomp::ReturnCdecl(ctx);
}

// Save_GetBufferSize
DECOMP_FUNC(000D0D00) {
    ctx.eax = decomp::title_global<uint32_t>(decomp::kBufferSize);
    decomp::ReturnCdecl(ctx);
}

// SaveRequest_SetFileName: the request in ecx, the name on the stack (removed by the function); dl 0 as the game
// leaves it
DECOMP_FUNC(000D0D10) {
    ctx.eax = decomp::SaveRequest_Reset(ctx.ecx, Arg(ctx, 0));
    ctx.edx = decomp::LowZero(ctx.edx);
    ctx.esp += 8;
}

// SaveRequest_AddFile: the request in ecx, the name and two words on the stack (removed by the function)
DECOMP_FUNC(000D0D50) {
    decomp::SaveRequest_AddFile(ctx, ctx.ecx, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2));
    ctx.esp += 16;
}

// SaveRequest_NextFile: the request in ecx, where the name and the two words go on the stack (removed by the
// function)
DECOMP_FUNC(000D0DD0) {
    decomp::SaveRequest_NextFile(ctx, ctx.ecx, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2));
    ctx.esp += 16;
}

// SaveRequest_GetFileName: the request in ecx
DECOMP_FUNC(000D0E30) {
    ctx.eax = ctx.ecx + 0x248;
    decomp::ReturnCdecl(ctx);
}

// Save_GetOpState
DECOMP_FUNC(000D0E40) {
    ctx.eax = decomp::title_global<uint32_t>(decomp::kOpState);
    decomp::ReturnCdecl(ctx);
}

// Save_SetDriveNames: the names on the stack
DECOMP_FUNC(000D0E60) {
    decomp::Save_SetDriveNames(ctx, Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// SaveRequest_Init: the request in ecx, the name on the stack (removed by the function); returns the request, ecx 0
// and edx past the name's zero as the game leaves them
DECOMP_FUNC(000D11D0) {
    const uint32_t req = ctx.ecx;
    ctx.edx = decomp::SaveRequest_Reset(req, Arg(ctx, 0));
    ctx.eax = req, ctx.ecx = 0;
    ctx.esp += 8;
}

// Save_TranslateError: the error on the stack
DECOMP_FUNC(000D1360) {
    ctx.eax = uint32_t(decomp::Save_TranslateError(int32_t(Arg(ctx, 0))));
    decomp::ReturnCdecl(ctx);
}

// Save_FirstPort
DECOMP_FUNC(000D13C0) {
    ctx.eax = uint32_t(decomp::Save_FirstPort());
    decomp::ReturnCdecl(ctx);
}

// Save_LastPort
DECOMP_FUNC(000D13D0) {
    ctx.eax = uint32_t(decomp::Save_LastPort());
    decomp::ReturnCdecl(ctx);
}

// Save_Init: the value on the stack
DECOMP_FUNC(000D1410) {
    ctx.eax = decomp::Save_Init(ctx, Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// BytesToBlocks: the size's low and high words on the stack
DECOMP_FUNC(000D1610) {
    ctx.eax = decomp::BytesToBlocks(ctx, Arg(ctx, 0), Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// Save_PortToDevice: the port and where the controller and slot go on the stack
DECOMP_FUNC(000D1630) {
    ctx.eax = uint32_t(decomp::Save_PortToDevice(ctx, int32_t(Arg(ctx, 0)), Arg(ctx, 1), Arg(ctx, 2),
                                                 kernel::R32(ctx.esp)));
    decomp::ReturnCdecl(ctx);
}
