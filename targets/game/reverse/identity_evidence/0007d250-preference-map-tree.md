# `0x0007D250` and its family: `map<AsciiString, AsciiString>`, the preference map

`UserPreferences` derives from this map. Its tree bodies were filed under generated
placeholders or under `map<NameKeyType, float>`.

| body | what it is |
|---|---|
| `0x0007D250` | `_M_erase` |
| `0x0007CB30` | pair destructor |
| `0x0007D670` | `clear` |
| `0x00080340` | tree destructor |
| `0x0007D6B0` | range erase |
| `0x0007D1F0` | erase at an iterator |
| `0x0007E090` | erase by key |
| `0x005671E0` | `_M_copy` |
| `0x005672C0` | tree assignment |
| `0x00567440` | map assignment |

- `_M_erase` destroys each pair through ILT `0x00031EF3` to `0x0007CB30`, which releases a
  string at `+4` and one at `+0`, and frees `0x18` bytes: a `0x10` header and two strings. A
  `float` has nothing to release, so `map<NameKeyType, float>` cannot own it.
- The matched `LadderPreferences::write`, `LadderPreferences::loadProfile` and
  `setPersistentDataCallback` clear a preference map through `0x0007D250`.
- `0x005672C0` clears through `0x0007D250` and copies through `0x005671E0`.
  `ilt_oracle.py` also confirms `UserPreferences::operator=` at `0x00567460`, which calls it.
- `ilt_oracle.py` confirms all ten names exactly (p_false below `8e-04`) and contradicts
  `map<NameKeyType, float>` at `0x0007D250`.

`UserPreferencesConstructors.cpp`, `UserPreferences.cpp` and `PreferenceMapAssign.cpp` emit
the ten with no byte different from retail. `UserPreferences.cpp` now uses the node
allocator, as retail did; with plain `operator delete` its copies differed.

`PreferenceMapCopyThunk0002BD3C.cpp` rebuilds the retail thunk that jumps to `_M_copy`.

pin-identity-override: ?_M_copy@?$_Rb_tree@VAsciiString@@U?$pair@$$CBVAsciiString@@V1@@_STL@@U?$_Select1st@U?$pair@$$CBVAsciiString@@V1@@_STL@@@3@U?$less@VAsciiString@@@3@V?$allocator@U?$pair@$$CBVAsciiString@@V1@@_STL@@@3@@_STL@@AAEPAU?$_Rb_tree_node@U?$pair@$$CBVAsciiString@@V1@@_STL@@@2@PAU32@0@Z 0x005671E0 caller=0x0002BD3C the displaced map<NameKeyType float> name is this same copy filed under the wrong element type
