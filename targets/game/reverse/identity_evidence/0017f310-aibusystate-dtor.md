# AIBusyState's destructor is public and compiler-generated

| address | was | now |
|---|---|---|
| 0x0017F310 | row `??_GAIBusyState@@MAEPAXI@Z` | row `??_GAIBusyState@@UAEPAXI@Z` |
| 0x00002D60, thunk to 0x0017F340 | pin `??1AIBusyState@@MAE@XZ` | pin `??1AIBusyState@@UAE@XZ` |

BFME 1 target evidence:
- 0x0017F310 is slot 0 of AIBusyState's table 0x01097AA0, which the matched constructor
  0x00170FC0 installs. It calls 0x0017F340 through ILT 0x00002D60.
- 0x0017F340 is a bare jump to `~State` through ILT 0x00016725. The compiler emits that
  for a class with no declared destructor; a declared one would restore the table first.
- `tools/ilt_oracle.py check` returns CONFIRMED (exact) for both public names and
  CONTRADICTED for both protected ones.

The 5-byte row at 0x0017F340 is still the generated thunk `?j_0017f340@@YAXXZ`. No
caller reaches the address directly, so it can be renamed only once the old pin is
gone from the base.

pin-identity-override: ??1AIBusyState@@UAE@XZ 0x00002D60 caller=0x0017F310 the deleting destructor calls its complete destructor through this ILT thunk
