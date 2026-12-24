# map<int, int>::find is 0x004A6A60, not 0x00223160

The old pin bound `??$find@H@?$_Rb_tree@HU?$pair@$$CBHH@_STL@@...` to 0x00223160
through the ILT entry 0x000346DA. It came from the call site in
Gen_002281B0::bfmeUpdate (0x002281B0), whose map type was a guess.

- Retail's thunk table (`tools/ilt_oracle.py check`) contradicts the name at
  0x00223160 and confirms it at 0x004A6A60.
- The same table confirms the other map<int, int> members beside it: the map
  constructor 0x004A6CF0, `insert_unique` 0x004A6D40 and the tree destructor
  0x004A6B10. The rows for `_M_find` 0x004A6930 and the pair constructor
  0x004A6910 already carry map<int, int> names.
- ControlBar::processCommandUI (0x004A6E20) is matched in C++ and calls all four
  on one local map that counts the selected units per thing template.
- Rva002281B0Map.cpp now names its callee by address, Rva00223160Map::find.

pin-identity-override: ??$find@H@?$_Rb_tree@HU?$pair@$$CBHH@_STL@@U?$_Select1st@U?$pair@$$CBHH@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHH@_STL@@@2@@_STL@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBHH@_STL@@U?$_Nonconst_traits@U?$pair@$$CBHH@_STL@@@2@@1@ABH@Z 0x004A6A60 caller=0x004A6E20 the matched C++ body calls it through ILT 0x0000A907
