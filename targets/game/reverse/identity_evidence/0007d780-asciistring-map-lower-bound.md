# `0x0007D780`: `_M_lower_bound` of `map<AsciiString, AsciiString>`

The matched `map<AsciiString, AsciiString>::operator[]` at `0x0007DF70` makes three calls.
The first goes to ILT `0x0002D029`, which jumps to `0x0007D780`. `operator[]` starts with
`lower_bound(key)`, so that body is `_M_lower_bound` of the same tree.

The row named it after an address-derived value type, `Rva0007D780Value`, which was built
only to reach the body. `AsciiStringMapMetaDataMapOperatorThunk.cpp`, which owns
`0x0007DF70`, emits the real instantiation: 145 bytes, no byte different from retail.

`_M_upper_bound` at `0x0007D840` keeps its address-derived name. This evidence does not
cover it.
