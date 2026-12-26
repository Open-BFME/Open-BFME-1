# 0x001D8410 and 0x001DA8B0: growth and push_back of one vector

Facts from BFME 1 retail:

- 0x001DA8B0 (62 B, `ret 4` on both paths) is a vector push_back: it copies one
  element through ILT 0x0002a374 and advances finish by 0xc, or calls ILT
  0x00008a58, which jumps to 0x001D8410.
- 0x001D8410 (284 B, `ret 14h`) is that vector's `_M_insert_overflow`: the same
  stride and the same element copy.

So one element type covers both. Retail does not name it, and the bodies'
former spelling, `Gen_t_001da8b0_p12cd`, is a generator's placeholder that a frozen
`game/gen_small` unit also instantiates with a non-retail growth body. The
address-derived `Rva001DA8B0Element` replaces it here and claims no EA name.
