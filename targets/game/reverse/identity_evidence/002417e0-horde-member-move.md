# 0x002417E0, member move of HordeContain

The body passes the HordeContain.cpp source path with lines 2021 and 2025 to
Pathfinder::updateGoal, so it belongs to that module. The method name is not
known: the class and the method keep the address.

The banked attempt `attempts/0x002417e0.cpp` was a scratch draft. It named
layout helpers only (`raw` for a union member, `slot000` for a virtual slot,
`pad1BC` for padding). The landed file still has all three of them. The name
check pairs the draft's tokens by position with unrelated ones:

- `raw` with `j_000131a6`, the ILT thunk of 0x001B49C0.
- `slot000` with `rva002417E0`, the new method.
- `pad1BC` with `m_unmodelled_18`, padding of the member record.

None of them is a rename.
