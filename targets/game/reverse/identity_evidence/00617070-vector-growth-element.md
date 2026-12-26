# 0x00617070 and 0x00617D60: growth and push_back of one vector

Facts from BFME 1 retail:

- 0x00617D60 (62 B, `ret 4` on both paths) is a vector push_back: it copies one
  element through ILT 0x0004a296 and advances finish by 0x10, or calls ILT
  0x00039e64, which jumps to 0x00617070.
- 0x00617070 (270 B, `ret 14h`) is that vector's `_M_insert_overflow`: the same
  stride and the same element copy.

So one element type covers both. Retail does not name it, and the bodies'
former spelling, `Gen_t_00617d60_p16cd`, is a generator's placeholder that a frozen
`game/gen_small` unit also instantiates with a non-retail growth body. The
address-derived `Rva00617D60Element` replaces it here and claims no EA name.
