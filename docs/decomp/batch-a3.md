# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| MSG_WriteDeltaUsercmd (a user command written into a message byte by byte against the one before it) | 0x2B1780 | net_msg.cpp | instruction by instruction; 24,000 made-up (from, to) pairs (equal, one field changed, random, NaN/-0 floats, time deltas near 0x100 and wrapping, extreme values, commands lying in the data being written, messages empty, near full and past full), message, data, frame, registers and xmm0 all identical, a planted change caught; checked in play, 10 calls, all identical |
