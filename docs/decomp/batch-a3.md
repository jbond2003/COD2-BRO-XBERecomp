# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| DynArray_Resize52 (resizes a script runtime vector of 0x34-byte elements) | 0x001E5CE0 | script/g_scr_runtime_a3_r15.cpp | dtest a3_n15 300 bad 0; autotest bad 0 |
| std_vector_InsertN4_7 (std::vector of words insert(where, count, value), SEH frame kept) | 0x001E6510 | script/g_scr_runtime_a3_r15.cpp | dtest a3_n15 300 bad 0; autotest bad 0 |
| Sentient_AimDirWithRandomMiss (a sentient's aim direction with a random miss) | 0x00206DC0 | game/actor_a3_r15.cpp | dtest a3_n15 300 bad 0; autotest bad 0 |
| Actor_ForceFreeSlot (frees an actor slot: the farthest unseen actor dropped) | 0x0020E0E0 | game/actor_a3_r15.cpp | dtest a3_n15 400 bad 0; autotest hand 62/76 bad 0 |
| P_DamageFeedback (the player's damage feedback: blend, direction, rumble) | 0x00253B30 | game/p_view_a3_r15.cpp | dtest a3_n15 300 bad 0; autotest bad 0 |
| CL_KeyEvent (a key going down or up: state, console, menus, bindings) | 0x002CD0C0 | client/cl_a3_r15.cpp | dtest a3_n15 500 bad 0; autotest 81/82 (the 1 bad case differs with the original in place of the decomp too) |
| BG_CheckProneValid (checks a prone body fits at an origin and yaw) | 0x002DC6F0 | game/bg_pmove_a3_r15.cpp | dtest a3_n15 300 bad 0; autotest bad 0 |
