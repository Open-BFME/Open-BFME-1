# 0x00745960 and 0x007463A0: vector<Rva00746420Record> growth and push_back

Facts from BFME 1 retail:

- `W3DViewScreenToTerrain.cpp` (matched) appends its 24-byte
  `Rva00746420Record` (ICoord2D, Coord3D, Bool) through ILT 0x00044495, which
  jumps to 0x007463A0.
- 0x007463A0..0x007463DD (62 B, `ret 4` on both paths) is a vector push_back
  with a 0x18-byte element. It copies in place through ILT 0x000349FF
  (0x007416E0) or calls ILT 0x00023399, which jumps to 0x00745960.
- 0x00745960 (338 B) is that vector's `_M_insert_overflow`: the same element
  stride and the same element copy at 0x007416E0.
- 0x007416E0 copies five dwords and one byte, the caller's record layout.

So both bodies belong to the vector the matched caller fills. The previous
names spelled the element `Gen_t_007463a0_p24cd`, a generator's placeholder
from `game/gen_small/tgrid_121.cpp`. That unit emits its own, non-retail
`_M_insert_overflow` under the placeholder name, and the link kept that copy.

Not established: the element's original EA type name. `Rva00746420Record`
stays an address-derived name.
