# Large functions agent 2 left out

| Address | Name | Instructions | Why it is hard |
|---|---|---|---|
| 0x0032A0E0 | UIScrollBar_Construct | 286 | builds a scroll bar's pictures and panel elements in one go; near the size limit, reached only while the front end is built |
| 0x0032BD00 | Panel_CreateText | 292 | a text element made from a panel file's record: allocation, fonts, scales, alignments and layout; near the size limit, reached only at front-end load |
