# 0x003E17A0: names in the banked attempt and in the landed file

The banked attempt `targets/game/reverse/attempts/0x003e17a0.cpp` wrapped each
call in a file-local helper around the thunk (`call.raw = j_XXXXXXXX`). The
helpers were called by descriptive names that no ledger row carries. The landed
file calls the functions by the names of their matched rows and existing pins:

| Attempt-local helper | ILT | Name in the ledger |
|---|---|---|
| `stepCell` | 0x0002B9E0 | `?bfmeStepD4F90@Pathfinder@@QAE_NPAXPAVPathfindCell@@@Z` (matched, 0x003D4F90) |
| `copyIndexed` | 0x00024EF1 | `?rva003D6400@Pathfinder@@QAEXPAVPathfindCell@@@Z` (pin) |
| `pathPenalty` | 0x0003A828 | `?rva003DB900@Pathfinder@@QAEIPAVPathfindCell@@0@Z` (matched, 0x003DB900) |
| `releaseInfo` | 0x0004B3B7 | `?rva003F6F10@PathfindCell@@QAEXXZ` (pin). The check lines it up with `rva003D6400`, which the landed file calls nearby. |
| `Object::getAI` | - | inline accessor of the attempt; the landed file has it as `getAIUpdateInterface`. The check lines it up with `Object::bfmeIsComputerControlled`, a call both files make. |

The attempt calls the function `getAircraftPath` after Zero Hour, and Open-BFME-2
calls the same body `Pathfinder::GetHordeUnitPath`. `tools/ilt_oracle.py check`
answers CONTRADICTED for both spellings (p_false 9.78e-04, outside every window of
the target's slots 24113:15727-15741). So the row has the address-derived name
`rva003E17A0`, and both names stay in the file's header comment.
