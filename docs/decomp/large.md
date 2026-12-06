# Large or hard functions left out by agent 3

| Address | Name | Instructions | Why it is hard |
|---|---|---|---|
| 0x00203280 | AnimScript_StartEvent (an anim script event's waiters built from its parameter set's anim names) | 198 | a 0x6fc-byte frame holding a parameter set (vtable 0x008376b8) and script string objects that its callees work on in place; never runs in the Oran play (its script string guard 0x0098bd08 is still 0) and needs an "ANIM" parameter definition from a loaded .anim file, which Oran does not have, so a made-up test means building the parameter-set data by hand; it also calls AnimScript_BuildEvent (0x200450, in LARGE.md) |
