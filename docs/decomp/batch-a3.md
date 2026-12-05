# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| Sentient_IsYawInGoalArc (the yaw within the goal arc) | 0x1FDE90 | actor.cpp | play check, bad 0 |
| Actor_UpdateYaw (turn toward the desired yaw) | 0x201B90 | actor.cpp | play check, bad 0 |
| Actor_RecordMoveHistoryBlended (blended move into the history) | 0x1FFBA0 | actor.cpp | play check + fork test, bad 0 |
| Actor_AdvanceMoveHistory (age the move history) | 0x1FB8B0 | actor.cpp | play check, bad 0 |
| Path_AdvanceAlong (move along the path's legs) | 0x1FAC60 | actor.cpp | play check, bad 0 |
| Actor_FindNearbyActor (a live actor close by) | 0x202F10 | actor.cpp | play check, bad 0 |
| Path_StepBack (pull the path's end back) | 0x1FC750 | actor.cpp | play check, bad 0 |
| Path_AccumulateTrim (trim from the last legs) | 0x1FEE70 | actor.cpp | play check, bad 0 |
| Turret_TrackUserView (turn a turret toward its user's view) | 0x26CE50 | g_vehicle.cpp | fork test, bad 0 |
