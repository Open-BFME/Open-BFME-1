# ContinueState's virtual table

BFME 1 target evidence:
- The matched constructor 0x00170EA0 passes the literal `ContinueState` to State and
  installs the table at 0x010979B8. It has State's 17 slots; see
  `01080770-state-virtual-table.md` for the base.
- Slots 5 and 7 to 16 hold State's own bodies through the same thunks.
- `tools/ilt_oracle.py check` returns CONFIRMED (exact) for every name below.

| slot | body | name |
|---|---|---|
| 1 | 0x00170F00 | `?LoadPostProcess@ContinueState@@MAEXXZ` |
| 2 | 0x00170F10 | `?GetSnapshotName@ContinueState@@MAEPBDXZ`, returns the literal `ContinueState` |
| 3 | 0x00170F20 | `?DoXfer@ContinueState@@MAEXAAVXfer@@@Z` |
| 4 | 0x00170EE0 | `?onEnter@ContinueState@@UAE?AW4StateReturnType@@XZ` |
| 6 | 0x00170EF0 | `?update@ContinueState@@UAE?AW4StateReturnType@@XZ` |

`onEnter` and `update` were also rowed at 0x006CF680 as folded aliases of
`Get_Sort_Level`. Retail does not fold; the table places them here.

Still open: the row at 0x0017F290 and the pin at 0x000161D0 spell the destructor
protected (`MAE`). The thunk table confirms the public, compiler-generated spelling.
