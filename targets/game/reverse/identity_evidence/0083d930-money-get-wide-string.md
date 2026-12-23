# money_get<wchar_t>::do_get(wstring&) at RVA 0x0083D930

STLport 4.5.3 `money_get<wchar_t, istreambuf_iterator<wchar_t> >::do_get(..., string_type &)`, in
`game/Libraries/Source/WWVegas/WWLib/stlport_money_get_wide_string.cpp`, 2792 bytes, byte-exact from the unedited
vendored template in `inputs/vendor/stlport/stl/_monetary.c`. It is the wide twin of `0x0083CB60`
(`0083cb60-money-get-string.md`).

## Identity

- The landed wide `do_get(long double &)` at `0x00839410` reads its digits through this virtual slot.
- It calls the landed wide `equal`, `_M_getc`, `sbumpc`, `mismatch` and `__get_monetary_value`.

## Extent

`0x0083D930..0x0083E418`: code to the last `ret 24h`, then the five-entry switch table of the format loop. `int3` follows.

## Callees named by this body

The same 27-byte `moneypunct` accessors as in the narrow twin, named by the template, the vtable slot and the `intl`
branch:

| Slot | Member | `moneypunct<wchar_t, true>` | `moneypunct<wchar_t, false>` |
|---|---|---|---|
| `+0x0C` | `grouping` | `0x0083A340` | `0x0083A3C0` |
| `+0x10` | `curr_symbol` | `0x0083A360` | `0x0083A3E0` |
| `+0x14` | `positive_sign` | `0x0083A380` | `0x0083A400` |
| `+0x18` | `negative_sign` | `0x0083A3A0` | `0x0083A420` |

pin-identity-override: ?grouping@?$moneypunct@G$00@_STL@@QBE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@XZ 0x0083A340 caller=0x0083D930 named by the vendored template at this call
pin-identity-override: ?curr_symbol@?$moneypunct@G$00@_STL@@QBE?AV?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@2@XZ 0x0083A360 caller=0x0083D930 named by the vendored template at this call
pin-identity-override: ?positive_sign@?$moneypunct@G$00@_STL@@QBE?AV?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@2@XZ 0x0083A380 caller=0x0083D930 named by the vendored template at this call
pin-identity-override: ?negative_sign@?$moneypunct@G$00@_STL@@QBE?AV?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@2@XZ 0x0083A3A0 caller=0x0083D930 named by the vendored template at this call
pin-identity-override: ?grouping@?$moneypunct@G$0A@@_STL@@QBE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@XZ 0x0083A3C0 caller=0x0083D930 named by the vendored template at this call
pin-identity-override: ?curr_symbol@?$moneypunct@G$0A@@_STL@@QBE?AV?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@2@XZ 0x0083A3E0 caller=0x0083D930 named by the vendored template at this call
pin-identity-override: ?positive_sign@?$moneypunct@G$0A@@_STL@@QBE?AV?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@2@XZ 0x0083A400 caller=0x0083D930 named by the vendored template at this call
pin-identity-override: ?negative_sign@?$moneypunct@G$0A@@_STL@@QBE?AV?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@2@XZ 0x0083A420 caller=0x0083D930 named by the vendored template at this call
