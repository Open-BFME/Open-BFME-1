# AIUpdateInterface path family: retail decorations proven by the ILT oracle

Date: 2026-12-26. Worker w1 (wt200), model mistral-5-0-flash.

## Verdicts (tools/ilt_oracle.py check, retail lotrbfme.exe sha256 1fbdc0ce...)

| RVA | Old ledger decoration | Verdict | New decoration | Verdict |
|---|---|---|---|---|
| 0x00274E30 | ?computePathRva00274E30@AIUpdateInterface@@QAE_NPAVPathfindServicesInterface@@PAUCoord3D@@@Z | CONTRADICTED (slot 27956, window 17770-17782) | ?computePath@AIUpdateInterface@@AAE_NPAVPathfindInterface@@PAVCoord3D@@@Z | CONFIRMED p=8.48e-04 |
| 0x00275F30 | ?computeAttackPathRva00275F30@AIUpdateInterface@@QAE_NPAVPathfindServicesInterface@@PBVObject@@PBUCoord3D@@@Z | CONTRADICTED (slot 3594, window 3823-3830) | ?computeAttackPath@AIUpdateInterface@@AAE_NPAVPathfindInterface@@PBVObject@@PBVCoord3D@@@Z | CONFIRMED p=5.22e-04 |
| 0x003EBA30 | ?moveAlliesRva003EBA30@Pathfinder@@QAE_NPAVObject@@PAVPath@@_N@Z | CONTRADICTED (slot 5873, window 5953-5954) | ?MoveAllies@Pathfinder@@QAE_NAAVObject@@PAVPath@@_N@Z | CONFIRMED p=1.30e-04 |
| 0x0027B3A0 | ?doPathfind@AIUpdateInterface@@QAEXPAVPathfindServicesInterface@@@Z | CONTRADICTED (slot 29214, window 18438-18444) | ?doPathfind@AIUpdateInterface@@UAEXPAVPathfindInterface@@@Z | CONFIRMED p=4.57e-04 |

Slot-to-target mappings verified directly from the retail image (thunk at
0x1005+5*slot jumps to the body). Windows verified monotone-clean: among the
11,878 slots whose ledger real name fits via its own bucket, the bucket
sequence has 6 descents globally and 0 within +/-300 slots of each of the
four slots above.

## Proof chain

1. **ABI from retail bytes.** computePath (0x274E30) ends `xor al,al; ret 8`
   (bool return, 2 stack params); computeAttackPath (0x275F30) ends
   `setnz al; ret 0x0C` (bool, 3 params); moveAllies (0x003EBA30) ends
   `mov al,1; ret 0x0C` (bool, 3 params); doPathfind (0x27B3A0) ends `ret 4`
   (void, 1 param). All four prologues save ECX as `this` and read params
   from the stack (never EDX): plain thiscall members. Call sites in the
   matched doPathfind body push (services, destination) and (services,
   victim, victimPos) in ZH order.

2. **Names from live retail strings.** The computePath body pushes
   "CritterDesync:  Object %s(%d) called AIUpdateInterface::computePath()"
   at +0x82 (string RVA 0xCBA0E0); doPathfind pushes "CritterDesync:
   doPathfind1..13" traces. The computePath trace does not exist in Zero
   Hour source: it is BFME 1 retail's own label.

3. **Systematic spelling errors in the ledger, proven by single-candidate
   ILT tests.** Flipping only the class-key letter of existing real names
   makes each fit its own slot window 15/15 bucket-counts:
   - `?getCurrentVictimPos@AIUpdateInterface@@QBEPBVCoord3D@@XZ` (was PBU...)
   - `?computeQuickPath@AIUpdateInterface@@QAE_NPBVCoord3D@@@Z` (was PBU...)
   - `?isPathAvailable@AIUpdateInterface@@QBE_NPBVCoord3D@@@Z` (was PBU...)
   - `?requestPath@AIUpdateInterface@@QAEXPAVCoord3D@@_N@Z` (was PAU...)
   - `?requestApproachPath@AIUpdateInterface@@QAEXPAVCoord3D@@@Z` (was PAU...)
   Globally, 294 distinct addresses carry UCoord3D (struct) spellings and
   none has a confirmed name; 33 addresses carry VCoord3D (class) spellings
   and 27 are confirmed. **BFME 1 retail declares Coord3D as `class`**
   (Zero Hour declares `struct`). The WWVegas header
   game/Libraries/Source/WWVegas/WWMath/coord3d.h already declares
   `class Coord3D : public Coord3DBase` with `struct Coord3DBase`, matching
   the confirmed ABUCoord3DBase/PBVCoord3D spellings.

4. **The interface class is `PathfindInterface`, not `PathfindServicesInterface`.**
   Cracked via doPathfind (name proven by its live trace strings): among
   4,032 evidence-backed candidates (14 pathfinding type names x
   ptr/ref x const x class/struct x 12 access codes x 3 returns), the unique
   fit is ?doPathfind@AIUpdateInterface@@UAEXPAVPathfindInterface@@@Z.
   The UAE (public virtual) code matches the BFME 2 donor's retail-ledger
   decoration for its doPathfind twin; the void return matches ret 4.

5. **Family corrections constructed from 2-4 and confirmed as single
   candidates** (each then re-verified unique in wide qualifier searches):
   - computePath: Zero Hour declares it private, `Bool computePath(PathfindServicesInterface*, Coord3D*)`;
     with the retail spellings (PathfindInterface, class Coord3D) this is
     ?computePath@AIUpdateInterface@@AAE_NPAVPathfindInterface@@PAVCoord3D@@@Z.
     Unique fit in both a 96-candidate anchored search (efp 0.081) and a
     768-candidate full qualifier search.
   - computeAttackPath: Zero Hour private, `Bool computeAttackPath(PSI*, const Object*, const Coord3D*)`;
     retail spelling ?computeAttackPath@AIUpdateInterface@@AAE_NPAVPathfindInterface@@PBVObject@@PBVCoord3D@@@Z.
     Unique semantically-consistent fit; the three other wide-search hits
     use struct spellings and const/virtual codes refuted by the body
     (writes to this, direct thunk call, setnz al bool return).
   - moveAllies: BFME 2 donor retail ledger spells its twin
     ?MoveAllies@Pathfinder@@QAE_NPAVObject@@PAVPath@@_N@Z (capital M,
     three args). Anchored on those corroborated components, varying only
     param1's byte-invisible decoration (8 candidates, expected-false
     0.0021, within the 0.01 project bound), the unique fit is
     ?MoveAllies@Pathfinder@@QAE_NAAVObject@@PAVPath@@_N@Z — param1 is
     `Object&` (reference), not `Object*`. Also the unique fit in a
     6,144-candidate wide search (both name cases, all 12 codes, Object and
     Thing param1 types, ptr/ref/const/class/struct, bool/int param3).
     Pointer-vs-reference is byte-invisible at every call site; the ILT
     window (2 buckets, p=1.3e-04) is the only evidence that decides it.

## Scope notes

- Bodies, extents and sources are unchanged; only ledger identities move.
  The defining TUs keep their Zero-Hour-spelled local views, so each
  corrected row carries `object-symbol=` with its TU-emitted decoration.
- The two symbols.csv pins at the ILT thunks 0x00023209 and 0x000082BA keep
  the old decorations: they are load-bearing for callers compiled against
  the old emitted names (AIUpdateInterfaceComputeAttackPath.cpp's direct
  moveAllies call).
- ea_rename_blocked.tsv entries for 0x00275F30 recorded "thunk table rejects
  the Zero Hour signature" — confirmed for the ZH spelling, but the retail
  decoration is the AAE/PathfindInterface/class-Coord3D spelling above, so
  the address-derived names are no longer needed.
- doPathfind (0x0027B3A0, sourced to AIUpdate.cpp) is corrected by the same
  proof but was not landed in this change; its row remains CONTRADICTED and
  is listed in ilt_contradicted_baseline.txt.
