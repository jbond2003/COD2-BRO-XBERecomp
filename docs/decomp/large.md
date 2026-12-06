# Large functions left out by agent 1

| Address | Name | Instructions | Why it is hard |
|---|---|---|---|
| 0x002B0250 | COM_ParseExt | 321 | the text parser's whole tokenizer (comments, quotes, punctuation, line counts into the parse session); many branches to cover with made-up text |
| 0x002B1780 | MSG_WriteDeltaUsercmd | 353 | every user command field delta-written bit by bit through the message's bit writer; long field-by-field setup to test |
| 0x002A0210 | vectoangles_2 | 367 | the second copy of vectoangles (already in LARGE.md at 0x2A0850): x87 atan2 through the C library with precision-sensitive branches |
| 0x00043500 | Heap_Malloc | 403 | the zone allocator's bins, splitting and system allocation; its state spans the whole heap, so a made-up test means building heaps by hand |
