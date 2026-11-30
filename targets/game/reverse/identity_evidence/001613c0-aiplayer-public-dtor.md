# AIPlayer: the destructor is public, not protected

`tools/ilt_oracle.py check` at the two bodies (retail links `/INCREMENTAL`, so
each external function's 5-byte jump thunk fixes the hash bucket of its
decorated name):

| name | address | verdict |
| --- | --- | --- |
| `??1AIPlayer@@UAE@XZ` | 0x001613C0 | CONFIRMED, p=7.18e-04 |
| `??1AIPlayer@@MAE@XZ` | 0x001613C0 | CONTRADICTED |
| `??_GAIPlayer@@UAEPAXI@Z` | 0x00161DF0 | CONFIRMED, p=3.52e-03 |
| `??_GAIPlayer@@MAEPAXI@Z` | 0x00161DF0 | CONTRADICTED |

Two TU-local class views declared the destructor `protected:`, which made every
unit that deletes an `AIPlayer` emit an `unresolved ??1AIPlayer@@MAE@XZ` call for
a destructor that only exists in the public spelling. Both views now declare it
public — in `AIPlayerQueueTeardown.cpp` the destructor moves into the existing
`public:` block so `clearTeamsInQueue` (whose own mangled name encodes
*protected*) keeps its access — and both rows plus the one pin
(`0x00046CDB`, renamed in place) follow.

The wrapper's call to the complete destructor is pinned additively at the ILT
target retail's own bytes name (`tools/unresolved_pins.py --apply`).

Expected false fits among the two CONFIRMED fits: 4.2e-03.
