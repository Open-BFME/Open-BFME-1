# `0x00433CF0`, `0x00434540`: `std::find` over `BfmeItemKA *`

Retail reaches this body only through ILT `0x00030215`. That ILT has two callers: the
matched destructor at `0x00435780`, and the 30-byte body at `0x00434540`. The
destructor looks up its own object pointer in a vector of item pointers, so the element is
`BfmeItemKA *`. With that type, `GenDtor006952C0.cpp` emits this body and the destructor
equal to retail outside relocations (120 and 226 bytes).

The row was `?dup_00433cf0@@YAXXZ`, an alias of `Player.cpp`'s `ScienceType` search,
which has the same code. The `ScienceType` search is `0x000CB690`: the matched
`Player::hasScience` at `0x000CE340` calls it twice through ILT `0x0001C0DF`. The pin that
put the `ScienceType` name at ILT `0x00030215` was therefore wrong and is removed.
New name: `??$__find@PAPAVBfmeItemKA@@PAV1@@_STL@@YAPAPAVBfmeItemKA@@PAPAV1@0ABQAV1@ABUrandom_access_iterator_tag@0@@Z`.

`0x00434540` was a generated `uninitialized_copy` shim over 12-byte elements. It is the
`std::find` wrapper around the same search: `GenDtor006952C0.cpp` emits
`??$find@PAPAVBfmeItemKA@@PAV1@@_STL@@YAPAPAVBfmeItemKA@@PAPAV1@0ABQAV1@@Z`, 30 bytes,
equal to retail outside relocations, calling `__find` where retail does. A 120-byte
search loop is no `__uninitialized_copy`, so that pin on `0x00433CF0` is removed.

pin-identity-override: ??$__find@PAPAVBfmeItemKA@@PAV1@@_STL@@YAPAPAVBfmeItemKA@@PAPAV1@0ABQAV1@ABUrandom_access_iterator_tag@0@@Z 0x00433CF0 caller=0x00030215 the matched ILT thunk row in BfmeItemKAFindThunk00030215.cpp jumps to the body by this name; the destructor at 0x00435780 calls that thunk, and the displaced uninitialized_copy pin came from a generated shim whose body is std::find
