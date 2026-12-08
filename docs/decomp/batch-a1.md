# Decomp batch, agent 1

| Function | Address | File | Checked |
|---|---|---|---|

Play check changed (these replace the Checked column of the same rows in PROGRESS.md):

| Function | Address | File | Checked |
|---|---|---|---|
| File_ServiceRequests (every reader of the table at 0x8bfe7c/0x8bfe80 polled (0xca150), the requests started or failed (0xca250) and completed (0xca380); whether any is still busy (+0x40)) | 0x000CA500 | src/decomp/sys_small2.cpp | made-up cases: 24 of 24 directions, 45 compared, 0 bad; not compared in play (host file requests and handles: run twice it kept the front end from loading the mission; skipped in check_run.sh) |
| HandlePool_Init (a handle pool over a block of the count and item size given (power-of-two mask, a free and a used list), every item linked on the free list with its index; 0 for a bad count or size) | 0x000CB390 | src/decomp/sys_small2.cpp | made-up cases: 11 of 12 directions, 44 compared, 0 bad; not compared in play (host file requests and handles: run twice it kept the front end from loading the mission; skipped in check_run.sh) |
| UIMovie_SetFrame (the movie panel's frame set on its pictures (+0x30, +0x28 through their +0x10 method) with the panel's flag +0x4e set by which one is shown (ret 4)) | 0x00315560 | src/decomp/ui_small.cpp | made-up cases: 18 of 18 directions, 48 compared, 0 bad; not compared in play (host file requests and handles: run twice it kept the front end from loading the mission; skipped in check_run.sh) |
