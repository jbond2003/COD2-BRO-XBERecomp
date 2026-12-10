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
| Server | `src/decomp/server` | the server: snapshots, client slots, the game loop host | 80 | 39 |
| Client | `src/decomp/client` | the client: input, pads, rumble, Xbox Live glue, connection | 193 | 64 |
| Server game | `src/decomp/game` | the server game: actors (AI), players, entities, vehicles and turrets, weapons and bullets, player movement | 976 | 342 |
| Client game (cgame) | `src/decomp/cgame` | the client game: HUD, view and camera, client entities, weapon feel | 299 | 55 |
| Script | `src/decomp/script` | the script VM: runtime, strings, the script API functions (GScr_*), script maths | 566 | 1708 |
| Renderer | `src/decomp/renderer` | NGL and the renderer: meshes, shaders, scenes, the world and model draw lists | 641 | 218 |
| Sound | `src/decomp/sound` | sound: voices, groups, streams | 122 | 65 |
| Anim | `src/decomp/anim` | animation: XAnim, DObj, NAL animation codec and poses, anim scripts | 439 | 27 |
| Effects | `src/decomp/effects` | effects: FX runtime, effect commands, the effect loader, param sets | 419 | 78 |
| Collision | `src/decomp/collision` | collision: traces through the world and models, physics and ragdolls | 208 | 214 |
| UI | `src/decomp/ui` | menus and the front end: screens, options, profiles, bonus materials, movies | 563 | 170 |
| Common (qcommon) | `src/decomp/qcommon` | common code: commands, cvars, files and paks, zones and streaming, maths, zlib/unzip | 1303 | 1796 |
| CRT | `src/decomp/crt` | C runtime and Xbox library functions the game links (only the ones a decomp needed) | 126 | - |
| **All** | | | **5935** | **4776** |

## Files

| File | Done | Left |
|---|---|---|
| `server/sv.cpp` | 80 | 39 |
| `client/cl.cpp` | 193 | 64 |
| `game/actor.cpp` | 390 | 142 |
| `game/bg_misc.cpp` | 16 | 3 |
| `game/bg_pmove.cpp` | 87 | 21 |
| `game/g_client.cpp` | 12 | 8 |
| `game/g_main.cpp` | 344 | 91 |
| `game/g_vehicle.cpp` | 120 | 75 |
| `game/g_weapon.cpp` | 7 | 2 |
| `cgame/cg_ents.cpp` | 39 | 3 |
| `cgame/cg_hud.cpp` | 66 | 11 |
| `cgame/cg_main.cpp` | 160 | 35 |
| `cgame/cg_view.cpp` | 34 | 6 |
| `script/g_scr_math.cpp` | 28 | 66 |
| `script/g_scr_runtime.cpp` | 127 | 127 |
| `script/g_script.cpp` | 390 | 1495 |
| `script/script_string.cpp` | 21 | 20 |
| `renderer/ngl.cpp` | 272 | 111 |
| `renderer/ngl_debug.cpp` | 10 | 13 |
| `renderer/r_init.cpp` | 4 | 9 |
| `renderer/r_static_init.cpp` | 4 | 27 |
| `renderer/shaders.cpp` | 237 | 29 |
| `renderer/tr_main.cpp` | 114 | 29 |
| `sound/snd.cpp` | 122 | 65 |
| `anim/anim_script.cpp` | 11 | 2 |
| `anim/dobj.cpp` | 42 | 5 |
| `anim/nal_anim.cpp` | 70 | 8 |
| `anim/nal_codec.cpp` | 192 | 4 |
| `anim/nal_entropy.cpp` | 44 | 0 |
| `anim/nal_math.cpp` | 12 | 1 |
| `anim/nal_pose.cpp` | 1 | 1 |
| `anim/xanim.cpp` | 67 | 6 |
| `effects/fx.cpp` | 238 | 40 |
| `effects/fx_cmd.cpp` | 6 | 0 |
| `effects/fx_load.cpp` | 160 | 38 |
| `effects/param_set.cpp` | 15 | 0 |
| `collision/cm.cpp` | 123 | 38 |
| `collision/phys.cpp` | 85 | 176 |
| `ui/fe_bonus.cpp` | 50 | 2 |
| `ui/fe_main.cpp` | 197 | 70 |
| `ui/fe_menus.cpp` | 41 | 16 |
| `ui/fe_options.cpp` | 32 | 13 |
| `ui/fe_profile.cpp` | 36 | 15 |
| `ui/fe_setup.cpp` | 17 | 6 |
| ui/fe_setup_bonus (no file yet) | 0 | 5 |
| `ui/fe_setup_special.cpp` | 1 | 3 |
| `ui/fe_special.cpp` | 32 | 7 |
| `ui/movie.cpp` | 21 | 13 |
| `ui/movie_vid.cpp` | 38 | 2 |
| `ui/ui_menu.cpp` | 83 | 16 |
| `ui/ui_panel.cpp` | 15 | 2 |
| `qcommon/common.cpp` | 276 | 54 |
| `qcommon/q_math.cpp` | 36 | 2 |
| `qcommon/qcommon_core.cpp` | 443 | 782 |
| `qcommon/qcommon_fs.cpp` | 297 | 761 |
| `qcommon/stream.cpp` | 201 | 181 |
| `qcommon/unzip.cpp` | 2 | 9 |
| `qcommon/zlib.cpp` | 48 | 7 |
| `crt/crt.cpp` | 126 | - |
