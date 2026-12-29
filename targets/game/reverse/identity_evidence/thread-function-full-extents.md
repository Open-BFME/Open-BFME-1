# Full extents of the three GameSpy worker bodies

Three `Thread_Function` rows stopped at the last instruction of the main code. Each
body goes on: its `catch(...)` funclets and the table of its request switch follow,
and retail's int3 padding starts only after the table. The C++ in the tree already
emitted all of it, equal to retail outside relocation fields.

| Body | Start | Old size | Full size | Catch funclets | Table | Entries |
| --- | --- | ---: | ---: | --- | --- | ---: |
| `BuddyThreadClass` | `0x0063EB00` | 3,533 | 3,584 | `0x0063F8CD` | `0x0063F8D4` | 11 |
| `PeerThreadClass` | `0x0064FB90` | 5,316 | 5,508 | `0x00651054`, `0x006510A5` | `0x006510AC` | 26 |
| `BFMENetworkBackend` | `0x0065CA50` | 3,235 | 3,292 | `0x0065D6F3` | `0x0065D6FC` | 12 |

## Evidence from the retail image

- **Handler maps.** Each prologue pushes one handler stub, and the stub loads one
  FuncInfo (magic `0x19930520`):
  - Buddy: stub `0x00C41AB1`, FuncInfo VA `0x01231548`, one try block (states 1..7)
    whose only handler is `0x0063F8CD`.
  - Peer: stub `0x00C42BFE`, FuncInfo VA `0x0123267C`, two try blocks: states 0..16 go
    to `0x00651054`, states 18..19 to `0x006510A5`, which is nested in the first handler.
  - Backend: stub `0x00C439E3`, FuncInfo VA `0x012331F0`, one try block (states 0..18)
    whose only handler is `0x0065D6F3`.
- **Tables.** Each body holds one indirect jump, `jmp [reg*4 + table]`, at `0x0063ED83`,
  `0x006500A4` and `0x0065CB13`. Its operand is the table listed above, and every entry
  lands inside the same body.
- **End.** The 16 bytes after each full extent are int3.

## Rows retired

A catch funclet is part of the body whose handler map names it, not a function.

- `?Rva0063F8CDConstant@@YAIXZ` (`0x0063F8CD`, 6 B), `?Rva006510A5Constant@@YAIXZ`
  (`0x006510A5`, 6 B) and `_BFMENetworkBackendDispatchCatch` (`0x0065D6F3`, 6 B) were
  stand-in functions returning the continuation address as a constant. Nothing else in
  the tree referenced them, so their sources are gone too.
- `?dup_00651054@@YAXXZ` (`0x00651054`, 81 B) was a correct label row for the first Peer
  handler. The ledger refuses overlapping rows, so the full body replaces it. This
  supersedes the main-extent convention chosen in `0064fb90-thread-function.md`.

Most catch funclets are already covered this way: of the 69 handlers in retail's try
maps, 40 lie inside their parent's row (for example `WinMain` and `GameEngine::init`).

## Scope

No statement of the three bodies changed. The rows now claim bytes the C++ already
produced, so this corrects the ledger and is not a new reconstruction.
