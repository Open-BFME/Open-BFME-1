# ?isHosting@PeerThreadClass@@QAE_NXZ: the +0xAC read is a different accessor

Wave 9, lane C (linking), queue row 8. Blocked on a ledger over-claim, not on a
source repair. The measurement below settles a question the three QR*KeyCallback
TUs left open, and rules out the cheap fix.

## The row

`python3 tools/link_check.py next` served row 8: `losers`, 1,756 B in 2 files.
Census `e07d34e4ab`:

    game/GameEngine/Source/GameNetwork/GameSpy/Thread/PeerQRServerKeyCallback.cpp
      comdat  ?isHosting@PeerThreadClass@@QAE_NXZ (first: differs from the first copy in link order)
    game/GameEngine/Source/GameNetwork/GameSpy/Thread/PeerThreadQRTeamKeyCallbackThunk.cpp
      comdat  ?isHosting@PeerThreadClass@@QAE_NXZ (same)
    (PeerThreadQRPlayerKeyCallback.cpp is a third copy of the same fault, plus a
     `strings`-family `?set@AsciiString@@QAEPBDH@Z` selected fault that is not ours)

Four copies, two digests, no retail address on the name, so `keep_rule` used
`first`: `peer_thread.obj` (digest da4fae68ef) is the holder and the three
callbacks (ee4fea6c91) lose.

## Retail truth (new)

The accessor reads two *different* bytes, and retail has one body for each:

| retail | bytes | row |
|---|---|---|
| **0x00427400** | `mov al,[ecx+0xB0]; ret` | `?dup_00427400@@YAXXZ` (PeerThread.cpp, gen-alias `object-symbol=?isHosting@PeerThreadClass@@QAE_NXZ`) |
| **0x001E1030**, **0x006429E0** | `mov al,[ecx+0xAC]; ret` | `?dup_001e1030@@YAXXZ`, `?dup_006429e0@@YAXXZ` (PeerThreadQRTeamKeyCallbackThunk.cpp, *same* `object-symbol=?isHosting`) |

`mov al,[ecx+0xB0]; ret` occurs exactly once in the image and
`mov al,[ecx+0xAC]; ret` exactly twice (search of `.text` for the full 7-byte
patterns), so neither is an artifact of a nearby body.

Corroboration that +0xB0 is the hosting flag: retail
`?hasPassword@PeerThreadClass@@QAE_NXZ` at 0x009524F0 is
`mov al,[ecx+0xB1]; ret`, and PeerThread.cpp's matched layout has
`m_isHosting` immediately before `m_hasPassword`. A byte at +0xAC therefore
cannot be `m_isHosting`.

Conclusion: `PeerThread.cpp`'s copy is the real `?isHosting` (the 0xB0 read), and
the three callbacks' `Bool isHosting() { return *(...+0xAC); }` reproduces
retail's bytes under the *wrong* name. The `object-symbol=?isHosting` note on
`?dup_001e1030` and `?dup_006429e0` is an over-claim: it gives one mangled name
two bodies, which is exactly what AGENTS.md says to retire.

## What does not work

- **Renaming the accessor in the three callbacks** (the `hasPassword_LocalView`
  pattern already used in PeerQRServerKeyCallback.cpp). Tried: `#define isHosting
  isHosting_LocalView` before each class. The COMDAT fault disappears, but
  `./build.sh` then fails the two gen-alias rows in
  PeerThreadQRTeamKeyCallbackThunk.cpp:

      FAIL ?dup_001e1030@@YAXXZ  symbol not found in object: ?isHosting@PeerThreadClass@@QAE_NXZ
      FAIL ?dup_006429e0@@YAXXZ  symbol not found in object: ?isHosting@PeerThreadClass@@QAE_NXZ
      Functions: FAIL 2/5

  Those two rows are `matched` on the 0xAC bodies and name the old symbol in
  their `object-symbol=` note, so the rename must repoint them in the same
  commit. No tool does that: `tools/repoint_absent.py` moves a row to another TU
  that still emits the *same* name, and `tools/ilt_repair.py` only rewrites an
  alias note when the oracle renames the emitter.
- **Correcting PeerThread.cpp instead** (make its copy read 0xAC): refuted by
  the table above — 0xB0 is retail's, and 0x00427400 is already rowed there.
- **Pinning the name**: with a pin the three 0xAC copies become `retail`, but the
  holder (`peer_thread.obj`, the 0xB0 body) is then "wrong" and `judge_selected`
  returns `wrong`, so `selected` replaces `comdat` as the blocker. Both sides need
  the same copy, and only one of them can be `?isHosting`.
- **`/alternatename`**: both bodies are real definitions; there is nothing to
  alias (same finding as the `??0Matrix3D` and `??_7PartitionFilter` notes).

## Resume

1. Pick an honest name for the +0xAC accessor. Its identity is unknown; the two
   retail addresses are the only evidence. `bool flagAtAC() const` with a comment
   naming 0x001E1030/0x006429E0, or an address-derived `Rva001E1030` member.
2. Rename it in the three callbacks (they must move together or the collision
   just changes partner) and repoint `?dup_001e1030@@YAXXZ` and
   `?dup_006429e0@@YAXXZ` to the new `object-symbol=` in the same commit; the
   `build.sh` output above is the acceptance check (those two rows must be green
   under the new symbol).
3. Re-check `PeerThreadQRPlayerKeyCallback.cpp` separately: it also needs its
   `strings`-family `?set@AsciiString@@QAEPBDH@Z` `selected` fault cleared before
   it links.
4. With the 0xAC copies renamed, `?isHosting@PeerThreadClass@@QAE_NXZ` has one
   copy left in the tree and the row closes for both files in this lane.
