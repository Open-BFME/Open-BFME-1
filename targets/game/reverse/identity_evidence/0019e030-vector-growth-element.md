# 0x0019E030 and 0x0019E270: growth and push_back of one vector

Facts from BFME 1 retail:

- 0x0019E270 (62 B, `ret 4` on both paths) is a vector push_back: it copies one
  element through ILT 0x0001124d and advances finish by 0xc, or calls ILT
  0x00017ea9, which jumps to 0x0019E030.
- 0x0019E030 (284 B, `ret 14h`) is that vector's `_M_insert_overflow`: the same
  stride and the same element copy.

So one element type covers both. Retail does not name it, and the bodies'
former spelling, `Gen_t_0019e270_p12cd`, is a generator's placeholder that a frozen
`game/gen_small` unit also instantiates with a non-retail growth body. The
address-derived `Rva0019E270Element` replaces it here and claims no EA name.
