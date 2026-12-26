// Reference only, not compiled: the readable versions of functions of src/decomp/server/sv.cpp. What runs is the exact version,
// written to the original's registers, under the same address (DECOMP_FUNC) in src/decomp.

// SV_CapsuleTrace (actor movement and path traces): the world part through CM_CandidateCapsuleTrace into a local
// 0x40-byte result in the game's frame, its entity number the world's (0x0095f534 +8, +0x224) unless the fraction is
// 1. A fraction of 0 is the answer; else SV_Trace's entity part: a move clip block in the frame (half-size box -hs, hs,
// hs + 0x0082e640, the centered start and end, the trace, the pass entity, its owner (+0x1a0 of its record, read
// without a null check), the content mask, capsule 1) through 0x002e88d0 over the sector tree 0x00935664; a nearer
// entity hit moves endpos to start + (end - start) times its fraction. The clip's trace is the answer
void SV_CapsuleTrace(uint32_t arg0, uint32_t arg1, uint32_t results, uint32_t start, uint32_t mins, uint32_t maxs,
                     uint32_t end, uint32_t pass, uint32_t mask) {
    KeepEsp keep;
    const uint32_t sp = ((t_ctx->esp - 4) & ~15u) - 0x110;
    const uint32_t world = sp + 0xD0, clip = sp + 0x30, trace = sp + 0x80;
    for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(world, i) = 0;
    t_ctx->esp = sp;
    CallRegs(kCandidateCapsuleTrace, {{&X86Context::eax, maxs}, {&X86Context::ecx, mins}, {&X86Context::ebx, start}},
             {arg0, arg1, world, end, mask});
    const float frac = at<float>(world, 0x20);
    at<uint32_t>(world, 0x30) =
        frac == g(0x0083EB20) ? 0 : at<uint32_t>(at<uint32_t>(title_global<uint32_t>(0x0095F534), 8), 0x224);
    if (frac == g(0x0083EAFC)) {
        for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(results, i) = at<uint32_t>(world, i);
        return;
    }
    at<uint32_t>(clip, 0x94) = 0;
    for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(trace, i) = at<uint32_t>(world, i);
    at<uint32_t>(clip, 0x98) = mask;
    at<uint32_t>(clip, 0x90) = pass;
    at<uint32_t>(clip, 0x9C) = 1;
    if (pass) {
        const uint32_t index = pass & 0xFFF;
        uint32_t ent = 0;
        if (int32_t(index) < 0x540 && (pass >> 12) == title_global<uint32_t>(0x0097A96C + index * 8))
            ent = title_global<uint32_t>(0x0097A968 + index * 8);
        at<uint32_t>(clip, 0x94) = at<uint32_t>(ent, 0x1A0);
    }
    for (uint32_t k = 0; k < 4; k++) {
        const float size = at<float>(maxs, k * 4) - at<float>(mins, k * 4);
        const float hs = size * g(0x0083EB24);
        at<float>(clip, k * 4) = std::bit_cast<float>(Bits(hs) ^ title_global<uint32_t>(0x0082E0B0 + k * 4));
        at<float>(clip, 0x10 + k * 4) = hs;
        at<float>(clip, 0x20 + k * 4) = hs + g(0x0082E640 + k * 4);
        const float sum = at<float>(maxs, k * 4) + at<float>(mins, k * 4);
        const float offs = sum * g(0x0083EB24);
        at<float>(clip, 0x30 + k * 4) = at<float>(start, k * 4) + offs;
        at<float>(clip, 0x40 + k * 4) = at<float>(end, k * 4) + offs;
    }
    Call(0x002E88D0, {clip, 0x00935664, 0, at<uint32_t>(trace, 0x20), clip + 0x30, clip + 0x40});
    const float hit = at<float>(trace, 0x20);
    if (at<float>(world, 0x20) > hit) {
        for (uint32_t k = 0; k < 4; k++) {
            const float d = at<float>(end, k * 4) - at<float>(start, k * 4);
            const float step = hit * d;
            at<float>(trace, k * 4) = at<float>(start, k * 4) + step;
        }
    }
    for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(results, i) = at<uint32_t>(trace, i);
}

// a constant 4-vector (a, a, b, a) built on the frame and stored with movaps; xmm0 the vector, xmm1 b
void StaticInit_Vec4(uint32_t to, uint32_t a_va, uint32_t b_va) {
    X86Context& ctx = *t_ctx;
    const uint32_t a = title_global<uint32_t>(a_va), b = title_global<uint32_t>(b_va);
    const uint32_t v[4] = {a, a, b, a};
    for (uint32_t i = 0; i < 4; i++) title_global<uint32_t>(to + i * 4) = v[i], ctx.xmm[0].u[i] = v[i];
    ctx.xmm[1].u[0] = b;
    ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
}

// all on the stack: two words for the world part, results, start, mins, maxs, end, pass entity, content mask
DECOMP_FUNC(002E95B0) {
    decomp::SV_CapsuleTrace(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3),
                            decomp::Arg(ctx, 4), decomp::Arg(ctx, 5), decomp::Arg(ctx, 6), decomp::Arg(ctx, 7),
                            decomp::Arg(ctx, 8));
    decomp::ReturnCdecl(ctx);
}

// the constant 4-vectors at 0x00960110 and 0x0095ff70
DECOMP_FUNC(003767B0) {
    decomp::StaticInit_Vec4(0x00960110, 0x0083F1F4, 0x0083F180);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(003767F0) {
    decomp::StaticInit_Vec4(0x0095FF70, 0x00830C1C, 0x0083ECDC);
    decomp::ReturnCdecl(ctx);
}

// SV_AddServerCommand: a reliable command's text put into a client's command buffer (buffer: its size +4, base +8,
// the slots' text pointers +0xc and lengths +0x10, the write cursor +0x14) for slot: the cursor goes back to the
// base when the text would run past the end; when the bytes there are not all free (0), the first run of len + 1
// free bytes (at the base or after a 0) is searched from the base, an overflow error (Com_Error 1, 0x00832d10) when
// none is found (and for a buffer of size 0); the text is copied with each '%' made '.', then a 0, and the cursor
// moved past it. ecx comes back as the length (the game keeps it in the slot it saved ecx in), edx the text pointers
void SV_AddServerCommand(uint32_t buffer, uint32_t slot, uint32_t text) {
    X86Context& ctx = *t_ctx;
    if (!at<uint32_t>(buffer, 4)) CallScratch(0x002938F0, {}, {1, 0x00832D10});
    uint32_t len = 0;
    while (at<uint8_t>(text + len, 0)) len++;
    const uint32_t base = at<uint32_t>(buffer, 8);
    if (int32_t(len - base + at<uint32_t>(buffer, 0x14) + 1) >= int32_t(at<uint32_t>(buffer, 4)))
        at<uint32_t>(buffer, 0x14) = base;
    if (len) {
        uint32_t p = at<uint32_t>(buffer, 0x14), left = len;
        while (left && !at<uint8_t>(p, 0)) left--, p++;
        if (left && int32_t(at<uint32_t>(buffer, 4)) > 0) {
            int32_t i = 0;
            uint32_t q = base;
            do {
                if (!at<uint8_t>(q, 0) && (i == 0 || !at<uint8_t>(q - 1, 0))) {
                    const int32_t last = int32_t(at<uint32_t>(buffer, 4)) - 1;
                    uint32_t run = 0;
                    while (i < last && int32_t(run) < int32_t(len + 1) && !at<uint8_t>(q + run, 0)) {
                        i++, run++;
                        if (!(i < int32_t(at<uint32_t>(buffer, 4)) - 1)) break;
                    }
                    if (run == len + 1) {
                        at<uint32_t>(buffer, 0x14) = q;
                        break;
                    }
                    if (i == last) CallScratch(0x002938F0, {}, {1, 0x00832D10});
                    q = at<uint32_t>(buffer, 8) + uint32_t(i);
                }
                i++, q++;
            } while (i < int32_t(at<uint32_t>(buffer, 4)));
        }
    }
    at<uint32_t>(at<uint32_t>(buffer, 0xC) + slot * 4, 0) = at<uint32_t>(buffer, 0x14);
    at<uint32_t>(at<uint32_t>(buffer, 0x10) + slot * 4, 0) = len;
    for (uint32_t i = 0; i < len; i++) {
        const uint32_t dst = at<uint32_t>(at<uint32_t>(buffer, 0xC) + slot * 4, 0) + i;
        const uint8_t c = at<uint8_t>(text + i, 0);
        at<uint8_t>(dst, 0) = c;
        if (c == '%') at<uint8_t>(dst, 0) = '.';
    }
    at<uint8_t>(at<uint32_t>(at<uint32_t>(buffer, 0xC) + slot * 4, 0) + len, 0) = 0;
    at<uint32_t>(buffer, 0x14) = at<uint32_t>(buffer, 0x14) + len + 1;
    ctx.eax = buffer, ctx.ecx = len, ctx.edx = at<uint32_t>(buffer, 0xC);
}

// the buffer in eax; the slot and the text on the stack
DECOMP_FUNC(002AF3D0) {
    decomp::SV_AddServerCommand(ctx.eax, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// SV_EndGameFrame: with a server static, VM_Call(gvm, 0x15), SV_SendClientMessages (0x002e4750, the static in
// ebx), 0x0092f548 = 0. eax as the game leaves it
uint32_t SV_EndGameFrame() {
    if (!title_global<uint32_t>(kServerStatic)) return 0;
    // the game saves ebx first: VM_Call sees it above its command, and SV_SendClientMessages runs below it
    struct EspGuard {
        uint32_t entry = t_ctx->esp;
        ~EspGuard() { t_ctx->esp = entry; }
    } keep;
    t_ctx->esp -= 4;
    at<uint32_t>(t_ctx->esp, 0) = t_ctx->ebx;
    CallReg(&X86Context::edx, title_global<uint32_t>(kGvm), kVmCall, {0x15});
    const uint32_t r = CallReg(&X86Context::ebx, title_global<uint32_t>(kServerStatic), 0x002E4750, {});
    title_global<uint32_t>(0x0092F548) = 0;
    return r;
}

// SV_ClipHandleForEntity: the entity's clip model (+0xdc), else the temporary box model of its bounds (+0xe0
// mins, +0xf0 maxs, contents +0x134; a capsule when +0xd4 has 0x200)
uint32_t SV_ClipHandleForEntity(uint32_t ent) {
    const uint32_t model = at<uint32_t>(ent, 0xDC);
    if (model) return model;
    const uint32_t capsule = (at<uint32_t>(ent, 0xD4) & 0x200) ? 1u : 0u;
    return CallRegs(0x002CCC50, {{&X86Context::eax, ent + 0xF0}, {&X86Context::edx, capsule}},
                    {ent + 0xE0, at<uint32_t>(ent, 0x134)});
}

// SV_ShutdownGameProgs: with a game module, VM_Call(gvm, 1, 0), its record cleared (Com_Memset 0x8c bytes) and
// 0x0095f514 and gvm set to 0; eax as the game leaves it (the caller's eax when there is none)
uint32_t SV_ShutdownGameProgs(uint32_t eax) {
    if (!title_global<uint32_t>(kGvm)) return eax;
    CallReg(&X86Context::edx, title_global<uint32_t>(kGvm), kVmCall, {1, 0});
    // the clear's arguments are pushed above the VM_Call's, which the game removes together after
    const uint32_t r = CallScratch(0x002971A0, {}, {title_global<uint32_t>(kGvm), 0, 0x8C, 1, 0});
    title_global<uint32_t>(0x0095F514) = 0;
    title_global<uint32_t>(kGvm) = 0;
    return r;
}

// SV_UpdateInfoConfigstrings: 0x002ab560(1), then the server info (Cvar_InfoString 0x00299630 of the cvars with flag
// 4) into configstring 0 and the system info (Cvar_InfoString_Big 0x002995f0, flag 8) into configstring 1
// (SV_SetConfigstring 0x002bfd80) when 0x009403ec (cvar_modifiedFlags) has those flags, each flag cleared after;
// then VM_Call(gvm, 0xa, arg). eax as VM_Call leaves it
uint32_t SV_UpdateInfoConfigstrings(uint32_t arg) {
    Call(0x002AB560, {1});
    uint32_t& modified = title_global<uint32_t>(0x009403EC);
    if (title_global<uint8_t>(0x009403EC) & 4) {
        Call(0x002BFD80, {0, CallReg(&X86Context::edi, 4, 0x00299630, {})});
        modified &= ~4u;
    }
    if (title_global<uint8_t>(0x009403EC) & 8) {
        Call(0x002BFD80, {1, CallReg(&X86Context::edi, 8, 0x002995F0, {})});
        modified &= ~8u;
    }
    return CallReg(&X86Context::edx, title_global<uint32_t>(kGvm), kVmCall, {0x0A, arg});
}

// SV_GetConfigstring: configstring index (0 to 0x3ff) copied into buffer, at most size - 1 characters and a 0 (from
// a null text when it is not set); errors (Com_Error) for a size below 1 or an index out of range. eax as strncpy
// leaves it
uint32_t SV_GetConfigstring(int32_t index, int32_t size, uint32_t buffer) {
    if (size < 1) Call(kComError, {1, 0x00832D58, uint32_t(size)});
    if (index < 0 || index >= 0x400) Call(kComError, {1, 0x00832D34, uint32_t(index)});
    const uint32_t cs = title_global<uint32_t>(kConfigstrings + uint32_t(index) * 4);
    const uint32_t r = CallScratch(kStrncpy, {}, {buffer, cs ? cs + 6 : 0u, uint32_t(size - 1)});
    at<uint8_t>(buffer, uint32_t(size - 1)) = 0;
    return r;
}

// SV_SendServerCommand: the command printed (vsprintf 0x001eea95) into a 0x800-byte buffer on the stack and added to
// the client's reliable commands (SV_AddServerCommand 0x002af3d0, the client in eax, its sequence +0x18 stepped and
// taken modulo 0x40); a null client sends it to the server static's client when that is active (its +0 is 1).
// entry is the game's esp at the call (the format and its arguments above it). eax as the game leaves it
uint32_t SV_SendServerCommand(uint32_t client, uint32_t entry) {
    struct EspGuard {
        uint32_t esp = t_ctx->esp;
        ~EspGuard() { t_ctx->esp = esp; }
    } keep;
    t_ctx->esp = entry - 0x800;
    const uint32_t buffer = t_ctx->esp;
    CallScratch(0x001EEA95, {}, {buffer, kernel::R32(entry + 4), entry + 8});
    if (!client) {
        client = title_global<uint32_t>(kServerStatic);
        if (at<uint32_t>(client, 0) != 1) return client;
    }
    const uint32_t seq = at<uint32_t>(client, 0x18) + 1;
    at<uint32_t>(client, 0x18) = seq;
    return CallScratch(0x002AF3D0, {{&X86Context::eax, client}}, {seq & 0x3F, buffer});
}

// SV_ClientCommand: a client's command read from the message (its sequence, MSG_ReadLong, and its text,
// MSG_ReadString); when the sequence is newer than the client's last (+0x60), the game module runs it in single
// player (0x00964cd4 = 2: Cmd_TokenizeString 0x002aa8b0, then VM_Call(gvm, 5, client number +0x164)), and the
// sequence and text (+0x64, 0x100 bytes, Com_sprintf "%s") are kept. Returns 1
uint32_t SV_ClientCommand(uint32_t msg, uint32_t client) {
    X86Context& c = *t_ctx;
    GuestPush saved({c.ebx, c.esi, c.edi});
    const uint32_t seq = CallEax(0x002AA5B0, msg, {});
    const uint32_t s = CallReg(&X86Context::edi, msg, 0x002AA4F0, {});
    if (int32_t(at<uint32_t>(client, 0x60)) >= int32_t(seq)) return 1;
    if (title_global<uint32_t>(0x00964CD4) == 2) {
        GuestPush arg({0});  // Cmd_TokenizeString's argument, left on the stack under VM_Call's
        CallEax(0x002AA8B0, s, {});
        CallReg(&X86Context::edx, title_global<uint32_t>(kGvm), kVmCall, {5, at<uint32_t>(client, 0x164)});
    }
    at<uint32_t>(client, 0x60) = seq;
    CallRegs(0x002A9460, {{&X86Context::ebx, seq}, {&X86Context::esi, 0x100}, {&X86Context::edi, client + 0x64}},
             {kPercentS, s});
    return 1;
}

// SV_AreaEntities: the entities in the box mins to maxs (4 floats each) whose contents match contentmask, at most
// maxcount into list, gathered by SV_AreaEntities_r (0x002c72e0) from the sector tree at 0x00935664; returns their
// count. The query record is 16-aligned on the stack: mins +0x10, maxs +0x20, list +0x30, count +0x34, maxcount
// +0x38, contentmask +0x3c
uint32_t SV_AreaEntities(uint32_t mins, uint32_t maxs, uint32_t list, uint32_t maxcount, uint32_t contentmask) {
    GuestArray<uint32_t, 0x10> parms({});
    const uint32_t p = parms.addr();
    for (uint32_t i = 0; i < 4; i++) {
        at<uint32_t>(p, 0x10 + i * 4) = at<uint32_t>(mins, i * 4);
        at<uint32_t>(p, 0x20 + i * 4) = at<uint32_t>(maxs, i * 4);
    }
    at<uint32_t>(p, 0x30) = list;
    at<uint32_t>(p, 0x34) = 0;
    at<uint32_t>(p, 0x38) = maxcount;
    at<uint32_t>(p, 0x3C) = contentmask;
    Call(0x002C72E0, {0x00935664, p});
    return at<uint32_t>(p, 0x34);
}

// SV_ClearAcknowledgedCommands: a client's reliable commands (texts +0xc, lengths +0x10, 0x40 of them) cleared
// back from the one before its sequence (+0x1c) until the sequence's own slot or an empty one: each text's bytes
// zeroed and its pointer and length set to 0. Nothing when the client has none (+4). eax as the game leaves it
uint32_t SV_ClearAcknowledgedCommands(uint32_t client) {
    if (!at<uint32_t>(client, 4)) return 0;
    const uint32_t seq = at<uint32_t>(client, 0x1C);
    const int32_t stop = int32_t(seq & 0x3F);
    int32_t i = int32_t((seq - 1) & 0x3F);
    uint32_t texts = at<uint32_t>(client, 0x0C);
    uint32_t text = at<uint32_t>(texts, uint32_t(i) * 4);
    while (text) {
        const uint32_t len = at<uint32_t>(at<uint32_t>(client, 0x10), uint32_t(i) * 4);
        for (uint32_t n = 0; n < len; n++) at<uint8_t>(text, n) = 0;
        texts = at<uint32_t>(client, 0x0C);
        at<uint32_t>(texts, uint32_t(i) * 4) = 0;
        at<uint32_t>(at<uint32_t>(client, 0x10), uint32_t(i) * 4) = 0;
        if (--i < 0) i = 0x3F;
        if (i == stop) break;
        texts = at<uint32_t>(client, 0x0C);
        text = at<uint32_t>(texts, uint32_t(i) * 4);
    }
    return texts;
}

// SV_WriteSnapshotToClient: the snapshot written to the message (data +4, its write count +0xc): the byte 7, the
// game module's restart state (VM_Call(gvm, 0x13), 4 bytes, low first) and the byte at 0x00927e88. eax the last
// byte's place, as the game leaves it
uint32_t SV_WriteSnapshotToClient(uint32_t msg) {
    auto put = [&](uint8_t b) {
        const uint32_t n = at<uint32_t>(msg, 0x0C);
        at<uint8_t>(at<uint32_t>(msg, 4), n) = b;
        at<uint32_t>(msg, 0x0C) = n + 1;
        return n;
    };
    put(7);
    const uint32_t state = CallReg(&X86Context::edx, title_global<uint32_t>(kGvm), kVmCall, {0x13});
    put(uint8_t(state));
    put(uint8_t(state >> 8));
    put(uint8_t(state >> 16));
    put(uint8_t(state >> 24));
    return put(title_global<uint8_t>(0x00927E88));
}

// SV_SetBrushModel: an entity's brush model by its index (+6, a word): none for 0, the world's (0x0095f504) for
// 0x1fe and 0x1ff, else the index looked up in the model handle +0x220 (or the level's, 0x0095f638 +0x34, for -1)
// by 0x002afb10 (the table 0x0095f500 in ebx); its bounds (CM_ModelBounds 0x002b2790) become the entity's mins
// +0xe0 and maxs +0xf0, the model +0xdc, the contents +0x134 -1, then SV_LinkEntity (0x002d7fe0, the entity in edi).
// The index is a word, so the game's error for a negative one never runs. eax as SV_LinkEntity leaves it
uint32_t SV_SetBrushModel(uint32_t ent) {
    uint32_t handle = at<uint32_t>(ent, 0x220);
    const uint32_t index = at<uint16_t>(ent, 6);
    if (handle == 0xFFFFFFFFu) handle = at<uint32_t>(title_global<uint32_t>(0x0095F638), 0x34);
    uint32_t model;
    if (index == 0) model = 0;
    else if (index == 0x1FF || index == 0x1FE) model = title_global<uint32_t>(0x0095F504);
    else
        model = CallRegs(0x002AFB10, {{&X86Context::ebx, title_global<uint32_t>(0x0095F500)},
                                      {&X86Context::ecx, handle}, {&X86Context::eax, index}}, {});
    CallRegs(0x002B2790, {{&X86Context::eax, ent + 0xF0}, {&X86Context::ecx, ent + 0xE0}, {&X86Context::edx, model}},
             {});
    at<uint32_t>(ent, 0xDC) = model;
    at<uint32_t>(ent, 0x134) = 0xFFFFFFFFu;
    return CallScratch(0x002D7FE0, {{&X86Context::edi, ent}}, {});
}

// SV_LinkStaticModelToSector: a static model linked into the world sector that holds it (its list +0x14, the
// model's next +0xdc), walking down from the root sector (0x00935664) while the model's bounds (mins +0xa0, maxs
// +0xac) lie on one side of a sector's split (axis +0, distance +0xc): every sector passed gets the model's contents
// (+0x68 then +0x40) or'ed into its own (+4), and the world's bounds in x and y (0x0095f6b8 +0x64 mins, +0x70 maxs)
// are cut down to the side taken. Then 0x002b1f70 (the sector in edi) gets those mins and maxs. eax as it leaves it
uint32_t SV_LinkStaticModelToSector(uint32_t model) {
    constexpr uint32_t kEmpty = 0x0093568C;
    const uint32_t world = title_global<uint32_t>(0x0095F6B8);
    const uint32_t contents = at<uint32_t>(at<uint32_t>(model, 0x68), 0x40);
    // maxs x, y then mins x, y, as the game's frame holds them
    GuestArray<float, 4> box({at<float>(world, 0x70), at<float>(world, 0x74), at<float>(world, 0x64),
                              at<float>(world, 0x68)});
    const uint32_t maxs = box.addr(), mins = box.addr() + 8;
    uint32_t sector = 0x00935664;
    for (;;) {
        at<uint32_t>(sector, 4) |= contents;
        const float dist = at<float>(sector, 0x0C);
        const uint32_t axis = at<uint32_t>(sector, 0);
        uint32_t next;
        if (at<float>(model, 0xA0 + axis * 4) > dist) {
            at<float>(mins, axis * 4) = dist;
            next = at<uint32_t>(sector, 0x1C);
        } else if (dist > at<float>(model, 0xAC + axis * 4)) {
            at<float>(maxs, axis * 4) = dist;
            next = at<uint32_t>(sector, 0x20);
        } else {
            break;
        }
        if (next == kEmpty) break;
        sector = next;
    }
    at<uint32_t>(model, 0xDC) = at<uint32_t>(sector, 0x14);
    at<uint32_t>(sector, 0x14) = model;
    return CallReg(&X86Context::edi, sector, 0x002B1F70, {mins, maxs});
}

// SV_UpdateServerCommandsToClient: the reliable commands the client has not acknowledged (+0x1c) up to its last
// (+0x18) written to the message: for each the byte 5, its sequence (4 bytes, low first) and its text
// (MSG_WriteString 0x002b1b60, the string in eax and the message in ebx; the text +0xc of its slot modulo 0x40, or
// the empty string at 0x008fef0c when the client has no commands +4 or the slot's length +0x10 is 0); then the last
// sent (+0x20) is the last. eax as the game leaves it
uint32_t SV_UpdateServerCommandsToClient(uint32_t msg, uint32_t client) {
    uint32_t i = at<uint32_t>(client, 0x1C) + 1;
    if (int32_t(i) > int32_t(at<uint32_t>(client, 0x18))) {
        at<uint32_t>(client, 0x20) = at<uint32_t>(client, 0x18);
        return i;
    }
    X86Context& c = *t_ctx;
    GuestPush saved({i, c.ebx, c.ebp, c.edi});  // the sequence's slot and the saved registers
    const uint32_t none = title_global<uint32_t>(0x008FEF0C);
    auto put = [&](uint8_t b) {
        const uint32_t n = at<uint32_t>(msg, 0x0C);
        at<uint8_t>(at<uint32_t>(msg, 4), n) = b;
        at<uint32_t>(msg, 0x0C) = n + 1;
    };
    do {
        put(5);
        put(uint8_t(i));
        put(uint8_t(i >> 8));
        put(uint8_t(i >> 16));
        put(uint8_t(i >> 24));
        const uint32_t slot = i & 0x3F;
        uint32_t text = none;
        if (at<uint32_t>(client, 4) && at<uint32_t>(at<uint32_t>(client, 0x10), slot * 4))
            text = at<uint32_t>(at<uint32_t>(client, 0x0C), slot * 4);
        CallRegs(0x002B1B60, {{&X86Context::eax, text}, {&X86Context::ebx, msg}, {&X86Context::ebp, none}}, {});
        i++;
    } while (int32_t(i) <= int32_t(at<uint32_t>(client, 0x18)));
    const uint32_t last = at<uint32_t>(client, 0x18);
    at<uint32_t>(client, 0x20) = last;
    return last;
}

// SV_AreaEntities_r: the entities of a sector and the sectors below it gathered into the query record (see
// SV_AreaEntities) when their contents (+8 a sector's, +0x64 an entity's) meet its mask (+0x3c): an entity whose
// bounds (+0x30 mins, +0x40 maxs) overlap the query's box, every one of x, y and z by more than 0x0082e3c0 (packed:
// the larger of the two gaps compared below it), has its number (+0x154) added to the list until it is full; then
// the child +0x1c when the box reaches above the split (axis +0, distance +0xc), and the child +0x20 when it reaches
// below, by a loop
void SV_AreaEntities_r(uint32_t node, uint32_t parms) {
    const uint32_t mask = at<uint32_t>(parms, 0x3C);
    if (!(mask & at<uint32_t>(node, 8))) return;
    for (;;) {
        for (uint32_t e = at<uint32_t>(node, 0x10); e; e = at<uint32_t>(e, 0xE0)) {
            if (!(at<uint32_t>(e, 0x64) & at<uint32_t>(parms, 0x3C))) continue;
            uint32_t lanes = 0;
            for (uint32_t i = 0; i < 3; i++) {
                const float above = at<float>(e, 0x30 + i * 4) - at<float>(parms, 0x20 + i * 4);
                const float below = at<float>(parms, 0x10 + i * 4) - at<float>(e, 0x40 + i * 4);
                const float gap = below > above ? below : above;  // maxps: the second operand unless the first is greater
                if (gap < title_global<float>(0x0082E3C0 + i * 4)) lanes |= 1u << i;
            }
            if (lanes != 7) continue;
            const uint32_t count = at<uint32_t>(parms, 0x34);
            if (count == at<uint32_t>(parms, 0x38)) return;
            at<uint32_t>(at<uint32_t>(parms, 0x30), count * 4) = at<uint32_t>(e, 0x154);
            at<uint32_t>(parms, 0x34) = count + 1;
        }
        const uint32_t axis = at<uint32_t>(node, 0);
        if (at<float>(parms, 0x20 + axis * 4) > at<float>(node, 0x0C)) SV_AreaEntities_r(at<uint32_t>(node, 0x1C), parms);
        const uint32_t axis2 = at<uint32_t>(node, 0);
        if (!(at<float>(node, 0x0C) > at<float>(parms, 0x10 + axis2 * 4))) return;
        node = at<uint32_t>(node, 0x20);
        if (!(at<uint32_t>(node, 8) & at<uint32_t>(parms, 0x3C))) return;
    }
}

// SegmentMissesBounds: whether the segment from start (esi) to end misses the box [mins (eax), maxs (edi)]: each
// axis clips the entry and exit fractions, first against mins with its distances times 0x0083eb34, then against maxs
// (times 1); true as soon as both ends lie outside one plane or the entry passes the exit. The exit fraction starts
// as the caller's xmm4. The bounds go through the aligned frame; ecx, edx and xmm0 to xmm7 as the game leaves them
uint32_t SegmentMissesBounds(X86Context& ctx, uint32_t mins, uint32_t maxs, uint32_t start, uint32_t esp0) {
    X86Xmm* x = ctx.xmm;
    auto ss = [&](int r, float v) {
        x[r].f[0] = v;
        x[r].u[1] = x[r].u[2] = x[r].u[3] = 0;
    };
    at<uint32_t>(esp0, -4) = ctx.ebp;
    const uint32_t p = ((esp0 - 4) & ~15u) - 0x10;  // the bounds being clipped against
    const uint32_t end = at<uint32_t>(esp0, 4);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(p, i * 4) = at<uint32_t>(mins, i * 4);
    for (int i = 0; i < 4; i++) x[6].u[i] = 0;
    ss(5, g(0x0083EB34));
    ss(7, g(0x0083EC68));
    x[3] = x[6];
    ctx.edx = end - start;
    for (;;) {
        for (uint32_t i = 0; i < 3; i++) {
            ss(1, at<float>(start, i * 4));
            x[1].f[0] = x[1].f[0] - at<float>(p, i * 4);
            ctx.ecx = start + i * 4;
            ss(0, at<float>(end, i * 4));
            x[0].f[0] = x[0].f[0] - at<float>(p, i * 4);
            x[0].f[0] = x[0].f[0] * x[5].f[0];
            const bool out_end = x[0].f[0] > x[6].f[0];
            x[1].f[0] = x[1].f[0] * x[5].f[0];
            const bool out_start = x[1].f[0] > x[6].f[0];
            if (out_end) {
                if (out_start) return 1;
                x[2] = x[0];
                x[2].f[0] = x[2].f[0] - x[1].f[0];
                x[1] = x[2];
                x[0].f[0] = x[0].f[0] - x[7].f[0];
                x[1].f[0] = x[1].f[0] * x[3].f[0];
                if (!(x[0].f[0] > x[1].f[0])) continue;
                x[0].f[0] = x[0].f[0] / x[2].f[0];
                x[3] = x[0];
            } else {
                if (!out_start) continue;
                x[2] = x[0];
                x[2].f[0] = x[2].f[0] - x[1].f[0];
                x[1] = x[2];
                x[1].f[0] = x[1].f[0] * x[4].f[0];
                if (!(x[0].f[0] > x[1].f[0])) continue;
                x[0].f[0] = x[0].f[0] / x[2].f[0];
                x[4] = x[0];
            }
            if (x[3].f[0] >= x[4].f[0]) return 1;
        }
        ss(0, g(0x0083EB20));
        if (x[5].f[0] == x[0].f[0]) return 0;
        for (uint32_t i = 0; i < 4; i++) at<uint32_t>(p, i * 4) = at<uint32_t>(maxs, i * 4);
        x[5] = x[0];
    }
}

DECOMP_FUNC(002E6D80) {
    ctx.eax = decomp::SV_EndGameFrame();
    decomp::ReturnCdecl(ctx);
}

// easy, medium, hard
DECOMP_FUNC(002C5140) {
    ctx.eax = decomp::SetSkill(0x00832FE0, 2);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002C51A0) {
    ctx.eax = decomp::SetSkill(0x00832FE4, 1);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002C5200) {
    ctx.eax = decomp::SetSkill(0x0083300C, 0);
    decomp::ReturnCdecl(ctx);
}

// the entity in ecx
DECOMP_FUNC(002CF830) {
    ctx.eax = decomp::SV_ClipHandleForEntity(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the time on the stack
DECOMP_FUNC(002F2E40) {
    ctx.eax = decomp::SV_RunGameFrame(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the argument in ecx
DECOMP_FUNC(002A86E0) {
    ctx.eax = decomp::SV_GameRestartFrame(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002AF5E0) {
    ctx.eax = decomp::SV_ShutdownGameProgs(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the argument on the stack
DECOMP_FUNC(002C4E50) {
    ctx.eax = decomp::SV_UpdateInfoConfigstrings(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the index in eax, the size in esi, the buffer in edi
DECOMP_FUNC(002B8390) {
    ctx.eax = decomp::SV_GetConfigstring(int32_t(ctx.eax), int32_t(ctx.esi), ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the client in esi, the format and its arguments on the stack
DECOMP_FUNC(002BFD10) {
    ctx.eax = decomp::SV_SendServerCommand(ctx.esi, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the text in eax, the client handle on the stack
DECOMP_FUNC(002BFFD0) {
    ctx.eax = decomp::SV_GameSendServerCommand(ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the message in eax, the client in ecx
DECOMP_FUNC(002C0040) {
    ctx.eax = decomp::SV_ClientCommand(ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the mins in esi, the maxs in edx
DECOMP_FUNC(002AAE40) {
    ctx.eax = decomp::SV_AllocSector(ctx.esi, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the mins in ecx, the maxs in eax, the list, its size and the content mask on the stack
DECOMP_FUNC(002CC400) {
    using decomp::Arg;
    ctx.eax = decomp::SV_AreaEntities(ctx.ecx, ctx.eax, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// the client in esi
DECOMP_FUNC(002A8610) {
    ctx.eax = decomp::SV_ClearAcknowledgedCommands(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the message in esi
DECOMP_FUNC(002AF350) {
    ctx.eax = decomp::SV_WriteSnapshotToClient(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the entity in eax
DECOMP_FUNC(002D87A0) {
    ctx.eax = decomp::SV_SetBrushModel(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the entity in eax
DECOMP_FUNC(002AACB0) {
    ctx.eax = decomp::SV_UnlinkEntity(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the static model in ecx
DECOMP_FUNC(002BA910) {
    ctx.eax = decomp::SV_LinkStaticModelToSector(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the message in eax, the client in esi
DECOMP_FUNC(002B80F0) {
    ctx.eax = decomp::SV_UpdateServerCommandsToClient(ctx.eax, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the client in edx
DECOMP_FUNC(002E02C0) {
    ctx.eax = decomp::SV_BuildClientSnapshot(ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the client in ebx
DECOMP_FUNC(002E4750) {
    ctx.eax = decomp::SV_SendClientMessages(ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// the sector and the query record on the stack
DECOMP_FUNC(002C72E0) {
    decomp::SV_AreaEntities_r(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the point, passEntityNum and contentmask on the stack
DECOMP_FUNC(002E01A0) {
    using decomp::Arg;
    ctx.eax = decomp::SV_PointContents(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// the entity in esi, its mins and maxs on the stack
DECOMP_FUNC(002BA9D0) {
    ctx.eax = decomp::SV_LinkToSector(ctx.esi, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// mins in eax, maxs in edi, start in esi, end on the stack; the exit fraction starts as xmm4
DECOMP_FUNC(002C0F60) {
    ctx.eax = decomp::SegmentMissesBounds(ctx, ctx.eax, ctx.edi, ctx.esi, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// a block of size bytes from the zone heaps, cleared
uint32_t ZMallocCleared(uint32_t size) {
    const uint32_t block = CallScratch(kZMallocThunk, {}, {size});
    CallScratch(kComMemset, {}, {block, 0, size});
    return block;
}

// SV_AllocClientFrames: a client's frame records (in esi): count (in eax) frames of 0x180 bytes (+8, the size +4,
// the current frame +0x14 at the first) and two arrays of count words (+0x10, +0xc), all cleared
uint32_t SV_AllocClientFrames(X86Context& c, uint32_t frames, uint32_t count) {
    at<uint32_t>(frames, 4) = count * 0x180;
    at<uint32_t>(frames, 8) = ZMallocCleared(count * 0x180);
    at<uint32_t>(frames, 0x10) = ZMallocCleared(count * 4);
    const uint32_t third = ZMallocCleared(count * 4);
    (void)c;
    at<uint32_t>(frames, 0x0C) = third;
    at<uint32_t>(frames, 0x14) = at<uint32_t>(frames, 8);
    return at<uint32_t>(frames, 8);
}

// the frames in esi, the count in eax
DECOMP_FUNC(002AF580) {
    ctx.eax = decomp::SV_AllocClientFrames(ctx, ctx.esi, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the frames in esi
DECOMP_FUNC(002AF4F0) {
    decomp::SV_FreeClientFrames(ctx, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the sector in edi; the mins and maxs on the stack
DECOMP_FUNC(002B1F70) {
    decomp::SV_SplitSector(ctx.edi, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// SV_MapRestartComp_f (002C0100)
void SV_MapRestartComp_f(X86Context& c) {
    Push(c, 0x8DD1D8u);
    CallAt(c, 0x002FC2A0, 0x002C010A);
    W8(0x95F508u, uint8_t(0x1u));
    return Ret(c);
}

DECOMP_FUNC(002C0100) { decomp::SV_MapRestartComp_f(ctx); }

// the model's skeleton (+0x20) made when it has none ((bone count +0x2f) * 64 + 0x30 bytes of hunk, tagged with the
// source line `line`), the model's skeleton reset, then the entity's callback, if it has one, given a 4-word mask of
// `fill`. eax: the skeleton when there was one, else the callback's result or 0
uint32_t MakeSkeleton(uint32_t ent, uint32_t line, uint32_t fill) {
    const uint32_t model = at<uint32_t>(ent, 0x22C);
    if (at<uint32_t>(model, 0x20) != 0) return at<uint32_t>(model, 0x20);
    const uint32_t size = (uint32_t(at<uint8_t>(model, 0x2F)) << 6) + 0x30;
    Call(kDObjSetSkeleton, {model, Call(kHunkAlloc, {size, 0x0083534C, 0x00832E14, line})});
    GuestArray<uint32_t, 4> mask({fill, fill, fill, fill});
    if (const uint32_t m = at<uint32_t>(ent, 0x22C); m != 0) Call(kDObjResetSkeleton, {m});
    const uint32_t callback = at<uint32_t>(ent, 0x34C);
    if (callback == 0) return 0;
    return CallRegs(title_global<uint32_t>(kSkeletonCallbacks + callback * 4),
                    {{&X86Context::eax, callback}, {&X86Context::ecx, mask.addr()}, {&X86Context::edi, ent}},
                    {ent, mask.addr()});
}

// SV_DObjCreateSkeleton: the entity in edi; a cleared mask
DECOMP_FUNC(002D7210) {
    ctx.eax = decomp::MakeSkeleton(ctx.edi, 0x2AD, 0);
    decomp::ReturnCdecl(ctx);
}

// SV_DObjEnsureSkeleton: the entity in edi; a mask of every bone
DECOMP_FUNC(002D7290) {
    ctx.eax = decomp::MakeSkeleton(ctx.edi, 0x2C7, 0xFFFFFFFFu);
    decomp::ReturnCdecl(ctx);
}

// SV_TraceStaticModel: a trace (tw: fraction +0x20; results its first 0x40 bytes) from start to end against one static
// model (its XModel +0x68, origin +0x90, axis +0xb8) for the contents mask. The model's skeleton is built on the
// stack (alloca: 64 bytes a bone of its first lod's skeleton, none when it has none), the segment taken into the
// model's space and traced (0x23d070) into a record on the frame that starts from the trace's fraction. On a hit
// (not below 0) the record's end position is start + (end - start) * fraction, its normal turned back into the world
// and normalized (__CIsqrt; left as it is when its length is exactly 0) and the record copied into the trace. The
// frame and the skeleton sit where the game's do, so the callees see the same stack
void SV_TraceStaticModel(uint32_t start, uint32_t model, uint32_t tw, uint32_t end, uint32_t mask, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t ebp = (entry - 8) & ~15u;
    const uint32_t trace = ebp - 0x60, ls = ebp - 0x1C, le = ebp - 0x10;
    at<uint32_t>(ebp, -0x30) = 0;
    at<uint32_t>(ebp, -0x2C) = 0;
    at<uint32_t>(trace, 0x20) = at<uint32_t>(tw, 0x20);
    const uint32_t xmodel = at<uint32_t>(model, 0x68);
    uint32_t lod = 0;
    while (!at<uint32_t>(xmodel, 0x24 + lod * 4)) lod++;
    const uint32_t skel = at<uint32_t>(at<uint32_t>(xmodel, 0x24 + lod * 4), 8);
    const uint32_t bones = skel ? at<uint32_t>(skel, 0x10) : 0;
    const uint32_t size = ((bones << 6) + 3) & ~3u;
    const uint32_t buf = ebp - 0x70 - size;
    at<uint32_t>(ebp, -4) = buf;
    SetXmmLow(0, at<float>(tw, 0x20));
    {
        GameEsp game(buf);
        CallScratch(0x0023DF00, {}, {xmodel, buf, 0});
    }
    const float ox = at<float>(model, 0x90), oy = at<float>(model, 0x94), oz = at<float>(model, 0x98);
    // a point into the model's space: (m[6] dz + m[3] dy) + m[0] dx and so on
    auto local = [&](uint32_t p, uint32_t out) {
        const float dx = at<float>(p, 0) - ox, dy = at<float>(p, 4) - oy, dz = at<float>(p, 8) - oz;
        for (uint32_t i = 0; i < 3; i++) {
            float a = at<float>(model, 0xD0 + i * 4) * dz;
            const float b = at<float>(model, 0xC4 + i * 4) * dy;
            a = a + b;
            const float c = at<float>(model, 0xB8 + i * 4) * dx;
            at<float>(out, i * 4) = a + c;
        }
    };
    local(start, ls);
    local(end, le);
    {
        // the registers as the game's last point leaves them
        const float dx = at<float>(end, 0) - ox, dy = at<float>(end, 4) - oy;
        SetXmmLow(0, dx);
        SetXmmLow(1, at<float>(model, 0xC0) * dx);
        SetXmmLow(2, at<float>(model, 0xCC) * dy);
        SetXmmLow(3, at<float>(le, 8));
        SetXmmLow(4, at<float>(model, 0xBC) * dx);
    }
    uint32_t hit;
    {
        GameEsp game(buf - 0xC);
        hit = CallScratch(0x0023D070, {}, {xmodel, trace, buf, ls, le, mask});
    }
    if (int32_t(hit) < 0) return;
    const float frac = at<float>(trace, 0x20);
    for (uint32_t i = 0; i < 3; i++) {
        float v = at<float>(end, i * 4) - at<float>(start, i * 4);
        v = v * frac;
        at<float>(trace, i * 4) = v + at<float>(start, i * 4);
    }
    const float nx = at<float>(trace, 0x10), ny = at<float>(trace, 0x14), nz = at<float>(trace, 0x18);
    float w[3];
    for (uint32_t i = 0; i < 3; i++) {
        float a = at<float>(model, 0xBC + i * 12) * ny;
        const float b = at<float>(model, 0xC0 + i * 12) * nz;
        a = a + b;
        const float c = at<float>(model, 0xB8 + i * 12) * nx;
        w[i] = a + c;
    }
    float sq = w[2] * w[2];
    const float yy = w[1] * w[1];
    sq = sq + yy;
    const float xx = w[0] * w[0];
    sq = sq + xx;
    at<float>(ebp, -8) = w[2];
    at<float>(ebp, -0xC) = w[1];
    at<float>(ebp, -0x10) = w[0];
    at<uint32_t>(ebp, -0x30) = 0;
    x87_push(ctx, double(sq));
    {
        GameEsp game(buf);
        CallScratch(0x0033ACF4, {}, {});
    }
    const float len = float(X87_ST(0));
    x87_pop(ctx);
    at<float>(ebp, -4) = len;
    x87_push(ctx, double(g(0x0083EAFC)));
    x87_push(ctx, double(len));
    const float zero = g(0x0083EAFC);
    x87_pop(ctx);
    x87_pop(ctx);
    const uint32_t ah = (len != len || zero != zero) ? 0x47 : len == zero ? 0x42 : len < zero ? 0x03 : 0x02;
    ctx.eax = (ctx.eax & ~0xFF00u) | (ah << 8);
    float r[3] = {w[0], w[1], w[2]};
    if (ah != 0x42) {
        const float inv = g(0x0083EB20) / len;
        r[0] = inv * w[0];
        r[1] = inv * w[1];
        r[2] = inv * w[2];
    }
    for (int i = 0; i < 6; i++) ctx.xmm[i].u[1] = ctx.xmm[i].u[2] = ctx.xmm[i].u[3] = 0;
    ctx.xmm[1].f[0] = r[0], ctx.xmm[2].f[0] = r[1], ctx.xmm[0].f[0] = r[2];
    ctx.xmm[3].f[0] = sq, ctx.xmm[4].f[0] = nz, ctx.xmm[5].f[0] = nx;
    at<float>(trace, 0x10) = r[0];
    at<float>(trace, 0x14) = r[1];
    at<float>(trace, 0x18) = r[2];
    for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(tw, i) = at<uint32_t>(trace, i);
    ctx.ecx = 0;
}

// SV_TraceStaticModels: a trace (results: fraction +0x20) from start to end against the static models: a trace record
// on the frame (cleared, the results' fraction, the contents mask +0x40, the start +0x50 and end +0x60 copied, their
// fourth words never written) run through the tree from its root (0x935664) over 0..its fraction; when it hit
// closer, its end position (start + (end - start) * fraction, single precision) set and its first 0x40 bytes copied
// into the results
void SV_TraceStaticModels(uint32_t start, uint32_t results, uint32_t end, uint32_t mask, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t S = AlignedFrame(entry) - 0x80;
    const uint32_t tw = S + 0x10;
    for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(tw, i) = 0;
    at<uint32_t>(tw, 0x20) = at<uint32_t>(results, 0x20);
    at<uint32_t>(tw, 0x40) = mask;
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(tw + 0x50, i) = at<uint32_t>(start, i);
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(tw + 0x60, i) = at<uint32_t>(end, i);
    SetXmmLow(0, at<float>(end, 8));
    {
        GameEsp game(S);
        CallScratch(0x002D5130, {{&X86Context::eax, S + 0x60}, {&X86Context::ecx, at<uint32_t>(tw, 0x20)},
                                 {&X86Context::edx, tw}, {&X86Context::ebx, end}, {&X86Context::esi, start},
                                 {&X86Context::edi, results}, {&X86Context::ebp, entry - 4}},
                    {tw, 0x00935664, 0, at<uint32_t>(tw, 0x20), S + 0x60, S + 0x70});
    }
    const float hit = at<float>(results, 0x20);
    const float frac = at<float>(tw, 0x20);
    SetXmmLow(0, hit);
    SetXmmLow(3, frac);
    if (hit > frac) {
        float x = at<float>(end, 0) - at<float>(start, 0);
        float y = at<float>(end, 4) - at<float>(start, 4);
        float z = at<float>(end, 8) - at<float>(start, 8);
        x = x * frac;
        x = x + at<float>(start, 0);
        y = y * frac;
        y = y + at<float>(start, 4);
        z = z * frac;
        z = z + at<float>(start, 8);
        SetXmmLow(0, x);
        SetXmmLow(1, y);
        SetXmmLow(2, z);
        at<float>(tw, 0) = x;
        at<float>(tw, 4) = y;
        at<float>(tw, 8) = z;
        for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(results, i) = at<uint32_t>(tw, i);
        ctx.ecx = 0;
    }
}

// SV_SectorBoxSightTrace_r: a box sight trace (clip: its half sizes +0x20, the contents mask +0x60) through the sector
// tree from node (axis +0, contents +8, the split +0xc, entities +0x10, children +0x1c/+0x20) for the segment p1..p2
// with fractions f1, f2, as Q3's SV_ClipMoveToEntities_r splits a box: a segment at least the half size off the
// split on one side goes down that side alone; else the near side gets the segment up to the far edge of the box
// (its fraction clamped to 1) and the far side the rest from the near edge (clamped to 0), with the points packed;
// then the node's entities (their link +0xe0). -1 on the first hit, else 0. Its calls and the frames below them go
// where the game's do
uint32_t SV_SectorBoxSightTrace_r(uint32_t clip, uint32_t node, float f1, float f2, uint32_t p1, uint32_t p2,
                                  uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t S = AlignedFrame(entry) - 0x40;
    ctx.ecx = at<uint32_t>(clip, 0x60);
    if (!(at<uint32_t>(node, 8) & ctx.ecx)) return 0;
    auto recurse = [&](uint32_t child, float a, float b, uint32_t q1, uint32_t q2, uint32_t ret) {
        const uint32_t args[6] = {clip, child, Bits(a), Bits(b), q1, q2};
        for (uint32_t i = 0; i < 6; i++) kernel::W32(S - 0x18 + i * 4, args[i]);
        kernel::W32(S - 0x1C, ret);
        return SV_SectorBoxSightTrace_r(clip, child, a, b, q1, q2, S - 0x1C);
    };
    const uint32_t axis = at<uint32_t>(node, 0) * 4;
    const float d1 = at<float>(p1 + axis, 0) - at<float>(node, 0xC);
    const float ext = at<float>(clip + axis, 0x20);
    const float d2 = at<float>(p2 + axis, 0) - at<float>(node, 0xC);
    SetXmmLow(0, d1);
    SetXmmLow(1, ext);
    SetXmmLow(2, d2);
    uint32_t r;
    if (!Below(d1, ext) && !Below(d2, ext)) {
        ctx.eax = clip, ctx.ecx = Bits(f1), ctx.edx = at<uint32_t>(node, 0x1C);
        r = recurse(ctx.edx, f1, f2, p1, p2, 0x002E86D2);
        if (r) return r;
    } else if (const float neg = 0.0f - ext; !Below(neg, d1) && !Below(neg, d2)) {
        ctx.eax = clip, ctx.ecx = at<uint32_t>(node, 0x20), ctx.edx = Bits(f1);
        r = recurse(ctx.ecx, f1, f2, p1, p2, 0x002E86D2);
        if (r) return r;
    } else {
        float frac1, frac2;
        uint32_t side;
        bool clamp = true;
        if (d2 > d1) {
            const float diff = d1 - d2;
            const float idist = g(0x0083EB20) / diff;
            const float t = ext + d1;
            frac2 = t * idist;
            const float u = d1 - ext;
            frac1 = u * idist;
            side = 1;
        } else if (d1 > d2) {
            const float diff = d1 - d2;
            const float idist = g(0x0083EB20) / diff;
            const float u = d1 - ext;
            const float t = ext + d1;
            frac2 = u * idist;
            frac1 = t * idist;
            side = 0;
        } else {
            frac1 = g(0x0083EB20);
            frac2 = 0.0f;
            side = 0;
            clamp = false;
        }
        at<uint32_t>(S, 0x18) = side;
        at<float>(S, 0x14) = frac2;
        if (clamp && frac1 > g(0x0083EB20)) frac1 = g(0x0083EB20);
        const uint32_t mid = S + 0x30;
        for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(S + 0x20, i) = at<uint32_t>(p1, i);
        for (uint32_t i = 0; i < 16; i += 4) {
            const float delta = at<float>(p2, i) - at<float>(p1, i);
            const float step = frac1 * delta;
            at<float>(mid, i) = at<float>(S + 0x20, i) + step;
        }
        const float span = f2 - f1;
        at<float>(S, 0x1C) = span;
        float mid_f = span * frac1;
        mid_f = mid_f + f1;
        ctx.eax = clip, ctx.ecx = side, ctx.edx = at<uint32_t>(node, 0x1C + side * 4);
        r = recurse(ctx.edx, f1, mid_f, p1, mid, 0x002E87A5);
        if (r) return r;
        frac2 = at<float>(S, 0x14);
        if (0.0f > frac2) {
            frac2 = 0.0f;
            at<float>(S, 0x14) = frac2;
        }
        for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(S + 0x20, i) = at<uint32_t>(p1, i);
        for (uint32_t i = 0; i < 16; i += 4) {
            const float delta = at<float>(p2, i) - at<float>(p1, i);
            const float step = frac2 * delta;
            at<float>(mid, i) = at<float>(S + 0x20, i) + step;
        }
        float mid_f2 = at<float>(S, 0x1C) * frac2;
        mid_f2 = mid_f2 + f1;
        ctx.eax = 8 - side, ctx.ecx = at<uint32_t>(node, (8 - side) * 4), ctx.edx = clip;
        r = recurse(ctx.ecx, mid_f2, f2, mid, p2, 0x002E883A);
        if (r) return r;
    }
    GameEsp game(S);
    for (uint32_t e = at<uint32_t>(node, 0x10); e; e = at<uint32_t>(e, 0xE0)) {
        r = CallScratch(kBoxSightClipToEntity, {{&X86Context::eax, clip}, {&X86Context::ecx, e}, {&X86Context::ebx, p2},
                                                {&X86Context::esi, clip}, {&X86Context::edi, e}}, {});
        if (r) return r;
    }
    return 0;
}

// SV_TraceDObjModels: a trace against a model object's models (count the byte +0x2e, their records from +0x38): each
// model's first level of detail (the first non-zero of +0x24..) traced (0x23d070) into a trace record on the frame
// (its fraction from the results, the rest cleared as the game clears it, other words never written) with the bone
// matrices (+0x20, from the byte +0x60's set of 64-byte matrices, 0x30 on; each model's bone count +0x10 of its
// record moves them on); a hit bone (the answer, not below 0) gives its part's index (+0x14, 12-byte entries, the
// first when out of range) to the results +0x14. The results then get the record's fraction, hit word and normal;
// their +0x18 and two bytes +0x1c/+0x1d are cleared first. The answer the hit word (eax)
uint32_t SV_TraceDObjModels(uint32_t obj, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t results, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t S = AlignedFrame(entry) - 0x60;
    const uint32_t tr = S + 0x20;
    at<uint32_t>(S, 0x50) = 0;
    at<uint32_t>(S, 0x54) = 0;
    uint32_t mats = 0;
    if (at<uint32_t>(obj, 0x20)) {
        ctx.edx = uint32_t(at<uint8_t>(obj, 0x60)) << 6;
        mats = ctx.edx + at<uint32_t>(obj, 0x20) + 0x30;
    }
    at<uint32_t>(results, 0x14) = 0;
    at<uint32_t>(results, 0x18) = 0;
    at<uint8_t>(results, 0x1C) = 0;
    at<uint8_t>(results, 0x1D) = 0;
    at<uint32_t>(S, 0x40) = at<uint32_t>(results, 0);
    at<uint32_t>(S, 0x44) = 0;
    at<float>(S, 0x38) = 0.0f;
    at<float>(S, 0x34) = 0.0f;
    at<float>(S, 0x30) = 0.0f;
    at<uint32_t>(S, 0x1C) = 0;
    ctx.ecx = obj;
    if (at<uint8_t>(obj, 0x2E)) {
        at<uint32_t>(S, 0x18) = obj + 0x38;
        GameEsp game(S);
        for (int32_t i = 0;;) {
            const uint32_t model = at<uint32_t>(at<uint32_t>(S, 0x18), 0);
            uint32_t k = 0;
            while (!at<uint32_t>(model + 0x24 + k * 4, 0)) k++;
            const uint32_t lod = at<uint32_t>(model + k * 4, 0x24);
            const uint32_t rec = at<uint32_t>(lod, 8);
            uint32_t hit = CallScratch(0x0023D070, {{&X86Context::eax, model}, {&X86Context::ecx, tr},
                                                    {&X86Context::edx, a1}, {&X86Context::ebx, results},
                                                    {&X86Context::esi, rec}, {&X86Context::edi, mats}},
                                       {model, tr, mats, a1, a2, a3});
            if (int32_t(hit) >= 0) {
                if (hit >= at<uint32_t>(rec, 0x10)) hit = 0;
                ctx.ecx = at<uint32_t>(at<uint32_t>(rec, 0x14) + hit * 12, 4);
                at<uint32_t>(results, 0x14) = ctx.ecx;
            }
            mats += at<uint32_t>(rec, 0x10) << 6;
            at<uint32_t>(S, 0x18) += 4;
            ctx.ecx = obj;
            ctx.edx = at<uint8_t>(obj, 0x2E);
            i++;
            at<uint32_t>(S, 0x1C) = uint32_t(i);
            if (!(i < int32_t(ctx.edx))) break;
        }
    }
    at<uint32_t>(results, 0) = at<uint32_t>(S, 0x40);
    const uint32_t word = at<uint32_t>(S, 0x44);
    at<uint32_t>(results, 8) = at<uint32_t>(S, 0x30);
    at<uint32_t>(results, 0xC) = at<uint32_t>(S, 0x34);
    at<uint32_t>(results, 4) = word;
    at<uint32_t>(results, 0x10) = at<uint32_t>(S, 0x38);
    SetXmmLow(0, at<float>(S, 0x38));
    return word;
}

// the trace, the node, the two fractions, start and end on the stack
DECOMP_FUNC(002D5130) {
    using decomp::Arg;
    decomp::SV_TraceStaticModels_r(Arg(ctx, 0), Arg(ctx, 1), decomp::ArgF(ctx, 2), decomp::ArgF(ctx, 3), Arg(ctx, 4),
                                   Arg(ctx, 5), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the start in eax; the results, the end and the contents mask on the stack
DECOMP_FUNC(002DB3E0) {
    using decomp::Arg;
    decomp::SV_TraceStaticModels(ctx.eax, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// clip, node, the two fractions, start and end on the stack; the answer in eax
DECOMP_FUNC(002E8650) {
    using decomp::Arg;
    ctx.eax = decomp::SV_SectorBoxSightTrace_r(Arg(ctx, 0), Arg(ctx, 1), decomp::ArgF(ctx, 2), decomp::ArgF(ctx, 3),
                                               Arg(ctx, 4), Arg(ctx, 5), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// clip, node, the two fractions, start and end on the stack
DECOMP_FUNC(002E88D0) {
    using decomp::Arg;
    decomp::SV_ClipMoveToEntities_r(Arg(ctx, 0), Arg(ctx, 1), decomp::ArgF(ctx, 2), decomp::ArgF(ctx, 3), Arg(ctx, 4),
                                    Arg(ctx, 5), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the model object, three values for the traces and the results on the stack; the answer in eax
DECOMP_FUNC(0023DA30) {
    using decomp::Arg;
    ctx.eax = decomp::SV_TraceDObjModels(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), Arg(ctx, 4), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the start in eax, the static model in ecx; the trace, the end and the contents mask on the stack
DECOMP_FUNC(002CC880) {
    using decomp::Arg;
    decomp::SV_TraceStaticModel(ctx.eax, ctx.ecx, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

X86Xmm LoadXmm(uint32_t addr) {
    X86Xmm v;
    for (uint32_t i = 0; i < 4; i++) v.u[i] = at<uint32_t>(addr, i * 4);
    return v;
}

void StoreXmm(uint32_t addr, const X86Xmm& v) {
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(addr, i * 4) = v.u[i];
}

X86Xmm Splat(float f) {
    X86Xmm v;
    for (uint32_t i = 0; i < 4; i++) v.f[i] = f;
    return v;
}

// SV_Trace (start in ebx; results, mins, maxs, end, the pass entity's handle, the contents mask, the capsule flag,
// two words for the point clip, the static models flag, a float for the point clip): Q3's SV_Trace. CM_BoxTrace
// against the world into a 0x40-byte trace on the frame (+0xd0, cleared), its entity number (+0x30) the world's
// (0x0095f534 +8, +0x224) unless the fraction is 1. A fraction of 0 is the answer; with the static models flag the
// static models are traced too (0x002db3e0) and again a fraction of 0 is the answer. Then the entities: a box of no
// size ((maxs - mins) summed over x, y, z is 0) through the point walk with a point clip on the frame (+0x30: start,
// end, the trace, the pass entity, its owner (+0x1a0 of its entity when the handle is live), the mask and the extra
// words); any other box through the move walk with a move clip (+0x30: -half size, half size, half size + 0x0082e640,
// the centered start and end, the trace, pass, owner, mask, capsule), where a nearer entity hit than the world's
// moves endpos to start + frac * (end - start). The clip's trace is the answer. The frame, the calls and the
// registers are the game's (the frame at the game's esp, so the callees see the same stack)
void SV_Trace(uint32_t start, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    auto arg = [&](uint32_t i) { return kernel::R32(entry + 4 + i * 4); };  // [ebp+8+4i]
    const uint32_t caller_ebp = ctx.ebp, caller_esi = ctx.esi, caller_edi = ctx.edi;
    const uint32_t ebp = entry - 4;
    kernel::W32(ebp, caller_ebp);
    const uint32_t A = AlignedFrame(entry) - 0x110;  // esp after the prologue's pushes
    kernel::W32(A + 4, caller_esi);
    kernel::W32(A, caller_edi);
    ctx.ebp = ebp;
    const uint32_t trace = A + 0xD0;
    auto answer = [&](uint32_t from) {
        for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(arg(0), i) = at<uint32_t>(from, i);
        ctx.ecx = 0;
        ctx.esi = caller_esi, ctx.edi = caller_edi, ctx.ebp = caller_ebp;
    };

    const uint32_t maxs = arg(2), mins = arg(1);
    for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(trace, i) = 0;
    ctx.esi = maxs, ctx.edi = mins;
    ctx.eax = 0, ctx.ecx = maxs, ctx.edx = arg(3);
    CallFromFrame(A, 0x002E9B35, kBoxTrace, {trace, start, arg(3), mins, 0, arg(5), arg(6)});
    float frac = at<float>(trace, 0x20);
    SetXmmLow(0, frac);
    if (frac == g(0x0083EB20)) {
        ctx.eax = 0;
    } else {
        ctx.ecx = title_global<uint32_t>(0x0095F534);
        ctx.edx = at<uint32_t>(ctx.ecx, 8);
        ctx.eax = at<uint32_t>(ctx.edx, 0x224);
    }
    at<uint32_t>(trace, 0x30) = ctx.eax;
    // each fraction compare's lahf leaves its flags in ah: 0x42 (zf, and the always-set bit) for an equal one
    if (frac == g(0x0083EAFC)) {
        ctx.eax = (ctx.eax & 0xFFFF00FFu) | 0x4200u;
        return answer(trace);
    }
    if (arg(9)) {
        ctx.ecx = arg(3), ctx.edx = trace, ctx.eax = start;
        CallFromFrame(A, 0x002E9B93, 0x002DB3E0, {trace, arg(3), arg(5)});
        frac = at<float>(trace, 0x20);
        SetXmmLow(0, frac);
        if (frac == g(0x0083EAFC)) {
            ctx.eax = (ctx.eax & 0xFFFF00FFu) | 0x4200u;
            return answer(trace);
        }
    }

    float size = at<float>(maxs, 0) - at<float>(mins, 0);
    size = size + at<float>(maxs, 4);
    size = size - at<float>(mins, 4);
    size = size + at<float>(maxs, 8);
    size = size - at<float>(mins, 8);
    SetXmmLow(0, size);
    ctx.eax = arg(5);
    ctx.esi = A + 0x110;  // the end of the rep movsd copying the trace into the clip
    ctx.ecx = 0;

    // the pass entity's owner into the clip (+0x94 / +0xc4) when its handle is live; the registers as the game leaves
    // them
    auto owner = [&](uint32_t slot, uint32_t ret, bool into_ecx) {
        const uint32_t pass = ctx.ecx;
        ctx.eax = pass & 0xFFF;
        if (int32_t(ctx.eax) >= 0x540) return;
        ctx.edx = title_global<uint32_t>(0x0097A96C + ctx.eax * 8);
        ctx.ecx = pass >> 12;
        if (ctx.ecx != ctx.edx) return;
        ctx.ecx = title_global<uint32_t>(0x0097A968 + ctx.eax * 8);
        if (!ctx.ecx) return;
        ctx.eax = entry + 0x14;  // [ebp+0x18], the handle argument
        CallFromFrame(A, ret, kEntHandleToEnt, {});
        const uint32_t o = at<uint32_t>(ctx.eax, 0x1A0);
        if (into_ecx) ctx.ecx = o; else ctx.eax = o;
        at<uint32_t>(A, slot) = o;
    };

    if (size == g(0x0083EAFC)) {
        // a point: the point clip at +0x30 (start, end, the trace +0x20, pass +0x60, owner, mask, two words, a float)
        SetXmmLow(0, std::bit_cast<float>(arg(10)));
        at<uint32_t>(A, 0x94) = 0;
        for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(A + 0x50, i) = at<uint32_t>(trace, i);
        ctx.edi = A + 0x90;
        at<uint32_t>(A, 0x98) = ctx.eax;
        for (uint32_t i = 0; i < 0x10; i += 4) at<uint32_t>(A + 0x30, i) = at<uint32_t>(start, i);
        for (uint32_t i = 0; i < 0x10; i += 4) at<uint32_t>(A + 0x40, i) = at<uint32_t>(arg(3), i);
        at<uint32_t>(A, 0xA4) = arg(8);
        ctx.ecx = arg(4);
        at<uint32_t>(A, 0x90) = ctx.ecx;
        ctx.edx = arg(7);
        at<uint32_t>(A, 0x9C) = ctx.edx;
        at<uint32_t>(A, 0xA0) = arg(10);
        owner(0x94, 0x002E9CAB, true);
        ctx.ecx = at<uint32_t>(A, 0x70);
        ctx.eax = ctx.edx = A + 0x30;
        CallFromFrame(A, 0x002E9CD6, kPointTraceToEntities, {A + 0x30, kEntitySectors, 0, ctx.ecx, A + 0x30, A + 0x40});
        return answer(A + 0x50);
    }

    // a box: the move clip at +0x30
    ctx.edx = arg(6);
    at<uint32_t>(A, 0xC4) = 0;
    for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(A + 0x80, i) = at<uint32_t>(trace, i);
    ctx.edi = A + 0xC0;
    ctx.ecx = arg(4);
    at<uint32_t>(A, 0xC8) = ctx.eax;
    at<uint32_t>(A, 0xC0) = ctx.ecx;
    at<uint32_t>(A, 0xCC) = ctx.edx;
    owner(0xC4, 0x002E9D4B, false);

    const uint32_t end = arg(3);
    X86Xmm* x = ctx.xmm;
    ctx.ecx = arg(1);
    x[1] = LoadXmm(ctx.ecx);
    ctx.eax = arg(2);
    x[0] = LoadXmm(ctx.eax);
    for (int i = 0; i < 4; i++) { float a = x[0].f[i], b = x[1].f[i]; x[0].f[i] = a - b; }
    x[1] = Splat(g(0x0083EB24));
    x[2] = LoadXmm(0x0082E0B0);
    for (int i = 0; i < 4; i++) { float a = x[0].f[i], b = x[1].f[i]; x[0].f[i] = a * b; }  // half size
    StoreXmm(A + 0x50, x[0]);
    StoreXmm(A + 0x40, x[0]);
    ctx.esi = end;
    StoreXmm(A + 0x20, LoadXmm(ctx.ecx));  // mins
    StoreXmm(A + 0x10, LoadXmm(ctx.eax));  // maxs
    for (int i = 0; i < 4; i++) x[2].u[i] = x[2].u[i] ^ x[0].u[i];
    StoreXmm(A + 0x30, x[2]);  // -half size
    x[2] = LoadXmm(0x0082E640);
    for (int i = 0; i < 4; i++) { float a = x[0].f[i], b = x[2].f[i]; x[0].f[i] = a + b; }
    x[2] = LoadXmm(A + 0x20);
    StoreXmm(A + 0x50, x[0]);
    x[0] = LoadXmm(A + 0x10);
    StoreXmm(A + 0x10, LoadXmm(start));
    for (int i = 0; i < 4; i++) { float a = x[0].f[i], b = x[2].f[i]; x[0].f[i] = a + b; }
    for (int i = 0; i < 4; i++) { float a = x[0].f[i], b = x[1].f[i]; x[0].f[i] = a * b; }  // the center's offset
    x[1] = LoadXmm(A + 0x10);
    StoreXmm(A + 0x10, LoadXmm(end));
    ctx.eax = at<uint32_t>(A, 0xA0);
    ctx.edx = A + 0x60;
    for (int i = 0; i < 4; i++) { float a = x[1].f[i], b = x[0].f[i]; x[1].f[i] = a + b; }
    StoreXmm(A + 0x60, x[1]);
    x[1] = LoadXmm(A + 0x10);
    ctx.ecx = A + 0x30;
    for (int i = 0; i < 4; i++) { float a = x[1].f[i], b = x[0].f[i]; x[1].f[i] = a + b; }
    StoreXmm(A + 0x70, x[1]);
    CallFromFrame(A, 0x002E9E7C, kClipMoveToEntities, {A + 0x30, kEntitySectors, 0, ctx.eax, A + 0x60, A + 0x70});
    SetXmmLow(0, at<float>(A, 0xA0));
    SetXmmLow(1, at<float>(A, 0xF0));
    if (x[1].f[0] > x[0].f[0]) {
        x[2] = LoadXmm(start);
        x[1] = LoadXmm(ctx.esi);
        ctx.eax = at<uint32_t>(start, 4);
        ctx.edx = at<uint32_t>(start, 0xC);
        StoreXmm(A + 0x10, LoadXmm(start));
        for (int i = 0; i < 4; i++) { float a = x[1].f[i], b = x[2].f[i]; x[1].f[i] = a - b; }
        x[0] = Splat(x[0].f[0]);
        for (int i = 0; i < 4; i++) { float a = x[0].f[i], b = x[1].f[i]; x[0].f[i] = a * b; }
        x[1] = LoadXmm(A + 0x10);
        for (int i = 0; i < 4; i++) { float a = x[1].f[i], b = x[0].f[i]; x[1].f[i] = a + b; }
        StoreXmm(A + 0x80, x[1]);
    }
    answer(A + 0x80);
}

// the start in ebx; results, mins, maxs, end, the pass entity, the contents mask, the capsule flag and four more
// words on the stack
DECOMP_FUNC(002E9AF0) {
    decomp::SV_Trace(ctx.ebx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the entity's handle (its clip model, else a box), the call leaving ecx and edx as it does
uint32_t ClipHandle(uint32_t ent) { return CallScratch(kClipHandleForEntity, {{&X86Context::ecx, ent}}, {}); }

// whether a trace passes through the entity: it is the pass entity (+0x224 its number), or the pass entity owns it
// (+0x1a0 its owner), or both have the same owner (other); ecx as the game's compares leave it
bool SkipsEntity(uint32_t ent, uint32_t pass, uint32_t other) {
    if (!pass) return false;
    if (at<uint32_t>(ent, 0x224) == pass) return true;
    const uint32_t owner = at<uint32_t>(ent, 0x1A0);
    t_ctx->ecx = owner;
    if (owner == pass) return true;
    return owner == other && other != 0;
}

// the entity's angles (+0x150), or the identity row for an entity without a clip model (+0xdc)
void EntityAngles(uint32_t ent, uint32_t out) {
    const uint32_t src = at<uint32_t>(ent, 0xDC) ? ent + 0x150 : kIdentityRow;
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(out, i) = at<uint32_t>(src, i);
}

void IdentityRow(uint32_t out) {
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(out, i) = title_global<uint32_t>(kIdentityRow + i);
}

// |x| through the x87 (fabs) and stored back as a float
float AbsX87(float x) { return float(std::fabs(double(x))); }

// RadiusFromBounds: the length of the box's farthest corner: on each axis the larger of |mins| and |maxs| (maxs's
// when they are equal or not numbers), the squares summed z, y, x in single precision, its root through the C
// library's square root, stored as a float; the answer on the x87 stack
float RadiusFromBounds(uint32_t maxs, uint32_t mins) {
    float corner[3];
    for (uint32_t i = 0; i < 3; i++) {
        const float a = AbsX87(at<float>(mins, i * 4));
        const float b = AbsX87(at<float>(maxs, i * 4));
        corner[i] = a > b ? a : b;
    }
    float sum = corner[2] * corner[2];
    const float y2 = corner[1] * corner[1];
    sum = sum + y2;
    const float x2 = corner[0] * corner[0];
    sum = sum + x2;
    SetXmmLow(0, x2);
    SetXmmLow(1, corner[1]);
    SetXmmLow(2, corner[0]);
    SetXmmLow(3, sum);
    X86Context& ctx = *t_ctx;
    x87_push(ctx, double(sum));
    // the game's ecx and edx then: the two z words read last
    CallScratch(kCrtSqrt, {{&X86Context::ecx, at<uint32_t>(mins, 8)}, {&X86Context::edx, at<uint32_t>(maxs, 8)}}, {});
    const float root = float(ctx.st[ctx.top & 7]);
    x87_pop(ctx);
    return root;
}

// SV_ClipToEntity: whether a box trace from the identity row through the entity (its clip model or a box of its
// bounds, its origin +0x140 and angles +0x150) starts in it: CM_TransformedBoxTrace with the results' fraction 1 and
// +0x30, +0x34 cleared; the answer is the results' startsolid byte (+0x3d)
uint32_t SV_ClipToEntity(uint32_t ent, uint32_t mins, uint32_t maxs, uint32_t capsule, uint32_t entry) {
    const uint32_t base = AlignedFrame(entry);
    GameEsp esp(base - 0x70);
    uint32_t model = at<uint32_t>(ent, 0xDC);
    if (!model) {
        const uint32_t flag = (at<uint32_t>(ent, 0xD4) & 0x200) ? 1u : 0u;
        model = CallScratch(0x002CCC50,
                            {{&X86Context::eax, ent + 0xF0}, {&X86Context::ecx, ent + 0xE0}, {&X86Context::edx, flag}},
                            {ent + 0xE0, at<uint32_t>(ent, 0x134)});
    }
    const uint32_t start = base - 0x60, end = base - 0x50, results = base - 0x40;
    IdentityRow(start);
    IdentityRow(end);
    at<uint32_t>(results, 0x30) = 0;
    at<uint32_t>(results, 0x34) = 0;
    at<float>(results, 0x20) = g(0x0083EB20);
    SetXmmLow(0, g(0x0083EB20));
    CallScratch(kTransformedBoxTrace,
                {{&X86Context::eax, ent + 0x140}, {&X86Context::ecx, maxs}, {&X86Context::edx, results}},
                {results, end, start, mins, model, 0xFFFFFFFFu, ent + 0x150, capsule});
    return at<uint8_t>(results, 0x3D);
}

// SV_SightClipToEntity: a sight trace (clip: start +0, end +0x10, mins +0x10 as the game passes it, the pass
// entities +0x20/+0x24 and their owners +0x28/+0x2c, the contents mask +0x30) against the entity whose record
// (+0xd0 into it) is given: 0 when its contents (+0x64 of the record) miss the mask or it is passed through, else
// -1 when CM_TransformedSightTrace hits it
uint32_t SV_SightClipToEntity(uint32_t rec, uint32_t clip, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t ent = rec - 0xD0;
    ctx.ecx = at<uint32_t>(clip, 0x30);
    if (!(ctx.ecx & at<uint32_t>(rec, 0x64))) return 0;
    if (SkipsEntity(ent, at<uint32_t>(clip, 0x20), at<uint32_t>(clip, 0x28))) return 0;
    if (SkipsEntity(ent, at<uint32_t>(clip, 0x24), at<uint32_t>(clip, 0x2C))) return 0;
    const uint32_t base = AlignedFrame(entry);
    GameEsp esp(base - 0x40);
    const uint32_t handle = ClipHandle(ent);
    const uint32_t row = base - 0x30, angles = base - 0x20, row2 = base - 0x10;
    EntityAngles(ent, angles);
    IdentityRow(row);
    IdentityRow(row2);
    const uint32_t hit = CallScratch(kTransformedSightTrace,
                                     {{&X86Context::eax, ent + 0x140}, {&X86Context::ecx, clip + 0x10},
                                      {&X86Context::edx, row}},
                                     {0, clip, row2, row, handle, at<uint32_t>(clip, 0x30), angles, 0});
    return hit ? 0xFFFFFFFFu : 0;
}

// SV_BoxSightClipToEntity: the same for a box sight trace (clip: mins +0, maxs +0x10, start +0x30, end +0x40, the
// pass entities +0x50/+0x54 and owners +0x58/+0x5c, the contents mask +0x60 and the capsule flag +0x64)
uint32_t SV_BoxSightClipToEntity(uint32_t clip, uint32_t rec) {
    X86Context& ctx = *t_ctx;
    const uint32_t ent = rec - 0xD0;
    ctx.ecx = at<uint32_t>(clip, 0x60);
    if (!(ctx.ecx & at<uint32_t>(rec, 0x64))) return 0;
    if (SkipsEntity(ent, at<uint32_t>(clip, 0x50), at<uint32_t>(clip, 0x58))) return 0;
    if (SkipsEntity(ent, at<uint32_t>(clip, 0x54), at<uint32_t>(clip, 0x5C))) return 0;
    const uint32_t handle = ClipHandle(ent);
    GuestArray<uint32_t, 4> angles({});
    EntityAngles(ent, angles.addr());
    const uint32_t hit = CallScratch(kTransformedSightTrace,
                                     {{&X86Context::eax, ent + 0x140}, {&X86Context::ecx, clip + 0x40},
                                      {&X86Context::edx, at<uint32_t>(clip, 0x60)}},
                                     {0, clip + 0x30, clip, clip + 0x10, handle, at<uint32_t>(clip, 0x60),
                                      angles.addr(), at<uint32_t>(clip, 0x64)});
    return hit ? 0xFFFFFFFFu : 0;
}

// SV_ClipMoveToEntity: a move (clip: mins +0, maxs +0x10, start +0x30, end +0x40, the pass entity +0x90 and its
// owner +0x94, contents mask +0x98, capsule flag +0x9c, the trace so far +0x50 with its fraction +0x70 and its
// allsolid and startsolid bytes +0x8c, +0x8d) clipped against the entity whose record (+0xd0 into it) is given. A
// flattened entity (contents 0x800000) has its pitch and roll read as 0 below 0x008fef08. A closer hit replaces the
// trace (its entity number +0x30 the entity's +0x224); the solid bytes are or'ed either way. eax, ecx and edx as the
// game leaves them
void SV_ClipMoveToEntity(uint32_t clip, uint32_t rec, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t base = AlignedFrame(entry);
    at<uint32_t>(base, uint32_t(-0x10)) = 0;
    at<uint32_t>(base, uint32_t(-0x0C)) = 0;
    const uint32_t ent = rec - 0xD0;
    ctx.ecx = at<uint32_t>(rec, 0x64);
    ctx.eax = at<uint32_t>(clip, 0x98);
    if (!(ctx.ecx & ctx.eax)) return;
    const uint32_t pass = at<uint32_t>(clip, 0x90);
    if (pass) {
        ctx.eax = pass;
        if (at<uint32_t>(ent, 0x224) == pass) return;
        ctx.ecx = at<uint32_t>(ent, 0x1A0);
        if (ctx.ecx == pass) return;
        ctx.eax = at<uint32_t>(clip, 0x94);
        if (ctx.ecx == ctx.eax && ctx.eax != 0) return;
    }
    GameEsp esp(base - 0x60);
    const uint32_t handle = ClipHandle(ent);
    const uint32_t angles = base - 0x50, results = base - 0x40;
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(angles, i) = at<uint32_t>(ent, 0x150 + i);
    if (at<uint32_t>(ent, 0x134) & 0x800000) {
        if (double(g(kAngleEpsilon)) > std::fabs(double(at<float>(angles, 8)))) at<float>(angles, 8) = 0.0f;
        if (double(g(kAngleEpsilon)) > std::fabs(double(at<float>(angles, 0)))) at<float>(angles, 0) = 0.0f;
    }
    if (!at<uint32_t>(ent, 0xDC)) IdentityRow(angles);
    at<float>(results, 0x20) = at<float>(clip, 0x70);
    SetXmmLow(0, at<float>(clip, 0x70));
    CallScratch(kTransformedBoxTrace,
                {{&X86Context::eax, ent + 0x140}, {&X86Context::ecx, clip + 0x10}, {&X86Context::edx, results}},
                {results, clip + 0x30, clip + 0x40, clip, handle, at<uint32_t>(clip, 0x98), angles,
                 at<uint32_t>(clip, 0x9C)});
    const float fraction = at<float>(results, 0x20);
    SetXmmLow(0, fraction);
    if (!(fraction < at<float>(clip, 0x70)) && !std::isnan(fraction) && !std::isnan(at<float>(clip, 0x70))) {
        const uint8_t all = uint8_t(at<uint8_t>(clip, 0x8C) | at<uint8_t>(results, 0x3C));
        const uint8_t start = uint8_t(at<uint8_t>(clip, 0x8D) | at<uint8_t>(results, 0x3D));
        at<uint8_t>(clip, 0x8C) = all;
        at<uint8_t>(clip, 0x8D) = start;
        ctx.eax = (ctx.eax & ~0xFFu) | start;
        ctx.ecx = (ctx.ecx & ~0xFFu) | at<uint8_t>(results, 0x3D);
        return;
    }
    const uint8_t all8 = at<uint8_t>(clip, 0x8C), start8 = at<uint8_t>(clip, 0x8D);
    at<uint8_t>(results, 0x3C) = uint8_t(at<uint8_t>(results, 0x3C) | all8);
    at<uint8_t>(results, 0x3D) = uint8_t(at<uint8_t>(results, 0x3D) | start8);
    at<uint32_t>(results, 0x30) = at<uint32_t>(ent, 0x224);
    for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(clip, 0x50 + i) = at<uint32_t>(results, i);
    ctx.edx = (ctx.edx & ~0xFFu) | all8;
    ctx.eax = (ctx.eax & ~0xFFu) | start8;
    ctx.ecx = 0;
}

// SV_SectorSightTrace_r: a sight trace (clip as in SV_SightClipToEntity) through the sector tree from node (axis +0,
// contents +8, the split +0xc, entities +0x10, children +0x1c/+0x20), for the segment start..end with fractions f1,
// f2: a segment on one side goes down that side; one that crosses is split there (the middle point and fraction in
// single precision, the point packed) and goes down the near side first, then the far side; then the node's own
// entities (their link +0xe0). -1 on the first hit, else 0; eax, ecx and edx as the game leaves them
uint32_t SV_SectorSightTrace_r(uint32_t clip, uint32_t node, float f1, float f2, uint32_t start, uint32_t end,
                               uint32_t entry) {
    X86Context& ctx = *t_ctx;
    ctx.ecx = at<uint32_t>(node, 8);
    if (!(ctx.ecx & at<uint32_t>(clip, 0x30))) return 0;
    // the game's frame (from the entry esp): its esp after the prologue, the middle point at +0x20; its calls (and so
    // the frames below them, whose addresses the traces keep) go where the game's do
    const uint32_t game_esp = AlignedFrame(entry) - 0x30;
    GameEsp esp(game_esp);
    auto recurse = [&](uint32_t child, float a, float b, uint32_t p1, uint32_t p2, uint32_t ret) {
        const uint32_t args[6] = {clip, child, Bits(a), Bits(b), p1, p2};
        for (uint32_t i = 0; i < 6; i++) at<uint32_t>(game_esp - 0x18 + i * 4, 0) = args[i];
        at<uint32_t>(game_esp - 0x1C, 0) = ret;
        return SV_SectorSightTrace_r(clip, child, a, b, p1, p2, game_esp - 0x1C);
    };
    const uint32_t axis = at<uint32_t>(node, 0) * 4;
    const float d1 = at<float>(start + axis, 0) - at<float>(node, 0xC);
    const float d2 = at<float>(end + axis, 0) - at<float>(node, 0xC);
    // comiss: "below" is less or unordered
    auto below = [](float a, float b) { return a < b || std::isnan(a) || std::isnan(b); };
    SetXmmLow(1, d1);
    SetXmmLow(0, d2);
    for (int i = 0; i < 4; i++) ctx.xmm[3].u[i] = 0;
    uint32_t r;
    if (!below(d1, 0.0f) && !below(d2, 0.0f)) {
        ctx.eax = at<uint32_t>(node, 0x1C), ctx.ecx = Bits(f2), ctx.edx = Bits(f1);
        r = recurse(ctx.eax, f1, f2, start, end, 0x002E83C1);
        if (r) return r;
    } else if (!below(0.0f, d1) && !below(0.0f, d2)) {
        ctx.eax = at<uint32_t>(node, 0x20), ctx.ecx = Bits(f2), ctx.edx = Bits(f1);
        r = recurse(ctx.eax, f1, f2, start, end, 0x002E83C1);
        if (r) return r;
    } else {
        const float diff = d1 - d2;
        const float frac = d1 / diff;
        const float span = f2 - f1;
        const float scaled = span * frac;
        const float mid_f = scaled + f1;
        const uint32_t mid = game_esp + 0x20;
        for (int i = 0; i < 4; i++) {
            const float delta = at<float>(end, i * 4) - at<float>(start, i * 4);
            const float step = frac * delta;
            const float m = at<float>(start, i * 4) + step;
            at<float>(mid, uint32_t(i) * 4) = m;
            ctx.xmm[0].f[i] = step, ctx.xmm[2].f[i] = m, ctx.xmm[4].f[i] = at<float>(start, i * 4);
        }
        const uint32_t side = (0.0f > d1) ? 1u : 0u;
        at<uint32_t>(game_esp, 0x18) = side;
        at<float>(game_esp, 0x1C) = mid_f;
        ctx.eax = at<uint32_t>(node, 0x1C + side * 4), ctx.ecx = Bits(f1), ctx.edx = side;
        r = recurse(ctx.eax, f1, mid_f, start, mid, 0x002E846E);
        if (r) return r;
        ctx.edx = at<uint32_t>(node, (8 - side) * 4), ctx.eax = Bits(mid_f), ctx.ecx = 8 - side;
        r = recurse(ctx.edx, mid_f, f2, mid, end, 0x002E8499);
        if (r) return r;
    }
    for (uint32_t e = at<uint32_t>(node, 0x10); e; e = at<uint32_t>(e, 0xE0)) {
        at<uint32_t>(game_esp - 4, 0) = 0x002E84AE;
        r = SV_SightClipToEntity(e, clip, game_esp - 4);
        if (r) return r;
    }
    return 0;
}

// the entity of an entity handle: the table at 0x0097a968 (0x540 slots of {entity, serial}), the handle's low 12
// bits the slot and the rest its serial; 0 for a stale handle. ecx and edx as the game's lookup leaves them
uint32_t EntityFromHandle(uint32_t handle) {
    X86Context& ctx = *t_ctx;
    const uint32_t slot = handle & 0xFFF;
    ctx.ecx = handle;
    if (int32_t(slot) >= 0x540) return 0;
    ctx.edx = title_global<uint32_t>(0x0097A96C + slot * 8);
    ctx.ecx = handle >> 12;
    if (ctx.ecx != ctx.edx) return 0;
    return title_global<uint32_t>(0x0097A968 + slot * 8);
}

// SV_EntityVisibleFromPoint: whether the entity of a handle can be seen from a point (Q3's PVS test of
// SV_AddEntitiesVisibleFromPoint): not when it is unlinked (+0xd0) or hidden (+0xd4 bit 1); always when broadcast
// (+0xd4 bit 0x20), when +0x1a8 is set or when it has no clusters (+0x1b4); else the point's leaf, area, cluster
// and PVS row: not when neither of the entity's areas (+0x1fc, +0x200) is connected to the point's; then visible
// when one of its clusters (+0x1b8) is in the row; else when it has a last cluster (+0x1f8), the clusters from the
// last one looked at up to it searched, read as Q3 does (not visible when the first in the row is the last one)
uint32_t SV_EntityVisibleFromPoint(uint32_t point, uint32_t handle) {
    X86Context& ctx = *t_ctx;
    const uint32_t ent = EntityFromHandle(handle);
    ctx.eax = at<uint32_t>(ent, 0xD0);
    if (!ctx.eax) return 0;
    ctx.eax = at<uint32_t>(ent, 0xD4);
    if (ctx.eax & 1) return 0;
    if (ctx.eax & 0x20) return 1;
    if (at<uint32_t>(ent, 0x1A8)) return 1;
    if (!at<uint32_t>(ent, 0x1B4)) return 1;
    // CM_PointLeafnum, CM_LeafArea, CM_LeafCluster, CM_ClusterPVS, CM_AreasConnected: register calls, the leaf kept
    // in edx across CM_LeafArea as the game's code has it
    const uint32_t leaf = CallScratch(0x002C1060, {{&X86Context::eax, 0}, {&X86Context::edx, point}}, {});
    const uint32_t area = CallScratch(0x002AB2E0, {{&X86Context::edx, leaf}}, {});
    const uint32_t cluster = CallScratch(0x002AB300, {{&X86Context::eax, ctx.edx}}, {});
    const uint32_t row = CallScratch(0x002AAF90, {{&X86Context::ecx, cluster}}, {});
    if (!CallScratch(0x002AAEC0, {{&X86Context::ecx, at<uint32_t>(ent, 0x1FC)}, {&X86Context::edx, area}}, {}) &&
        !CallScratch(0x002AAEC0, {{&X86Context::ecx, at<uint32_t>(ent, 0x200)}, {&X86Context::edx, area}}, {}))
        return 0;
    auto in_row = [&](uint32_t c) {
        ctx.edx = 1u << (c & 7);
        ctx.ecx = (uint32_t(int32_t(c) >> 3) & ~0xFFu) | at<uint8_t>(row + uint32_t(int32_t(c) >> 3), 0);
        return (at<uint8_t>(row + uint32_t(int32_t(c) >> 3), 0) & uint8_t(ctx.edx)) != 0;
    };
    uint32_t c = 0;
    int32_t i = 0;
    const int32_t count = int32_t(at<uint32_t>(ent, 0x1B4));
    ctx.ecx = uint32_t(count);
    for (; i < int32_t(at<uint32_t>(ent, 0x1B4)); i++) {
        c = at<uint32_t>(ent, 0x1B8 + uint32_t(i) * 4);
        if (in_row(c)) break;
        ctx.ecx = at<uint32_t>(ent, 0x1B4);
    }
    if (uint32_t(i) != at<uint32_t>(ent, 0x1B4)) return 1;
    const int32_t last = int32_t(at<uint32_t>(ent, 0x1F8));
    if (!last) return 0;
    int32_t l = int32_t(c);
    if (l > last) return 1;
    for (; l <= last; l++)
        if (in_row(uint32_t(l))) break;
    return l != last ? 1u : 0u;
}

// SV_AddEntitiesVisibleFromPoint: with entities linked (0x00964cd4), the leaf's area (a short) and cluster from the
// clip map (0x0095f6b8: leaf count +8, leaves +0xc of 16 bytes, cluster count +0x58), the cluster's visibility row
// (0x0093565c + its size 0x00935658 times the cluster when the map has them (0x00935660), else the first). Each
// linked entity (0x0097d370, count 0x0097d36c) that is in use (+0xd0), not flagged 1, wanted by the client (flag
// 0x800: owned by it (+0xd8); flag 0x2000: not; not the client's own entity +0x224) is sent (its server entity's
// snapshot number +0xfc set to 0x00985414): at once with flag 0x20 or no clusters; else when one of its two areas
// (+0x1fc, +0x200) is connected and one of its clusters (+0x1b8, count +0x1b4) is visible, or past them the clusters
// up to +0x1f8 hold no visible one before its last; with its areas not connected or nothing found that way, only
// when it is broadcast (+0x1a8), then flagged 0x80 in +0x10. eax, ecx and edx as the game leaves them
void SV_AddEntitiesVisibleFromPoint(uint32_t leaf, uint32_t client, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    ctx.eax = title_global<uint32_t>(0x00964CD4);
    if (!ctx.eax) return;
    const uint32_t cm = title_global<uint32_t>(0x0095F6B8);
    const uint32_t row = (leaf < at<uint32_t>(cm, 8) ? leaf : 0) << 4;
    const int32_t area = at<int16_t>(row + at<uint32_t>(cm, 0xC), 8);
    ctx.edx = at<uint32_t>(cm, 0xC);
    const int32_t cluster = at<int32_t>(row + ctx.edx, 4);
    uint32_t pvs = title_global<uint32_t>(0x0093565C);
    if (cluster >= 0 && cluster < at<int32_t>(cm, 0x58) && title_global<uint32_t>(0x00935660))
        pvs = title_global<uint32_t>(0x00935658) * uint32_t(cluster) + title_global<uint32_t>(0x0093565C);
    const uint32_t first = 0x0097D370;
    const uint32_t end = title_global<uint32_t>(0x0097D36C) * 4 + first;
    ctx.eax = first, ctx.ecx = end;
    if (end == first) return;
    GameEsp game(entry - 0x1C);
    // the cluster's bit as the game tests it: edx the mask, ecx the byte index with the row's byte in its low byte
    auto visible = [&](uint32_t c) {
        ctx.edx = 1u << (c & 7);
        ctx.ecx = (uint32_t(int32_t(c) >> 3) & ~0xFFu) | at<uint8_t>(uint32_t(int32_t(c) >> 3) + pvs, 0);
        return (ctx.ecx & ctx.edx & 0xFF) != 0;
    };
    auto send = [&](uint32_t ent) {
        const uint32_t sv_ent = CallScratch(0x002BE200, {{&X86Context::esi, ent}}, {});
        at<uint32_t>(sv_ent, 0xFC) = title_global<uint32_t>(0x00985414);
    };
    for (uint32_t p = first; p != end; p += 4) {
        const uint32_t ent = at<uint32_t>(p, 0);
        if (!ent || !at<uint32_t>(ent, 0xD0)) continue;
        const uint32_t flags = at<uint32_t>(ent, 0xD4);
        if (flags & 1) continue;
        if ((flags & 0x800) && at<uint32_t>(ent, 0xD8) != client) continue;
        if ((flags & 0x2000) && at<uint32_t>(ent, 0xD8) == client) continue;
        if (at<uint32_t>(ent, 0x224) == client) continue;
        bool add = true;
        const int32_t count = at<int32_t>(ent, 0x1B4);
        if (!(flags & 0x20) && count) {
            bool connected = CallScratch(0x002AAEC0, {{&X86Context::ecx, at<uint32_t>(ent, 0x1FC)}, {&X86Context::edx, uint32_t(area)}}, {}) != 0;
            if (!connected)
                connected = CallScratch(0x002AAEC0, {{&X86Context::ecx, at<uint32_t>(ent, 0x200)}, {&X86Context::edx, uint32_t(area)}}, {}) != 0;
            add = false;
            bool broadcast = !connected;
            if (connected) {
                uint32_t c = 0;
                int32_t i = 0;
                if (count > 0) {
                    for (;;) {
                        c = at<uint32_t>(ent, 0x1B8 + uint32_t(i) * 4);
                        if (visible(c)) break;
                        ctx.ecx = at<uint32_t>(ent, 0x1B4);
                        i++;
                        if (i >= int32_t(ctx.ecx)) break;
                    }
                }
                if (i != at<int32_t>(ent, 0x1B4)) {
                    add = true;
                } else {
                    const int32_t last = at<int32_t>(ent, 0x1F8);
                    if (!last) {
                        broadcast = true;
                    } else if (int32_t(c) > last) {
                        add = true;
                    } else {
                        do {
                            if (visible(c)) break;
                            c++;
                        } while (int32_t(c) <= last);
                        if (int32_t(c) != last) add = true;
                        else broadcast = true;
                    }
                }
            }
            if (broadcast) {
                if (!at<uint32_t>(ent, 0x1A8)) continue;
                at<uint32_t>(ent, 0x10) |= 0x80;
                send(ent);
                ctx.edx = title_global<uint32_t>(0x00985414);
                continue;
            }
            if (!add) continue;
        }
        send(ent);
        ctx.ecx = title_global<uint32_t>(0x00985414);
    }
    ctx.eax = end, ctx.ecx = end;
}

// maxs in eax, mins in ecx; the radius on the x87 stack
DECOMP_FUNC(00299F00) {
    x87_push(ctx, double(decomp::RadiusFromBounds(ctx.eax, ctx.ecx)));
    decomp::ReturnCdecl(ctx);
}

// the entity in esi; mins, maxs and the capsule flag on the stack; the answer in eax
DECOMP_FUNC(002E8270) {
    ctx.eax = decomp::SV_ClipToEntity(ctx.esi, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                      ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the entity's record in eax, the clip in edi; the answer in eax
DECOMP_FUNC(002E7770) {
    ctx.eax = decomp::SV_SightClipToEntity(ctx.eax, ctx.edi, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the clip in eax, the entity's record in ecx; the answer in eax
DECOMP_FUNC(002E78B0) {
    ctx.eax = decomp::SV_BoxSightClipToEntity(ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the clip in eax, the entity's record in ecx
DECOMP_FUNC(002E80B0) {
    decomp::SV_ClipMoveToEntity(ctx.eax, ctx.ecx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// clip, node, the two fractions, start and end on the stack; the answer in eax
DECOMP_FUNC(002E8350) {
    using decomp::Arg;
    ctx.eax = decomp::SV_SectorSightTrace_r(Arg(ctx, 0), Arg(ctx, 1), decomp::ArgF(ctx, 2), decomp::ArgF(ctx, 3),
                                            Arg(ctx, 4), Arg(ctx, 5), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// start, mins, the entity's handle, the contents mask and the capsule flag on the stack, end in edi, maxs in ebx; the
// answer in eax
// the point and the entity's handle on the stack; the answer in eax
DECOMP_FUNC(002CA1A0) {
    ctx.eax = decomp::SV_EntityVisibleFromPoint(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the leaf in edx; the client's entity number on the stack
DECOMP_FUNC(002C4C50) {
    decomp::SV_AddEntitiesVisibleFromPoint(ctx.edx, decomp::Arg(ctx, 0), ctx.esp);
    decomp::ReturnCdecl(ctx);
}
