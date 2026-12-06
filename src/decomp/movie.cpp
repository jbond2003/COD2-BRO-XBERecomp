// The movie player (the .bik-like streamed movies of the front end): its object's construction, reset, small getters
// and setters, read bookkeeping and destruction, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The objects are C++ objects of the game (thiscall: the object in ecx). A MovieBase (vtable 0x7cf600): +4 its width,
// +8 its height, +0x18 a block, +0x1c a block, +0x20 four frame buffers, +0x30 and +0x34 two textures, +0x3c the frame
// count, +0x40 the frame index, +0x44 its state (-1 stopped), +0x48 the audio track, +0x58 the ids of its four reads
// in flight (-1 none), +0x68 four bytes, each set once that read's buffer is filled, +0x6c the bits of what it owns
// (1 texture +0x34, 2 texture +0x30, 4 block +0x1c, 8 the frame buffers, 0x10 block +0x18), +0x84 the next buffer to
// read. A Movie (vtable 0x7cf390) adds +0x148 whether its audio stream plays, +0x154 an aligned block of 0x80 bytes and
// the decoder's plane sizes from +0x21f8.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kMovieBaseVtable = 0x007CF600;
constexpr uint32_t kMovieVtable = 0x007CF390;
constexpr uint32_t kSetEndFrameCallback = 0x0005E670;  // nglSetEndFrameCallback (callback, data; cdecl)
constexpr uint32_t kReleaseTexture = 0x00063630;       // nglReleaseTexture (cdecl)
constexpr uint32_t kAlignedAlloc = 0x00093950;         // Mem_AlignedAlloc (size, align, flags; cdecl)
constexpr uint32_t kAlignedFree = 0x000939B0;          // Mem_AlignedFree (cdecl)
constexpr uint32_t kFree = 0x00011050;                 // operator delete (cdecl)
constexpr uint32_t kQueueReads = 0x000CF1E0;           // Movie_QueueReads (ecx the movie)
constexpr uint32_t kStreamStatus = 0x003C77EF;         // the audio stream's status (stream, &status; stdcall)
constexpr uint32_t kStreamStop = 0x003C7777;           // the audio stream stopped (stream; stdcall)
constexpr uint32_t kAudioStream = 0x00920850;          // the movie's audio stream

// the owned bits shifted down by one, as the game's code keeps them (sar), and whether the next one is set
bool NextOwned(uint32_t movie) {
    const uint32_t bits = uint32_t(at<int32_t>(movie, 0x6C) >> 1);
    at<uint32_t>(movie, 0x6C) = bits;
    return bits & 1;
}

}  // namespace

// the movie's state, frame count and frame index
uint32_t Movie_GetState(uint32_t movie) { return at<uint32_t>(movie, 0x44); }
uint32_t Movie_GetFrameCount(uint32_t movie) { return at<uint32_t>(movie, 0x3C); }
uint32_t Movie_GetFrameIndex(uint32_t movie) { return at<uint32_t>(movie, 0x40); }
void Movie_SetState(uint32_t movie, uint32_t state) { at<uint32_t>(movie, 0x44) = state; }

// whether late frames are dropped (one byte for every movie)
void Movie_SetDropLateFrames(uint8_t drop) { title_global<uint8_t>(0x00920859) = drop; }

// the audio track; 0
uint32_t Movie_SetAudioTrack(uint32_t movie, uint32_t track) {
    at<uint32_t>(movie, 0x48) = track;
    return 0;
}

// whether any of the four reads is still in flight; al 1 if so, eax's upper bytes as given
uint32_t Movie_HasPendingReads(uint32_t movie, uint32_t eax) {
    bool pending = false;
    for (uint32_t i = 0; i < 4; i++) {
        if (at<uint32_t>(movie, 0x58 + i * 4) != 0xFFFFFFFF) pending = true;
    }
    return (eax & ~0xFFu) | (pending ? 1 : 0);
}

// a base movie reset: buffers 0xf, both frame pointers at the first buffer, index, time and counters 0, the next read
// buffer 3, no reads in flight and no buffer filled (xmm0 left zero, as the game's code leaves it)
void MovieBase_Reset(uint32_t movie) {
    t_ctx->xmm[0] = {};
    at<uint32_t>(movie, 0x8C) = 0xF;
    at<uint32_t>(movie, 0x90) = 0xF;
    const uint32_t first = at<uint32_t>(movie, 0x20);
    at<uint32_t>(movie, 0x140) = first;
    at<uint32_t>(movie, 0x144) = first;
    at<uint32_t>(movie, 0x40) = 0;
    at<float>(movie, 0x4C) = 0.0f;
    at<uint32_t>(movie, 0x38) = 0;
    at<uint32_t>(movie, 0x80) = 0;
    at<uint32_t>(movie, 0x84) = 3;
    at<uint32_t>(movie, 0x88) = 0;
    at<uint32_t>(movie, 0x94) = 0;
    at<uint32_t>(movie, 0x7C) = 0;
    for (uint32_t i = 0; i < 4; i++) {
        at<uint32_t>(movie, 0x58 + i * 4) = 0xFFFFFFFF;
        at<uint8_t>(movie, 0x68 + i) = 0;
    }
}

// a base movie made: its vtable, no blocks, buffers or textures, nothing owned, then reset. Returns the movie
uint32_t MovieBase_Construct(uint32_t movie) {
    at<uint32_t>(movie, 0) = kMovieBaseVtable;
    at<uint32_t>(movie, 0x18) = 0;
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(movie, 0x20 + i * 4) = 0;
    at<uint32_t>(movie, 0x34) = 0;
    at<uint32_t>(movie, 0x30) = 0;
    at<uint8_t>(movie, 0x74) = 0;
    at<uint32_t>(movie, 0x6C) = 0;
    at<uint32_t>(movie, 0x08) = 0;
    at<uint32_t>(movie, 0x04) = 0;
    at<uint32_t>(movie, 0x10) = 0;
    at<uint32_t>(movie, 0x14) = 0;
    at<uint32_t>(movie, 0x0C) = 0;
    at<uint32_t>(movie, 0x48) = 0;
    MovieBase_Reset(movie);
    return movie;
}

// what a movie owns freed (each by its bit of +0x6c, the bits shifted down as it goes): the end-of-frame callback
// cleared, the textures +0x34 and +0x30 released, the blocks +0x1c, the four frame buffers and +0x18 freed; nothing
// owned after. Returns +0x54
uint32_t Movie_FreeResources(uint32_t movie) {
    Call(kSetEndFrameCallback, {0, 0});
    if (at<uint8_t>(movie, 0x6C) & 1) CallEax(kReleaseTexture, at<uint32_t>(movie, 0x34), {at<uint32_t>(movie, 0x34)});
    if (NextOwned(movie)) CallEax(kReleaseTexture, at<uint32_t>(movie, 0x30), {at<uint32_t>(movie, 0x30)});
    if (NextOwned(movie)) CallEax(kAlignedFree, at<uint32_t>(movie, 0x1C), {at<uint32_t>(movie, 0x1C)});
    if (NextOwned(movie)) {
        for (uint32_t i = 0; i < 4; i++) CallEax(kAlignedFree, at<uint32_t>(movie, 0x20 + i * 4), {at<uint32_t>(movie, 0x20 + i * 4)});
    }
    if (NextOwned(movie)) CallEax(kAlignedFree, at<uint32_t>(movie, 0x18), {at<uint32_t>(movie, 0x18)});
    const uint32_t result = at<uint32_t>(movie, 0x54);
    at<uint32_t>(movie, 0x6C) = 0;
    return result;
}

// a base movie destroyed: its vtable back, what it owns freed
uint32_t MovieBase_Dtor(uint32_t movie) {
    at<uint32_t>(movie, 0) = kMovieBaseVtable;
    return Movie_FreeResources(movie);
}

// a movie made: the base made, its vtable, a 0x80-byte block (aligned 0x40) zeroed, the decoder's flags and the
// movie globals 0x920854 and 0x92084c cleared, no audio. Returns the movie
uint32_t Movie_Construct(uint32_t movie) {
    MovieBase_Construct(movie);
    at<uint32_t>(movie, 0) = kMovieVtable;
    const uint32_t block = CallEax(kAlignedAlloc, movie, {0x80, 0x40, 0});
    at<uint32_t>(movie, 0x154) = block;
    std::memset(kernel::HostPtr(block), 0, 0x80);
    at<uint8_t>(movie, 0x2245) = 0;
    at<uint8_t>(movie, 0x2244) = 0;
    title_global<uint32_t>(0x00920854) = 0;
    title_global<uint32_t>(0x0092084C) = 0;
    at<uint8_t>(movie, 0x148) = 0;
    return movie;
}

// a movie destroyed: its vtable back, its block freed, its audio stream stopped if it still plays (status bit 1),
// then the base destroyed. The status goes into the game's own stack word (the ecx it pushed)
uint32_t Movie_Dtor(uint32_t movie) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t status = entry - 4;
    at<uint32_t>(status, 0) = movie;
    ctx.esp = entry - 8;
    at<uint32_t>(movie, 0) = kMovieVtable;
    CallEax(kAlignedFree, at<uint32_t>(movie, 0x154), {at<uint32_t>(movie, 0x154)});
    if (at<uint8_t>(movie, 0x148)) {
        Call(kStreamStatus, {title_global<uint32_t>(kAudioStream), status});
        if (at<uint8_t>(status, 0) & 1) Call(kStreamStop, {title_global<uint32_t>(kAudioStream)});
    }
    ctx.esp = entry;
    return MovieBase_Dtor(movie);
}

// the deleting destructors: destroyed, then freed when flags bit 0. Return the movie
uint32_t Movie_DeletingDtor(uint32_t movie, uint32_t flags) {
    Movie_Dtor(movie);
    if (flags & 1) Call(kFree, {movie});
    return movie;
}
uint32_t MovieBase_DeletingDtor(uint32_t movie, uint32_t flags) {
    at<uint32_t>(movie, 0) = kMovieBaseVtable;
    Movie_FreeResources(movie);
    if (flags & 1) Call(kFree, {movie});
    return movie;
}

// a read finished (id, status): the read's slot found among the four (4: none); when it succeeded its slot is free,
// its buffer marked filled and the next reads queued; when it failed the movie stops (state -1). eax the slot, or
// the queue's
uint32_t Movie_OnReadComplete(uint32_t movie, uint32_t status, uint32_t id) {
    uint32_t slot = 0;
    uint32_t value = at<uint32_t>(movie, 0x58);
    if (value != id) {
        while (slot < 4) {
            value = at<uint32_t>(movie, 0x58 + (slot + 1) * 4);
            slot++;
            if (value == id) break;
        }
        if (slot == 4) return slot;
    }
    if (status) {
        at<uint32_t>(movie, 0x44) = 0xFFFFFFFF;
        return slot;
    }
    at<uint32_t>(movie, 0x58 + slot * 4) = 0xFFFFFFFF;
    at<uint8_t>(movie, 0x68 + slot) = 1;
    return CallRegs(kQueueReads, {{&X86Context::ecx, movie}, {&X86Context::eax, slot}, {&X86Context::edx, 0},
                                  {&X86Context::esi, id}, {&X86Context::edi, value}}, {});
}

// the stream's read callback (status, id, movie): status 1 (still reading) does nothing, any other goes to the movie
uint32_t Movie_ReadCallback(uint32_t status, uint32_t id, uint32_t movie) {
    if (status == 1) return status;
    return Movie_OnReadComplete(movie, status, id);
}

// whether the movie can show its next frame: a stopped movie always can; otherwise each of the four buffers must be
// filled unless it is the next one to read (+0x84). When not, more reads are queued. al the answer, eax's upper
// bytes the queue's when it ran
uint32_t Movie_IsReady(uint32_t movie) {
    if (at<uint32_t>(movie, 0x44) == 0xFFFFFFFF) return 1;
    bool ready = true;
    const uint32_t next = at<uint32_t>(movie, 0x84);
    for (uint32_t i = 0; i < 3; i++) {
        if (!at<uint8_t>(movie, 0x68 + i) && next != i) ready = false;
    }
    uint32_t eax = at<uint8_t>(movie, 0x6B);
    if (!eax && next != 3) ready = false;
    if (!ready) eax = CallRegs(kQueueReads, {{&X86Context::ecx, movie}, {&X86Context::eax, eax}}, {});
    return (eax & ~0xFFu) | (ready ? 1 : 0);
}

}  // namespace decomp

// the getters and setters: the movie in ecx (thiscall)
DECOMP_FUNC(000CF0D0) {
    ctx.eax = decomp::Movie_GetState(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000CF0E0) {
    ctx.eax = decomp::Movie_GetFrameCount(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000CF0F0) {
    ctx.eax = decomp::Movie_GetFrameIndex(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the state on the stack (ret 4)
DECOMP_FUNC(000CF0C0) {
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::Movie_SetState(ctx.ecx, ctx.eax);
    ctx.esp += 4 + 4;
}

// cdecl, the flag a byte on the stack
DECOMP_FUNC(000CF120) {
    ctx.eax = (ctx.eax & ~0xFFu) | (decomp::Arg(ctx, 0) & 0xFF);
    decomp::Movie_SetDropLateFrames(uint8_t(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

// the track on the stack (ret 4)
DECOMP_FUNC(000CF130) {
    ctx.eax = decomp::Movie_SetAudioTrack(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// a base movie decodes no frame: -1
DECOMP_FUNC(000CF110) {
    ctx.eax = 0xFFFFFFFF;
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000CF140) {
    ctx.eax = decomp::Movie_HasPendingReads(ctx.ecx, ctx.eax);
    ctx.edx = 0xFFFFFFFF;
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000CF170) {
    decomp::MovieBase_Reset(ctx.ecx);
    ctx.eax = 4, ctx.edx = ctx.ecx + 0x68;
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000CF310) {
    ctx.eax = decomp::MovieBase_Construct(ctx.ecx);
    ctx.edx = 0;
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000CF010) {
    ctx.eax = decomp::Movie_FreeResources(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000CF360) {
    ctx.eax = decomp::MovieBase_Dtor(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000CBC10) {
    ctx.eax = decomp::Movie_Construct(ctx.ecx);
    ctx.ecx = 0;
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000CE1C0) {
    ctx.eax = decomp::Movie_Dtor(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the flags on the stack (ret 4)
DECOMP_FUNC(000CEFD0) {
    ctx.eax = decomp::Movie_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(000CF840) {
    ctx.eax = decomp::MovieBase_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// status and id on the stack (ret 8)
DECOMP_FUNC(000CF7C0) {
    ctx.eax = decomp::Movie_OnReadComplete(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// cdecl (status, id, movie)
DECOMP_FUNC(000CF820) {
    ctx.eax = decomp::Movie_ReadCallback(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000CF750) {
    ctx.eax = decomp::Movie_IsReady(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}
