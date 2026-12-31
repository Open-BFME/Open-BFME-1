# Apt string placement and cleanup ownership

WorldBuilder names `Libraries/Source/Apt/string/EAString.cpp`. Direct
`wb1` file records for retail RVAs 0089E2B0 and 0089F730 establish
two EAStringC members in that directory. The same file appears on Find
(0089E1F0), ChangeBuffer (0089E570) and formatted assignment (0089EDF0).
The class's remaining fragments in `EA/Apt/AptString` have this one
other home. The Find overloads share the same buffer access, and the
formatted append and assignment helpers both inline the buffer change.
Each fragment keeps its compiler flags and basename.

The reserve-constructor file also owns the free prefix concatenation
function at 0089EB30. It calls the reserve constructor at 0089DFD0 and
returns an EAStringC by value. Its cleanup is byte-identical to two
others. Run `tools/eh_info.py` on each parent and compare the state-zero
entry with `tools/eh_state_pins.py --source` on the rebuilt file.
All addresses below are BFME 1 RVAs.

| Parent | Handler | FuncInfo | Cleanup | Object label |
|---|---|---|---|---|
| 0089E0C0 | 00C57A49 | 00E46E18 | 00C57A30 | $L468 |
| 0089E930 | 00C57A99 | 00E46E60 | 00C57A80 | $L505 |
| 0089EB30 | 00C57AE9 | 00E46EA8 | 00C57AD0 | $L536 |

The previous parent record for 00C57AD0 repeated 0089E930. Its unwind
map points to 00C57A80. The separate handler and map for 0089EB30
establish the corrected parent independently of compiler label numbering.

BFME2-Rebuild `d4b755ce` places both Find overloads, Left, Mid, case
conversion and trim in `src/Code/Libraries/Source/Apt/string/EAString.cpp`.
Open-BFME-2 `e2e99959` retains both directory layouts. BFME 1's direct
paths and ownership evidence determine the destination.
