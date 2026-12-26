// Reference only, not compiled: the readable versions of functions of src/decomp/cgame/cg_main.cpp. What runs is the exact version,
// written to the original's registers, under the same address (DECOMP_FUNC) in src/decomp.

// how far to start in the queue: from the handled count, not past the sequence and at most 4 back
int32_t EventStart(uint32_t cent, uint32_t handled) {
    const int32_t sequence = at<int32_t>(cent, 0xB0);
    if (Wrap(uint32_t(sequence) - at<uint32_t>(cent, handled)) < 0) at<int32_t>(cent, handled) = 0;
    if (Wrap(uint32_t(sequence) - at<uint32_t>(cent, handled)) > 4)
        at<int32_t>(cent, handled) = Wrap(uint32_t(sequence) - 4);
    return at<int32_t>(cent, handled);
}

void CG_CheckEvents(uint32_t cent, uint32_t edi);

void CG_CheckEntityPreEvents(uint32_t cent, uint32_t ebx, uint32_t edi);

void CG_CheckPlayerstateEvents(uint32_t flags, uint32_t old_flags, uint32_t ops, uint32_t ps);

// the local entities (0x973a90, 20 of 0x9c bytes) zeroed and chained on the free list (0x94c9d8, the link at +4); the
// active list (0x95f748) empty
void CG_InitLocalEntities() {
    for (uint32_t i = 0; i < 0x30C; i++) title_global<uint32_t>(0x00973A90 + i * 4) = 0;
    title_global<uint32_t>(0x0095F74C) = 0x0095F748;
    title_global<uint32_t>(0x0095F748) = 0x0095F748;
    title_global<uint32_t>(0x0094C9D8) = 0x00973A90;
    for (uint32_t link = 0x00973A94; link < 0x00974628; link += 0x9C) title_global<uint32_t>(link) = link + 0x98;
}

// a local entity that disappears once the view comes nearer than its distance (+0x34) to its origin (+0x78): freed
// then, else its refEntity (+0x3c) is added to the scene
void CG_AddNearCulledLocalEntity(uint32_t le) {
    const double dz = X87(double(at<float>(le, 0x80)) - double(g(0x00972BB8)));
    const double dy = X87(double(at<float>(le, 0x7C)) - double(g(0x00972BB4)));
    const double dx = X87(double(at<float>(le, 0x78)) - double(g(0x00972BB0)));
    double d = X87(dz * dz);
    d = X87(d + X87(dy * dy));
    d = X87(d + X87(dx * dx));
    const double dist = X87(std::sqrt(d));
    const double cull = double(at<float>(le, 0x34));
    if (cull > dist) {  // jbe takes equal and unordered
        CG_FreeLocalEntity(le);
    } else {
        AddRefEntityToScene(le + 0x3C);
    }
}

// a zeroed local entity linked in at the active list's tail (0x95f74c); with none free, the one at the list's head
// (the oldest) is freed for it
uint32_t CG_AllocLocalEntity() {
    uint32_t le = title_global<uint32_t>(0x0094C9D8);
    if (le == 0) {
        const uint32_t oldest = title_global<uint32_t>(0x0095F748);
        if (at<uint32_t>(oldest, 0) == 0) {
            Call(kError, {0x00839910});
            le = title_global<uint32_t>(0x0094C9D8);
        }
        at<uint32_t>(at<uint32_t>(oldest, 0), 4) = at<uint32_t>(oldest, 4);
        at<uint32_t>(at<uint32_t>(oldest, 4), 0) = at<uint32_t>(oldest, 0);
        at<uint32_t>(oldest, 4) = le;
        le = oldest;
    }
    title_global<uint32_t>(0x0094C9D8) = at<uint32_t>(le, 4);
    for (uint32_t i = 0; i < 0x27; i++) at<uint32_t>(le, i * 4) = 0;
    at<uint32_t>(le, 4) = title_global<uint32_t>(0x0095F74C);
    at<uint32_t>(le, 0) = 0x0095F748;
    at<uint32_t>(title_global<uint32_t>(0x0095F74C), 0) = le;
    title_global<uint32_t>(0x0095F74C) = le;
    return le;
}

// Q3's CG_BuildSolidList: the snapshot's entities (0x97d370, count 0x97d36c) that collide - a model (+0xac) other
// than 0, not type 2, not the 0xffffff model with flag 2 - at most 0x400 of them into cg_solidEntities (0x974810,
// count 0x94af98), as their handles (+0x224)
void CG_BuildSolidList() {
    const uint32_t end = 0x0097D370 + title_global<uint32_t>(0x0097D36C) * 4;
    int32_t n = 0;
    title_global<int32_t>(0x0094AF98) = 0;
    if (end == 0x0097D370) return;
    for (uint32_t p = 0x0097D370; p != end; p += 4) {
        const uint32_t es = title_global<uint32_t>(p);
        if (es == 0) continue;
        const uint32_t model = at<uint32_t>(es, 0xAC);
        if (model == 0x00FFFFFF && (at<uint8_t>(es, 0x10) & 2)) continue;
        if (at<uint8_t>(es, 0) == 2 || model == 0 || n >= 0x400) continue;
        title_global<uint32_t>(0x00974810 + uint32_t(n) * 4) = at<uint32_t>(es, 0x224);
        n++;
    }
    title_global<int32_t>(0x0094AF98) = n;
}

// the server commands up to the latest one (cgs.serverCommandSequence 0x971a94 counts them) run in turn
void CG_ExecuteNewServerCommands(int32_t latest) {
    while (title_global<int32_t>(0x00971A94) < latest) {
        const uint32_t sequence = title_global<uint32_t>(0x00971A94) + 1;
        title_global<uint32_t>(0x00971A94) = sequence;
        if (CallEax(0x002D59F0, sequence, {}) != 0) Call(0x00287AB0, {});  // trap_GetServerCommand, CG_ServerCommand
    }
}

// a DObj's skeleton (+0x20), made when it has none: a hunk block of its bones' size (64 bytes each, +0x2f, and a
// header) is allocated first and handed to DObj_CreateSkeleton
void CG_DObjEnsureSkeleton(uint32_t obj) {
    if (at<uint32_t>(obj, 0x20) != 0) return;
    const uint32_t size = uint32_t(at<uint8_t>(obj, 0x2F)) * 64 + 0x30;
    const uint32_t block = Call(0x00042C20, {size, 0x0083534C, 0x00835354, 0x21C});
    Call(0x00240C00, {obj, block});
}

// an item's models (cg_items 0x949a98, 8 bytes each: registered, world model) registered once; a weapon's (type +0x24
// 1) weapon too
void CG_RegisterItemVisuals(int32_t item_num) {
    const uint32_t info = 0x00949A98 + uint32_t(item_num) * 8;
    if (at<uint8_t>(info, 0) != 0) return;
    const uint32_t item = uint32_t(item_num) * 0x34 + 0x0096BD10;  // bg_itemlist
    at<uint32_t>(info, 0) = 0;
    at<uint32_t>(info, 4) = CallReg(&X86Context::edx, at<uint32_t>(item, 0x14), 0x0023EC30, {});  // R_RegisterModel
    if (at<uint32_t>(item, 0x24) == 1) Call(0x002832B0, {at<uint32_t>(item, 0x28)});              // CG_RegisterWeapon
    at<uint8_t>(info, 0) = 1;
}

// the player's cent of a snapshot's player state (its client handle +0x8c), 0 when the handle is stale or out of range
uint32_t SnapshotPlayerCent(uint32_t snap) {
    const uint32_t handle = at<uint32_t>(snap, 0x8C);
    const int32_t index = int32_t(handle & 0xFFF);
    if (index >= 0x540) return 0;
    if ((handle >> 12) != title_global<uint32_t>(kEntities + 4 + uint32_t(index) * 8)) return 0;
    return title_global<uint32_t>(kEntities + uint32_t(index) * 8);
}

// cg.frameInterpolation (0x972530): how far cg.time is from the current snapshot to the next, 0 when they are at the
// same server time or cg.time is before the current one
void SetFrameInterpolation(uint32_t snap, uint32_t next) {
    const int32_t span = Wrap(at<uint32_t>(next, 4) - at<uint32_t>(snap, 4));
    if (span == 0) {
        title_global<float>(kFrameInterpolation) = 0.0f;
        return;
    }
    const float f = float(Wrap(title_global<uint32_t>(kTime) - at<uint32_t>(snap, 4))) / float(span);
    title_global<float>(kFrameInterpolation) = f;
    if (0.0f > f) title_global<float>(kFrameInterpolation) = 0.0f;
}

void CG_SetNextSnap(uint32_t snap);

void CG_TransitionSnapshot();

// Q3's CG_ProcessSnapshots: the client's latest snapshot number (0x96016c; going back is an error) and time
// (0x960168 into 0x971aa0); the first snapshot read and set up when there is none; then the interpolation fraction,
// the next snapshot read when there is none after the current one (server time going back is an error), and
// transitions while cg.time is past the next one (or before the current one)
void CG_ProcessSnapshots() {
    title_global<uint32_t>(0x00971AA0) = title_global<uint32_t>(0x00960168);
    const int32_t n = title_global<int32_t>(0x0096016C);
    if (n != title_global<int32_t>(0x00971A9C)) {
        if (n < title_global<int32_t>(0x00971A9C)) Call(kError, {0x00838A94});  // "n < cg.latestSnapshotNum"
        title_global<int32_t>(0x00971A9C) = n;
    }
    uint32_t snap = title_global<uint32_t>(kSnap);
    if (snap == 0) {
        {
            StackDepth frame_depth(4);  // esi
            uint32_t first;
            {
                StackDepth call(4);
                first = CG_ReadNextSnapshot();
            }
            CallRegs(0x0027E2F0, {{&X86Context::eax, first}, {&X86Context::esi, first}}, {});  // CG_SetInitialSnapshot
            StackDepth call(4);
            CG_SetNextSnap(first);
        }
        CG_TransitionSnapshot();  // a jump, from the game's caller's depth
        return;
    }
    StackDepth frame_depth(4);  // esi
    SetFrameInterpolation(snap, title_global<uint32_t>(0x00971AAC));
    for (;;) {
        if (title_global<uint32_t>(0x00971AAC) == snap) {
            uint32_t next;
            {
                StackDepth call(4);
                next = CG_ReadNextSnapshot();
            }
            if (next == 0) return;
            if (Wrap(at<uint32_t>(next, 4) - at<uint32_t>(title_global<uint32_t>(kSnap), 4)) < 0)
                Call(kError, {0x00838A64});  // "Server time went backwards"
            StackDepth call(4);
            CG_SetNextSnap(next);
            snap = title_global<uint32_t>(kSnap);
        }
        const uint32_t time = title_global<uint32_t>(kTime);
        if (Wrap(time - at<uint32_t>(snap, 4)) >= 0 &&
            Wrap(time - at<uint32_t>(title_global<uint32_t>(0x00971AAC), 4)) < 0)
            return;
        {
            StackDepth call(4);
            CG_TransitionSnapshot();
        }
        snap = title_global<uint32_t>(kSnap);
    }
}

// Q3's CG_ClipMoveToEntities: the trace tr clipped against every solid entity but skip: brush models (0xffffff) by
// their clip model at their lerped origin and angles, the others as boxes made from their packed size (+0xac:
// half-width, depth + 1, height + 32) that collide with the mask by type (1 0x2000000, 11 0x4000, 13 0x4000000, others
// 1; flag 0x10 a capsule); a nearer or all-solid hit takes the entity's trace (with its number at +0x30), a start
// inside one marks +0x3d; it stops once tr is all solid. The local trace and boxes live in the game's own frame, since
// the box trace leaves some of the local trace as it was.
void CG_ClipMoveToEntities(uint32_t start, uint32_t mins, uint32_t maxs, uint32_t end, int32_t skip, uint32_t mask,
                           uint32_t capsule, uint32_t tr) {
    const X86Context& c = *t_ctx;
    const AlignedFrame f(0x94, {c.ebx, c.esi, c.edi});
    const uint32_t local = f.at(0x60), origin = f.at(0x20), angles = f.at(0x30), box_mins = f.at(0x40),
                   box_maxs = f.at(0x50);
    kernel::W32(f.at(0x90), 0);
    kernel::W32(f.at(0x94), 0);
    kernel::W32(f.at(0x18), 0);
    if (title_global<int32_t>(0x0094AF98) <= 0) return;
    int32_t i = 0;
    for (;;) {
        const uint32_t cent = SolidEntityCent(uint32_t(i));
        uint32_t model = 0;
        bool clip = cent != 0 && at<int32_t>(cent, 0x224) != skip;
        if (clip && at<uint32_t>(cent, 0xAC) == 0x00FFFFFF) {
            model = at<uint32_t>(cent, 0xDC);
            const uint32_t time = title_global<uint32_t>(0x00972544);  // cg.physicsTime
            CallRegsFrom(0x002869EC, kEvaluateTrajectory,
                         {{&X86Context::eax, time}, {&X86Context::edi, cent + 0x38}, {&X86Context::ecx, angles},
                          {&X86Context::esi, model}, {&X86Context::ebx, cent}, {&X86Context::edx, uint32_t(i)}},
                         {});
            CallRegsFrom(0x002869FD, kEvaluateTrajectory,
                         {{&X86Context::eax, title_global<uint32_t>(0x00972544)}, {&X86Context::edi, cent + 0x14},
                          {&X86Context::ecx, origin}, {&X86Context::esi, model}, {&X86Context::ebx, cent},
                          {&X86Context::edx, uint32_t(i)}},
                         {});
        } else if (clip) {
            const uint32_t packed = at<uint32_t>(cent, 0xAC);
            const float half = float(int32_t(packed & 0xFF));
            const float neg_half = 0.0f - half;
            kernel::W32(f.at(0x1C), packed);
            at<float>(box_mins, 4) = neg_half;
            at<float>(box_mins, 0) = neg_half;
            at<float>(box_maxs, 4) = half;
            at<float>(box_maxs, 0) = half;
            const float depth = float(int32_t(((packed >> 8) & 0xFF) - 1));
            at<float>(box_mins, 8) = 0.0f - depth;
            at<float>(box_maxs, 8) = float(int32_t(((packed >> 16) & 0xFF) - 0x20));
            const uint32_t type = at<uint8_t>(cent, 0);
            const uint32_t contents = type == 1 ? 0x2000000 : type == 11 ? 0x4000 : type == 13 ? 0x4000000 : 1;
            if (mask & contents) {
                const uint32_t round = (at<uint8_t>(cent, 0x10) & 0x10) ? 1 : 0;
                // CM_TempBoxModel(eax maxs, edx capsule; mins, contents)
                model = CallRegsFrom(0x00286ABE, 0x002CCC50,
                                     {{&X86Context::eax, box_maxs}, {&X86Context::edx, round},
                                      {&X86Context::ebx, cent}, {&X86Context::edi, mask}},
                                     {box_mins, contents});
                for (uint32_t k = 0; k < 3; k++) at<uint32_t>(origin, k * 4) = at<uint32_t>(cent, 0x60 + k * 4);
                for (uint32_t k = 0; k < 3; k++) at<float>(angles, k * 4) = 0.0f;
            } else {
                clip = false;
            }
        }
        if (clip) {
            at<float>(local, 0x20) = g(0x0083EB20);  // 1
            // CM_TransformedBoxTrace(eax origin, ecx maxs; trace, start, end, mins, model, mask, angles, capsule)
            CallRegsFrom(0x00286B50, 0x002E70C0,
                         {{&X86Context::eax, origin}, {&X86Context::ecx, maxs}, {&X86Context::ebx, cent},
                          {&X86Context::esi, model}, {&X86Context::edi, mask}},
                         {local, start, end, mins, model, mask, angles, capsule ? 1u : 0u});
            if (at<uint8_t>(local, 0x3C) != 0 || at<float>(tr, 0x20) > at<float>(local, 0x20)) {
                at<uint32_t>(local, 0x30) = at<uint32_t>(cent, 0x224);
                for (uint32_t k = 0; k < 16; k++) at<uint32_t>(tr, k * 4) = at<uint32_t>(local, k * 4);
            } else if (at<uint8_t>(local, 0x3D) != 0) {
                at<uint8_t>(tr, 0x3D) = 1;
            }
            if (at<uint8_t>(tr, 0x3C) != 0) return;
            i = kernel::R32(f.at(0x18));
        }
        i = i + 1;
        kernel::W32(f.at(0x18), uint32_t(i));
        if (i >= title_global<int32_t>(0x0094AF98)) return;
    }
}

// Q3's CG_Trace: the world and the solid entities, entity boxes as capsules
void CG_Trace(uint32_t result, uint32_t start, uint32_t mins, uint32_t maxs, uint32_t end, uint32_t skip,
              uint32_t mask) {
    TraceFrom(result, start, mins, maxs, end, skip, mask, 1, end, mins, 0x00286C97, 0x00286CE0);
}

// CG_Trace with the entity boxes square (the mask and end come in registers)
void CG_TracePoint(uint32_t mask, uint32_t end, uint32_t result, uint32_t start, uint32_t mins, uint32_t maxs,
                   uint32_t skip) {
    TraceFrom(result, start, mins, maxs, end, skip, mask, 0, maxs, end, 0x00286D37, 0x00286D7F);
}

// CG_PredictPlayerState: the local player's state (cg.predictedPlayerState 0x972550) run forward from the latest
// snapshot through the user commands not yet acknowledged (Pmove 0x2e5530 on pm 0x9746d0), the error from a moving
// platform decayed (cg_errorDecay 0x94b9c8), then the damage feedback, ammo check and the state's transition
void CG_PredictPlayerState() {
    X86Context& ctx = *t_ctx;
    const AlignedFrame f(0xB4, {ctx.ebx, ctx.esi, ctx.edi});
    constexpr uint32_t kPs = 0x00972550, kGetUserCmd = 0x002AC630, kPmove = 0x002E5530,
                       kInterpolate = 0x00287D60, kAdjustForMover = 0x0027FAC0;
    const auto copy = [](uint32_t to, uint32_t from, uint32_t dwords) {
        for (uint32_t i = 0; i < dwords * 4; i += 4) title_global<uint32_t>(to + i) = title_global<uint32_t>(from + i);
    };
    const auto weapon_def = [] {
        title_global<uint32_t>(0x00972ACC) =
            title_global<uint32_t>(title_global<uint32_t>(0x0095F4D8) + title_global<uint32_t>(0x009725D0) * 4);
    };
    if (title_global<uint32_t>(0x00972AD0) == 0) {
        title_global<uint32_t>(0x00972AD0) = 1;
        copy(kPs, title_global<uint32_t>(0x00971AA8) + 0x10, 0x148);
        weapon_def();
    }
    if (title_global<uint32_t>(0x0094B66C) != 0) {  // cg_nopredict / synchronous clients: interpolated instead
        Call(kInterpolate, {1});
        return;
    }
    const int32_t pm_type = title_global<int32_t>(0x00972574);
    title_global<uint32_t>(0x00974800) = 0x00286C60;
    title_global<uint32_t>(0x00974804) = 0x00286C60;
    title_global<uint32_t>(0x00974808) = 0x00286C60;
    const uint32_t current = title_global<uint32_t>(0x009622AC);
    const uint32_t latest = f.at(0x94);  // the latest user command
    title_global<uint32_t>(0x009746D0) = kPs;
    title_global<uint32_t>(0x0097480C) = 0x00281FA0;
    title_global<uint32_t>(f.at(0x1C)) = current;
    title_global<uint32_t>(0x0097472C) = Wrap((((pm_type < 4 ? 1u : 0u) - 1u) & 0xFDFF4000u) + 0x0381C011u);
    if (CallRegs(kGetUserCmd, {{&X86Context::eax, current}, {&X86Context::edx, latest}, {&X86Context::ebx, current}},
                 {}) == 0)
        return;
    const uint32_t old_command_time = title_global<uint32_t>(0x00972570);
    title_global<uint32_t>(f.at(0x30)) = old_command_time;
    copy(f.at(0x58), 0x00972614, 0x0F);
    title_global<uint32_t>(f.at(0x20)) = title_global<uint32_t>(kPs);
    title_global<uint32_t>(f.at(0x24)) = title_global<uint32_t>(kPs + 4);
    title_global<uint32_t>(f.at(0x28)) = title_global<uint32_t>(kPs + 8);
    title_global<uint32_t>(f.at(0x2C)) = title_global<uint32_t>(0x00972610);
    copy(kPs, title_global<uint32_t>(0x00971AAC) + 0x10, 0x148);
    title_global<uint32_t>(0x00972544) = at<uint32_t>(title_global<uint32_t>(0x00971AAC), 4);
    {
        const int32_t t = title_global<int32_t>(0x00972574);
        if (t == 1 || t == 5) Call(kInterpolate, {0});
    }
    weapon_def();
    const int32_t fps = title_global<int32_t>(0x00948AE4);  // pmove_fps
    if (fps < 8) {
        Call(0x0029C030, {title_global<uint32_t>(0x00940A10 + title_global<uint32_t>(0x00948AD8) * 0x2C), 0x00839454, 1});
        CallReg(&X86Context::ebx, 0x00948AD8, 0x00296EC0, {});  // Cvar_Update
    } else if (fps > 0x21) {
        CallRegs(0x0029FE40, {{&X86Context::eax, 0x00838CA4}, {&X86Context::ebx, current}}, {0x00948AD8});
    }
    title_global<uint32_t>(0x009747F8) = title_global<uint32_t>(0x0094BE4C);  // pmove_fixed
    title_global<uint32_t>(0x009747FC) = title_global<uint32_t>(0x00948AE4);
    const uint32_t flag = f.at(0x0C);  // "predicted", in a local the error's length is also stored in
    title_global<uint32_t>(flag) = 0;
    int32_t number = Wrap(current - 0x3F);
    if (number > int32_t(current)) return;
    for (; number <= title_global<int32_t>(f.at(0x1C)); number++) {
        const uint32_t n = uint32_t(number);
        const auto regs_call = [&](uint32_t fn, uint32_t eax, std::initializer_list<uint32_t> args) {
            return CallRegs(fn, {{&X86Context::eax, eax}, {&X86Context::ebx, n}}, args);
        };
        const int32_t now = title_global<int32_t>(0x009622AC);
        if (number > now)
            CallReg(&X86Context::ebx, n, 0x002938F0, {1, 0x00835374, n, uint32_t(now)});  // a warning
        if (number <= Wrap(title_global<uint32_t>(0x009622AC) - 0x40) || number <= 0) continue;
        copy(0x009746D4, 0x009617AC + (n & 0x3F) * 0x2C, 0x0B);
        if (title_global<uint32_t>(0x009747F8) != 0)
            regs_call(kPmove, title_global<uint32_t>(0x009746D0), {0x009746D4, 0x00974700, 0x00286C60});
        const int32_t server_time = title_global<int32_t>(0x009746D4);
        if (server_time <= title_global<int32_t>(0x00972570)) continue;
        if (server_time > title_global<int32_t>(latest)) continue;
        if (CallRegs(kGetUserCmd, {{&X86Context::eax, n - 1}, {&X86Context::edx, 0x00974700}, {&X86Context::ebx, n}},
                     {}) == 0)
            continue;
        if (title_global<uint32_t>(0x00972570) == title_global<uint32_t>(f.at(0x30))) {
            // the old state adjusted for its mover; the difference is the prediction error
            CallRegs(kAdjustForMover, {{&X86Context::ebx, n}, {&X86Context::esi, f.at(0x40)}},
                     {kPs, title_global<uint32_t>(0x009725B0), title_global<uint32_t>(0x00972544),
                      title_global<uint32_t>(0x00972540), f.at(0x34)});
            const double dx = X87(double(title_global<float>(f.at(0x20))) - double(title_global<float>(f.at(0x40))));
            float yaw = title_global<float>(f.at(0x38));
            yaw = yaw * g(0x0083EBD8);
            title_global<float>(f.at(0x10)) = float(dx);
            const uint32_t delta = uint32_t(sse_cvtt(yaw)) & 0xFFFF;
            const double dy = X87(double(title_global<float>(f.at(0x24))) - double(title_global<float>(f.at(0x44))));
            title_global<uint32_t>(0x009725A8) = title_global<uint32_t>(0x009725A8) + delta;
            title_global<float>(f.at(0x14)) = float(dy);
            const double dz = X87(double(title_global<float>(f.at(0x28))) - double(title_global<float>(f.at(0x48))));
            title_global<float>(f.at(0x18)) = float(dz);
            const float ex = title_global<float>(f.at(0x10)), ey = title_global<float>(f.at(0x14)),
                        ez = title_global<float>(f.at(0x18));
            double sum = X87(double(ez) * double(ez));
            const double yy = X87(double(ey) * double(ey));
            sum = X87(sum + yy);
            const double xx = X87(double(ex) * double(ex));
            sum = X87(sum + xx);
            const float length = CrtSqrt(sum);
            title_global<float>(flag) = length;
            if (double(length) > double(g(0x0083EBF8))) {
                float sx = 0.0f, sy = 0.0f, sz = 0.0f;
                if (title_global<uint32_t>(0x0094B9CC) != 0) {
                    const float decay = g(0x0094B9C8);
                    const float since = float(Wrap(title_global<uint32_t>(kTime) - title_global<uint32_t>(0x00972AD4)));
                    float k = decay - since;
                    k = k / decay;
                    if (0.0f > k) k = 0.0f;
                    sx = title_global<float>(0x00972AD8) * k;
                    sy = title_global<float>(0x00972ADC) * k;
                    sz = title_global<float>(0x00972AE0) * k;
                }
                sx = sx + ex;
                sy = sy + ey;
                sz = sz + ez;
                title_global<float>(0x00972AD8) = sx;
                title_global<float>(0x00972ADC) = sy;
                title_global<float>(0x00972AE0) = sz;
                title_global<uint32_t>(0x00972AD4) = title_global<uint32_t>(0x00972540);
            }
        }
        int32_t t = title_global<int32_t>(0x009746D4);
        if (title_global<uint32_t>(0x009747F8) != 0) {  // rounded up to a whole frame of pmove_fps
            const int32_t step = title_global<int32_t>(0x00948AE4);
            t = Wrap(uint32_t(t) + uint32_t(step) - 1) / step;
            t = Wrap(uint32_t(t) * uint32_t(step));
            title_global<int32_t>(0x009746D4) = t;
        }
        if (title_global<uint32_t>(0x0094A974) != 0) {
            title_global<uint8_t>(0x009746D9) &= 0xC0;
            title_global<uint32_t>(0x009746DC) = title_global<uint32_t>(0x00974708);
            title_global<uint32_t>(0x009746E4) = title_global<uint32_t>(0x00974710);
            const uint32_t command_time = title_global<uint32_t>(0x00972570);
            title_global<uint8_t>(0x009746D8) = 0;
            title_global<uint8_t>(0x009746E8) = 0;
            title_global<uint8_t>(0x009746E9) = 0;
            title_global<uint8_t>(0x009746EA) = 0;
            title_global<uint32_t>(0x009746E0) = title_global<uint32_t>(0x0097470C);
            if (Wrap(uint32_t(t) - command_time) > 1) title_global<uint32_t>(0x009746D4) = command_time + 1;
        }
        regs_call(kPmove, title_global<uint32_t>(0x009746D0), {0x009746D4, 0x00974700, 0x00286C60});
        title_global<uint32_t>(flag) = 1;
    }
    if (title_global<uint32_t>(flag) == 0) return;
    CallReg(&X86Context::esi, kPs, kAdjustForMover,
            {kPs, title_global<uint32_t>(0x009725B0), title_global<uint32_t>(0x00972544), title_global<uint32_t>(kTime),
             f.at(0x34)});
    const uint32_t ps_0x610 = title_global<uint32_t>(0x00972610);
    if (title_global<uint32_t>(0x0097263C) != title_global<uint32_t>(f.at(0x80)) &&
        title_global<uint32_t>(0x00972648) != 0)
        CallRegs(0x0027EB80, {{&X86Context::eax, title_global<uint32_t>(0x00972640)},
                              {&X86Context::ecx, title_global<uint32_t>(0x00972644)}, {&X86Context::esi, ps_0x610}},
                 {title_global<uint32_t>(0x00972648)});  // CG_DamageFeedback
    CallReg(&X86Context::esi, ps_0x610, 0x002793F0, {});  // CG_CheckAmmo
    CallRegs(0x0028A440, {{&X86Context::eax, ps_0x610}, {&X86Context::ecx, f.at(0x58)},
                          {&X86Context::edx, title_global<uint32_t>(f.at(0x2C))}, {&X86Context::esi, ps_0x610},
                          {&X86Context::edi, 0x00972614}},
             {});
    weapon_def();
}

DECOMP_FUNC(00275A30) {
    decomp::CG_InitLocalEntities();
    decomp::ReturnCdecl(ctx);
}

// the local entity in edi
DECOMP_FUNC(00279530) {
    decomp::CG_AddNearCulledLocalEntity(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002795D0) {
    ctx.eax = decomp::CG_AllocLocalEntity();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00279380) {
    decomp::CG_BuildSolidList();
    decomp::ReturnCdecl(ctx);
}

// the latest sequence in esi
DECOMP_FUNC(002884E0) {
    decomp::CG_ExecuteNewServerCommands(int32_t(ctx.esi));
    decomp::ReturnCdecl(ctx);
}

// the DObj in esi
DECOMP_FUNC(0027F860) {
    decomp::CG_DObjEnsureSkeleton(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00285D50) {
    decomp::CG_RegisterItemVisuals(int32_t(decomp::Arg(ctx, 0)));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0028B220) {
    decomp::CG_ProcessSnapshots();
    decomp::ReturnCdecl(ctx);
}

// start, mins, maxs, end, skip, mask, capsule and the trace on the stack
DECOMP_FUNC(00286950) {
    decomp::CG_ClipMoveToEntities(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3),
                                  int32_t(decomp::Arg(ctx, 4)), decomp::Arg(ctx, 5), decomp::Arg(ctx, 6),
                                  decomp::Arg(ctx, 7));
    decomp::ReturnCdecl(ctx);
}

// result, start, mins, maxs, end, skip and mask on the stack
DECOMP_FUNC(00286C60) {
    decomp::CG_Trace(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3),
                     decomp::Arg(ctx, 4), decomp::Arg(ctx, 5), decomp::Arg(ctx, 6));
    decomp::ReturnCdecl(ctx);
}

// the mask in eax, the end in ecx; result, start, mins, maxs and skip on the stack
DECOMP_FUNC(00286D00) {
    decomp::CG_TracePoint(ctx.eax, ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                          decomp::Arg(ctx, 3), decomp::Arg(ctx, 4));
    decomp::ReturnCdecl(ctx);
}

// the item in ecx
DECOMP_FUNC(0027CD20) {
    decomp::CG_ItemPickup(int32_t(ctx.ecx));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0028ACC0) {
    decomp::CG_PredictPlayerState();
    decomp::ReturnCdecl(ctx);
}

// the cent's weapon's def +8 (its sounds and effects)
uint32_t WeaponDefSounds(uint32_t cent) {
    return at<uint32_t>(title_global<uint32_t>(title_global<uint32_t>(kWeaponDefs) + at<uint8_t>(cent, 3) * 4), 8);
}

// the 4 floats of the identity rotation (0x0082e290) to +0x10
void IdentityRotation(const Frame& f) {
    for (uint32_t i = 0; i < 4; i++) f.word(0x10 + i * 4) = title_global<uint32_t>(0x0082E290 + i * 4);
}

// the cent's effect of this kind and index (FX command type 0), then of the kind (type 1), at its origin (+0x20)
void EntityEffects(const Frame& f, uint32_t cent, uint32_t kind, uint32_t index) {
    IdentityRotation(f);
    for (uint32_t i = 0; i < 4; i++) f.word(0x20 + i * 4) = at<uint32_t>(cent, 0x20 + i * 4);
    uint32_t transform =
        CallRegs(kTransformInit, {{&X86Context::ecx, f.at(0x10)}, {&X86Context::edx, f.at(0x20)}}, {f.at(0x50), index});
    CallEax(kFxType0, cent, {kind, transform});
    IdentityRotation(f);
    transform = CallRegs(kTransformInit, {{&X86Context::ecx, f.at(0x10)}, {&X86Context::edx, f.at(0x20)}},
                         {f.at(0x50), 0xFFFFFFFFu});
    CallEax(kFxType1, cent, {kind, transform});
}

// the view's landing dip: down by amount, from now (0x00972af0, 0x00972af4)
void LandDip(float amount) {
    title_global<float>(0x00972AF0) = 0.0f - amount;
    title_global<int32_t>(0x00972AF4) = title_global<int32_t>(kTime);
}

void SoundAlias(uint32_t cent, uint32_t name, uint32_t parm, uint32_t ent) {
    CallRegs(kPlaySoundAlias, {{&X86Context::ecx, cent}, {&X86Context::eax, parm}, {&X86Context::edx, ent}},
             {name, 0, 0xFFFFFFFFu, 0});
}

void Stance(uint32_t value) {
    if (title_global<uint32_t>(0x0094BDBC) != 0) return;
    CallEax(0x0029FE40, value, {0x00948778});  // cl_stance set through its vmCvar
}

// a step up or down (parm - 128 units) smoothed over 100 ms, what is left of the last one added; kept in -16..24
// (0x00972ae8, from 0x00972aec), for the followed entity only and not while 0x0094b66c
void StepChange(uint32_t parm, uint32_t ent) {
    if (ent != title_global<uint32_t>(kClientNum) || title_global<uint32_t>(0x0094B66C) != 0) return;
    const int32_t now = title_global<int32_t>(kTime);
    const int32_t since = Wrap(uint32_t(now) - title_global<uint32_t>(0x00972AEC));
    float left = 0.0f;
    if (since < 100) {
        left = float(Wrap(100u - uint32_t(since)));
        left = left * g(0x00972AE8);
        left = left * g(0x0083EB94);
        left = left * g(0x0083EC18);
    }
    const float change = float(Wrap(parm - 0x80)) + left;
    float& step = title_global<float>(0x00972AE8);
    step = change;
    const float most = g(0x0083EF04);
    if (change > most) {
        step = most;
    } else {
        const float least = g(0x0083F238);
        if (least > change) step = least;
    }
    title_global<int32_t>(0x00972AEC) = now;
}

// the view's dip on landing from a fall: from the fall's speed (parm / 256 of the way from 0x00934be0 to 0x0092bd68)
// above 0x0083eccc, at most 24
void FallDip(uint32_t parm, uint32_t ent) {
    if (ent != title_global<uint32_t>(kClientNum)) return;
    const float low = g(0x00934BE0);
    float v = g(0x0092BD68) - low;
    float t = float(int32_t(parm));
    t = t * g(0x0083EB94);
    v = v * t;
    v = v + low;
    const float floor = g(0x0083ECCC);
    if (floor >= v) return;
    float d = v - floor;
    d = d * g(0x0083EE7C);
    d = d + g(0x0083EB20);
    d = d * g(0x0083100C);
    int32_t dip = sse_cvtt(d);
    if (dip > 0x18)
        dip = 0x18;
    else if (dip <= 0)
        return;
    LandDip(float(dip));
}

// Q3's CG_EntityEvent: event (0: none) on the cent; from_ps for an event of the player state. Its parm is the cent's
// +4, the entity number +0x224.
void CG_EntityEvent(const Frame& f, int32_t event, uint32_t cent, uint32_t from_ps) {
    if (event == 0) return;
    const uint32_t parm = at<uint8_t>(cent, 4);
    const uint32_t ent = at<uint32_t>(cent, 0x224);
    f.word(0x38) = parm;
    f.word(0x3C) = ent;
    if (!from_ps) {
        // the cent's effects: 1..0x17 kind 1, 0x46..0x5c kind 0, 0x18..0x2e kind 2, 0x2f..0x45 kind 3
        if (event >= 1 && event < 0x18) return EntityEffects(f, cent, 1, uint32_t(event - 1));
        if (event >= 0x46 && event < 0x5D) return EntityEffects(f, cent, 0, uint32_t(event - 0x46));
        if (event >= 0x18 && event < 0x2F) return EntityEffects(f, cent, 2, uint32_t(event - 0x18));
        if (event >= 0x2F && event < 0x46) return EntityEffects(f, cent, 3, uint32_t(event - 0x2F));
    } else {
        // landing (0x5d..0x73: a dip of parm) and falling (0x74..0x8a)
        if (event >= 0x5D && event < 0x74) {
            if (ent == title_global<uint32_t>(kClientNum)) LandDip(float(int32_t(parm)));
            return;
        }
        if (event >= 0x74 && event < 0x8B) return FallDip(parm, ent);
    }
    const uint32_t me = at<uint32_t>(title_global<uint32_t>(kSnap), 0x8C);
    switch (event) {
        case 0x8B:  // moving through bushes
            if (!from_ps) SoundAlias(cent, 0x008399B8, parm, ent);  // "Body_Bushes"
            return;
        case 0x8E:
            return Stance(0x0082E098);  // "0"
        case 0x8F:
            return Stance(0x0082E058);  // "1"
        case 0x90:
            return Stance(0x008351BC);  // "2"
        case 0x91:
            return StepChange(parm, ent);
        case 0x94:  // an item picked up: weapon, (0x95) other, ammo
        case 0x95:
        case 0x96: {
            if (from_ps || int32_t(parm) < 1 || int32_t(parm) >= 0x88) return;
            uint32_t got = parm, by = ent;
            if (event != 0x95) {
                SoundAlias(cent, event == 0x94 ? 0x008399A8 : 0x0083999C, parm, ent);  // "WEAPON_PICKUP", "AMMO_PICKUP"
                by = f.word(0x3C);
                got = f.word(0x38);
            }
            if (by != at<uint32_t>(title_global<uint32_t>(kSnap), 0x8C)) return;
            CallReg(&X86Context::ecx, got, 0x0027CD20, {});  // CG_ItemPickup
            return;
        }
        case 0x97:  // out of ammo: CG_OutOfAmmoChange for the player's own entity
            if (ent == me) Call(0x0027DF30, {});
            return;
        case 0x9B:
        case 0x9C:
            if (!from_ps)
                CallEax(kPlayWeaponSoundLoop, cent, {WeaponDefSounds(cent), event == 0x9B ? 0x10u : 0x11u, 0});
            return;
        case 0x9D:
            CallEax(kPlayWeaponSound, cent, {WeaponDefSounds(cent), 0x13});
            return;
        case 0x9F:
        case 0xA0:
        case 0xA1: {
            static constexpr uint32_t kKinds[3] = {0x12, 0x15, 0x16};
            if (!from_ps) CallEax(kPlayWeaponSound, cent, {WeaponDefSounds(cent), kKinds[event - 0x9F]});
            return;
        }
        case 0xA7:
            if (from_ps) CallEax(kPlayWeaponSound, cent, {WeaponDefSounds(cent), 0x0D});
            return;
        case 0xA8:
            if (from_ps) CallEax(0x002887F0, cent, {uint32_t(event)});  // CG_FireWeaponEmpty
            return;
        case 0xA9:
            if (!from_ps) SoundAlias(cent, 0x00839990, parm, ent);  // "MELEE_SWIPE"
            return;
        case 0xAB:
            if (!from_ps) SoundAlias(cent, 0x00839984, parm, ent);  // "MELEE_HIT"
            return;
        case 0xAD:  // firing: one shot (0xad), both of a pair (0xae: 0 and 1, 0xaf: 2 and 3), the second call's
        case 0xAE:  // arguments pushed below the first's as the game leaves them
        case 0xAF: {
            if (!from_ps) return;
            const uint32_t first = event == 0xAF ? 2 : 0;
            const auto fire = [&](uint32_t which) {
                CallRegs(kFireWeapon, {{&X86Context::eax, cent}, {&X86Context::ecx, cent}}, {uint32_t(event), which});
            };
            fire(first);
            if (event == 0xAD) return;
            t_ctx->esp = f.at(0) - 8;
            fire(first + 1);
            t_ctx->esp = f.at(0);
            return;
        }
        case 0xB0: {  // a bullet's tracer, maybe, from the cent's origin (+0x20; its 4th lane the x again) to +0x80
            const float x = at<float>(cent, 0x20);
            at<float>(f.at(0x28), 0) = at<float>(cent, 0x28);
            at<float>(f.at(0x2C), 0) = x;
            at<float>(f.at(0x24), 0) = at<float>(cent, 0x24);
            at<float>(f.at(0x20), 0) = x;
            CallRegs(0x0027AB40, {{&X86Context::esi, at<uint8_t>(cent, 3)}, {&X86Context::edi, cent + 0x80}},
                     {f.at(0x20), cent + 0x80});  // CG_MaybeSpawnTracer(esi weapon; end, start)
            return;
        }
        case 0xB6: {  // the weapon's effect (FX type 6) at +0x140, turned to the parm's direction (a rotation of
                      // which the 4th lane is left as it was)
            CallRegs(kByteToDir, {{&X86Context::eax, parm}, {&X86Context::ecx, f.at(0x10)}}, {});
            if (from_ps) return;
            const uint32_t def = title_global<uint32_t>(title_global<uint32_t>(kWeaponDefs) + at<uint8_t>(cent, 3) * 4);
            const uint32_t transform =
                CallRegs(kTransformInit,
                         {{&X86Context::ecx, f.at(0x10)}, {&X86Context::edx, cent + 0x140}, {&X86Context::esi, def}},
                         {f.at(0x80), at<uint8_t>(cent, 5)});
            CallRegs(kFxType6, {{&X86Context::eax, cent}, {&X86Context::esi, def}}, {at<uint32_t>(def, 8), transform});
            return;
        }
        case 0xBA:  // the same as FX type 7, the origin and direction copied first; nothing for surface 8 (+5)
        case 0xBB: {
            CallRegs(kByteToDir, {{&X86Context::eax, parm}, {&X86Context::ecx, f.at(0x10)}}, {});
            if (at<uint8_t>(cent, 5) == 8) return;
            for (uint32_t i = 0; i < 4; i++) f.word(0x40 + i * 4) = at<uint32_t>(cent, 0x140 + i * 4);
            for (uint32_t i = 0; i < 4; i++) f.word(0x20 + i * 4) = f.word(0x10 + i * 4);
            if (from_ps) return;
            const uint32_t def = title_global<uint32_t>(title_global<uint32_t>(kWeaponDefs) + at<uint8_t>(cent, 3) * 4);
            const uint32_t transform =
                CallRegs(kTransformInit,
                         {{&X86Context::ecx, f.at(0x20)}, {&X86Context::edx, f.at(0x40)}, {&X86Context::esi, def}},
                         {f.at(0xB0), at<uint8_t>(cent, 2)});
            CallRegs(kFxType7, {{&X86Context::eax, cent}, {&X86Context::esi, def}}, {at<uint32_t>(def, 8), transform});
            return;
        }
        case 0xC5:  // 0x0024bce0: a count in the block at +0x248 (+0x2fc) up (parm not 0) or down
            CallEax(0x0024BCE0, cent, {parm});
            return;
        case 0xC6: {  // a grenade's explosion ("fraggrenade", FX type 7) at +0x140, upright: rotation (0, 0, 1, the
                      // 4th lane as it was) built at +0x10 and copied to +0x40
            if (from_ps) return;
            f.word(0x20) = at<uint32_t>(cent, 0x140);
            at<float>(f.at(0x14), 0) = 0.0f;
            f.word(0x28) = at<uint32_t>(cent, 0x148);
            f.word(0x44) = f.word(0x14);
            at<float>(f.at(0x10), 0) = 0.0f;
            f.word(0x24) = at<uint32_t>(cent, 0x144);
            f.word(0x2C) = at<uint32_t>(cent, 0x14C);
            f.word(0x18) = title_global<uint32_t>(0x0083EB20);  // 1.0
            f.word(0x40) = f.word(0x10);
            f.word(0x48) = f.word(0x18);
            f.word(0x4C) = f.word(0x1C);
            const uint32_t transform =
                CallRegs(kTransformInit, {{&X86Context::ecx, f.at(0x40)}, {&X86Context::edx, f.at(0x20)}},
                         {f.at(0x50), at<uint8_t>(cent, 2)});
            CallEax(kFxType7, cent, {0x00839978, transform});
            return;
        }
        default:
            return;
    }
}

// the events handled before the snapshot is taken in (entities only): firing (0xa3, 0xa4, 0xa6, 0xad one shot; 0xae
// and 0xaf both of a pair, the second call's arguments pushed below the first's), the weapon's sound 0x0d (0xa7), an
// empty click (0xa8), a bullet (0xb3: from +0x140 the parm's direction), a bullet's tracer and whiz-by (0xb4, 0xb5)
// and a camera shake (0xc4: at +0x140, scale +0x90, duration +0xa0, radius +0x94). The frame is the game's (x its esp
// inside), the bullet's direction built in it.
void CG_EntityPreEvent(const Frame& f, int32_t event, uint32_t cent) {
    const auto fire = [&](uint32_t which) {
        CallRegs(kFireWeapon, {{&X86Context::eax, cent}, {&X86Context::ecx, cent}}, {uint32_t(event), which});
    };
    switch (event) {
        case 0xA3:
        case 0xA4:
        case 0xA6:
        case 0xAD:
            fire(0);
            return;
        case 0xAE:
        case 0xAF:
            fire(event == 0xAF ? 2 : 0);
            t_ctx->esp = f.at(0) - 8;
            fire(event == 0xAF ? 3 : 1);
            t_ctx->esp = f.at(0);
            return;
        case 0xA7:
            CallEax(kPlayWeaponSound, cent, {WeaponDefSounds(cent), 0x0D});
            return;
        case 0xA8:
            CallEax(0x002887F0, cent, {uint32_t(event)});  // CG_FireWeaponEmpty
            return;
        case 0xB3: {
            CallRegs(kByteToDir, {{&X86Context::eax, at<uint8_t>(cent, 4)}, {&X86Context::ecx, f.at(0x08)}}, {});
            // CG_Bullet(eax direction, ecx cent, edi weapon; start, +2)
            CallRegs(
                0x0028A370,
                {{&X86Context::eax, f.at(0x08)}, {&X86Context::ecx, cent}, {&X86Context::edi, at<uint8_t>(cent, 3)}},
                {cent + 0x140, at<uint8_t>(cent, 2)});
            return;
        }
        case 0xB4:
        case 0xB5:  // CG_BulletTracerAndWhizBy(eax 0x008da6e0; shooter +8, end +0x60, weapon)
            CallRegs(0x00289270,
                     {{&X86Context::eax, title_global<uint32_t>(0x008DA6E0)},
                      {&X86Context::ecx, at<uint8_t>(cent, 3)},
                      {&X86Context::esi, cent + 0x60}},
                     {at<uint32_t>(cent, 0x08), cent + 0x60, at<uint8_t>(cent, 3)});
            return;
        case 0xC4: {  // CG_StartShakeCamera(eax origin, xmm0 scale; duration, radius)
            t_ctx->xmm[0].f[0] = at<float>(cent, 0x90);
            CallEax(0x0027FE10, cent + 0x140, {at<uint32_t>(cent, 0xA0), at<uint32_t>(cent, 0x94)});
            return;
        }
        default:
            return;
    }
}

// the event in eax, the cent in ecx, ebx not 0 for a player state event. The body runs in the game's own frame: ebp,
// esi and edi pushed where the game pushes them, esi the event and edi the cent there, as the game's code has them.
DECOMP_FUNC(00289790) {
    const uint32_t entry = ctx.esp;
    const uint32_t esi = ctx.esi, edi = ctx.edi;
    decomp::title_global<uint32_t>(entry - 4) = ctx.ebp;
    const uint32_t top = ((entry - 4) & ~15u) - 0xD8;
    decomp::title_global<uint32_t>(top - 4) = esi;
    decomp::title_global<uint32_t>(top - 8) = edi;
    ctx.esp = top - 8;
    ctx.esi = ctx.eax;
    ctx.edi = ctx.ecx;
    decomp::CG_EntityEvent(decomp::Frame{top - 8}, int32_t(ctx.eax), ctx.ecx, ctx.ebx);
    ctx.esi = esi;
    ctx.edi = edi;
    ctx.esp = entry;
    decomp::ReturnCdecl(ctx);
}

// the event in eax, the cent in ecx; the game's frame: 0x0c bytes, then esi and edi pushed (esi the cent and edi the
// event there)
DECOMP_FUNC(0028A5E0) {
    const uint32_t entry = ctx.esp;
    const uint32_t esi = ctx.esi, edi = ctx.edi;
    decomp::title_global<uint32_t>(entry - 0x10) = esi;
    decomp::title_global<uint32_t>(entry - 0x14) = edi;
    ctx.esp = entry - 0x14;
    ctx.esi = ctx.ecx;
    ctx.edi = ctx.eax;
    decomp::CG_EntityPreEvent(decomp::Frame{entry - 0x14}, int32_t(ctx.eax), ctx.ecx);
    ctx.esi = esi;
    ctx.edi = edi;
    ctx.esp = entry;
    decomp::ReturnCdecl(ctx);
}

// the entity state in eax, the cent in ecx; the event and which barrel on the stack. The game's frame: ecx, ebp, esi,
// edi and ebx pushed (its calls are made from below them)
DECOMP_FUNC(002893B0) {
    const uint32_t entry = ctx.esp;
    const uint32_t es = ctx.eax, cent = ctx.ecx;
    const int32_t event = int32_t(decomp::Arg(ctx, 0));
    const uint32_t which = decomp::Arg(ctx, 1);
    const uint32_t saved[4] = {ctx.ebp, ctx.esi, ctx.edi, ctx.ebx};
    ctx.esp = entry - 0x14;
    ctx.esi = cent, ctx.edi = es;
    decomp::CG_FireWeapon(es, cent, event, which, entry - 0x14);
    ctx.ebp = saved[0], ctx.esi = saved[1], ctx.edi = saved[2], ctx.ebx = saved[3];
    ctx.esp = entry;
    decomp::ReturnCdecl(ctx);
}

// the direction in eax, the cent in ecx, the weapon in edi; the start and extra on the stack. The game's frame:
// ebp pushed, aligned to 16, 0x48 bytes, ebx and esi pushed
DECOMP_FUNC(0028A370) {
    const uint32_t entry = ctx.esp;
    const uint32_t frame = ((entry - 4) & ~15u) - 0x48 - 8;
    const uint32_t start = decomp::Arg(ctx, 0), extra = decomp::Arg(ctx, 1);
    decomp::title_global<uint32_t>(entry - 4) = ctx.ebp;
    decomp::title_global<uint32_t>(frame + 4) = ctx.ebx;
    decomp::title_global<uint32_t>(frame) = ctx.esi;
    const uint32_t ebx = ctx.ebx, esi = ctx.esi;
    ctx.esp = frame;
    ctx.ebx = start;
    decomp::CG_Bullet(ctx.eax, ctx.ecx, ctx.edi, start, extra, frame);
    ctx.ebx = ebx, ctx.esi = esi;
    ctx.esp = entry;
    decomp::ReturnCdecl(ctx);
}

// the timer as text, "m:ss" or "h:mm:ss"
uint32_t HudElem_FormatTimer(uint32_t elem) {
    const int32_t seconds = HudElem_GetTimerValue(elem) / 1000;
    const int32_t hours = seconds / 3600;
    const int32_t rest = seconds - hours * 3600;
    const int32_t minutes = rest / 60;
    const int32_t secs = rest - minutes * 60;
    if (hours) return Call(kVa, {0x00839968, uint32_t(hours), uint32_t(minutes), uint32_t(secs)});  // "%i:%02i:%02i"
    return Call(kVa, {0x00839960, uint32_t(minutes), uint32_t(secs)});                           // "%i:%02i"
}

// the timer as text with tenths, "m:ss.t" or "h:mm:ss.t"
uint32_t HudElem_FormatTenthsTimer(uint32_t elem) {
    const int32_t total = HudElem_GetTimerValue(elem) / 100;
    const int32_t hours = total / 36000;
    const int32_t rest = total - hours * 36000;
    const int32_t minutes = rest / 600;
    const int32_t rest2 = rest - minutes * 600;
    const int32_t secs = rest2 / 10;
    const int32_t tenths = rest2 - secs * 10;
    if (hours)
        return Call(kVa, {0x00839950, uint32_t(hours), uint32_t(minutes), uint32_t(secs), uint32_t(tenths)});  // "%i:%02i:%02i.%i"
    return Call(kVa, {0x00839944, uint32_t(minutes), uint32_t(secs), uint32_t(tenths)});  // "%i:%02i.%i"
}

// one script HUD element on screen: its layout (CG_DrawHudElemText), then the label and the value text, its material
// or its clock; an element at sort -777 ([0x0083ebb4]) also turns the loading icon while the game is not paused
void CG_DrawHudElem(uint32_t elem) {
    GuestArray<uint8_t, 0x2040> frame({});  // the layout (0x40 bytes), then the text buffer (0x2000)
    const uint32_t layout = frame.addr(), buffer = frame.addr() + 0x40;
    CG_DrawHudElemText(layout, elem, buffer, 0x2000);
    const auto aligned_text = [&](uint32_t text) {  // CG_DrawHudElemAlignedText(eax layout, text, elem)
        CallRegs(kAlignedText, {{&X86Context::eax, layout}, {&X86Context::esi, elem}, {&X86Context::ebx, elem}},
                 {text, elem});
    };
    const uint32_t label = at<uint32_t>(layout, 0x10);
    if (at<char>(label, 0)) {
        aligned_text(label);
        at<float>(layout, 0x00) = at<float>(layout, 0x00) + at<float>(layout, 0x14);
    }
    switch (at<int32_t>(elem, 0)) {
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
    case 7:
        if (at<char>(at<uint32_t>(layout, 0x18), 0)) aligned_text(at<uint32_t>(layout, 0x18));
        break;
    case 3:  // CG_DrawHudElemMaterial(esi elem, ebx layout)
        CallRegs(kDrawMaterial, {{&X86Context::esi, elem}, {&X86Context::ebx, layout}}, {});
        break;
    case 8:
    case 9: CG_DrawHudElemClock(elem, layout); break;
    default: break;
    }
    const uint32_t paused = Call(kCvarGet, {0x0082CA00, 0x0082E098, 0});  // "cl_paused", "0"
    if (at<float>(elem, 0x6C) == g(0x0083EBB4) && !at<uint32_t>(paused, 0x20)) Call(kLoadingIcon, {0});
}

void CG_FillRect(uint32_t color, float x, float y, float w, float h);  // cgame.cpp

// a bar filled to fraction (flags: 4 vertical, 1 filled from the far end, 2 centred; 0x10 a background in back_color,
// or white at 0.25 without one, with the bar inset by 2, or 6 / 12 with 0x20, not at all with 0x40; 0x100 the fill
// blended towards full_color by fraction; without 8 every alpha times the HUD alpha 0x0094b5d8)
void CG_DrawBar(float x, float y, float w, float h, uint32_t color, float fraction, uint32_t flags, uint32_t back_color,
                uint32_t full_color) {
    const float one = g(0x0083EB20);
    float back[4] = {one, one, one, g(0x0083EC24)};
    float fill[4] = {at<float>(color, 0), at<float>(color, 4), at<float>(color, 8), at<float>(color, 12)};
    const bool has_back = flags & 0x10;
    if (has_back && back_color) {
        for (uint32_t i = 0; i < 4; i++) back[i] = at<float>(back_color, i * 4);
    }
    if (!(flags & 8)) {
        const float alpha = g(0x0094B5D8);
        fill[3] = alpha * fill[3];
        if (full_color) at<float>(full_color, 12) = at<float>(full_color, 12) * alpha;
        back[3] = g(0x0094B5D8) * back[3];
    }
    const bool blended = flags & 0x100;
    float blend[4] = {};
    if (blended) {
        const float rest = one - fraction;
        for (uint32_t i = 0; i < 4; i++) {
            const float to = at<float>(full_color, i * 4) * fraction;  // two steps, as the game rounds them
            const float from = rest * fill[i];
            blend[i] = to + from;
        }
    }
    if (has_back) {
        GuestArray<float, 4> b({back[0], back[1], back[2], back[3]});
        CG_FillRect(b.addr(), x, y, w, h);
        if (!(flags & 0x40)) {
            if (flags & 0x20) {
                y = y + g(0x0083ECD0);
                h = h - g(0x0083ECCC);
            } else {
                x = x + g(0x0083EBA8);
                y = y + g(0x0083EBA8);
                w = w - g(0x0083100C);
                h = h - g(0x0083100C);
            }
        }
    }
    const float* c = blended ? blend : fill;
    GuestArray<float, 4> bar({c[0], c[1], c[2], c[3]});
    if (flags & 4) {
        if (flags & 1) {
            const float empty = (one - fraction) * h;
            y = empty + y;
        } else if (flags & 2) {
            const float empty = (one - fraction) * h * g(0x0083EB24);
            y = empty + y;
        }
        CG_FillRect(bar.addr(), x, y, w, h * fraction);
    } else {
        if (flags & 1) {
            const float empty = (one - fraction) * w;
            x = empty + x;
        } else if (flags & 2) {
            const float empty = (one - fraction) * w * g(0x0083EB24);
            x = empty + x;
        }
        CG_FillRect(bar.addr(), x, y, w * fraction, h);
    }
}

// HUD notices: the timed message configstring (0x00975810, green, fading with its timer 0x0095f65c / 3) unless
// letterboxed, "Quad Speed" while 0x0095bd54 > 190, and "INGAME_CHECKPOINT_REACHED" (localized) while the checkpoint
// timer (+0x34c of 0x0095f4e0) runs; the timers count down by the frame time 0x008ddaa0.
void CG_DrawCheckpointReached() {
    const uint32_t letterbox = Call(kCvarGet, {0x00835390, 0x0082e098, 0});
    const float one = g(0x0083eb20);
    float& message_time = title_global<float>(0x0095f65c);
    const float t = message_time;
    if (t > 0.0f && !at<uint32_t>(letterbox, 0x20)) {
        const float color[4] = {0.0f, one, 0.0f, t / g(0x0083ec9c)};
        message_time = t - g(0x008ddaa0);
        const uint32_t string = title_global<uint32_t>(0x00975810);
        DrawText(30.0f, 314.0f, color, string ? string + 6 : 0);
    }
    if (title_global<int32_t>(0x0095bd54) > 0xbe) {
        const float white[4] = {one, one, one, one};
        DrawText(500.0f, 64.0f, white, 0x00839ab8);
    }
    const uint32_t game = title_global<uint32_t>(0x0095f4e0);
    float& checkpoint = at<float>(game, 0x34c);
    if (checkpoint > 0.0f) {
        const float color[4] = {one, one, 0.0f, checkpoint / g(0x0083ece8)};
        checkpoint = checkpoint - g(0x008ddaa0);
        uint32_t text = 0x00839a9c;
        const uint32_t zone = title_global<uint32_t>(0x0095f5d8);
        const uint32_t key = CallEax(kLocHashKey, text, {});
        const uint32_t entry = CallEax(kZoneFindByHash, zone, {key});
        if (entry) {
            text = at<uint32_t>(entry, 8);
            if (!text) text = 0x008379b4;
        }
        DrawText(50.0f, 64.0f, color, text);
    }
}

DECOMP_FUNC(0027BD90) {
    decomp::CG_DrawCheckpointReached();
    decomp::ReturnCdecl(ctx);
}

// x, y, w, h, colour, fraction on the stack; flags in ebx, background colour in ecx, full colour in edx
DECOMP_FUNC(00279900) {
    using namespace decomp;
    CG_DrawBar(ArgF(ctx, 0), ArgF(ctx, 1), ArgF(ctx, 2), ArgF(ctx, 3), Arg(ctx, 4), ArgF(ctx, 5), ctx.ebx, ctx.ecx,
               ctx.edx);
    ReturnCdecl(ctx);
}

DECOMP_FUNC(002778E0) {
    ctx.eax = decomp::HudElem_FormatTimer(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00277850) {
    ctx.eax = decomp::HudElem_FormatTenthsTimer(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the element in eax, its layout in esi; the size in xmm0
DECOMP_FUNC(00279750) {
    ctx.xmm[0].f[0] = decomp::HudElem_GetWidth(ctx.eax, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002796A0) {
    ctx.xmm[0].f[0] = decomp::HudElem_GetHeight(ctx.eax, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the layout in eax, the element in ebx; the label buffer and its size on the stack
DECOMP_FUNC(0027F460) {
    decomp::CG_DrawHudElemText(ctx.eax, ctx.ebx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the element in ecx
DECOMP_FUNC(002820F0) {
    decomp::CG_DrawHudElem(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the element in eax, its layout in ebx
DECOMP_FUNC(0027F1F0) {
    decomp::CG_DrawHudElemClock(ctx.eax, ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// the n-th command word copied into the argument buffer 0x98b958 (255 bytes, terminated), as CG_Argv inlined does
void ArgvToBuffer(uint32_t n) {
    const uint32_t word =
        title_global<uint32_t>(0x00934248) > n ? title_global<uint32_t>(0x0092DF90 + n * 4) : 0x0082DFEB;
    Call(0x001EED80, {0x0098B958, word, 0xFF});  // strncpy
    title_global<uint8_t>(0x0098BA57) = 0;
}

// "+scores" released: the scores (0x973a78) hidden, the time noted (0x973a7c)
void CG_ScoresUp_f() {
    if (title_global<uint32_t>(0x00973A78) == 0) return;
    title_global<uint32_t>(0x00973A78) = 0;
    title_global<uint32_t>(0x00973A7C) = title_global<uint32_t>(kTime);
}

// "+scores" pressed: the scores shown, with the time, when the cvar 0x835390 is 0 or 0x93fcd8's +0x20 is set
void CG_ScoresDown_f() {
    const uint32_t cvar = Call(0x0029C2D0, {0x00835390, 0x0082E098, 0});  // Cvar_Get
    if (!(at<float>(cvar, 0x1C) == g(0x0083EAFC)) && at<uint32_t>(title_global<uint32_t>(0x0093FCD8), 0x20) == 0)
        return;
    if (title_global<uint32_t>(0x00973A78) != 0) return;
    title_global<uint32_t>(0x00973A78) = 1;
    title_global<uint32_t>(0x00973A7C) = title_global<uint32_t>(kTime);
}

// "viewpos": the view origin (0x972bb0) and yaw (0x972bf4) printed as whole numbers
void CG_Viewpos_f() {
    Call(kPrintf, {0x00839C0C, uint32_t(sse_cvtt(g(0x00972BB0))), uint32_t(sse_cvtt(g(0x00972BB4))),
                   uint32_t(sse_cvtt(g(0x00972BB8))), uint32_t(sse_cvtt(g(0x00972BF4)))});
}

// CG_Argv: the n-th word of the command line (or "") copied into 0x98b958 (255 bytes, terminated)
uint32_t CG_Argv(uint32_t n) {
    const uint32_t word =
        n >= title_global<uint32_t>(0x00934248) ? 0x0082DFEB : title_global<uint32_t>(0x0092DF90 + n * 4);
    Call(0x001EED80, {0x0098B958, word, 0xFF});  // strncpy
    title_global<uint8_t>(0x0098BA57) = 0;
    return 0x0098B958;
}

// the assets of config strings 0x2d4..0x3d3 precached
void CG_PrecacheConfigStringAssets() {
    StackDepth push_esi(4);
    for (uint32_t slot = 0x00961208; slot < 0x00961604; slot += 4) PrecacheAsset(ConfigStringAt(slot));
}

// Cvar_Update for every vmCvar of cgameCvarTable (0x8d9d60, 0x89 entries of 16 bytes)
void CG_UpdateCvars() {
    StackDepth pushes(12);
    for (uint32_t i = 0; i < 0x89; i++) {
        const uint32_t vm_cvar = title_global<uint32_t>(0x008D9D60 + i * 0x10);
        if (vm_cvar != 0) CallReg(&X86Context::ebx, vm_cvar, kCvarUpdate, {});
    }
}

// the client game's console commands (the table at 0x82f420: name, function) and five more names with no function
// registered (Cmd_AddCommand)
void CG_InitConsoleCommands() {
    if (title_global<uint32_t>(0x0082F420) != 0) {
        StackDepth push_esi(4);
        for (uint32_t e = 0x0082F420; title_global<uint32_t>(e) != 0; e += 8)
            Call(0x002BA5C0, {title_global<uint32_t>(e), 0});
    }
    const uint32_t names[] = {0x00839AF4, 0x00839AE8, 0x00839AD8, 0x00839ACC, 0x00839AC4};
    for (uint32_t i = 0; i < 5; i++) {
        StackDepth earlier_arguments(i * 8);  // popped only at the end
        Call(0x002BA5C0, {names[i], 0});
    }
}

// CG_ConsoleCommand: the command word (or "") into the argument buffer and the table's function of that name run;
// whether there was one
uint32_t CG_ConsoleCommand() {
    StackDepth pushes(8);  // esi, edi
    ArgvToBuffer(0);
    for (uint32_t e = 0x0082F420, i = 0; title_global<uint32_t>(e) != 0; e += 8, i++) {
        const uint32_t name = title_global<uint32_t>(e);
        if (Call(0x000441C0, {0x0098B958, name, 0x1869F}) == 0) {  // Q_stricmpn
            CallRegs(title_global<uint32_t>(0x0082F424 + i * 8), {{&X86Context::esi, e}, {&X86Context::edi, i}}, {});
            return 1;
        }
    }
    return 0;
}

// "fade r g b a seconds": a screen fade (target 0x9730b8, start 0x9730c0, duration 0x9730c4) to alpha a / 255
// (0x83eb30) over the seconds; with no duration the current alpha (0x9730bc) is set at once. The colour is read and
// dropped.
void CG_Fade_f() {
    if (title_global<int32_t>(0x00934248) < 6) return;
    StackDepth pushes(8);  // ebx, esi
    int32_t alpha = 0, seconds = 0;
    for (uint32_t n = 1; n <= 5; n++) {
        ArgvToBuffer(n);
        StackDepth strncpy_arguments(12);  // still pushed for atoi
        const int32_t v = int32_t(Call(0x001EEB81, {0x0098B958}));  // atoi
        if (n == 4) alpha = v;
        if (n == 5) seconds = v;
    }
    const int32_t duration = Wrap(uint32_t(seconds) * 1000);
    const uint32_t time = title_global<uint32_t>(kTime);
    float target = float(alpha);
    target = target * g(0x0083EB30);
    title_global<int32_t>(0x009730C4) = duration;
    title_global<float>(0x009730B8) = target;
    title_global<uint32_t>(0x009730C0) = time;
    if (Wrap(uint32_t(duration) + time) <= int32_t(time)) title_global<float>(0x009730BC) = target;
}

// the items named in config string 8 (a hex digit per four items, item 1 first) registered once each: the world model
// (cg_items 0x949a98) and, for a weapon, the weapon. The string is copied to the game's local first.
void CG_RegisterItems() {
    const uint32_t entry = t_ctx->esp;
    const uint32_t local = entry - 0x104;
    for (uint32_t from = ConfigStringAt(kConfigStrings + 8 * 4), to = local;; from++, to++) {
        const uint8_t c = at<uint8_t>(from, 0);
        at<uint8_t>(to, 0) = c;
        if (c == 0) break;
    }
    StackDepth frame_depth(0x110);  // local, ebx, esi, edi
    for (uint32_t i = 1, item = 0x0096BD10 + 0x34; item + 0x24 < 0x0096D8D4; i++, item += 0x34) {
        int32_t digit = int8_t(at<uint8_t>(local, i >> 2));
        digit = digit <= 0x39 ? digit - 0x30 : digit - 0x57;
        if (!(digit & (1 << (i & 3)))) continue;
        const uint32_t info = 0x00949A98 + i * 8;
        if (at<uint8_t>(info, 0) != 0) continue;
        at<uint32_t>(info, 0) = 0;
        at<uint32_t>(info, 4) = CallRegs(0x0023EC30,  // R_RegisterModel(edx name)
                                         {{&X86Context::edx, at<uint32_t>(item, 0x14)}, {&X86Context::ebx, i},
                                          {&X86Context::esi, item + 0x24}, {&X86Context::edi, info}},
                                         {});
        if (at<uint32_t>(item, 0x24) == 1)
            CallRegs(0x002832B0, {{&X86Context::ebx, i}, {&X86Context::esi, item + 0x24}, {&X86Context::edi, info}},
                     {at<uint32_t>(item, 0x28)});  // CG_RegisterWeapon
        at<uint8_t>(info, 0) = 1;
    }
}

// the hashes of the server commands' names (0x94c500, 21 of them)
void CG_InitServerCommandHashes() {
    static constexpr uint32_t names[21] = {0x00838C58, 0x00838C50, 0x00838C4C, 0x008352E8, 0x00838C44, 0x008325C0,
                                           0x008325BC, 0x00838C34, 0x00838C24, 0x00838C14, 0x00838C00, 0x008352D8,
                                           0x00838BF4, 0x00838BEC, 0x00838BE4, 0x00838BD8, 0x00838BCC, 0x00838BC8,
                                           0x00838BC4, 0x00838BB8, 0x00831D88};
    for (uint32_t i = 0; i < 21; i++) title_global<uint32_t>(0x0094C500 + i * 4) = 0;
    StackDepth push_edi(4);
    for (uint32_t i = 0; i < 21; i++)  // Com_HashKey
        title_global<uint32_t>(0x0094C500 + i * 4) = CallReg(&X86Context::edx, names[i], 0x00292FE0, {});
}

// a localized string: the string table's text for a reference (the localization cvar 0x929b4c on, two characters or
// more); a reference with none is copied into 0x98bd20 between the missing-text markers (0x833404.., 0x8333fc..) when
// 0x949984 is set, with a warning naming it when 0x9491a4 is set, or as it is
uint32_t CG_TranslateString(uint32_t text, uint32_t context) {
    StackDepth push_esi(4);
    uint32_t r = text;
    const uint32_t loc = title_global<uint32_t>(0x00929B4C);
    if (loc != 0 && at<uint32_t>(loc, 0x20) != 0 && at<uint8_t>(text, 0) != 0 && at<uint8_t>(text, 1) != 0)
        r = CallRegs(0x0029D5F0, {{&X86Context::esi, text}, {&X86Context::eax, (loc & ~0xFFu) | at<uint8_t>(text, 1)},
                                  {&X86Context::ecx, at<uint32_t>(loc, 0x20)}},
                     {});  // SEH_StringEd_GetString
    if (r != 0) return r;
    constexpr uint32_t out = 0x0098BD20;
    if (title_global<uint32_t>(0x00949984) == 0) {
        for (uint32_t i = 0;; i++) {
            const uint8_t c = at<uint8_t>(text, i);
            at<uint8_t>(out, i) = c;
            if (c == 0) break;
        }
        return out;
    }
    if (title_global<uint32_t>(0x009491A4) != 0) Call(0x002938F0, {7, 0x00838D04, context, text});  // a warning
    for (uint32_t i = 0; i < 16; i += 4) title_global<uint32_t>(out + i) = title_global<uint32_t>(0x00833404 + i);
    title_global<uint8_t>(out + 16) = title_global<uint8_t>(0x00833414);
    uint32_t end = out;
    while (at<uint8_t>(end, 0) != 0) end++;
    uint32_t len = 0;
    while (at<uint8_t>(text, len) != 0) len++;
    for (uint32_t i = 0; i <= len; i++) at<uint8_t>(end, i) = at<uint8_t>(text, i);
    end = out;
    while (at<uint8_t>(end, 0) != 0) end++;
    at<uint32_t>(end, 0) = title_global<uint32_t>(0x008333FC);
    at<uint16_t>(end, 4) = title_global<uint16_t>(0x00833400);
    return out;
}

// the graphics of a level: the renderer's world and shaders, seven models (0x975c4c..0x975c64), the items (cg_items
// 0x949a98 and 0x975fa8 cleared first) and the models named in config strings 0x21.. until an empty one (0x975948),
// with the loading screen updated (0x2f1e60) between the steps
void CG_RegisterGraphics() {
    const uint32_t entry = t_ctx->esp;
    StackDepth pushes(12);  // ecx (the local), esi, edi
    Call(0x0023B800, {});
    Call(0x0023B6D0, {});
    Call(0x00094170, {});
    Call(0x00236AA0, {});
    Call(0x002F1E60, {});
    static constexpr uint32_t models[7][2] = {{0x00838DAC, 0x00975C4C}, {0x00838D9C, 0x00975C58},
                                              {0x00838D80, 0x00975C5C}, {0x00838D64, 0x00975C60},
                                              {0x00838D4C, 0x00975C64}, {0x00838D3C, 0x00975C50},
                                              {0x00838D30, 0x00975C54}};
    for (const auto& m : models)
        title_global<uint32_t>(m[1]) = CallReg(&X86Context::edx, m[0], 0x0023EC30, {});  // R_RegisterModel
    Call(0x002F1E60, {});
    for (uint32_t i = 0; i < 0x200; i++) title_global<uint32_t>(0x00949A98 + i * 4) = 0;
    for (uint32_t i = 0; i < 0x119C; i++) title_global<uint32_t>(0x00975FA8 + i * 4) = 0;
    CallRegs(0x002F1E60, {{&X86Context::eax, 0}, {&X86Context::ecx, 0}, {&X86Context::edi, 0x00975FA8 + 0x119C * 4}},
             {});
    Call(0x00286290, {});  // CG_RegisterItems
    Call(0x002F1E60, {});
    Call(0x002F1E60, {});
    const uint32_t local = entry - 4;
    for (uint32_t index = 0x21; index < 0xA0; index++) {
        const uint32_t text = ConfigStringAt(kConfigStrings + index * 4);
        if (at<uint8_t>(text, 0) == 0) break;
        CallRegs(0x00241F40,
                 {{&X86Context::eax, text}, {&X86Context::ecx, local},
                  {&X86Context::edx, title_global<uint32_t>(0x0095F6AC)}, {&X86Context::esi, index},
                  {&X86Context::edi, (index - 0x21) * 4}},
                 {title_global<uint32_t>(0x0095F6AC), local, at<uint32_t>(title_global<uint32_t>(0x0095F638), 0x34)});
        title_global<uint32_t>(0x00975948 + (index - 0x21) * 4) = title_global<uint32_t>(local);
    }
    Call(0x002F1E60, {});
}

// the client game's state cleared for a new level (flag in eax: a full restart, with 0x95f5a0's 2 cleared and
// 0x2cdf00 run): cg (0x971a80, 0x2010 bytes) zeroed, the local entities and the config strings 0x10..0x1f set up,
// config strings 9 and 11 parsed, a handle (0x9600f4) checked, the cvar 0x948388 set to "" and updated, and the
// pending entity numbers (0x972aec, 0x972af4) reset
void CG_ClearState(uint32_t flag) {
    const uint32_t entry = t_ctx->esp;
    StackDepth pushes(16);  // ecx (the local), ebx, esi, edi
    CallReg(&X86Context::esi, flag, 0x002774A0, {});  // CG_InitServerCommandHashes
    if (flag != 0) {
        if (title_global<uint32_t>(0x0095F5A0) == 2) title_global<uint32_t>(0x0095F5A0) = 0;
        CallReg(&X86Context::esi, flag, 0x002CDF00, {});
    }
    for (uint32_t i = 0; i < 0x804; i++) title_global<uint32_t>(0x00971A80 + i * 4) = 0;
    title_global<uint32_t>(0x00971AA4) = flag;
    title_global<uint32_t>(0x00973A68) = 0;
    title_global<uint32_t>(0x00973A6C) = 0;
    CallRegs(0x00275A30, {{&X86Context::eax, 0}, {&X86Context::ecx, 0}, {&X86Context::esi, flag},
                          {&X86Context::edi, 0x00971A80 + 0x804 * 4}},
             {});  // CG_InitLocalEntities
    for (uint32_t i = 0x10; i < 0x20; i++)
        CallRegs(0x0027ADE0, {{&X86Context::eax, i}, {&X86Context::esi, i}}, {});
    {
        const float v = Atof(ConfigStringAt(kConfigStrings + 9 * 4));
        title_global<float>(entry - 4) = v;
        StackDepth atof_argument(4);
        Call(title_global<uint32_t>(0x00928520), {Bits(v)});
    }
    title_global<float>(0x009730A4) = Atof(ConfigStringAt(kConfigStrings + 11 * 4));
    const uint32_t handle = title_global<uint32_t>(0x009600F4);
    const uint32_t slot = handle & 0xFFF;
    if (!(slot < 0x200 && (handle >> 12) == title_global<uint32_t>(0x00962864 + slot * 8) &&
          title_global<uint32_t>(0x00962860 + slot * 8) != 0)) {
        CallRegs(0x002C8D60, {{&X86Context::eax, slot}, {&X86Context::ebx, title_global<uint32_t>(0x0095F4C4)}}, {});
        Call(0x002C8C20, {title_global<uint32_t>(0x0095F4C4)});  // pops its argument
    }
    const uint32_t info = ConfigStringAt(kConfigStrings + 3 * 4);
    CallRegs(kInfoValueForKey, {{&X86Context::ecx, info}, {&X86Context::edi, 0x00838D2C}, {&X86Context::esi, info}},
             {});
    const uint32_t text = CallRegs(
        kInfoValueForKey, {{&X86Context::ecx, info}, {&X86Context::edi, 0x00838D28}, {&X86Context::esi, info}}, {});
    {
        StackDepth atoi_argument(4);  // popped with Cvar_Set2's
        at<uint32_t>(t_ctx->esp, 0) = text;
        CallRegs(0x001EEB81, {{&X86Context::esi, info}, {&X86Context::edi, 0x00838D28}}, {});  // atoi, dropped
        const uint32_t cvar = title_global<uint32_t>(0x00940A10 + title_global<uint32_t>(0x00948388) * 0x2C);
        Call(0x0029C030, {cvar, 0x0082E098, 1});  // Cvar_Set2(name, "", force)
    }
    CallReg(&X86Context::ebx, 0x00948388, kCvarUpdate, {});
    title_global<int32_t>(0x00972AF4) = -1;
    title_global<int32_t>(0x00972AEC) = -1;
    title_global<uint32_t>(0x00972C40) = 1;
}

// the save game: for each client (1..0x95f4d4, records of 0xc4 bytes from 0x9760ec) its byte at +4 and dword at +0,
// then 0x972f00 (0x60 bytes) and 0x97300c (0x90 bytes), through the save writer (0x2a84e0: edx the interface
// 0x95f50c; 0x14, data, size)
void CG_WriteSaveState() {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    constexpr uint32_t kSaveWrite = 0x002A84E0;
    title_global<uint32_t>(entry - 4) = ctx.edi;
    StackDepth push_edi(4);
    if (title_global<int32_t>(0x0095F4D4) >= 1) {
        title_global<uint32_t>(entry - 8) = ctx.esi;
        StackDepth push_esi(4);
        uint32_t record = 0x009760EC;
        for (uint32_t i = 1; int32_t(i) <= title_global<int32_t>(0x0095F4D4); i++, record += 0xC4) {
            CallRegs(kSaveWrite, {{&X86Context::eax, record + 4}, {&X86Context::edx, title_global<uint32_t>(0x0095F50C)},
                                  {&X86Context::esi, record}, {&X86Context::edi, i}},
                     {0x14, record + 4, 1});
            StackDepth first_arguments(12);  // both calls' arguments are popped together
            CallRegs(kSaveWrite, {{&X86Context::edx, title_global<uint32_t>(0x0095F50C)}, {&X86Context::esi, record},
                                  {&X86Context::edi, i}},
                     {0x14, record, 4});
        }
    }
    CallReg(&X86Context::edx, title_global<uint32_t>(0x0095F50C), kSaveWrite, {0x14, 0x00972F00, 0x60});
    StackDepth first_arguments(12);
    CallReg(&X86Context::edx, title_global<uint32_t>(0x0095F50C), kSaveWrite, {0x14, 0x0097300C, 0x90});
}

// a config string changed (index in eax): the parts of the client game that read it updated
void CG_ConfigStringModified(int32_t index) {
    const uint32_t entry = t_ctx->esp;
    StackDepth frame(0x94);  // 0x90 of locals, esi
    const uint32_t text = index >= 0 && index < 0x400 ? ConfigStringAt(kConfigStrings + uint32_t(index) * 4) : 0;
    const uint32_t i = uint32_t(index);
    const auto call = [&](uint32_t fn, uint32_t eax) { CallRegs(fn, {{&X86Context::eax, eax}, {&X86Context::esi, i}}, {}); };
    if (index == 8) return call(0x00286290, text);  // CG_RegisterItems
    if (index == 3) return call(0x0027AF30, text);  // CG_ParseInfoValueT
    if (index == 0) return call(0x0027ADA0, text);  // CG_ParseServerinfo
    if (index == 9) return call(0x0027AD70, text);  // CG_ParseConfigStringFloat9
    if (index >= 0x20 && index < 0xA0) {
        const uint32_t local = entry - 0x90;
        const uint32_t r = CallRegs(0x00243FB0,
                                    {{&X86Context::eax, text},
                                     {&X86Context::ecx, at<uint32_t>(title_global<uint32_t>(0x0095F638), 0x34)},
                                     {&X86Context::edx, local}, {&X86Context::esi, i}},
                                    {local, text, at<uint32_t>(title_global<uint32_t>(0x0095F638), 0x34), 7});
        title_global<uint32_t>(0x009758C4 + i * 4) = at<uint32_t>(r, 0);
        return;
    }
    if (index >= 0xE0 && index < 0x130) return;
    if (index >= 0x230 && index < 0x232) {
        if (at<uint8_t>(text, 0) == 0) return;
        const uint32_t r = CallRegs(0x0027C8F0, {{&X86Context::eax, text}, {&X86Context::esi, i}}, {});
        if (r == 0) return;
        CallRegs(0x002770F0, {{&X86Context::eax, r}, {&X86Context::esi, 0x00975B44 + (i - 0x230) * 0x7C}}, {});
        return;
    }
    if (index >= 0x10 && index < 0x20) return call(0x0027ADE0, i);
    if (index >= 0x272 && index < 0x273) return;
    if (index >= 0x2D3 && index < 0x3D3) return call(0x0027AD40, i);  // CG_PrecacheConfigStringAsset
    if (index == 0xB) return call(0x0027ABB0, text);                  // CG_ParseConfigStringFloat11
    if (index != 0xC) return;
    // config string 12 copied to the local at entry-0x80 and read as four numbers (dropped)
    const uint32_t buffer = entry - 0x80;
    for (uint32_t from = ConfigStringAt(kConfigStrings + 12 * 4), to = buffer;; from++, to++) {
        const uint8_t c = at<uint8_t>(from, 0);
        at<uint8_t>(to, 0) = c;
        if (c == 0) break;
    }
    CallRegs(0x001F07E1,
             {{&X86Context::eax, entry - 0x88}, {&X86Context::ecx, entry - 0x8C}, {&X86Context::edx, buffer},
              {&X86Context::esi, i}},
             {buffer, 0x00838C64, entry - 0x8C, entry - 0x88, entry - 0x84, entry - 0x90});  // sscanf
}

// vmMain: the client game's entry from the engine, a command and up to six arguments
int32_t CG_vmMain(const X86Context& caller) {
    uint32_t args[7];
    for (uint32_t n = 0; n < 7; n++) args[n] = Arg(caller, n);
    const uint32_t cmd = args[0];
    const auto arg = [&](uint32_t n) { return args[n]; };
    StackDepth push_esi(4);
    const auto call = [&](uint32_t fn, uint32_t eax) { CallRegs(fn, {{&X86Context::eax, eax}, {&X86Context::esi, 0}}, {}); };
    switch (cmd) {
    case 0: call(0x0028B7C0, cmd); return 0;  // CG_Init
    case 1: call(0x0027CC30, cmd); return 0;  // CG_Shutdown
    case 2: return int32_t(CallRegs(0x00279DD0, {{&X86Context::eax, cmd}, {&X86Context::esi, 0}}, {}));  // CG_ConsoleCommand
    case 3:  // CG_DrawActiveFrame
        CallRegs(0x0028B340, {{&X86Context::eax, arg(2)}, {&X86Context::ecx, arg(1)}, {&X86Context::edx, arg(4)},
                              {&X86Context::esi, 0}},
                 {arg(4), arg(5), arg(6)});
        return 0;
    case 8: return title_global<uint32_t>(0x00975944 + arg(1) * 4) != 0 ? 1 : 0;
    case 9:
        CallRegs(0x0027F8E0, {{&X86Context::eax, arg(2)}, {&X86Context::ecx, arg(1)}, {&X86Context::edx, arg(3)},
                              {&X86Context::esi, 0}},
                 {arg(1), arg(2), arg(3)});
        return 0;
    case 11: {
        X86Context& ctx = *t_ctx;
        const float scale = float(int32_t(arg(4)));
        ctx.xmm[0].f[0] = at<float>(arg(1), 0);
        ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
        StackDepth slot(4);  // push ecx, then the scale stored over it
        title_global<float>(ctx.esp) = scale;
        CallRegs(0x0027FE10, {{&X86Context::eax, arg(3)}, {&X86Context::ecx, arg(1)}, {&X86Context::edx, arg(2)},
                              {&X86Context::esi, 0}},
                 {arg(2)});
        return 0;
    }
    case 12: return 1;
    case 13: call(0x00276B90, cmd); return 0;  // CG_SaveViewModelAnimTrees
    case 14: call(0x00285DA0, cmd); return 0;
    case 15: call(0x00278CB0, cmd); return 0;  // CG_CopySaveState
    case 16: call(0x00276B10, cmd); return 0;  // CG_WriteSaveState
    case 17:
    case 18: return 0;
    case 19:
        at<float>(arg(1), 0) = g(0x00972BB0);
        at<float>(arg(1), 4) = g(0x00972BB4);
        at<float>(arg(1), 8) = g(0x00972BB8);
        return 0;
    case 20: call(0x0027CAD0, 1); return 0;          // CG_ClearState(1)
    case 21: call(0x002867A0, arg(1)); return 0;     // CG_ConfigStringModified
    case 22:
        title_global<uint32_t>(kTime) = arg(1);
        title_global<uint32_t>(0x00972540) = arg(1);
        return 0;
    case 4: case 5: case 7: case 23: case 24: return 0;
    default:
        Call(0x00277630, {0x00838DBC, cmd});  // CG_Error: "vmMain: unknown command %i"
        return -1;
    }
}

// a server command (its words in the command buffer): "cs" a config string changed, game and bold game messages,
// "print", "snd_fade", "scr_fade", "cp", "object_update"/"object_complete", the dead and victory screens,
// "clientLevelShot", "saveshot", "mu_play"/"mu_stop"; others but "ls" and the popups reported as unknown. Its result
// is the eax of a function it jumps to in place of returning, else none
std::optional<uint32_t> CG_ServerCommand() {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    constexpr uint32_t kArgv = 0x002794B0, kAtoi = 0x001EEB81, kGameMessage = 0x002D03C0;
    const auto hash = [](uint32_t slot) { return title_global<uint32_t>(slot); };
    std::optional<StackDepth> push_ecx(std::in_place, 4);
    ArgvToBuffer(0);
    if (title_global<uint8_t>(0x0098B958) == 0) return std::nullopt;
    std::optional<StackDepth> push_edi(std::in_place, 4);
    const uint32_t h = CallReg(&X86Context::edx, 0x0098B958, 0x00292FE0, {});  // Com_HashKey
    if (h == hash(0x0094C50C)) {  // "cs": CG_ConfigStringModified(atoi(argv 1))
        push_edi.reset();
        push_ecx.reset();
        ArgvToBuffer(1);
        int32_t index;
        {
            StackDepth strncpy_arguments(12);
            index = int32_t(Call(kAtoi, {0x0098B958}));
        }
        return TailJump(entry, 0x002867A0, {{&X86Context::eax, uint32_t(index)}});
    }
    if (h == hash(0x0094C518)) {  // "gmb"
        Call(kGameMessage, {CallEax(kArgv, 1, {}), 0x00838BA4, 0});
        return std::nullopt;
    }
    if (h == hash(0x0094C510)) {  // "print"
        const uint32_t text = Call(kGameMessage, {CallEax(kArgv, 1, {}), 0x00838B94, 0});
        StackDepth first_arguments(12);
        Call(kPrintf, {0x008325CC, text});
        return std::nullopt;
    }
    if (h == hash(0x0094C53C)) {  // "snd_fade"
        const float v = Atof(CallEax(kArgv, 1, {}));
        title_global<float>(entry - 4) = v;
        StackDepth atof_argument(4);
        Call(0x000C5390, {Bits(v)});
        return std::nullopt;
    }
    StackDepth push_esi(4);
    if (h == hash(0x0094C540)) {  // "scr_fade": CG_SetFade(eax argv 3, ecx argv 2, argv 1 * 255)
        const int32_t a3 = int32_t(Call(kAtoi, {CallEax(kArgv, 3, {})}));
        StackDepth a3_argument(4);
        const int32_t a2 = int32_t(CallRegs(kAtoi, {{&X86Context::esi, uint32_t(a3)}}, {CallEax(kArgv, 2, {})}));
        StackDepth a2_argument(4);
        const uint32_t a1 = CallRegs(kArgv, {{&X86Context::eax, 1}, {&X86Context::esi, uint32_t(a3)}, {&X86Context::edi, uint32_t(a2)}}, {});
        CallRegs(kAtof, {{&X86Context::esi, uint32_t(a3)}, {&X86Context::edi, uint32_t(a2)}}, {a1});
        StackDepth a1_argument(4);
        X87_ST(0) = X87(X87_ST(0) * double(g(0x0083EB8C)));
        const uint32_t alpha = CallRegs(0x001F0BF4, {{&X86Context::esi, uint32_t(a3)}, {&X86Context::edi, uint32_t(a2)}}, {});  // _ftol
        CallRegs(0x002765B0, {{&X86Context::eax, uint32_t(a3)}, {&X86Context::ecx, uint32_t(a2)}, {&X86Context::esi, uint32_t(a3)},
                              {&X86Context::edi, uint32_t(a2)}},
                 {alpha});
        return std::nullopt;
    }
    if (h == hash(0x0094C508)) {  // "cp": a centre print
        CallRegs(0x002800A0, {{&X86Context::eax, 0}}, {CallEax(kArgv, 1, {}), 0x43B40000, 8});
        return std::nullopt;
    }
    if (h == hash(0x0094C514)) {  // "gm"
        Call(kGameMessage, {CallEax(kArgv, 1, {}), 0x00838B84, 0});
        return std::nullopt;
    }
    if (h == hash(0x0094C51C) || h == hash(0x0094C520)) {  // "object_update", "object_complete"
        const uint32_t text = Call(kGameMessage, {CallEax(kArgv, 1, {}), 0x00838B84, 0});
        CallReg(&X86Context::esi, text, 0x002775F0, {});
        return std::nullopt;
    }
    if (h == hash(0x0094C524) || h == hash(0x0094C528)) {  // "opendeadscreen", "openvictoryscreen"
        return TailJump(entry, 0x000C53B0, {});
    }
    if (h == hash(0x0094C52C)) {  // "clientLevelShot"
        title_global<uint32_t>(0x00971A88) = 1;
        return std::nullopt;
    }
    if (h == hash(0x0094C530)) {  // "saveshot": "screenshotHigh savegame <name>"
        const uint32_t text = Call(0x002A93D0, {0x00838B68, CallEax(kArgv, 1, {})});  // va
        uint32_t length = 0;
        if (text != 0) {
            while (at<uint8_t>(text, length) != 0) length++;
            title_global<uint32_t>(entry - 4) = length;
        }
        if (text == 0 || length == 0) return TailJump(entry, 0x002C62B0, {});
        StackDepth push_ebx(4);
        CallRegs(0x002C6140, {{&X86Context::eax, text}, {&X86Context::ebx, text}, {&X86Context::ecx, length},
                              {&X86Context::esi, text + 1}},
                 {});
        return std::nullopt;
    }
    if (h == hash(0x0094C534)) {  // "mu_play" (the callee pops its argument)
        const uint32_t music = title_global<uint32_t>(0x0095F4CC);
        const uint32_t name = CallRegs(kArgv, {{&X86Context::eax, 1}, {&X86Context::esi, music}}, {});
        CallRegs(0x002CE520, {{&X86Context::eax, music}, {&X86Context::esi, music}}, {name});
        return std::nullopt;
    }
    if (h == hash(0x0094C538))  // "mu_stop", then reported as unknown unless its hash is also one of the three below
        CallReg(&X86Context::esi, title_global<uint32_t>(0x0095F4CC), 0x002C8BC0, {});
    if (h != hash(0x0094C548) && h != hash(0x0094C54C) && h != hash(0x0094C550))
        Call(kPrintf, {0x00838B44, 0x0098B958});
    return std::nullopt;
}

// the first snapshot of a level (in eax): cg.snap and the times set from it, the client entities' +0x418 cleared; when
// 0x94a974 is set, a fade in from black and the loading screen's menu closed (its kind by 0x8dce48), and for a menu
// system of kind 6 the in-game menus reset, the free sound handles' 0x2c3400 run, and a jump to 0x2d57c0 in place of
// the return (its eax is the result then)
std::optional<uint32_t> CG_SetInitialSnapshot(uint32_t snap) {
    const uint32_t entry = t_ctx->esp;
    constexpr uint32_t kCvarSet = 0x0029C030;
    const auto vcall = [](uint32_t object, uint32_t slot, uint32_t arg) {  // a thiscall through the object's table
        CallReg(&X86Context::ecx, object, at<uint32_t>(at<uint32_t>(object, 0), slot), {arg});
    };
    std::optional<StackDepth> push_ebx(std::in_place, 4);
    title_global<uint32_t>(0x00971AA8) = snap;
    title_global<uint32_t>(0x00971AA4) = 1;
    title_global<uint32_t>(0x00971A84) = at<uint32_t>(snap, 0x8C);
    const uint32_t time = at<uint32_t>(snap, 4);
    title_global<uint32_t>(kTime) = time;
    title_global<uint32_t>(0x00972540) = time;
    const uint32_t end = 0x0097D370 + title_global<uint32_t>(0x0097D36C) * 4;
    for (uint32_t p = 0x0097D370; p != end; p += 4)
        if (title_global<uint32_t>(p) != 0) at<uint32_t>(title_global<uint32_t>(p), 0x418) = 0;
    if (title_global<uint32_t>(0x0094A974) == 0) return std::nullopt;
    std::optional<StackDepth> push_esi(std::in_place, 4);
    const float one = g(0x0083EB20);
    title_global<float>(0x009730B8) = one;
    title_global<uint32_t>(0x009730C0) = title_global<uint32_t>(kTime);
    title_global<uint32_t>(0x009730C4) = 0;
    title_global<float>(0x009730BC) = one;
    Call(kCvarSet, {0x0082CA00, 0x0082E058, 1});
    const int32_t kind = title_global<int32_t>(0x008DCE48);
    title_global<uint32_t>(0x0092BDF4) = 2;
    title_global<uint8_t>(0x008D50DD) = 1;
    const uint32_t menus = at<uint32_t>(title_global<uint32_t>(0x0095F8FC), 4);
    if (kind <= 0) {
        const uint32_t m = at<uint32_t>(menus, 0x14);
        at<uint8_t>(m, 0x38) = 1;
        if (title_global<uint8_t>(0x0093FCD0) != 0) vcall(m, 0x60, 0);
        vcall(at<uint32_t>(m, 0x58), 0x6C, 0x0082BCD4);
    } else {
        // 2.0 pushed for the menu's set-up call, which pops it
        const uint32_t slot = kind <= 5 ? 0x0C : kind <= 8 ? 0x10 : 0x08;
        const uint32_t setup = kind <= 5 ? 0x003134E0 : kind <= 8 ? 0x00313240 : 0x00313790;
        const uint32_t m = at<uint32_t>(menus, slot);
        at<uint8_t>(m, 0x38) = 1;
        CallReg(&X86Context::eax, m, setup, {0x40000000});
        if (title_global<uint8_t>(0x0093FCD0) != 0) vcall(m, 0x60, 0);
        vcall(at<uint32_t>(m, kind <= 5 ? 0x124 : kind <= 8 ? 0xA8 : 0x10C), 0x6C, 0x0082BCD4);
    }
    const uint32_t system = title_global<uint32_t>(0x0095F8FC);
    if (at<uint32_t>(system, 0x0C) != 6) return std::nullopt;
    const uint32_t m = at<uint32_t>(at<uint32_t>(system, 4), 0x18);
    at<uint8_t>(m, 0x5C) = 1;
    {
        StackDepth push_edi(4);
        vcall(at<uint32_t>(at<uint32_t>(m, 4), 0), 0x34, 0x0082DFEB);
        title_global<uint32_t>(0x008D9D48) = 1;
        at<uint8_t>(m, 0x54) = 0;
        Call(kCvarSet, {0x0082CA00, 0x0082E098, 1});
        StackDepth first_arguments(12);
        CallEax(0x002AABB0, 0x0082BC74, {});
        Call(kCvarSet, {0x0082BC68, 0x0082E098, 1});
    }
    {
        StackDepth push_edi(4);
        title_global<uint8_t>(0x0095F919) = 0;
        uint32_t handle = title_global<uint32_t>(0x0095F4C4);
        for (uint32_t n = 0x200; n != 0; n--, handle += 0x30)
            if (at<uint8_t>(handle, 8) == 0)
                CallRegs(0x002C3400, {{&X86Context::esi, n}, {&X86Context::edi, handle}}, {});
        CallEax(0x002B6BA0, title_global<uint32_t>(0x0095F4C4), {});
    }
    const uint32_t flags = title_global<uint32_t>(0x0092BDF4) & ~2u;
    title_global<uint32_t>(0x0092BDF4) = flags;
    push_esi.reset();
    push_ebx.reset();
    return TailJump(entry, 0x002D57C0, {{&X86Context::eax, flags}});
}

// the fade (CG_SetFade; ecx start time, eax duration, the target alpha in 1/255 on the stack): times kept at
// 0x9730c0/0x9730c4, the target alpha (x 0x83eb30) at 0x9730b8 and, when the fade is already over, at 0x9730bc too
void CG_SetFade(uint32_t start, uint32_t duration, int32_t alpha) {
    X86Context& ctx = *t_ctx;
    const float a = float(alpha);
    const float target = a * g(0x0083EB30);
    ctx.xmm[0].u[0] = Bits(target);
    title_global<uint32_t>(0x009730C0) = start;
    title_global<uint32_t>(0x009730C4) = duration;
    const uint32_t end = start + duration;
    ctx.ecx = end;
    title_global<float>(0x009730B8) = target;
    if (!(Wrap(end) > Wrap(title_global<uint32_t>(kTime)))) title_global<float>(0x009730BC) = target;
}

// CG_R_DrawStretchPic (the material in eax, eight stack words): the renderer's stretch pic with the words, then the
// material
uint32_t CG_R_DrawStretchPic(uint32_t material, uint32_t args) {
    return Call(title_global<uint32_t>(kDrawStretchPic),
                {at<uint32_t>(args, 0), at<uint32_t>(args, 4), at<uint32_t>(args, 8), at<uint32_t>(args, 0xC),
                 at<uint32_t>(args, 0x10), at<uint32_t>(args, 0x14), at<uint32_t>(args, 0x18), at<uint32_t>(args, 0x1C),
                 material});
}

// CG_DrawPic (the material in eax; x, y, w, h): the rectangle scaled to the screen (0x9758b8 x, 0x9758bc y), texture
// coordinates 0..1
uint32_t CG_DrawPic(uint32_t material, float x, float y, float w, float h) {
    const float sy = g(0x009758BC);
    const float y_h = sy * h;
    const float y_y = sy * y;
    const float sx = g(0x009758B8);
    const float x_w = sx * w;
    const float x_x = sx * x;
    SetXmm(0, y_y);
    SetXmm(1, x_x);
    SetXmm(2, x_w);
    return Call(title_global<uint32_t>(kDrawStretchPic),
                {Bits(x_x), Bits(y_y), Bits(x_w), Bits(y_h), 0, 0, 0x3F800000, 0x3F800000, material});
}

// CG_StretchPicRotate (the material in eax, nine stack words): the renderer's rotated pic with the words, then the
// material
uint32_t CG_StretchPicRotate(uint32_t material, uint32_t args) {
    return Call(title_global<uint32_t>(kDrawRotatedPic_cg_main),
                {at<uint32_t>(args, 0), at<uint32_t>(args, 4), at<uint32_t>(args, 8), at<uint32_t>(args, 0xC),
                 at<uint32_t>(args, 0x10), at<uint32_t>(args, 0x14), at<uint32_t>(args, 0x18), at<uint32_t>(args, 0x1C),
                 at<uint32_t>(args, 0x20), material});
}

// CG_DrawWhiteStringFont5 / 4 (eax and three stack words: x, y, alpha): white text (colour 1, 1, 1, alpha in the
// frame) at scale 1/3 (0x3eaaaaab), y moved by 0x83ebb8 - 0x83eba8, font 5 (size 8, style 0) or 4 (size 16, style 3)
uint32_t CG_DrawWhiteString(uint32_t text, uint32_t x, float y, uint32_t alpha, uint32_t font, uint32_t size,
                            uint32_t style) {
    X86Context& ctx = *t_ctx;
    StackDepth frame(0x10);
    const uint32_t color = ctx.esp;
    const float one = g(0x0083EB20);
    at<float>(color, 0) = one;
    at<float>(color, 4) = one;
    at<float>(color, 8) = one;
    at<uint32_t>(color, 0xC) = alpha;
    const float moved = y + g(0x0083EBB8);
    const float top = moved - g(0x0083EBA8);
    SetXmm(0, top);
    return Call(title_global<uint32_t>(kDrawText), {x, Bits(top), font, 0x3EAAAAAB, color, text, size, 0, style});
}

// CG_UpdateWhiteFlashColor (and its copy): while a flash (0x973a78 on, started at 0x973a7c) is in its first 100 ms,
// the white fade colour 0x98ad68 with the alpha falling over them. eax as the game leaves it
void CG_UpdateWhiteFlashColor() {
    X86Context& ctx = *t_ctx;
    ctx.eax = title_global<uint32_t>(0x00973A78);
    if (ctx.eax == 0) return;
    const uint32_t start = title_global<uint32_t>(0x00973A7C);
    ctx.ecx = start;
    if (start == 0) return;
    ctx.eax = title_global<uint32_t>(kTime) - start;
    if (!(Wrap(ctx.eax) < 100)) return;
    const float one = g(0x0083EB20);
    SetXmm(1, one);
    ctx.ecx = 100 - ctx.eax;
    const float fraction = LastTenthFraction(Wrap(ctx.ecx), one, 0);
    const float alpha = fraction * g(0x0094B5D8);
    ctx.xmm[0].u[0] = Bits(alpha);
    FillFadeColor(one, fraction);
}

// CG_DrawShellShockBlur: while shell shock (0x973a4c start, 0x973a50 length) is on and the blur cvar (0x949354) set,
// the renderer's blur (import 0x928550) and 0x973a64 = 1; else 0x973a64 = 0 (left alone when the cvar is off). eax as
// the game leaves it
void CG_DrawShellShockBlur() {
    X86Context& ctx = *t_ctx;
    ctx.edx = 0;
    ctx.eax = title_global<uint32_t>(0x00949354);
    if (ctx.eax == 0) return;
    ctx.eax = title_global<uint32_t>(0x00973A4C);
    if (ctx.eax != 0) {
        const uint32_t length = title_global<uint32_t>(0x00973A50);
        ctx.ecx = length;
        if (Wrap(length) > 0) {
            ctx.eax = ctx.eax - title_global<uint32_t>(kTime) + length;
            if (Wrap(ctx.eax) > 0) {
                ctx.eax = Call(title_global<uint32_t>(0x00928550), {});
                title_global<uint32_t>(0x00973A64) = 1;
                return;
            }
        }
    }
    title_global<uint32_t>(0x00973A64) = 0;
}

// CG_ShellShockLoad_f / CG_ShellShockSave_f: with one argument (0x934248 == 2), its text (0x92df94; at most 127
// characters, in the frame) to CG_ShellShock_LoadParams (0x27c8f0, eax) or CG_ShellShock_SaveParams (0x27c990,
// stack); else the usage line (0x839bb8 / 0x839b94) printed. eax as they leave it
uint32_t CG_ShellShockFile_f(bool save) {
    X86Context& ctx = *t_ctx;
    StackDepth frame(0x80);
    const uint32_t text = ctx.esp;
    if (title_global<uint32_t>(0x00934248) != 2) return Call(kPrintf, {save ? 0x00839B94u : 0x00839BB8u});
    {
        // the copy's arguments stay pushed for the save
        StackDepth args(0xC);
        Call(0x001EED80, {text, title_global<uint32_t>(0x0092DF94), 0x7F});
        if (save) {
            at<uint8_t>(text, 0x7F) = 0;
            return Call(0x0027C990, {text});
        }
    }
    at<uint8_t>(text, 0x7F) = 0;
    return CallEax(0x0027C8F0, text, {});
}

// CG_DrawObjectives: unless the scoreboard (0x94c7a4 with 0x94bf6c) shows or the game state (0x972574) is 4 or more,
// while the objectives fade (0x973a78 on, 0x973a7c start) runs: CG_DrawObjectiveList (0x27e630; eax the colour, the
// alpha 1 - the fade's alpha, or 1 with the colour 0x82eb9c when CG_FadeColor gives none). 1 when drawn, else 0
uint32_t CG_DrawObjectives() {
    X86Context& ctx = *t_ctx;
    StackDepth push_ecx(4);
    const uint32_t slot = ctx.esp;
    kernel::W32(slot, ctx.ecx);
    const bool scores = title_global<uint32_t>(0x0094C7A4) != 0 && title_global<uint32_t>(0x0094BF6C) != 0;
    if (scores || Wrap(title_global<uint32_t>(0x00972574)) >= 4 || title_global<uint32_t>(0x00973A78) == 0) return 0;
    uint32_t color =
        CallRegs(0x00275E50, {{&X86Context::edx, title_global<uint32_t>(0x00973A7C)}, {&X86Context::ecx, 100}}, {});
    float alpha = g(0x0083EB20);
    if (color == 0) {
        color = 0x0082EB9C;
    } else {
        alpha = alpha - at<float>(color, 0xC);
        at<float>(color, 0xC) = alpha;
    }
    ctx.xmm[0].u[0] = Bits(alpha), ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    at<float>(slot, 0) = alpha;
    CallEax(0x0027E630, color, {Bits(alpha)});
    return 1;
}

// CG_DrawDamageBlend: while damage shows (0x971aa8 set, 0x972f7c ahead of the time), the red blend (colour 0x83eca0,
// 0, 0, alpha) over -10, -10, 650 x 490 through 0x277bd0: alpha = min(0x83ece8, |ms left x 0x83ec1c x 0x972f80|) (x87,
// a NaN kept) x 0x83eca0 x 0x83ed28. eax as the game leaves it
uint32_t CG_DrawDamageBlend() {
    X86Context& ctx = *t_ctx;
    StackDepth frame(0x14);
    const uint32_t L = ctx.esp;
    if (title_global<uint32_t>(0x00971AA8) == 0) return 0;
    const uint32_t until = title_global<uint32_t>(0x00972F7C);
    const uint32_t now = title_global<uint32_t>(kTime);
    ctx.ecx = now;
    if (!(Wrap(until) > Wrap(now))) return until;
    float blend = g(0x0083ECE8);
    at<uint32_t>(L, 0) = until - now;
    x87_push(ctx, double(int32_t(at<uint32_t>(L, 0))));
    X87_ST(0) = X87(X87_ST(0) * double(g(0x0083EC1C)));
    X87_ST(0) = X87(X87_ST(0) * double(g(0x00972F80)));
    X87_ST(0) = std::fabs(X87_ST(0));
    at<float>(L, 0) = float(X87_ST(0));
    x87_pop(ctx);
    x87_push(ctx, double(g(0x0083ECE8)));
    x87_push(ctx, double(at<float>(L, 0)));
    const double v = X87_ST(0), cap = X87_ST(1);
    x87_pop(ctx);
    x87_pop(ctx);
    if (!(v > cap)) blend = at<float>(L, 0);
    const float red = g(0x0083ECA0);
    const float scaled = blend * red;
    const float alpha = scaled * g(0x0083ED28);
    ctx.xmm[0].u[0] = Bits(alpha), ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    ctx.xmm[1].u[0] = Bits(red), ctx.xmm[1].u[1] = 0, ctx.xmm[1].u[2] = 0, ctx.xmm[1].u[3] = 0;
    for (int i = 0; i < 4; i++) ctx.xmm[2].u[i] = 0;
    at<float>(L, 4) = red;
    at<uint32_t>(L, 8) = 0;
    at<uint32_t>(L, 0xC) = 0;
    at<float>(L, 0x10) = alpha;
    return CallEax(0x00277BD0, L + 4, {0xC1200000, 0xC1200000, 0x44228000, 0x43F50000});
}

// CG_DrawProgressBar (x, y, w, h, fraction): the frame (colour 0x83eb24 x3, alpha 0x83066c) over the box, then the
// bar (white, the same alpha) inset by 0x83eba8 at the top left and 0x83100c at the far sides, its width times the
// fraction; both through 0x277bd0 (the colour in eax). eax as the second leaves it
uint32_t CG_DrawProgressBar(uint32_t args) {
    X86Context& ctx = *t_ctx;
    StackDepth frame(0x20);
    const uint32_t L = ctx.esp;
    const float x = at<float>(args, 0), y = at<float>(args, 4), w = at<float>(args, 8), h = at<float>(args, 0xC);
    const float fraction = at<float>(args, 0x10);
    const float white = g(0x0083EB20);
    const float alpha = g(0x0083066C);
    at<float>(L, 0x10) = white;
    at<float>(L, 0x14) = white;
    at<float>(L, 0x18) = white;
    const float frame_color = g(0x0083EB24);
    at<float>(L, 0x1C) = alpha;
    at<float>(L, 0) = frame_color;
    at<float>(L, 4) = frame_color;
    at<float>(L, 8) = frame_color;
    at<float>(L, 0xC) = alpha;
    SetXmmFull(0, frame_color);
    SetXmmFull(1, alpha);
    CallEax(0x00277BD0, L, {Bits(x), Bits(y), Bits(w), Bits(h)});
    const float far_inset = g(0x0083100C);
    const float bar_h = h - far_inset;
    const float inner_w = w - far_inset;
    const float bar_w = inner_w * fraction;
    const float near_inset = g(0x0083EBA8);
    const float bar_y = y + near_inset;
    const float bar_x = x + near_inset;
    SetXmmFull(0, near_inset);
    SetXmmFull(1, bar_x);
    return CallEax(0x00277BD0, L + 0x10, {Bits(bar_x), Bits(bar_y), Bits(bar_w), Bits(bar_h)});
}

// CG_DrawTextScaled (eax: style 3 when set; ecx: the colour, or white in the frame; edx: 0 to scale to the screen;
// xmm1: the size; the stack: x, y, text, max chars, font... as the renderer's text draw takes them): y moved down by
// size x 0x83ebc0, scale size x 0x83ebbc; unscaled (edx 0) x, y, the fourth word and the scale divided by the screen
// scale (0x9758b8, 0x9758bc) in place. The adjusted words are written back over the caller's arguments, as the game
// does
uint32_t CG_DrawTextScaled(uint32_t style, uint32_t color, uint32_t keep_scale) {
    X86Context& ctx = *t_ctx;
    StackDepth frame(0x14);
    const uint32_t L = ctx.esp;
    const uint32_t A = L + 0x18;  // the stack arguments
    const X86Xmm size = ctx.xmm[1];
    const float one = g(0x0083EB20);
    X86Xmm x2 = size, x1 = size, x3;
    const float drop = std::bit_cast<float>(size.u[0]) * g(0x0083EBC0);
    const float scale = std::bit_cast<float>(size.u[0]) * g(0x0083EBBC);
    const float y = drop + at<float>(A, 4);
    x2.u[0] = Bits(y);
    x1.u[0] = Bits(scale);
    x3 = x1;
    at<float>(L, 4) = one;
    at<float>(L, 8) = one;
    at<float>(L, 0xC) = one;
    at<float>(L, 0x10) = one;
    at<float>(A, 4) = y;
    at<float>(L, 0) = scale;
    SetXmmFull(0, one);
    if (keep_scale == 0) {
        const float inv_x = one / g(0x009758B8);
        const float inv_y = one / g(0x009758BC);
        const float new_x = inv_x * at<float>(A, 0);
        const float new_w = inv_x * at<float>(A, 0xC);
        at<float>(A, 0) = new_x;
        const float new_y = inv_y * y;
        const float new_scale = inv_y * scale;
        at<float>(A, 4) = new_y;
        at<float>(A, 0xC) = new_w;
        at<float>(L, 0) = new_scale;
        SetXmmFull(0, new_scale);
        SetXmmFull(1, new_w);
        SetXmmFull(4, new_y);
    } else {
        ctx.xmm[1] = x1;
    }
    ctx.xmm[2] = x2;
    ctx.xmm[3] = x3;
    if (color == 0) color = L + 4;
    return Call(title_global<uint32_t>(kDrawText),
                {at<uint32_t>(A, 0), at<uint32_t>(A, 4), 5, at<uint32_t>(L, 0), color, at<uint32_t>(A, 8),
                 at<uint32_t>(A, 0xC), at<uint32_t>(A, 0x10), style != 0 ? 3u : 0u});
}

// CG_ShellShock_f ([name] duration): with a name (3 words, 0x92df98) its parameters loaded first (CG_ShellShock_
// LoadParams, 0x27c8f0; nothing more when that fails); with 2 or 3 words: the duration (atof of 0x92df94, x 0x83eb9c)
// through 0x2770f0 (esi 0x975b44), the start time 0x973a70 and the length (the duration + 0x83eb24, _ftol) 0x973a74;
// else the usage line 0x839bdc. eax as the game leaves it
uint32_t CG_ShellShock_f() {
    X86Context& ctx = *t_ctx;
    StackDepth frame(0x104);
    const uint32_t L = ctx.esp;
    const uint32_t buffer = L + 4;
    const uint32_t argc = title_global<uint32_t>(0x00934248);
    if (argc != 2) {
        if (argc != 3) return Call(kPrintf, {0x00839BDC});
        Call(0x001EED80, {buffer, title_global<uint32_t>(0x0092DF98), 0xFF});
        at<uint8_t>(buffer, 0xFF) = 0;
        if (CallEax(0x0027C8F0, buffer, {}) == 0) return 0;
    }
    const uint32_t text = title_global<uint32_t>(0x00934248) > 1 ? title_global<uint32_t>(0x0092DF94) : 0x0082DFEB;
    StackDepth push_esi(4);
    kernel::W32(ctx.esp, ctx.esi);
    {
        StackDepth args(0xC);
        Call(0x001EED80, {buffer, text, 0xFF});
        at<uint8_t>(buffer, 0xFF) = 0;
        Call(0x001EF056, {buffer});
    }
    X87_ST(0) = X87(X87_ST(0) * double(g(0x0083EB9C)));
    at<float>(L, 0) = float(X87_ST(0));
    x87_pop(ctx);
    CallReg(&X86Context::esi, 0x00975B44, 0x002770F0, {});
    x87_push(ctx, double(at<float>(L, 0)));
    const uint32_t now = title_global<uint32_t>(kTime);
    X87_ST(0) = X87(X87_ST(0) + double(g(0x0083EB24)));
    title_global<uint32_t>(0x00973A70) = now;
    const uint32_t length = CallReg(&X86Context::esi, 0x00975B44, 0x001F0BF4, {});
    title_global<uint32_t>(0x00973A74) = length;
    return length;
}

// CG_DrawFlashFade: the screen fade (0x9730bc toward 0x9730b8 at (now - last frame 0x98ad54) / duration 0x9730c4 per
// frame, frames over 500 ms apart skipped; jumped to the target once the fade 0x9730c0 + 0x9730c4 is over), then, when
// above 0x83ed20, a black full-screen quad of that alpha (0x975c3c, 0x83ec0c x 0x83ec08 virtual units). eax as the game
// leaves it
uint32_t CG_DrawFlashFade() {
    X86Context& ctx = *t_ctx;
    StackDepth frame(0x10);
    const uint32_t L = ctx.esp;
    uint32_t last = title_global<uint32_t>(0x0098AD54);
    const uint32_t now = title_global<uint32_t>(kTime);
    if (Wrap(last) > Wrap(now)) {
        last = 0;
        title_global<uint32_t>(0x0098AD54) = 0;
    }
    const uint32_t duration = title_global<uint32_t>(0x009730C4);
    uint32_t eax = title_global<uint32_t>(0x009730C0) + duration;
    X86Xmm& x0 = ctx.xmm[0];
    X86Xmm& x2 = ctx.xmm[2];
    if (Wrap(eax) < Wrap(now)) {
        SetXmmFull(0, g(0x009730B8));
        title_global<uint32_t>(0x009730BC) = x0.u[0];
    } else {
        const float current = g(0x009730BC);
        const float target = g(0x009730B8);
        SetXmmFull(0, current);
        SetXmmFull(1, target);
        // lahf after the ucomiss: ah = the flags (zf, pf, cf, bit 1 set); only kept when the two are equal
        if (current == target) eax = (eax & 0xFFFF00FFu) | (0x42u << 8);
        if (!(current == target)) {
            eax = now - last;
            title_global<uint32_t>(0x0098AD54) = now;
            if (Wrap(eax) < 500 && Wrap(eax) > 0) {
                const float d = float(Wrap(duration));
                ctx.xmm[3].u[0] = Bits(d);
                const float n = float(Wrap(eax));
                const float step = n / d;
                x2.u[0] = Bits(step);
                float value;
                bool clamp;
                if (current > target) {
                    value = current - step;
                    x0.u[0] = Bits(value);
                    clamp = target > value;
                } else {
                    value = step + current;
                    x2.u[0] = Bits(value);
                    x0 = x2;
                    clamp = value > target;
                }
                title_global<float>(0x009730BC) = value;
                if (clamp) {
                    SetXmmFull(0, target);
                    title_global<float>(0x009730BC) = target;
                }
            }
        }
    }
    const double cap = double(g(0x0083ED20));
    const double alpha = double(g(0x009730BC));
    x87_push(ctx, cap);
    x87_push(ctx, alpha);
    x87_pop(ctx);
    x87_pop(ctx);
    if (!(alpha > cap)) return eax;
    for (int i = 0; i < 4; i++) ctx.xmm[1].u[i] = 0;
    at<uint32_t>(L, 0) = 0;
    at<uint32_t>(L, 4) = 0;
    at<uint32_t>(L, 8) = 0;
    at<uint32_t>(L, 0xC) = x0.u[0];
    // each call gets the eax the one before left (the renderer's colour call can hand it back)
    ctx.eax = eax;
    ctx.eax = Call(title_global<uint32_t>(0x0092852C), {L});
    const uint32_t material = title_global<uint32_t>(0x00975C3C);
    const float sy = g(0x009758BC);
    const float h = sy * g(0x0083EC08);
    const float sx = g(0x009758B8);
    const float w = sx * g(0x0083EC0C);
    const float zero = 0.0f;
    const float y = sy * zero;
    const float x = sx * zero;
    SetXmmFull(0, y);
    SetXmmFull(1, x);
    SetXmmFull(2, zero);
    ctx.eax = Call(title_global<uint32_t>(kDrawStretchPic),
                   {Bits(x), Bits(y), Bits(w), Bits(h), 0, 0, 0, 0x3F800000, material});
    StackDepth args(0x24);
    return Call(title_global<uint32_t>(0x0092852C), {0});
}

// CG_DrawRotatedQuadPic (esi: four corners, x y pairs; xmm0: the angle in degrees; x, y, the material and a word on
// the stack): the corners turned by the angle (x 0x83ed00 x 0x83ecfc, sine and cosine from 0x110f0), scaled to the
// screen (0x9758b8, 0x9758bc) and moved to x, y, then drawn by the renderer's quad (0x92853c)
uint32_t CG_DrawRotatedQuadPic(uint32_t corners, uint32_t args) {
    X86Context& ctx = *t_ctx;
    StackDepth frame(0x28);
    const uint32_t L = ctx.esp;
    const float a0 = std::bit_cast<float>(ctx.xmm[0].u[0]) * g(0x0083ED00);
    const float angle = a0 * g(0x0083ECFC);
    ctx.xmm[0].u[0] = Bits(angle);
    // the angle goes in the slot of a pushed ecx, which stays to the end
    CallRegs(0x000110F0, {{&X86Context::ecx, L}, {&X86Context::eax, L + 4}}, {Bits(angle)});
    const float sx = g(0x009758B8), sy = g(0x009758BC);
    const float c = at<float>(L, 4), s = at<float>(L, 0);
    auto P = [corners](uint32_t i) { return at<float>(corners, i * 4); };
    const float sxc = sx * c;
    const float syc = sy * c;
    const float sxs = sx * s;
    const float ox = sx * at<float>(args, 0);
    const float sys = sy * s;
    const float oy = sy * at<float>(args, 4);
    float out[8];
    for (uint32_t k = 0; k < 4; k++) {
        const float px = P(k * 2), py = P(k * 2 + 1);
        const float t0 = px * sxs;
        const float t1 = t0 + ox;
        const float t2 = sxc * py;
        out[k * 2] = t1 - t2;
        const float u0 = px * syc;
        const float u1 = py * sys;
        const float u2 = u0 + u1;
        out[k * 2 + 1] = u2 + oy;
    }
    for (uint32_t k = 0; k < 8; k++) at<float>(L, 8 + k * 4) = out[k];
    SetXmmFull(0, out[7]);
    SetXmmFull(1, P(6) * syc);
    SetXmmFull(2, syc);
    SetXmmFull(3, sys);
    SetXmmFull(4, ox);
    SetXmmFull(5, oy);
    SetXmmFull(6, out[6]);
    SetXmmFull(7, P(4) * syc);
    StackDepth angle_slot(4);
    return Call(title_global<uint32_t>(0x0092853C), {L + 8, at<uint32_t>(args, 8), at<uint32_t>(args, 0xC)});
}

// CG_DrawStatusLabel: the status label (config string 0x9606ec) drawn when it is set and not 0x832430 (stricmp
// 0x1f1443): its colour from config string 0x9606f0's number (atof) clamped to 0..1, red to yellow up to the double
// 0.5 (0x83ecb0), yellow to green above it (the scale 0x83eba8), drawn at 345, 217, scale 1/3, style 3 by the text
// draw pointer 0x928578; below it at 345, 235 in white with the alpha 0x83ed28, config string 0x9606f4's text through
// 0x27b9f0 (eax the text, the default 0x83521c). The colour is a local of the game's frame
uint32_t CG_DrawStatusLabel() {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t cs = title_global<uint32_t>(0x009606EC);
    if (cs == 0) return cs;
    ctx.esp = entry - 0x18;  // sub esp 0x14, push esi
    auto done = [&](uint32_t eax) {
        ctx.esp = entry;
        return eax;
    };
    const uint32_t label = cs + 6;
    if (label == 0 || title_global<uint8_t>(label) == 0) return done(cs);
    uint32_t eax = Call(0x001F1443, {label, 0x00832430});
    if (eax == 0) return done(eax);
    const uint32_t value = title_global<uint32_t>(0x009606F0);
    const float number = Atof(value != 0 ? value + 6 : 0);
    const uint32_t f = entry - 0x14, color = entry - 0x10;
    title_global<float>(f) = number;
    const float one = g(0x0083EB20);
    title_global<float>(color + 0x0C) = one;
    title_global<float>(color + 0x08) = 0.0f;
    float v;
    if (double(number) > double(one)) {
        v = one;
        title_global<float>(f) = v;
    } else {
        v = number;
        if (0.0f > v) {
            v = 0.0f;
            title_global<float>(f) = v;
        }
    }
    if (double(title_global<float>(f)) > title_global<double>(0x0083ECB0)) {
        float r = one - v;
        r = r * g(0x0083EBA8);
        title_global<float>(color) = r;
        title_global<float>(color + 4) = one;
    } else {
        title_global<float>(color) = one;
        title_global<float>(color + 4) = v * g(0x0083EBA8);
    }
    const uint32_t draw = title_global<uint32_t>(0x00928578);
    Call(draw, {0x43AC8000, 0x43590000, 0, 0x3EAAAAAB, color, label, 0, 0, 3});
    const uint32_t name = title_global<uint32_t>(0x009606F4);
    const uint32_t text = CallRegs(0x0027B9F0, {{&X86Context::eax, name != 0 ? name + 6 : 0}, {&X86Context::esi, label}}, {0x0083521C});
    {
        StackDepth argument(4);  // the default stays on the stack
        title_global<float>(color) = g(0x0083EB20);
        title_global<float>(color + 4) = g(0x0083EB20);
        title_global<float>(color + 8) = g(0x0083EB20);
        title_global<float>(color + 0x0C) = g(0x0083ED28);
        eax = CallRegs(draw, {{&X86Context::esi, label}}, {0x43AC8000, 0x436B0000, 0, 0x3EAAAAAB, color, text, 0, 0, 3});
    }
    return done(eax);
}

DECOMP_FUNC(002766A0) {
    decomp::CG_ScoresUp_f();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027AF70) {
    decomp::CG_ScoresDown_f();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00279FB0) {
    decomp::CG_Viewpos_f();
    decomp::ReturnCdecl(ctx);
}

// n in eax; the word in eax
DECOMP_FUNC(002794B0) {
    ctx.eax = decomp::CG_Argv(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027ABB0) {
    decomp::CG_ParseConfigStringFloat11();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027AD70) {
    decomp::CG_ParseConfigStringFloat9();
    decomp::ReturnCdecl(ctx);
}

// the index in eax
DECOMP_FUNC(0027AD40) {
    decomp::CG_PrecacheConfigStringAsset(int32_t(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027B9A0) {
    decomp::CG_PrecacheConfigStringAssets();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00279500) {
    decomp::CG_UpdateCvars();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027ADA0) {
    decomp::CG_ParseServerinfo();
    decomp::ReturnCdecl(ctx);
}

// the number in eax
DECOMP_FUNC(0027AF30) {
    ctx.eax = uint32_t(decomp::CG_ParseInfoValueT());
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027ACB0) {
    decomp::CG_InitConsoleCommands();
    decomp::ReturnCdecl(ctx);
}

// whether the command was one of the client game's, in eax
DECOMP_FUNC(00279DD0) {
    ctx.eax = decomp::CG_ConsoleCommand();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00279E50) {
    decomp::CG_Fade_f();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00286290) {
    decomp::CG_RegisterItems();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002774A0) {
    decomp::CG_InitServerCommandHashes();
    decomp::ReturnCdecl(ctx);
}

// the text in eax, the context on the stack; the translated text in eax
DECOMP_FUNC(0027B9F0) {
    ctx.eax = decomp::CG_TranslateString(ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0028B6A0) {
    decomp::CG_RegisterGraphics();
    decomp::ReturnCdecl(ctx);
}

// the flag in eax
DECOMP_FUNC(0027CAD0) {
    decomp::CG_ClearState(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00276B10) {
    decomp::CG_WriteSaveState();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00278CB0) {
    decomp::CG_CopySaveState();
    decomp::ReturnCdecl(ctx);
}

// the index in eax
DECOMP_FUNC(002867A0) {
    decomp::CG_ConfigStringModified(int32_t(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

// the command and its arguments on the stack; the result in eax
DECOMP_FUNC(0028B960) {
    ctx.eax = uint32_t(decomp::CG_vmMain(ctx));
    decomp::ReturnCdecl(ctx);
}

// the result in eax only when it jumps to another function in place of returning
DECOMP_FUNC(00287AB0) {
    if (const auto r = decomp::CG_ServerCommand()) ctx.eax = *r;
    decomp::ReturnCdecl(ctx);
}

// the snapshot in eax; the result in eax only when it jumps to another function in place of returning
DECOMP_FUNC(0027E2F0) {
    if (const auto r = decomp::CG_SetInitialSnapshot(ctx.eax)) ctx.eax = *r;
    decomp::ReturnCdecl(ctx);
}

// ecx start, eax duration, the alpha on the stack; cdecl
DECOMP_FUNC(002765B0) {
    decomp::CG_SetFade(ctx.ecx, ctx.eax, int32_t(decomp::Arg(ctx, 0)));
    decomp::ReturnCdecl(ctx);
}

// the material in eax, eight stack words; cdecl
DECOMP_FUNC(00234B50) {
    ctx.eax = decomp::CG_R_DrawStretchPic(ctx.eax, ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// the material in eax; x, y, w, h; cdecl
DECOMP_FUNC(002779E0) {
    ctx.eax = decomp::CG_DrawPic(ctx.eax, decomp::ArgF(ctx, 0), decomp::ArgF(ctx, 1), decomp::ArgF(ctx, 2),
                                 decomp::ArgF(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// the material in eax, nine stack words; cdecl
DECOMP_FUNC(002757D0) {
    ctx.eax = decomp::CG_StretchPicRotate(ctx.eax, ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// the text in eax; x, y, alpha; cdecl
DECOMP_FUNC(00275F40) {
    ctx.eax = decomp::CG_DrawWhiteString(ctx.eax, decomp::Arg(ctx, 0), decomp::ArgF(ctx, 1), decomp::Arg(ctx, 2), 5,
                                         0x41000000, 0);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00275FF0) {
    ctx.eax = decomp::CG_DrawWhiteString(ctx.eax, decomp::Arg(ctx, 0), decomp::ArgF(ctx, 1), decomp::Arg(ctx, 2), 4,
                                         0x41800000, 3);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002764C0) {
    decomp::CG_UpdateWhiteFlashColor();
    decomp::ReturnCdecl(ctx);
}

// the same code again
DECOMP_FUNC(00276530) {
    decomp::CG_UpdateWhiteFlashColor();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00277C50) {
    decomp::CG_DrawShellShockBlur();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027D730) {
    ctx.eax = decomp::CG_ShellShockFile_f(false);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027D6D0) {
    ctx.eax = decomp::CG_ShellShockFile_f(true);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00281F30) {
    ctx.eax = decomp::CG_DrawObjectives();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002780A0) {
    ctx.eax = decomp::CG_DrawDamageBlend();
    decomp::ReturnCdecl(ctx);
}

// x, y, w, h, fraction; cdecl
DECOMP_FUNC(0027ABE0) {
    ctx.eax = decomp::CG_DrawProgressBar(ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// eax style, ecx colour, edx keep scale, xmm1 size, five stack words; cdecl
DECOMP_FUNC(00276060) {
    ctx.eax = decomp::CG_DrawTextScaled(ctx.eax, ctx.ecx, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027D780) {
    ctx.eax = decomp::CG_ShellShock_f();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00278150) {
    ctx.eax = decomp::CG_DrawFlashFade();
    decomp::ReturnCdecl(ctx);
}

// esi the corners, xmm0 the angle; x, y, material, word; cdecl
DECOMP_FUNC(0027CDC0) {
    ctx.eax = decomp::CG_DrawRotatedQuadPic(ctx.esi, ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027D180) {
    ctx.eax = decomp::CG_DrawStatusLabel();
    decomp::ReturnCdecl(ctx);
}

// CG_DrawViewDirIcon: while the HUD flags (0x97257C) have 0x1000000 and not 0x2000000, the view direction icon
// (shader 0x975C48) drawn at the view direction's screen position (CG_ProjectViewDirToScreen 0x27FF20) scaled by
// 0x9725D8 and the icon's size (0x9758B8 by 0x9758BC, times 0x83EC84), placed from the screen's centre (0x972B98,
// 0x972B9C less the size, by 0x83EB24) and its corner (0x972B90, 0x972B94)
void CG_DrawViewDirIcon() {
    const uint32_t flags = title_global<uint32_t>(0x0097257C);
    const float scale = g(0x009725D8);
    if (!(flags & 0x1000000) || (flags & 0x2000000)) return;
    GuestArray<float, 2> pos({0.0f, 0.0f});  // y, x
    CallRegs(0x0027FF20, {{&X86Context::esi, pos.addr()}, {&X86Context::edi, pos.addr() + 4}}, {});
    const float size_x = g(0x009758B8), size_y = g(0x009758BC);
    float x = at<float>(pos.addr(), 4) * scale;
    x = x * size_x;
    float y = at<float>(pos.addr(), 0) * scale;
    y = y * size_y;
    const float w = size_x * g(0x0083EC84);
    const float h = size_y * g(0x0083EC84);
    Call(title_global<uint32_t>(kSetColor), {0});
    const float half = g(0x0083EB24);
    float sy = float(title_global<int32_t>(0x00972B9C)) - h;
    sy = sy * half;
    sy = sy + float(title_global<int32_t>(0x00972B94));
    sy = sy + y;
    float sx = float(title_global<int32_t>(0x00972B98)) - w;
    sx = sx * half;
    sx = sx + float(title_global<int32_t>(0x00972B90));
    sx = sx + x;
    Call(title_global<uint32_t>(kDrawStretchPic), {Bits(sx), Bits(sy), Bits(w), Bits(h), 0, 0, 0x3F800000,
                                                   0x3F800000, title_global<uint32_t>(0x00975C48)});
}

// a HUD element's size from its start (+0x3c or +0x40) to its end (+0x30 or +0x34) over the scale time (+0x48 ms
// from +0x44); a size of 0 is the draw info's default (+0x28)
float ElemSize(uint32_t elem, uint32_t draw, uint32_t to_field, uint32_t from_field, int32_t now) {
    const int32_t to_i = at<int32_t>(elem, to_field);
    const float to = to_i != 0 ? float(to_i) : at<float>(draw, 0x28);
    const int32_t duration = at<int32_t>(elem, 0x48);
    const int32_t t = Wrap(uint32_t(now) - at<uint32_t>(elem, 0x44));
    if (duration <= 0 || t >= duration) return to;
    const int32_t from_i = at<int32_t>(elem, from_field);
    const float from = from_i != 0 ? float(from_i) : at<float>(draw, 0x28);
    float f = g(0x0083EB20) / float(duration);
    f = f * float(t);
    f = f * (to - from);
    return f + from;
}

// CG_DrawHudElemMaterial: a HUD element's material (+0x38) drawn, unless hidden by 0x93FCD8 or without one: its
// width and height scaled in over time (ElemSize), x from the draw info's left (+4) and width (+0xc) by the
// alignment (+0x18: 0 left, 1 centre, 2 right, else 0; the game places by the height), its colour (+0x30);
// rotated (0x27CF40, the angle +0x78 in xmm0) unless the angle is exactly 0x83EAFC (0x2779E0, the material in eax)
void CG_DrawHudElemMaterial(uint32_t elem, uint32_t draw) {
    if (at<uint32_t>(title_global<uint32_t>(0x0093FCD8), 0x20) != 0 || at<uint32_t>(elem, 0x38) == 0) return;
    const int32_t now = title_global<int32_t>(0x0097253C);
    const float width = ElemSize(elem, draw, 0x30, 0x3C, now);
    const float height = ElemSize(elem, draw, 0x34, 0x40, now);
    float x;
    switch (at<int32_t>(elem, 0x18)) {
    case 0: x = at<float>(draw, 4); break;
    case 1: x = (at<float>(draw, 0xC) - height) * g(0x0083EB24); x = x + at<float>(draw, 4); break;
    case 2: x = at<float>(draw, 0xC) + at<float>(draw, 4); x = x - height; break;
    default: x = 0.0f; break;
    }
    Call(title_global<uint32_t>(kSetColor), {draw + 0x30});
    const float angle = at<float>(elem, 0x78);
    if (angle == g(0x0083EAFC)) {
        CallEax(0x002779E0, at<uint32_t>(elem, 0x38), {at<uint32_t>(draw, 0), Bits(x), Bits(width), Bits(height)});
    } else {
        t_ctx->xmm[0].u[0] = Bits(angle);
        Call(0x0027CF40, {at<uint32_t>(draw, 0), Bits(x), Bits(width), Bits(height), at<uint32_t>(elem, 0x38)});
    }
    Call(title_global<uint32_t>(kSetColor), {0});
}

// Rumble_Stop: in each of the rumble's two lists (+8 and +0x18: the first node, the list's own end node at +4, the
// count before), the first node of that id (+8) unlinked and counted out, its alias (+0x28) released (0x11D640) and
// the node freed to the pool 0x95F5C8 (0x44910); a node whose next is 0 is the end and is not looked at
void Rumble_Stop(uint32_t rumble, uint32_t id) {
    for (uint32_t list = rumble + 8; list != rumble + 0x28; list += 0x10) {
        uint32_t node = at<uint32_t>(list, 0);
        uint32_t next = node != 0 ? at<uint32_t>(node, 0) : 0;
        if (node == list + 4 || next == 0) continue;
        while (at<uint32_t>(node, 8) != id) {
            node = next;
            next = at<uint32_t>(next, 0);
            if (next == 0) break;
        }
        if (next == 0) continue;
        at<uint32_t>(at<uint32_t>(node, 0), 4) = at<uint32_t>(node, 4);
        at<uint32_t>(at<uint32_t>(node, 4), 0) = at<uint32_t>(node, 0);
        at<uint32_t>(node, 0) = 0;
        at<uint32_t>(node, 4) = 0;
        at<uint32_t>(list, -4u)--;
        CallReg(&X86Context::ecx, node + 0x28, 0x0011D640, {});
        CallReg(&X86Context::ecx, title_global<uint32_t>(0x0095F5C8), 0x00044910, {node});
    }
}

DECOMP_FUNC(002824F0) {
    decomp::CG_DrawViewDirIcon();
    decomp::ReturnCdecl(ctx);
}

// the element in esi, the draw info in ebx
DECOMP_FUNC(0027F040) {
    decomp::CG_DrawHudElemMaterial(ctx.esi, ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// the rumble in eax, the id on the stack (ret 4); eax 0 after
DECOMP_FUNC(00298CA0) {
    decomp::Rumble_Stop(ctx.eax, decomp::Arg(ctx, 0));
    ctx.eax = 0;
    ctx.esp += 4 + 4;
}

// CG_FxRestart_f: the effect pool set up again, the effects cleared, the particle system reset and the effects'
// lights freed; eax the last call's
uint32_t CG_FxRestart_f() {
    Call(0x0023B800, {});  // FX_InitEffectPool
    Call(0x0023B6D0, {});  // FX_ClearEffects
    Call(0x00094170, {});  // FX_ResetParticleSystem
    return Call(0x00236AA0, {});  // FX_FreeAllEffectLights
}

// CG_Shutdown: the sound's world volume (0xc5390) set to 0, the weapon models freed, the loaded map's buffer
// (0x95f59c, while its state 0x95f5a0 is 2) freed and both cleared, then the client game's effect system shut
// (0x95300 on 0x9099a8); eax that call's
uint32_t CG_Shutdown() {
    Call(0x000C5390, {0});
    Call(0x0027C290, {});  // CG_FreeWeaponModels
    if (title_global<uint32_t>(0x0095F5A0) == 2) {
        Call(0x000428D0, {title_global<uint32_t>(0x0095F59C)});  // Z_Free
        title_global<uint32_t>(0x0095F59C) = 0;
        title_global<uint32_t>(0x0095F5A0) = 0;
    }
    return CallReg(&X86Context::ecx, 0x009099A8, 0x00095300, {});
}

DECOMP_FUNC(0027AD20) {
    ctx.eax = decomp::CG_FxRestart_f();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027CC30) {
    ctx.eax = decomp::CG_Shutdown();
    decomp::ReturnCdecl(ctx);
}

// CG_AddViewOffset (00275740): the view offset (0x972FCC) added to the vector at eax (in: EAX)
void CG_AddViewOffset(X86Context& c) {
    LoadSS(c, 0, R32(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x972FCCu);
    W32(c.eax, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x972FD0u);
    W32(c.eax + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x972FD4u);
    W32(c.eax + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// CubicInterpolate (002758D0): the cubic interpolation of xmm1..xmm4 by xmm5 (in: XMM1, XMM2, XMM3, XMM4, XMM5)
void CubicInterpolate(X86Context& c) {
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[3].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[4].f[0];
    c.xmm[0] = c.xmm[4];
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[5].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[5].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[5].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];
    return Ret(c);
}

// CG_ScaleXY (00276130): the x (ecx) and y (eax) scaled by the screen scales 0x9758B8 and 0x9758BC (in: ECX, EAX)
void CG_ScaleXY(X86Context& c) {
    LoadSS(c, 0, R32(c.ecx));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x9758B8u);
    W32(c.ecx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x9758BCu);
    W32(c.eax, c.xmm[0].u[0]);
    return Ret(c);
}

// CG_ScaleRect (00276160): x, y, width and height (esi, edx, ecx, eax) scaled by the screen scales (in: ESI, EDX,
// ECX, EAX)
void CG_ScaleRect(X86Context& c) {
    LoadSS(c, 0, R32(c.esi));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x9758B8u);
    W32(c.esi, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edx));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x9758BCu);
    W32(c.edx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x9758B8u);
    W32(c.ecx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x9758BCu);
    W32(c.eax, c.xmm[0].u[0]);
    return Ret(c);
}

// CG_ApplyBobOffset (00278AB0): the bob offsets (0x972C24, 0x972C28) taken from y and added to z of the vector at
// eax (in: EAX)
void CG_ApplyBobOffset(X86Context& c) {
    LoadSS(c, 0, R32(c.eax + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x972C24u);
    W32(c.eax + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(0x972C28u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x8u);
    W32(c.eax + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

DECOMP_FUNC(00275740) { decomp::CG_AddViewOffset(ctx); }

DECOMP_FUNC(002758D0) { decomp::CubicInterpolate(ctx); }

DECOMP_FUNC(00276130) { decomp::CG_ScaleXY(ctx); }

DECOMP_FUNC(00276160) { decomp::CG_ScaleRect(ctx); }

DECOMP_FUNC(00278AB0) { decomp::CG_ApplyBobOffset(ctx); }

void CG_OffsetThirdPersonView();;

// the gun's bob angles (0x00972fcc, fd0, fd4) at this point of the bob cycle: the lateral bob negated, the pitch the
// cycle's sine times the stance's bob amplitude, negated, the roll only on the cycle's downward half; all damped
// toward the player's 0x644 by 0x009725d8 when that is set
void CG_CalcWeaponBob() {
    const float cap = g(0x0094BA58);
    double c = X87(double(g(0x0094BC98)) * double(g(0x0083ED00)));
    c = X87(c + double(g(0x00973A80)));
    float cycle = float(X87(c + double(g(0x0083EDAC))));
    const float speed = float(X87(double(g(0x0094B308)) * double(g(0x00973A84))));
    title_global<float>(0x00972FCC) = float(X87(CG_BobCycleLateral(cycle, speed, cap) * double(g(0x0083EB34))));
    float pitch_scale = BobAmplitude(speed, cap);
    const double pitch = std::sin(double(cycle));
    cycle = cycle - g(0x0083EE4C);
    const float roll_speed = g(0x0094A450) * speed;
    title_global<float>(0x00972FD0) = float(X87(X87(pitch * double(pitch_scale)) * double(g(0x0083EB34))));
    const float roll_scale = BobAmplitude(roll_speed, cap);
    const double sine = std::sin(double(cycle));
    const float sine_f = float(sine);
    float roll = 0.0f;
    if (double(g(0x0083EAFC)) > X87(sine * double(roll_scale))) roll = sine_f * roll_scale;
    title_global<float>(0x00972FD4) = roll;
    const float damp = g(0x009725D8);
    if (!(damp == 0.0f)) {
        const float one = g(0x0083EB20);
        float f = one - at<float>(title_global<uint32_t>(0x00972ACC), 0x644);
        f = f * damp;
        f = one - f;
        title_global<float>(0x00972FCC) = title_global<float>(0x00972FCC) * f;
        title_global<float>(0x00972FD0) = title_global<float>(0x00972FD0) * f;
        title_global<float>(0x00972FD4) = roll * f;
    }
}

void CG_OffsetThirdPersonView();

// the cycle and speed on the stack, the cap in xmm1; the answer on the x87 stack
DECOMP_FUNC(00276D50) {
    x87_push(ctx, decomp::CG_BobCycleLateral(decomp::ArgF(ctx, 0), decomp::ArgF(ctx, 1), ctx.xmm[1].f[0]));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00276D00) {
    x87_push(ctx, decomp::CG_BobCycleVertical(decomp::ArgF(ctx, 0), decomp::ArgF(ctx, 1), ctx.xmm[1].f[0]));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00278E50) {
    decomp::CG_StepOffset();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027C5C0) {
    decomp::CG_UpdateShellShockSound(ctx.ebx, int32_t(decomp::Arg(ctx, 0)), int32_t(decomp::Arg(ctx, 1)));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002873E0) {
    decomp::CG_OffsetThirdPersonView();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00278AE0) {
    decomp::CG_CalcWeaponBob();
    decomp::ReturnCdecl(ctx);
}

// Q3's CG_CalcVrect: cg_viewsize kept in 30..100 (the cvar set back and its copy updated), the refdef that percentage
// of the screen (0x0097589c x 0x009758a0), centred; its height times 0.85 ([0x0083f008]) while letterboxed
// (0x0094ad64); even sizes.
void CG_CalcVrect() {
    int32_t size = title_global<int32_t>(kViewSize + 0xC);
    const auto clamp_to = [](uint32_t text, int32_t value) {
        const uint32_t name = title_global<uint32_t>(0x00940A10 + title_global<uint32_t>(kViewSize) * 0x2C);
        Call(kCvarSet2, {name, text, 1});
        CallReg(&X86Context::ebx, kViewSize, kCvarUpdate, {});
        return value;
    };
    if (size < 30)
        size = clamp_to(0x00838A60, 30);  // "30"
    else if (size > 100)
        size = clamp_to(0x00834298, 100);  // "100"
    int32_t height_size = size;
    if (title_global<uint32_t>(0x0094AD64)) height_size = sse_cvtt(float(size) * g(0x0083F008));
    const int32_t width = title_global<int32_t>(0x0097589C), height = title_global<int32_t>(0x009758A0);
    const int32_t w = (width * size / 100) & ~1;
    const int32_t h = (height * height_size / 100) & ~1;
    title_global<int32_t>(0x00972B90) = (width - w) / 2;
    title_global<int32_t>(0x00972B94) = (height - h) / 2;
    title_global<int32_t>(0x00972B98) = w;
    title_global<int32_t>(0x00972B9C) = h;
}

// the black-out (cg.blackout alpha 0x00972f70, over 0x0083ed20) over the whole screen while 0x00971aa8 is set
void CG_DrawScreenBlackout() {
    const float alpha = g(0x00972F70);
    if (g(0x0083ED20) >= alpha || !title_global<uint32_t>(0x00971AA8)) return;
    GuestArray<float, 4> color({0.0f, 0.0f, 0.0f, alpha});
    CG_FillRect(color.addr(), 0.0f, 0.0f, 640.0f, 480.0f);
}

// the script's screen fade: from the colour 0x00972e8c to the colour 0x00972e9c, at rate 0x00972e88 per millisecond
// left until 0x00972e84 (cg.time 0x0097253c); at the end the fade colour stays, or the fade stops if it is clear
void CG_ScreenFade() {
    CG_DrawScreenBlackout();
    const float rate = g(0x00972E88);
    if (rate == 0.0f) return;
    float* current = &title_global<float>(0x00972E8C);
    const float* target = &title_global<float>(0x00972E9C);
    const int32_t left = Wrap(title_global<uint32_t>(0x00972E84) - title_global<uint32_t>(0x0097253C));
    if (left <= 0) {
        for (int i = 0; i < 4; i++) current[i] = target[i];
        if (current[3] == 0.0f) {
            title_global<float>(0x00972E88) = 0.0f;
            return;
        }
        CG_FillRect(0x00972E8C, 0.0f, 0.0f, 640.0f, 480.0f);
        return;
    }
    const float f = float(left) * rate;
    const float inv = g(0x0083EB20) - f;
    float color[4];
    for (int i = 0; i < 4; i++) {
        const float to = target[i] * inv;  // two steps, as the game rounds them (never fused)
        const float from = current[i] * f;
        color[i] = to + from;
    }
    if (color[3] == 0.0f) return;
    GuestArray<float, 4> c({color[0], color[1], color[2], color[3]});
    CG_FillRect(c.addr(), 0.0f, 0.0f, g(0x0083EC0C), g(0x0083EC08));  // 640 x 480
}

// the objective message (the ScriptString 0x00975810) shown for 3 s ([0x0083ec9c], timer 0x0095f65c); the same text
// while it still shows does not start it again
void CG_SetObjectiveMessage(uint32_t text) {
    float& timer = title_global<float>(0x0095F65C);
    if (!(0.0f >= timer) && (Call(kScriptStringEquals, {0x00975810, text}) & 0xFF)) return;
    timer = g(0x0083EC9C);
    CallReg(&X86Context::ecx, 0x00975810, kScriptStringAssign, {text});
}

// objective configstring index into the objective record 0x00972748 + index * 0x98: "state" (+0; turning 4 stamps
// +0x10 with cg.time), "str" (+0x18, up to 0x7f characters), "org" (+4, three floats) and "ring" (+0x14; a change
// stamps +0x10); an empty string or state 0 clears the record (+0x10 = -1)
void CG_ParseObjective(int32_t index) {
    uint32_t text = 0;  // an index out of range reads address 0, as the game does
    if (index >= 0 && index < 0x400) {
        const uint32_t string = title_global<uint32_t>(0x009606B8 + uint32_t(index) * 4);
        if (string) text = string + 6;
    }
    const uint32_t objective = 0x00972748 + uint32_t(index) * 0x98;
    int32_t& state = at<int32_t>(objective, 0);
    const auto value_for = [text](uint32_t key) {
        return CallRegs(kInfoValueForKey, {{&X86Context::ecx, text}, {&X86Context::edi, key}}, {});
    };
    const auto number = [](uint32_t v) { return at<char>(v, 0) ? int32_t(Call(kAtol, {v})) : 0; };
    bool clear;
    if (!at<char>(text, 0)) {
        state = 0;
        clear = true;
    } else {
        const int32_t old_state = state;
        state = number(value_for(0x00831B30));  // "state"
        if (old_state != 4 && state == 4) at<int32_t>(objective, 0x10) = title_global<int32_t>(0x0097253C);
        clear = state == 0;
    }
    if (clear) {
        at<float>(objective, 0x0C) = 0.0f;
        at<float>(objective, 0x08) = 0.0f;
        at<float>(objective, 0x04) = 0.0f;
        at<uint8_t>(objective, 0x18) = 0;
        at<int32_t>(objective, 0x10) = -1;
        at<int32_t>(objective, 0x14) = 0;
        return;
    }
    uint32_t v = value_for(0x00831A78);  // "str"
    if (!at<char>(v, 0)) {
        at<uint8_t>(objective, 0x18) = 0;
    } else {
        Call(kStrncpy, {objective + 0x18, v, 0x7F});
        at<uint8_t>(objective, 0x18 + 0x7F) = 0;
    }
    v = value_for(0x00831A2C);  // "org"
    if (!at<char>(v, 0)) {
        at<float>(objective, 0x0C) = 0.0f;
        at<float>(objective, 0x08) = 0.0f;
        at<float>(objective, 0x04) = 0.0f;
    } else {
        Call(kSscanf, {v, 0x00838C70, objective + 4, objective + 8, objective + 0x0C});  // "%f %f %f"
    }
    const int32_t old_ring = at<int32_t>(objective, 0x14);
    const int32_t ring = number(value_for(0x00831A24));  // "ring"
    at<int32_t>(objective, 0x14) = ring;
    if (old_ring != ring) at<int32_t>(objective, 0x10) = title_global<int32_t>(0x0097253C);
}

// the weapon slot (0..6) whose name (the table 0x8d23a8) the text is, ignoring case; 0 when none is
uint32_t CG_WeaponSlotFromName(uint32_t name) {
    for (uint32_t slot = 0; slot < 7; slot++)
        if (Call(kStricmp, {name, title_global<uint32_t>(0x008D23A8 + slot * 4)}) == 0) return slot;
    return 0;
}

// a HUD element's text: "" for index 0, else its config string (0x293 on, the text past its 6-byte header; address 0
// when out of range or unset) translated (0x27b9f0, eax the text, with the context 0x838cfc)
uint32_t CG_GetHudElemText(int32_t index) {
    if (index == 0) return 0x0082DFEB;
    const int32_t slot = Wrap(uint32_t(index) + 0x293);
    uint32_t text = 0;
    if (slot >= 0 && slot < 0x400) {
        const uint32_t string = title_global<uint32_t>(0x009606B8 + uint32_t(slot) * 4);
        if (string != 0) text = string + 6;
    }
    return CallEax(kTranslateString, text, {0x00838CFC});
}

// every weapon in use (bg_lastWeaponIndex 0x95f4d4 of them, 0xc4 bytes each from 0x97606c, +0x84 set) must have its
// view model's anim tree (+0): a Com_Error (ERR_DROP) otherwise
void CG_SaveViewModelAnimTrees() {
    const int32_t count = title_global<int32_t>(0x0095F4D4);
    if (count < 1) return;
    uint32_t model = 0x0097606C;
    for (int32_t i = count; i != 0; i--, model += 0xC4)
        if (at<uint8_t>(model, 0x84) && at<uint32_t>(model, 0) == 0) Call(kComError, {1, 0x008387F8});
}

// "weapon <name or number>": the weapon of that name (its hash looked up), else the number, selected
void CG_Weapon_f() {
    if (!WeaponCommandAllowed(0x100000)) return;
    const uint32_t name = CallEax(kArgv_cgame, 1, {});
    uint32_t weapon = 0;
    if (name != 0 && at<uint8_t>(name, 0) != 0) {
        const uint32_t hash = CallReg(&X86Context::edx, name, 0x00292FE0, {});  // Com_HashKeyNoCase
        weapon = CallReg(&X86Context::esi, hash, 0x002ACB00, {}) & 0xFF;        // BG_FindWeaponIndexForHash
    }
    if (weapon == 0) {
        weapon = Call(kAtol, {CallEax(kArgv_cgame, 1, {})});
        if (weapon == 0) return;
    }
    CallReg(&X86Context::esi, weapon, kSelectWeapon, {});
}

// "weapalt": the current weapon's (0x00947fa4) alternate (def +0x718) if the player has it; without one a message
void CG_AltWeapon_f() {
    if (!WeaponCommandAllowed(0x106000) || !WeaponCycleReady()) return;
    const uint32_t def = at<uint32_t>(title_global<uint32_t>(kWeaponDefs), title_global<uint32_t>(0x00947FA4) * 4);
    const uint32_t alternate = at<uint32_t>(def, 0x718);
    if (alternate == 0) {
        Call(0x002D03C0, {0x00838794, 0x00838B84, 0});  // SEH_LocalizeTextMessage
        return;
    }
    if (CG_HasWeapon(int32_t(alternate))) CallReg(&X86Context::esi, alternate, kSelectWeapon, {});
}

// the grenades the player carries: clip (0x009727d0 by def +0x5a0) and stock (0x00972660 by def +0x598) of each
// weapon he has whose class (def +0x98) is 5
uint32_t CG_GetGrenadeAmmoCount() {
    uint32_t total = 0;
    const int32_t last = title_global<int32_t>(0x0095F4D4);
    const uint32_t defs = title_global<uint32_t>(kWeaponDefs);
    for (int32_t weapon = 1; weapon <= last; weapon++) {
        if (!CG_HasWeapon(weapon)) continue;
        const uint32_t def = at<uint32_t>(defs, uint32_t(weapon) * 4);
        if (at<int32_t>(def, 0x98) != 5) continue;
        total += title_global<uint32_t>(0x009727D0 + at<uint32_t>(def, 0x5A0) * 4) +
                 title_global<uint32_t>(0x00972660 + at<uint32_t>(def, 0x598) * 4);
    }
    return total;
}

// whether the view weapon's anims 4..22 (the tree's anim indices, esi +0x18) are all done and the ADS fraction
// (0x009725d8) is not between 0.01 and 0.99: an anim (0x00965d00 + index * 0x30) still runs when its time +0 has not
// passed +4, is not 1 and its frame +8 is not past +0xa. Not done: the weapon's +0x80 (edi) set to -1. eax: the
// last anim index read with the answer in its low byte (as the game's code leaves it); ecx and edx as well
uint32_t CG_ViewWeaponAnimsFinished(uint32_t tree, uint32_t weapon, uint32_t& ecx, uint32_t& edx) {
    const float one = g(0x0083EB20);
    uint32_t eax = 0;
    for (edx = 4; edx < 0x17; edx++) {
        eax = at<uint16_t>(tree, 0x18 + edx * 2);
        if (eax == 0) continue;
        ecx = 0x00965D00 + eax * 0x30;
        const float now = at<float>(ecx, 0);
        if (at<float>(ecx, 4) > now) continue;
        if (now == one) {
            eax = (eax & 0xFFFF00FFu) | 0x4200;  // lahf after ucomiss: equal
            continue;
        }
        eax = at<uint16_t>(ecx, 8);
        if (at<int16_t>(ecx, 8) <= at<int16_t>(ecx, 0xA)) {
            at<int32_t>(weapon, 0x80) = -1;
            return eax & ~0xFFu;
        }
    }
    const float ads = g(0x009725D8);
    if (ads > g(0x0083EB94) && g(0x0083ED08) > ads) {
        at<int32_t>(weapon, 0x80) = -1;
        return eax & ~0xFFu;
    }
    return (eax & ~0xFFu) | 1;
}

// the weapon def of what the player holds: in a vehicle or turret (weapon state 0x6000) the def of the entity
// (handle 0x009729b8 into the entity table 0x0097a968, 0x540 of them) and its weapon byte +3; on a turret
// (0x100000) the turret's entity (0x0095f534 +4 +0x1a0, a handle); else the weapon 0x009725d0. 0 without an entity
uint32_t CG_GetCurrentWeaponDef() {
    const uint32_t flags = title_global<uint32_t>(0x00972610);
    uint32_t ent;
    if (flags & 0x6000) {
        const uint32_t handle = title_global<uint32_t>(0x009729B8);
        const uint32_t index = handle & 0xFFF;
        if (int32_t(index) >= 0x540) return 0;
        if ((handle >> 12) != title_global<uint32_t>(0x0097A96C + index * 8)) return 0;
        ent = title_global<uint32_t>(0x0097A968 + index * 8);
    } else if (flags & 0x100000) {
        const uint32_t turret = at<uint32_t>(title_global<uint32_t>(0x0095F534), 4);
        if (turret == 0) return 0;
        ent = CallEax(0x00013860, turret + 0x1A0, {});  // G_EntHandleToEnt
    } else {
        return at<uint32_t>(title_global<uint32_t>(kWeaponDefs), title_global<uint32_t>(0x009725D0) * 4);
    }
    if (ent == 0) return 0;
    return at<uint32_t>(title_global<uint32_t>(kWeaponDefs), uint32_t(at<uint8_t>(ent, 3)) * 4);
}

// how far the ADS overlay shows (into *out): the ADS fraction (0x009725d8) past the weapon's (0x00972acc) overlay
// start, over its length (+0x62c zoomed in 0x00972a74, else +0x630); 1 when that is over 0.01. Only for a weapon
// with an overlay (+0x634 text or +0x638 material) and while aiming
uint32_t CG_GetAdsOverlayFraction(uint32_t out) {
    float f = g(0x009725D8);
    at<float>(out, 0) = 0.0f;
    const uint32_t weapon = title_global<uint32_t>(0x00972ACC);
    if (at<uint8_t>(at<uint32_t>(weapon, 0x634), 0) == 0 && at<uint32_t>(weapon, 0x638) == 0) return 0;
    if (f == 0.0f) return 0;
    const uint32_t field = title_global<uint32_t>(0x00972A74) != 0 ? 0x62C : 0x630;
    float start = g(0x0083EB20);
    start = start - at<float>(weapon, field);
    f = f - start;
    at<float>(out, 0) = f;
    if (f > 0.0f) {
        f = f / at<float>(title_global<uint32_t>(0x00972ACC), field);
        at<float>(out, 0) = f;
    }
    return !(g(0x0083EB94) >= at<float>(out, 0)) ? 1 : 0;
}

// a HUD element's defaults: in use, colour white (+0xc 1.0), font -1 (+0x1c), everything else that is drawn cleared
void HudElem_SetDefaults(uint32_t elem) {
    at<uint32_t>(elem, 0x0C) = title_global<uint32_t>(0x0083EB20);
    at<uint32_t>(elem, 0x00) = 1;
    for (uint32_t off : {0x04u, 0x08u, 0x10u, 0x14u, 0x18u}) at<uint32_t>(elem, off) = 0;
    at<int32_t>(elem, 0x1C) = -1;
    for (uint32_t off = 0x20; off <= 0x48; off += 4) at<uint32_t>(elem, off) = 0;
    at<float>(elem, 0x6C) = 0.0f;
    at<uint32_t>(elem, 0x5C) = 0;
    at<uint32_t>(elem, 0x60) = 0;
    at<float>(elem, 0x64) = 0.0f;
    at<uint32_t>(elem, 0x68) = 0;
}

// the first free client HUD element set to its defaults: its index, -1 when all 16 are in use
int32_t HudElem_Alloc() {
    for (int32_t i = 0; i < 16; i++) {
        const uint32_t elem = kHudElems + uint32_t(i) * 0x7C;
        if (at<uint32_t>(elem, 0) == 0) {
            HudElem_SetDefaults(elem);
            return i;
        }
    }
    return -1;
}

// every client HUD element freed and cleared
void HudElem_ClearAll() {
    for (uint32_t i = 0; i < 16; i++)
        if (at<uint32_t>(kHudElems, i * 0x7C) != 0) at<uint32_t>(kHudElems, i * 0x7C) = 0;
    std::memset(&title_global<uint8_t>(kHudElems), 0, 16 * 0x7C);
}

// the client HUD elements in use, sorted (qsort by 0x00275ab0, on the stack as the game's) and drawn in that order.
// eax: as the last call left it (each draw gets the one before's)
uint32_t CG_DrawHudElems() {
    GuestArray<uint32_t, 16> elems({});
    uint32_t n = 0;
    for (uint32_t elem = kHudElems; elem < kHudElems + 16 * 0x7C; elem += 0x7C)
        if (at<uint32_t>(elem, 0) != 0) at<uint32_t>(elems.addr(), n++ * 4) = elem;
    uint32_t eax = Call(0x001EF880, {elems.addr(), n, 4, 0x00275AB0});
    for (uint32_t i = 0; i < n; i++)
        eax = CallRegs(0x002820F0, {{&X86Context::eax, eax}, {&X86Context::ecx, at<uint32_t>(elems.addr(), i * 4)}}, {});
    return eax;
}

// whether the rumble with that id plays on either motor: the two lists of the rumble system (rumble +8 + 16 * motor,
// the end sentinel 4 past the head; each node +0 next, +8 id). eax with the answer in its low byte, ecx and edx as
// the game's code leaves them
uint32_t Rumble_IsActive(uint32_t rumble, uint32_t id, uint32_t& ecx, uint32_t& edx) {
    uint32_t eax = 0;
    edx = rumble + 8;
    for (int motor = 0; motor < 2; motor++, edx += 0x10) {
        ecx = at<uint32_t>(edx, 0);
        eax = ecx != 0 ? at<uint32_t>(ecx, 0) : 0;
        if (ecx == edx + 4 || eax == 0) continue;
        do {
            if (at<uint32_t>(ecx, 8) == id) return (eax & ~0xFFu) | 1;
            ecx = eax;
            eax = at<uint32_t>(eax, 0);
        } while (eax != 0);
    }
    return eax & ~0xFFu;
}

// whether none of the view weapon's four blend anims (the tree's indices +0x2a, +0x2c, +0x30, +0x2e) has weight
// (anim +0x14, 0x00965d00 + index * 0x30). eax: as the game's code leaves it, the answer in its low byte (the high word
// from the eax it was given until an index is read, lahf's flags in its second byte); xmm1 the last weight read
uint32_t CG_ViewWeaponAnimsInactive(uint32_t tree, uint32_t eax, uint32_t& ecx, uint32_t& edx, X86Xmm& xmm1) {
    static constexpr uint32_t kSlots[4] = {0x2A, 0x2C, 0x30, 0x2E};
    for (int i = 0; i < 4; i++) {
        const uint32_t index = at<uint16_t>(tree, kSlots[i]);
        eax = (eax & 0xFFFF0000u) | index;
        if (index == 0) continue;
        const uint32_t anim = index * 0x30;
        if (i == 0 || i == 2) eax = anim;
        else eax = index;
        if (i == 1) edx = anim;
        if (i == 3) ecx = anim;
        const float weight = title_global<float>(0x00965D14 + anim);
        xmm1 = X86Xmm{};
        xmm1.f[0] = weight;
        const uint32_t ah = std::isnan(weight) ? 0x47 : weight < 0.0f ? 0x03 : weight > 0.0f ? 0x02 : 0x42;
        eax = (eax & 0xFFFF00FFu) | (ah << 8);
        if (ah != 0x42) return eax & ~0xFFu;
    }
    return (eax & ~0xFFu) | 1;
}

// "weaponslot <name or 1..6>": the weapon in that inventory slot (0x00972948), if the player has it
void CG_WeaponSlot_f() {
    if (!WeaponCommandAllowed(0x100000) || !WeaponCycleReady()) return;
    const uint32_t text = Call(kVa, {0x0082DED4, uint32_t(title_global<int32_t>(kTime))});  // "%i"
    CallEax(kSetVmCvar, text, {0x0094C230});
    int32_t slot = int32_t(CG_WeaponSlotFromName(CallEax(kArgv_cgame, 1, {})));
    if (slot == 0) slot = int32_t(Call(kAtol, {CallEax(kArgv_cgame, 1, {})}));
    if (slot <= 0 || slot >= 7) return;
    const int32_t weapon = title_global<int8_t>(0x00972948 + uint32_t(slot));
    if (weapon == 0) return;
    if (CG_HasWeapon(weapon)) CG_SelectWeapon(uint32_t(weapon));
}

// the next inventory slot's weapon (forward from slot 1, else back from 6) selected: a slot with a weapon, not slot 4
// when the 0x00929cd0 setting (+0x20) is on, and with ammo (clip + stock) when need_ammo. eax: 1 when one was
uint32_t CG_CycleWeaponSlot(uint32_t forward, uint32_t need_ammo) {
    const int32_t step = forward != 0 ? 1 : -1;
    int32_t slot = forward != 0 ? 1 : 6;
    const uint32_t setting = title_global<uint32_t>(0x00929CD0);
    const uint32_t defs = title_global<uint32_t>(kWeaponDefs);
    for (;;) {
        const int8_t weapon = title_global<int8_t>(0x00972948 + uint32_t(slot));
        if (weapon != 0 && !(at<uint32_t>(setting, 0x20) != 0 && slot == 4)) {
            bool take = need_ammo == 0;
            if (!take) {
                const uint32_t def = at<uint32_t>(defs, uint32_t(int32_t(weapon)) * 4);
                take = title_global<uint32_t>(0x009727D0 + at<uint32_t>(def, 0x5A0) * 4) +
                           title_global<uint32_t>(0x00972660 + at<uint32_t>(def, 0x598) * 4) != 0;
            }
            if (take) {
                CG_SelectWeapon(uint32_t(int32_t(title_global<int8_t>(0x00972948 + uint32_t(slot)))));
                return 1;
            }
        }
        slot += step;
        if (slot == 0 || slot == 7) return 0;
    }
}

// the view model anim trees of every weapon in use (0x0097606c, 0xc4 bytes each, +0x84 set) registered (0x002832b0)
// and started (0x002c3ae0 of the tree's first word); a weapon without one is a Com_Error (ERR_DROP). eax: the weapon
// count as last read
uint32_t CG_LoadViewModelAnimTrees() {
    uint32_t count = title_global<uint32_t>(0x0095F4D4);
    uint32_t info = 0x0097606C;
    for (int32_t weapon = 1; weapon <= int32_t(count); weapon++, info += 0xC4) {
        if (at<uint8_t>(info, 0x84) != 0) {
            Call(0x002832B0, {uint32_t(weapon)});
            if (at<uint32_t>(info, 0) == 0) Call(kComError, {1, 0x008387C4});
            Call(0x002C3AE0, {at<uint32_t>(at<uint32_t>(info, 0), 0), 0});
        }
        count = title_global<uint32_t>(0x0095F4D4);
    }
    return count;
}

// HudElem_SetTimerKind: hud element index (0x94cc88, 0x7c bytes each) becomes a timer of a kind running for seconds:
// its fields cleared, the kind at +0, its time (+0x5c) cg.time 0x98540c plus the milliseconds. A time not above 0
// formats "time %g should be > 0" (unless kind 5) and goes on. The game keeps the milliseconds in its kind argument's
// slot (kind_slot). eax the time, ecx and edx as the calls leave them
void HudElem_SetTimerKind(uint32_t index, int32_t kind, float seconds, uint32_t kind_slot) {
    const uint32_t e = 0x0094CC88 + index * 0x7C;
    const int32_t ms = HudElem_SecondsToMs(seconds);
    kernel::W32(kind_slot, uint32_t(ms));
    if (ms <= 0 && kind != 5) {
        const double s = X87(double(ms) * double(g(0x0083EB4C)));
        const uint64_t b = std::bit_cast<uint64_t>(s);
        CallLeave(kVa, {}, {0x008323F4, uint32_t(b), uint32_t(b >> 32)});
    }
    for (uint32_t o : {0x30u, 0x34u, 0x38u, 0x3Cu, 0x40u, 0x44u, 0x48u, 0x60u, 0x68u}) at<uint32_t>(e, o) = 0;
    at<int32_t>(e, 0) = kind;
    at<float>(e, 0x64) = 0.0f;
    const uint32_t time = title_global<uint32_t>(0x0098540C) + uint32_t(ms);
    at<uint32_t>(e, 0x5C) = time;
    t_ctx->eax = time;
}

// CG_CycleOwnedWeapon: the next weapon the player owns (the bits 0x972940) and can use (not BG_PlayerHasWeapon's
// refusal 0x2b5400 with 1, not 0x2b52b0; the player state 0x972550), forward from weapon 1 (eax set) or back from the
// last (0x95f4d4); with need_ammo set it must also have ammo (clip 0x9727d0 plus reserve 0x972660 by the weapon def's
// +0x5a0 and +0x598; the game tries the same weapon again while it has none). It is selected (0x2cde20, esi) and 1
// returned; 0 when the walk ends
uint32_t CG_CycleOwnedWeapon(uint32_t forward, uint32_t need_ammo) {
    int32_t step;
    uint32_t w;
    if (forward != 0) step = 1, w = 1;
    else step = -1, w = title_global<uint32_t>(0x0095F4D4);
    for (;;) {
        const bool owned = (title_global<uint32_t>(0x00972940 + uint32_t(int32_t(w) >> 5) * 4) & (1u << (w & 0x1F))) != 0;
        if (owned && CallReg(&X86Context::edi, 0x00972550, 0x002B5400, {w, 1}) == 0 &&
            CallRegs(0x002B52B0, {{&X86Context::ecx, w}, {&X86Context::esi, 0x00972550}}, {}) == 0) {
            bool usable = need_ammo == 0;
            if (!usable) {
                const uint32_t def = at<uint32_t>(title_global<uint32_t>(0x0095F4D8), w * 4);
                usable = title_global<uint32_t>(0x009727D0 + at<uint32_t>(def, 0x5A0) * 4) +
                             title_global<uint32_t>(0x00972660 + at<uint32_t>(def, 0x598) * 4) != 0;
            }
            if (usable) {
                CallReg(&X86Context::esi, w, 0x002CDE20, {});
                return 1;
            }
            continue;
        }
        w += uint32_t(step);
        if (w == 0 || w == title_global<uint32_t>(0x0095F4D4)) return 0;
    }
}

// CG_CheckAmmo: the low ammo warning state (0x972eb4) from the player state (0x971aa8): the reserve ammo (+0x120 by
// each owned weapon's def +0x598; the weapons +0x400) of weapons 1 to the count (0x95f4d4) summed, 1000 each: 0 at 5000
// or more, 1 for some, 2 for none. The game skips it all when no weapon is owned, +0x404 is 0 and two words of its
// stack (a local never written and its return address) are 0, so in practice never: stack is the entry esp
void CG_CheckAmmo(uint32_t stack) {
    const uint32_t ps = title_global<uint32_t>(0x00971AA8);
    const uint32_t weapons = at<uint32_t>(ps, 0x400);
    if (weapons == 0 && at<uint32_t>(ps, 0x404) == 0 && kernel::R32(stack - 4) == 0 && kernel::R32(stack) == 0) return;
    const int32_t count = title_global<int32_t>(0x0095F4D4);
    uint32_t sum = 0;
    for (int32_t i = 1; i < count; i++) {
        if (!(weapons & (1u << (i & 31)))) continue;
        const uint32_t def = at<uint32_t>(title_global<uint32_t>(0x0095F4D8), uint32_t(i) * 4);
        sum += at<uint32_t>(ps, 0x120 + at<uint32_t>(def, 0x598) * 4) * 1000u;
        if (Wrap(sum) >= 5000) {
            title_global<uint32_t>(0x00972EB4) = 0;
            return;
        }
    }
    title_global<uint32_t>(0x00972EB4) = sum != 0 ? 1 : 2;
}

// CG_DrawHudElemAlignedText: a hud element's text drawn (the renderer's text draw 0x928578) unless paused (0x95f919):
// the layout (eax: +0 x, +4 the left edge, +0xc the width, +0x20 font, +0x24 scale, +0x28 y base, +0x2c its last
// argument, +0x30 the colour) placed by the element's alignment (+0x18: 0 left, 1 centred, 2 right) from its +0x28
void CG_DrawHudElemAlignedText(uint32_t layout, uint32_t text, uint32_t elem) {
    if (title_global<uint8_t>(0x0095F919) != 0) return;
    const float base = at<float>(layout, 0x28);
    float offset;
    switch (at<uint32_t>(elem, 0x18)) {
    case 0: offset = at<float>(layout, 4); break;
    case 1:
        offset = at<float>(layout, 0x0C) - base;
        offset = offset * g(0x0083EB24);
        offset = offset + at<float>(layout, 4);
        break;
    case 2:
        offset = at<float>(layout, 0x0C) + at<float>(layout, 4);
        offset = offset - base;
        break;
    default: offset = 0.0f; break;
    }
    const float y = at<float>(layout, 0x28) + offset;
    t_ctx->eax = Call(title_global<uint32_t>(0x00928578),
                      {at<uint32_t>(layout, 0), Bits(y), at<uint32_t>(layout, 0x20), at<uint32_t>(layout, 0x24), layout + 0x30,
                       text, at<uint32_t>(layout, 0x2C), 0, 3});
}

// CG_ShareWeaponTagBModels: a weapon model's (esi) tags (+0x10 the count, +0x14 12-byte entries, the name first) and
// their brush models (+0x28 the count, +0x2c the models): the model of the last tag named "tag_b" (_stricmp) is given
// to every tag whose name starts with "tag_b" (_strnicmp, 5) and has none. An index past either count reads entry 0.
// eax the tag count
uint32_t CG_ShareWeaponTagBModels(uint32_t info) {
    const auto tag_name = [info](uint32_t i) {
        return at<uint32_t>(at<uint32_t>(info, 0x14), (i < at<uint32_t>(info, 0x10) ? i : 0) * 12);
    };
    const auto bmodel = [info](uint32_t i) -> uint32_t& {
        return at<uint32_t>(at<uint32_t>(info, 0x2C), (i < at<uint32_t>(info, 0x28) ? i : 0) * 4);
    };
    uint32_t shared = 0;
    for (int32_t i = 0; i < at<int32_t>(info, 0x10); i++) {
        if (Call(kStricmp, {tag_name(uint32_t(i)), 0x0083898C}) == 0) shared = bmodel(uint32_t(i));
    }
    if (shared == 0) return at<uint32_t>(info, 0x10);
    for (int32_t i = 0; i < at<int32_t>(info, 0x10); i++) {
        if (Call(0x001F1486, {tag_name(uint32_t(i)), 0x0083898C, 5}) != 0) continue;
        if (bmodel(uint32_t(i)) == 0) bmodel(uint32_t(i)) = shared;
    }
    return at<uint32_t>(info, 0x10);
}

// the text in esi
DECOMP_FUNC(002775F0) {
    decomp::CG_SetObjectiveMessage(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the index in eax
DECOMP_FUNC(0027ADE0) {
    decomp::CG_ParseObjective(int32_t(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00277E70) {
    decomp::CG_DrawScreenBlackout();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00277ED0) {
    decomp::CG_ScreenFade();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027BF50) {
    decomp::CG_SizeDown_f();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027BF80) {
    decomp::CG_SizeUp_f();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027C3F0) {
    decomp::CG_CalcVrect();
    decomp::ReturnCdecl(ctx);
}

// colour in eax, then x, y, w, h
DECOMP_FUNC(00277BD0) {
    decomp::CG_FillRect(ctx.eax, decomp::ArgF(ctx, 0), decomp::ArgF(ctx, 1), decomp::ArgF(ctx, 2), decomp::ArgF(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// the name in edi; the slot in eax
DECOMP_FUNC(002ACB40) {
    ctx.eax = decomp::CG_WeaponSlotFromName(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the index in eax; the text in eax
DECOMP_FUNC(0027CC80) {
    ctx.eax = decomp::CG_GetHudElemText(int32_t(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00276B90) {
    decomp::CG_SaveViewModelAnimTrees();
    decomp::ReturnCdecl(ctx);
}

// x, y, w, h and the material on the stack, the angle in xmm0; eax as the renderer's quad left it
DECOMP_FUNC(0027CF40) {
    ctx.eax = decomp::CG_DrawRotatedPic(decomp::ArgF(ctx, 0), decomp::ArgF(ctx, 1), decomp::ArgF(ctx, 2),
                                        decomp::ArgF(ctx, 3), decomp::Arg(ctx, 4), ctx.xmm[0].f[0]);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027E0D0) {
    decomp::CG_PrevWeapon_f();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027E130) {
    decomp::CG_NextWeapon_f();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027C220) {
    decomp::CG_Weapon_f();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027E190) {
    decomp::CG_AltWeapon_f();
    decomp::ReturnCdecl(ctx);
}

// the count in eax
DECOMP_FUNC(0027A240) {
    ctx.eax = decomp::CG_GetGrenadeAmmoCount();
    decomp::ReturnCdecl(ctx);
}

// the anim tree in esi, the weapon in edi; the answer in al
DECOMP_FUNC(00276C70) {
    ctx.eax = decomp::CG_ViewWeaponAnimsFinished(ctx.esi, ctx.edi, ctx.ecx, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the def in eax
DECOMP_FUNC(002BC750) {
    ctx.eax = decomp::CG_GetCurrentWeaponDef();
    decomp::ReturnCdecl(ctx);
}

// the fraction's float in ecx; the answer in eax
DECOMP_FUNC(002765F0) {
    ctx.eax = decomp::CG_GetAdsOverlayFraction(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the element in eax (ecx 0 and xmm0 cleared after, as the game's code leaves them)
DECOMP_FUNC(002F6080) {
    decomp::HudElem_SetDefaults(ctx.eax);
    ctx.ecx = 0;
    ctx.xmm[0] = X86Xmm{};
    decomp::ReturnCdecl(ctx);
}

// the index in eax (ecx the element or past the last, edx 0, xmm0 cleared when one was found)
DECOMP_FUNC(002F6160) {
    const int32_t index = decomp::HudElem_Alloc();
    ctx.eax = uint32_t(index), ctx.edx = 0;
    if (index >= 0) {
        ctx.ecx = 0x0094CC88 + uint32_t(index) * 0x7C;
        ctx.xmm[0] = X86Xmm{};
    } else {
        ctx.ecx = 16 * 0x7C;
    }
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0024AD30) {
    decomp::HudElem_ClearAll();
    ctx.eax = 0, ctx.ecx = 0;
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00284B90) {
    ctx.eax = decomp::CG_DrawHudElems();
    decomp::ReturnCdecl(ctx);
}

// the rumble system in edx, the id on the stack (ret 4); the answer in al
DECOMP_FUNC(00298C50) {
    ctx.eax = decomp::Rumble_IsActive(ctx.edx, decomp::Arg(ctx, 0), ctx.ecx, ctx.edx);
    ctx.esp += 4 + 4;
}

// the weapon in esi; eax 1 when selected
DECOMP_FUNC(002CDE20) {
    ctx.eax = decomp::CG_SelectWeapon(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the anim tree in ecx; the answer in al
DECOMP_FUNC(00276BD0) {
    ctx.eax = decomp::CG_ViewWeaponAnimsInactive(ctx.ecx, ctx.eax, ctx.ecx, ctx.edx, ctx.xmm[1]);
    ctx.xmm[0] = X86Xmm{};
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027C170) {
    decomp::CG_WeaponSlot_f();
    decomp::ReturnCdecl(ctx);
}

// forward in eax, need_ammo in ebx; eax 1 when a weapon was selected
DECOMP_FUNC(0027C060) {
    ctx.eax = decomp::CG_CycleWeaponSlot(ctx.eax, ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00285DA0) {
    ctx.eax = decomp::CG_LoadViewModelAnimTrees();
    decomp::ReturnCdecl(ctx);
}

// the index in eax; kind and seconds on the stack
DECOMP_FUNC(002FB500) {
    decomp::HudElem_SetTimerKind(ctx.eax, int32_t(decomp::Arg(ctx, 0)), decomp::ArgF(ctx, 1), ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// the index in eax; kind, name, seconds, fade, width and height on the stack
DECOMP_FUNC(00301D30) {
    using decomp::Arg;
    decomp::HudElem_SetShaderTimer(ctx.eax, int32_t(Arg(ctx, 0)), Arg(ctx, 1), decomp::ArgF(ctx, 2), decomp::ArgF(ctx, 3),
                                   Arg(ctx, 4), Arg(ctx, 5));
    decomp::ReturnCdecl(ctx);
}

// forward in eax; need ammo on the stack
DECOMP_FUNC(0027BFB0) {
    ctx.eax = decomp::CG_CycleOwnedWeapon(ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// no arguments (the game reads two words of its stack, see above)
DECOMP_FUNC(002793F0) {
    decomp::CG_CheckAmmo(ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the layout in eax; the text and the element on the stack
DECOMP_FUNC(00277700) {
    decomp::CG_DrawHudElemAlignedText(ctx.eax, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the weapon model in esi
DECOMP_FUNC(00278D80) {
    ctx.eax = decomp::CG_ShareWeaponTagBModels(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// AtExit_ReleaseScriptString_975810: at exit, the HUD's objective message (a script string at 0x975810) released by
// the game's jmp to ScriptString_Release (ecx the string), at the caller's depth: its return address in the dead
// return slot, put back after; eax, ecx and edx as the release leaves them
DECOMP_FUNC(00379B20) {
    const uint32_t return_slot = kernel::R32(ctx.esp);
    ctx.esp += 4;
    decomp::CallLeave(0x0011D640, {{&X86Context::ecx, 0x00975810}}, {});
    ctx.esp -= 4;
    kernel::W32(ctx.esp, return_slot);
    decomp::ReturnCdecl(ctx);
}

// CG_TimeSeconds (002A7D80): the client time (0x97253C) in seconds, in xmm0
void CG_TimeSeconds(X86Context& c) {
    c.xmm[0].f[0] = float(int32_t(R32(0x97253Cu)));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);
    return Ret(c);
}

DECOMP_FUNC(002A7D80) { decomp::CG_TimeSeconds(ctx); }

// the string in edx
DECOMP_FUNC(002C0120) {
    ctx.eax = uint32_t(decomp::Loc_CountChars(ctx.edx));
    decomp::ReturnCdecl(ctx);
}

// CG_EmptyUnused_28BB20 (0028BB20)
void CG_EmptyUnused_28BB20(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_28BB30 (0028BB30)
void CG_EmptyUnused_28BB30(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_28BB40 (0028BB40)
void CG_EmptyUnused_28BB40(X86Context& c) {
    return Ret(c);
}

DECOMP_FUNC(0028BB20) { decomp::CG_EmptyUnused_28BB20(ctx); }

DECOMP_FUNC(0028BB30) { decomp::CG_EmptyUnused_28BB30(ctx); }

DECOMP_FUNC(0028BB40) { decomp::CG_EmptyUnused_28BB40(ctx); }

// CG_LerpEntityAngles (00279800): an entity's (eax) angles from +0x44 to +0x50 taken the short way round and
// interpolated by the frame fraction (0x972530) into +0x70 (in: EAX)
void CG_LerpEntityAngles(X86Context& c) {
    float fa = 0, fb = 0;
    LoadSS(c, 0, R32(c.eax + 0x50u));
    LoadSS(c, 1, R32(c.eax + 0x44u));
    LoadSS(c, 3, R32(0x83EB60u));
    LoadSS(c, 2, R32(0x972530u));
    c.xmm[4] = c.xmm[0];
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];
    fa = c.xmm[4].f[0]; fb = c.xmm[3].f[0];
    LoadSS(c, 4, R32(0x83EBCCu));
    if (fa > fb) {
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];
    }
    LoadSS(c, 5, R32(0x83EBD0u));
    c.xmm[6] = c.xmm[0];
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[1].f[0];
    if (c.xmm[5].f[0] > c.xmm[6].f[0]) {
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.eax + 0x70u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x54u));
    LoadSS(c, 1, R32(c.eax + 0x48u));
    c.xmm[6] = c.xmm[0];
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[1].f[0];
    if (c.xmm[6].f[0] > c.xmm[3].f[0]) {
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];
    }
    c.xmm[6] = c.xmm[0];
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[1].f[0];
    if (c.xmm[5].f[0] > c.xmm[6].f[0]) {
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.eax + 0x74u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x58u));
    LoadSS(c, 1, R32(c.eax + 0x4Cu));
    c.xmm[6] = c.xmm[0];
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[1].f[0];
    if (c.xmm[6].f[0] > c.xmm[3].f[0]) {
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];
    }
    c.xmm[3] = c.xmm[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];
    if (c.xmm[5].f[0] > c.xmm[3].f[0]) {
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.eax + 0x78u, c.xmm[0].u[0]);
    return Ret(c);
}

DECOMP_FUNC(00279800) { decomp::CG_LerpEntityAngles(ctx); }

// st(i) of the x87 stack
inline double& ST_cg_small6(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// CG_PredictPlayerStateThunk (0028B330): a jump to CG_PredictPlayerState
void CG_PredictPlayerStateThunk(X86Context& c) {
    return Jump(c, 0x0028ACC0);
}

DECOMP_FUNC(0028B330) { decomp::CG_PredictPlayerStateThunk(ctx); }
