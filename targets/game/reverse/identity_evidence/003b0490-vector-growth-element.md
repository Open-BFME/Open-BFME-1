# 0x003B0490 and 0x003B10F0: growth and push_back of one vector

Facts from BFME 1 retail:

- 0x003B10F0 (62 B, `ret 4` on both paths) is a vector push_back: it copies one
  element through ILT 0x0003ca24 and advances finish by 0x20, or calls ILT
  0x0001e54c, which jumps to 0x003B0490.
- 0x003B0490 (270 B, `ret 14h`) is that vector's `_M_insert_overflow`: the same
  stride and the same element copy.

So one element type covers both. Retail does not name it, and the bodies'
former spelling, `Gen_t_003b10f0_p32cd`, is a generator's placeholder that a frozen
`game/gen_small` unit also instantiates with a non-retail growth body. The
address-derived `Rva003B10F0Element` replaces it here and claims no EA name.
