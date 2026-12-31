# STLport 4.6 src/dll_main.cpp: bodies of the unit filed under other names

## Facts from BFME 1 retail

- Compiled with BFME 1's VC7.1 from the unmodified STLport 4.6 `src/dll_main.cpp` (flags on the
  file's `// cl:` line), each function below places in retail with its relocation sites
  masked (`tools/place_bodies.py`): at one address, or, for instantiations that differ only
  in relocation targets, at one of a small set of sibling addresses that the
  object's emission order and the relocation targets then tell apart. A body too short
  to place alone is assigned by its emission position between verified neighbours.
- Each address lies inside the run 0x0082AD50 .. 0x00831F00 that the unit's own non-inline
  functions occupy, at the position the compiled object emits it relative to its
  neighbours.
- The scoped build (`tools/build.py` on the source) verifies the bytes and every relocation
  target of each body at its address.

## Corrections

| Address | Size | Retired name | STLport name |
|---|---|---|---|
| 0x000607E0 | 5 | `?d_000607e0@@YAXXZ` | `??2@YAPAXIPAX@Z` |
| 0x00060800 | 5 | `?j_00060800@@YAXXZ` | `?__stl_new@_STL@@YAPAXI@Z` |
| 0x00060810 | 5 | `?j_00060810@@YAXXZ` | `?__stl_delete@_STL@@YAXPAX@Z` |
| 0x000A30C0 | 1 | `?m@Gen_000a30c0@@QAEXXZ` | `?_Destroy@_STL@@YAXPAD0@Z` |
| 0x000A3100 | 41 | `Gen_f265_b7a8aa_000a3100` | `?uninitialized_copy@_STL@@YAPADPBD0PAD@Z` |
| 0x0082BBF0 | 54 | `?bfmeMakePV@@YAXI@Z` | `??$_Construct@D@_STL@@YAXPAD@Z` |
| 0x0082BC70 | 58 | `?bfmeMakeQA@@YAXIPBD@Z` | `??$_Construct@DD@_STL@@YAXPADABD@Z` |
| 0x0082BCB0 | 97 | `?bfmeFillQL@@YAPAPAHPAPAH00@Z` | `??$__uninitialized_copy@PAPAXPAPAX@_STL@@YAPAPAXPAPAX00ABU__false_type@0@@Z` |
| 0x0082BD20 | 95 | `?bfmeFillQT@@YAPAPAHPAPAHI0@Z` | `??$__uninitialized_fill_n@PAPAXIPAX@_STL@@YAPAPAXPAPAXIABQAXABU__false_type@0@@Z` |
| 0x0082C230 | 59 | `?bfmeMakeQB@BfmeThingQB@@QAEXIPAX@Z` | `?_M_construct_null_aux@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@AAEXPADABU__false_type@2@@Z` |
| 0x0082C530 | 63 | `?bfmeMakeQF@BfmeThingQF@@QAEXIPBD@Z` | `?construct@?$allocator@D@_STL@@QAEXPADABD@Z` |
| 0x0082C5B0 | 63 | `?bfmeMakeQG@BfmeThingQG@@QAEXIPBH@Z` | `?construct@?$allocator@PAX@_STL@@QAEXPAPAXABQAX@Z` |
| 0x0082EA40 | 59 | `?bfmeFreePZ@BfmeThingPZ@@QAEXPAX@Z` | `?deallocate@?$allocator@PAX@_STL@@QBEXPAPAX@Z` |
| 0x0082ECD0 | 152 | `?bfmeAllocVLV@@YAPAXI@Z` | `?allocate@?$__debug_alloc@V?$__node_alloc@$00$0A@@_STL@@@_STL@@SAPAXI@Z` |
| 0x0082ED70 | 177 | `?bfmeFreeVLX@@YAXPAXI@Z` | `?deallocate@?$__debug_alloc@V?$__node_alloc@$00$0A@@_STL@@@_STL@@SAXPAXI@Z` |
| 0x0082F2D0 | 59 | `?bfmeFreeQJ@BfmeThingQJ@@QAEXPAX@Z` | `?deallocate@?$allocator@D@_STL@@QBEXPAD@Z` |
| 0x0082F580 | 135 | `?bfmePushV34@@YGXPAH@Z` | `?push_back@?$vector@PAXV?$allocator@PAX@_STL@@@_STL@@QAEXABQAX@Z` |
| 0x0082F770 | 32 | `?bfmeGoPO@BfmeThingPO@@QAEXXZ` | `?push_back@?$vector@PAXV?$allocator@PAX@_STL@@@_STL@@QAEXXZ` |

## Carried from the donor

The upstream file and its compiler flags come from BFME2-Rebuild
(`vendor/stlport-4.6/src/dll_main.cpp`, revision d4b755ce). The names are STLport's own, taken from
the compiled object's symbols, not from the donor ledger.
