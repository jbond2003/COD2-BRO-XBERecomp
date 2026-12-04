# Progress

## Decompiled functions

| Function | Address | File | Checked |
|---|---|---|---|
| CG_DrawCheckpointReached (HUD notices: Checkpoint Reached, Quad Speed, timed message) | 0x0027BD90 | cg_hud.cpp | instruction by instruction; picture identical to the original in play |
| CG_CalcVrect (the 3D view's area on screen, cutscene letterbox height) | 0x0027C3F0 | cgame.cpp | instruction by instruction; same result as the original in play and in 14 edge cases |
| CG_SizeDown_f, CG_SizeUp_f (view size commands) | 0x0027BF50, 0x0027BF80 | cgame.cpp | instruction by instruction |
| CG_FillRect (a filled rectangle on the HUD) | 0x00277BD0 | cgame.cpp | instruction by instruction; not yet seen running in the test build |

## Log

### 2026-12-04
- Project started. Credits for SmokeDoggy044 added to the README and THIRD_PARTY_NOTICES.md.
- Foundation: `src/decomp/decomp.h`, the helpers every decompiled function uses, and the `DECOMP_OFF` switch.
- Pilot: CG_DrawCheckpointReached. Converting and checking it took about 20 minutes; the HUD picture matched the
  original pixel for pixel.
- CG_CalcVrect, CG_SizeDown_f, CG_SizeUp_f, CG_FillRect.
