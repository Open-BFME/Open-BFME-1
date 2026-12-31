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
| 0x0082AD60 | 17 | `?Rva0082AD60Invoke@@YAXPAXH@Z` | `?_Atomic_swap@_STL@@YAJPCJJ@Z` |
| 0x0082ADA0 | 5 | `_bfmeMalloc1149` | `?__stlp_chunk_malloc@@YAPAXI@Z` |
| 0x0082ADB0 | 48 | `dup_82adb0` | `?fill@_STL@@YAXPAD0ABD@Z` |
| 0x0082AF80 | 35 | `?bfmeTermV57@@YGXPAD@Z` | `?_M_terminate_string_aux@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@AAEXABU__false_type@2@@Z` |
| 0x0082AFB0 | 21 | `?add@Rva0082AFB0Add@@QAEPADH@Z` | `??A?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QBEABDI@Z` |
| 0x0082AFD0 | 21 | `?add@Rva0082AFD0Add@@QAEPADH@Z` | `??A?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAEAADI@Z` |
| 0x0082AFF0 | 16 | `?value@Rva0082AFF0@@QBEPAV1@PAV1@@Z` | `?address@?$allocator@D@_STL@@QBEPADAAD@Z` |
| 0x0082B000 | 16 | `?firstValue@Rva0082B000Helpers@@QAEHH@Z` | `?address@?$allocator@D@_STL@@QBEPBDABD@Z` |
| 0x0082B010 | 14 | `?fail@Rva0082B010Fail@@QAEHXZ` | `?max_size@?$allocator@D@_STL@@QBEIXZ` |
| 0x0082B020 | 14 | `?rva0082B020Align8@@YAHH@Z` | `?_S_round_up@?$__node_alloc@$0A@$0A@@_STL@@SAII@Z` |
| 0x0082B030 | 14 | `?rva0082B030Align8@@YAHH@Z` | `?_S_round_up@?$__node_alloc@$00$0A@@_STL@@SAII@Z` |
| 0x0082B040 | 10 | `?Rva0082B040@@YAHXZ` | `?__extra_before_chunk@?$__debug_alloc@V?$__node_alloc@$00$0A@@_STL@@@_STL@@CAIXZ` |
| 0x0082B050 | 10 | `?Rva0082B050@@YAHXZ` | `?__extra_after_chunk@?$__debug_alloc@V?$__node_alloc@$00$0A@@_STL@@@_STL@@CAIXZ` |
| 0x0082B060 | 14 | `?self@Rva0082B060Identity@@QAEPAV1@XZ` | `??0?$__debug_alloc@V?$__node_alloc@$00$0A@@_STL@@@_STL@@QAE@XZ` |
| 0x0082B070 | 11 | `?touch@Rva0082B060Identity@@QAEXXZ` | `??1?$__debug_alloc@V?$__node_alloc@$00$0A@@_STL@@@_STL@@QAE@XZ` |
| 0x0082B080 | 10 | `?Rva0082B080@@YAHXZ` | `?__extra_before_chunk@?$__debug_alloc@V?$__node_alloc@$0A@$0A@@_STL@@@_STL@@CAIXZ` |
| 0x0082B090 | 10 | `?Rva0082B090@@YAHXZ` | `?__extra_after_chunk@?$__debug_alloc@V?$__node_alloc@$0A@$0A@@_STL@@@_STL@@CAIXZ` |
| 0x0082B0A0 | 14 | `?self@Rva0082B0A0Identity@@QAEPAV1@XZ` | `??0?$__debug_alloc@V?$__node_alloc@$0A@$0A@@_STL@@@_STL@@QAE@XZ` |
| 0x0082B0B0 | 11 | `?touch@Rva0082B0A0Identity@@QAEXXZ` | `??1?$__debug_alloc@V?$__node_alloc@$0A@$0A@@_STL@@@_STL@@QAE@XZ` |
| 0x0082B0C0 | 10 | `?Rva0082B0C0@@YAHXZ` | `?__extra_before_chunk@?$__debug_alloc@V__new_alloc@_STL@@@_STL@@CAIXZ` |
| 0x0082B0D0 | 10 | `?Rva0082B0D0@@YAHXZ` | `?__extra_after_chunk@?$__debug_alloc@V__new_alloc@_STL@@@_STL@@CAIXZ` |
| 0x0082B0E0 | 14 | `?self@Rva0082B0E0Identity@@QAEPAV1@XZ` | `??0?$__debug_alloc@V__new_alloc@_STL@@@_STL@@QAE@XZ` |
| 0x0082B0F0 | 11 | `?touch@Rva0082B0E0Identity@@QAEXXZ` | `??1?$__debug_alloc@V__new_alloc@_STL@@@_STL@@QAE@XZ` |
| 0x0082B120 | 28 | `?rva0082B120Set@@YAHH@Z` | `?set_malloc_handler@?$__malloc_alloc@$0A@@_STL@@SAP6AXXZP6AXXZ@Z` |
| 0x0082B140 | 16 | `?firstValue@Rva0082B140Helpers@@QAEHH@Z` | `?address@?$allocator@PAX@_STL@@QBEPAPAXAAPAX@Z` |
| 0x0082B150 | 16 | `?secondValue@Rva0082B140Helpers@@QAEHH@Z` | `?address@?$allocator@PAX@_STL@@QBEPBQAXABQAX@Z` |
| 0x0082B160 | 16 | `?maximumIndex@Rva0082B140Helpers@@QAEHXZ` | `?max_size@?$allocator@PAX@_STL@@QBEIXZ` |
| 0x0082B180 | 17 | `?upperWord@Rva0082B140Helpers@@QAEHXZ` | `?end@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAEPADXZ` |
| 0x0082B1A0 | 16 | `?alternateMaximumIndex@Rva0082B140Helpers@@QAEHXZ` | `?max_size@?$vector@PAXV?$allocator@PAX@_STL@@@_STL@@QBEIXZ` |
| 0x0082B1B0 | 27 | `?wordsEqual@Rva0082B140Helpers@@QAE_NXZ` | `?empty@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QBE_NXZ` |
| 0x0082B1D0 | 24 | `?firstPointer@Rva0082B1D0PointerRange@@QAEPAHXZ` | `?front@?$vector@PAXV?$allocator@PAX@_STL@@@_STL@@QAEAAPAXXZ` |
| 0x0082B1F0 | 24 | `?alternateFirstPointer@Rva0082B1D0PointerRange@@QAEPAHXZ` | `?front@?$vector@PAXV?$allocator@PAX@_STL@@@_STL@@QBEABQAXXZ` |
| 0x0082B210 | 28 | `?lastElement@Rva0082B1D0PointerRange@@QAEPAHXZ` | `?back@?$vector@PAXV?$allocator@PAX@_STL@@@_STL@@QAEAAPAXXZ` |
| 0x0082B230 | 28 | `?alternateLastElement@Rva0082B1D0PointerRange@@QAEPAHXZ` | `?back@?$vector@PAXV?$allocator@PAX@_STL@@@_STL@@QBEABQAXXZ` |
| 0x0082B250 | 32 | `?elementAt@Rva0082B1D0PointerRange@@QAEPAHH@Z` | `??A?$vector@PAXV?$allocator@PAX@_STL@@@_STL@@QAEAAPAXI@Z` |
| 0x0082B270 | 32 | `?alternateElementAt@Rva0082B1D0PointerRange@@QAEPAHH@Z` | `??A?$vector@PAXV?$allocator@PAX@_STL@@@_STL@@QBEABQAXI@Z` |
| 0x0082B390 | 11 | `?Rva0082B390Abort@@YAXXZ` | `?_Terminate@?$__stl_debug_engine@_N@_STL@@SAXXZ` |
| 0x0082BAF0 | 45 | `?rva0082BAF0Count@@YAHPAH@Z` | `?size@?$_Sl_global@_N@_STL@@SAIPAU_Slist_node_base@2@@Z` |
| 0x0082BBC0 | 34 | `?rva0082BBC0Find@@YAPAHPAHH@Z` | `?__previous@?$_Sl_global@_N@_STL@@SAPAU_Slist_node_base@2@PAU32@PBU32@@Z` |
| 0x0082BC30 | 5 | `?Rva0082BC30@@YAXXZ` | `??$_Destroy@D@_STL@@YAXPAD@Z` |
| 0x0082BC40 | 34 | `?rva0082BC40Swap@@YAXPAH0@Z` | `??$swap@PAD@_STL@@YAXAAPAD0@Z` |
| 0x0082BD80 | 26 | `?assignFrom@Rva0082BD80Slot@@QAEPAV1@PBH@Z` | `??0?$_STLP_alloc_proxy@PADDV?$allocator@D@_STL@@@_STL@@QAE@ABV01@@Z` |
| 0x0082BDA0 | 24 | `?setByte@Rva0082BDA0@@QAEPAXE@Z` | `??0?$_Eq_char_bound@V?$char_traits@D@_STL@@@_STL@@QAE@D@Z` |
| 0x0082BE00 | 16 | `?bfmeZeroVMG@@YA?AUBfmeByteVMG@@XZ` | `??$_IsOKToMemCpy@DD@_STL@@YA?AU?$_OKToMemCpy@DD@0@PAD0@Z` |
| 0x0082BE10 | 41 | `?rva0082BE10Shift@@YAXH@Z` | `?_S_nsec_sleep@?$_STLP_mutex_spin@$0A@@_STL@@SAXH@Z` |
| 0x0082BE40 | 25 | `?rva0082BE40Copy@@YAPAURva0082C6E0Value@@PAU1@00@Z` | `??$__copy_ptrs@PAPAXPAPAX@_STL@@YAPAPAXPAPAX00ABU__true_type@0@@Z` |
| 0x0082BE60 | 37 | `?rva0082BE60FillN@@YAPADPADHABD@Z` | `??$fill_n@I@_STL@@YAPADPADIABD@Z` |
| 0x0082BE90 | 40 | `?bfmeNeVMQ@BfmeStrVMQ@@QBE_NPBD@Z` | `??R?$_Neq_char_bound@V?$char_traits@D@_STL@@@_STL@@QBE_NABD@Z` |
| 0x0082BEC0 | 59 | `?copy@Rva0082BEC0Copy@@QAEXPAD00@Z` | `??$_M_move@PAD@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@AAEXPAD00@Z` |
| 0x0082BF00 | 61 | `?bfmeInsideAM@BfmeRangeAM@@QBEEI@Z` | `??$_M_inside@PAD@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@ABE_NPAD@Z` |
| 0x0082BF40 | 59 | `?copy@Rva0082BF40Copy@@QAEXPAD00@Z` | `??$_M_copy@PAD@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@AAEXPAD00@Z` |
| 0x0082BF80 | 61 | `?bfmeWithinAM@BfmeRangeAM@@QBEEI@Z` | `??$_M_inside@PBD@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@ABE_NPBD@Z` |
| 0x0082BFC0 | 14 | `?self@Rva0082BFC0Identity@@QAEPAV1@XZ` | `??0?$reverse_iterator@PBD@_STL@@QAE@XZ` |
| 0x0082BFD0 | 34 | `?assignFrom@Rva0082BFD0Slot@@QAEPAV1@PBH@Z` | `??4?$reverse_iterator@PBD@_STL@@QAEAAV01@ABV01@@Z` |
| 0x0082C000 | 18 | `?rva0082C000Add@@YAXPAHH@Z` | `??$__advance@PBDH@_STL@@YAXAAPBDHABUrandom_access_iterator_tag@0@@Z` |
| 0x0082C020 | 18 | `?rva0082C020Add@@YAXPAHH@Z` | `??$__advance@PADH@_STL@@YAXAAPADHABUrandom_access_iterator_tag@0@@Z` |
| 0x0082C270 | 35 | `?copyTo@Rva0082C270Copy@@QAEPAHPAH@Z` | `?rbegin@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAE?AV?$reverse_iterator@PAD@2@XZ` |
| 0x0082C2A0 | 34 | `?copyTo@Rva0082C2A0Copy@@QAEPAHPAH@Z` | `?rend@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAE?AV?$reverse_iterator@PAD@2@XZ` |
| 0x0082C2D0 | 35 | `?copyTo@Rva0082C2D0Copy@@QAEPAHPAH@Z` | `?rbegin@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QBE?AV?$reverse_iterator@PBD@2@XZ` |
| 0x0082C300 | 45 | `?at@Rva0082C300Buf@@QAEPADH@Z` | `?at@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QBEABDI@Z` |
| 0x0082C330 | 45 | `?at@Rva0082C330Buf@@QAEPADH@Z` | `?at@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAEAADI@Z` |
| 0x0082C360 | 54 | `?pop@Rva0082C360Buf@@QAEXXZ` | `?pop_back@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAEXXZ` |
| 0x0082C3A0 | 66 | `?bfmeMoveQK@BfmeThingQK@@QAEXPAD00@Z` | `?_M_copy@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@AAEXPBD0PAD@Z` |
| 0x0082C3F0 | 58 | `?bfmeMoveON@BfmeThingON@@QAEXPAD00@Z` | `?_M_move@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@AAEXPBD0PAD@Z` |
| 0x0082C430 | 82 | `?bfmeEraseOO@BfmeThingOO@@QAEPADPAD@Z` | `?erase@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAEPADPAD@Z` |
| 0x0082C570 | 13 | `?ignore@Rva0082C570Empty@@QAEXH@Z` | `?destroy@?$allocator@D@_STL@@QAEXPAD@Z` |
| 0x0082C5F0 | 13 | `?ignore@Rva0082C5F0Empty@@QAEXH@Z` | `?destroy@?$allocator@PAX@_STL@@QAEXPAPAX@Z` |
| 0x0082C600 | 35 | `?copyTo@Rva0082C600Copy@@QAEPAHPAH@Z` | `?rbegin@?$vector@PAXV?$allocator@PAX@_STL@@@_STL@@QAE?AV?$reverse_iterator@PAPAX@2@XZ` |
| 0x0082C630 | 35 | `?copyTo@Rva0082C630Copy@@QAEPAHPAH@Z` | `?rbegin@?$vector@PAXV?$allocator@PAX@_STL@@@_STL@@QBE?AV?$reverse_iterator@PBQAX@2@XZ` |
| 0x0082C660 | 34 | `?copyTo@Rva0082C660Copy@@QAEPAHPAH@Z` | `?rend@?$vector@PAXV?$allocator@PAX@_STL@@@_STL@@QAE?AV?$reverse_iterator@PAPAX@2@XZ` |
| 0x0082C690 | 34 | `?copyTo@Rva0082C690Copy@@QAEPAHPAH@Z` | `?rend@?$vector@PAXV?$allocator@PAX@_STL@@@_STL@@QBE?AV?$reverse_iterator@PBQAX@2@XZ` |
| 0x0082C6C0 | 26 | `?pop@Rva0082C6C0Buf@@QAEXXZ` | `?pop_back@?$vector@PAXV?$allocator@PAX@_STL@@@_STL@@QAEXXZ` |
| 0x0082C6E0 | 90 | `?erase@Rva0082C6E0Vector@@QAEPAURva0082C6E0Value@@PAU2@@Z` | `?erase@?$vector@PAXV?$allocator@PAX@_STL@@@_STL@@QAEPAPAXPAPAX@Z` |
| 0x0082C740 | 21 | `?rva0082C740Find@@YAPAHPAHH@Z` | `?__previous@?$_Sl_global@_N@_STL@@SAPBU_Slist_node_base@2@PBU32@0@Z` |
| 0x0082CFC0 | 70 | `?bfmeSwapQH@@YAXPAH0@Z` | `?__splice_after@?$_Sl_global@_N@_STL@@SAXPAU_Slist_node_base@2@0@Z` |
| 0x0082D010 | 34 | `?bfmeSwap82D010@@YAXPAUBfmeSlot82D010@@0@Z` | `??$swap@V?$_STLP_alloc_proxy@PADDV?$allocator@D@_STL@@@_STL@@@_STL@@YAXAAV?$_STLP_alloc_proxy@PADDV?$allocator@D@_STL@@@0@0@Z` |
| 0x0082D040 | 37 | `?rva0082D040FillN@@YAPADPADHABD@Z` | `??$__uninitialized_fill_n@PADID@_STL@@YAPADPADIABDABU__true_type@0@@Z` |
| 0x0082D070 | 50 | `?bfmeFwdVMC@@YAXHHH@Z` | `??$__copy_aux@PAPAXPAPAX@_STL@@YAPAPAXPAPAX00ABU__true_type@0@@Z` |
| 0x0082D2D0 | 408 | `?bfmeFindChV28@@YAPADPAD0D@Z` | `??$__find_if@PBDU?$_Neq_char_bound@V?$char_traits@D@_STL@@@_STL@@@_STL@@YAPBDPBD0U?$_Neq_char_bound@V?$char_traits@D@_STL@@@0@ABUrandom_access_iterator_tag@0@@Z` |
| 0x0082D6D0 | 758 | `?bfmeRSearchV33@@YAPAPADPAPADPAD111@Z` | `??$search@V?$reverse_iterator@PBD@_STL@@V12@U?$_Eq_traits@V?$char_traits@D@_STL@@@2@@_STL@@YA?AV?$reverse_iterator@PBD@0@V10@000U?$_Eq_traits@V?$char_traits@D@_STL@@@0@@Z` |
| 0x0082D9D0 | 21 | `?rva0082D9D0Add@@YAXPAHH@Z` | `??$advance@PBDH@_STL@@YAXAAPBDH@Z` |
| 0x0082D9F0 | 21 | `?rva0082D9F0Add@@YAXPAHH@Z` | `??$advance@PADH@_STL@@YAXAAPADH@Z` |
| 0x0082DA20 | 107 | `?bfmeSwap1151@BfmeA1151@@QAEXPAV1@@Z` | `?swap@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAEXAAV12@@Z` |
| 0x0082DA90 | 49 | `?bfmeGoPQ@BfmeThingPQ@@QAEXPBU1@@Z` | `?compare@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QBEHABV12@@Z` |
| 0x0082DAD0 | 128 | `?bfmeReplace1152@BfmeS1152@@QAEXIIPAVBfmeR1152@@@Z` | `?compare@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QBEHIIABV12@@Z` |
| 0x0082DB50 | 199 | `?bfmeCopyOverlapV35@@YGXHHPAVBfmeVecV35@@HH@Z` | `?compare@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QBEHIIABV12@II@Z` |
| 0x0082DCF0 | 126 | `?bfmeReplace1154@BfmeS1154@@QAEXIIPBDI@Z` | `?compare@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QBEHIIPBDI@Z` |
| 0x0082DD70 | 42 | `?bfmeFillCount82DD70@@YAPADPADIABD@Z` | `??$uninitialized_fill_n@PADID@_STL@@YAPADPADIABD@Z` |
| 0x0082DDA0 | 63 | `?bfmeFwdVMY@@YAXHHH@Z` | `??$__uninitialized_copy@PAPAXPAPAX@_STL@@YAPAPAXPAPAX00ABU__true_type@0@@Z` |
| 0x0082DE70 | 90 | `?bfmeFindFirstOfVMD@@YAPBDPBD000@Z` | `??$__find_first_of@PBDPBDU?$_Eq_traits@V?$char_traits@D@_STL@@@_STL@@@_STL@@YAPBDPBD000U?$_Eq_traits@V?$char_traits@D@_STL@@@0@@Z` |
| 0x0082DED0 | 147 | `?bfmeFindFirstOfVMG@@YA?AUBfmeRIterVMG@@U1@0PBD1@Z` | `??$__find_first_of@V?$reverse_iterator@PBD@_STL@@PBDU?$_Eq_traits@V?$char_traits@D@_STL@@@2@@_STL@@YA?AV?$reverse_iterator@PBD@0@V10@0PBD1U?$_Eq_traits@V?$char_traits@D@_STL@@@0@@Z` |
| 0x0082DF70 | 34 | `?bfmeGoOR@@YAXPAX0E@Z` | `??$find_if@PBDU?$_Neq_char_bound@V?$char_traits@D@_STL@@@_STL@@@_STL@@YAPBDPBD0U?$_Neq_char_bound@V?$char_traits@D@_STL@@@0@@Z` |
| 0x0082DFE0 | 144 | `?bfmeFwdV26@@YAPAXHHHHHHD@Z` | `??$__find_end@PBDPBDU?$_Eq_traits@V?$char_traits@D@_STL@@@_STL@@@_STL@@YAPBDPBD000ABUbidirectional_iterator_tag@0@1U?$_Eq_traits@V?$char_traits@D@_STL@@@0@@Z` |
| 0x0082E160 | 136 | `?bfmeFindV20@@YGHPBDII@Z` | `?find_first_of@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QBEIPBDII@Z` |
| 0x0082E1F0 | 240 | `?bfmeRFindV41@@YGHPADII@Z` | `?find_last_of@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QBEIPBDII@Z` |
| 0x0082E2E0 | 107 | `?find@BfmeThingQW@@QAEHEI@Z` | `?find_first_not_of@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QBEIDI@Z` |
| 0x0082E650 | 44 | `?bfmeGoPA@@YAXPAX000E@Z` | `??$find_end@PBDPBDU?$_Eq_traits@V?$char_traits@D@_STL@@@_STL@@@_STL@@YAPBDPBD000U?$_Eq_traits@V?$char_traits@D@_STL@@@0@@Z` |
| 0x0082E8F0 | 43 | `?bfmeGoPF@BfmeThingPF@@QAEXPBUBfmeRangePF@@PAX@Z` | `?find_first_of@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QBEIABV12@I@Z` |
| 0x0082E950 | 43 | `?bfmeGoPG@BfmeThingPG@@QAEXPBUBfmeRangePG@@PAX@Z` | `?find_last_of@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QBEIABV12@I@Z` |
| 0x0082EC00 | 206 | `?bfmeFindV39@@YGHPADII@Z` | `?rfind@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QBEIPBDII@Z` |
| 0x0082F270 | 43 | `?bfmeGoPH@BfmeThingPH@@QAEXPBUBfmeRangePH@@PAX@Z` | `?rfind@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QBEIABV12@I@Z` |
| 0x0082F560 | 29 | `?bfmeFourSUA@BfmeThingSUA@@QAEXHH@Z` | `?assign@?$vector@PAXV?$allocator@PAX@_STL@@@_STL@@QAEXIABQAX@Z` |
| 0x0082FA40 | 43 | `?bfmeGoPJ@BfmeThingPJ@@QAEXPBUBfmeRangePJ@@PAX@Z` | `?find_last_not_of@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QBEIABV12@I@Z` |
| 0x0082FA70 | 126 | `?bfmeResizeV17@BfmeVecV17@@QAEXIH@Z` | `?resize@?$vector@PAXV?$allocator@PAX@_STL@@@_STL@@QAEXIPAX@Z` |
| 0x0082FAF0 | 29 | `?bfmeOneSVA@BfmeThingSVA@@QAEXH@Z` | `?resize@?$vector@PAXV?$allocator@PAX@_STL@@@_STL@@QAEXI@Z` |
| 0x0082FB10 | 153 | `?bfmeAssignV16@BfmeStrV16@@QAEPAV1@ID@Z` | `?assign@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAEAAV12@ID@Z` |
| 0x008309A0 | 27 | `?bfmeTwoSUA@BfmeThingSUA@@QAEXD@Z` | `??4?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAEAAV01@D@Z` |
| 0x008309C0 | 98 | `?bfmeResizeVME@BfmeStrVME@@QAEXID@Z` | `?resize@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAEXID@Z` |
| 0x00830A30 | 29 | `?bfmeTwoSVA@BfmeThingSVA@@QAEXH@Z` | `?resize@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAEXI@Z` |
| 0x00830AC0 | 71 | `?bfmeSetQI@BfmeThingQI@@QAEPADPADE@Z` | `?insert@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAEPADPADD@Z` |
| 0x00830C30 | 30 | `?bfmeSetOU@BfmeThingOU@@QAEPAV1@E@Z` | `??Y?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAEAAV01@D@Z` |
| 0x00830F00 | 136 | `?bfmeAppendRangeV36@@YGXPAVBfmeStrV36@@HH@Z` | `?append@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAEAAV12@ABV12@II@Z` |
| 0x00830F90 | 43 | `?bfmeFwdVMT@BfmeStrVMT@@QAEXHH@Z` | `?append@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAEAAV12@PBDI@Z` |
| 0x008316E0 | 57 | `?bfmeFwdVMX@BfmeStrVMX@@QAEXPAUBfmeObjVMX@@@Z` | `??Y?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAEAAV01@ABV01@@Z` |
| 0x00831720 | 27 | `?bfmePassSWA@BfmeThingSWA@@QAEXH@Z` | `??Y?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAEAAV01@PBD@Z` |
| 0x00831740 | 57 | `?bfmeFwdVMW@BfmeStrVMW@@QAEXPAUBfmeObjVMW@@@Z` | `?assign@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAEAAV12@ABV12@@Z` |
| 0x00831780 | 136 | `?bfmeAssignRangeV37@@YGXPAVBfmeStrV37@@HH@Z` | `?assign@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAEAAV12@ABV12@II@Z` |
| 0x00831810 | 34 | `?bfmeSetOT@BfmeThingOT@@QAEXPADH@Z` | `?assign@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAEAAV12@PBDI@Z` |

## Carried from the donor

The upstream file and its compiler flags come from BFME2-Rebuild
(`vendor/stlport-4.6/src/dll_main.cpp`, revision d4b755ce). The names are STLport's own, taken from
the compiled object's symbols, not from the donor ledger.
