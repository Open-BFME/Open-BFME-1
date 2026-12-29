# Two container families filed under address-derived types

## Pointer set of the asset list: `0x0013F760`, `0x0013FA60`

The matched `set<Rva001408C0Target *>::insert` at `0x001408C0` calls ILT `0x00030413`,
which jumps to the tree's `insert_unique` at `0x0013FA60`. That body calls ILT
`0x00048478`, which jumps to `_M_insert` at `0x0013F760`. So all three are members of one
instantiation. The two inner rows named their element `Rva0013FA60Target` instead of the
caller's `Rva001408C0Target`, which left the caller's own instantiation with no retail
address. `AssetManagerImpl_UpdateActiveAssets.cpp` and `ParticleConstructor.cpp` emit
both bodies, 145 and 179 bytes, equal to retail outside relocations.

## `map<unsigned, Image *>`: `0x005D2A30`, `0x005D2B10`, `0x005D2DF0`

`ImageCollection::addImage` (`0x005D3410`) calls ILT `0x0002A52C`, which jumps to
`operator[]` at `0x005D3380`. That calls the hinted `insert_unique` at `0x005D2DF0`
through ILT `0x0003E22A`. The hinted form calls the plain `insert_unique` at `0x005D2B10`
(ILT `0x00025AC7`, four sites) and `_M_insert` at `0x005D2A30` (ILT `0x0003A9E5`, nine
sites). `Image.cpp` emits all three, 592, 145 and 176 bytes, equal to retail outside
relocations. The old pins of the `Image *` names led to `0x005A4130` and `0x005A41E0`,
which belong to another tree: `Image.cpp`'s copies do not match there.

## Why the copies differed before

STLport wraps node construction in a try block unless `_STLP_NO_EXCEPTIONS` is set, and
then `_M_create_node` stays a call instead of being inlined. Units without the define
emitted a 153-byte `_M_insert`. Retail inlines it. With `/D_STLP_NO_EXCEPTIONS` every
matched body in these units is still byte-exact.
