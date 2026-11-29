# 0x001C9270 is `?isMobile@Object@@QBE_NXZ` (retires the view name)

Model=deepseek-v4-1-flash, t=12 min.

## Identity evidence (BFME 1 target only)

1. `python3 tools/ilt_oracle.py check '?isMobile@Object@@QBE_NXZ' 0x001C9270`
   prints `CONFIRMED  p_false=8.48e-04  (exact)`. Retail's incremental-link
   table holds a slot carrying the decorated name and that slot thunks to
   `0x001C9270`, so the linker's own name table names this body. This is
   independent of the current ledger row.
2. The body itself only makes sense as `Object::isMobile`: it reads the
   `Object`-layout members the other landed Object views use -- `m_template`
   at +0x04, `m_status` at +0x94, the 13-bit disabled mask at +0x1a4 -- and
   returns a Bool. Its three tests are KINDOF_IMMOBILE on the final template
   data (+0xc8 bit 0x4), the `isDisabled()` DISABLED_HELD exception
   (+0x1a4 & 0x100 with `count() == 1`), and a BFME-only clause pairing
   +0xd0 bit 0x10000000 with `m_status` bit 0x04000000.
3. `python3 tools/link_check.py next` (census `bae96e9c26`) reports
   `?isMobile@Object@@QBE_NXZ` as `wrong_selected`, unlocking 1,148 B in
   `game/GameEngine/Source/GameLogic/AI/AIAttackApproachTargetState_computePath_Bfme.cpp`:
   the link was keeping a non-retail definition of that name.
   `game/GameEngine/Source/GameLogic/Object/Object.cpp` is that non-retail
   definition -- its `Object::isMobile()` is the Zero Hour copy (base kindof
   test plus `isDisabled()` only, no BFME clause) and carries a
   `// ?isMobile@Object@@QBE_NXZ present-unmatched` marker, i.e. no ledger row
   ever verified it.

## Change

- Every caller now reaches that name. The seventeen units that cast to a private
  `ObjectIsMobileBody` view and call `isMobile` through it (nine `BfmeConv*`, four
  `Rva002BC*` AI state actions, `InGameUICreateMoveHint`, `AIAttackPursueTargetState_computePath_Bfme`,
  `AIGroupCenter`, `AIUpdate`) name their view `Object` instead (or use the real
  `Object` the PreRTS include already provides, in `AIUpdate.cpp` and
  `BfmeConv642/643/644`), so their calls mangle to `?isMobile@Object@@QBE_NXZ`
  and resolve here. Every one of those units byte-verifies unchanged: 9/9, 7/7 and
  63/63 rows across the three groups, with the string, float and DIR32 checks
  green.
- `ObjectIsMobileBody.cpp` keeps the byte-verified 118-byte body (all 118
  bytes, three call relocations and two immediate operands unchanged) but its
  TU-local view class is now named `Object`, so the emitted symbol is the
  retail name. The chain-walk helper became a file-static function so the TU
  emits no `finalTemplateData` COMDAT. No other file references
  `ObjectIsMobileBody::isMobile` by that name: the five other users declare
  their own private `ObjectIsMobileBody` views with declarations only.
- `Object.cpp` loses the wrong Zero Hour `Object::isMobile()` definition
  nothing verified needs; the retail-equal body now owns the name.

## Verification

- `./build.sh game/GameEngine/Source/GameLogic/Object/ObjectIsMobileBody.cpp`
  -- 1/1 matched after the ledger repoint.
- `./build.sh game/GameEngine/Source/GameLogic/Object/Object.cpp` -- 191/191
  rows still matched after the removal, with 6 string literals, 27 float
  constants and 94 DIR32 references unchanged.

The byte-identical 118-byte emission is necessary but not sufficient for the
name; items 1 and 3 are what establish it. The retracted name
`?isMobile@ObjectIsMobileBody@@QBE_NXZ` was address-derived, not an EA name.
