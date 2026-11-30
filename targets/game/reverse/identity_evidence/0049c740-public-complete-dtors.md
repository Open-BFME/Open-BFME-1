# Public complete destructors: CommandSet / Script / Squad

ILT oracle (`build/squad11-mangle/chk.py`, three-object ILT arbitration) resolves the access+virtual
prefix of all three complete-destructor rows. The `??_G` deleting-destructor wrappers at
0x0049C8D0 / 0x00355C60 / 0x000D4060 are unattributable under both the `M` and `U` spellings
(CONTRADICTED both ways, as expected for a shared wrapper slot) and are left untouched.

| RVA | size | old spelling | oracle | new spelling |
|---|---|---|---|---|
| 0x0049C740 | 101 | `??1CommandSet@@MAE@XZ` | CONTRADICTED p=5.22e-04 / `UAE` CONFIRMED p=5.22e-04 | `??1CommandSet@@UAE@XZ` |
| 0x00352C20 | 156 | `??1Script@@QAE@XZ` | CONTRADICTED p=1.96e-04 / `UAE` CONFIRMED p=1.96e-04 | `??1Script@@UAE@XZ` |
| 0x000D4090 | 156 | `??1Squad@@MAE@XZ` | CONTRADICTED p=1.96e-04 / `UAE` CONFIRMED p=1.96e-04 | **deferred** — see below |

`U` is attached to a *public virtual* member; `M` is protected virtual and `Q` public non-virtual, so
each row was mis-decorated. Retail reaches all three through their own vftable slot (dedicated vtables
0x010FB7C0, 0x00CE858C and the Squad vftable) which a complete destructor only occupies when virtual.

Fixes, all TU-local (no shared header edit):
- `CommandSetCompleteDestructor.cpp`: the destructor moves from the `protected:` block to the public one.
- `BfmeConv1653.cpp`: `Script`'s destructor becomes explicitly `virtual`; its base already carried a
  virtual slot, so this only makes the decoration match the ledger.

Pins renamed in place with `ilt_repair.rewrite_ledger(SYMBOLS,'address',...)`: 0x0000EA39 and
0x0003F94F. No pin existed for the Squad destructor spelling.

## Squad: oracle confirmed, landing deferred (shared header)

`??1Squad@@UAE@XZ` is CONFIRMED at 0x000D4090, but the rename cannot land from this lane.
`SquadDestructorThunk.cpp` is a TU-local class view and flips cleanly, yet `Player.cpp` includes the
real `GameLogic/Squad.h`, whose `Squad` destructor is protected, so its `??_GSquad@@MAEPAXI@Z` body
calls `??1Squad@@MAE@XZ`. Retail sends that call to 0x0000C257, and `tools/ilt_oracle.py` refuses to
name 0x0000C257 `??1Squad@@MAE@XZ` ("outside every window of the target's slots"), i.e. retail's
thunk at 0x0000C257 is the *public* spelling. The pin `tools/unresolved_pins.py` proposed for it was
therefore retracted. Next step is an owner of the shared header: make `Squad::~Squad` public in
`game/GameEngine/Source/GameLogic/Squad.h`, rename 0x000D4090 to `??1Squad@@UAE@XZ`, rename the
`Player.cpp` row to `??_GSquad@@UAEPAXI@Z` and pin `??1Squad@@UAE@XZ` 0x0000C257, then run the full
gate once (header edit). CommandSet and Script show the finished shape.
