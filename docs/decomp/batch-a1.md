# Decomp batch, agent 1

| Function | Address | File | Checked |
|---|---|---|---|
| std_string_CompareSubstr (string::compare(pos, n, ptr, count): the substring (length clamped to what is left) compared byte by byte with the characters (repe cmpsb), then by length: -1, 0 or 1) | 0x00023320 | qcommon/qcommon_core.cpp | instruction by instruction (drafted by draft.py; the cmov, repe cmpsb and sbb lines by hand); made-up cases (a1_r11) 40, all identical, 12/12 branch directions; branch search (autotest.py) 12/12 directions, 46 cases, all identical; not reached in play |
| ZoneClipSetManager_Add (a zone set manager's add: the argument given back when the manager is off (+9 clear), else handed to the member's add method (+4, vtable slot 3) unless the current zone (0x95F638) has a live entry, when it goes to the stream list (0x28E6E0)) | 0x00025DD0 | qcommon/stream.cpp | instruction by instruction (drafted by draft.py, reviewed); made-up cases (a1_r11) 40, all identical, 3/6 branch directions; branch search (autotest.py) 5/6 directions, 43 cases, all identical; not reached in play |
