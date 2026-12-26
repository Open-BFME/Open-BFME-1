# AIWaitState's virtual table

BFME 1 target evidence:
- The matched constructor 0x001711F0 passes the literal `AIWaitState` to State and
  installs the table at 0x01097CD8. It has State's 17 slots; see
  `01080770-state-virtual-table.md` for the base.
- Every slot but 0, 2, 3 and 6 holds State's own body through the same thunk.
- `tools/ilt_oracle.py check` returns CONFIRMED (exact) for every name below.

| slot | body | name |
|---|---|---|
| 0 | 0x0017FE60 | `??_GAIWaitState@@UAEPAXI@Z`; its complete destructor is 0x0017FE90 |
| 2 | 0x00171230 | `?GetSnapshotName@AIWaitState@@MAEPBDXZ`, returns the literal `AIWaitState` |
| 3 | 0x00171240 | `?DoXfer@AIWaitState@@MAEXAAVXfer@@@Z` |
| 6 | 0x0016C980 | `?update@AIWaitState@@UAE?AW4StateReturnType@@XZ` |

`update` was also rowed at 0x006CF680 as a folded alias of `Get_Sort_Level`. Retail
does not fold. The body stands apart from the constructor's inline group, which fits
the out-of-line definition in AIStates.cpp.

0x0017FE90 is a bare jump to `~State`, the shape of an undeclared destructor.
