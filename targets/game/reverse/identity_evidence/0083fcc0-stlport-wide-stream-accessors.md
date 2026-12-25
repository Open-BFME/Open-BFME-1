# STLport wide stream accessors, 0x0083E940..0x0084A450

Fifteen getters of the form `mov eax,[ecx+N] / ret`, 3 or 4 bytes each. Address
names for them were withdrawn (`deleted_rows.csv`, "the library identity may be
recoverable"), except for 0x0083E970, which has no withdrawn name. This note
recovers the identities.

## Boundary

Each body starts on a 16-byte boundary behind int3 padding or behind the padding
of the previous row, and ends at its own `ret`, followed by int3. The exception
is the start of 0x0083E970: `fill(c)` ends with `ret 4` at 0x0083E96D..0x0083E96F,
so `exceptions` follows it with no int3 between.

## Identity, from BFME 1 retail bytes

Retail keeps the inline members of one class in the order the class declares
them. In each run below, rows that were already matched under their STLport names
or by their shape sit on both sides of the new ones. Offsets come from the
retail instructions; the declaration order from `inputs/vendor/stlport/stl/`.

`basic_streambuf<wchar_t>` (`_streambuf.h`): vptr at +0, `_M_gbegin` +4,
`_M_gnext` +8, `_M_gend` +0xC, `_M_pbegin` +0x10, `_M_pnext` +0x14, `_M_pend` +0x18.

| Address | Reads | Declared member |
|---|---|---|
| 0x0083FCC0 | +4 | `eback` |
| 0x0083FCD0 | +8 | `gptr` |
| 0x0083FCE0 | +0xC | `egptr` |
| 0x0083FCF0 | +8 += 2n | `gbump` (matched, address name) |
| 0x0083FD00 | | `setg` (matched) |
| 0x0083FD20 | +4 | `_M_eback` |
| 0x0083FD30 | +8 | `_M_gptr` |
| 0x0083FD40 | +0xC | `_M_egptr` |
| 0x0083FD50 | +8 += 2n | `_M_gbump` (matched, address name) |
| 0x0083FD60 | | `_M_setg` (matched, address name) |
| 0x0083FD80 | +0x10 | `pbase` |
| 0x0083FD90 | +0x14 | `pptr` |
| 0x0083FDA0 | +0x18 | `epptr` |
| 0x0083FDB0 | | `pbump` (matched) |
| 0x0083FDC0 | | `setp` (matched) |

The two bump bodies scale by 2, so the character type is `wchar_t`. The `char`
specialization reads through `FILE *` and has different bytes.

`basic_ios<wchar_t>` (`_ios.h`): `tie` (+0x5C, 0x0083E920), `tie(p)`
(0x0083E930), `rdbuf` (+0x58, **0x0083E940**), `fill` (16-bit load at +0x54,
0x0083E950), `fill(c)` (0x0083E960, matched), `exceptions` (+0x14,
**0x0083E970**). The 16-bit fill pair fixes the character type.

`_Filebuf_base` (`_fstream.h`): `_M_in_binary_mode` (0x00849DD0, matched),
`__page_size` (0x00849DE0, matched), `__o_mode` (+8, **0x00849DF0**),
`__regular_file` (0x00849E00, matched), `__get_fd` (+0, **0x00849E10**).
0x00849DD0 tests the same +8 word for `ios_base::binary`.

`basic_filebuf<char>`: `open(name, mode, protection)` (0x0084A420, matched), then
`fd` (**0x0084A450**), +0x54. The wide class keeps `_M_base` elsewhere, and its
`fd` compiles to a load from +0x24.

`ios_base` (`_ios_base.h`): `setf(flag, mask)` (0x008452C0, matched), then
`precision` (**0x008452E0**), +0x18. `_M_width` is at +0x1C and
`_M_exception_mask` at +0x14.

## Not claimed

0x00831F40, 0x008452F0, 0x00845300, 0x00845430, 0x00845440, 0x00848350,
0x00848360, 0x00849AE0 and 0x0084A6A0 stay open: the bytes and the neighbours do
not separate the narrow from the wide instantiation, or one member from another.
