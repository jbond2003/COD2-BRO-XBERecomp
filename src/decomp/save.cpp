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

}  // namespace

uint32_t Save_GetLastResult() { return title_global<uint32_t>(kLastResult); }
void Save_SetLastResult(uint32_t result) { title_global<uint32_t>(kLastResult) = result; }
void Save_SetPort(uint32_t port) { title_global<uint32_t>(kPort) = port; }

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
