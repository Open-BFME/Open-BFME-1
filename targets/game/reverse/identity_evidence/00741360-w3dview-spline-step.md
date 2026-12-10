# 0x00741360 W3DView::moveCameraOrLocatorAlongSplinePath(Int, Bool)

Row: `?d_00741360@@YAXXZ` (gen dump, 545 B). Exact C++ is banked in
`targets/game/reverse/attempts/0x00741360.cpp`; its home unit is
`game/GameEngineDevice/Source/W3DDevice/GameClient/W3DViewSetupWaypointPathBfme.cpp`.
Not landed: a stale pin blocks the row, see
`targets/game/reverse/attempt_support/20261210-00741360-spline-step-landing.md`.

Name: `tools/ilt_oracle.py check` gives CONFIRMED (exact, p_false 1.7e-3)
for `?moveCameraOrLocatorAlongSplinePath@W3DView@@AAEXH_N@Z` at 0x00741360,
and CONTRADICTED for the Zero Hour-derived pin
`?moveAlongWaypointPath@W3DView@@AAEXH_N@Z` (and its QAE/IAE forms) and for
an address-derived `?rva00741360@W3DView@@AAEXH_N@Z`. The spelling first
came from the BFME 2 rebuild donor; retail BFME 1's thunk order is the
independent proof. The landing patch also respells the call in the matched
caller `W3DViewUpdateCameraMovementsBfme.cpp` (its bytes do not change).

## BFME 1 target evidence

- Receiver and arity: the matched `?updateCameraMovements@W3DView@@QAE_NXZ`
  (0x00744530, `W3DViewUpdateCameraMovementsBfme.cpp`) calls ILT 0x0004AF93,
  the only thunk of 0x00741360, at 0x007445E2 and 0x0074461E with
  `(TheW3DFrameLengthInMsec, true)` and `(..., false)`.
- Extent: `ret 8` at +0x21E, INT3 from +0x221: 545 B, two stack arguments
  (the Bool is read as the byte at [esp+0x1c] after `push ebx`).
- Layout read from the body: `this` + 0x22F4 and + 0x2358 are two 0x64-apart
  state records (the Bool selects + 0x2358); + 0x23C0 is
  `m_freezeTimeForCameraMovement` and + 0x23FC `m_cameraConstraint`
  (`tools/name_oracle.py`, layout witnesses); + 0x0C is written as a
  Coord3D, Zero Hour's `View::m_pos` offset; + 0x243C is a second Coord3D.
  State record: +0x04/+0x08/+0x0C ints, +0x10 the `ParabolicEase` receiver
  (`??RParabolicEase@@QBEMM@Z`, 0x00094AF0, called twice), +0x18 and +0x38
  floats, +0x24/+0x45/+0x46 bytes, +0x2C a {begin,end,capacity} vector of
  0xB8-byte nodes (+0xA4 Coord3D, +0xB4 the int passed to W3DView vtable
  slot 27), +0x48 a Coord3D.
- Callees: ILT 0x000023F6 -> 0x003A1320 `?count@Rva003A1320@@QBEHXZ`
  (out-of-line size of the node vector), ILT 0x00012931 -> 0x0073A6F0
  `?updateMinMax@@YAXPAMM0@Z` (twice), ILT 0x000442BF -> 0x00094AF0
  ParabolicEase (twice), ILT 0x000481FD -> 0x003A1A30 (still a dump; called
  as `?j_000481fd@@YAXXZ` like `BfmeConv2065.cpp` and
  `Rva003A2070Update.cpp`). Retail pushes `sete al` unextended for that
  call, so its second parameter is a byte (bool); `Rva003A2070Update.cpp`
  declares it the same way.

## Donor evidence (lead)

`inputs/reference/bfme2-rebuild` @ 2d1a75fbbfef,
`src/Code/GameEngineDevice/Source/W3DDevice/GameClient/W3DView.cpp:1911`,
`?moveCameraOrLocatorAlongSplinePath@W3DView@@AAEXH_N@Z` (BFME 2, 529 B,
printed body), with the field map in
`targets/game/reverse/attempt_support/20261207-00741360-w3dview-donor-field-map.md`.
The donor names (motion states, `m_unk0x244C`) are BFME 2 labels, so the
BFME 1 source keeps offset names for members no witness names.

## What made the bytes exact (2026-12-10)

Three source facts the earlier 563-byte bank did not have:

1. The node position is copied into a local through a pointer helper
   (`copyCoord3D(&pos, &node.m_position)`), so the local is address-taken:
   retail stores it to [esp+0x14..0x1c] and both branches reload it.
2. Both final copies are plain assignments in an if/else; VC7.1
   cross-jumps them into one copy after `add edi,0x243C` / `add edi,0xC`.
3. The ease arguments are `elapsed / totalTime` and `oldTime / totalTime`
   with `Real totalTime = (Real)total`; VC7.1 then loads the total first and
   forms one reciprocal (`fld 1.0; fdiv st(1)`), as retail does. An explicit
   `1.0f / total` reciprocal emits `fdivr` instead.

Measured with probe.py in the sibling TU's own flags: 545/545 exact modulo
relocations; `setupWaypointPath` (0x00740F60) in the same unit stays exact;
`add_match.py --replace-rva` verified the row before the pre-commit pin
delta refused it.
