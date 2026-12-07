# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| G_TryPushingEntity (an entity pushed by a moving, turning pusher: tried at its moved and turned place, then in shells of 4 units around it, else left where it stands) | 0x00267020 | g_mover.cpp | instruction by instruction, frame, locals and calls at the game's esp with its registers (ebx, esi, edi, ebp, ecx, edx) and return addresses; 3,000 made-up cases on copies of a live client entity (memory, a 32 KB stack window, eax, ecx, edx, xmm0-3, preserved registers), every path hit (pusher-only refusal, first place for a client, an actor and neither, a shell place, stuck with 0 and with 1), all identical; reached once in play (90 s), identical; a planted one-ulp change caught on 1,829 of the cases |
