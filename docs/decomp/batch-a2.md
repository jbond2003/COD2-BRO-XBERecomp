# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| Parameter set resolve (walks the condition tree, picks a choice) | 0x29B9F0 | src/decomp/param_set.cpp | play 200 calls bad 0; made-up tests (leaf, binary search, tested and untested children) bad 0; planted mutation caught |
| Effect no-op stub | 0x97190 | src/decomp/fx.cpp | made-up test bad 0 |
| Effect no-op stub | 0x9B960 | src/decomp/fx.cpp | play bad 0 |
| Clear the effect pools | 0x9C180 | src/decomp/fx.cpp | made-up test with a fake pool, bad 0 |
| Effect op 53 draw (through a local) | 0xA7920 | src/decomp/fx.cpp | play 299 ok; 1 renderer refcount noise line (as the other op draws in the skip list) |
| Flush the effect spawn queue | 0x2A5940 | src/decomp/fx.cpp | made-up tests with 0, 1 and 2 queued entries, bad 0 |
| Effect command type 2 at the origin | 0x2EC280 | src/decomp/fx.cpp | made-up test bad 0 |
| Effect command type 9 | 0x2A5BB0 | src/decomp/fx.cpp | made-up test bad 0 |
