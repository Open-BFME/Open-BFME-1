# 0x005B5E50 width slot: BFME 2 donor and /FAsc packer evidence (2026-12-17)

Target `?translate@Rva005B5E50@@UAEHPBVRva005B5E50Message@@@Z`, 2473 B. The bank
`targets/game/reverse/attempts/0x005b5e50.cpp` still gives 2473/2473 B with 3
non-reloc diffs: width is stored at `[esp+0x14]` in ours and at `[esp+0x40]`
(msg's arg home) in retail, at +0x2EC/+0x37C/+0x3A7. Compiler: the bank's
`// cl:` line. Read this after `005b5e50-20261101-frame-group-model.md` and
`20261107-005b5e50-width-slot-group.md`; it covers what those two could not
test.

## BFME 2 donor (open-bfme-2 e2e99959950e, now initialised)

- `Code/GameEngine/Source/Common/BfmeOwnVVD.cpp` `BfmeOwnVVD::rva0042E9EC`
  (matched there, 2087 B) and the readable
  `Code/GameEngine/Source/GameClient/MessageStream/BfmeOwnVVDTranslateGameMessage.cpp`
  are this translator. The case list and bodies agree with the bank.
- BFME 2 retail (/O1 EBP frame) packs it differently, so it says nothing about
  BFME 1's packing. There, width shares `[ebp-0x14]` with the floats and tvs,
  text shares `[ebp-0x10]` with disposition, and both `$T` reuse msg's home
  `[ebp+8]`.
- Donor shapes ported into the bank were all code-neutral and all left 3 diffs
  (`build/b5e50/drive.py`, `drive2.py`):
  - one statement `unsigned int height=...,width=...;` and two statements
    (with no case-top `unsigned width;`);
  - the `rotated` flag form instead of the goto;
  - `float factor=.03f; float height=...; mousePos.y-=...` (BFME 2 matched
    shape);
  - all combinations of the above;
  - Zero Hour's `const Real FACTOR` locals (either operand order);
  - `CLICK_DURATION`/`PIXEL_OFFSET` local consts;
  - copying msg into a local (at the top, after disposition, or as a
    renamed parameter).
  The last one is also inert, and the copy is not even a separate symbol in
  the listing.

## Listing facts (/FAsc on the bank and diagnostics)

- Bank frame:
  - -44: {disposition}
  - -40: {tv1463, tv1469, tv1503, $T2200, $T2201, angle$2059, span$2070,
    angle$2076, angle$2078, width$2027}
  - -36: {pos, mousePos}
  - -28: {region}
  - +8: {msg, text$2093}
- Retail implies:
  - +8: {msg, text, width}
  - -40: {all floats, tvs, both $T}
- Within a slot, the listing order is by class (tv, then $T, then named) and
  symbol number. It is not join order, so do not read processing order from it.
- Bookmark case first in source: +8 holds {msg, text, width, floats, tvs} and
  -40 holds {disposition, both $T}. The frame shrinks by 4, giving 56 diffs.
- Floats declared at function scope with dead `=0.0f` stores (in either case
  order) leave each layout exactly as without them.
- Using msg inside the bookmark case after text is constructed leaves text at
  +8. So msg's variable liveness does not block its home slot; only the home's
  own liveness does.
- Removing the one late msg use after width's def frees EDI, and width then
  takes a register. Inconclusive.

## Reading

`$T` joins width's group, not the older and also compatible disposition group
(it does join disposition when the bookmark case comes first). An EH object
(text) founds its own group. The arg home can take several groups that do not
conflict with each other. Under that reading, retail needs width's group to
hold no float, tv or `$T`. That means one of:

- a 4-byte memory symbol that conflicts with width, is processed between
  width and the first float, and has no code of its own;
- or a processing order no source tried so far produces.

Not found: next lead is the handoff-2 idea of a forwarded 4-byte value in the
aggregate-dims shape. Scratch sources are under untracked `build/b5e50/`; the
listing helper `cod.py` there adds `-FAsc -Fa<private path>` to
`build.compiler_command`.
