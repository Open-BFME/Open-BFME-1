# TeamInQueue: the destructor is public, not protected

Two matched rows in `functions.csv` name `TeamInQueue`'s destructor with the
protected access digit:

| RVA | row name (before) | size |
| --- | --- | --- |
| 0x00160ED0 | `??1TeamInQueue@@MAE@XZ` | 112 B |
| 0x00161260 | `??_GTeamInQueue@@MAEPAXI@Z` | 30 B |

Retail links `/INCREMENTAL`, so every external function owns a 5-byte jump thunk
whose ILT slot fixes the linker hash bucket of its decorated name.
`tools/ilt_oracle.py check` (driven here by `build/squad11-mangle/chk.py`) is the
arbiter, measured at the two bodies:

| name | verdict |
| --- | --- |
| `??1TeamInQueue@@UAE@XZ` @0x00160ED0 | CONFIRMED, p=3.91e-04 |
| `??1TeamInQueue@@MAE@XZ` @0x00160ED0 | CONTRADICTED |
| `??_GTeamInQueue@@UAEPAXI@Z` @0x00161260 | CONFIRMED, p=3.13e-03 |
| `??_GTeamInQueue@@MAEPAXI@Z` @0x00161260 | CONTRADICTED |

The ILT slots agree: 0x0002C1B5 routes the complete destructor (the wrapper the
exact constructor 0x00161220 installs) and 0x000475AA routes slot zero of the
dedicated vtable 0x00C96940 to the 30-byte scalar wrapper.

## The repair

* The TU-local class view in `TeamInQueueDestructors.cpp` moves the destructor
  from `protected:` to `public:` — the only other members are the data fields,
  which no access label changes here (`m_workOrders`/`m_priorityBuild`/`m_team`
  stay public).
* Both rows renamed in place; both `symbols.csv` pins (0x0002C1B5, 0x000475AA)
  renamed with them, in place, through `tools/ilt_repair.py`'s own
  `rewrite_ledger(SYMBOLS, 'address', …)`.
* No code changes: the 112-byte and 30-byte bodies are unchanged.

Why the tool routes could not do it: `--kind tu-access` skips any class that
more than 12 files name (`TeamInQueue`: 19) and `--kind pin` only renames pins no
source mentions; `Identity-Override` needs a matched hand-written caller whose
object carries a rel32 naming the new spelling, which no caller TU can produce
while its class view still says protected.

Expected false fits among the two CONFIRMED fits: 3.5e-03.
