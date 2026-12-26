# 0x003B0BA0 and 0x003B1280: growth and push_back of one vector

Facts from BFME 1 retail:

- 0x003B1280 (62 B, `ret 4` on both paths) is a vector push_back: it copies one
  element through ILT 0x00013b79 and advances finish by 0x10, or calls ILT
  0x0003c5e2, which jumps to 0x003B0BA0.
- 0x003B0BA0 (270 B, `ret 14h`) is that vector's `_M_insert_overflow`: the same
  stride and the same element copy.

So one element type covers both. Retail does not name it, and the bodies'
former spelling, `Gen_t_003b1280_p16cd`, is a generator's placeholder that a frozen
`game/gen_small` unit also instantiates with a non-retail growth body. The
address-derived `Rva003B1280Element` replaces it here and claims no EA name.
