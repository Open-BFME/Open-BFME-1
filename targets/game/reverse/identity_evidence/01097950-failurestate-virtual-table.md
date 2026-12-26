# FailureState's virtual table

BFME 1 target evidence:
- The matched constructor 0x00170E10 passes the literal `FailureState` to State and
  installs the table at 0x01097950. It has State's 17 slots; see
  `01080770-state-virtual-table.md` for the base.
- Slots 5 and 7 to 16 hold State's own bodies through the same thunks.
- `tools/ilt_oracle.py check` returns CONFIRMED (exact) for every name below.

| slot | body | name |
|---|---|---|
| 1 | 0x00170E70 | `?LoadPostProcess@FailureState@@MAEXXZ` |
| 2 | 0x00170E80 | `?GetSnapshotName@FailureState@@MAEPBDXZ`, returns the literal `FailureState` |
| 3 | 0x00170E90 | `?DoXfer@FailureState@@MAEXAAVXfer@@@Z` |
| 4 | 0x00170E50 | `?onEnter@FailureState@@UAE?AW4StateReturnType@@XZ` |
| 6 | 0x00170E60 | `?update@FailureState@@UAE?AW4StateReturnType@@XZ` |

`onEnter` and `update` return STATE_FAILURE (-2), as Zero Hour's FailureState does.
0x00170E60 was the generated alias `?dup_00170e60@@YAXXZ`.
