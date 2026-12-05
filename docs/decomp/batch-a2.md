# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| Particle action by id or class name (apsParseActions, with the constructors the game jumps to) | 0x97CD0 | src/decomp/fx.cpp | play 50 calls bad 0; made-up tests by name (known, prefix, unknown, empty) and id (known, unknown, zero falls back to the name) bad 0 |
| Load an effect file (header, stages with renderer, actions, values and domains, emitters) | 0x23E6C0 | src/decomp/fx.cpp | play 10 calls bad 0; made-up streams (old version, negative limit and emitters, full stage, unknown value type returns 0, a named value, no actions) bad 0; planted mutation caught |
| Set the screen fade (CG_SetFade) | 0x2765B0 | src/decomp/cg_main.cpp | made-up tests (fade over, running, negative alpha, wrapping end time) bad 0 |
| Stretch pic through the renderer (CG_R_DrawStretchPic) | 0x234B50 | src/decomp/cg_main.cpp | made-up test with a HUD material bad 0 |
| Draw a pic scaled to the screen (CG_DrawPic) | 0x2779E0 | src/decomp/cg_main.cpp | play 10 calls bad 0; made-up test bad 0 |
| Rotated stretch pic through the renderer (CG_StretchPicRotate) | 0x2757D0 | src/decomp/cg_main.cpp | made-up test bad 0 |
| Fade colour (CG_FadeColor) | 0x275E50 | src/decomp/cg_main.cpp | made-up tests (not started, over, last 100 ms, earlier, exact end, future start) bad 0 |
| White text, font 5 (CG_DrawWhiteStringFont5) | 0x275F40 | src/decomp/cg_main.cpp | made-up test bad 0 |
| White text, font 4 (CG_DrawWhiteStringFont4) | 0x275FF0 | src/decomp/cg_main.cpp | made-up test bad 0 |
| White flash colour (CG_UpdateWhiteFlashColor) | 0x2764C0 | src/decomp/cg_main.cpp | play 10 calls bad 0; made-up tests (off, no start, old, fresh, future, edge) bad 0 |
| White flash colour, second copy | 0x276530 | src/decomp/cg_main.cpp | play 10 calls bad 0; made-up tests as above bad 0 |
