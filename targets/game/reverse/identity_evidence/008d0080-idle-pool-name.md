# 0x008D0080: the pool type behind `g_rva8CD130IdleHook`

The banked attempt `targets/game/reverse/attempts/0x008d0080.cpp` declares a
file-local `struct Pool` for the object behind the pointer at 0x01337810 and calls
the variable `g_rva8CD130IdleHook`. The type is part of the variable's mangled
name, and no ledger row has it with `Pool`. The ledger has
`?g_rva8CD130IdleHook@@3PAURva00899560Pool@@A,0x01337810` (`symbols.csv` and
`dir32_addresses.csv`), so the landed file uses `Rva00899560Pool`. The layout is
the same in both files: capacity at +0, count at +4, items at +8.
