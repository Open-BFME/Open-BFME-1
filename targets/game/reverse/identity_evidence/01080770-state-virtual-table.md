# State's 17-slot virtual table, and AIBusyState's

BFME 1 target evidence:
- The matched constructor 0x000A19E0 installs the table at 0x01080770, which
  `dir32_addresses.csv` records as `??_7State@@6B@`. It has 17 slots. Slots 2, 3 and 6
  are `__purecall`; slot 0 is the matched `??_GState@@UAEPAXI@Z`.
- The matched constructor 0x00170FC0 passes the literal `AIBusyState` to State and
  installs the table at 0x01097AA0, which has 17 slots too. Ten of them hold State's
  own bodies through the same thunks.
- The bodies follow their constructor in slot order: 0x000A1A30 to 0x000A1AF0 for
  State, 0x00171000 to 0x00171050 for AIBusyState.
- `tools/ilt_oracle.py check` returns CONFIRMED (exact) for every name below marked
  "thunk table".

| slot | State | AIBusyState | name | basis |
|---|---|---|---|---|
| 0 | 0x000A1B00 | 0x0017F310 | deleting destructor | thunk table for `??_GAIBusyState@@UAEPAXI@Z` |
| 1 | 0x000A1AF0 | same | `LoadPostProcess` | thunk table |
| 2 | pure | 0x00171040 | `GetSnapshotName` | thunk table; returns the literal `AIBusyState` |
| 3 | pure | 0x00171050 | `DoXfer` | thunk table |
| 4 | 0x000A1A30 | 0x00171000 | `onEnter` | thunk table |
| 5 | 0x000A1A40 | 0x00171010 | `onExit` | thunk table |
| 6 | pure | 0x00171020 | `update` | thunk table |
| 7 | 0x000A1A50 | same | `isIdle` | thunk table |
| 8 | 0x000A1A60 | same | `isAttack` | thunk table |
| 9 | 0x000A1A70 | 0x00171030 | `isBusy` | thunk table; AIBusyState returns true |
| 10 | 0x000A1A80 | same | `isEntering` | thunk table |
| 11 | 0x000A1A90 | same | `isExiting` | thunk table |
| 12 to 16 | 0x000A1AA0 to 0x000A1AE0 | same | address-derived | meaning unproven |

`isEntering` and `isExiting` are not Zero Hour names. They were tried from a list of
guesses and rest on the thunk table alone (p_false 1.3e-04 and 2.0e-04). Zero Hour's
`isGuardIdle` is contradicted at slots 9 and 10.

Still open: the row at 0x0017F310 and the pin at 0x00002D60 spell AIBusyState's
destructor protected. It is public and compiler-generated. 0x0017F340 is a bare jump
to `~State`, and the thunk table confirms `??1AIBusyState@@UAE@XZ` and
`??_GAIBusyState@@UAEPAXI@Z` and contradicts the protected `MAE` spellings that the
ledger and pins carry.

Donor lead, not proof: BFME 2's `Common/StateMachine.h`
(`inputs/reference/open-bfme-2/Code/GameEngine/Include/`) declares the same slot
order, with slots 9 to 16 unnamed.

Two corrected rows were not plain placeholders:
- 0x00171040 was the generated alias `?dup_00171040@@YAXXZ`; it is
  `?GetSnapshotName@AIBusyState@@MAEPBDXZ`.
- `onEnter` and `update` of AIBusyState were rowed at 0x006CF680 as folded aliases of
  `Get_Sort_Level`. Retail does not fold; the table places them at 0x00171000 and
  0x00171020.

The five old names of slots 12 to 16 (`get` on `Rva000A1AA0False` and its
neighbours, `b_000a1ae0`) described the opcode, not a State member, so they give way
to address-derived State members.
