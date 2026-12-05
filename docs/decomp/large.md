| Address | Name | Instructions | Why it is hard |
|---|---|---|---|
| 0x00200450 | AnimScript_BuildEvent (an animscript event built from anim names into a parameter set; reference param_set.h) | 354 | 43 calls, a large stack parameter buffer passed to callees; long made-up setup to test off the play path |
| 0x001FDA90 | Path_FindPath (the A* search over path nodes into a path) | 222 | keeps the address of a sentinel node on its own stack frame in the nodes' open-list links (+0x70/+0x74) and runs constructors and destructors on frame objects, so it must run at the game's exact esp; long setup to test |
