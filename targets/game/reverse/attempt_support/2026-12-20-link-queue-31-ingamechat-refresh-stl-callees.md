# Link queue #31: ?Rva00515810@AptInGameChat@@QAEXXZ wrong_selected

Census bf1a878182. Queue file: Apt/BfmeAptScreenInGameChatInitGadgets.cpp, which calls the friends-list refresh. The only definer is its owner, Apt/BfmeAptScreenInGameChatRefreshFriendsList.cpp (row 0x00515810, 1166 B, byte-exact). The census still judges the copy `wrong`.

Cause (RetailTruth._judge replayed on build/match/...refresh^friends^list.obj): the masked bytes are identical; two REL32 callees land elsewhere:

| offset | callee name in our object | retail call target | ledger address of that name |
| --- | --- | --- | --- |
| +0x2C7 | ?_M_insert_overflow@?$vector@HV?$allocator@H@_STL@@@_STL@@IAEXPAHABHABU__true_type@2@I_N@Z | ILT 0x0003B075 -> 0x000BBE70 (Gen_f265_b7a8aa_000bbe70, object-symbol vector<Gen_t_000bbe70_m4pod>, Rva0039C8C0UniqueInteger.cpp) | 0x0037F7D0 (ILT 0x0001CBFC) |
| +0x479 | ??1?$_Rb_tree@HHU?$_Identity@H@...@_STL@@QAE@XZ (set<int> tree dtor) | ILT 0x00032FD3 -> 0x002360C0 (??1?$_Rb_tree@UGen_t_002360c0_k4..., gen_small/tgrid_124.cpp) | 0x00076000 |

So retail's TU used int-vector/int-set copies that the ledger names as other 4-byte instantiations, while the int names sit at other retail copies. No ICF: retail kept separate byte-identical copies per instantiation.

Not done, assessed:
- Respelling the TU's `std::set<Int>` / `std::vector<Int>` as the Gen_t pods: `Gen_t_002360c0_k4` has out-of-line ctor/dtor/operator< in tgrid_124.cpp, so set.find and std::sort would call instead of inline, changing the 1166 matched bytes, and every other set/vector COMDAT of the TU would change name.
- `/alternatename` cannot help: the TU defines these COMDATs itself.

Unblock: an identity decision for which retail copy is `vector<int>::_M_insert_overflow` and `_Rb_tree<int,...>::~_Rb_tree` (0x37F7D0/0x76000 versus 0xBBE70/0x2360C0), e.g. additive candidate addresses for one name, or re-homing the Gen_ rows.
