# vector<void *>::operator[] is at 0x00066820 and 0x000668D0

| RVA | Size | Name | Retired name |
|---|---|---|---|
| 0x00066820 | 12 | `??A?$vector@PAXV?$allocator@PAX@_STL@@@_STL@@QBEABQAXI@Z` | `?dup_00066820@@YAXXZ` |
| 0x000668D0 | 12 | `??A?$vector@PAXV?$allocator@PAX@_STL@@@_STL@@QAEAAPAXI@Z` | `?dup_000668d0@@YAXXZ` |
| 0x0082B250 | 32 | `?dup_0082b250@@YAXXZ` | `??A?$vector@PAXV?$allocator@PAX@_STL@@@_STL@@QAEAAPAXI@Z` |
| 0x0082B270 | 32 | `?dup_0082b270@@YAXXZ` | `??A?$vector@PAXV?$allocator@PAX@_STL@@@_STL@@QBEABQAXI@Z` |

Established from BFME 1:

- Retail's thunk table (tools/ilt_oracle.py) confirms the const one at 0x00066820 and contradicts it at 87 of the other 88
  places that hold the same 12 bytes; 0x008FF3C0 has no thunk. It confirms the other one at 0x000668D0 and 0x00234360.
- 0x000668D0 and not 0x00234360: the class lies together. Of the `void *` members and helpers that DamageFX.cpp's and
  GameAudio.cpp's objects emit, more than 30 have a place between 0x000663B0 and 0x00067740 that their bytes fit and the
  table confirms, among them size, capacity, _M_set, _M_clear, swap, reserve, _M_fill_insert and the destructor.
- 241 objects emit the const one as these 12 bytes. Retail keeps one body per name, and the first object's.

Inferred: what 0x0082B250 and 0x0082B270 are. STLport's dll_main.cpp compiles to their bytes as the same two members
with `#pragma optimize("g",off)`, and its neighbours lie around them, so the bodies are that unit's. They have no thunk, and nothing
calls them. As one link keeps one body per name, they keep address-derived names, bound to the unit's symbols.

## Effect on linking

Commit 7ebae93e7 gave dll_main.cpp's bodies the two names. From then on the 12 bytes of every other object counted as
not retail's. The census of 2027-01-02 (ef434b24d4) has the two names at the top of its queue, with 188 files behind them.
With these rows, `link_check.py --census-only` on 8 of the files gives 7 that link, 0 -> 4,225 bytes; the eighth lacks a
name that a later commit introduced.
