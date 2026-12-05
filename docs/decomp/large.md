| Address | Name | Instructions | Why it is hard |
|---|---|---|---|
| 0xA2E40 | apsActionEmitter_Apply | 683 | the particle emitter action: long packed-SSE loops over particle pools, spawns through the effect allocator |
| 0xA2300 | apsActionFrenetMove_Apply | 341 | Frenet-frame particle motion: long packed-SSE vector code with many live xmm registers |
