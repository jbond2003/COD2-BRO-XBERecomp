# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| Particle action by id or class name (apsParseActions, with the constructors the game jumps to) | 0x97CD0 | src/decomp/fx.cpp | play 50 calls bad 0; made-up tests by name (known, prefix, unknown, empty) and id (known, unknown, zero falls back to the name) bad 0 |
| Load an effect file (header, stages with renderer, actions, values and domains, emitters) | 0x23E6C0 | src/decomp/fx.cpp | play 10 calls bad 0; made-up streams (old version, negative limit and emitters, full stage, unknown value type returns 0, a named value, no actions) bad 0; planted mutation caught |
