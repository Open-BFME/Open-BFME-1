# `0x00113AB0` is slot 1 of the ModuleData tables

Many module-data units declared a virtual `moduleDataAnchor` to give the class
a table, but nothing defined it. In retail, slot 1 of the tables checked holds
ILT `0x00027F5C`, which jumps to the one-byte return at `0x00113AB0`. Slot 2
returns the string `ModuleData`, so the base class owns both. Tables checked:
`0x010ADE98`, `0x0108EC78`, `0x010B8780`, `0x010B8FB0`, `0x010B42F0`,
`0x010B6DF8` and `0x010B4820`.

Retail does not name the method, and `tools/ilt_oracle.py` contradicts the
invented `moduleDataAnchor`. The body is therefore the address-derived
`ModuleData::Rva00113AB0Noop`, defined once.

Three allocator proxies, `0x008FEE70`, `0x009A3440` and `0x009ED490`, were rows
aliased to an unrelated symbol with the same bytes. Each stores its second
argument and returns `this`. They now have an own definition.

The constructor `0x00128D20` had two rows. `ilt_oracle` confirms
`SymbioticStructuresBodyModuleData` for it, for its deleting destructor
`0x00129530` and for the destructor `0x00129560`, and contradicts
`UpgradeModuleModuleData`. The second row and its unit are gone.
