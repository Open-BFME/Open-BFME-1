# 0x0073CB10 W3DView::moveAlongWaypointPath

Row: `?d_0073cb10@@YAXXZ` (gen dump, 1540 B) ->
`?moveAlongWaypointPath@W3DView@@AAEXH@Z` in
`game/GameEngineDevice/Source/W3DDevice/GameClient/W3DViewMoveAlongWaypointPathBfme.cpp`.

## BFME 1 target evidence (retail 1.03 image)

- Caller: the matched `W3DView::updateCameraMovements` (0x00744530,
  W3DViewUpdateCameraMovementsBfme.cpp) loads `TheW3DFrameLengthInMsec`
  (VA 0x012BB1CC) into EDX, pushes it, sets `mov ecx,esi` (its own `this`)
  and calls VA 0x004321FA at +0x110. That ILT entry is `jmp 0x00B3CB10`,
  i.e. RVA 0x0073CB10. One stack argument and an unadjusted receiver: a
  `thiscall` member taking one `Int`. `tools/callers_of.py 0x0073CB10` also
  lists the W3DView methods at 0x0073FF30 (`cameraModLookToward`) and
  0x007418B0 as callers.
- ILT order oracle (`tools/ilt_oracle.py check`): the private spelling
  `?moveAlongWaypointPath@W3DView@@AAEXH@Z` is CONFIRMED at 0x0073CB10
  (p_false 7.83e-04, exact); the public spelling `...@@QAEXH@Z` is
  CONTRADICTED. The symbols.csv pin at 0x0073CB10 already carries the
  confirmed name.
- Extent: the decode returns with `ret 4` at +0x53, +0x151, +0x17A, +0x499
  and +0x601; the last ends at +0x604, where `int3` padding starts
  (0x0073D114). Every branch stays inside the body. 1540 B as in the ledger.
- Callees (`tools/callees.py 0x0073CB10 1540`): ILT 0x00007E69 -> 0x0073C520
  (matched `?reset@Rva0073B8C0@@QAEXXZ`), ILT 0x000442BF -> 0x00094AF0 twice
  (matched `??RParabolicEase@@QBEMM@Z`, ilt_oracle CONFIRMED), ILT
  0x00012931 -> 0x0073A6F0 twice (matched `?updateMinMax@@YAXPAMM0@Z` in
  updateMinMax.cpp), 0x0073A900 three times by a direct `call`, not through
  the ILT (matched `?normAngle@@YIXAAM@Z`; ilt_oracle: not a thunk target,
  consistent with a file-static), and the CRT `floor` import. The
  `reset@Rva0073B8C0` and `updateMinMax` row names are ILT-contradicted
  placeholders of other rows; the body only calls them, it does not rename
  them.
- The field offsets (camera path block at +0x280 with 20-byte waypoint
  records at +0x2AC, angles at +0x16E8, segment lengths at +0x1AE4, total
  distance at +0x1EE8, ground ends at +0x1EEC/+0x1EF0, time multipliers at
  +0x1EF4, count at +0x22F0; mode +0x2354, freeze byte +0x23C0, time
  multiplier +0x23C4, camera offset +0x23D8, ground +0x23F8, constraint
  region +0x23FC, offset provider +0x24B8 called through its slot +0x48,
  scale +0xA0) are the displacements the retail body uses; the record
  stride and the three float coordinates are the decoded evidence recorded
  in `0073cb10-window-scheduling.md`. GlobalData +0xA74 is the
  disable-camera flag named by the field-name oracle there.

## Donor and reference evidence

- Open-BFME-2 @ e2e99959950e,
  `Code/GameEngineDevice/Source/W3DDevice/GameClient/W3DViewMoveAlongWaypointPath.cpp`
  (BFME 2 0x00086F56, 1276 B, `/O1 /G7 /arch:SSE`, matched there): each arm
  of the `factor < 0.5f` test indexes the path records from the segment
  number and reads the middle record through a `const Coord3D &` reference
  (`start.y += cur.y; mid = cur; end = cur;`). That window shape is the only
  part carried into BFME 1; BFME 1's layout, flags, callees and early-exit
  clamps follow its own retail bytes. BFME2-Rebuild @ 2d1a75fbbfef has the
  same function only as an empty `// FUNCTION:` marker in
  `src/Code/GameEngineDevice/Source/W3DDevice/GameClient/W3DView.cpp`.
- Semantic guide: Zero Hour `W3DView.cpp` `moveAlongWaypointPath`. BFME 1
  departs from it where retail shows (segment start distance, the slot
  +0x6C arrival virtual with the waypoint word at record +0x10, ground lerp
  by the eased time, camera offset from the +0x24B8 provider scaled by
  +0xA0, min/max helper clamps).
- Names are not taken from either donor: the method name rests on the
  caller and the ILT oracle above.

## Compiler note

probe.py with the unit's `/DNDEBUG /MD`: 1540/1540, EXACT modulo
relocations. Measured on the same source, changing only the window:

| Window spelling | Bytes | Differing bytes |
| --- | ---: | --- |
| Window pointer `this + curSegment * 20` before the test (0.9721 bank) | 1540 | 43 |
| `Int seg = curSegment;` before the test, donor arms on `seg` | 1540 | 23 (base still ahead of the compare) |
| Donor arms indexed from `cameraPath.curSegment`, `cur` and `next` references | 1540 | EXACT |
| The same without the `next` reference | 1540 | EXACT |
| The same without the `cur` reference | 1546 | 333 |

The early exit needs the min/max helper as an inline function: writing the
two clamps out as `if`/`else if` statements gives 1540 B / 28 bytes, and an
extern-only declaration of the helper (no inline body) gives 1396 B. A
plain or `inline` definition of `updateMinMax` itself in this unit also
matches, but it would emit a second `?updateMinMax@@YAXPAMM0@Z` beside the
linked updateMinMax.cpp definition; the early exit therefore uses a static
inline copy of the same body and the two final calls name the matched row.

`Coord2D` comes from the canonical `Lib/Coord2D.h` (same bytes). `Coord3D`
keeps the view with a user default and copy constructor: the canonical POD
`Lib/Coord3D.h` gives 1558 B / 1171 bytes, hence the `class-gate: allow`
line in the source.

## Linking

- The unit reads the flag through a private `class GlobalData` view, so the
  global keeps its real symbol `?TheWritableGlobalData@@3PAVGlobalData@@A`
  (data row and pin at 0x012ED5C8, defined by GlobalData.cpp). The 0.9721
  bank's `Rva006C9270GlobalData` spelling compiled to the same bytes but
  left `?TheWritableGlobalData@@3PAURva006C9270GlobalData@@A` unresolved.
- `W3DView.cpp` no longer defines the method: its present-unmatched Zero
  Hour copy is replaced with a pointer comment, as for the other split
  camera bodies, so the decorated name has one definition. That copy was the
  only emitter of three matched rows, which move with
  `add_match --replace-existing` in the same change:
  - `?minf@@YAMMM@Z` (0x0075B460, 25 B) and `?maxf@@YAMMM@Z` (0x0075B480,
    25 B) go to `Drawable/Draw/W3DModelDraw.cpp`. `tools/callers_of.py`
    lists only 0x00760660 (Rva00760660ChannelUpdate.cpp) and 0x0076C080
    (Rva0076C080AdvanceAnimation.cpp), two W3DModelDraw split units that
    declare the helpers extern. Retail calls them with a direct `call`, not
    through the ILT, like that family's static `complete0075B980`
    (0x0075B980). They are defined without `inline` in W3DModelDraw.cpp,
    which does not call them: in a caller unit the definition is expanded
    under /O2 (probe on 0x00760660: 582 B, 135 bytes off, instead of 536 B
    exact, for an inline definition before the caller, an inline one after
    it, and a plain one after it). The callers' sources are unchanged.
  - `?fast_float2long_round@@YAJM@Z` (0x00069790, 13 B; `callers_of.py`: no
    direct caller) also goes to W3DModelDraw.cpp. The census index lists 101
    identical emitters; W3DModelDraw.obj is the first in link order
    (position 543, W3DView.obj was 729), so the link keeps its copy, and its
    link-order place does not move (its lowest row is 0x00061D90). This unit
    emits the same COMDAT through `REAL_TO_INT_FLOOR`, but owning the row
    would move it from the 0x0073CB10 place to the 0x00069790 one.

  W3DView.cpp's Zero Hour `inline` minf/maxf, now unused, are replaced by a
  pointer comment, so the build keeps one definition of each. W3DView.cpp's
  lowest row is now 0x000FB9C0, so W3DView.obj moves later in the current
  link order (2765, after View.obj at 881; this unit is at 17741, beside the
  other W3DView camera units). View.obj's SELECT_ANY copies of getAngle,
  getID and isZoomLimited now come first, so their pairs with the strong
  copies in ViewTinyMethodsBfme.cpp and W3DViewGetAngleBfme.cpp are charged
  to View.cpp instead of W3DView.cpp (View.cpp was not linked in the census
  either). The number of pairs does not change.
- The two stores to the view position (+0x0C) are written directly. Zero
  Hour spells them `View::setPosition`, a protected inline (row
  `?setPosition@View@@IAEXPBUCoord3D@@@Z`, 0x003D4E50); a private
  `W3DView::setPosition` in this view would emit an invented external COMDAT.
  `bfme_crt_floor` is `static` for the same reason. `extendConstraint` is
  Open-BFME-2's helper name, a file-local spelling with no BFME 1 standing.
  probe stays EXACT (1540/1540).
