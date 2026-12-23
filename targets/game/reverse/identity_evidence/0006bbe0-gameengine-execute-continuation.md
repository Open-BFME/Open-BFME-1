# GameEngine::execute 0x0006BBE0: extent and catch continuation 0x0006BD39

`?execute@GameEngine@@UAEXXZ` is one 959-byte function: `push ebp` at 0x0006BBE0,
final `ret` at 0x0006BF9E. Its source,
`game/GameEngine/Source/Common/GameEngine_execute.cpp`, compiles to 959 bytes that
`tools/probe.py --size 959` reports EXACT modulo relocations.

The ledger carved that range into `?d_0006bbe0` (94 B, up to the first handler),
the catch rows `uw_0006bc3e`, `uw_0006bcb9` and `?dup_0006BD33`, and
`?d_0006bd3c` (611 B).

## Retail EH data

FuncInfo VA 0x011E00E0 (magic 0x19930520, 4 states) has two try blocks:

| try states | catch | adjectives | handler |
|---|---|---|---|
| 0..0 | type descriptor VA 0x012A6FD4, `.?AVINIException@@` | 8 (reference) | 0x0006BC3E |
| 0..0 | catch-all | 0 | 0x0006BCB9 |
| 2..2 | catch-all | 0 | 0x0006BD33 |

The type descriptor is the class, not a pointer to it, so the source catches
`INIException &`.

## Object labels

| offset | retail RVA | bytes | role |
|---|---|---|---|
| +0x05E | 0x0006BC3E | 123 | INIException handler |
| +0x0D9 | 0x0006BCB9 | 122 | catch-all handler |
| +0x153 | 0x0006BD33 | 6 | inner catch-all |
| +0x159 | 0x0006BD39 | 614 | the parent resumes here, to the final `ret` |

The old carve started the continuation at 0x0006BD3C, three bytes late: it skipped
the `mov ebx, dword ptr [ebp - 0x1c]` that reloads `this`.
