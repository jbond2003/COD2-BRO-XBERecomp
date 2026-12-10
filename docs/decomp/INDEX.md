# Decompiled code: index

The decompiled functions in `src/decomp` are sorted by engine system (one folder each) and engine module (one file
each). Names and modules follow SmokeDoggy044's CoD2 BRO custom engine where he names a function; the others were
placed by their name or by their neighbours in the game's code. Each file keeps, part by part, the notes of the batch
its functions were done in (`// ---- from <batch>.cpp ----`). Every function's row in PROGRESS.md names its file.

**Done** counts the decompiled functions in a folder. **Left** counts the game's own functions (Ghidra's list of
default.xbe, without the Xbox libraries and the C runtime) of that system not decompiled yet; functions not yet named
are placed by their neighbours, so the split of what is left is an estimate. The mission script sections (PROLOGUE to
DRAGEETH, 5324 functions) are not counted here: none is decompiled yet.

| System | Folder | What it holds | Done | Left |
|---|---|---|---|---|
| Server | `src/decomp/server` | the server: snapshots, client slots, the game loop host | 128 | 16 |
| Client | `src/decomp/client` | the client: input, pads, rumble, Xbox Live glue, connection | 292 | 55 |
| Server game | `src/decomp/game` | the server game: actors (AI), players, entities, vehicles and turrets, weapons and bullets, player movement | 1250 | 292 |
| Client game (cgame) | `src/decomp/cgame` | the client game: HUD, view and camera, client entities, weapon feel | 381 | 51 |
| Script | `src/decomp/script` | the script VM: runtime, strings, the script API functions (GScr_*), script maths | 1077 | 1113 |
| Renderer | `src/decomp/renderer` | NGL and the renderer: meshes, shaders, scenes, the world and model draw lists | 756 | 208 |
| Sound | `src/decomp/sound` | sound: voices, groups, streams | 159 | 63 |
| Anim | `src/decomp/anim` | animation: XAnim, DObj, NAL animation codec and poses, anim scripts | 471 | 27 |
| Effects | `src/decomp/effects` | effects: FX runtime, effect commands, the effect loader, param sets | 454 | 74 |
| Collision | `src/decomp/collision` | collision: traces through the world and models, physics and ragdolls | 228 | 211 |
| UI | `src/decomp/ui` | menus and the front end: screens, options, profiles, bonus materials, movies | 648 | 147 |
| Common (qcommon) | `src/decomp/qcommon` | common code: commands, cvars, files and paks, zones and streaming, maths, zlib/unzip | 1891 | 1436 |
| CRT | `src/decomp/crt` | C runtime and Xbox library functions the game links (only the ones a decomp needed) | 151 | - |
| **All** | | | **7886** | **3693** |

## Files

| File | Done | Left |
|---|---|---|
| `server/sv.cpp` | 128 | 16 |
| `client/cl.cpp` | 292 | 55 |
| `game/actor.cpp` | 461 | 120 |
| `game/bg_misc.cpp` | 16 | 3 |
| `game/bg_pmove.cpp` | 89 | 21 |
| `game/g_client.cpp` | 21 | 6 |
| `game/g_main.cpp` | 487 | 77 |
| `game/g_vehicle.cpp` | 164 | 63 |
| `game/g_weapon.cpp` | 12 | 2 |
| `cgame/cg_ents.cpp` | 39 | 3 |
| `cgame/cg_hud.cpp` | 69 | 11 |
| `cgame/cg_main.cpp` | 239 | 31 |
| `cgame/cg_view.cpp` | 34 | 6 |
| `script/g_scr_math.cpp` | 86 | 11 |
| `script/g_scr_runtime.cpp` | 269 | 74 |
| `script/g_script.cpp` | 667 | 1026 |
| `script/script_string.cpp` | 55 | 2 |
| `renderer/ngl.cpp` | 273 | 110 |
| `renderer/ngl_debug.cpp` | 15 | 11 |
| `renderer/r_init.cpp` | 5 | 8 |
| `renderer/r_static_init.cpp` | 4 | 27 |
| `renderer/shaders.cpp` | 237 | 29 |
| `renderer/tr_main.cpp` | 222 | 23 |
| `sound/snd.cpp` | 159 | 63 |
| `anim/anim_script.cpp` | 11 | 2 |
| `anim/dobj.cpp` | 53 | 5 |
| `anim/nal_anim.cpp` | 70 | 8 |
| `anim/nal_codec.cpp` | 192 | 4 |
| `anim/nal_entropy.cpp` | 44 | 0 |
| `anim/nal_math.cpp` | 12 | 1 |
| `anim/nal_pose.cpp` | 1 | 1 |
| `anim/xanim.cpp` | 88 | 6 |
| `effects/fx.cpp` | 271 | 36 |
| `effects/fx_cmd.cpp` | 7 | 0 |
| `effects/fx_load.cpp` | 160 | 38 |
| `effects/param_set.cpp` | 16 | 0 |
| `collision/cm.cpp` | 131 | 37 |
| `collision/phys.cpp` | 97 | 174 |
| `ui/fe_bonus.cpp` | 50 | 2 |
| `ui/fe_main.cpp` | 253 | 57 |
| `ui/fe_menus.cpp` | 46 | 12 |
| `ui/fe_options.cpp` | 33 | 13 |
| `ui/fe_profile.cpp` | 48 | 13 |
| `ui/fe_setup.cpp` | 17 | 6 |
| ui/fe_setup_bonus (no file yet) | 0 | 5 |
| `ui/fe_setup_special.cpp` | 1 | 3 |
| `ui/fe_special.cpp` | 36 | 4 |
| `ui/movie.cpp` | 21 | 12 |
| `ui/movie_vid.cpp` | 38 | 2 |
| `ui/ui_menu.cpp` | 90 | 16 |
| `ui/ui_panel.cpp` | 15 | 2 |
| `qcommon/common.cpp` | 401 | 45 |
| `qcommon/q_math.cpp` | 60 | 2 |
| `qcommon/qcommon_core.cpp` | 745 | 498 |
| `qcommon/qcommon_fs.cpp` | 392 | 706 |
| `qcommon/stream.cpp` | 243 | 169 |
| `qcommon/unzip.cpp` | 2 | 9 |
| `qcommon/zlib.cpp` | 48 | 7 |
| `crt/crt.cpp` | 151 | - |
