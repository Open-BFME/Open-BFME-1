# `0x00078C70` and its family: `map<AsciiString, MapMetaData>`

These rows named `map<NameKeyType, ObjectCreationList>` or `map<AsciiString, AsciiString>`.
They are the tree bodies of `MapCache`, which derives from `map<AsciiString, MapMetaData>`.

| body | what it is |
|---|---|
| `0x00078C70` | `_M_erase` |
| `0x00078910` | pair destructor |
| `0x00078D20` | `clear` |
| `0x00078DF0` | tree destructor |
| `0x00072A40` | tree base destructor |
| `0x00455DC0` | erase at an iterator |
| `0x00078A00` | deleting destructor of the pair |
| `0x00456570` | range erase |
| `0x00456690` | erase by key |

- The pair destructor calls ILT `0x0002756B`, which jumps to the matched
  `MapMetaData::~MapMetaData` at `0x00078540`.
- `0x00078C70` frees nodes with plain `operator delete`. Retail's node allocator does that
  only above 128 bytes. A `MapMetaData` node is `0x110` bytes (header `0x10`, key 4,
  `MapMetaData` `0xFC`), the size pushed at `0x00078F03`. An `ObjectCreationList` node is
  `0x20` bytes and a pair of two strings makes `0x18`, so neither can own this body.
- The matched `MapCache::clearUnseenMaps` (`0x00456920`) calls the range erase through ILT
  `0x0001D3E5`, and the matched `MapCache::~MapCache` calls the tree destructor through
  ILT `0x00024BB8`.
- `ilt_oracle.py` confirms the `MapMetaData` names (p_false below `8e-04`) and contradicts
  the `ObjectCreationList` and `AsciiString` names at the bodies they had.

`MapCacheClearUnseenMaps.cpp` emits all nine with no byte different from retail.

`0x00072A40` and `0x00078D20` also carried twelve names of other templates whose code is the
same: seven vector members and `ObjectCreationList::~ObjectCreationList` at the first,
three `SparseMatchFinder::clear` and one `map<unsigned short, float>::clear` at the second.
Retail did not fold identical functions, so one body has one name. `ilt_oracle.py`
contradicts all twelve and confirms only the `MapMetaData` names; the twelve rows are retired.
`MapCacheTreeThunks.cpp` rebuilds the retail thunks `0x0002425D` and `0x0001971D`, which
jump straight to them.

pin-identity-override: ??1?$_Rb_tree_base@U?$pair@$$CBVAsciiString@@VMapMetaData@@@_STL@@V?$allocator@U?$pair@$$CBVAsciiString@@VMapMetaData@@@_STL@@@2@@_STL@@QAE@XZ 0x00072A40 caller=0x0002425D the unwind entry of the map cache tree destructor reaches this body through this thunk

pin-identity-override: ?clear@?$_Rb_tree@VAsciiString@@U?$pair@$$CBVAsciiString@@VMapMetaData@@@_STL@@U?$_Select1st@U?$pair@$$CBVAsciiString@@VMapMetaData@@@_STL@@@3@U?$less@VAsciiString@@@3@V?$allocator@U?$pair@$$CBVAsciiString@@VMapMetaData@@@_STL@@@3@@_STL@@QAEXXZ 0x00078D20 caller=0x0001971D the body clears the map through the map cache _M_erase 0x00078C70

## `map<NameKeyType, ObjectCreationList>` itself

The matched `ObjectCreationListStore` destructor `0x001DA720` calls ILT `0x0001D110`, which
jumps to `0x001D8370`: this map's tree destructor. It calls `_M_erase` `0x001D7890`, and its
unwind entry reaches the base destructor `0x001D6E90`, which frees `0x20` bytes.
`ObjectCreationListStoreCtor.cpp` emits all three with no byte different from retail.
Those rows are not changed here.
