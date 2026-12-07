# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| AnimScript_StartEvent (an anim script event started: when the entity's anim map has its key the event may be rebuilt, then a waiter is queued for each choice whose anim name the map holds) | 0x203280 | anim_script.cpp | instruction by instruction, the game's frame and every call at the game's esp with its return address and registers; not reached in play (no ANIM definition), so 800 made-up events on the level's actors with made-up definitions and anim maps, original against decomp in forks (every guest page, the frame region and the callee-saved registers): 763 identical, 37 crash identically in both, 0 different; every path taken (early out 95, hashes made 597, no map 72, key missing 122, rebuilt 229, no choices 110, waiter queued 215, name not in map 337, loop 330); a planted change was caught |
