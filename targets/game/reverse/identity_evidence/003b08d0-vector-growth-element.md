# 0x003B08D0 and 0x003B11E0: growth and push_back of one vector

Facts from BFME 1 retail:

- 0x003B11E0 (62 B, `ret 4` on both paths) is a vector push_back: it copies one
  element through ILT 0x0000f9a2 and advances finish by 0x20, or calls ILT
  0x0002cce1, which jumps to 0x003B08D0.
- 0x003B08D0 (270 B, `ret 14h`) is that vector's `_M_insert_overflow`: the same
  stride and the same element copy.

So one element type covers both. Retail does not name it, and the bodies'
former spelling, `Gen_t_003b11e0_p32cd`, is a generator's placeholder that a frozen
`game/gen_small` unit also instantiates with a non-retail growth body. The
address-derived `Rva003B11E0Element` replaces it here and claims no EA name.
