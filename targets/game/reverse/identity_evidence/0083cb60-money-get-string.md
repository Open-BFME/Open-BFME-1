# money_get<char>::do_get(string&) at RVA 0x0083CB60

STLport 4.5.3 `money_get<char, istreambuf_iterator<char> >::do_get(..., string_type &)`, in
`game/Libraries/Source/WWVegas/WWLib/stlport_money_get_string.cpp`, 2784 bytes, byte-exact from the unedited vendored
template in `inputs/vendor/stlport/stl/_monetary.c`.

## Identity

- The landed `do_get(long double &)` at `0x00837620` reads its digits through the sibling virtual slot of the narrow
  `money_get` vtable; this is that slot's body.
- It calls the landed narrow `equal`, `_M_getc`, `mismatch` and `__get_monetary_value`.

## Extent

`0x0083CB60..0x0083D640`: code to the last `ret 24h`, then the five-entry switch table that the `jmp` in the format loop
reads. The table ends where the landed `mismatch` starts.

## Callees named by this body

The vendored template calls eight `moneypunct` accessors. Each is a 27-byte forwarder that passes the hidden return
buffer to one vtable slot. The rows for those forwarders have address-derived names because no caller was known. The
template, the vtable slot each forwarder calls and the `intl` branch each call sits in fix the names:

| Slot | Member | `moneypunct<char, true>` | `moneypunct<char, false>` |
|---|---|---|---|
| `+0x0C` | `grouping` | `0x00838460` | `0x008384E0` |
| `+0x10` | `curr_symbol` | `0x00838480` | `0x00838500` |
| `+0x14` | `positive_sign` | `0x008384A0` | `0x00838520` |
| `+0x18` | `negative_sign` | `0x008384C0` | `0x00838540` |

`0x0082FE50` is `basic_string<char>::_M_insert_aux(char *, char)`: `insert(begin(), widen('-'))` calls it when the
position is not the end, and calls `push_back` otherwise.

pin-identity-override: ?grouping@?$moneypunct@D$00@_STL@@QBE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@XZ 0x00838460 caller=0x0083CB60 named by the vendored template at this call
pin-identity-override: ?curr_symbol@?$moneypunct@D$00@_STL@@QBE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@XZ 0x00838480 caller=0x0083CB60 named by the vendored template at this call
pin-identity-override: ?positive_sign@?$moneypunct@D$00@_STL@@QBE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@XZ 0x008384A0 caller=0x0083CB60 named by the vendored template at this call
pin-identity-override: ?negative_sign@?$moneypunct@D$00@_STL@@QBE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@XZ 0x008384C0 caller=0x0083CB60 named by the vendored template at this call
pin-identity-override: ?grouping@?$moneypunct@D$0A@@_STL@@QBE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@XZ 0x008384E0 caller=0x0083CB60 named by the vendored template at this call
pin-identity-override: ?curr_symbol@?$moneypunct@D$0A@@_STL@@QBE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@XZ 0x00838500 caller=0x0083CB60 named by the vendored template at this call
pin-identity-override: ?positive_sign@?$moneypunct@D$0A@@_STL@@QBE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@XZ 0x00838520 caller=0x0083CB60 named by the vendored template at this call
pin-identity-override: ?negative_sign@?$moneypunct@D$0A@@_STL@@QBE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@XZ 0x00838540 caller=0x0083CB60 named by the vendored template at this call
pin-identity-override: ?_M_insert_aux@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@AAEPADPADD@Z 0x0082FE50 caller=0x0083CB60 named by the vendored template at this call
