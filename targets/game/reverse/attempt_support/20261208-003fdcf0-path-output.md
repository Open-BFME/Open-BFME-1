# Path at 0x003FDCF0, output ABI and aggregate copies

On BFME 1 revision 7e8362f76 the historical candidate
`attempt_history/0x003fdcf0/7f8a6e2b7d76d89d863709595d8ccfca115c13c1d29938a5eaffbc03e9593fef.json`
reproduces 153 bytes with 24 differences and zero relocations under VC7.1
/O2. The complete leaf ends in RET 4 at +0x96 followed by INT3. The matched
Locomotor at 0x001B7200 passes its local coordinate to the thunk at 0x0002E2A3
and discards EAX. The cached point and node offsets agree with the matched
PathAdvanceCachedPoint.cpp. The caller and sibling build together (3/3).
At return EAX contains the output pointer in both the retail body and the
void-returning candidate, so EAX alone does not establish a pointer result.

The BFME 2 sources at Open-BFME-2 e2e999599, Code/GameEngine/Source/GameLogic/AI/Path.cpp,
and BFME2-Rebuild 2d1a75fbb, src/Code/GameEngine/Source/GameLogic/Pathfinder/pathfinder_path.cpp,
provide pointer-returning PeekPastClimbPortal examples. Their missing-head and
missing-selected-node paths differ from BFME 1. Both proposed decorated
pointer spellings fail the BFME 1 ILT check (slot 36998, buckets 22619–22629),
as do the void/reference and const/nonconst aggregate-result alternatives
tested for this name. Keep the existing address-qualified identity.

| Variation on the 153-byte historical source | Size / differing bytes |
|---|---|
| Return the output pointer or a reference to it | 153 / 24, identical instruction stream |
| Return an aggregate initialized from the three output scalars | 179 / 45 within the original extent |
| Return the local aggregate after updating its z component | 152 / 128 in the common prefix |
| Inline a node member that copies its coordinate and returns its successor | 153 / 24 |
| Inline a function returning the selected coordinate by value at each assignment | 153 / 24 |
| Use a three-iteration bounded walk | 130 / 96 in the common prefix |
| Finish the copy once per early exit or branch via a forward label | 153 / 24 at best |

The third copy at +0x6E also differs in instruction order. Retail stores the
first word from EDX to [ESP] before loading the third into EDX. The candidate
loads the third into EAX before its first store. Normalized shape is 0.980.
Changing the asserted return ABI, splitting integer copies, or moving the
guards left this unresolved. The older 148-byte source in attempts/ is a
worse starting point. The 153-byte source is already tracked at the hash above.
