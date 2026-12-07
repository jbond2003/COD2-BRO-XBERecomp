# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| RE_DrawTextExt (a line of text drawn in a colour, with an optional leading colour code, and with "{button}" tokens drawn as their pictures or names) | 0x23F570 | tr_text.cpp | instruction by instruction; checked in play (200 calls, all identical) and on 3,000 made-up cases (random texts with colour codes, button tokens, braces, fonts, colours and picture sizes), all identical; every path taken but one the code cannot reach (nothing after the last token with no text left); a planted change of one part in ten thousand caught on 771 cases |
