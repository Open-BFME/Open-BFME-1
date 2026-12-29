# Generated container bodies that have a real owner

These bodies were `gen-tgrid`, `gen-shim` or `gen-alias` placeholders. For each one:

- an ordinary source already emits the body under the real name, with no byte different
  from retail outside its relocations, and every call it makes reaches the retail target;
- among all names with those bytes in our objects, `ilt_oracle.py` confirms only this one;
- the family sits together in retail, and its callers belong to the owning class.

"By chance" is the number of wrong names expected to pass the thunk-table test for that
body. It is an upper bound for one body alone; a whole family passing side by side is far
stronger than any single row.

## InGameUI's superweapon map: `map<AsciiString, list<SuperweaponInfo *>>`

`InGameUI::reset` (`0x0044B3F0`) calls this map's `_M_erase` at `0x004496D0`, which the tree and map `clear` also call. All bodies lie in `0x0043BD70..0x0044B7B6`, among InGameUI's own.

| body | size | by chance | name |
|---|---|---|---|
| `0x0043BD70` | 20 | 0.095 | `??E?$_Rb_tree_iterator@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@@2@@_STL@@QAEAAU01@XZ` |
| `0x0043C170` | 50 | 0.124 | `?deallocate@?$allocator@U?$_List_node@PAVSuperweaponInfo@@@_STL@@@_STL@@QAEXPAU?$_List_node@PAVSuperweaponInfo@@@2@I@Z` |
| `0x0043C4E0` | 50 | 0.031 | `?deallocate@?$allocator@U?$_Rb_tree_node@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@@_STL@@@_STL@@QAEXPAU?$_Rb_tree_node@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@@2@I@Z` |
| `0x0043C740` | 49 | 0.030 | `?allocate@?$allocator@U?$_Rb_tree_node@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@@_STL@@@_STL@@QAEPAU?$_Rb_tree_node@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@@2@IPBX@Z` |
| `0x0043C7A0` | 49 | 0.226 | `?allocate@?$allocator@U?$_List_node@PAVSuperweaponInfo@@@_STL@@@_STL@@QAEPAU?$_List_node@PAVSuperweaponInfo@@@2@IPBX@Z` |
| `0x0043CB00` | 20 | 0.260 | `??F?$_Rb_tree_iterator@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@@2@@_STL@@QAEAAU01@XZ` |
| `0x0043D4C0` | 28 | 0.033 | `?_M_create_node@?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@IAEPAU?$_List_node@PAVSuperweaponInfo@@@2@ABQAVSuperweaponInfo@@@Z` |
| `0x0043D6F0` | 49 | 0.012 | `?clear@?$_List_base@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@QAEXXZ` |
| `0x00440460` | 18 | 0.018 | `??1?$_Rb_tree_base@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@V?$allocator@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@@2@@_STL@@QAE@XZ` |
| `0x004429D0` | 56 | 0.025 | `??0?$_Rb_tree@VAsciiString@@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@U?$_Select1st@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@@3@U?$less@VAsciiString@@@3@V?$allocator@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@@3@@_STL@@QAE@ABU?$less@VAsciiString@@@1@ABV?$allocator@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@@1@@Z` |
| `0x00442A20` | 32 | 0.025 | `??0?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@QAE@ABV?$allocator@PAVSuperweaponInfo@@@1@@Z` |
| `0x00449310` | 68 | 0.015 | `?erase@?$_Rb_tree@VAsciiString@@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@U?$_Select1st@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@@3@U?$less@VAsciiString@@@3@V?$allocator@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@@3@@_STL@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@@2@@2@@Z` |
| `0x00449390` | 21 | 0.089 | `?lower_bound@?$_Rb_tree@VAsciiString@@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@U?$_Select1st@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@@3@U?$less@VAsciiString@@@3@V?$allocator@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@@3@@_STL@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@@2@@2@ABVAsciiString@@@Z` |
| `0x004496D0` | 61 | 0.016 | `?_M_erase@?$_Rb_tree@VAsciiString@@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@U?$_Select1st@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@@3@U?$less@VAsciiString@@@3@V?$allocator@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@@3@@_STL@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@@2@@Z` |
| `0x00449740` | 21 | 0.125 | `??$find@VAsciiString@@@?$_Rb_tree@VAsciiString@@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@U?$_Select1st@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@@3@U?$less@VAsciiString@@@3@V?$allocator@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@@3@@_STL@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@@2@@1@ABVAsciiString@@@Z` |
| `0x00449AC0` | 68 | 0.006 | `?erase@?$map@VAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@U?$less@VAsciiString@@@3@V?$allocator@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@@3@@_STL@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@@2@@2@@Z` |
| `0x00449B20` | 21 | 0.089 | `?find@?$map@VAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@U?$less@VAsciiString@@@3@V?$allocator@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@@3@@_STL@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@@2@@2@ABVAsciiString@@@Z` |
| `0x00449B90` | 21 | 0.125 | `?lower_bound@?$map@VAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@U?$less@VAsciiString@@@3@V?$allocator@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@@3@@_STL@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@@2@@2@ABVAsciiString@@@Z` |
| `0x00449BB0` | 51 | 0.074 | `?clear@?$_Rb_tree@VAsciiString@@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@U?$_Select1st@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@@3@U?$less@VAsciiString@@@3@V?$allocator@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@@3@@_STL@@QAEXXZ` |
| `0x0044A940` | 51 | 0.136 | `?clear@?$map@VAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@U?$less@VAsciiString@@@3@V?$allocator@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@@3@@_STL@@QAEXXZ` |
| `0x0044B780` | 54 | 0.010 | `??0?$map@VAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@U?$less@VAsciiString@@@3@V?$allocator@U?$pair@$$CBVAsciiString@@V?$list@PAVSuperweaponInfo@@V?$allocator@PAVSuperweaponInfo@@@_STL@@@_STL@@@_STL@@@3@@_STL@@QAE@XZ` |

## InGameUI's named timer map: `map<AsciiString, NamedTimerInfo *>`

The tree `clear` at `0x004489A0` calls `_M_erase` at `0x00443DF0`. The bodies interleave with the superweapon map's in the same address range, in the same order.

| body | size | by chance | name |
|---|---|---|---|
| `0x0043C2C0` | 50 | 0.006 | `?deallocate@?$allocator@U?$_Rb_tree_node@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@@_STL@@@_STL@@QAEXPAU?$_Rb_tree_node@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@@2@I@Z` |
| `0x0043C6A0` | 49 | 0.024 | `?allocate@?$allocator@U?$_Rb_tree_node@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@@_STL@@@_STL@@QAEPAU?$_Rb_tree_node@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@@2@IPBX@Z` |
| `0x0043CAE0` | 20 | 0.142 | `??F?$_Rb_tree_iterator@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@@2@@_STL@@QAEAAU01@XZ` |
| `0x00440040` | 18 | 0.015 | `??1?$_Rb_tree_base@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@V?$allocator@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@@2@@_STL@@QAE@XZ` |
| `0x00442980` | 56 | 0.036 | `??0?$_Rb_tree@VAsciiString@@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@U?$_Select1st@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@@3@U?$less@VAsciiString@@@3@V?$allocator@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@@3@@_STL@@QAE@ABU?$less@VAsciiString@@@1@ABV?$allocator@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@@1@@Z` |
| `0x00443CD0` | 68 | 0.008 | `?erase@?$_Rb_tree@VAsciiString@@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@U?$_Select1st@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@@3@U?$less@VAsciiString@@@3@V?$allocator@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@@3@@_STL@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@@2@@2@@Z` |
| `0x00443DF0` | 61 | 0.020 | `?_M_erase@?$_Rb_tree@VAsciiString@@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@U?$_Select1st@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@@3@U?$less@VAsciiString@@@3@V?$allocator@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@@3@@_STL@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@@2@@Z` |
| `0x00448940` | 68 | 0.005 | `?erase@?$map@VAsciiString@@PAVNamedTimerInfo@@U?$less@VAsciiString@@@_STL@@V?$allocator@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@@4@@_STL@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@@2@@2@@Z` |
| `0x004489A0` | 51 | 0.111 | `?clear@?$_Rb_tree@VAsciiString@@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@U?$_Select1st@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@@3@U?$less@VAsciiString@@@3@V?$allocator@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@@3@@_STL@@QAEXXZ` |
| `0x00449370` | 21 | 0.143 | `?lower_bound@?$_Rb_tree@VAsciiString@@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@U?$_Select1st@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@@3@U?$less@VAsciiString@@@3@V?$allocator@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@@3@@_STL@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@@2@@2@ABVAsciiString@@@Z` |
| `0x00449720` | 21 | 0.357 | `??$find@VAsciiString@@@?$_Rb_tree@VAsciiString@@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@U?$_Select1st@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@@3@U?$less@VAsciiString@@@3@V?$allocator@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@@3@@_STL@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@@2@@1@ABVAsciiString@@@Z` |
| `0x00449A50` | 54 | 0.016 | `??0?$map@VAsciiString@@PAVNamedTimerInfo@@U?$less@VAsciiString@@@_STL@@V?$allocator@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@@4@@_STL@@QAE@XZ` |
| `0x00449AA0` | 21 | 0.250 | `?find@?$map@VAsciiString@@PAVNamedTimerInfo@@U?$less@VAsciiString@@@_STL@@V?$allocator@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@@4@@_STL@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@@2@@2@ABVAsciiString@@@Z` |
| `0x00449B70` | 21 | 0.214 | `?lower_bound@?$map@VAsciiString@@PAVNamedTimerInfo@@U?$less@VAsciiString@@@_STL@@V?$allocator@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@@4@@_STL@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@@2@@2@ABVAsciiString@@@Z` |

## The GameSpy message queues: `deque` and `allocator` of eight request and response types

`PingRequest`, `PingResponse`, `PSRequest`, `PSResponse`, `PeerRequest`, `PeerResponse`, `GameResultsResponse` and `BuddyRequest`. Each group sits with its own queue class: the buddy queue at `0x0063B370`, game results at `0x00640370`, peer at `0x00644240`, persistent storage at `0x00652570` and pinger at `0x0065EB70`. The queue destructors at `0x00658AF0` (persistent storage) and `0x006609D0` (pinger) call the matching `_M_destroy_nodes`.

`0x00644510`, `0x00644590`, `0x00652750` and `0x006527D0` had been labelled duplicates of `_Deque_base<SightingInfo *>::_M_destroy_nodes`. The thunk table contradicts that name at all four and confirms the names below.

| body | size | by chance | name |
|---|---|---|---|
| `0x0063B370` | 46 | 0.088 | `?allocate@?$allocator@PAVBuddyRequest@@@_STL@@QAEPAPAVBuddyRequest@@IPBX@Z` |
| `0x0063C190` | 78 | 0.020 | `??$__destroy@U?$_Deque_iterator@VBuddyRequest@@U?$_Nonconst_traits@VBuddyRequest@@@_STL@@@_STL@@VBuddyRequest@@@_STL@@YAXU?$_Deque_iterator@VBuddyRequest@@U?$_Nonconst_traits@VBuddyRequest@@@_STL@@@0@0PAVBuddyRequest@@@Z` |
| `0x0063C330` | 46 | 0.022 | `??0?$deque@VBuddyRequest@@V?$allocator@VBuddyRequest@@@_STL@@@_STL@@QAE@ABV?$allocator@VBuddyRequest@@@1@@Z` |
| `0x0063C3B0` | 78 | 0.061 | `??$_Destroy@U?$_Deque_iterator@VBuddyRequest@@U?$_Nonconst_traits@VBuddyRequest@@@_STL@@@_STL@@@_STL@@YAXU?$_Deque_iterator@VBuddyRequest@@U?$_Nonconst_traits@VBuddyRequest@@@_STL@@@0@0@Z` |
| `0x0063C490` | 38 | 0.013 | `?_M_reserve_map_at_back@?$deque@VBuddyRequest@@V?$allocator@VBuddyRequest@@@_STL@@@_STL@@IAEXI@Z` |
| `0x00640370` | 46 | 0.031 | `?allocate@?$allocator@VGameResultsResponse@@@_STL@@QAEPAVGameResultsResponse@@IPBX@Z` |
| `0x006403B0` | 47 | 0.013 | `?deallocate@?$allocator@VGameResultsResponse@@@_STL@@QAEXPAVGameResultsResponse@@I@Z` |
| `0x006403F0` | 46 | 0.033 | `?allocate@?$allocator@PAVGameResultsResponse@@@_STL@@QAEPAPAVGameResultsResponse@@IPBX@Z` |
| `0x00640430` | 47 | 0.114 | `?deallocate@?$allocator@PAVGameResultsResponse@@@_STL@@QAEXPAPAVGameResultsResponse@@I@Z` |
| `0x00640530` | 48 | 0.015 | `?_M_destroy_nodes@?$_Deque_base@VGameResultsResponse@@V?$allocator@VGameResultsResponse@@@_STL@@@_STL@@IAEXPAPAVGameResultsResponse@@0@Z` |
| `0x006415C0` | 78 | 0.010 | `??$__destroy@U?$_Deque_iterator@VGameResultsResponse@@U?$_Nonconst_traits@VGameResultsResponse@@@_STL@@@_STL@@VGameResultsResponse@@@_STL@@YAXU?$_Deque_iterator@VGameResultsResponse@@U?$_Nonconst_traits@VGameResultsResponse@@@_STL@@@0@0PAVGameResultsResponse@@@Z` |
| `0x00641770` | 78 | 0.010 | `??$_Destroy@U?$_Deque_iterator@VGameResultsResponse@@U?$_Nonconst_traits@VGameResultsResponse@@@_STL@@@_STL@@@_STL@@YAXU?$_Deque_iterator@VGameResultsResponse@@U?$_Nonconst_traits@VGameResultsResponse@@@_STL@@@0@0@Z` |
| `0x00644240` | 46 | 0.154 | `?allocate@?$allocator@PAVPeerRequest@@@_STL@@QAEPAPAVPeerRequest@@IPBX@Z` |
| `0x00644280` | 47 | 0.064 | `?deallocate@?$allocator@PAVPeerRequest@@@_STL@@QAEXPAPAVPeerRequest@@I@Z` |
| `0x00644340` | 46 | 0.276 | `?allocate@?$allocator@PAVPeerResponse@@@_STL@@QAEPAPAVPeerResponse@@IPBX@Z` |
| `0x00644380` | 47 | 0.216 | `?deallocate@?$allocator@PAVPeerResponse@@@_STL@@QAEXPAPAVPeerResponse@@I@Z` |
| `0x00644510` | 43 | 0.005 | `?_M_destroy_nodes@?$_Deque_base@VPeerRequest@@V?$allocator@VPeerRequest@@@_STL@@@_STL@@IAEXPAPAVPeerRequest@@0@Z` |
| `0x00644590` | 43 | 0.002 | `?_M_destroy_nodes@?$_Deque_base@VPeerResponse@@V?$allocator@VPeerResponse@@@_STL@@@_STL@@IAEXPAPAVPeerResponse@@0@Z` |
| `0x00646560` | 46 | 0.020 | `??0?$deque@VPeerRequest@@V?$allocator@VPeerRequest@@@_STL@@@_STL@@QAE@ABV?$allocator@VPeerRequest@@@1@@Z` |
| `0x006465A0` | 46 | 0.007 | `??0?$deque@VPeerResponse@@V?$allocator@VPeerResponse@@@_STL@@@_STL@@QAE@ABV?$allocator@VPeerResponse@@@1@@Z` |
| `0x00646A10` | 38 | 0.008 | `?_M_reserve_map_at_back@?$deque@VPeerRequest@@V?$allocator@VPeerRequest@@@_STL@@@_STL@@IAEXI@Z` |
| `0x00646A40` | 38 | 0.013 | `?_M_reserve_map_at_back@?$deque@VPeerResponse@@V?$allocator@VPeerResponse@@@_STL@@@_STL@@IAEXI@Z` |
| `0x00647B80` | 78 | 0.027 | `??$__destroy@U?$_Deque_iterator@VPeerRequest@@U?$_Nonconst_traits@VPeerRequest@@@_STL@@@_STL@@VPeerRequest@@@_STL@@YAXU?$_Deque_iterator@VPeerRequest@@U?$_Nonconst_traits@VPeerRequest@@@_STL@@@0@0PAVPeerRequest@@@Z` |
| `0x00647BF0` | 78 | 0.031 | `??$__destroy@U?$_Deque_iterator@VPeerResponse@@U?$_Nonconst_traits@VPeerResponse@@@_STL@@@_STL@@VPeerResponse@@@_STL@@YAXU?$_Deque_iterator@VPeerResponse@@U?$_Nonconst_traits@VPeerResponse@@@_STL@@@0@0PAVPeerResponse@@@Z` |
| `0x00648A30` | 78 | 0.041 | `??$_Destroy@U?$_Deque_iterator@VPeerRequest@@U?$_Nonconst_traits@VPeerRequest@@@_STL@@@_STL@@@_STL@@YAXU?$_Deque_iterator@VPeerRequest@@U?$_Nonconst_traits@VPeerRequest@@@_STL@@@0@0@Z` |
| `0x00648AA0` | 78 | 0.051 | `??$_Destroy@U?$_Deque_iterator@VPeerResponse@@U?$_Nonconst_traits@VPeerResponse@@@_STL@@@_STL@@@_STL@@YAXU?$_Deque_iterator@VPeerResponse@@U?$_Nonconst_traits@VPeerResponse@@@_STL@@@0@0@Z` |
| `0x00652570` | 46 | 0.110 | `?allocate@?$allocator@PAVPSRequest@@@_STL@@QAEPAPAVPSRequest@@IPBX@Z` |
| `0x006525B0` | 47 | 0.038 | `?deallocate@?$allocator@PAVPSRequest@@@_STL@@QAEXPAPAVPSRequest@@I@Z` |
| `0x00652670` | 46 | 0.033 | `?allocate@?$allocator@PAVPSResponse@@@_STL@@QAEPAPAVPSResponse@@IPBX@Z` |
| `0x006526B0` | 47 | 0.038 | `?deallocate@?$allocator@PAVPSResponse@@@_STL@@QAEXPAPAVPSResponse@@I@Z` |
| `0x00652750` | 43 | 0.003 | `?_M_destroy_nodes@?$_Deque_base@VPSRequest@@V?$allocator@VPSRequest@@@_STL@@@_STL@@IAEXPAPAVPSRequest@@0@Z` |
| `0x006527D0` | 43 | 0.002 | `?_M_destroy_nodes@?$_Deque_base@VPSResponse@@V?$allocator@VPSResponse@@@_STL@@@_STL@@IAEXPAPAVPSResponse@@0@Z` |
| `0x00655280` | 78 | 0.017 | `??$__destroy@U?$_Deque_iterator@VPSRequest@@U?$_Nonconst_traits@VPSRequest@@@_STL@@@_STL@@VPSRequest@@@_STL@@YAXU?$_Deque_iterator@VPSRequest@@U?$_Nonconst_traits@VPSRequest@@@_STL@@@0@0PAVPSRequest@@@Z` |
| `0x006552F0` | 78 | 0.010 | `??$__destroy@U?$_Deque_iterator@VPSResponse@@U?$_Nonconst_traits@VPSResponse@@@_STL@@@_STL@@VPSResponse@@@_STL@@YAXU?$_Deque_iterator@VPSResponse@@U?$_Nonconst_traits@VPSResponse@@@_STL@@@0@0PAVPSResponse@@@Z` |
| `0x00656C80` | 78 | 0.024 | `??$_Destroy@U?$_Deque_iterator@VPSRequest@@U?$_Nonconst_traits@VPSRequest@@@_STL@@@_STL@@@_STL@@YAXU?$_Deque_iterator@VPSRequest@@U?$_Nonconst_traits@VPSRequest@@@_STL@@@0@0@Z` |
| `0x00656CF0` | 78 | 0.034 | `??$_Destroy@U?$_Deque_iterator@VPSResponse@@U?$_Nonconst_traits@VPSResponse@@@_STL@@@_STL@@@_STL@@YAXU?$_Deque_iterator@VPSResponse@@U?$_Nonconst_traits@VPSResponse@@@_STL@@@0@0@Z` |
| `0x0065EB70` | 49 | 0.011 | `?allocate@?$allocator@VPingRequest@@@_STL@@QAEPAVPingRequest@@IPBX@Z` |
| `0x0065EBB0` | 50 | 0.017 | `?deallocate@?$allocator@VPingRequest@@@_STL@@QAEXPAVPingRequest@@I@Z` |
| `0x0065EBF0` | 46 | 0.143 | `?allocate@?$allocator@PAVPingRequest@@@_STL@@QAEPAPAVPingRequest@@IPBX@Z` |
| `0x0065EC30` | 47 | 0.102 | `?deallocate@?$allocator@PAVPingRequest@@@_STL@@QAEXPAPAVPingRequest@@I@Z` |
| `0x0065EC70` | 49 | 0.108 | `?allocate@?$allocator@VPingResponse@@@_STL@@QAEPAVPingResponse@@IPBX@Z` |
| `0x0065ECB0` | 50 | 0.087 | `?deallocate@?$allocator@VPingResponse@@@_STL@@QAEXPAVPingResponse@@I@Z` |
| `0x0065ECF0` | 46 | 0.176 | `?allocate@?$allocator@PAVPingResponse@@@_STL@@QAEPAPAVPingResponse@@IPBX@Z` |
| `0x0065ED30` | 47 | 0.153 | `?deallocate@?$allocator@PAVPingResponse@@@_STL@@QAEXPAPAVPingResponse@@I@Z` |
| `0x0065EDB0` | 45 | 0.003 | `?_M_destroy_nodes@?$_Deque_base@VPingRequest@@V?$allocator@VPingRequest@@@_STL@@@_STL@@IAEXPAPAVPingRequest@@0@Z` |
| `0x0065EE30` | 45 | 0.001 | `?_M_destroy_nodes@?$_Deque_base@VPingResponse@@V?$allocator@VPingResponse@@@_STL@@@_STL@@IAEXPAPAVPingResponse@@0@Z` |
| `0x0065FD40` | 38 | 0.015 | `?_M_reserve_map_at_back@?$deque@VPingResponse@@V?$allocator@VPingResponse@@@_STL@@@_STL@@IAEXI@Z` |
| `0x006600B0` | 78 | 0.010 | `??$__destroy@U?$_Deque_iterator@VPingRequest@@U?$_Nonconst_traits@VPingRequest@@@_STL@@@_STL@@VPingRequest@@@_STL@@YAXU?$_Deque_iterator@VPingRequest@@U?$_Nonconst_traits@VPingRequest@@@_STL@@@0@0PAVPingRequest@@@Z` |
| `0x00660250` | 78 | 0.010 | `??$_Destroy@U?$_Deque_iterator@VPingRequest@@U?$_Nonconst_traits@VPingRequest@@@_STL@@@_STL@@@_STL@@YAXU?$_Deque_iterator@VPingRequest@@U?$_Nonconst_traits@VPingRequest@@@_STL@@@0@0@Z` |

Identity corrections (old name contradicted by the thunk table, new name confirmed):

- `0x00644510`: `dup_644510` -> `?_M_destroy_nodes@?$_Deque_base@VPeerRequest@@V?$allocator@VPeerRequest@@@_STL@@@_STL@@IAEXPAPAVPeerRequest@@0@Z`
- `0x00644590`: `dup_644590` -> `?_M_destroy_nodes@?$_Deque_base@VPeerResponse@@V?$allocator@VPeerResponse@@@_STL@@@_STL@@IAEXPAPAVPeerResponse@@0@Z`
- `0x00652750`: `dup_652750` -> `?_M_destroy_nodes@?$_Deque_base@VPSRequest@@V?$allocator@VPSRequest@@@_STL@@@_STL@@IAEXPAPAVPSRequest@@0@Z`
- `0x006527D0`: `dup_6527d0` -> `?_M_destroy_nodes@?$_Deque_base@VPSResponse@@V?$allocator@VPSResponse@@@_STL@@@_STL@@IAEXPAPAVPSResponse@@0@Z`

## ScriptEngine's containers: named reveals, unit references, counters and object type lists

`vector<NamedReveal>`, `map<pair<AsciiString, AsciiString>, ObjectID>`, `map<pair<AsciiString, AsciiString>, TCounter>`, `list<pair<AsciiString, ObjectID>>` and `vector<ObjectTypes *>`, all in `0x00337590..0x0034C99B`. ScriptEngine's own members agree: `~ScriptEngine` (`0x003492A0`), `newMap` (`0x00342E40`), `reset` (`0x00348430`) and `DoXfer` (`0x00349B80`) call `_M_erase` at `0x0033D1F0` on the tree `newMap` and `reset` already called the unit reference tree.

| body | size | by chance | name |
|---|---|---|---|
| `0x00337590` | 20 | 0.095 | `??E?$_Rb_tree_iterator@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@UTCounter@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@UTCounter@@@_STL@@@2@@_STL@@QAEAAU01@XZ` |
| `0x003376A0` | 20 | 0.095 | `??E?$_Rb_tree_iterator@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@_STL@@@2@@_STL@@QAEAAU01@XZ` |
| `0x00337B80` | 46 | 0.058 | `?allocate@?$allocator@U?$_List_node@U?$pair@VAsciiString@@W4ObjectID@@@_STL@@@_STL@@@_STL@@QAEPAU?$_List_node@U?$pair@VAsciiString@@W4ObjectID@@@_STL@@@2@IPBX@Z` |
| `0x00337BC0` | 47 | 0.112 | `?deallocate@?$allocator@U?$_List_node@U?$pair@VAsciiString@@W4ObjectID@@@_STL@@@_STL@@@_STL@@QAEXPAU?$_List_node@U?$pair@VAsciiString@@W4ObjectID@@@_STL@@@2@I@Z` |
| `0x00337CB0` | 46 | 0.077 | `?allocate@?$allocator@PAVObjectTypes@@@_STL@@QAEPAPAVObjectTypes@@IPBX@Z` |
| `0x00337CF0` | 47 | 0.064 | `?deallocate@?$allocator@PAVObjectTypes@@@_STL@@QAEXPAPAVObjectTypes@@I@Z` |
| `0x00337D50` | 46 | 0.035 | `?allocate@?$allocator@UNamedReveal@@@_STL@@QAEPAUNamedReveal@@IPBX@Z` |
| `0x00337D90` | 47 | 0.043 | `?deallocate@?$allocator@UNamedReveal@@@_STL@@QAEXPAUNamedReveal@@I@Z` |
| `0x00337EB0` | 47 | 0.009 | `?deallocate@?$allocator@U?$_Rb_tree_node@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@UTCounter@@@_STL@@@_STL@@@_STL@@QAEXPAU?$_Rb_tree_node@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@UTCounter@@@_STL@@@2@I@Z` |
| `0x00337FB0` | 47 | 0.010 | `?deallocate@?$allocator@U?$_Rb_tree_node@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@_STL@@@_STL@@@_STL@@QAEXPAU?$_Rb_tree_node@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@_STL@@@2@I@Z` |
| `0x003382D0` | 46 | 0.047 | `?allocate@?$allocator@U?$_Rb_tree_node@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@UTCounter@@@_STL@@@_STL@@@_STL@@QAEPAU?$_Rb_tree_node@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@UTCounter@@@_STL@@@2@IPBX@Z` |
| `0x00338370` | 46 | 0.036 | `?allocate@?$allocator@U?$_Rb_tree_node@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@_STL@@@_STL@@@_STL@@QAEPAU?$_Rb_tree_node@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@_STL@@@2@IPBX@Z` |
| `0x00338890` | 20 | 0.095 | `??F?$_Rb_tree_iterator@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@UTCounter@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@UTCounter@@@_STL@@@2@@_STL@@QAEAAU01@XZ` |
| `0x00338910` | 20 | 0.095 | `??F?$_Rb_tree_iterator@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@_STL@@@2@@_STL@@QAEAAU01@XZ` |
| `0x0033A060` | 45 | 0.206 | `??1?$_Vector_base@PAVObjectTypes@@V?$allocator@PAVObjectTypes@@@_STL@@@_STL@@QAE@XZ` |
| `0x0033A0A0` | 45 | 0.018 | `??1?$_Vector_base@UNamedReveal@@V?$allocator@UNamedReveal@@@_STL@@@_STL@@QAE@XZ` |
| `0x0033B670` | 18 | 0.002 | `??1?$_Rb_tree_base@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@_STL@@V?$allocator@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@_STL@@@2@@_STL@@QAE@XZ` |
| `0x0033BB30` | 32 | 0.103 | `??$__copy_ptrs@PAUNamedReveal@@PAU1@@_STL@@YAPAUNamedReveal@@PAU1@00ABU__false_type@0@@Z` |
| `0x0033CC10` | 45 | 0.094 | `??1?$vector@PAVObjectTypes@@V?$allocator@PAVObjectTypes@@@_STL@@@_STL@@QAE@XZ` |
| `0x0033CEB0` | 56 | 0.002 | `??0?$_Rb_tree@U?$pair@VAsciiString@@V1@@_STL@@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@2@U?$_Select1st@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@_STL@@@2@U?$less@U?$pair@VAsciiString@@V1@@_STL@@@2@V?$allocator@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@_STL@@@2@@_STL@@QAE@ABU?$less@U?$pair@VAsciiString@@V1@@_STL@@@1@ABV?$allocator@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@_STL@@@1@@Z` |
| `0x0033CFA0` | 45 | 0.112 | `?_M_clear@?$vector@PAVObjectTypes@@V?$allocator@PAVObjectTypes@@@_STL@@@_STL@@IAEXXZ` |
| `0x0033D1F0` | 61 | 0.003 | `?_M_erase@?$_Rb_tree@U?$pair@VAsciiString@@V1@@_STL@@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@2@U?$_Select1st@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@_STL@@@2@U?$less@U?$pair@VAsciiString@@V1@@_STL@@@2@V?$allocator@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@_STL@@@2@@_STL@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@_STL@@@2@@Z` |
| `0x0033D570` | 33 | 0.043 | `??$__destroy_aux@PAUNamedReveal@@@_STL@@YAXPAUNamedReveal@@0ABU__false_type@0@@Z` |
| `0x0033F050` | 51 | 0.037 | `?clear@?$_Rb_tree@U?$pair@VAsciiString@@V1@@_STL@@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@UTCounter@@@2@U?$_Select1st@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@UTCounter@@@_STL@@@2@U?$less@U?$pair@VAsciiString@@V1@@_STL@@@2@V?$allocator@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@UTCounter@@@_STL@@@2@@_STL@@QAEXXZ` |
| `0x0033F0D0` | 51 | 0.074 | `?clear@?$_Rb_tree@U?$pair@VAsciiString@@V1@@_STL@@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@2@U?$_Select1st@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@_STL@@@2@U?$less@U?$pair@VAsciiString@@V1@@_STL@@@2@V?$allocator@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@_STL@@@2@@_STL@@QAEXXZ` |
| `0x0033FC10` | 33 | 0.010 | `??$__destroy@PAUNamedReveal@@U1@@_STL@@YAXPAUNamedReveal@@00@Z` |
| `0x003414C0` | 51 | 0.160 | `?clear@?$map@U?$pair@VAsciiString@@V1@@_STL@@UTCounter@@U?$less@U?$pair@VAsciiString@@V1@@_STL@@@2@V?$allocator@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@UTCounter@@@_STL@@@2@@_STL@@QAEXXZ` |
| `0x003419A0` | 27 | 0.006 | `??1?$_List_base@U?$pair@VAsciiString@@W4ObjectID@@@_STL@@V?$allocator@U?$pair@VAsciiString@@W4ObjectID@@@_STL@@@2@@_STL@@QAE@XZ` |
| `0x00342AA0` | 33 | 0.034 | `??$_Destroy@PAUNamedReveal@@@_STL@@YAXPAUNamedReveal@@0@Z` |
| `0x00342B10` | 21 | 0.304 | `??$find@U?$pair@VAsciiString@@V1@@_STL@@@?$_Rb_tree@U?$pair@VAsciiString@@V1@@_STL@@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@2@U?$_Select1st@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@_STL@@@2@U?$less@U?$pair@VAsciiString@@V1@@_STL@@@2@V?$allocator@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@_STL@@@2@@_STL@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@_STL@@@2@@1@ABU?$pair@VAsciiString@@V1@@1@@Z` |
| `0x00343EF0` | 54 | 0.012 | `??0?$map@U?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@U?$less@U?$pair@VAsciiString@@V1@@_STL@@@2@V?$allocator@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@_STL@@@2@@_STL@@QAE@XZ` |
| `0x00343F40` | 22 | 0.036 | `?insert@?$map@U?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@U?$less@U?$pair@VAsciiString@@V1@@_STL@@@2@V?$allocator@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@_STL@@@2@@_STL@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@_STL@@@2@@_STL@@_N@2@ABU?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@2@@Z` |
| `0x00343F60` | 21 | 0.018 | `?find@?$map@U?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@U?$less@U?$pair@VAsciiString@@V1@@_STL@@@2@V?$allocator@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@_STL@@@2@@_STL@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBU?$pair@VAsciiString@@V1@@_STL@@W4ObjectID@@@_STL@@@2@@2@ABU?$pair@VAsciiString@@V1@@2@@Z` |
| `0x00344240` | 81 | 0.005 | `?_M_clear@?$vector@UNamedReveal@@V?$allocator@UNamedReveal@@@_STL@@@_STL@@IAEXXZ` |
| `0x0034C960` | 59 | 0.002 | `?erase@?$vector@UNamedReveal@@V?$allocator@UNamedReveal@@@_STL@@@_STL@@QAEPAUNamedReveal@@PAU3@@Z` |

## Player maps, special power timers and multiplayer colours

`map<NameKeyType, VeterancyLevel>` is Player's: `Player::init` (`0x000DA610`) and `~Player` (`0x000DD440`) call its `_M_erase`. `list<SpecialPowerReadyTimerType>` sits in `Player.cpp`'s range. `map<int, Player *>` is the score screen's: `grabMultiPlayerInfo` (`0x004E8050`) calls its `_M_erase`. `map<int, MultiplayerColorDefinition>` lies in `0x0008DE90..0x0008EF00`, the range of `INIMultiplayer.cpp`, where three neighbours already carried this map's names.

| body | size | by chance | name |
|---|---|---|---|
| `0x0008DE90` | 20 | 0.213 | `??E?$_Rb_tree_iterator@U?$pair@$$CBHVMultiplayerColorDefinition@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBHVMultiplayerColorDefinition@@@_STL@@@2@@_STL@@QAEAAU01@XZ` |
| `0x0008E000` | 20 | 0.142 | `??F?$_Rb_tree_iterator@U?$pair@$$CBHVMultiplayerColorDefinition@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBHVMultiplayerColorDefinition@@@_STL@@@2@@_STL@@QAEAAU01@XZ` |
| `0x0008E1E0` | 47 | 0.004 | `?deallocate@?$allocator@U?$_Rb_tree_node@U?$pair@$$CBHVMultiplayerColorDefinition@@@_STL@@@_STL@@@_STL@@QAEXPAU?$_Rb_tree_node@U?$pair@$$CBHVMultiplayerColorDefinition@@@_STL@@@2@I@Z` |
| `0x0008E230` | 46 | 0.004 | `?allocate@?$allocator@U?$_Rb_tree_node@U?$pair@$$CBHVMultiplayerColorDefinition@@@_STL@@@_STL@@@_STL@@QAEPAU?$_Rb_tree_node@U?$pair@$$CBHVMultiplayerColorDefinition@@@_STL@@@2@IPBX@Z` |
| `0x0008E450` | 18 | 0.002 | `??1?$_Rb_tree_base@U?$pair@$$CBHVMultiplayerColorDefinition@@@_STL@@V?$allocator@U?$pair@$$CBHVMultiplayerColorDefinition@@@_STL@@@2@@_STL@@QAE@XZ` |
| `0x0008E5E0` | 56 | 0.001 | `??0?$_Rb_tree@HU?$pair@$$CBHVMultiplayerColorDefinition@@@_STL@@U?$_Select1st@U?$pair@$$CBHVMultiplayerColorDefinition@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHVMultiplayerColorDefinition@@@_STL@@@2@@_STL@@QAE@ABU?$less@H@1@ABV?$allocator@U?$pair@$$CBHVMultiplayerColorDefinition@@@_STL@@@1@@Z` |
| `0x0008EF00` | 54 | 0.001 | `??0?$map@HVMultiplayerColorDefinition@@U?$less@H@_STL@@V?$allocator@U?$pair@$$CBHVMultiplayerColorDefinition@@@_STL@@@3@@_STL@@QAE@XZ` |
| `0x000CA570` | 47 | 0.039 | `?deallocate@?$allocator@U?$_List_node@USpecialPowerReadyTimerType@@@_STL@@@_STL@@QAEXPAU?$_List_node@USpecialPowerReadyTimerType@@@2@I@Z` |
| `0x000CA9F0` | 50 | 0.050 | `?deallocate@?$allocator@U?$_Rb_tree_node@U?$pair@$$CBW4NameKeyType@@W4VeterancyLevel@@@_STL@@@_STL@@@_STL@@QAEXPAU?$_Rb_tree_node@U?$pair@$$CBW4NameKeyType@@W4VeterancyLevel@@@_STL@@@2@I@Z` |
| `0x000CAC10` | 46 | 0.027 | `?allocate@?$allocator@U?$_List_node@USpecialPowerReadyTimerType@@@_STL@@@_STL@@QAEPAU?$_List_node@USpecialPowerReadyTimerType@@@2@IPBX@Z` |
| `0x000CAD30` | 49 | 0.018 | `?allocate@?$allocator@U?$_Rb_tree_node@U?$pair@$$CBW4NameKeyType@@W4VeterancyLevel@@@_STL@@@_STL@@@_STL@@QAEPAU?$_Rb_tree_node@U?$pair@$$CBW4NameKeyType@@W4VeterancyLevel@@@_STL@@@2@IPBX@Z` |
| `0x000CCF50` | 53 | 0.023 | `?_M_erase@?$_Rb_tree@W4NameKeyType@@U?$pair@$$CBW4NameKeyType@@W4VeterancyLevel@@@_STL@@U?$_Select1st@U?$pair@$$CBW4NameKeyType@@W4VeterancyLevel@@@_STL@@@3@U?$less@W4NameKeyType@@@3@V?$allocator@U?$pair@$$CBW4NameKeyType@@W4VeterancyLevel@@@_STL@@@3@@_STL@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBW4NameKeyType@@W4VeterancyLevel@@@_STL@@@2@@Z` |
| `0x000CD060` | 49 | 0.009 | `?clear@?$_List_base@USpecialPowerReadyTimerType@@V?$allocator@USpecialPowerReadyTimerType@@@_STL@@@_STL@@QAEXXZ` |
| `0x000CEF20` | 51 | 0.037 | `?clear@?$_Rb_tree@W4NameKeyType@@U?$pair@$$CBW4NameKeyType@@W4VeterancyLevel@@@_STL@@U?$_Select1st@U?$pair@$$CBW4NameKeyType@@W4VeterancyLevel@@@_STL@@@3@U?$less@W4NameKeyType@@@3@V?$allocator@U?$pair@$$CBW4NameKeyType@@W4VeterancyLevel@@@_STL@@@3@@_STL@@QAEXXZ` |
| `0x000CEF60` | 18 | 0.012 | `??1?$_Rb_tree_base@U?$pair@$$CBW4NameKeyType@@W4VeterancyLevel@@@_STL@@V?$allocator@U?$pair@$$CBW4NameKeyType@@W4VeterancyLevel@@@_STL@@@2@@_STL@@QAE@XZ` |
| `0x000CF380` | 66 | 0.001 | `??1?$_List_base@USpecialPowerReadyTimerType@@V?$allocator@USpecialPowerReadyTimerType@@@_STL@@@_STL@@QAE@XZ` |
| `0x000D03F0` | 51 | 0.173 | `?clear@?$map@W4NameKeyType@@W4VeterancyLevel@@U?$less@W4NameKeyType@@@_STL@@V?$allocator@U?$pair@$$CBW4NameKeyType@@W4VeterancyLevel@@@_STL@@@4@@_STL@@QAEXXZ` |
| `0x000D0970` | 56 | 0.062 | `??0?$_Rb_tree@W4NameKeyType@@U?$pair@$$CBW4NameKeyType@@W4VeterancyLevel@@@_STL@@U?$_Select1st@U?$pair@$$CBW4NameKeyType@@W4VeterancyLevel@@@_STL@@@3@U?$less@W4NameKeyType@@@3@V?$allocator@U?$pair@$$CBW4NameKeyType@@W4VeterancyLevel@@@_STL@@@3@@_STL@@QAE@ABU?$less@W4NameKeyType@@@1@ABV?$allocator@U?$pair@$$CBW4NameKeyType@@W4VeterancyLevel@@@_STL@@@1@@Z` |
| `0x000D30B0` | 54 | 0.006 | `??0?$map@W4NameKeyType@@W4VeterancyLevel@@U?$less@W4NameKeyType@@@_STL@@V?$allocator@U?$pair@$$CBW4NameKeyType@@W4VeterancyLevel@@@_STL@@@4@@_STL@@QAE@XZ` |
| `0x004E29E0` | 20 | 0.379 | `??F?$_Rb_tree_iterator@U?$pair@$$CBHPAVPlayer@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBHPAVPlayer@@@_STL@@@2@@_STL@@QAEAAU01@XZ` |
| `0x004E2B70` | 20 | 0.142 | `??E?$_Rb_tree_iterator@U?$pair@$$CBHPAVPlayer@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBHPAVPlayer@@@_STL@@@2@@_STL@@QAEAAU01@XZ` |
| `0x004E2F10` | 20 | 0.142 | `??E?$reverse_iterator@U?$_Rb_tree_iterator@U?$pair@$$CBHPAVPlayer@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBHPAVPlayer@@@_STL@@@2@@_STL@@@_STL@@QAEAAV01@XZ` |
| `0x004E2FC0` | 50 | 0.013 | `?deallocate@?$allocator@U?$_Rb_tree_node@U?$pair@$$CBHPAVPlayer@@@_STL@@@_STL@@@_STL@@QAEXPAU?$_Rb_tree_node@U?$pair@$$CBHPAVPlayer@@@_STL@@@2@I@Z` |
| `0x004E3010` | 49 | 0.036 | `?allocate@?$allocator@U?$_Rb_tree_node@U?$pair@$$CBHPAVPlayer@@@_STL@@@_STL@@@_STL@@QAEPAU?$_Rb_tree_node@U?$pair@$$CBHPAVPlayer@@@_STL@@@2@IPBX@Z` |
| `0x004E3060` | 53 | 0.031 | `?_M_erase@?$_Rb_tree@HU?$pair@$$CBHPAVPlayer@@@_STL@@U?$_Select1st@U?$pair@$$CBHPAVPlayer@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHPAVPlayer@@@_STL@@@2@@_STL@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBHPAVPlayer@@@_STL@@@2@@Z` |
| `0x004E45F0` | 51 | 0.136 | `?clear@?$_Rb_tree@HU?$pair@$$CBHPAVPlayer@@@_STL@@U?$_Select1st@U?$pair@$$CBHPAVPlayer@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHPAVPlayer@@@_STL@@@2@@_STL@@QAEXXZ` |
| `0x004E4630` | 18 | 0.018 | `??1?$_Rb_tree_base@U?$pair@$$CBHPAVPlayer@@@_STL@@V?$allocator@U?$pair@$$CBHPAVPlayer@@@_STL@@@2@@_STL@@QAE@XZ` |
| `0x004E4C90` | 51 | 0.086 | `?clear@?$map@HPAVPlayer@@U?$less@H@_STL@@V?$allocator@U?$pair@$$CBHPAVPlayer@@@_STL@@@3@@_STL@@QAEXXZ` |
| `0x004E4D90` | 56 | 0.011 | `??0?$_Rb_tree@HU?$pair@$$CBHPAVPlayer@@@_STL@@U?$_Select1st@U?$pair@$$CBHPAVPlayer@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHPAVPlayer@@@_STL@@@2@@_STL@@QAE@ABU?$less@H@1@ABV?$allocator@U?$pair@$$CBHPAVPlayer@@@_STL@@@1@@Z` |
| `0x004E50A0` | 54 | 0.061 | `??0?$map@HPAVPlayer@@U?$less@H@_STL@@V?$allocator@U?$pair@$$CBHPAVPlayer@@@_STL@@@3@@_STL@@QAE@XZ` |

## The ladder containers: `map<long, LadderPref>`, `set<const LadderInfo *>` and `list<LadderInfo *>`

`map<long, LadderPref>` lies in `0x000A89A0..0x000ABC16`, beside LadderPreferences' own bodies; `LadderPreferences::loadProfile` (`0x000AE0A0`) and the matched tree destructor (`0x000AB020`) call its `_M_erase` at `0x000AA760`. The set of ladder pointers lies in `0x004D41B0..0x004D4E66` with the custom ladder combo box, and the list in `0x0062A230..0x0062A4FA` with the ladder definitions.

| body | size | by chance | name |
|---|---|---|---|
| `0x000A89A0` | 20 | 0.284 | `??E?$_Rb_tree_iterator@U?$pair@$$CBJVLadderPref@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBJVLadderPref@@@_STL@@@2@@_STL@@QAEAAU01@XZ` |
| `0x000A8C80` | 20 | 0.403 | `??F?$_Rb_tree_iterator@U?$pair@$$CBJVLadderPref@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBJVLadderPref@@@_STL@@@2@@_STL@@QAEAAU01@XZ` |
| `0x000A8E40` | 50 | 0.016 | `?deallocate@?$allocator@U?$_Rb_tree_node@U?$pair@$$CBJVLadderPref@@@_STL@@@_STL@@@_STL@@QAEXPAU?$_Rb_tree_node@U?$pair@$$CBJVLadderPref@@@_STL@@@2@I@Z` |
| `0x000A8F30` | 49 | 0.030 | `?allocate@?$allocator@U?$_Rb_tree_node@U?$pair@$$CBJVLadderPref@@@_STL@@@_STL@@@_STL@@QAEPAU?$_Rb_tree_node@U?$pair@$$CBJVLadderPref@@@_STL@@@2@IPBX@Z` |
| `0x000A9D00` | 18 | 0.002 | `??1?$_Rb_tree_base@U?$pair@$$CBJVLadderPref@@@_STL@@V?$allocator@U?$pair@$$CBJVLadderPref@@@_STL@@@2@@_STL@@QAE@XZ` |
| `0x000A9F30` | 29 | 0.030 | `??0?$pair@$$CBJVLadderPref@@@_STL@@QAE@ABU01@@Z` |
| `0x000AA110` | 56 | 0.004 | `??0?$_Rb_tree@JU?$pair@$$CBJVLadderPref@@@_STL@@U?$_Select1st@U?$pair@$$CBJVLadderPref@@@_STL@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVLadderPref@@@_STL@@@2@@_STL@@QAE@ABU?$less@J@1@ABV?$allocator@U?$pair@$$CBJVLadderPref@@@_STL@@@1@@Z` |
| `0x000AA6C0` | 68 | 0.001 | `?erase@?$_Rb_tree@JU?$pair@$$CBJVLadderPref@@@_STL@@U?$_Select1st@U?$pair@$$CBJVLadderPref@@@_STL@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVLadderPref@@@_STL@@@2@@_STL@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CBJVLadderPref@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBJVLadderPref@@@_STL@@@2@@2@@Z` |
| `0x000AA760` | 61 | 0.001 | `?_M_erase@?$_Rb_tree@JU?$pair@$$CBJVLadderPref@@@_STL@@U?$_Select1st@U?$pair@$$CBJVLadderPref@@@_STL@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVLadderPref@@@_STL@@@2@@_STL@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBJVLadderPref@@@_STL@@@2@@Z` |
| `0x000AAB60` | 68 | 0.002 | `?erase@?$map@JVLadderPref@@U?$less@J@_STL@@V?$allocator@U?$pair@$$CBJVLadderPref@@@_STL@@@3@@_STL@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CBJVLadderPref@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBJVLadderPref@@@_STL@@@2@@2@@Z` |
| `0x000AAFE0` | 51 | 0.049 | `?clear@?$map@JVLadderPref@@U?$less@J@_STL@@V?$allocator@U?$pair@$$CBJVLadderPref@@@_STL@@@3@@_STL@@QAEXXZ` |
| `0x000ABBE0` | 54 | 0.003 | `??0?$map@JVLadderPref@@U?$less@J@_STL@@V?$allocator@U?$pair@$$CBJVLadderPref@@@_STL@@@3@@_STL@@QAE@XZ` |
| `0x004D41B0` | 20 | 0.047 | `??F?$_Rb_tree_iterator@PBVLadderInfo@@U?$_Nonconst_traits@PBVLadderInfo@@@_STL@@@_STL@@QAEAAU01@XZ` |
| `0x004D4510` | 50 | 0.064 | `?deallocate@?$allocator@U?$_Rb_tree_node@PBVLadderInfo@@@_STL@@@_STL@@QAEXPAU?$_Rb_tree_node@PBVLadderInfo@@@2@I@Z` |
| `0x004D4560` | 49 | 0.062 | `?allocate@?$allocator@U?$_Rb_tree_node@PBVLadderInfo@@@_STL@@@_STL@@QAEPAU?$_Rb_tree_node@PBVLadderInfo@@@2@IPBX@Z` |
| `0x004D4990` | 18 | 0.007 | `??1?$_Rb_tree_base@PBVLadderInfo@@V?$allocator@PBVLadderInfo@@@_STL@@@_STL@@QAE@XZ` |
| `0x004D4C70` | 56 | 0.005 | `??0?$_Rb_tree@PBVLadderInfo@@PBV1@U?$_Identity@PBVLadderInfo@@@_STL@@U?$less@PBVLadderInfo@@@3@V?$allocator@PBVLadderInfo@@@3@@_STL@@QAE@ABU?$less@PBVLadderInfo@@@1@ABV?$allocator@PBVLadderInfo@@@1@@Z` |
| `0x004D4D80` | 22 | 0.022 | `??$find@PBVLadderInfo@@@?$set@PBVLadderInfo@@U?$less@PBVLadderInfo@@@_STL@@V?$allocator@PBVLadderInfo@@@3@@_STL@@QBE?AU?$_Rb_tree_iterator@PBVLadderInfo@@U?$_Const_traits@PBVLadderInfo@@@_STL@@@1@ABQBVLadderInfo@@@Z` |
| `0x004D4E30` | 54 | 0.016 | `??0?$set@PBVLadderInfo@@U?$less@PBVLadderInfo@@@_STL@@V?$allocator@PBVLadderInfo@@@3@@_STL@@QAE@XZ` |
| `0x0062A230` | 49 | 0.237 | `?allocate@?$allocator@U?$_List_node@PAVLadderInfo@@@_STL@@@_STL@@QAEPAU?$_List_node@PAVLadderInfo@@@2@IPBX@Z` |
| `0x0062A270` | 50 | 0.034 | `?deallocate@?$allocator@U?$_List_node@PAVLadderInfo@@@_STL@@@_STL@@QAEXPAU?$_List_node@PAVLadderInfo@@@2@I@Z` |
| `0x0062A2B0` | 49 | 0.039 | `?clear@?$_List_base@PAVLadderInfo@@V?$allocator@PAVLadderInfo@@@_STL@@@_STL@@QAEXXZ` |
| `0x0062A330` | 36 | 0.008 | `?erase@?$list@PAVLadderInfo@@V?$allocator@PAVLadderInfo@@@_STL@@@_STL@@QAE?AU?$_List_iterator@PAVLadderInfo@@U?$_Nonconst_traits@PAVLadderInfo@@@_STL@@@2@U32@@Z` |
| `0x0062A400` | 28 | 0.029 | `?_M_create_node@?$list@PAVLadderInfo@@V?$allocator@PAVLadderInfo@@@_STL@@@_STL@@IAEPAU?$_List_node@PAVLadderInfo@@@2@ABQAVLadderInfo@@@Z` |
| `0x0062A4B0` | 32 | 0.015 | `??0?$list@PAVLadderInfo@@V?$allocator@PAVLadderInfo@@@_STL@@@_STL@@QAE@ABV?$allocator@PAVLadderInfo@@@1@@Z` |
| `0x0062A4E0` | 26 | 0.004 | `?pop_front@?$list@PAVLadderInfo@@V?$allocator@PAVLadderInfo@@@_STL@@@_STL@@QAEXXZ` |

## The lobby's room and buddy containers

`map<int, BuddyInfo>` sits with the buddy overlay (`0x004E9D80..0x004EBC83`), `set<GameSpyStagingRoom *>` with the custom match screen and the lobby utilities, and `map<int, GameSpyGroupRoom>` and `map<int, GameSpyStagingRoom *>` with `PeerDefs.cpp` (`0x00630BF0..0x00635416`).

| body | size | by chance | name |
|---|---|---|---|
| `0x004E9D80` | 20 | 0.047 | `??E?$_Rb_tree_iterator@U?$pair@$$CBHVBuddyInfo@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBHVBuddyInfo@@@_STL@@@2@@_STL@@QAEAAU01@XZ` |
| `0x004E9E50` | 28 | 0.005 | `??E?$_Rb_tree_iterator@U?$pair@$$CBHVBuddyInfo@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBHVBuddyInfo@@@_STL@@@2@@_STL@@QAE?AU01@H@Z` |
| `0x004E9F00` | 41 | 0.031 | `??$__distance@U?$_Rb_tree_iterator@U?$pair@$$CBHVBuddyInfo@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBHVBuddyInfo@@@_STL@@@2@@_STL@@@_STL@@YAHABU?$_Rb_tree_iterator@U?$pair@$$CBHVBuddyInfo@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBHVBuddyInfo@@@_STL@@@2@@0@0ABUinput_iterator_tag@0@@Z` |
| `0x004EA1F0` | 30 | 0.012 | `??0?$pair@$$CBHVBuddyInfo@@@_STL@@QAE@ABHABVBuddyInfo@@@Z` |
| `0x004EA300` | 50 | 0.008 | `?deallocate@?$allocator@U?$_Rb_tree_node@U?$pair@$$CBHVBuddyInfo@@@_STL@@@_STL@@@_STL@@QAEXPAU?$_Rb_tree_node@U?$pair@$$CBHVBuddyInfo@@@_STL@@@2@I@Z` |
| `0x004EA340` | 41 | 0.024 | `??$distance@U?$_Rb_tree_iterator@U?$pair@$$CBHVBuddyInfo@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBHVBuddyInfo@@@_STL@@@2@@_STL@@@_STL@@YAHABU?$_Rb_tree_iterator@U?$pair@$$CBHVBuddyInfo@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBHVBuddyInfo@@@_STL@@@2@@0@0@Z` |
| `0x004EA3E0` | 49 | 0.002 | `?allocate@?$allocator@U?$_Rb_tree_node@U?$pair@$$CBHVBuddyInfo@@@_STL@@@_STL@@@_STL@@QAEPAU?$_Rb_tree_node@U?$pair@$$CBHVBuddyInfo@@@_STL@@@2@IPBX@Z` |
| `0x004EA420` | 29 | 0.011 | `??0?$pair@$$CBHVBuddyInfo@@@_STL@@QAE@ABU01@@Z` |
| `0x004EBB60` | 22 | 0.029 | `?find@?$map@HVGameSpyGroupRoom@@U?$less@H@_STL@@V?$allocator@U?$pair@$$CBHVGameSpyGroupRoom@@@_STL@@@3@@_STL@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBHVGameSpyGroupRoom@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBHVGameSpyGroupRoom@@@_STL@@@2@@2@ABH@Z` |
| `0x004EBC50` | 51 | 0.099 | `?clear@?$_Rb_tree@HU?$pair@$$CBHVBuddyInfo@@@_STL@@U?$_Select1st@U?$pair@$$CBHVBuddyInfo@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHVBuddyInfo@@@_STL@@@2@@_STL@@QAEXXZ` |
| `0x00537E10` | 20 | 0.213 | `??E?$_Rb_tree_iterator@U?$pair@$$CBHPAVGameSpyStagingRoom@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBHPAVGameSpyStagingRoom@@@_STL@@@2@@_STL@@QAEAAU01@XZ` |
| `0x00537E40` | 20 | 0.213 | `??E?$_Rb_tree_iterator@PAVGameSpyStagingRoom@@U?$_Const_traits@PAVGameSpyStagingRoom@@@_STL@@@_STL@@QAEAAU01@XZ` |
| `0x005389A0` | 50 | 0.023 | `?deallocate@?$allocator@U?$_Rb_tree_node@PAVGameSpyStagingRoom@@@_STL@@@_STL@@QAEXPAU?$_Rb_tree_node@PAVGameSpyStagingRoom@@@2@I@Z` |
| `0x005389F0` | 49 | 0.028 | `?allocate@?$allocator@U?$_Rb_tree_node@PAVGameSpyStagingRoom@@@_STL@@@_STL@@QAEPAU?$_Rb_tree_node@PAVGameSpyStagingRoom@@@2@IPBX@Z` |
| `0x00539450` | 18 | 0.010 | `??1?$_Rb_tree_base@PAVGameSpyStagingRoom@@V?$allocator@PAVGameSpyStagingRoom@@@_STL@@@_STL@@QAE@XZ` |
| `0x0062C700` | 20 | 0.142 | `??F?$_Rb_tree_iterator@PAVGameSpyStagingRoom@@U?$_Nonconst_traits@PAVGameSpyStagingRoom@@@_STL@@@_STL@@QAEAAU01@XZ` |
| `0x0062CB10` | 56 | 0.019 | `??0?$_Rb_tree@PAVGameSpyStagingRoom@@PAV1@U?$_Identity@PAVGameSpyStagingRoom@@@_STL@@U?$less@PAVGameSpyStagingRoom@@@3@V?$allocator@PAVGameSpyStagingRoom@@@3@@_STL@@QAE@ABU?$less@PAVGameSpyStagingRoom@@@1@ABV?$allocator@PAVGameSpyStagingRoom@@@1@@Z` |
| `0x0062CC50` | 54 | 0.012 | `??0?$set@PAVGameSpyStagingRoom@@U?$less@PAVGameSpyStagingRoom@@@_STL@@V?$allocator@PAVGameSpyStagingRoom@@@3@@_STL@@QAE@XZ` |
| `0x00630BF0` | 20 | 0.071 | `??F?$_Rb_tree_iterator@U?$pair@$$CBHPAVGameSpyStagingRoom@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBHPAVGameSpyStagingRoom@@@_STL@@@2@@_STL@@QAEAAU01@XZ` |
| `0x00630C30` | 20 | 0.047 | `??F?$_Rb_tree_iterator@U?$pair@$$CBHVGameSpyGroupRoom@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBHVGameSpyGroupRoom@@@_STL@@@2@@_STL@@QAEAAU01@XZ` |
| `0x00630F10` | 47 | 0.008 | `?deallocate@?$allocator@U?$_Rb_tree_node@U?$pair@$$CBHVGameSpyGroupRoom@@@_STL@@@_STL@@@_STL@@QAEXPAU?$_Rb_tree_node@U?$pair@$$CBHVGameSpyGroupRoom@@@_STL@@@2@I@Z` |
| `0x00630F70` | 50 | 0.013 | `?deallocate@?$allocator@U?$_Rb_tree_node@U?$pair@$$CBHPAVGameSpyStagingRoom@@@_STL@@@_STL@@@_STL@@QAEXPAU?$_Rb_tree_node@U?$pair@$$CBHPAVGameSpyStagingRoom@@@_STL@@@2@I@Z` |
| `0x00631040` | 46 | 0.005 | `?allocate@?$allocator@U?$_Rb_tree_node@U?$pair@$$CBHVGameSpyGroupRoom@@@_STL@@@_STL@@@_STL@@QAEPAU?$_Rb_tree_node@U?$pair@$$CBHVGameSpyGroupRoom@@@_STL@@@2@IPBX@Z` |
| `0x00631090` | 49 | 0.055 | `?allocate@?$allocator@U?$_Rb_tree_node@U?$pair@$$CBHPAVGameSpyStagingRoom@@@_STL@@@_STL@@@_STL@@QAEPAU?$_Rb_tree_node@U?$pair@$$CBHPAVGameSpyStagingRoom@@@_STL@@@2@IPBX@Z` |
| `0x00631980` | 18 | 0.001 | `??1?$_Rb_tree_base@U?$pair@$$CBHVGameSpyGroupRoom@@@_STL@@V?$allocator@U?$pair@$$CBHVGameSpyGroupRoom@@@_STL@@@2@@_STL@@QAE@XZ` |
| `0x006319A0` | 52 | 0.007 | `?erase@?$_Rb_tree@HU?$pair@$$CBHPAVGameSpyStagingRoom@@@_STL@@U?$_Select1st@U?$pair@$$CBHPAVGameSpyStagingRoom@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHPAVGameSpyStagingRoom@@@_STL@@@2@@_STL@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CBHPAVGameSpyStagingRoom@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBHPAVGameSpyStagingRoom@@@_STL@@@2@@2@@Z` |
| `0x00631A30` | 18 | 0.051 | `??1?$_Rb_tree_base@U?$pair@$$CBHPAVGameSpyStagingRoom@@@_STL@@V?$allocator@U?$pair@$$CBHPAVGameSpyStagingRoom@@@_STL@@@2@@_STL@@QAE@XZ` |
| `0x00631A50` | 18 | 0.003 | `??1?$_Rb_tree_base@U?$pair@$$CBHVBuddyInfo@@@_STL@@V?$allocator@U?$pair@$$CBHVBuddyInfo@@@_STL@@@2@@_STL@@QAE@XZ` |
| `0x00631AF0` | 30 | 0.011 | `??0?$pair@$$CBHVGameSpyGroupRoom@@@_STL@@QAE@ABHABVGameSpyGroupRoom@@@Z` |
| `0x00631F20` | 29 | 0.068 | `??0?$pair@$$CBHVGameSpyGroupRoom@@@_STL@@QAE@ABU01@@Z` |
| `0x00632020` | 52 | 0.008 | `?erase@?$map@HPAVGameSpyStagingRoom@@U?$less@H@_STL@@V?$allocator@U?$pair@$$CBHPAVGameSpyStagingRoom@@@_STL@@@3@@_STL@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CBHPAVGameSpyStagingRoom@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBHPAVGameSpyStagingRoom@@@_STL@@@2@@2@@Z` |
| `0x006321D0` | 56 | 0.001 | `??0?$_Rb_tree@HU?$pair@$$CBHVGameSpyGroupRoom@@@_STL@@U?$_Select1st@U?$pair@$$CBHVGameSpyGroupRoom@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHVGameSpyGroupRoom@@@_STL@@@2@@_STL@@QAE@ABU?$less@H@1@ABV?$allocator@U?$pair@$$CBHVGameSpyGroupRoom@@@_STL@@@1@@Z` |
| `0x00632220` | 56 | 0.017 | `??0?$_Rb_tree@HU?$pair@$$CBHPAVGameSpyStagingRoom@@@_STL@@U?$_Select1st@U?$pair@$$CBHPAVGameSpyStagingRoom@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHPAVGameSpyStagingRoom@@@_STL@@@2@@_STL@@QAE@ABU?$less@H@1@ABV?$allocator@U?$pair@$$CBHPAVGameSpyStagingRoom@@@_STL@@@1@@Z` |
| `0x00632D60` | 54 | 0.022 | `??0?$map@HPAVGameSpyStagingRoom@@U?$less@H@_STL@@V?$allocator@U?$pair@$$CBHPAVGameSpyStagingRoom@@@_STL@@@3@@_STL@@QAE@XZ` |
| `0x006336F0` | 51 | 0.074 | `?clear@?$_Rb_tree@HU?$pair@$$CBHVGameSpyGroupRoom@@@_STL@@U?$_Select1st@U?$pair@$$CBHVGameSpyGroupRoom@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHVGameSpyGroupRoom@@@_STL@@@2@@_STL@@QAEXXZ` |
| `0x006353E0` | 54 | 0.002 | `??0?$map@HVGameSpyGroupRoom@@U?$less@H@_STL@@V?$allocator@U?$pair@$$CBHVGameSpyGroupRoom@@@_STL@@@3@@_STL@@QAE@XZ` |

## Object id, relationship, waypoint and language filter containers

`hash_map<int, Relationship>` and `hash_map<unsigned, Relationship>` are Player's and Team's: `Player::removeTeamRelationship` (`0x000D4200`), `Player::initFromDict` (`0x000DB020`), `Team::removeOverrideTeamRelationship` (`0x000F2530`) and `Team::removeOverridePlayerRelationship` (`0x000F25D0`) call their `clear`. `TunnelTracker::onTunnelDestroyed` (`0x000F8C20`) calls `list<ObjectID>::remove`. The vectors of object id pairs sit with the partition solver, the waypoint maps with the pathfinder and the word map with the language filter.

| body | size | by chance | name |
|---|---|---|---|
| `0x00095170` | 46 | 0.047 | `?allocate@?$allocator@U?$pair@W4ObjectID@@I@_STL@@@_STL@@QAEPAU?$pair@W4ObjectID@@I@2@IPBX@Z` |
| `0x000951B0` | 47 | 0.070 | `?deallocate@?$allocator@U?$pair@W4ObjectID@@I@_STL@@@_STL@@QAEXPAU?$pair@W4ObjectID@@I@2@I@Z` |
| `0x000951F0` | 46 | 0.011 | `?allocate@?$allocator@U?$pair@W4ObjectID@@W41@@_STL@@@_STL@@QAEPAU?$pair@W4ObjectID@@W41@@2@IPBX@Z` |
| `0x00095670` | 45 | 0.123 | `??1?$_Vector_base@U?$pair@W4ObjectID@@I@_STL@@V?$allocator@U?$pair@W4ObjectID@@I@_STL@@@2@@_STL@@QAE@XZ` |
| `0x000956E0` | 45 | 0.112 | `??1?$_Vector_base@U?$pair@W4ObjectID@@W41@@_STL@@V?$allocator@U?$pair@W4ObjectID@@W41@@_STL@@@2@@_STL@@QAE@XZ` |
| `0x00095B00` | 45 | 0.078 | `?_M_clear@?$vector@U?$pair@W4ObjectID@@I@_STL@@V?$allocator@U?$pair@W4ObjectID@@I@_STL@@@2@@_STL@@IAEXXZ` |
| `0x00095C20` | 45 | 0.134 | `??1?$vector@U?$pair@W4ObjectID@@I@_STL@@V?$allocator@U?$pair@W4ObjectID@@I@_STL@@@2@@_STL@@QAE@XZ` |
| `0x00095C60` | 45 | 0.457 | `??1?$vector@U?$pair@W4ObjectID@@W41@@_STL@@V?$allocator@U?$pair@W4ObjectID@@W41@@_STL@@@2@@_STL@@QAE@XZ` |
| `0x00095CF0` | 45 | 0.033 | `?_M_clear@?$vector@U?$pair@W4ObjectID@@W41@@_STL@@V?$allocator@U?$pair@W4ObjectID@@W41@@_STL@@@2@@_STL@@IAEXXZ` |
| `0x000CA7F0` | 46 | 0.110 | `?allocate@?$allocator@W4ObjectID@@@_STL@@QAEPAW4ObjectID@@IPBX@Z` |
| `0x000CA830` | 47 | 0.343 | `?deallocate@?$allocator@W4ObjectID@@@_STL@@QAEXPAW4ObjectID@@I@Z` |
| `0x000CB3E0` | 49 | 0.183 | `?allocate@?$allocator@U?$_Hashtable_node@U?$pair@$$CBIW4Relationship@@@_STL@@@_STL@@@_STL@@QAEPAU?$_Hashtable_node@U?$pair@$$CBIW4Relationship@@@_STL@@@2@IPBX@Z` |
| `0x000CB420` | 50 | 0.113 | `?deallocate@?$allocator@U?$_Hashtable_node@U?$pair@$$CBIW4Relationship@@@_STL@@@_STL@@@_STL@@QAEXPAU?$_Hashtable_node@U?$pair@$$CBIW4Relationship@@@_STL@@@2@I@Z` |
| `0x000CB4F0` | 49 | 0.086 | `?allocate@?$allocator@U?$_Hashtable_node@U?$pair@$$CBHW4Relationship@@@_STL@@@_STL@@@_STL@@QAEPAU?$_Hashtable_node@U?$pair@$$CBHW4Relationship@@@_STL@@@2@IPBX@Z` |
| `0x000CB530` | 50 | 0.056 | `?deallocate@?$allocator@U?$_Hashtable_node@U?$pair@$$CBHW4Relationship@@@_STL@@@_STL@@@_STL@@QAEXPAU?$_Hashtable_node@U?$pair@$$CBHW4Relationship@@@_STL@@@2@I@Z` |
| `0x000CC7F0` | 45 | 0.056 | `??1?$_Vector_base@W4ObjectID@@V?$allocator@W4ObjectID@@@_STL@@@_STL@@QAE@XZ` |
| `0x000CD210` | 22 | 0.011 | `?_M_delete_node@?$hashtable@U?$pair@$$CBIW4Relationship@@@_STL@@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIW4Relationship@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIW4Relationship@@@_STL@@@2@@_STL@@AAEXPAU?$_Hashtable_node@U?$pair@$$CBIW4Relationship@@@_STL@@@2@@Z` |
| `0x000CD230` | 22 | 0.030 | `?_M_delete_node@?$hashtable@U?$pair@$$CBHW4Relationship@@@_STL@@HU?$hash@H@2@U?$_Select1st@U?$pair@$$CBHW4Relationship@@@_STL@@@2@U?$equal_to@H@2@V?$allocator@U?$pair@$$CBHW4Relationship@@@_STL@@@2@@_STL@@AAEXPAU?$_Hashtable_node@U?$pair@$$CBHW4Relationship@@@_STL@@@2@@Z` |
| `0x000CF4A0` | 86 | 0.020 | `?clear@?$hashtable@U?$pair@$$CBIW4Relationship@@@_STL@@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIW4Relationship@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIW4Relationship@@@_STL@@@2@@_STL@@QAEXXZ` |
| `0x000CF510` | 86 | 0.006 | `?clear@?$hashtable@U?$pair@$$CBHW4Relationship@@@_STL@@HU?$hash@H@2@U?$_Select1st@U?$pair@$$CBHW4Relationship@@@_STL@@@2@U?$equal_to@H@2@V?$allocator@U?$pair@$$CBHW4Relationship@@@_STL@@@2@@_STL@@QAEXXZ` |
| `0x000D0AE0` | 124 | 0.007 | `?erase@?$hashtable@U?$pair@$$CBIW4Relationship@@@_STL@@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIW4Relationship@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIW4Relationship@@@_STL@@@2@@_STL@@QAEXABU?$_Ht_iterator@U?$pair@$$CBIW4Relationship@@@_STL@@U?$_Const_traits@U?$pair@$$CBIW4Relationship@@@_STL@@@2@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIW4Relationship@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIW4Relationship@@@_STL@@@2@@2@@Z` |
| `0x000E5C60` | 50 | 0.023 | `?deallocate@?$allocator@U?$_List_node@W4ObjectID@@@_STL@@@_STL@@QAEXPAU?$_List_node@W4ObjectID@@@2@I@Z` |
| `0x000E5CD0` | 49 | 0.097 | `?allocate@?$allocator@U?$_List_node@W4ObjectID@@@_STL@@@_STL@@QAEPAU?$_List_node@W4ObjectID@@@2@IPBX@Z` |
| `0x000E5DB0` | 36 | 0.008 | `?erase@?$list@W4ObjectID@@V?$allocator@W4ObjectID@@@_STL@@@_STL@@QAE?AU?$_List_iterator@W4ObjectID@@U?$_Nonconst_traits@W4ObjectID@@@_STL@@@2@U32@@Z` |
| `0x000E5ED0` | 28 | 0.021 | `?_M_create_node@?$list@W4ObjectID@@V?$allocator@W4ObjectID@@@_STL@@@_STL@@IAEPAU?$_List_node@W4ObjectID@@@2@ABW4ObjectID@@@Z` |
| `0x000E5FE0` | 32 | 0.021 | `??0?$list@W4ObjectID@@V?$allocator@W4ObjectID@@@_STL@@@_STL@@QAE@ABV?$allocator@W4ObjectID@@@1@@Z` |
| `0x000F1AB0` | 17 | 0.015 | `?begin@?$hash_map@IW4Relationship@@U?$hash@I@_STL@@U?$equal_to@I@3@V?$allocator@U?$pair@$$CBIW4Relationship@@@_STL@@@3@@_STL@@QAE?AU?$_Ht_iterator@U?$pair@$$CBIW4Relationship@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBIW4Relationship@@@_STL@@@2@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIW4Relationship@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIW4Relationship@@@_STL@@@2@@2@XZ` |
| `0x000F8910` | 56 | 0.004 | `?remove@?$list@W4ObjectID@@V?$allocator@W4ObjectID@@@_STL@@@_STL@@QAEXABW4ObjectID@@@Z` |
| `0x0021A8A0` | 46 | 0.018 | `?allocate@?$allocator@U?$_List_node@U?$pair@W4ObjectID@@W41@@_STL@@@_STL@@@_STL@@QAEPAU?$_List_node@U?$pair@W4ObjectID@@W41@@_STL@@@2@IPBX@Z` |
| `0x00221FD0` | 49 | 0.030 | `?allocate@?$allocator@U?$_Rb_tree_node@U?$pair@$$CBW4ObjectID@@H@_STL@@@_STL@@@_STL@@QAEPAU?$_Rb_tree_node@U?$pair@$$CBW4ObjectID@@H@_STL@@@2@IPBX@Z` |
| `0x003D6A60` | 50 | 0.044 | `?deallocate@?$allocator@U?$_Rb_tree_node@U?$pair@$$CBHPAVWaypoint@@@_STL@@@_STL@@@_STL@@QAEXPAU?$_Rb_tree_node@U?$pair@$$CBHPAVWaypoint@@@_STL@@@2@I@Z` |
| `0x003DB260` | 18 | 0.012 | `??1?$_Rb_tree_base@U?$pair@$$CBHPAVWaypoint@@@_STL@@V?$allocator@U?$pair@$$CBHPAVWaypoint@@@_STL@@@2@@_STL@@QAE@XZ` |
| `0x003DBC10` | 56 | 0.025 | `??0?$_Rb_tree@HU?$pair@$$CBHPAVWaypoint@@@_STL@@U?$_Select1st@U?$pair@$$CBHPAVWaypoint@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHPAVWaypoint@@@_STL@@@2@@_STL@@QAE@ABU?$less@H@1@ABV?$allocator@U?$pair@$$CBHPAVWaypoint@@@_STL@@@1@@Z` |
| `0x003DBC60` | 56 | 0.025 | `??0?$_Rb_tree@PAVWaypoint@@U?$pair@QAVWaypoint@@H@_STL@@U?$_Select1st@U?$pair@QAVWaypoint@@H@_STL@@@3@U?$less@PAVWaypoint@@@3@V?$allocator@U?$pair@QAVWaypoint@@H@_STL@@@3@@_STL@@QAE@ABU?$less@PAVWaypoint@@@1@ABV?$allocator@U?$pair@QAVWaypoint@@H@_STL@@@1@@Z` |
| `0x003DDE60` | 54 | 0.035 | `??0?$multimap@HPAVWaypoint@@U?$less@H@_STL@@V?$allocator@U?$pair@$$CBHPAVWaypoint@@@_STL@@@3@@_STL@@QAE@XZ` |
| `0x003DDEB0` | 54 | 0.067 | `??0?$map@PAVWaypoint@@HU?$less@PAVWaypoint@@@_STL@@V?$allocator@U?$pair@QAVWaypoint@@H@_STL@@@3@@_STL@@QAE@XZ` |
| `0x0041B950` | 50 | 0.034 | `?push_back@?$vector@PAVWaypoint@@V?$allocator@PAVWaypoint@@@_STL@@@_STL@@QAEXABQAVWaypoint@@@Z` |
| `0x0044D320` | 56 | 0.017 | `??0?$_Rb_tree@VUnicodeString@@U?$pair@$$CBVUnicodeString@@_N@_STL@@U?$_Select1st@U?$pair@$$CBVUnicodeString@@_N@_STL@@@3@UUnicodeStringLessThan@@V?$allocator@U?$pair@$$CBVUnicodeString@@_N@_STL@@@3@@_STL@@QAE@ABUUnicodeStringLessThan@@ABV?$allocator@U?$pair@$$CBVUnicodeString@@_N@_STL@@@1@@Z` |
| `0x0044D6D0` | 21 | 0.089 | `?lower_bound@?$_Rb_tree@VUnicodeString@@U?$pair@$$CBVUnicodeString@@_N@_STL@@U?$_Select1st@U?$pair@$$CBVUnicodeString@@_N@_STL@@@3@UUnicodeStringLessThan@@V?$allocator@U?$pair@$$CBVUnicodeString@@_N@_STL@@@3@@_STL@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVUnicodeString@@_N@_STL@@U?$_Nonconst_traits@U?$pair@$$CBVUnicodeString@@_N@_STL@@@2@@2@ABVUnicodeString@@@Z` |
| `0x0044D740` | 21 | 0.268 | `??$find@VUnicodeString@@@?$_Rb_tree@VUnicodeString@@U?$pair@$$CBVUnicodeString@@_N@_STL@@U?$_Select1st@U?$pair@$$CBVUnicodeString@@_N@_STL@@@3@UUnicodeStringLessThan@@V?$allocator@U?$pair@$$CBVUnicodeString@@_N@_STL@@@3@@_STL@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVUnicodeString@@_N@_STL@@U?$_Nonconst_traits@U?$pair@$$CBVUnicodeString@@_N@_STL@@@2@@1@ABVUnicodeString@@@Z` |
| `0x0044D7B0` | 21 | 0.107 | `?lower_bound@?$map@VUnicodeString@@_NUUnicodeStringLessThan@@V?$allocator@U?$pair@$$CBVUnicodeString@@_N@_STL@@@_STL@@@_STL@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVUnicodeString@@_N@_STL@@U?$_Nonconst_traits@U?$pair@$$CBVUnicodeString@@_N@_STL@@@2@@2@ABVUnicodeString@@@Z` |
| `0x0044D7D0` | 51 | 0.074 | `?clear@?$_Rb_tree@VUnicodeString@@U?$pair@$$CBVUnicodeString@@_N@_STL@@U?$_Select1st@U?$pair@$$CBVUnicodeString@@_N@_STL@@@3@UUnicodeStringLessThan@@V?$allocator@U?$pair@$$CBVUnicodeString@@_N@_STL@@@3@@_STL@@QAEXXZ` |
| `0x0044DD90` | 51 | 0.111 | `?clear@?$map@VUnicodeString@@_NUUnicodeStringLessThan@@V?$allocator@U?$pair@$$CBVUnicodeString@@_N@_STL@@@_STL@@@_STL@@QAEXXZ` |
| `0x0044E4C0` | 54 | 0.029 | `??0?$map@VUnicodeString@@_NUUnicodeStringLessThan@@V?$allocator@U?$pair@$$CBVUnicodeString@@_N@_STL@@@_STL@@@_STL@@QAE@XZ` |

## Vectors of eight element types

Each group sits with its owner: `vector<TerrainClass>` with the terrain types (`0x000A7420`), `vector<GenericObjectCreationNugget::AnimSet>` with the object creation lists (`0x001D69D0`), `vector<SlowDeathBehaviorInterface *>` with SlowDeathBehavior (`0x00207E80`), the two `Upgrades` vectors with CashHackSpecialPower (`0x00258640`) and OCLSpecialPower (`0x00262C70`), and the `RenderObjClass *` list with the scene visibility check (`0x00711D20`). `vector<UpgradeTemplate *>`, `vector<WeaponTemplate *>` and `vector<AngleFXInfo>` follow the same pattern.

| body | size | by chance | name |
|---|---|---|---|
| `0x000A7420` | 46 | 0.099 | `?allocate@?$allocator@W4TerrainClass@@@_STL@@QAEPAW4TerrainClass@@IPBX@Z` |
| `0x000A7460` | 47 | 0.089 | `?deallocate@?$allocator@W4TerrainClass@@@_STL@@QAEXPAW4TerrainClass@@I@Z` |
| `0x000A7740` | 45 | 0.356 | `??1?$_Vector_base@W4TerrainClass@@V?$allocator@W4TerrainClass@@@_STL@@@_STL@@QAE@XZ` |
| `0x000A7C30` | 45 | 0.112 | `??1?$vector@W4TerrainClass@@V?$allocator@W4TerrainClass@@@_STL@@@_STL@@QAE@XZ` |
| `0x000A7C70` | 45 | 0.131 | `?_M_clear@?$vector@W4TerrainClass@@V?$allocator@W4TerrainClass@@@_STL@@@_STL@@IAEXXZ` |
| `0x000A8040` | 50 | 0.029 | `?push_back@?$vector@W4TerrainClass@@V?$allocator@W4TerrainClass@@@_STL@@@_STL@@QAEXABW4TerrainClass@@@Z` |
| `0x000BA330` | 46 | 0.099 | `?allocate@?$allocator@PAVUpgradeTemplate@@@_STL@@QAEPAPAVUpgradeTemplate@@IPBX@Z` |
| `0x000BA4B0` | 47 | 0.051 | `?deallocate@?$allocator@PAVUpgradeTemplate@@@_STL@@QAEXPAPAVUpgradeTemplate@@I@Z` |
| `0x000BB7D0` | 45 | 0.168 | `?_M_clear@?$vector@PAVUpgradeTemplate@@V?$allocator@PAVUpgradeTemplate@@@_STL@@@_STL@@IAEXXZ` |
| `0x000BC840` | 50 | 0.063 | `?push_back@?$vector@PAVUpgradeTemplate@@V?$allocator@PAVUpgradeTemplate@@@_STL@@@_STL@@QAEXABQAVUpgradeTemplate@@@Z` |
| `0x000E4600` | 47 | 0.127 | `?deallocate@?$allocator@PBVUpgradeTemplate@@@_STL@@QAEXPAPBVUpgradeTemplate@@I@Z` |
| `0x000E4AA0` | 45 | 0.131 | `??1?$_Vector_base@PBVUpgradeTemplate@@V?$allocator@PBVUpgradeTemplate@@@_STL@@@_STL@@QAE@XZ` |
| `0x000E5130` | 45 | 0.112 | `??1?$vector@PBVUpgradeTemplate@@V?$allocator@PBVUpgradeTemplate@@@_STL@@@_STL@@QAE@XZ` |
| `0x001227C0` | 47 | 0.012 | `?deallocate@?$allocator@UAngleFXInfo@@@_STL@@QAEXPAUAngleFXInfo@@I@Z` |
| `0x001421F0` | 50 | 0.006 | `?push_back@?$vector@PBVUpgradeTemplate@@V?$allocator@PBVUpgradeTemplate@@@_STL@@@_STL@@QAEXABQBVUpgradeTemplate@@@Z` |
| `0x001D69D0` | 49 | 0.065 | `?allocate@?$allocator@UAnimSet@GenericObjectCreationNugget@@@_STL@@QAEPAUAnimSet@GenericObjectCreationNugget@@IPBX@Z` |
| `0x001D6A10` | 50 | 0.068 | `?deallocate@?$allocator@UAnimSet@GenericObjectCreationNugget@@@_STL@@QAEXPAUAnimSet@GenericObjectCreationNugget@@I@Z` |
| `0x001D6EE0` | 64 | 0.077 | `??1?$_Vector_base@UAnimSet@GenericObjectCreationNugget@@V?$allocator@UAnimSet@GenericObjectCreationNugget@@@_STL@@@_STL@@QAE@XZ` |
| `0x001D7410` | 33 | 0.038 | `??$__destroy_aux@PAUAnimSet@GenericObjectCreationNugget@@@_STL@@YAXPAUAnimSet@GenericObjectCreationNugget@@0ABU__false_type@0@@Z` |
| `0x001D76F0` | 33 | 0.113 | `??$__destroy@PAUAnimSet@GenericObjectCreationNugget@@U12@@_STL@@YAXPAUAnimSet@GenericObjectCreationNugget@@00@Z` |
| `0x001D78E0` | 33 | 0.042 | `??$_Destroy@PAUAnimSet@GenericObjectCreationNugget@@@_STL@@YAXPAUAnimSet@GenericObjectCreationNugget@@0@Z` |
| `0x001E2170` | 47 | 0.204 | `?deallocate@?$allocator@PAVWeaponTemplate@@@_STL@@QAEXPAPAVWeaponTemplate@@I@Z` |
| `0x001E3AD0` | 45 | 0.318 | `??1?$_Vector_base@PAVWeaponTemplate@@V?$allocator@PAVWeaponTemplate@@@_STL@@@_STL@@QAE@XZ` |
| `0x001E5120` | 45 | 0.206 | `??1?$vector@PAVWeaponTemplate@@V?$allocator@PAVWeaponTemplate@@@_STL@@@_STL@@QAE@XZ` |
| `0x001E51B0` | 45 | 0.112 | `?_M_clear@?$vector@PAVWeaponTemplate@@V?$allocator@PAVWeaponTemplate@@@_STL@@@_STL@@IAEXXZ` |
| `0x00200D40` | 46 | 0.110 | `?allocate@?$allocator@PBVWeaponTemplate@@@_STL@@QAEPAPBVWeaponTemplate@@IPBX@Z` |
| `0x00200D80` | 47 | 0.051 | `?deallocate@?$allocator@PBVWeaponTemplate@@@_STL@@QAEXPAPBVWeaponTemplate@@I@Z` |
| `0x002010B0` | 45 | 0.094 | `??1?$_Vector_base@PBVWeaponTemplate@@V?$allocator@PBVWeaponTemplate@@@_STL@@@_STL@@QAE@XZ` |
| `0x00201190` | 45 | 0.094 | `??1?$vector@PBVWeaponTemplate@@V?$allocator@PBVWeaponTemplate@@@_STL@@@_STL@@QAE@XZ` |
| `0x00201230` | 45 | 0.056 | `?_M_clear@?$vector@PBVWeaponTemplate@@V?$allocator@PBVWeaponTemplate@@@_STL@@@_STL@@IAEXXZ` |
| `0x00201550` | 50 | 0.011 | `?push_back@?$vector@PBVWeaponTemplate@@V?$allocator@PBVWeaponTemplate@@@_STL@@@_STL@@QAEXABQBVWeaponTemplate@@@Z` |
| `0x00207E80` | 46 | 0.088 | `?allocate@?$allocator@PAVSlowDeathBehaviorInterface@@@_STL@@QAEPAPAVSlowDeathBehaviorInterface@@IPBX@Z` |
| `0x00207EC0` | 47 | 0.051 | `?deallocate@?$allocator@PAVSlowDeathBehaviorInterface@@@_STL@@QAEXPAPAVSlowDeathBehaviorInterface@@I@Z` |
| `0x00208430` | 45 | 0.037 | `??1?$_Vector_base@PAVSlowDeathBehaviorInterface@@V?$allocator@PAVSlowDeathBehaviorInterface@@@_STL@@@_STL@@QAE@XZ` |
| `0x00208560` | 45 | 0.150 | `??1?$vector@PAVSlowDeathBehaviorInterface@@V?$allocator@PAVSlowDeathBehaviorInterface@@@_STL@@@_STL@@QAE@XZ` |
| `0x002085A0` | 45 | 0.112 | `?_M_clear@?$vector@PAVSlowDeathBehaviorInterface@@V?$allocator@PAVSlowDeathBehaviorInterface@@@_STL@@@_STL@@IAEXXZ` |
| `0x00209200` | 50 | 0.069 | `?push_back@?$vector@PAVSlowDeathBehaviorInterface@@V?$allocator@PAVSlowDeathBehaviorInterface@@@_STL@@@_STL@@QAEXABQAVSlowDeathBehaviorInterface@@@Z` |
| `0x00258640` | 46 | 0.033 | `?allocate@?$allocator@UUpgrades@CashHackSpecialPowerModuleData@@@_STL@@QAEPAUUpgrades@CashHackSpecialPowerModuleData@@IPBX@Z` |
| `0x00258680` | 47 | 0.065 | `?deallocate@?$allocator@UUpgrades@CashHackSpecialPowerModuleData@@@_STL@@QAEXPAUUpgrades@CashHackSpecialPowerModuleData@@I@Z` |
| `0x00258A60` | 45 | 0.067 | `??1?$_Vector_base@UUpgrades@CashHackSpecialPowerModuleData@@V?$allocator@UUpgrades@CashHackSpecialPowerModuleData@@@_STL@@@_STL@@QAE@XZ` |
| `0x00258AE0` | 45 | 0.190 | `??1?$vector@UUpgrades@CashHackSpecialPowerModuleData@@V?$allocator@UUpgrades@CashHackSpecialPowerModuleData@@@_STL@@@_STL@@QAE@XZ` |
| `0x00258B70` | 45 | 0.078 | `?_M_clear@?$vector@UUpgrades@CashHackSpecialPowerModuleData@@V?$allocator@UUpgrades@CashHackSpecialPowerModuleData@@@_STL@@@_STL@@IAEXXZ` |
| `0x00262C70` | 46 | 0.022 | `?allocate@?$allocator@UUpgrades@OCLSpecialPowerModuleData@@@_STL@@QAEPAUUpgrades@OCLSpecialPowerModuleData@@IPBX@Z` |
| `0x00262CB0` | 47 | 0.076 | `?deallocate@?$allocator@UUpgrades@OCLSpecialPowerModuleData@@@_STL@@QAEXPAUUpgrades@OCLSpecialPowerModuleData@@I@Z` |
| `0x00262E50` | 45 | 0.190 | `??1?$_Vector_base@UUpgrades@OCLSpecialPowerModuleData@@V?$allocator@UUpgrades@OCLSpecialPowerModuleData@@@_STL@@@_STL@@QAE@XZ` |
| `0x00262ED0` | 45 | 0.112 | `??1?$vector@UUpgrades@OCLSpecialPowerModuleData@@V?$allocator@UUpgrades@OCLSpecialPowerModuleData@@@_STL@@@_STL@@QAE@XZ` |
| `0x00262F60` | 45 | 0.178 | `?_M_clear@?$vector@UUpgrades@OCLSpecialPowerModuleData@@V?$allocator@UUpgrades@OCLSpecialPowerModuleData@@@_STL@@@_STL@@IAEXXZ` |
| `0x002AF680` | 46 | 0.011 | `?allocate@?$allocator@UAngleFXInfo@@@_STL@@QAEPAUAngleFXInfo@@IPBX@Z` |
| `0x002B0210` | 45 | 0.045 | `?_M_clear@?$vector@UAngleFXInfo@@V?$allocator@UAngleFXInfo@@@_STL@@@_STL@@IAEXXZ` |
| `0x002B0940` | 58 | 0.005 | `?push_back@?$vector@UAngleFXInfo@@V?$allocator@UAngleFXInfo@@@_STL@@@_STL@@QAEXABUAngleFXInfo@@@Z` |
| `0x00711D20` | 46 | 0.033 | `?allocate@?$allocator@PAVRenderObjClass@@@_STL@@QAEPAPAVRenderObjClass@@IPBX@Z` |
| `0x00711D60` | 47 | 0.165 | `?deallocate@?$allocator@PAVRenderObjClass@@@_STL@@QAEXPAPAVRenderObjClass@@I@Z` |
| `0x00711E70` | 47 | 0.053 | `?deallocate@?$allocator@U?$_Slist_node@PAVRenderObjClass@@@_STL@@@_STL@@QAEXPAU?$_Slist_node@PAVRenderObjClass@@@2@I@Z` |
| `0x00712300` | 46 | 0.000 | `?_M_erase_after@?$_Slist_base@PAVRenderObjClass@@V?$allocator@PAVRenderObjClass@@@_STL@@@_STL@@IAEPAU_Slist_node_base@2@PAU32@0@Z` |
| `0x00712700` | 44 | 0.001 | `??1?$_Slist_base@PAVRenderObjClass@@V?$allocator@PAVRenderObjClass@@@_STL@@@_STL@@QAE@XZ` |
| `0x00712E90` | 44 | 0.001 | `??1?$slist@PAVRenderObjClass@@V?$allocator@PAVRenderObjClass@@@_STL@@@_STL@@QAE@XZ` |
| `0x00712F20` | 45 | 0.131 | `?_M_clear@?$vector@PAVRenderObjClass@@V?$allocator@PAVRenderObjClass@@@_STL@@@_STL@@IAEXXZ` |
