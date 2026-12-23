# 0x003FC380: PathfindLayer::ClassifyWallCells

- `python3 tools/ilt_oracle.py check '?ClassifyWallCells@PathfindLayer@@QAEXXZ'
  0x003FC380` answers CONFIRMED (p_false 2.61e-04). The former pin name
  `bfmeNotifyPlain` is CONTRADICTED there.
- Open-BFME-2 names its counterpart at 0x00366B77 from the worldbuilder symbols.
  Its `setDestroyed` calls it when no bridge is attached, the call that BFME 1's
  `setDestroyed` (0x003FCEC0) makes through ILT 0x0003A03F.

## Names in the retired bank draft

The body landed in `PathfindLayer_bfmeContainsPoint.cpp` with the draft's names
`PathfindCell` and `setType` kept. When several drafts are retired in one range,
git pairs `attempts/0x003fc380.cpp` with the unrelated new file
`Rva0074CDD0TriangleFlip.cpp`, a terrain helper. `PathfindCell` -> `Rva0074CDD0`
and `setType` -> `rva0074BD10` are therefore false pairings, not renames.
