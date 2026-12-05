# Progress

## Decompiled functions

| Function | Address | File | Checked |
|---|---|---|---|
| CG_DrawCheckpointReached (HUD notices: Checkpoint Reached, Quad Speed, timed message) | 0x0027BD90 | cg_hud.cpp | instruction by instruction; picture identical to the original in play |
| CG_CalcVrect (the 3D view's area on screen, cutscene letterbox height) | 0x0027C3F0 | cgame.cpp | instruction by instruction; same result as the original in play and in 14 edge cases |
| CG_SizeDown_f, CG_SizeUp_f (view size commands) | 0x0027BF50, 0x0027BF80 | cgame.cpp | instruction by instruction |
| CG_FillRect (a filled rectangle on the HUD) | 0x00277BD0 | cgame.cpp | instruction by instruction; picture identical to the original (through the screen fade) |
| CG_DrawBar (a bar filled to a fraction: across, upright, centred, with or without a background, blended colour) | 0x00279900 | cg_hud.cpp | instruction by instruction; 17 forced bars covering every flag drawn identical to the original |
| HudElem_GetTimerValue (a timer element's time left or passed) | 0x00275D00 | cg_hud.cpp | instruction by instruction; same value as the original in 240 cases (every type, times from minus 5000 s to plus 24 days) |
| HudElem_FormatTimer, HudElem_FormatTenthsTimer (the timer as text) | 0x002778E0, 0x00277850 | cg_hud.cpp | instruction by instruction; same text as the original in the same 240 cases |
| CG_ParseObjective (an objective's state, text, map position and marker from its configstring) | 0x0027ADE0 | cgame.cpp | instruction by instruction; same objective record as the original in 24 cases (made-up objectives: completed, active, cleared, no state, text over 127 characters, partial position) |
| CG_SetObjectiveMessage (the "objective updated" style message and its 3 s timer) | 0x002775F0 | cgame.cpp | instruction by instruction; same text and timer as the original, new and repeated messages |
| HudElem_GetWidth, HudElem_GetHeight (a HUD element's size, including its scale-over-time) | 0x00279750, 0x002796A0 | cg_hud.cpp | instruction by instruction; bit-identical results to the original over 20,000 random elements |
| CG_DrawHudElemText (a HUD element's layout: font, label and value text, widths, size, moving position, fading colour) | 0x0027F460 | cg_hud.cpp | instruction by instruction; identical layout, texts and label substitution to the original over 5,000 random elements |
| CG_DrawHudElem (one script HUD element on screen: label, value, material or clock) | 0x002820F0 | cg_hud.cpp | instruction by instruction; 8 forced elements (text, number, timers, material, clocks; every font and alignment) drew the same picture as the original |
| CG_DrawHudElemClock (the stopwatch face and its turning needle) | 0x0027F1F0 | cg_hud.cpp | instruction by instruction; in the same picture test |
| CG_ScreenFade (the scripts' fade to or from a colour) | 0x00277ED0 | cgame.cpp | instruction by instruction; picture identical to the original mid-fade and at its end |
| CG_DrawScreenBlackout (the black-out over the screen) | 0x00277E70 | cgame.cpp | instruction by instruction |
| CG_ShellShockScreenParams (shell shock blur and blend as it wears off) | 0x00278ED0 | cg_view.cpp | instruction by instruction; bit-identical to the original over 20,000 random cases |
| CG_StartShakeCamera (a new camera shake from an explosion or script, into a free or the weakest slot) | 0x0027FE10 | cg_view.cpp | instruction by instruction; same 4 shake slots as the original over 3,000 random cases |
| CG_CalcCameraShakeSlot (one camera shake's strength now, by time and distance) | 0x0027D2F0 | cg_view.cpp | instruction by instruction; same answer and slot as the original over 20,000 random shakes |
| CG_ShakeCamera (this frame's camera shake: random view offset, angles on three sine waves) | 0x0027FC40 | cg_view.cpp | instruction by instruction (x87 part at the game's precision); same view, angles, slots and random state as the original over 20,000 random cases |
| CG_TiltViewAxis (the view tilted by shell shock) | 0x00278FA0 | cg_view.cpp | instruction by instruction; same view axis as the original over 20,000 random cases (infinite and not-a-number inputs give not-a-number on both sides, its sign aside) |
| CG_ReadShellShockCvars (the shell shock parameters from the shellshock cvars) | 0x002770F0 | cg_view.cpp | instruction by instruction; same parameters as the original over 3,000 random cvar values |
| CG_ShellShockViewKick (shell shock's wandering view kick, easing out) | 0x00276F70 | cg_view.cpp | instruction by instruction; same kick as the original over 20,000 random cases |
| CG_UpdateShellShock (shell shock each frame: sound, screen, view kick, or all reset) | 0x0027E540 | cg_view.cpp | instruction by instruction; same screen, kick and state as the original over 2,000 cases with the game's own parameters |
| CG_ViewToWorld (a point in view space moved into the world) | 0x002807A0 | cg_view.cpp | instruction by instruction; same point as the original over 20,000 random views and points |
| CG_RotateAnglesByView (angles relative to the view turned into world angles) | 0x00282EF0 | cg_view.cpp | instruction by instruction; same angles as the original over 20,000 random cases |
| CG_ProjectViewDirToScreen (where a direction falls on the screen) | 0x0027FF20 | cg_view.cpp | instruction by instruction (x87 part at the game's precision); same screen position as the original over 20,000 random cases |
| CG_BobCycleLateral, CG_BobCycleVertical (the view bob's up-down and side-to-side) | 0x00276D50, 0x00276D00 | cg_view.cpp | instruction by instruction (x87); same result as the original over 20,000 random cases each |
| CG_StepOffset (the view easing up a step) | 0x00278E50 | cg_view.cpp | instruction by instruction; same view as the original over 3,000 random cases |
| CG_OffsetFirstPersonView (gun and damage kick, eye height, bob, landing dip, step, lean) | 0x00281AD0 | cg_view.cpp | instruction by instruction; the whole client game state the same as the original's after 3,000 random cases (damage kicks, landings, steps, leans, zoom); the death view and the sight bob of a weapon with one were not reached by the test |

## Log

### 2026-12-04
- Project started. Credits for SmokeDoggy044 added to the README and THIRD_PARTY_NOTICES.md.
- Foundation: `src/decomp/decomp.h`, the helpers every decompiled function uses, and the `DECOMP_OFF` switch.
- Pilot: CG_DrawCheckpointReached. Converting and checking it took about 20 minutes; the HUD picture matched the
  original pixel for pixel.
- CG_CalcVrect, CG_SizeDown_f, CG_SizeUp_f, CG_FillRect.
- CG_ScreenFade, CG_DrawScreenBlackout.
- CG_DrawBar.
- HudElem_GetTimerValue, HudElem_FormatTimer, HudElem_FormatTenthsTimer.
- CG_ParseObjective, CG_SetObjectiveMessage.
- Fix in `decomp.h`: a call that passes arguments in registers now gives the caller its registers back, as the game's
  code does (CG_CalcVrect left ebx changed when it reset an out of range cg_viewsize).
- HudElem_GetWidth, HudElem_GetHeight.
- CG_DrawHudElemText.
- `decomp.h`: `Wrap` for integer sums that wrap at 32 bits as the game's do (C++ leaves signed overflow undefined);
  the timers, size and position fades and the screen fade use it.
- CG_DrawHudElem, CG_DrawHudElemClock.
- Camera and view begun: CG_ShellShockScreenParams, CG_StartShakeCamera (`cg_view.cpp`).
- CG_CalcCameraShakeSlot, CG_ShakeCamera, CG_TiltViewAxis, CG_ReadShellShockCvars. `decomp.h`: `X87` for x87 sums at
  the precision the game set. Tests now count two not-a-number results as the same: the sign of a not-a-number is not
  kept by the recompiled code either (the C++ compiler may swap the two sides of a sum).
- CG_ShellShockViewKick, CG_UpdateShellShock.
- CG_ViewToWorld, CG_RotateAnglesByView, CG_ProjectViewDirToScreen.
- CG_BobCycleLateral, CG_BobCycleVertical, CG_StepOffset, CG_OffsetFirstPersonView.
