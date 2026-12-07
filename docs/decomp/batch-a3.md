# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| COM_ParseExt (the script and config text tokenizer: skips white space and comments, reads a quoted string, number, name or operator into the parse session's token, counting lines) | 0x2B0250 | qcommon.cpp | instruction by instruction; not reached in play (none of its callers run there); 24,000 made-up texts in one plain loop in one fork (quoted, escaped and unclosed strings, // and /* */ comments incl. unclosed, line breaks allowed or not, operators from the game's table and made-up tables, numbers with exponents and signs, tokens of 126 to 300 characters, empty text and a null text pointer, the space-delimited, comma and minus modes), token, data_p, line counts, both parse globals, eax/ecx/edx and saved registers all identical; a planted change (block comment new lines) caught in 796 cases |
