// The client game's setup and commands: config strings and server info, cvars, console commands and the scores
// toggle, and the status label.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

#include <optional>

namespace decomp {
namespace {

constexpr uint32_t kTime = 0x0097253C;             // cg.time
constexpr uint32_t kConfigStrings = 0x009606B8;     // cgs.gameState: a pointer per config string, its text 6 bytes in
constexpr uint32_t kPrintf = 0x00277660;            // CG_Printf(format, ...)
constexpr uint32_t kCvarUpdate = 0x00296EC0;        // Cvar_Update(ebx vmCvar)
constexpr uint32_t kInfoValueForKey = 0x002B8F50;   // Info_ValueForKey(ecx info, edi key)
constexpr uint32_t kAtof = 0x001EF056;              // atof(text): the result on the x87 stack

// the game's stack depth for the life of the scope (its pushes, or a call's return address)
struct StackDepth {
    uint32_t saved;
    explicit StackDepth(uint32_t bytes) : saved(t_ctx->esp) { t_ctx->esp -= bytes; }
    ~StackDepth() { t_ctx->esp = saved; }
};

// a config string's text, 0 (the guest's address 0) when it is out of range or unset
uint32_t ConfigStringAt(uint32_t slot) {
    if (slot < kConfigStrings || slot >= kConfigStrings + 0x1000) return 0;
    const uint32_t p = title_global<uint32_t>(slot);
    return p != 0 ? p + 6 : 0;
}

// atof of a text, the x87 result taken off and kept as a float
float Atof(uint32_t text) {
    X86Context& ctx = *t_ctx;
    Call(kAtof, {text});
    const float v = float(X87_ST(0));
    x87_pop(ctx);
    return v;
}

// the n-th command word copied into the argument buffer 0x98b958 (255 bytes, terminated), as CG_Argv inlined does
void ArgvToBuffer(uint32_t n) {
    const uint32_t word =
        title_global<uint32_t>(0x00934248) > n ? title_global<uint32_t>(0x0092DF90 + n * 4) : 0x0082DFEB;
    Call(0x001EED80, {0x0098B958, word, 0xFF});  // strncpy
    title_global<uint8_t>(0x0098BA57) = 0;
}

// a config string's asset (a non-empty text) precached through the import at 0x9284f8 (text, 5)
void PrecacheAsset(uint32_t text) {
    if (at<uint8_t>(text, 0) != 0) Call(title_global<uint32_t>(0x009284F8), {text, 5});
}

// CallRegs with the game's own return address on the stack instead of the host's marker
uint32_t CallRegsFrom(uint32_t ret, uint32_t fn, std::initializer_list<RegArg> regs,
                      std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t saved[8] = {c.eax, c.ecx, c.edx, c.ebx, c.esi, c.edi, c.ebp, c.esp};
    for (const RegArg& r : regs) c.*r.reg = r.value;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, ret);
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    const uint32_t result = c.eax;
    c.eax = saved[0], c.ecx = saved[1], c.edx = saved[2], c.ebx = saved[3];
    c.esi = saved[4], c.edi = saved[5], c.ebp = saved[6], c.esp = saved[7];
    return result;
}

// a jump to another function in place of a return (the frame popped): it runs on the caller's return address
uint32_t TailJump(uint32_t entry, uint32_t fn, std::initializer_list<RegArg> regs) {
    X86Context& c = *t_ctx;
    const uint32_t saved = c.esp;
    c.esp = entry + 4;
    const uint32_t r = CallRegsFrom(title_global<uint32_t>(entry), fn, regs, {});
    c.esp = saved;
    return r;
}

}  // namespace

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

// config string 11 as a number into 0x9730a4
void CG_ParseConfigStringFloat11() { title_global<float>(0x009730A4) = Atof(ConfigStringAt(kConfigStrings + 11 * 4)); }

// config string 9 as a number, handed to the import at 0x928520
void CG_ParseConfigStringFloat9() {
    const uint32_t entry = t_ctx->esp;
    StackDepth local(4);
    const float v = Atof(ConfigStringAt(kConfigStrings + 9 * 4));
    title_global<float>(entry - 4) = v;
    StackDepth atof_argument(4);  // left pushed: the import's call sits under it
    Call(title_global<uint32_t>(0x00928520), {Bits(v)});
}

// one config string's asset precached (index in eax, 0..0x3ff)
void CG_PrecacheConfigStringAsset(int32_t index) {
    PrecacheAsset(index >= 0 && index < 0x400 ? ConfigStringAt(kConfigStrings + uint32_t(index) * 4) : 0);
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

// the server info (config string 0): its map name ("mapname", 0x835230) into cgs.mapname (0x9758c4, "maps/%s.d3dbsp")
void CG_ParseServerinfo() {
    const uint32_t info = ConfigStringAt(kConfigStrings);
    StackDepth pushes(8);
    const uint32_t name = CallRegs(kInfoValueForKey, {{&X86Context::ecx, info}, {&X86Context::edi, 0x00835230}}, {});
    CallRegs(0x002A9460,  // Com_sprintf(edi buffer, esi size; format, ...)
             {{&X86Context::esi, 0x80}, {&X86Context::edi, 0x009758C4}}, {0x00835224, name});
}

// config string 3's value of key 0x838d28 as a number (key 0x838d2c is looked up first and dropped)
int32_t CG_ParseInfoValueT() {
    const uint32_t info = ConfigStringAt(kConfigStrings + 3 * 4);
    StackDepth pushes(8);
    CallRegs(kInfoValueForKey, {{&X86Context::ecx, info}, {&X86Context::edi, 0x00838D2C}, {&X86Context::esi, info}},
             {});
    const uint32_t text = CallRegs(
        kInfoValueForKey, {{&X86Context::ecx, info}, {&X86Context::edi, 0x00838D28}, {&X86Context::esi, info}}, {});
    return int32_t(CallRegs(0x001EEB81, {{&X86Context::esi, info}, {&X86Context::edi, 0x00838D28}}, {text}));  // atoi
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

// the save game copied to hunk memory (0x42c20: size, name, file, line): for each client whether its entity (+0x40
// of its record) is in use (the byte at +4) and its dword at +0, then 0x972f00 (0x60 bytes) and 0x97300c (0x90 bytes)
void CG_CopySaveState() {
    constexpr uint32_t kAlloc = 0x00042C20;
    StackDepth pushes(8);  // esi, edi
    uint32_t record = 0x009760F0;
    for (uint32_t i = 1; int32_t(i) <= title_global<int32_t>(0x0095F4D4); i++, record += 0xC4) {
        const uint32_t e = title_global<uint32_t>(record - 0x84);
        title_global<uint8_t>(record) = (e != 0 && at<uint32_t>(e, 0) != 0) ? 1 : 0;
        const uint32_t p = CallRegs(kAlloc, {{&X86Context::eax, e}, {&X86Context::esi, record}, {&X86Context::edi, i}},
                                    {1, 0x0083534C, 0x00835354, 0x88});
        at<uint8_t>(p, 0) = title_global<uint8_t>(record);
        StackDepth first_arguments(16);
        const uint32_t q =
            CallRegs(kAlloc, {{&X86Context::esi, record}, {&X86Context::edi, i}}, {4, 0x0083534C, 0x00835354, 0x88});
        at<uint32_t>(q, 0) = title_global<uint32_t>(record - 4);
    }
    const uint32_t p = Call(kAlloc, {0x60, 0x0083534C, 0x00835354, 0x88});
    for (uint32_t i = 0; i < 0x60; i += 4) at<uint32_t>(p, i) = title_global<uint32_t>(0x00972F00 + i);
    StackDepth first_arguments(16);
    const uint32_t q = CallRegs(kAlloc, {{&X86Context::ecx, 0}, {&X86Context::esi, 0x00972F60}, {&X86Context::edi, p + 0x60}},
                                {0x90, 0x0083534C, 0x00835354, 0x88});
    for (uint32_t i = 0; i < 0x90; i += 4) at<uint32_t>(q, i) = title_global<uint32_t>(0x0097300C + i);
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

namespace {

constexpr uint32_t kDrawStretchPic = 0x00928530;  // the renderer's DrawStretchPic (import slot)
constexpr uint32_t kDrawRotatedPic = 0x00928538;  // the renderer's rotated stretch pic (import slot)
constexpr uint32_t kDrawText = 0x00928578;        // the renderer's text draw (import slot)
constexpr uint32_t kFadeColor = 0x0098AD68;       // the fade colour CG_FadeColor and the white flash fill (rgba)

void SetXmm(uint32_t reg, float lane0) {
    X86Context& ctx = *t_ctx;
    ctx.xmm[reg].u[0] = Bits(lane0);
    ctx.xmm[reg].u[1] = 0;
    ctx.xmm[reg].u[2] = 0;
    ctx.xmm[reg].u[3] = 0;
}

// the white fade colour (1, 1, 1, alpha 0x94b5d8 times `fraction`) into 0x98ad68
void FillFadeColor(float one, float fraction) {
    const float alpha = fraction * g(0x0094B5D8);
    title_global<float>(kFadeColor + 8) = one;
    title_global<float>(kFadeColor + 4) = one;
    title_global<float>(kFadeColor) = one;
    title_global<float>(kFadeColor + 0xC) = alpha;
}

// the fraction left of the last 100 ms (`left` ms of them): left / 100 (0x83eb94) under 100, else 1 (in `one`'s
// register, as the game moves it)
float LastTenthFraction(int32_t left, float one, uint32_t reg) {
    if (left < 100) {
        const float n = float(left);
        const float fraction = n * g(0x0083EB94);
        t_ctx->xmm[reg].u[0] = Bits(fraction);
        return fraction;
    }
    SetXmm(reg, one);
    return one;
}

}  // namespace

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
    return Call(title_global<uint32_t>(kDrawRotatedPic),
                {at<uint32_t>(args, 0), at<uint32_t>(args, 4), at<uint32_t>(args, 8), at<uint32_t>(args, 0xC),
                 at<uint32_t>(args, 0x10), at<uint32_t>(args, 0x14), at<uint32_t>(args, 0x18), at<uint32_t>(args, 0x1C),
                 at<uint32_t>(args, 0x20), material});
}

// CG_FadeColor (edx start time, ecx total ms): 0 when not started or over; else the white fade colour 0x98ad68 with
// the alpha falling over the last 100 ms
uint32_t CG_FadeColor(uint32_t start, uint32_t total) {
    X86Context& ctx = *t_ctx;
    if (start == 0) return 0;
    const uint32_t t = title_global<uint32_t>(kTime) - start;
    if (!(Wrap(t) < Wrap(total))) return 0;
    const float one = g(0x0083EB20);
    const uint32_t left = total - t;
    ctx.ecx = left;
    const float fraction = LastTenthFraction(Wrap(left), one, 1);
    FillFadeColor(one, fraction);
    SetXmm(0, fraction * g(0x0094B5D8));
    return kFadeColor;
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

namespace {

void SetXmmFull(uint32_t reg, float lane0) {
    X86Context& ctx = *t_ctx;
    ctx.xmm[reg].u[0] = Bits(lane0);
    ctx.xmm[reg].u[1] = 0;
    ctx.xmm[reg].u[2] = 0;
    ctx.xmm[reg].u[3] = 0;
}

}  // namespace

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


namespace {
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
}  // namespace
}  // namespace decomp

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

// edx start time, ecx total; the colour or 0 in eax
DECOMP_FUNC(00275E50) {
    ctx.eax = decomp::CG_FadeColor(ctx.edx, ctx.ecx);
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
