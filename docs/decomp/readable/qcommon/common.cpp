// Reference only, not compiled: the readable versions of functions of src/decomp/qcommon/common.cpp. What runs is the exact version,
// written to the original's registers, under the same address (DECOMP_FUNC) in src/decomp.

// the string in eax
DECOMP_FUNC(00024440) {
    decomp::String_HashNoCase(ctx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00248830) {
    decomp::Q_strcpy(ctx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002AA110) {
    decomp::CompareByY(ctx);
    decomp::ReturnCdecl(ctx);
}

// Sys_EmptyStub_293810 (00293810): does nothing
void Sys_EmptyStub_293810(X86Context& c) {
    return Ret(c);
}

// Sys_EmptyStub_293820 (00293820): does nothing
void Sys_EmptyStub_293820(X86Context& c) {
    return Ret(c);
}

DECOMP_FUNC(00293810) { decomp::Sys_EmptyStub_293810(ctx); }

DECOMP_FUNC(00293820) { decomp::Sys_EmptyStub_293820(ctx); }

// AxisTransposeMultiplyVec (002A9000): the vector at eax through the transposed axis at ecx+0xC, into edx (in: ECX,
// EAX, EDX)
void AxisTransposeMultiplyVec(X86Context& c) {
    LoadSS(c, 0, R32(c.ecx + 0x24u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x8u);
    LoadSS(c, 1, R32(c.ecx + 0xCu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx + 0x18u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x28u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x8u);
    LoadSS(c, 1, R32(c.ecx + 0x10u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx + 0x1Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x2Cu));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x8u);
    LoadSS(c, 1, R32(c.ecx + 0x14u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx + 0x20u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// AxisTransformPoint (002A9080): the point at ecx through the transposed axis at eax+0xC plus the origin at eax,
// into edx (in: EAX, ECX, EDX)
void AxisTransformPoint(X86Context& c) {
    LoadSS(c, 0, R32(c.eax + 0x24u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x8u);
    LoadSS(c, 1, R32(c.eax + 0xCu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x18u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax);
    W32(c.edx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x28u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x8u);
    LoadSS(c, 1, R32(c.eax + 0x10u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x1Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x4u);
    W32(c.edx + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x2Cu));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x8u);
    LoadSS(c, 1, R32(c.eax + 0x14u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x20u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x8u);
    W32(c.edx + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// ---- 0x11000: UI elements, texts and menu items ----

// a jump to Z_Free (the deleting part of a destructor)
void Thunk_ZFree(X86Context& c) { Jump_fe_small(c, 0x000428D0); }

DECOMP_FUNC(00011050) { Thunk_ZFree(ctx); }

// a 16-byte SSE value of the game's
X86Xmm Xmm(uint32_t va) {
    X86Xmm v;
    for (uint32_t i = 0; i < 4; i++) v.u[i] = title_global<uint32_t>(va + i * 4);
    return v;
}

// FastSinCos: the sine and cosine of an angle (radians) at once, as the game's packed SSE code computes them: the four
// lanes {angle + c, angle, angle + c, angle} (c = 0x0083efe0, a quarter turn) reduced into one period by the rounding
// constant 0x008febd0 and the masks and constants from 0x0082e0b0, then a polynomial of odd powers to the ninth. Lane 0
// is the sine and lane 1 the cosine. xmm0 to xmm6 end as the game leaves them
void FastSinCos(uint32_t sine, uint32_t cosine, float angle) {
    X86Context& c = *t_ctx;
    const float quarter = g(0x0083EFE0);
    const X86Xmm mask = Xmm(0x0082E0B0), round = Xmm(0x008FEBD0);
    const X86Xmm k1 = Xmm(0x0082E1E0), k3 = Xmm(0x0082E1F0), k4 = Xmm(0x0082E200), p1 = Xmm(0x0082E210),
                 p3 = Xmm(0x0082E220), p5 = Xmm(0x0082E230), p7 = Xmm(0x0082E240), p9 = Xmm(0x0082E250);
    X86Xmm x, x2, x3, x4, x5, x7, r;
    for (int i = 0; i < 4; i++) {
        const float a = (i & 1) ? angle + 0.0f : angle + quarter;
        const uint32_t abs = ~mask.u[i] & std::bit_cast<uint32_t>(a);
        float v = std::bit_cast<float>(mask.u[i] ^ abs);
        v = v * k1.f[i];
        float t = v - round.f[i];
        t = t + round.f[i];
        t = t - v;
        t = t - k3.f[i];
        float y = std::bit_cast<float>(~mask.u[i] & std::bit_cast<uint32_t>(t));
        y = y - k4.f[i];
        x.f[i] = y;
        x2.f[i] = y * y;
        x4.f[i] = x2.f[i] * x2.f[i];
        x3.f[i] = y * x2.f[i];
        x5.f[i] = y * x4.f[i];
        float sum = x5.f[i] * x4.f[i];
        sum = sum * p9.f[i];
        x7.f[i] = x3.f[i] * x4.f[i];
        x7.f[i] = x7.f[i] * p7.f[i];
        sum = sum + x7.f[i];
        x5.f[i] = x5.f[i] * p5.f[i];
        sum = sum + x5.f[i];
        x3.f[i] = x3.f[i] * p3.f[i];
        sum = sum + x3.f[i];
        x.f[i] = x.f[i] * p1.f[i];
        sum = sum + x.f[i];
        r.f[i] = sum;
    }
    title_global<float>(sine) = r.f[0];
    title_global<float>(cosine) = r.f[1];
    c.xmm[0] = X86Xmm{};
    c.xmm[0].f[0] = r.f[1];
    c.xmm[1] = p1;
    c.xmm[2] = p3;
    c.xmm[3] = p5;
    c.xmm[4] = r;
    c.xmm[5] = p7;
    c.xmm[6] = x7;
}

// dest, the length's address, src, start, count and max on the stack
DECOMP_FUNC(000443E0) {
    using decomp::Arg;
    ctx.eax = decomp::Q_strncpySubLen(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), int32_t(Arg(ctx, 3)), int32_t(Arg(ctx, 4)),
                                      int32_t(Arg(ctx, 5)));
    decomp::ReturnCdecl(ctx);
}

// the format, then its arguments, on the stack
DECOMP_FUNC(002A93D0) {
    ctx.eax = decomp::va(decomp::Arg(ctx, 0), ctx.esp + 8);
    decomp::ReturnCdecl(ctx);
}

// the sine's address in eax, the cosine's in ecx, the angle on the stack
DECOMP_FUNC(000110F0) {
    decomp::FastSinCos(ctx.eax, ctx.ecx, decomp::ArgF(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the angles and forward on the stack, right in edi, up in esi
DECOMP_FUNC(002A2AF0) {
    decomp::AnglesToAxis(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.edi, ctx.esi, ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// MSG_WriteString: a string written into a message (data +4, its size so far +0xc) with its terminating 0, as the
// game does it: no string writes only the 0, and one of 0x100 characters or more writes only the 0 too; no check of
// the message's room. eax, ecx and edx as the game leaves them (edx past the copy in the game's own frame, from
// the entry esp)
void MSG_WriteString(uint32_t msg, uint32_t s, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t data = at<uint32_t>(msg, 4);
    if (!s) {
        const uint32_t size = at<uint32_t>(msg, 0xC);
        at<uint8_t>(data + size, 0) = 0;
        at<uint32_t>(msg, 0xC) = size + 1;
        ctx.eax = data, ctx.ecx = size;
        return;
    }
    uint32_t len = 0;
    while (at<uint8_t>(s + len, 0)) len++;
    ctx.ecx &= ~0xFFu;
    if (int32_t(len) >= 0x100) {
        const uint32_t size = at<uint32_t>(msg, 0xC);
        at<uint8_t>(data + size, 0) = 0;
        at<uint32_t>(msg, 0xC) = size + 1;
        ctx.eax = size, ctx.edx = data;
        return;
    }
    // the game copies the string into its frame first; its copy's end is left in edx
    const uint32_t buf = ((entry - 4) & ~7u) - 0x100;
    const uint32_t size = at<uint32_t>(msg, 0xC);
    for (uint32_t i = 0; i < len; i++) at<uint8_t>(buf + i, 0) = at<uint8_t>(s + i, 0);
    at<uint8_t>(buf + len, 0) = 0;
    for (uint32_t i = 0; i <= len; i++) at<uint8_t>(data + size + i, 0) = at<uint8_t>(buf + i, 0);
    at<uint32_t>(msg, 0xC) = size + len + 1;
    ctx.eax = len + 1, ctx.ecx = size + len + 1, ctx.edx = buf + len + 1;
}

// MSG_ReadDeltaUsercmd: a user command read from a message (data +4, size +0xc, read count +0x10) against the one
// before it: the server time (+0) as a byte's delta when a flag byte is set, else a long; then a flag byte: without
// it everything else is the old command's; with it the three angles (+8, +0xc, +0x10) as shorts (-1 when the read
// runs past the end), the moves +0x14, +0x15, +0x16 and the buttons +4, +5, +6 as bytes (0xff past the end) and five
// floats from +0x18. The game reads each angle's two bytes into the slot it saved ecx in, so ecx comes back as the
// last angle's bytes over the caller's ecx; eax and edx as the last read leaves them
void MSG_ReadDeltaUsercmd(uint32_t from, uint32_t msg, uint32_t to) {
    X86Context& ctx = *t_ctx;
    uint32_t slot = ctx.ecx;  // the word the game pushed ecx into
    const uint32_t data = at<uint32_t>(msg, 4);
    auto next = [&]() {
        const uint32_t rc = at<uint32_t>(msg, 0x10);
        at<uint32_t>(msg, 0x10) = rc + 1;
        return at<uint8_t>(data + rc, 0);
    };
    auto past_end = [&]() { return int32_t(at<uint32_t>(msg, 0x10)) > int32_t(at<uint32_t>(msg, 0xC)); };
    if (next()) {
        uint8_t b = next();
        if (past_end()) b = 0xFF;
        at<uint32_t>(to, 0) = uint32_t(b) + at<uint32_t>(from, 0);
    } else {
        at<uint32_t>(to, 0) = CallScratch(kMsgReadLong, {{&X86Context::eax, msg}}, {});
    }
    if (!next()) {
        at<uint32_t>(to, 8) = at<uint32_t>(from, 8);
        at<uint32_t>(to, 0xC) = at<uint32_t>(from, 0xC);
        at<uint32_t>(to, 0x10) = at<uint32_t>(from, 0x10);
        for (uint32_t i = 0x14; i <= 0x16; i++) at<uint8_t>(to, i) = at<uint8_t>(from, i);
        for (uint32_t i = 4; i <= 6; i++) at<uint8_t>(to, i) = at<uint8_t>(from, i);
        for (uint32_t i = 0x18; i <= 0x28; i += 4) at<uint32_t>(to, i) = at<uint32_t>(from, i);
        ctx.eax = at<uint32_t>(from, 0x24), ctx.edx = at<uint32_t>(from, 0x20);
        ctx.ecx = slot;
        return;
    }
    for (uint32_t i = 0; i < 3; i++) {
        const uint8_t lo = next();
        const uint8_t hi = next();
        slot = (slot & 0xFFFF0000u) | (uint32_t(hi) << 8) | lo;
        if (past_end()) slot = 0xFFFFFFFFu;
        at<int32_t>(to, 8 + i * 4) = int16_t(uint16_t(slot));
    }
    for (uint32_t i = 0x14; i <= 0x16; i++) {
        uint8_t b = next();
        if (past_end()) b = 0xFF;
        at<uint8_t>(to, i) = b;
    }
    for (uint32_t i = 4; i <= 6; i++) {
        uint8_t b = next();
        if (past_end()) b = 0xFF;
        at<uint8_t>(to, i) = b;
    }
    ctx.eax = msg, ctx.edx = at<uint32_t>(msg, 0xC);
    for (uint32_t i = 0x18; i <= 0x28; i += 4) {
        CallScratch(kMsgReadFloat, {}, {});
        at<float>(to, i) = ctx.xmm[0].f[0];
    }
    ctx.ecx = slot;
}

// MSG_WriteDeltaUsercmd: a user command written into a message (data +4, size +0xc) against the one before it, a
// byte at a time with no check of the message's room: the server time (+0) as a flag byte 1 and its low byte's delta
// when the new one is less than 0x100 past the old (signed), else a flag byte 0 and the whole long; then a flag byte:
// 0 when nothing else changed (the angles +8, +0xc, +0x10, the moves +0x14..+0x16, the buttons +4..+6 and five floats
// from +0x18, compared as floats: a NaN always counts as changed), else 1 and the angles as shorts, the moves and the
// buttons as bytes and the floats' four bytes each. eax comes back as the message's size, ecx the message; edx its
// data when nothing changed, else the last float's high half; xmm0 the last float the comparison or the write loaded
// (the game's own frame, below the entry esp, keeps ebx, esi and edi and the last long written through it)
void MSG_WriteDeltaUsercmd(uint32_t from, uint32_t to, uint32_t msg, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t slot = entry - 8;
    at<uint32_t>(entry - 0xC, 0) = ctx.ebx;  // the registers the game saves in its frame
    at<uint32_t>(entry - 0x10, 0) = ctx.esi;
    at<uint32_t>(entry - 0x14, 0) = ctx.edi;
    auto put = [&](uint8_t b) {
        const uint32_t size = at<uint32_t>(msg, 0xC);
        at<uint8_t>(at<uint32_t>(msg, 4) + size, 0) = b;
        at<uint32_t>(msg, 0xC) = size + 1;
    };
    auto put_bytes = [&](uint32_t v, int n) {
        for (int i = 0; i < n; i++) put(uint8_t(v >> (i * 8)));
    };
    auto load_xmm0 = [&](uint32_t bits) {
        ctx.xmm[0].u[0] = bits, ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    };
    if (int32_t(at<uint32_t>(to, 0) - at<uint32_t>(from, 0)) < 0x100) {
        put(1);
        put(uint8_t(at<uint8_t>(to, 0) - at<uint8_t>(from, 0)));
    } else {
        put(0);
        const uint32_t to_time = at<uint32_t>(to, 0);
        at<uint32_t>(slot, 0) = to_time;
        put_bytes(to_time, 4);
    }
    bool same = at<uint32_t>(from, 8) == at<uint32_t>(to, 8) && at<uint32_t>(from, 0xC) == at<uint32_t>(to, 0xC) &&
                at<uint32_t>(from, 0x10) == at<uint32_t>(to, 0x10);
    for (uint32_t i : {0x14u, 0x15u, 0x16u, 4u, 5u, 6u}) same = same && at<uint8_t>(from, i) == at<uint8_t>(to, i);
    for (uint32_t i = 0x18; same && i <= 0x28; i += 4) {
        load_xmm0(at<uint32_t>(from, i));
        same = at<float>(from, i) == at<float>(to, i);
    }
    if (same) {
        ctx.edx = at<uint32_t>(msg, 4);
        put(0);
        ctx.eax = at<uint32_t>(msg, 0xC), ctx.ecx = msg;
        return;
    }
    put(1);
    for (uint32_t i = 8; i <= 0x10; i += 4) put_bytes(at<uint32_t>(to, i), 2);
    for (uint32_t i : {0x14u, 0x15u, 0x16u, 4u, 5u, 6u}) put(at<uint8_t>(to, i));
    uint32_t bits = 0;
    for (uint32_t i = 0x18; i <= 0x28; i += 4) {
        bits = at<uint32_t>(to, i);
        load_xmm0(bits);
        at<uint32_t>(slot, 0) = bits;
        put_bytes(bits, 4);
    }
    ctx.eax = at<uint32_t>(msg, 0xC), ctx.ecx = msg, ctx.edx = bits >> 16;
}

// the message in ebx, the string in eax
DECOMP_FUNC(002B1B60) {
    decomp::MSG_WriteString(ctx.ebx, ctx.eax, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the old command in eax, the message in esi, the new command in edi
DECOMP_FUNC(002B1570) {
    decomp::MSG_ReadDeltaUsercmd(ctx.eax, ctx.esi, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the old command in eax, the message in ecx, the new command in edx
DECOMP_FUNC(002B1780) {
    decomp::MSG_WriteDeltaUsercmd(ctx.eax, ctx.edx, ctx.ecx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the address by value on the stack; the text in eax
DECOMP_FUNC(002AA2F0) {
    ctx.eax = decomp::NET_AdrToString(ctx.esp + 4, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// Com_SetRedirect (002939A0): with all three set: the redirect buffer (eax), size (edx) and flush (ecx) kept and the
// buffer emptied (in: EAX, EDX, ECX)
void Com_SetRedirect(X86Context& c) {
    if (c.eax == 0) goto loc_002939C0;
    if (c.edx == 0) goto loc_002939C0;
    if (c.ecx == 0) goto loc_002939C0;
    W32(0x947B00u, c.eax);
    W32(0x93FCB0u, c.edx);
    W32(0x940354u, c.ecx);
    W8(c.eax, uint8_t(0x0u));
loc_002939C0:
    return Ret(c);
}

DECOMP_FUNC(002939A0) { decomp::Com_SetRedirect(ctx); }

// Cmd_Argv: an argument of the command being run, "" past the last
uint32_t Cmd_Argv(uint32_t arg) {
    if (arg >= title_global<uint32_t>(kArgc)) return kEmptyString;
    return title_global<uint32_t>(kArgv + arg * 4);
}

// Q_stricmp: Q_stricmpn over all of both strings (99999 characters); -1 when either is missing
int32_t Q_stricmp(uint32_t s1, uint32_t s2) {
    if (s1 == 0 || s2 == 0) return -1;
    return Q_stricmpn(s1, s2, 99999);
}

// Q_strlwr: a string made lower case in place (the C library's tolower); returns it
uint32_t Q_strlwr(uint32_t s) {
    for (uint32_t p = s; at<uint8_t>(p, 0) != 0; p++) at<uint8_t>(p, 0) = uint8_t(ToLower(at<int8_t>(p, 0)));
    return s;
}

// generateHashValue: a cvar name's hash: each character made lower case times 0x77 plus its place, summed, the low 8
// bits (an error, Com_Error 0x002938f0, for no name)
uint32_t generateHashValue(uint32_t name) {
    if (name == 0) Call(0x002938F0, {1, 0x00837B5C});
    uint32_t hash = 0;
    for (uint32_t i = 0; at<uint8_t>(name, i) != 0; i++) hash += uint32_t(ToLower(at<int8_t>(name, i))) * (0x77 + i);
    return hash & 0xFF;
}

// Q_strcat: src added to the end of dest (a buffer of size bytes) with strncpy, the buffer's last byte 0 (an error,
// Com_Error, when dest already fills it); eax, ecx and edx as strncpy leaves them
void Q_strcat(uint32_t dest, int32_t size, uint32_t src) {
    const int32_t len = int32_t(StrLen(dest));
    if (len >= size) Call(kComError, {0, 0x0083385C});  // "Q_strcat: already overflowed"
    const uint32_t left = uint32_t(size - len);
    CallScratch(kStrncpy, {}, {dest + uint32_t(len), src, left - 1});
    at<uint8_t>(dest + uint32_t(len), left - 1) = 0;
}

// Cvar_FindVar: the cvar of a name, by its hash's chain (0x009472f8, each cvar's next in the chain at +0x28), names
// compared by Q_stricmpn without case; 0 when there is none. ecx and edx as the last call leaves them
uint32_t Cvar_FindVar(uint32_t name) {
    const uint32_t hash = CallScratch(0x00296F60, {{&X86Context::eax, name}}, {});  // generateHashValue
    for (uint32_t var = title_global<uint32_t>(0x009472F8 + hash * 4); var != 0; var = at<uint32_t>(var, 0x28)) {
        const uint32_t varName = at<uint32_t>(var, 0);
        if (name == 0 || varName == 0) continue;
        if (CallScratch(0x000441C0, {}, {name, varName, 99999}) == 0) return var;  // Q_stricmpn
    }
    return 0;
}

// Cmd_ArgsBuffer: the command's arguments from the first on (Cmd_ArgsFrom) copied into buffer, at most size - 1
// characters and a 0; eax, ecx and edx as strncpy leaves them
void Cmd_ArgsBuffer(uint32_t buffer, uint32_t size) {
    const uint32_t args = Cmd_ArgsFrom(1);
    CallScratch(kStrncpy, {}, {buffer, args, size - 1});
    at<uint8_t>(buffer, size - 1) = 0;
}

// FS_FreeFile: a file's buffer from FS_ReadFile given back (Z_Free) and the count of loaded files (0x00940a0c) taken
// down; an error (Com_Error) for a null buffer
void FS_FreeFile(uint32_t buffer) {
    if (buffer == 0) Call(kComError, {0, 0x00837F10});  // "FS_FreeFile( NULL )"
    title_global<uint32_t>(0x00940A0C) -= 1;
    CallScratch(0x000428D0, {}, {buffer});
}

// Cvar_InfoString: the cvars (list at 0x0093fcec, linked through +0x24) with any of bit in their flags (+0x10) put
// into an info string (Info_SetValueForKey 0x002aff40: the buffer on the stack, the name +0 in ecx, the value +4 in
// eax), a static buffer at 0x0093f818 emptied first and returned
uint32_t Cvar_InfoString(uint32_t bit) {
    constexpr uint32_t kInfo = 0x0093F818;
    title_global<uint8_t>(kInfo) = 0;
    for (uint32_t var = title_global<uint32_t>(0x0093FCEC); var; var = at<uint32_t>(var, 0x24)) {
        if (at<uint32_t>(var, 0x10) & bit)
            CallRegs(0x002AFF40, {{&X86Context::eax, at<uint32_t>(var, 4)}, {&X86Context::ecx, at<uint32_t>(var, 0)}},
                     {kInfo});
    }
    return kInfo;
}

// Cvar_InfoString_Big: the same into the big info string at 0x0093fd78 (Info_SetValueForKey_Big 0x002afdb0: the
// name in eax, the buffer and the value on the stack)
uint32_t Cvar_InfoString_Big(uint32_t bit) {
    constexpr uint32_t kInfo = 0x0093FD78;
    title_global<uint8_t>(kInfo) = 0;
    for (uint32_t var = title_global<uint32_t>(0x0093FCEC); var; var = at<uint32_t>(var, 0x24)) {
        if (at<uint32_t>(var, 0x10) & bit) CallEax(0x002AFDB0, at<uint32_t>(var, 0), {kInfo, at<uint32_t>(var, 4)});
    }
    return kInfo;
}

// Com_BeginParseSession: the next of 16 parse sessions (0x11c bytes from 0x008d3ae0, the depth at 0x00927f54; an
// error, Com_Error, past the last) made current (0x008d4ca0): its line counts (+0x80, +0x88) 1, +0x84 and +0x8c 0,
// and its name (+0x9c) copied from name (0x7f characters, then a 0). Returns, with ecx and edx, what strncpy leaves
uint32_t Com_BeginParseSession(uint32_t name) {
    uint32_t depth = title_global<uint32_t>(0x00927F54);
    if (depth == 0x0F) depth = CallScratch(kComError, {}, {0, 0x008338F0});
    depth++;
    title_global<uint32_t>(0x00927F54) = depth;
    const uint32_t session = depth * 0x11C + 0x008D3AE0;
    title_global<uint32_t>(0x008D4CA0) = session;
    at<uint32_t>(session, 0x80) = 1;
    at<uint32_t>(session, 0x84) = 0;
    at<uint32_t>(session, 0x88) = 1;
    at<uint32_t>(session, 0x8C) = 0;
    const uint32_t r = CallScratch(kStrncpy, {}, {session + 0x9C, name, 0x7F});
    at<uint8_t>(session, 0x9C + 0x7F) = 0;
    return r;
}

// Cmd_Wait_f: "wait [frames]": the command buffer paused for the given frames, one without an argument
void Cmd_Wait_f(X86Context& ctx) {
    if (title_global<int32_t>(0x00934248) == 2) {  // Cmd_Argc
        ctx.eax = CallScratch(0x001EEB81, {}, {title_global<uint32_t>(0x0092DF94)});  // atoi(Cmd_Argv(1))
        title_global<uint32_t>(0x00929BFC) = ctx.eax;
    } else {
        title_global<uint32_t>(0x00929BFC) = 1;
    }
}

// Swap_Init: the byte order helpers chosen: the game tests the order on a pushed slot (bytes 1, 0), which on the
// Xbox is always little-endian, and sets the no-swap ones (short, long, 64-bit and float, little and big). The slot
// is popped back into ecx (its low word 1)
void Swap_Init(X86Context& ctx, uint32_t esp0) {
    ctx.eax = 1;
    ctx.ecx = (ctx.ecx & 0xFFFF0000u) | 1u;
    at<uint32_t>(esp0, -4) = ctx.ecx;
    title_global<uint32_t>(0x0092F138) = 0x002A97C0;
    title_global<uint32_t>(0x0092F134) = 0x002A97B0;
    title_global<uint32_t>(0x00933E38) = 0x002A9780;
    title_global<uint32_t>(0x00927DE0) = 0x002A9770;
    title_global<uint32_t>(0x00929B10) = 0x002A9710;
    title_global<uint32_t>(0x00929C24) = 0x002A9700;
    title_global<uint32_t>(0x00934A58) = 0x002A96C0;
    title_global<uint32_t>(0x00929B20) = 0x002A96B0;
}

// COM_ParseExt: the next token of the text at *data_p into the parse session's token (0x008d4ca0: the token's 0x80
// bytes, the line count at +0x80), at most 0x7f characters. White space and // and /* */ comments are passed over,
// counting their new lines; with line breaks not allowed, a new line before the token gives an empty token. A token is
// a double-quoted string (\" for a quote; the new lines in it counted), with +0x88 set anything up to white space, a
// number (digits and points, an exponent; with +0x90 set a leading minus), a name (letters, digits, _ / \ : and .), or
// else the first of the punctuation table's strings (0x008d3aa0) the text starts with, or else one character.
// With +0x8c set the token is a comma-separated one (Com_ParseCommaToken). The line count and the text are kept at
// +0x94 and +0x98, the parse's last and current places at 0x0092efec and 0x009355d4; *data_p is 0 at the end of the
// text. A null data_p is an error (Com_Error, ERR_FATAL). Returns the token; ecx hasNewLines and edx as the game leaves
// them. esp0 is the game's esp at the call (hasNewLines lives in its frame, below it)
uint32_t COM_ParseExt(X86Context& ctx, uint32_t data_p, uint32_t allowLineBreaks, uint32_t esp0) {
    constexpr uint32_t kTokenPtr = 0x008D4CA0, kPunctuation = 0x008D3AA0;
    auto setdl = [&](uint8_t c) { ctx.edx = (ctx.edx & ~0xFFu) | c; };
    const uint32_t hasNewLines = esp0 - 4;
    at<uint32_t>(hasNewLines, 0) = 0;
    if (data_p == 0) {
        ctx.esp = esp0 - 0x10;
        CallScratch(kComError, {}, {0, 0x0083387C});
        ctx.esp = esp0;
    }
    uint32_t data = at<uint32_t>(data_p, 0);
    const uint32_t token = title_global<uint32_t>(kTokenPtr);
    auto done = [&](uint32_t result) {
        ctx.ecx = at<uint32_t>(hasNewLines, 0);
        return result;
    };
    at<uint8_t>(token, 0) = 0;
    if (data == 0) {
        at<uint32_t>(data_p, 0) = 0;
        return done(token);
    }
    at<uint32_t>(token, 0x94) = at<uint32_t>(token, 0x80);
    at<uint32_t>(token, 0x98) = data;
    if (at<uint32_t>(token, 0x8C) != 0) {
        at<uint32_t>(esp0, -0x14) = 0x002B02B0;  // the call's return address
        ctx.edx = allowLineBreaks;
        return done(Com_ParseCommaToken(ctx, data_p, allowLineBreaks, esp0 - 0x14));
    }

    // white space and comments
    uint8_t c;
    for (;;) {
        at<uint32_t>(esp0, -0x18) = 0x002B02BF;  // the call's return address
        data = SkipWhitespace(data, hasNewLines);
        if (data == 0) {
            at<uint32_t>(data_p, 0) = 0;
            return done(token);
        }
        if (at<uint32_t>(hasNewLines, 0) != 0 && allowLineBreaks == 0) {
            at<uint32_t>(data_p, 0) = data;
            return done(token);
        }
        c = at<uint8_t>(data, 0);
        if (c != '/') break;
        const uint8_t next = at<uint8_t>(data, 1);
        setdl(next);
        if (next == '/') {
            while (c != '\n') {
                c = at<uint8_t>(data, 1);
                data++;
                if (c == 0) break;
            }
        } else if (next == '*') {
            for (;;) {
                if (c == '*' && at<uint8_t>(data, 1) == '/') {
                    if (at<uint8_t>(data, 0) != 0) data += 2;
                    break;
                }
                if (c == '\n') at<uint32_t>(token, 0x80) += 1;
                c = at<uint8_t>(data, 1);
                data++;
                if (c == 0) break;
            }
        } else {
            break;
        }
    }

    ctx.edx = title_global<uint32_t>(0x009355D4);
    title_global<uint32_t>(0x0092EFEC) = ctx.edx;
    title_global<uint32_t>(0x009355D4) = data;
    int32_t len = 0;
    auto put = [&](uint8_t ch) {
        if (len < 0x7F) at<uint8_t>(token, uint32_t(len++)) = ch;
    };
    auto next = [&] {
        c = at<uint8_t>(data, 1);
        data++;
    };
    auto digit = [](uint8_t ch) { return int8_t(ch) >= '0' && int8_t(ch) <= '9'; };
    auto end = [&] {
        if (len == 0x80) len = 0;
        at<uint8_t>(token, uint32_t(len)) = 0;
        at<uint32_t>(data_p, 0) = data;
        return done(token);
    };

    // a quoted string
    if (c == '"') {
        data++;
        for (;;) {
            c = at<uint8_t>(data, 0);
            data++;
            if (c == '\\' && at<uint8_t>(data, 0) == '"') {
                c = '"';
                data++;
            } else {
                if (c != '\\' && (c == '"' || c == 0)) {
                    at<uint8_t>(token, uint32_t(len)) = 0;
                    at<uint32_t>(data_p, 0) = data;
                    return done(token);
                }
                if (at<uint8_t>(data, 0) == '\n') at<uint32_t>(token, 0x80) += 1;
            }
            put(c);
        }
    }

    // anything up to white space
    ctx.edx = at<uint32_t>(token, 0x88);
    if (ctx.edx != 0) {
        do {
            put(c);
            next();
        } while (int8_t(c) > 0x20);
        return end();
    }

    bool number = digit(c);
    if (!number) {
        ctx.edx = at<uint32_t>(token, 0x90);
        bool punct;
        if (ctx.edx != 0 && c == '-') {
            setdl(at<uint8_t>(data, 1));
            number = digit(at<uint8_t>(data, 1));
            punct = !number;
        } else if (c == '.') {
            setdl(at<uint8_t>(data, 1));
            number = digit(at<uint8_t>(data, 1));
            punct = !number;
        } else {
            const int8_t s = int8_t(c);
            const bool name = (s >= 'a' && s <= 'z') || (s >= 'A' && s <= 'Z') || c == '_' || c == '/' || c == '\\';
            punct = !name;
            if (name) {
                // a name
                for (;;) {
                    put(c);
                    next();
                    const int8_t n = int8_t(c);
                    if ((n >= 'a' && n <= 'z') || (n >= 'A' && n <= 'Z') || c == '_' || digit(c) || c == '/' || c == '\\' ||
                        c == ':' || c == '.')
                        continue;
                    break;
                }
                return end();
            }
        }
        if (punct) {
            // the first punctuation string the text starts with
            for (uint32_t entry = kPunctuation; at<uint32_t>(entry, 0) != 0; entry += 4) {
                const uint32_t p = at<uint32_t>(entry, 0);
                int32_t plen = 0;
                while (at<uint8_t>(p, uint32_t(plen)) != 0) plen++;
                setdl(0);
                int32_t i = 0;
                if (plen > 0) {
                    do {
                        const uint8_t d = at<uint8_t>(data, uint32_t(i));
                        setdl(d);
                        if (d != at<uint8_t>(p, uint32_t(i))) break;
                        i++;
                    } while (i < plen);
                }
                if (i == plen) {
                    for (int32_t k = 0; k < plen; k++) at<uint8_t>(token, uint32_t(k)) = at<uint8_t>(p, uint32_t(k));
                    ctx.edx = uint32_t(plen);
                    at<uint8_t>(token, uint32_t(plen)) = 0;
                    at<uint32_t>(data_p, 0) = data + uint32_t(plen);
                    return done(token);
                }
            }
            // one character
            at<uint8_t>(token, 0) = at<uint8_t>(data, 0);
            at<uint8_t>(token, 1) = 0;
            at<uint32_t>(data_p, 0) = data + 1;
            return done(token);
        }
    }

    // a number
    do {
        put(c);
        next();
    } while (digit(c) || c == '.');
    if (c == 'e' || c == 'E') {
        put(c);
        next();
        if (c == '-' || c == '+') {
            put(c);
            next();
        }
        do {
            put(c);
            next();
        } while (digit(c));
    }
    return end();
}

// Info_ValueForKey: the value of key in an info string ("\\key\\value\\key\\value", keys compared by the
// game's Q_stricmpn) copied into the next of two static buffers (0x00927320, 0x400 bytes each, the one in use at
// 0x0098ad28), or "" when there is no such key; a string of 0x400 bytes or more is an error (Com_Error, ERR_DROP).
// The key is copied into its 0x2000-byte frame below the stack probe; ecx and edx as the game leaves them
uint32_t Info_ValueForKey(X86Context& ctx, uint32_t s, uint32_t key, uint32_t esp0) {
    constexpr uint32_t kEmpty = 0x0082DFEB, kValues = 0x00927320, kValueIndex = 0x0098AD28;
    // the stack probe (_chkstk of 0x2000 bytes): its saved ecx and return address, as it leaves them
    at<uint32_t>(esp0, -4) = 0x002B8F5A;
    at<uint32_t>(esp0, -8) = ctx.ecx;
    at<uint32_t>(esp0, -0x2004) = ctx.esi;
    const uint32_t frame = esp0 - 0x2004;  // esp after its push of esi
    const uint32_t keybuf = frame + 4;
    ctx.eax = 0x002B8F5A;
    if (s == 0 || key == 0) return kEmpty;
    uint32_t len = 0;
    while (at<uint8_t>(s, len) != 0) len++;
    ctx.edx = s + 1;
    if (len >= 0x400) {
        const uint32_t esp = ctx.esp;
        ctx.esp = frame;
        CallScratch(0x002938F0, {{&X86Context::esi, s}}, {1, 0x00833808});
        ctx.esp = esp;
    }
    uint32_t index = title_global<uint32_t>(kValueIndex) ^ 1;
    title_global<uint32_t>(kValueIndex) = index;
    uint32_t p = s;
    if (at<uint8_t>(p, 0) == 0x5C) p++;
    for (;;) {
        uint8_t c = at<uint8_t>(p, 0);
        ctx.edx = keybuf;
        while (c != 0x5C) {
            if (c == 0) {
                ctx.ecx = index;
                return kEmpty;
            }
            at<uint8_t>(ctx.edx, 0) = c;
            ctx.edx++;
            c = at<uint8_t>(p, 1);
            p++;
        }
        c = at<uint8_t>(p, 1);
        p++;
        uint32_t out = (index << 10) + kValues;
        at<uint8_t>(ctx.edx, 0) = 0;
        while (c != 0x5C && c != 0) {
            at<uint8_t>(out, 0) = c;
            c = at<uint8_t>(p, 1);
            out++;
            p++;
        }
        at<uint8_t>(out, 0) = 0;
        const uint32_t esp = ctx.esp;
        ctx.esp = frame;
        const uint32_t differ = CallScratch(0x000441C0, {{&X86Context::esi, p}}, {key, keybuf, 0x1869F});
        ctx.esp = esp;
        kernel::W32(frame - 0x10, 0x002B8FF6);
        if (differ == 0) return (title_global<uint32_t>(kValueIndex) << 10) + kValues;
        if (at<uint8_t>(p, 0) == 0) return kEmpty;
        index = title_global<uint32_t>(kValueIndex);
        p++;
    }
}

// NET_GetLoopPacket: the loopback queue of a socket (0x00928590, 0x93c bytes each: one message's data +0, its length
// +0x930, the read and sent counts +0x934, +0x938) read: the read count brought to at most one behind the sent one,
// and when a message is waiting its data copied into msg (data +4, size +0xc) and from set to a loopback address
// (type 2, the rest cleared). ecx and edx as the game leaves them
uint32_t NET_GetLoopPacket(X86Context& ctx, uint32_t sock, uint32_t msg, uint32_t esp0) {
    const uint32_t q = sock * 0x93C + 0x00928590;
    const int32_t send = at<int32_t>(q, 0x938);
    const uint32_t from = at<uint32_t>(esp0, 4);
    at<uint32_t>(esp0, -4) = ctx.ebp;
    at<uint32_t>(esp0, -8) = ctx.edi;
    if (Wrap(uint32_t(send) - at<uint32_t>(q, 0x934)) > 1) at<int32_t>(q, 0x934) = send - 1;
    const int32_t get = at<int32_t>(q, 0x934);
    if (!(get < send)) {
        ctx.ecx = uint32_t(send);
        ctx.edx = uint32_t(get);
        return 0;
    }
    at<int32_t>(q, 0x934) = get + 1;
    at<uint32_t>(esp0, -12) = ctx.esi;
    const uint32_t len = at<uint32_t>(q, 0x930);
    const uint32_t data = at<uint32_t>(msg, 4);
    for (uint32_t i = 0; i < (len >> 2); i++) at<uint32_t>(data, i * 4) = at<uint32_t>(q, i * 4);
    for (uint32_t i = len & ~3u; i < len; i++) at<uint8_t>(data, i) = at<uint8_t>(q, i);
    at<uint32_t>(msg, 0x0C) = at<uint32_t>(q, 0x930);
    for (uint32_t i = 0; i < 5; i++) at<uint32_t>(from, i * 4) = 0;
    at<uint32_t>(from, 0) = 2;
    ctx.ecx = 0;
    ctx.edx = from;
    return 1;
}

// Info_RemoveKey and Info_RemoveKey_Big: the key and its value taken out of an info string ("\key\value..."; the rest
// moved down over them): an error (Com_Error, the format err) for a string of 1024 or more characters; nothing for a
// key holding a backslash, or a key not found. The keys are compared as the game's inline strcmp does
void Info_RemoveKey(uint32_t s, uint32_t key, uint32_t err) {
    if (StrLen(s) >= 0x400) CallScratch(0x002938F0, {}, {1, err});
    if (CallScratch(0x001EF5E0, {}, {key, 0x5C}) != 0) return;
    std::string pkey;
    for (;;) {
        const uint32_t start = s;
        if (at<uint8_t>(s, 0) == '\\') s++;
        pkey.clear();
        for (uint8_t ch = at<uint8_t>(s, 0); ch != '\\'; ch = at<uint8_t>(++s, 0)) {
            if (ch == 0) return;
            pkey += char(ch);
        }
        s++;
        while (at<uint8_t>(s, 0) != '\\' && at<uint8_t>(s, 0) != 0) s++;
        uint32_t i = 0;
        while (at<uint8_t>(key, i) == uint8_t(pkey.c_str()[i]) && at<uint8_t>(key, i) != 0) i++;
        if (at<uint8_t>(key, i) == uint8_t(pkey.c_str()[i])) {
            uint8_t ch;
            uint32_t d = start;
            do {
                ch = at<uint8_t>(s++, 0);
                at<uint8_t>(d++, 0) = ch;
            } while (ch != 0);
            return;
        }
        if (at<uint8_t>(s, 0) == 0) return;
    }
}

// a copy of a string in memory from the zone heaps (cleared first), CopyString_qcommon's code as the game inlines it
uint32_t CopyString_qcommon(uint32_t s) {
    const uint32_t size = StrLen(s) + 1;
    const uint32_t copy = CallScratch(kZMalloc, {}, {size});
    Com_Memset(copy, 0, size);
    for (uint32_t i = 0;; i++) {
        const uint8_t b = at<uint8_t>(s, i);
        at<uint8_t>(copy, i) = b;
        if (b == 0) break;
    }
    t_ctx->ecx = copy - s;
    return copy;
}

// a command record added at the head of a list (12 bytes, cleared) with a copy of its name and its function; unless
// a command of that name is in the list already (0 back then, else the function)
uint32_t Cmd_AddToList(uint32_t list, uint32_t name, uint32_t function) {
    for (uint32_t cmd = title_global<uint32_t>(list); cmd != 0; cmd = at<uint32_t>(cmd, 0)) {
        if (StrCmp(name, at<uint32_t>(cmd, 4)) == 0) return 0;
    }
    const uint32_t cmd = CallScratch(kZMalloc, {}, {12});
    Com_Memset(cmd, 0, 12);
    const uint32_t copy = CopyString_qcommon(name);
    at<uint32_t>(cmd, 4) = copy;
    at<uint32_t>(cmd, 8) = function;
    at<uint32_t>(cmd, 0) = title_global<uint32_t>(list);
    title_global<uint32_t>(list) = cmd;
    return function;
}

// Cmd_AddCommand: a console command added to cmd_functions
uint32_t Cmd_AddCommand(uint32_t name, uint32_t function) { return Cmd_AddToList(kCmdFunctions, name, function); }

// Cmd_AddServerCommand: a server command: a console command of that name (which forwards it) and the server's own
uint32_t Cmd_AddServerCommand(uint32_t name, uint32_t function) {
    Cmd_AddCommand(name, kServerCmdStub);
    return Cmd_AddToList(kServerCommands, name, function);
}

// Cmd_RemoveCommand: the console command of a name taken out of cmd_functions and freed with its name
uint32_t Cmd_RemoveCommand(uint32_t name, uint32_t eax) {
    uint32_t back = kCmdFunctions;
    for (uint32_t cmd = title_global<uint32_t>(kCmdFunctions); cmd != 0; back = cmd, cmd = at<uint32_t>(cmd, 0)) {
        eax = StrCmp(name, at<uint32_t>(cmd, 4));
        if (eax != 0) continue;
        at<uint32_t>(back, 0) = at<uint32_t>(cmd, 0);
        eax = at<uint32_t>(cmd, 4);
        t_ctx->eax = eax;
        if (eax != 0) eax = CallScratch(kZFree, {}, {eax});
        t_ctx->eax = eax;
        return CallScratch(kZFree, {}, {cmd});
    }
    return eax;
}

// the name and the function on the stack
DECOMP_FUNC(002BA5C0) {
    ctx.eax = decomp::Cmd_AddCommand(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the name and the function on the stack
DECOMP_FUNC(002BA680) {
    ctx.eax = decomp::Cmd_AddServerCommand(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the name on the stack
DECOMP_FUNC(002B1DC0) {
    ctx.eax = decomp::Cmd_RemoveCommand(decomp::Arg(ctx, 0), ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0029FCE0) {
    decomp::Cvar_SetFlagged_f(1);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0029FD20) {
    decomp::Cvar_SetFlagged_f(4);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002AAAC0) {
    ctx.eax = decomp::Cmd_Argc();
    decomp::ReturnCdecl(ctx);
}

// the argument's number on the stack
DECOMP_FUNC(002AAAA0) {
    ctx.eax = decomp::Cmd_Argv(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// s1, s2 and n on the stack
DECOMP_FUNC(000441C0) {
    using decomp::Arg;
    ctx.eax = uint32_t(decomp::Q_stricmpn(Arg(ctx, 0), Arg(ctx, 1), int32_t(Arg(ctx, 2))));
    decomp::ReturnCdecl(ctx);
}

// s1 in ecx, s2 in eax
DECOMP_FUNC(002B00F0) {
    ctx.eax = uint32_t(decomp::Q_stricmp(ctx.ecx, ctx.eax));
    decomp::ReturnCdecl(ctx);
}

// the string in edi
DECOMP_FUNC(002A9540) {
    ctx.eax = decomp::Q_strlwr(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the text in eax, hasNewLines in esi
DECOMP_FUNC(002A9B30) {
    ctx.eax = decomp::SkipWhitespace(ctx.eax, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the name in edx
DECOMP_FUNC(00295E00) {
    ctx.eax = decomp::COM_GetExtension(ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// dest, length, max and src on the stack
DECOMP_FUNC(000442E0) {
    using decomp::Arg;
    ctx.eax = decomp::Q_strncpyLen(Arg(ctx, 0), Arg(ctx, 1), int32_t(Arg(ctx, 2)), Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// the name in eax, the table's size on the stack
DECOMP_FUNC(00295F90) {
    ctx.eax = decomp::FS_HashFileName(ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the name in eax
DECOMP_FUNC(00296F60) {
    ctx.eax = decomp::generateHashValue(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// n in eax, s1 in ecx, s2 in edx
DECOMP_FUNC(002B0050) {
    ctx.eax = uint32_t(decomp::Q_stricmpn2(int32_t(ctx.eax), ctx.ecx, ctx.edx));
    decomp::ReturnCdecl(ctx);
}

// size in eax, dest in edx, src on the stack
DECOMP_FUNC(002B00A0) {
    decomp::Q_strcat(ctx.edx, int32_t(ctx.eax), decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// path in eax, maxSize and extension on the stack
DECOMP_FUNC(002A98B0) {
    decomp::COM_DefaultExtension(ctx.eax, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the first argument's number in eax
DECOMP_FUNC(002AAA10) {
    ctx.eax = decomp::Cmd_ArgsFrom(int32_t(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

// dest, value and count on the stack
DECOMP_FUNC(00293BE0) {
    using decomp::Arg;
    ctx.eax = decomp::Com_Memset32(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// dest, value and count on the stack
DECOMP_FUNC(002971A0) {
    using decomp::Arg;
    ctx.eax = decomp::Com_Memset(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// the message in eax
DECOMP_FUNC(002AA5B0) {
    ctx.eax = decomp::MSG_ReadLong(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the message in eax, the value on the stack
DECOMP_FUNC(002AA6E0) {
    decomp::MSG_WriteLong(ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// a in eax, b in edx
DECOMP_FUNC(002AA260) {
    ctx.eax = uint32_t(decomp::NET_CompareAdr(ctx.eax, ctx.edx));
    decomp::ReturnCdecl(ctx);
}

// the name in ecx, path and depth on the stack
DECOMP_FUNC(00295D90) {
    ctx.eax = decomp::FS_ReturnPath(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the kind of file in eax
DECOMP_FUNC(00295F30) {
    ctx.eax = uint32_t(decomp::FS_HandleForFile(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

// s1 in eax, s2 in edx
DECOMP_FUNC(00297D10) {
    ctx.eax = uint32_t(decomp::FS_FilenameCompare(ctx.eax, ctx.edx));
    decomp::ReturnCdecl(ctx);
}

// the name on the stack
DECOMP_FUNC(00299710) {
    ctx.eax = decomp::Cvar_FindVar(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the text in eax
DECOMP_FUNC(002AAB40) {
    ctx.eax = decomp::Cbuf_InsertText(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the name and the value on the stack
DECOMP_FUNC(0029E6E0) {
    ctx.eax = decomp::Cvar_Set(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the buffer in edi, its size in esi
DECOMP_FUNC(002B1E50) {
    decomp::Cmd_ArgsBuffer(ctx.edi, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the buffer on the stack
DECOMP_FUNC(00297A30) {
    decomp::FS_FreeFile(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the message in eax
DECOMP_FUNC(002AA560) {
    decomp::MSG_ReadFloat(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the message in edi
DECOMP_FUNC(002AA4F0) {
    ctx.eax = decomp::MSG_ReadString(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the flag in edi
DECOMP_FUNC(00299630) {
    ctx.eax = decomp::Cvar_InfoString(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the flag in edi
DECOMP_FUNC(002995F0) {
    ctx.eax = decomp::Cvar_InfoString_Big(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the msec in ecx
DECOMP_FUNC(002937A0) {
    ctx.eax = decomp::Com_ModifyMsec(int32_t(ctx.ecx));
    decomp::ReturnCdecl(ctx);
}

// the name on the stack
DECOMP_FUNC(002A9CF0) {
    ctx.eax = decomp::Com_BeginParseSession(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// Com_sprintf: vsnprintf (0x001efce2) of the format on the stack and the arguments after it into the buffer in edi of
// the size in esi, then the buffer's last byte made 0; returns what vsnprintf returns, ecx and edx as it leaves them.
// The call goes at the game's own esp: vsnprintf gets the address of the arguments in this function's frame
DECOMP_FUNC(002A9460) {
    const uint32_t r = decomp::CallScratch(0x001EFCE2, {}, {ctx.edi, ctx.esi, decomp::Arg(ctx, 0), ctx.esp + 8});
    decomp::at<uint8_t>(ctx.edi + ctx.esi, uint32_t(-1)) = 0;
    ctx.eax = r;
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002AAC40) {
    decomp::Cmd_Wait_f(ctx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002B0140) {
    decomp::Swap_Init(ctx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// data_p in edi, whether line breaks are allowed in edx
DECOMP_FUNC(002A9A60) {
    ctx.eax = decomp::Com_ParseCommaToken(ctx, ctx.edi, ctx.edx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// data_p and allowLineBreaks on the stack
DECOMP_FUNC(002B0250) {
    using decomp::Arg;
    ctx.eax = decomp::COM_ParseExt(ctx, Arg(ctx, 0), Arg(ctx, 1), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the string in ecx, the key in edi
DECOMP_FUNC(002B8F50) {
    ctx.eax = decomp::Info_ValueForKey(ctx, ctx.ecx, ctx.edi, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the socket in eax, msg in ebx, from on the stack
DECOMP_FUNC(002AA1C0) {
    ctx.eax = decomp::NET_GetLoopPacket(ctx, ctx.eax, ctx.ebx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// Cvar_Update: the vmCvar in ebx
DECOMP_FUNC(00296EC0) {
    decomp::Cvar_Update(ctx, ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// Cvar_SetByVmIndex: the value text in eax, the vmCvar on the stack
DECOMP_FUNC(0029FE40) {
    decomp::Cvar_SetByVmIndex(ctx, decomp::Arg(ctx, 0), ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// Cvar_SetValue: the name and the value on the stack
DECOMP_FUNC(0029FDD0) {
    decomp::Cvar_SetValue(ctx, decomp::Arg(ctx, 0), decomp::ArgF(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// Info_RemoveKey: the string in eax, the key in ebx
DECOMP_FUNC(002A9240) {
    decomp::Info_RemoveKey(ctx.eax, ctx.ebx, 0x008337E0);
    decomp::ReturnCdecl(ctx);
}

// Info_RemoveKey_Big: the string in ecx, the key in ebx
DECOMP_FUNC(002A9140) {
    decomp::Info_RemoveKey(ctx.ecx, ctx.ebx, 0x008337B4);
    decomp::ReturnCdecl(ctx);
}

// the name in esi; the list and its count on the stack; the new count in eax
DECOMP_FUNC(0029A810) {
    ctx.eax = decomp::FS_AddFileToList(ctx.esi, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// FixedStr_BaseName: the base name of a 0x80-byte fixed string (its length in its last byte) into another one (the
// extension stripped when strip is set), through Path_BaseName and FixedStr_Copy into a stem in the game's frame;
// returns dest. ecx as the copy leaves it, edx's low byte the copied length
uint32_t FixedStr_BaseName(uint32_t src, uint32_t dest, uint32_t strip, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t frame = entry - 0x88;  // copied length at +0, stem length at +4, the stem at +8
    at<uint8_t>(frame, 0x87) = 0;
    at<uint8_t>(frame, 0x08) = 0;
    {
        GameEsp esp(frame);
        CallScratch(kPathBaseName, {}, {frame + 8, frame + 4, src, at<uint8_t>(src, 0x7F), strip});
    }
    const uint8_t length = at<uint8_t>(frame, 4);
    at<uint8_t>(frame, 0x87) = length;
    {
        GameEsp esp(frame - 0x14);
        CallScratch(kFixedStrCopy, {}, {dest, frame, 0x7F, frame + 8, length});
    }
    ctx.edx = Lo8(ctx.edx, at<uint8_t>(frame, 0));
    at<uint8_t>(dest, 0x7F) = uint8_t(ctx.edx);
    return dest;
}

// Com_ParseCommandLine: the command line split into console lines at each '+' or newline (each made a 0 and the
// next line starting after it), at most 0x20 lines. eax, ecx and edx as the game's loop leaves them
void Com_ParseCommandLine(uint32_t line) {
    X86Context& ctx = *t_ctx;
    uint32_t eax = line, ecx = ctx.ecx, edx = 1;
    title_global<uint32_t>(kConsoleLines) = eax;
    title_global<uint32_t>(kNumConsoleLines) = edx;
    if (at<uint8_t>(eax, 0) != 0) {
        ecx = Lo8(ecx, at<uint8_t>(eax, 0));
        for (;;) {
            const uint8_t c = uint8_t(ecx);
            if (c == '+' || c == '\n') {
                if (edx == 0x20) break;
                ecx = eax + 1;
                title_global<uint32_t>(kConsoleLines + edx * 4) = ecx;
                edx++;
                at<uint8_t>(eax, 0) = 0;
            }
            ecx = Lo8(ecx, at<uint8_t>(eax, 1));
            eax++;
            if (uint8_t(ecx) == 0) break;
        }
        title_global<uint32_t>(kNumConsoleLines) = edx;
    }
    ctx.eax = eax, ctx.ecx = ecx, ctx.edx = edx;
}

// Com_AddStartupCommands: every console line that is not empty added to the command buffer with a newline (each
// part only when it fits); returns whether any of them is not a "set" line. ecx and edx as the game leaves them
uint32_t Com_AddStartupCommands() {
    X86Context& ctx = *t_ctx;
    uint32_t ecx = title_global<uint32_t>(kNumConsoleLines), edx = ctx.edx;
    uint32_t added = 0;
    for (uint32_t i = 0; int32_t(i) < int32_t(title_global<uint32_t>(kNumConsoleLines)); i++) {
        const uint32_t line = title_global<uint32_t>(kConsoleLines + i * 4);
        if (line == 0 || at<uint8_t>(line, 0) == 0) continue;
        if (CallScratch(kStricmpn, {}, {line, kSet, 3}) != 0) added = 1;
        uint32_t len = 0;
        while (at<uint8_t>(line + len, 0)) len++;
        const uint32_t data = title_global<uint32_t>(kCmdTextData);
        edx = title_global<uint32_t>(kCmdTextSize);
        if (int32_t(edx + len) < int32_t(title_global<uint32_t>(kCmdTextMax))) {
            for (uint32_t k = 0; k < len; k++) at<uint8_t>(data + edx, k) = at<uint8_t>(line, k);
            edx += len;
            title_global<uint32_t>(kCmdTextSize) = edx;
        }
        ecx = title_global<uint32_t>(kCmdTextMax);
        if (int32_t(edx + 1) < int32_t(ecx)) {
            ecx = Lo8(ecx, title_global<uint8_t>(kNewline));
            at<uint8_t>(data + edx, 0) = uint8_t(ecx);
            title_global<uint32_t>(kCmdTextSize) = edx + 1;
        }
    }
    ctx.ecx = ecx, ctx.edx = edx;
    return added;
}

// Com_PushEvent: an event (0x18 bytes) copied into the pushed-event queue; when the queue is full the oldest is
// dropped (its data freed) and the overflow flag set, else the flag is cleared. eax the new head, ecx and edx the
// event's last two words
void Com_PushEvent(uint32_t event) {
    X86Context& ctx = *t_ctx;
    const uint32_t head = title_global<uint32_t>(kEventHead);
    const uint32_t slot = kEventQueue + (head & 0x3F) * 0x18;
    if (int32_t(head - title_global<uint32_t>(kEventTail)) >= 0x40) {
        if (title_global<uint32_t>(kEventOverflowed) == 0) title_global<uint32_t>(kEventOverflowed) = 1;
        if (const uint32_t data = at<uint32_t>(slot, 0x14)) CallScratch(kZFree, {}, {data});
        title_global<uint32_t>(kEventTail)++;
    } else {
        title_global<uint32_t>(kEventOverflowed) = 0;
    }
    for (uint32_t o = 0; o < 0x18; o += 4) at<uint32_t>(slot, o) = at<uint32_t>(event, o);
    ctx.ecx = at<uint32_t>(event, 0x10);
    ctx.edx = at<uint32_t>(event, 0x14);
    ctx.eax = title_global<uint32_t>(kEventHead) + 1;
    title_global<uint32_t>(kEventHead) = ctx.eax;
}

// Com_StartupVariable: every "set name value" console line run as Cvar_Set2 (forced), its cvar then flagged as
// set by the user (0x80); with a name to match, only that cvar's lines. eax the line count, ecx and edx as the
// game's compares and calls leave them
void Com_StartupVariable(uint32_t match) {
    X86Context& ctx = *t_ctx;
    for (uint32_t i = 0; int32_t(i) < int32_t(title_global<uint32_t>(kNumConsoleLines)); i++) {
        CallScratch(kTokenize, {{&X86Context::eax, title_global<uint32_t>(kConsoleLines + i * 4)}}, {0});
        const uint32_t argc = Argc();
        const uint32_t cmd = argc == 0 ? kEmpty_qcommon_cmd : Argv(0);
        // repe cmpsb over the 4 bytes of "set"
        uint32_t ecx = 4;
        bool equal = true;
        for (uint32_t k = 0; ecx != 0;) {
            const uint8_t a = at<uint8_t>(cmd, k), b = title_global<uint8_t>(kSet + k);
            ecx--, k++;
            if (a != b) { equal = false; break; }
        }
        ctx.ecx = ecx;
        if (equal) {
            const uint32_t name = argc <= 1 ? kEmpty_qcommon_cmd : Argv(1);
            bool run = true;
            if (match != 0) {
                uint32_t edx = ctx.edx;
                int32_t diff = 0;
                for (uint32_t k = 0;; k += 2) {
                    uint8_t a = at<uint8_t>(name, k);
                    edx = Lo8(edx, a), ecx = Lo8(ecx, a);
                    if (a != at<uint8_t>(match, k)) { diff = a < at<uint8_t>(match, k) ? -1 : 1; break; }
                    if (a == 0) break;
                    a = at<uint8_t>(name, k + 1);
                    edx = Lo8(edx, a), ecx = Lo8(ecx, a);
                    if (a != at<uint8_t>(match, k + 1)) { diff = a < at<uint8_t>(match, k + 1) ? -1 : 1; break; }
                    if (a == 0) break;
                }
                ctx.ecx = ecx, ctx.edx = edx;
                run = diff == 0;
            }
            if (run) {
                const uint32_t value = argc <= 2 ? kEmpty_qcommon_cmd : Argv(2);
                CallScratch(kCvarSet2, {}, {name, value, 1});
                const uint32_t var = CallScratch(kCvarGet, {}, {name, kEmpty_qcommon_cmd, 0});
                ctx.ecx = at<uint32_t>(var, 0x10) | 0x80;
                at<uint32_t>(var, 0x10) = ctx.ecx;
            }
        }
        ctx.eax = title_global<uint32_t>(kNumConsoleLines);
    }
    ctx.eax = title_global<uint32_t>(kNumConsoleLines);
}

// Cmd_Vstr_f: "vstr name": the cvar's value (empty when there is none) with a newline put in front of the command
// buffer
void Cmd_Vstr_f() {
    if (Argc() != 2) return;
    const uint32_t var = CallScratch(kCvarFindVar, {}, {Argv(1)});
    const uint32_t text = CallScratch(kVa, {}, {0x008325CC, var == 0 ? kEmpty_qcommon_cmd : at<uint32_t>(var, 4)});
    CallScratch(kCbufInsertText, {{&X86Context::eax, text}}, {});
}

// Cmd_Init: the command system's own commands (cmdlist, exec, vstr, echo, wait)
void Cmd_Init() {
    CallScratch(kCmdAddCommand, {}, {0x00833CA8, 0x002AA870});
    CallScratch(kCmdAddCommand, {}, {0x00833CA0, 0x002CAE20});
    CallScratch(kCmdAddCommand, {}, {0x00833C98, 0x002C0D30});
    CallScratch(kCmdAddCommand, {}, {0x00833C90, 0x002AAAD0});
    CallScratch(kCmdAddCommand, {}, {0x00833C88, 0x002AAC40});
}

// Cvar_Init: the cvar commands (toggle, set, sets, seta, reset, cvarlist, cvar_restart)
void Cvar_Init() {
    CallScratch(kCmdAddCommand, {}, {0x00837A64, 0x0029E4D0});
    CallScratch(kCmdAddCommand, {}, {kSet, 0x0029E3D0});
    CallScratch(kCmdAddCommand, {}, {0x00837A5C, 0x0029FD20});
    CallScratch(kCmdAddCommand, {}, {0x00837A54, 0x0029FCE0});
    CallScratch(kCmdAddCommand, {}, {0x00837A48, 0x0029E380});
    CallScratch(kCmdAddCommand, {}, {0x00837A40, 0x0029FCC0});
    CallScratch(kCmdAddCommand, {}, {kCvarRestart, 0x0029FC30});
}

// FS_FreeFileList: a file list's names freed, then the list
void FS_FreeFileList(uint32_t list) {
    if (list == 0) return;
    for (uint32_t p = list; at<uint32_t>(p, 0) != 0; p += 4) CallScratch(kZFree, {}, {at<uint32_t>(p, 0)});
    CallScratch(kZFree, {}, {list});
}

// the source in eax, the destination in esi, the strip flag on the stack (removed on return)
DECOMP_FUNC(0001F040) {
    ctx.eax = decomp::FixedStr_BaseName(ctx.eax, ctx.esi, decomp::Arg(ctx, 0), ctx.esp);
    ctx.esp += 8;
}

// the command line in eax
DECOMP_FUNC(002938A0) {
    decomp::Com_ParseCommandLine(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002970C0) {
    ctx.eax = decomp::Com_AddStartupCommands();
    decomp::ReturnCdecl(ctx);
}

// the event in edi
DECOMP_FUNC(00299800) {
    decomp::Com_PushEvent(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0029E930) {
    decomp::Com_StartupVariable(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0029FC30) {
    decomp::Cvar_Restart_f();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002C0D30) {
    decomp::Cmd_Vstr_f();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002D1460) {
    decomp::Cmd_Init();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002A23B0) {
    decomp::Cvar_Init();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002979F0) {
    decomp::FS_FreeFileList(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// a handle pool: items +0 (each stride +0x1c bytes, handle at item +8), free list's head +4, used list's head +0x10,
// count +0x20 and index mask +0x24; a list node is next +0, previous +4
uint32_t PoolItem(uint32_t pool, int32_t handle) {
    if (handle < 0) return 0;
    const uint32_t index = at<uint32_t>(pool, 0x24) & uint32_t(handle);
    if (index >= at<uint32_t>(pool, 0x20)) return 0;
    const uint32_t item = at<uint32_t>(pool, 0x1C) * index + at<uint32_t>(pool, 0);
    return at<uint32_t>(item, 8) == uint32_t(handle) ? item : 0;
}

// HandlePool_Next: the handle of the item in use after handle's, -1 when handle is not a live one
uint32_t HandlePool_Next(uint32_t pool, int32_t handle) {
    const uint32_t item = PoolItem(pool, handle);
    if (item == 0) return 0xFFFFFFFFu;
    return at<uint32_t>(at<uint32_t>(item, 0), 8);
}

// HandlePool_Resolve: a live handle's index in the items, -1 when it is not live
uint32_t HandlePool_Resolve(uint32_t pool, int32_t handle) {
    if (PoolItem(pool, handle) == 0) return 0xFFFFFFFFu;
    return uint32_t(handle) & at<uint32_t>(pool, 0x24);
}

// Z_MallocDebug: Z_Malloc (0x00042cb0); the size on the stack
DECOMP_FUNC(00042C20) {
    ctx.eax = decomp::Call(0x00042CB0, {decomp::Arg(ctx, 0)});
    decomp::ReturnCdecl(ctx);
}

// the pool on the stack
DECOMP_FUNC(000CB5E0) {
    ctx.eax = decomp::HandlePool_First(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the pool and the handle on the stack
DECOMP_FUNC(000CB600) {
    ctx.eax = decomp::HandlePool_Next(decomp::Arg(ctx, 0), int32_t(decomp::Arg(ctx, 1)));
    decomp::ReturnCdecl(ctx);
}

// the pool and the handle on the stack
DECOMP_FUNC(000CB440) {
    ctx.eax = decomp::HandlePool_Resolve(decomp::Arg(ctx, 0), int32_t(decomp::Arg(ctx, 1)));
    decomp::ReturnCdecl(ctx);
}

// cmd_argv(i) as the game inlines it: "" past the arguments
uint32_t Argv_qcommon_cvar(uint32_t i) { return i < R(kArgc) ? R(kArgv + i * 4) : kEmpty_qcommon_cvar; }

// Cvar_Reset_f: "reset <cvar>" (exactly one argument) sets it back to its reset value (Cvar_Set2 with no value)
DECOMP_FUNC(0029FCC0) {
    if (kernel::R32(0x00934248) == 2) {
        ctx.eax = kernel::R32(0x0092DF94);
        decomp::Raw_qcommon_cvar(0x0029C030, {ctx.eax, 0, 0});
    }
    decomp::ReturnCdecl(ctx);
}

// MatrixMultiply43To44: out (4x4) = a (a 4x4's three axes and translation, rows 16 bytes apart) * b (4x3), each
// element the sum of its three products in the game's order (b's translation added to the translation row), the
// fourth column 0, 0, 0, 1 (0x0083eb20); xmm0 and xmm1 the last value and product
void MatrixMultiply43To44(X86Context& ctx, uint32_t a, uint32_t b, uint32_t out) {
    struct Element { uint8_t out, a0, b0, a1, b1, a2, b2, trans; };
    static constexpr Element kOrder[12] = {
        {0x00, 0x00, 0x00, 0x04, 0x0C, 0x08, 0x18, 0}, {0x10, 0x14, 0x0C, 0x10, 0x00, 0x18, 0x18, 0},
        {0x20, 0x24, 0x0C, 0x20, 0x00, 0x28, 0x18, 0}, {0x04, 0x04, 0x10, 0x08, 0x1C, 0x00, 0x04, 0},
        {0x14, 0x18, 0x1C, 0x14, 0x10, 0x10, 0x04, 0}, {0x24, 0x28, 0x1C, 0x24, 0x10, 0x20, 0x04, 0},
        {0x08, 0x00, 0x08, 0x04, 0x14, 0x08, 0x20, 0}, {0x18, 0x18, 0x20, 0x14, 0x14, 0x10, 0x08, 0},
        {0x28, 0x28, 0x20, 0x24, 0x14, 0x20, 0x08, 0}, {0x30, 0x30, 0x00, 0x38, 0x18, 0x34, 0x0C, 0x24},
        {0x34, 0x38, 0x1C, 0x34, 0x10, 0x30, 0x04, 0x28}, {0x38, 0x30, 0x08, 0x38, 0x20, 0x34, 0x14, 0x2C},
    };
    float sum = 0.0f, term = 0.0f;
    for (int i = 0; i < 12; i++) {
        const Element& e = kOrder[i];
        sum = at<float>(a, e.a0) * at<float>(b, e.b0);
        term = at<float>(a, e.a1) * at<float>(b, e.b1);
        sum = sum + term;
        term = at<float>(a, e.a2) * at<float>(b, e.b2);
        sum = sum + term;
        if (e.trans) sum = sum + at<float>(b, e.trans);
        at<float>(out, e.out) = sum;
        if (i == 8) at<uint32_t>(out, 0x0C) = at<uint32_t>(out, 0x1C) = at<uint32_t>(out, 0x2C) = 0;
    }
    at<float>(out, 0x3C) = g(0x0083EB20);
    LoadSs(ctx.xmm[0], Bits(g(0x0083EB20)));
    LoadSs(ctx.xmm[1], Bits(term));
}

// a in ecx, b in eax, out in edx
DECOMP_FUNC(00295060) {
    decomp::MatrixMultiply43To44(ctx, ctx.ecx, ctx.eax, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// FS_FreePackList: each pack of the list freed with its hash table at +0x8c, following +0x90
void FS_FreePackList(uint32_t entry, uint32_t pack) {
    while (pack != 0) {
        const uint32_t hash = at<uint32_t>(pack, 0x8C), next = at<uint32_t>(pack, 0x90);
        CallAt_qcommon_glue(entry - 8, kZFree, {{&X86Context::eax, hash}}, {hash});
        CallAt_qcommon_glue(entry - 0x0C, kZFree, {}, {pack});
        pack = next;
    }
}

// FS_FreePackList: the first pack in eax
DECOMP_FUNC(00297950) {
    decomp::FS_FreePackList(ctx.esp, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// Q_fmod: a - b wrapped into [-180, 180] (the raw difference kept in a's stack slot); xmm0 the answer, xmm1 360 and
// xmm2 -180
void Q_fmod(X86Context& c, uint32_t slot) {
    float raw = 0.0f;
    const float v = AngleDiff180(at<float>(slot, 0), at<float>(slot, 4), raw);
    at<float>(slot, 0) = raw;
    SetLanes(c.xmm[0], v, 0.0f, 0.0f, 0.0f);
    SetLanes(c.xmm[1], g(k360), 0.0f, 0.0f, 0.0f);
    SetLanes(c.xmm[2], g(kMinus180), 0.0f, 0.0f, 0.0f);
}

// Q_fmod: a and b on the stack; the answer in xmm0
DECOMP_FUNC(002974A0) {
    decomp::Q_fmod(ctx, ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// FS_BuildOSPath: game, base and qpath joined into out as "game/base/qpath" (a missing or empty base read as "", and
// then left out with its slash), every slash after game turned into a backslash. A path of 0x80 characters or more
// is an error (Com_Error 0, 0x008380a8), or with quiet an empty out. ecx comes back as qpath's length (the game keeps
// it in the slot it saved ecx in); eax and edx as the game leaves them
void FS_BuildOSPath(uint32_t base, uint32_t game, uint32_t qpath, uint32_t out, uint32_t quiet) {
    X86Context& ctx = *t_ctx;
    if (!base || !at<uint8_t>(base, 0)) base = kEmptyString_qcommon_misc;
    const uint32_t game_len = StrLen_qcommon_misc(game);
    const uint32_t base_len = StrLen_qcommon_misc(base);
    const uint32_t qpath_len = StrLen_qcommon_misc(qpath);
    if (int32_t(qpath_len + base_len + game_len + 2) >= 0x80) {
        if (quiet) {
            at<uint8_t>(out, 0) = 0;
            ctx.eax = base_len, ctx.ecx = qpath_len, ctx.edx = out;
            return;
        }
        Call(kComError, {0, 0x008380A8});
    }
    CopyBytes(out, game, game_len);
    const uint32_t slash = out + game_len;
    at<uint8_t>(slash, 0) = '/';
    CopyBytes(slash + 1, base, base_len);
    uint32_t len = base_len;
    if (base_len) {
        at<uint8_t>(out + base_len + game_len, 1) = '/';
    } else {
        len = 0xFFFFFFFFu;
    }
    CopyBytes(out + len + game_len + 2, qpath, qpath_len + 1);
    uint32_t p = slash;
    if (at<uint8_t>(p, 0)) {
        for (;;) {
            const uint8_t c = at<uint8_t>(p, 0);
            if (c == '/' || c == '\\') at<uint8_t>(p, 0) = '\\';
            const uint8_t next = at<uint8_t>(p, 1);
            p++;
            if (!next) break;
        }
    }
    ctx.eax = p, ctx.ecx = qpath_len, ctx.edx = slash;
}

// Info_SetValueForKey: key set to value in an info string: the value copied without backslashes, semicolons and
// quotes (from at most its first 0x3ff characters) into the game's frame, an error (Com_Error 1) for a key with one of
// them, the key's old pair removed (Info_RemoveKey), and with a value left "\\key\\value" (0x00833714) made by
// Com_sprintf in the frame and appended, with no check of the info string's room. eax, ecx and edx as the game
// leaves them; the frame's two buffers at the game's places from the entry esp
void Info_SetValueForKey(uint32_t value, uint32_t key, uint32_t info, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t clean = entry - 0x800, pair = entry - 0x400;
    GameEsp esp(entry - 0x810);
    const uint32_t keep_edi = ctx.edi;
    uint32_t n = 0;
    for (uint32_t i = 0; i < 0x3FF; i++) {
        const uint8_t c = at<uint8_t>(value + i, 0);
        if (!c) break;
        if (c == '\\' || c == ';' || c == '"') continue;
        at<uint8_t>(clean + n++, 0) = c;
    }
    at<uint8_t>(clean + n, 0) = 0;
    const RegArg game_regs[] = {{&X86Context::ebx, key}, {&X86Context::ebp, info}, {&X86Context::esi, value},
                                {&X86Context::edi, keep_edi}};
    auto strchr_ = [&](uint32_t c) {
        return CallScratch(kStrchr, {game_regs[0], game_regs[1], game_regs[2], game_regs[3]}, {key, c});
    };
    if (strchr_('\\')) CallScratch(kComError, {game_regs[0], game_regs[1], game_regs[2]}, {1, 0x00833784, key, value});
    if (strchr_(';')) CallScratch(kComError, {game_regs[0], game_regs[1], game_regs[2]}, {1, 0x0083374C, key, value});
    if (strchr_('"')) CallScratch(kComError, {game_regs[0], game_regs[1], game_regs[2]}, {1, 0x0083371C, key, value});
    CallScratch(kInfoRemoveKey, {{&X86Context::eax, info}, game_regs[0], game_regs[1], game_regs[2]}, {});
    const uint8_t first = at<uint8_t>(clean, 0);
    ctx.eax = (ctx.eax & ~0xFFu) | first;
    if (!first) return;
    CallScratch(kComSprintf, {{&X86Context::esi, 0x400}, {&X86Context::edi, pair}, game_regs[0], game_regs[1]},
                {0x00833714, key, clean});
    const uint32_t size = StrLen_qcommon_misc(pair) + 1;
    const uint32_t end = info + StrLen_qcommon_misc(info);
    CopyBytes(end, pair, size);
    ctx.eax = size, ctx.ecx = 0, ctx.edx = pair;
}

// Info_SetValueForKey_Big: the same for a big info string (0x400 bytes): an error (Com_Error 1, 0x008336e8) for an
// info string already that long, the old pair removed by Info_RemoveKey_Big (0x2a9140, the string in ecx), and an
// error (0x008336a0) when the new pair would not fit; the pair appended all the same. eax, ecx and edx as the game
// leaves them; the frame's two buffers at the game's places from the entry esp
void Info_SetValueForKey_Big(uint32_t key, uint32_t info, uint32_t value, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t clean = entry - 0x800, pair = entry - 0x400;
    GameEsp esp(entry - 0x80C);
    const RegArg game_regs[] = {{&X86Context::ebx, key}, {&X86Context::ebp, info}, {&X86Context::esi, value}};
    if (StrLen_qcommon_misc(info) >= 0x400) CallScratch(kComError, {game_regs[0], game_regs[1]}, {1, 0x008336E8});
    uint32_t n = 0;
    for (uint32_t i = 0; i < 0x3FF; i++) {
        const uint8_t c = at<uint8_t>(value + i, 0);
        if (!c) break;
        if (c == '\\' || c == ';' || c == '"') continue;
        at<uint8_t>(clean + n++, 0) = c;
    }
    at<uint8_t>(clean + n, 0) = 0;
    auto strchr_ = [&](uint32_t c) { return CallScratch(kStrchr, {game_regs[0], game_regs[1], game_regs[2]}, {key, c}); };
    if (strchr_('\\')) CallScratch(kComError, {game_regs[0], game_regs[1], game_regs[2]}, {1, 0x00833784, key, value});
    if (strchr_(';')) CallScratch(kComError, {game_regs[0], game_regs[1], game_regs[2]}, {1, 0x0083374C, key, value});
    if (strchr_('"')) CallScratch(kComError, {game_regs[0], game_regs[1], game_regs[2]}, {1, 0x0083371C, key, value});
    CallScratch(0x002A9140, {{&X86Context::ecx, info}, game_regs[0], game_regs[1], game_regs[2]}, {});
    const uint8_t first = at<uint8_t>(clean, 0);
    ctx.eax = (ctx.eax & ~0xFFu) | first;
    if (!first) return;
    const uint32_t keep_edi = ctx.edi;
    at<uint32_t>(entry, -0x810) = keep_edi;
    t_ctx->esp = entry - 0x810;
    CallScratch(kComSprintf, {{&X86Context::esi, 0x400}, {&X86Context::edi, pair}, game_regs[0], game_regs[1]},
                {0x00833714, key, clean});
    ctx.eax = StrLen_qcommon_misc(pair) + StrLen_qcommon_misc(info);
    if (ctx.eax > 0x400)
        CallScratch(kComError, {{&X86Context::esi, info + 1}, {&X86Context::edi, pair}, game_regs[0], game_regs[1]},
                    {1, 0x008336A0, key, value, info});
    const uint32_t size = StrLen_qcommon_misc(pair) + 1;
    const uint32_t end = info + StrLen_qcommon_misc(info);
    CopyBytes(end, pair, size);
    ctx.eax = size, ctx.ecx = 0, ctx.edx = pair;
}

// base in eax, game in ecx; qpath, out and the quiet flag on the stack
DECOMP_FUNC(00297EF0) {
    using decomp::Arg;
    decomp::FS_BuildOSPath(ctx.eax, ctx.ecx, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// the text in eax, the token limit on the stack
DECOMP_FUNC(002AA8B0) {
    decomp::Cmd_TokenizeString(ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the value in eax, the key in ecx, the info string on the stack
DECOMP_FUNC(002AFF40) {
    decomp::Info_SetValueForKey(ctx.eax, ctx.ecx, decomp::Arg(ctx, 0), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the key in eax; the info string and the value on the stack
DECOMP_FUNC(002AFDB0) {
    decomp::Info_SetValueForKey_Big(ctx.eax, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// FS_CreatePath: 1 when the path holds either of the two strings at 0x8380a4 and 0x8380a0 (".." and "::"), which the
// game refuses; else the path walked from its second character (each '\\' written back as it is) and 0
uint32_t FS_CreatePath(uint32_t path) {
    X86Context& ctx = *t_ctx;
    if (CallScratch(kStrstr, {}, {path, 0x008380A4})) return 1;
    if (CallScratch(kStrstr, {}, {path, 0x008380A0})) return 1;
    uint8_t c = at<uint8_t>(path, 1);
    ctx.ecx = (ctx.ecx & ~0xFFu) | c;
    for (uint32_t p = path + 1; c; p++) {
        if (at<uint8_t>(p, 0) == 0x5C) at<uint8_t>(p, 0) = 0x5C;
        c = at<uint8_t>(p, 1);
        ctx.ecx = (ctx.ecx & ~0xFFu) | c;
    }
    return 0;
}

// Cvar_WriteNamedValues: "name value" lines (the format at 0x834544) of each named cvar into a buffer, a missing
// cvar's value the empty string 0x82dfeb; 0 when the buffer runs out (_snprintf below 0), else 1
uint32_t Cvar_WriteNamedValues(uint32_t names, int32_t count, uint32_t buf, uint32_t size, uint32_t entry) {
    GameEsp game(entry - 0x10);
    for (int32_t i = 0; i < count; i++) {
        const uint32_t var = CallScratch(kCvarFindVar, {}, {at<uint32_t>(names + uint32_t(i) * 4, 0)});
        const uint32_t value = var ? at<uint32_t>(var, 4) : 0x0082DFEBu;
        const int32_t n = int32_t(CallScratch(kSnprintf, {{&X86Context::eax, value}},
                                              {buf, size, 0x00834544, at<uint32_t>(names + uint32_t(i) * 4, 0), value}));
        if (n < 0) return 0;
        buf += uint32_t(n);
        size -= uint32_t(n);
    }
    return 1;
}

// the path in esi; the answer in eax
DECOMP_FUNC(00295EB0) {
    ctx.eax = decomp::FS_CreatePath(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the names, their count, the buffer and its size on the stack; the answer in eax
DECOMP_FUNC(0029C4F0) {
    using decomp::Arg;
    ctx.eax = decomp::Cvar_WriteNamedValues(Arg(ctx, 0), int32_t(Arg(ctx, 1)), Arg(ctx, 2), Arg(ctx, 3), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// Com_EmptyUnused_234AC0 (00234AC0)
void Com_EmptyUnused_234AC0(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_2935C0 (002935C0)
void Com_EmptyUnused_2935C0(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_2935D0 (002935D0)
void Com_EmptyUnused_2935D0(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_2935E0 (002935E0)
void Com_EmptyUnused_2935E0(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_293660 (00293660)
void Com_EmptyUnused_293660(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_293670 (00293670)
void Com_EmptyUnused_293670(X86Context& c) {
    return Ret(c);
}

// Sys_EmptyUnused_293830 (00293830)
void Sys_EmptyUnused_293830(X86Context& c) {
    return Ret(c);
}

// Sys_EmptyUnused_293840 (00293840)
void Sys_EmptyUnused_293840(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_293880 (00293880)
void Com_EmptyUnused_293880(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_2938F1 (002938F1)
void Com_EmptyUnused_2938F1(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_293920 (00293920)
void Com_EmptyUnused_293920(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_293930 (00293930)
void Com_EmptyUnused_293930(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_293940 (00293940)
void Com_EmptyUnused_293940(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_293950 (00293950)
void Com_EmptyUnused_293950(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_293C70 (00293C70)
void Com_EmptyUnused_293C70(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_2AA150 (002AA150)
void Com_EmptyUnused_2AA150(X86Context& c) {
    return Ret(c);
}

DECOMP_FUNC(00234AC0) { decomp::Com_EmptyUnused_234AC0(ctx); }

DECOMP_FUNC(002935C0) { decomp::Com_EmptyUnused_2935C0(ctx); }

DECOMP_FUNC(002935D0) { decomp::Com_EmptyUnused_2935D0(ctx); }

DECOMP_FUNC(002935E0) { decomp::Com_EmptyUnused_2935E0(ctx); }

DECOMP_FUNC(00293660) { decomp::Com_EmptyUnused_293660(ctx); }

DECOMP_FUNC(00293670) { decomp::Com_EmptyUnused_293670(ctx); }

DECOMP_FUNC(00293830) { decomp::Sys_EmptyUnused_293830(ctx); }

DECOMP_FUNC(00293840) { decomp::Sys_EmptyUnused_293840(ctx); }

DECOMP_FUNC(00293880) { decomp::Com_EmptyUnused_293880(ctx); }

DECOMP_FUNC(002938F1) { decomp::Com_EmptyUnused_2938F1(ctx); }

DECOMP_FUNC(00293920) { decomp::Com_EmptyUnused_293920(ctx); }

DECOMP_FUNC(00293930) { decomp::Com_EmptyUnused_293930(ctx); }

DECOMP_FUNC(00293940) { decomp::Com_EmptyUnused_293940(ctx); }

DECOMP_FUNC(00293950) { decomp::Com_EmptyUnused_293950(ctx); }

DECOMP_FUNC(00293C70) { decomp::Com_EmptyUnused_293C70(ctx); }

DECOMP_FUNC(002AA150) { decomp::Com_EmptyUnused_2AA150(ctx); }

// Sys_ForceCrash (00293850): 0x12345678 written to address 0, to crash on purpose
void Sys_ForceCrash(X86Context& c) {
    W32(0x0u, 0x12345678u);
    return Ret(c);
}

DECOMP_FUNC(00293850) { decomp::Sys_ForceCrash(ctx); }

// Com_Thunk_1FB470 (002AA130): a jump to 0x1FB470
void Com_Thunk_1FB470(X86Context& c) {
    return Jump(c, 0x001FB470);
}

// Com_ClearFirstByte (002AB370): the byte at eax cleared (in: EAX)
void Com_ClearFirstByte(X86Context& c) {
    W8(c.eax, uint8_t(0x0u));
    return Ret(c);
}

// Res_Destruct_2AFC80 (002AFC80): the vtable set to 0x832634, then on to ResourceManager_Destruct (in: ECX)
void Res_Destruct_2AFC80(X86Context& c) {
    W32(c.ecx, 0x832634u);
    return Jump(c, 0x0028D7D0);
}

DECOMP_FUNC(002AA130) { decomp::Com_Thunk_1FB470(ctx); }

DECOMP_FUNC(002AB370) { decomp::Com_ClearFirstByte(ctx); }

DECOMP_FUNC(002AFC80) { decomp::Res_Destruct_2AFC80(ctx); }

// Com_SetGlobal95F590 (002936F0): 0x95F590 set to 1
void Com_SetGlobal95F590(X86Context& c) {
    W32(0x95F590u, 0x1u);
    return Ret(c);
}

// Com_SetGlobal95F594 (00293890): 0x95F594 set to 1
void Com_SetGlobal95F594(X86Context& c) {
    W32(0x95F594u, 0x1u);
    return Ret(c);
}

// Com_SetGlobal8D5A70 (00293E60): eax stored at 0x8D5A70 (in: EAX)
void Com_SetGlobal8D5A70(X86Context& c) {
    W32(0x8D5A70u, c.eax);
    return Ret(c);
}

DECOMP_FUNC(002936F0) { decomp::Com_SetGlobal95F590(ctx); }

DECOMP_FUNC(00293890) { decomp::Com_SetGlobal95F594(ctx); }

DECOMP_FUNC(00293E60) { decomp::Com_SetGlobal8D5A70(ctx); }
