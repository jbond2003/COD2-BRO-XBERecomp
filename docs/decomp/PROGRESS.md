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
| Scr_Cos (cos of radians, x87) | 0x00011000 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_Sin (sin of radians, x87) | 0x00011020 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_Tan (tan of radians, x87) | 0x00011030 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_Abs (absolute value) | 0x00011010 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_Sqrt (square root) | 0x002F62C0 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_Atan (arc tangent) | 0x00013A00 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_Log (natural logarithm) | 0x00014470 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_Acos (arc cosine through the C library) | 0x000139E0 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_Asin (arc sine through the C library) | 0x000139F0 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_Atan2 (angle of y over x, the game's own series) | 0x00013A10 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases (zeros, infinities, NaNs, both branches of each series), all identical |
| Scr_VectorDot (dot product of two vectors) | 0x00013ED0 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_LengthSquared (a vector's length squared) | 0x00013EA0 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_Length (a vector's length) | 0x00013E70 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_Distance (distance between two points) | 0x00013EF0 | g_scr_math.cpp | instruction by instruction; checked in play, 100 calls, all identical; 20,000 made-up cases, all identical |
| Scr_DistanceSquared (distance squared between two points) | 0x00013F50 | g_scr_math.cpp | instruction by instruction; checked in play, 10 calls, all identical; 20,000 made-up cases, all identical |
| Scr_Closer (whether one point is farther than another from a third) | 0x00013FA0 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_VectorNormalize (a vector scaled to length 1) | 0x00014030 | g_scr_math.cpp | instruction by instruction; not reached in play: 22,000 made-up cases (2,000 in place), all identical |
| Scr_VectorToAngles (a direction's angles) | 0x000140B0 | g_scr_math.cpp | instruction by instruction; checked in play, 100 calls, all identical; 20,000 made-up cases, all identical |
| Scr_AnglesToUp (the up vector of angles) | 0x000140D0 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_AnglesToForward (the forward vector of angles) | 0x000141E0 | g_scr_math.cpp | instruction by instruction; checked in play, 10 calls, all identical; 20,000 made-up cases, all identical |
| Scr_AnglesToRight (the right vector of angles) | 0x00014150 | g_scr_math.cpp | instruction by instruction; checked in play, 1 call, identical; 20,000 made-up cases, all identical |
| Scr_SinCosDegrees (sine and cosine of degrees) | 0x00014440 | g_scr_math.cpp | instruction by instruction; checked in play, 10 calls, all identical; 20,000 made-up cases, all identical |
| Scr_RandomInt (a random int below n) | 0x000142F0 | g_scr_math.cpp | instruction by instruction; checked in play, 50 calls, all identical; 20,000 made-up cases, all identical |
| Scr_RandomIntRange (a random int between two ints) | 0x00014370 | g_scr_math.cpp | instruction by instruction; checked in play, 10 calls, all identical; 20,000 made-up cases, all identical |
| Scr_RandomFloat (a random float below max) | 0x00014320 | g_scr_math.cpp | instruction by instruction; checked in play, 10 calls, all identical; 20,000 made-up cases, all identical |
| Scr_RandomFloatRange (a random float between two floats) | 0x000143B0 | g_scr_math.cpp | instruction by instruction; checked in play, 50 calls, all identical; 20,000 made-up cases, all identical |
| Scr_FloatToInt (a script float as an int, undefined kept undefined) | 0x0011A750 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_IntToFloat (a script int as a float, undefined kept undefined) | 0x0011B470 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| G_EntHandleToEnt (the entity an entity handle names, or none) | 0x00013860 | g_utils.cpp | instruction by instruction; checked in play, 300 calls, all identical; 20,000 made-up cases, all identical |
| G_SetOrigin (an entity's origin and stopped position trajectory) | 0x002B76E0 | g_utils.cpp | instruction by instruction; checked in play, 10 calls, all identical; 2,000 made-up cases, all identical |
| G_SetOrigin2 (the same, second copy in the game) | 0x002B7730 | g_utils.cpp | instruction by instruction; checked in play, 300 calls, all identical; 2,000 made-up cases, all identical |
| G_SetAngle (an entity's angles and stopped angle trajectory) | 0x002B7640 | g_utils.cpp | instruction by instruction; checked in play, 10 calls, all identical; 2,000 made-up cases, all identical |
| G_SetAngle2 (the same, second copy in the game) | 0x002B7690 | g_utils.cpp | instruction by instruction; checked in play, 300 calls, all identical; 2,000 made-up cases, all identical |
| G_TriggerContentsFromSpawnflags (a trigger's contents from its spawnflags) | 0x002482F0 | g_utils.cpp | instruction by instruction; checked in play, 10 calls, all identical; 5,000 made-up cases, all identical |
| multi_wait (a trigger's wait is over) | 0x002482E0 | g_utils.cpp | instruction by instruction; not reached in play: 1,000 made-up cases, all identical |
| G_FindEntityByIntField (the first entity in a list whose int field has a value) | 0x0024D700 | g_utils.cpp | instruction by instruction; checked in play, 1 call, identical; 20,000 made-up cases, all identical |
| G_SetEntityInList (puts an entity's number in the list at 0x00960074 or takes it out) | 0x002B7500 | g_utils.cpp | instruction by instruction; not reached in play: 20,000 made-up cases (full list, repeated numbers), all identical |
| G_EntList190_Disable (clears the enabled word of an entity's keyed entry) | 0x002A8E40 | g_utils.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| G_EntList190_Enable (sets the enabled word of an entity's keyed entry) | 0x002A8E90 | g_utils.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| G_AddEvent (queues an event on an entity or its player) | 0x002A80B0 | g_utils.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Entity_YawToForward (the flat forward vector of an entity's yaw) | 0x00204DB0 | g_utils.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |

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

### 2026-12-05
- The checker (`tools/decomp/check.cpp`): each decompiled function run beside the original during play.
- Parallel batches. Script math and vector builtins, angle vectors, random numbers, entity handles, origin and angle
  setters, trigger contents, entity lists, entity events (41 functions, `g_scr_math.cpp`, `g_utils.cpp`).
