# 0x006E6E50: empty body behind ILT 0x000243AC

The retail body is a 1-byte `ret`. It was a generator placeholder,
`?m@Gen_006e6e50@@QAEXXZ`; `m` is the generator's own spelling, not a name.
ILT 0x000243AC jumps to it, and matched `BfmeCell::rva001DE2A0` calls that
thunk caller-cleaned with (Coord3D pointer, float, int, 12-byte triple by
value). `?rva006E6E50@@YAXPBUCoord3D@@MHURva006E6E50Triple@@@Z` is the pin
already recorded for that call. It stays address-derived.
