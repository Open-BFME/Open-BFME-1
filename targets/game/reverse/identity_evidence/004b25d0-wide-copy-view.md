# 0x004B25D0 wide copy-constructor view (2026-12-17)

`Rva004B25D0::method` (retail 0x004B25D0, 1365 B) calls the wide StringBase copy
constructor directly at retail 0x00888400 (`??0?$StringBase@G@@AAE@ABV0@@Z`,
thiscall, one stack argument; the returned `this` is ignored). That constructor
is private, and placement new would add an EH temporary. So the source calls it
through a one-word TU view, `WideCopy00888400`.

The banked attempt named that view method `construct` and bound it with
`/alternatename`. The landed source drops the alternatename. Instead, the
method is renamed `rva00888400` and pinned in symbols.csv as an
`abi-view=??0?$StringBase@G@@AAE@ABV0@@Z` row. pin_consistency only admits a
view that spells its address. `construct` was never an identity, only a
facade, so the address-derived name is the honest spelling of the same
binding.
