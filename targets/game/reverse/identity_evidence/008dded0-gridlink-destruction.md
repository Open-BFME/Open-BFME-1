# GridLink destruction at RVA 0x008DDED0

The deleting destructor `??_GGridLinkClass@@UAEPAXI@Z` replaces
`?bfmeDelTRB@BfmeThingTRB@@QAEPAXE@Z` at 0x008DDED0 (36 bytes).
The latter was a manual rendering of the compiler-generated wrapper.

## BFME 1 evidence

The 33-byte constructor at 0x008DD870 installs the table at VA 0x0113780C,
stores the system pointer at +4, sets the grid address at +8 to -1 and
clears the two links at +12 and +16. The table points to 0x008DDED0.
The wrapper calls 0x008DD8A0, tests bit 0 of the flags, and conditionally
passes the object to the verified GridLink pool free at 0x008DDA50 with
ECX set to the allocator at VA 0x0133D1AC. It returns the original receiver
and pops one argument. Both the pool and its free specialization are
already used by gridcull.cpp.

The seven-byte `??1GridLinkClass@@UAE@XZ` at 0x008DD8A0 restores the base
table at VA 0x01137808. The adjacent tables distinguish the two classes.
The base table points to `??_GCullLinkClass@@UAEPAXI@Z` at 0x008DCCB0
which uses global delete at 0x00881EB0. The base destructor at 0x008DCC90
stores the same table as the derived destructor. Their identical bytes
alone cannot distinguish their addresses. The derived deleting wrapper's
direct call to 0x008DD8A0 does.

## Reference check

Open BFME 2 e2e99959 `Code/Libraries/Source/WWVegas/WWMath/gridcull.cpp`
and Zero Hour `GeneralsMD/Code/Libraries/Source/WWVegas/WWMath/gridcull.cpp`
both define an empty GridLinkClass destructor after the constructor.
The existing BFME 1 declarations and pool specialization reproduce the
four bodies directly. No donor addresses or class layouts were imported.
