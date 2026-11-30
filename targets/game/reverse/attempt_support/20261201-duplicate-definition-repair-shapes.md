# Duplicate-definition repairs: what is safe, what cascades (squad12, epoch 2026-12)

Census (`build/dup_candidates.txt`, `build/dup_one_wrong.txt`, 1091 families) names
`files=N def=N dig=M ... {'retail':r,'wrong':w}` for every symbol several objects
define. `WRONG=<obj>` is the object whose definition is *not* the retail-chosen
body. Two repair shapes exist. Only one of them is cheap.

## Safe: rename an inline stand-in member (codegen-neutral)

A TU-local `class Foo` that spells a member *inline* emits a COMDAT under the real
mangled name with a body of its own; if that body differs from the retail body the
census lists the TU as WRONG. Renaming the member (and its in-TU call sites) to a
TU-unique spelling keeps every instruction identical -- the inline body is still
inlined -- and removes the duplicate name. Done for
`?getSlot@GameInfo@@QAEPAVGameSlot@@H@Z` (WRONG =
`GameInfoParseOptions.obj`): the bounded view is now
`GameInfo::bfmeGetSlotBounded`, the retail body stays GameInfo.cpp's (0x0061E8B0,
32 B, reached through ILT thunk 0x0001EC18), and the TU still verifies 4/4 bytes.

## Cascades: deleting an out-of-line duplicate definition

Deleting the non-retail out-of-line definition -- the obvious reading of "keep the
retail-proven copy, drop the wrong one" -- is *not* safe when the body is a
template- or STL-instantiation source. Measured this session on two INI pairs
(reverted, nothing landed):

* `?scanPercentToReal@INI@@SAMPBD@Z` -- `INI_stl.cpp` keeps a ZH `sscanf`+throw
  body; ini.cpp owns the retail one (0x00852740, 20 B, `scanReal * 0.01f`).
* `?parseScienceVector@INI@@SAXPAV1@PAX1PBX@Z` -- three definitions (ini.cpp,
  INI_stl.cpp, and the rowed owner INI_parseScienceVector.cpp, 0x000BCD80, 199 B).

Removing the two extra bodies made `INI_stl.cpp` lose 8 rows
(`?begin@?$vector@W4ScienceType@@...`, seven `?dup_*` funclets anchored on that
compile) and `ini.cpp` lose 2 (`??$__uninitialized_copy@PAW4ScienceType@@...`,
`??$__uninitialized_fill_n@...`): the STL template COMDATs and the unwind
funclets exist *because* that TU compiled that body with `/EHsc`. A correct repair
has to re-home those rows first (or prove them instantiated elsewhere), so it is
a per-family reconstruction, not a bulk sweep. Same risk applies to
`?setLocalPlayer@PlayerList@@`, `?cacheButtonImage@UpgradeTemplate@@`,
`?privateGuardPosition@AIUpdateInterface@@` -- all have an out-of-line duplicate
and rowed funclets in the files that own the wrong copy.

## Next agent

Order the families by `dig` (distinct bodies) ascending and prefer members that a
TU spells inline: rename those. Leave out-of-line duplicates until the funclet /
template rows they anchor have an owner in the retail TU.
