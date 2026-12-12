# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| nglSetVertexShaderConstants3 (vertex shader constants from register ecx+0x60: one through the single setter, more by count) | 0x00054300 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n12); autotest not finished (stopped at the deadline) |
| nglRenderItem_Init (an item in ecx cleared (+0x18), its key (+0x1C) set and the current frame number (+4) stored) | 0x00054320 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n12); autotest not finished (stopped at the deadline) |
| nglNodeRef_Construct (a node reference constructed in place: its vtable set when the pointer is not null) | 0x000546A0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n12); autotest not finished (stopped at the deadline) |
| nglNodeRef_New (a node reference allocated (8 bytes), its vtable and target set) | 0x00054760 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n12); autotest not finished (stopped at the deadline) |
| nglSetVertexShaderConstants4 (the same vertex shader constant setter, a second copy) | 0x000549E0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n12); autotest not finished (stopped at the deadline) |
| StreamReader_DeletingDtor (the reader's vtable restored and its memory freed when flag 1 is set; eax the object) | 0x000553B0 | qcommon/stream.cpp | not reached in play; made-up cases (a3_n12); autotest not finished (stopped at the deadline) |
| StreamReader_New (a stream reader allocated (8 bytes), its vtable and stream set) | 0x00055430 | qcommon/stream.cpp | not reached in play; made-up cases (a3_n12); autotest not finished (stopped at the deadline) |
| MemStream2_DeletingDtor (the memory stream's vtable restored and its memory freed when flag 1 is set; eax the object) | 0x00055460 | qcommon/stream.cpp | not reached in play; made-up cases (a3_n12); autotest not finished (stopped at the deadline) |
| MemStream2_Construct (a memory stream on a buffer: data copied by the helper, size, position 0 and the own flag set) | 0x00055480 | qcommon/stream.cpp | not reached in play; made-up cases (a3_n12); autotest not finished (stopped at the deadline) |
| MemStream2_IsEmpty (true when the stream's size (+8) is 0) | 0x00055530 | qcommon/stream.cpp | not reached in play; made-up cases (a3_n12); autotest not finished (stopped at the deadline) |
| MemStream2_GetSize (the stream's size (+8)) | 0x00055540 | qcommon/stream.cpp | not reached in play; made-up cases (a3_n12); autotest not finished (stopped at the deadline) |
| MemStream2_GetPos (the stream's position (+0xC)) | 0x00055550 | qcommon/stream.cpp | not reached in play; made-up cases (a3_n12); autotest not finished (stopped at the deadline) |
| MemStream2_SetPos (the stream's position (+0xC) set) | 0x00055560 | qcommon/stream.cpp | not reached in play; made-up cases (a3_n12); autotest not finished (stopped at the deadline) |
| MemStream2_Skip (the stream's position (+0xC) moved on by n) | 0x00055570 | qcommon/stream.cpp | not reached in play; made-up cases (a3_n12); autotest not finished (stopped at the deadline) |
| MemStream2_GetData (the stream's data pointer (+4)) | 0x00055580 | qcommon/stream.cpp | not reached in play; made-up cases (a3_n12); autotest not finished (stopped at the deadline) |
| MemStream2_GetCurPtr (the stream's data pointer plus its position) | 0x000555E0 | qcommon/stream.cpp | not reached in play; made-up cases (a3_n12); autotest not finished (stopped at the deadline) |
| Stream_NoOp (does nothing) | 0x00055630 | qcommon/stream.cpp | not reached in play; made-up cases (a3_n12); autotest not finished (stopped at the deadline) |
| Unz_GetGlobalInfo (unzGetGlobalInfo: the archive's entry count and comment size copied out; UNZ_PARAMERROR without a file) | 0x00056DA0 | qcommon/unzip.cpp | not reached in play; made-up cases (a3_n12); autotest not finished (stopped at the deadline) |
| Unz_DosDateToTmuDate (unzlocal_DosDateToTmuDate: a DOS date and time split into the tm fields) | 0x00056DC0 | qcommon/unzip.cpp | not reached in play; made-up cases (a3_n12); autotest not finished (stopped at the deadline) |
| Unz_GetCentralDirPos (the current entry's position in the central directory copied out; UNZ_PARAMERROR without a file) | 0x000572D0 | qcommon/unzip.cpp | not reached in play; made-up cases (a3_n12); autotest not finished (stopped at the deadline) |
| Unz_Eof (unzeof: 1 when the open entry has nothing left to read; UNZ_PARAMERROR without one) | 0x00057830 | qcommon/unzip.cpp | not reached in play; made-up cases (a3_n12); autotest not finished (stopped at the deadline) |
| Zlib_Version (zlibVersion: the version string) | 0x000585B0 | qcommon/zlib.cpp | not reached in play; made-up cases (a3_n12); autotest not finished (stopped at the deadline) |
| Zlib_GetCrcTable (get_crc_table: the CRC-32 table) | 0x0005AED0 | qcommon/zlib.cpp | not reached in play; made-up cases (a3_n12); autotest not finished (stopped at the deadline) |
| Zlib_Error (zError: the message for an error code) | 0x0005AEE0 | qcommon/zlib.cpp | not reached in play; made-up cases (a3_n12); autotest not finished (stopped at the deadline) |
| Zlib_NoOp (does nothing) | 0x0005AF30 | qcommon/zlib.cpp | not reached in play; made-up cases (a3_n12); autotest not finished (stopped at the deadline) |
| Zlib_TrTally (_tr_tally: a literal or match recorded in the deflate buffers and its frequency counted; true when the buffer is full) | 0x0005BB20 | qcommon/zlib.cpp | not reached in play; made-up cases (a3_n12); autotest not finished (stopped at the deadline) |
| nglScaleQuadAboutPoint (a quad's four corners moved toward a point by x and y factors) | 0x0005E1A0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n12); autotest not finished (stopped at the deadline) |
| nglSetQuadPosFromTexture (a quad placed at x,y with its size from its texture (or the default size)) | 0x0005E350 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n12); autotest not finished (stopped at the deadline) |
| nglGetRenderStateBlock (a pointer to the renderer globals' block at +0x3D8) | 0x0005E3E0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n12); autotest not finished (stopped at the deadline) |
| nglSetGlobalFloat3B4 (the renderer globals' float at +0x3B4 set) | 0x0005E530 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n12); autotest not finished (stopped at the deadline) |
| nglGetScreenDims (the renderer globals' three values at +0x3C0, +0x3C4 and +0x3C8 copied to the out pointers given) | 0x0005E570 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n12); autotest not finished (stopped at the deadline) |
