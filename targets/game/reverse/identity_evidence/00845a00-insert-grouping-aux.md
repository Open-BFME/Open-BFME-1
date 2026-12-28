# 0x00845A00 / 0x00845AA0: STLport's `__insert_grouping_aux`

The ledger had the two bodies under the name of the function in front of them.

STLport's `src/num_put.cpp` holds a template and two forwarders:

- `__insert_grouping_aux<Char>(first, last, grouping, separator, Plus, Minus, basechars)`
- `__insert_grouping(char *, ...)` and `__insert_grouping(wchar_t *, ...)`, each a
  single `return __insert_grouping_aux(...)`.

Retail has exactly that shape:

| RVA | Size | Bytes | Name |
| --- | --- | --- | --- |
| 0x00845A00 | 155 | the grouping loop, `char` | `__insert_grouping_aux<char>` |
| 0x00845AA0 | 177 | the grouping loop, `wchar_t` | `__insert_grouping_aux<wchar_t>` |
| 0x00845BC0 | 5 | `E9 3B FE FF FF`, jumps to 0x00845A00 | `__insert_grouping(char *, ...)` |
| 0x00845BD0 | 5 | `E9 CB FE FF FF`, jumps to 0x00845AA0 | `__insert_grouping(wchar_t *, ...)` |

The callers agree. `money_put` (0x008379C0, 0x00839850), `__put_float`
(0x0083B830, 0x0083C210) and `__put_integer` (0x00835230, 0x00835AF0) call
`__insert_grouping` in STLport's source, and their retail calls go to 0x00845BC0
and 0x00845BD0. No matched body calls 0x00845A00 or 0x00845AA0 directly.

Compiling the template and the forwarders together gives all four bodies.
