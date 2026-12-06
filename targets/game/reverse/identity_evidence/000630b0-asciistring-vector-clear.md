# 0x000630B0 is vector<AsciiString>::_M_clear, not a gen-4-byte-element clear

Retail evidence, re-derived from
`inputs/baselines/bfme1/retail-1.03-unpacked/files/lotrbfme.exe` (RVA = VA - 0x400000).
Exact bytes: `python3 tools/dis_retail.py 0x000630B0 81`.

## The three fingerprints of the element type

1. **Destructor.** The clear loop at +0x12 calls
   `0x0040D828 ??1BFMERetailAsciiString@@QAE@XZ` directly. Nothing else in the body can
   identify the element; the destructor's mangled name does, and it is the WWLib
   `AsciiString` destructor this project already rows.
2. **Stride.** `add esi, 4` at +0x17 — the element is 4 bytes, which both an
   `AsciiString` (a single pointer) and the generator's `p4cd` placeholder satisfy.
3. **Deallocation split.** `_M_deallocate` is inlined: the byte count
   `(_M_end_of_storage - _M_start) * 4` is compared with `0x80`, `jbe` to
   `_STL::__node_alloc<true,0>::_M_deallocate` (0x00C2E5F0) and otherwise
   `operator delete` (0x00C81EB0). That is exactly the small/large allocator split the
   matched `_M_allocate_and_copy` siblings use, so the row is a `_STL::vector` member.

## The name

The body's shape is STLport's `vector<T,A>::_M_clear`:

```cpp
void _M_clear() { _Destroy(_M_start, _M_finish); _M_deallocate(_M_start, _M_end_of_storage - _M_start); }
```

with `_Destroy` inlined as the destructor loop, so the only name the image can give it is
`?_M_clear@?$vector@VAsciiString@@V?$allocator@VAsciiString@@@_STL@@@_STL@@IAEXXZ`. The
element is supplied by the destructor in (1), not by the generator's `Gen_t_..._p4cd`
placeholder, which names a 4-byte element it never identified.

## Corroboration from the caller, and the second candidate

`0x000DE2C0` is the canonical `vector<AsciiString>::operator=` (its inlined AsciiString
and vector assignments, its `_M_clear` at +0x3A and its `_Destroy` at +0x78). Its
`_M_clear` call is `e8 .. .. .. ..` to ILT `0x0003588C`, which is `jmp 0x000630B0`.

The existing `symbols.csv` candidate that maps this name to `0x0001C9B8` reaches
`0x007578F0` instead, and that body's element destructor is
`?j_00030652 -> 0x0045CC00 ??1BfmeHandleCX@@QAE@XZ`: a **different** 4-byte class. The
two bodies are otherwise instruction-identical (same prologue, same loop, same split),
which is why they were confused. `callers_of.py` finds no named caller at either ILT.

So: 0x000630B0 owns the AsciiString spelling; 0x007578F0 belongs to a
`BfmeHandleCX`-element vector clear and must not carry the AsciiString name.

## Body

`game/GameEngine/Source/Common/Containers/AsciiStringVectorClearBody.cpp` reproduces the
81 bytes exactly (`tools/probe.py ... 0x000630B0` reports `EXACT (modulo relocation
slots)`); the anchor `out = in` instantiation is the same device the matched
`ParticleSysBoneInfoVectorClearBody.cpp` uses.

## Exact ledger names

Retired (generator placeholder, `gen-tgrid` row in `game/gen_small/tgrid_100.cpp`):

```
?_M_clear@?$vector@UGen_t_000630b0_p4cd@@V?$allocator@UGen_t_000630b0_p4cd@@@_STL@@@_STL@@IAEXXZ
```

Claimed:

```
?_M_clear@?$vector@VAsciiString@@V?$allocator@VAsciiString@@@_STL@@@_STL@@IAEXXZ
```

## Attempted landing, and the row that refuses it

`AsciiStringVectorClearBody.cpp` (an `out = in` anchor beside the WWLib
`ascii_string.h` and `<vector>`, the same device as the matched
`ParticleSysBoneInfoVectorClearBody.cpp`) reproduced the 81 bytes: `probe.py`
printed `EXACT (modulo relocation slots)` and `add_match.py --replace-rva
0x000630B0` verified it and wrote the row.

It could not be committed. With the row in `functions.csv` the name has two
resolver candidates and `pin_consistency --delta` refuses the divergence; with the
stale `0x0001C9B8` pin also removed, the commit's byte-verify finds the other end:

```
?_M_clear@?$vector@VAsciiString...: retail calls 0x0001C9B8 -> body 0x007578F0
```

so a *second, already matched* row really does call this same mangled name and
really does land on the `BfmeHandleCX`-element body at 0x007578F0 (its third
argument count and size show in the diff: `ret 0x14`). One of the two rows is
therefore mis-identified — the one whose source clears a vector of something other
than `AsciiString` — and it has to be found and fixed before either body can take
the name.

Both attempts were reverted: ledger, `symbols.csv` and `game/` are unchanged in
this checkout, and `check_csv.py` and `pin_consistency --check` are green.
The identity result itself (which body is which) stands and is what the next
agent needs; the landing is blocked on the other row, not on code.
