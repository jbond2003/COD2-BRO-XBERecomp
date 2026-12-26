// Reference only, not compiled: the readable versions of functions of src/decomp/ui/ui_panel.cpp. What runs is the exact version,
// written to the original's registers, under the same address (DECOMP_FUNC) in src/decomp.

uint32_t Low8(uint32_t reg, uint8_t v) { return (reg & ~0xFFu) | v; }

// triangle a in edi; the indices, triangle b and the quad on the stack
DECOMP_FUNC(003101D0) {
    ctx.eax = decomp::Panel_TrianglePairToQuad(decomp::Arg(ctx, 0), ctx.edi, decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// the panel in esi
DECOMP_FUNC(00310010) {
    ctx.eax = decomp::Panel_Draw(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// Panel_Load (esi the panel file's data, edi the panel; the name, ret 4): false (al 0) without data; else the name
// copied into the panel (+0x1d, 0x40 bytes), the element defaults made in the 16-aligned frame (the three vectors
// 0x82e160, 0x82e170, 0x82e180 scaled by 0x82e140, the colour words 0x82e290..0x82e29c) and each element of the file
// (a little-endian count first) read by Panel_ParseElement (0x3370d0: ecx the panel; the data, the read offset, the
// defaults); true (al 1)
uint32_t Panel_Load(uint32_t data, uint32_t panel, uint32_t name, uint32_t eax) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t a = ((entry - 4) & ~15u) - 0x4C;  // push ebp, the aligned frame
    ctx.esp = a - 4;                                 // push ebx
    const uint32_t offset = a + 8, defaults = a + 0x0C;
    kernel::W32(offset, 0);
    if (data == 0) {
        ctx.esp = entry;
        return eax & ~0xFFu;
    }
    Call(kStrncpy, {panel + 0x1D, name, 0x40});
    const float scale = g(0x0082E140);
    for (int i = 0; i < 4; i++) ctx.xmm[0].f[i] = scale;
    for (uint32_t v = 0; v < 3; v++)
        for (uint32_t i = 0; i < 4; i++) {
            ctx.xmm[1].f[i] = at<float>(0x0082E160 + v * 0x10, i * 4) * scale;
            title_global<float>(defaults + v * 0x10 + i * 4) = ctx.xmm[1].f[i];
        }
    for (uint32_t i = 0; i < 4; i++) kernel::W32(defaults + 0x30 + i * 4, title_global<uint32_t>(0x0082E290 + i * 4));
    const uint32_t read = kernel::R32(offset);
    const uint32_t count = uint32_t(title_global<uint8_t>(data + read)) | uint32_t(title_global<uint8_t>(data + read + 1)) << 8 |
                           uint32_t(title_global<uint8_t>(data + read + 2)) << 16 | uint32_t(title_global<uint8_t>(data + read + 3)) << 24;
    eax = read + 4;
    kernel::W32(offset, eax);
    for (int32_t n = int32_t(count); n > 0; n--)
        eax = CallRegs(0x003370D0, {{kEax, defaults}, {kEcx, panel}, {kEbx, uint32_t(n)}, {kEsi, data}, {kEdi, panel}},
                       {data, offset, defaults});
    ctx.esp = entry;
    return (eax & ~0xFFu) | 1;
}

// Panel_CreateText (eax the read offset's address; the panel, the panel file's data, the element defaults, the name
// and the visibility, ret 0x14): a text element read from the file at the offset: its font's name (0x316580 into a
// script string made by 0x11d5d0 in the frame), its colour (four bytes, kept as b2 b1 b0 b3), its alignment byte, its
// wrap width (kept twice), its scale, its line count (a 16-bit word), its id and two vectors (0x316480: its position,
// then its size). The font's name is looked up among the fonts (0x30f2b0, eax the name past the string's 6-byte header
// or 0: its index at 0x95f7e8, 8 for none); the alignment's low two bits make the horizontal flag (0: 0x10, 3: 0x20,
// else 0) and bits 2-3 the vertical one (0: 0x40, 0xc: 0x80, else 0); the position moves left/right by the width and
// up/down by the height for those flags, its depth 0, and the defaults' vector (+0x30) is added lane by lane in the
// 16-aligned frame (x, y, and the depth truncated). One line makes a plain text base (0x60 bytes, 0x315b10, esi the
// text), more or none a UIText (0x98 bytes, UIText_Construct, ecx the vertical flag, edx the horizontal) given its
// lines (+0x13c, UIText_AllocLines), +0x96 1 (+0x130), the wrap width divided by the scale unless the scale is 0
// (0x83eafc; +0xe4) and the width times 2 (0x83eba8; +0x11c). Then the name (+0x68), the visibility (+0x18), the moved
// position (+0x20), the id (+0x8c), the text added to the panel's elements (+0xc, 0x138c0, from the frame slot) and
// the script string released (0x11d640, its eax returned). Allocation failures are not checked past the allocation
uint32_t Panel_CreateText(uint32_t offset_ptr, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t panel = kernel::R32(entry + 4), data = kernel::R32(entry + 8), defaults = kernel::R32(entry + 0x0C);
    const uint32_t name = kernel::R32(entry + 0x10), visibility = kernel::R32(entry + 0x14);
    const uint32_t saved[4] = {ctx.ebx, ctx.esi, ctx.edi, ctx.ebp};
    ctx.ebp = entry - 4;                               // push ebp; mov ebp, esp
    const uint32_t s = ((entry - 4) & ~15u) - 0x80;    // the aligned frame, after sub 0x74 and push ebx, esi, edi
    ctx.esp = s;
    ctx.ebx = data;
    ctx.esi = offset_ptr;
    const uint32_t str = s + 0x1C;  // the font's name
    CallRegs(0x0011D5D0, {{kEcx, str}}, {0});
    CallRegs(0x00316580, {{kEax, str}, {kEcx, str}, {kEdi, data}}, {str});
    auto byte = [&](uint32_t o) { return uint32_t(title_global<uint8_t>(data + o)); };
    auto le32 = [&](uint32_t o) { return byte(o) | byte(o + 1) << 8 | byte(o + 2) << 16 | byte(o + 3) << 24; };
    const uint32_t off = kernel::R32(offset_ptr);
    title_global<uint8_t>(s + 0x14) = uint8_t(byte(off + 2));
    title_global<uint8_t>(s + 0x16) = uint8_t(byte(off));
    title_global<uint8_t>(s + 0x15) = uint8_t(byte(off + 1));
    title_global<uint8_t>(s + 0x13) = uint8_t(byte(off + 4));  // the alignment
    title_global<uint8_t>(s + 0x17) = uint8_t(byte(off + 3));
    for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = 0;
    ctx.xmm[0].f[0] = g(0x00922EB8);
    for (const uint32_t o : {0x54u, 0x58u, 0x5Cu, 0x48u, 0x4Cu}) kernel::W32(s + o, ctx.xmm[0].u[0]);
    const uint32_t wrap = le32(off + 5);
    kernel::W32(s + 0x24, wrap);
    kernel::W32(s + 0x28, wrap);
    kernel::W32(s + 0x18, le32(off + 9));  // the scale
    kernel::W32(s + 0x20, uint32_t(int32_t(int16_t(uint16_t(byte(off + 13) | byte(off + 14) << 8)))));  // the lines
    const uint32_t id = le32(off + 15);
    kernel::W32(offset_ptr, off + 19);
    kernel::W32(s + 0x2C, id);
    CallRegs(0x00316480, {{kEax, data}, {kEcx, offset_ptr}, {kEdx, id}, {kEdi, s + 0x54}}, {});
    CallRegs(0x00316480, {{kEax, data}, {kEcx, offset_ptr}, {kEdi, s + 0x48}}, {});
    const uint32_t handle = kernel::R32(str);
    const uint32_t type = CallRegs(0x0030F2B0, {{kEax, handle ? handle + 6 : 0}, {kEdi, s + 0x48}}, {0});
    const uint32_t align = title_global<uint8_t>(s + 0x13);
    uint32_t halign = 0, valign = 0;
    switch (align & 3) {
    case 0: halign = 0x10; break;
    case 3: halign = 0x20; break;
    default: break;
    }
    switch (align & 0x0C) {
    case 0: valign = 0x40; break;
    case 0x0C: valign = 0x80; break;
    default: break;
    }
    ctx.ebx = type;
    ctx.esi = halign;
    ctx.edi = valign;
    for (const uint32_t o : {0u, 4u, 8u}) kernel::W32(s + 0x30 + o, kernel::R32(s + 0x54 + o));
    for (int i = 0; i < 4; i++) ctx.xmm[1].u[i] = 0;
    ctx.xmm[1].u[0] = kernel::R32(s + 0x30);
    if (halign == 0x10) ctx.xmm[1].f[0] = ctx.xmm[1].f[0] - title_global<float>(s + 0x48);
    else if (halign == 0x20) ctx.xmm[1].f[0] = ctx.xmm[1].f[0] + title_global<float>(s + 0x48);
    for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = 0;
    ctx.xmm[0].u[0] = kernel::R32(s + 0x34);
    if (valign == 0x40) ctx.xmm[0].f[0] = ctx.xmm[0].f[0] - title_global<float>(s + 0x4C);
    else if (valign == 0x80) ctx.xmm[0].f[0] = ctx.xmm[0].f[0] + title_global<float>(s + 0x4C);
    const float x = ctx.xmm[1].f[0], y = ctx.xmm[0].f[0];
    title_global<float>(s + 0x54) = x;
    title_global<float>(s + 0x58) = y;
    kernel::W32(s + 0x5C, 0);
    // the defaults' vector added to the position, lane by lane: x into +0x70, y into +0x60, the depth into +0x30
    const X86Xmm d = at<X86Xmm>(defaults, 0x30);
    X86Xmm v = d;
    v.f[0] = v.f[0] + x;
    at<X86Xmm>(s, 0x70) = v;
    for (int i = 0; i < 4; i++) ctx.xmm[0].f[i] = y + d.f[1];
    at<X86Xmm>(s, 0x60) = ctx.xmm[0];
    for (int i = 0; i < 4; i++) ctx.xmm[2].f[i] = d.f[1];
    const float z = title_global<float>(s + 0x38);
    for (int i = 0; i < 4; i++) ctx.xmm[1].f[i] = d.f[2];
    for (int i = 0; i < 4; i++) ctx.xmm[0].f[i] = z + d.f[2];
    at<X86Xmm>(s, 0x30) = ctx.xmm[0];
    const uint32_t colour = kernel::R32(s + 0x14), scale = kernel::R32(s + 0x18);
    const uint32_t px = kernel::R32(s + 0x70), py = kernel::R32(s + 0x60);
    const uint32_t depth = uint32_t(sse_cvtt(title_global<float>(s + 0x30)));
    uint32_t object = 0;
    if (kernel::R32(s + 0x20) == 1) {
        if (const uint32_t mem = Call(kAlloc, {0x60}))
            object = CallRegs(0x00315B10, {{kEax, mem}, {kEcx, px}, {kEdx, py}, {kEsi, mem}},
                              {type, 0x0082DFEB, px, py, depth, 8, scale, halign, valign, colour});
    } else {
        if (const uint32_t mem = Call(kAlloc, {0x98})) {
            const uint32_t args[8] = {mem, type, px, py, depth, 8, scale, colour};
            for (uint32_t i = 0; i < 8; i++) kernel::W32(s - 0x20 + i * 4, args[i]);
            kernel::W32(s - 0x24, 0x0032BFD7);
            ctx.esp = s - 0x24;
            const uint32_t eax = ctx.eax;
            ctx.eax = mem;
            object = UIText_Construct(valign, halign);
            ctx.eax = eax;
            ctx.esp = s;
        }
        uint32_t vt = at<uint32_t>(object, 0);
        CallRegs(at<uint32_t>(vt, 0x13C), {{kEax, vt}, {kEcx, object}, {kEsi, object}}, {kernel::R32(s + 0x20)});
        vt = at<uint32_t>(object, 0);
        CallRegs(at<uint32_t>(vt, 0x130), {{kEcx, object}, {kEdx, vt}, {kEsi, object}}, {1});
        for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = 0;
        ctx.xmm[0].u[0] = kernel::R32(s + 0x18);
        uint32_t wrapped;
        if (ctx.xmm[0].f[0] == g(0x0083EAFC)) {
            wrapped = kernel::R32(s + 0x28);
        } else {
            ctx.xmm[1].f[0] = float(int32_t(kernel::R32(s + 0x24)));
            ctx.xmm[1].f[0] = ctx.xmm[1].f[0] / ctx.xmm[0].f[0];
            wrapped = uint32_t(sse_cvtt(ctx.xmm[1].f[0]));
        }
        vt = at<uint32_t>(object, 0);
        CallRegs(at<uint32_t>(vt, 0xE4), {{kEax, wrapped}, {kEcx, object}, {kEdx, vt}, {kEsi, object}}, {wrapped});
        for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = 0;
        ctx.xmm[0].f[0] = title_global<float>(s + 0x48) * g(0x0083EBA8);
        vt = at<uint32_t>(object, 0);
        const uint32_t width = uint32_t(sse_cvtt(ctx.xmm[0].f[0]));
        CallRegs(at<uint32_t>(vt, 0x11C), {{kEax, vt}, {kEcx, object}, {kEsi, object}}, {width});
    }
    ctx.esi = object;
    kernel::W32(s + 0x18, object);
    uint32_t vt = at<uint32_t>(object, 0);
    CallRegs(at<uint32_t>(vt, 0x68), {{kEax, name}, {kEcx, object}, {kEdx, vt}}, {name});
    vt = at<uint32_t>(object, 0);
    CallRegs(at<uint32_t>(vt, 0x18), {{kEax, visibility}, {kEcx, object}, {kEdx, vt}}, {visibility});
    for (const uint32_t o : {0u, 4u, 8u}) at<uint32_t>(object, 0x20 + o) = kernel::R32(s + 0x54 + o);
    vt = at<uint32_t>(object, 0);
    CallRegs(at<uint32_t>(vt, 0x8C), {{kEax, vt}, {kEcx, object}, {kEdx, kernel::R32(s + 0x5C)}}, {kernel::R32(s + 0x2C)});
    CallRegs(0x000138C0, {{kEdx, s + 0x18}, {kEsi, panel + 0x0C}}, {s + 0x18});
    const uint32_t eax = CallRegs(0x0011D640, {{kEcx, str}, {kEsi, panel + 0x0C}}, {});
    ctx.ebx = saved[0], ctx.esi = saved[1], ctx.edi = saved[2], ctx.ebp = saved[3];
    ctx.esp = entry;
    return eax;
}

// the panel file's data in esi, the panel in edi; the name (ret 4); al the answer
DECOMP_FUNC(00337380) {
    ctx.eax = decomp::Panel_Load(ctx.esi, ctx.edi, decomp::Arg(ctx, 0), ctx.eax);
    ctx.esp += 4 + 4;
}

// eax the read offset's address; the panel, the data, the defaults, the name and the visibility (ret 0x14)
DECOMP_FUNC(0032BD00) {
    ctx.eax = decomp::Panel_CreateText(ctx.eax, ctx.esp);
    ctx.esp += 4 + 0x14;
}

uint32_t Panel_FreeElements(uint32_t panel);

uint32_t Panel_Clear(uint32_t panel);

// Panel's deleting destructor (the panel in esi): cleared, freed with flags bit 0; returns the panel
uint32_t Panel_DeletingDtor(uint32_t panel, uint32_t flags) {
    Panel_Clear(panel);
    if (flags & 1) Call(kFree, {panel});
    return panel;
}

// the panel in eax
DECOMP_FUNC(00316620) {
    ctx.eax = decomp::Panel_FreeElements(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the panel in esi, the flags on the stack (ret 4)
DECOMP_FUNC(000121D0) {
    ctx.eax = decomp::Panel_DeletingDtor(ctx.esi, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// a string read from a panel file (the data at base, the read offset at *cursor): a 16-bit length, then that many
// characters appended one by one to out, the offset moved past each before its append. Each character goes out as
// the game's local holds it: its low byte over the ecx the function was given (pushed there). The appends run at
// the game's depth (3 registers pushed). eax the last append's, or the length
uint32_t Panel_ReadString(uint32_t cursor, uint32_t base, uint32_t out, uint32_t ecx) {
    X86Context& ctx = *t_ctx;
    const uint32_t start = at<uint32_t>(cursor, 0);
    const int32_t length = int16_t(at<uint8_t>(start + base, 0) | at<uint8_t>(start + base, 1) << 8);
    at<uint32_t>(cursor, 0) = start + 2;
    if (length <= 0) return uint32_t(length);
    const uint32_t entry = ctx.esp;
    ctx.esp = entry - 0xC;
    uint32_t eax = 0;
    for (int32_t i = 0; i < length; i++) {
        const uint32_t offset = at<uint32_t>(cursor, 0);
        const uint32_t c = at<uint8_t>(offset + base, 0);
        at<uint32_t>(cursor, 0) = offset + 1;
        eax = CallReg(&X86Context::ecx, out, kStringAppend, {(ecx & ~0xFFu) | c});
    }
    ctx.esp = entry;
    return eax;
}

// a panel's layer set (the panel in edi, the layer on the stack): every picture (+0, count +8), then every text
// (+0xc, count +0x14) given its own depth (vtable +0x28, on the x87 stack, as a float) at that layer (+0x1c, (depth,
// layer)). eax the text count
uint32_t Panel_SetLayer(uint32_t panel, uint32_t layer) {
    for (uint32_t list : {0u, 0xCu}) {
        for (uint32_t i = 0; i < at<uint32_t>(panel, list + 8); i++) {
            const uint32_t element = at<uint32_t>(at<uint32_t>(panel, list), i * 4);
            const uint32_t vtable = at<uint32_t>(element, 0);
            const uint32_t eax = CallRegs(at<uint32_t>(vtable, 0x28), {{&X86Context::ecx, element}, {&X86Context::eax, at<uint32_t>(panel, list)}}, {});
            const float depth = float(PopSt0());
            CallRegs(at<uint32_t>(vtable, 0x1C), {{&X86Context::ecx, element}, {&X86Context::eax, eax}}, {Bits(depth), layer});
        }
    }
    return at<uint32_t>(panel, 0x14);
}

// the cursor in esi, the data in edi, the out on the stack
DECOMP_FUNC(00316580) {
    ctx.eax = decomp::Panel_ReadString(ctx.esi, ctx.edi, decomp::Arg(ctx, 0), ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the panel in edi, the layer on the stack (ret 4)
DECOMP_FUNC(00310070) {
    ctx.eax = decomp::Panel_SetLayer(ctx.edi, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}
