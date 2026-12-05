# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| Actor_RecordSentientPosition (where a sentient is, in the actor's record of it) | 0x200050 | actor.cpp | play, bad 0; fork test on real actors/sentients, all memory compared, xmm0-4 (40 cases) |
| Actor_ForgetEnemyLastKnownTime (clears the enemy's last-known time) | 0x1FA680 | actor.cpp | fork test on real actors/sentients, all memory compared (40 cases) |
| Actor_WasAttackedBy (records the attacker and the time) | 0x1FB3F0 | actor.cpp | fork test on real actors/sentients, all memory compared (60 cases) |
| Actor_EventNoticeSentient (records a noticed sentient's position) | 0x202B60 | actor.cpp | fork test on real actors/sentients, all memory compared, eax (60 cases) |
| Actor_EventAttacked (attacker recorded with its position) | 0x202BA0 | actor.cpp | fork test on real actors/sentients, all memory compared, eax (60 cases) |
| Actor_SetSentientVisibility (a visibility record) | 0x1FC210 | actor.cpp | made-up records in a fork, eax (60 cases) |
| Sentient_GetOrigin (a sentient's entity origin) | 0x1FE040 | actor.cpp | fork test on real actors/sentients, all memory compared (30 cases) |
| Sentient_EnemyTeam (the team hostile to a team) | 0x123D0 | actor.cpp | play, bad 0 |
| Sentient_ClearAll (clears the sentient bookkeeping) | 0x1FA480 | actor.cpp | play, bad 0 (1 call) |
