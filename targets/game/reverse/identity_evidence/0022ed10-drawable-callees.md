# 0x0022ED10 callee names

The banked body declared a local `Drawable0022ED10` with invented method names
(`getID`, `add`, `remove`, `show`, `flag`) bound by `/alternatename`. None of
them came from a retail string, table or reference source. The landed source
uses the ledger's name for each retail target instead:

| Call site | ILT | Body | Ledger name | Bank name |
|---|---|---|---|---|
| +0x65, +0x74, +0xDE | 0x00009B01 | 0x004116B0 | `?getID@Drawable@@QBE?AW4DrawableID@@XZ` | `getID` |
| +0x6D | 0x00030D37 | 0x00411F30 | `?bfmeSubCAll1158@BfmeOwner1158@@QAEXPAVBfmeArg1158@@@Z` | `add` |
| +0x7C | 0x00011CFC | 0x00411EA0 | `?bfmeSubAAll1158@BfmeOwner1158@@QAEXPAVBfmeArg1158@@@Z` | `remove` |
| +0xE6 | 0x000418E4 | 0x00416C20 | `?dispatch@Rva00416C20Owner@@QAEX_NVAsciiString@@@Z` | `show` |
| +0xF2 | 0x00008337 | 0x00411DD0 | `?rva00411DD0@Drawable@@QAEX_N@Z` (pin) | `flag` |

`dispatch` is matched with a bool first argument while this call pushes the
drawable's id, so the call goes through the ILT with its own signature.

`map->find` (+0x97) calls ILT 0x0002EACD (body 0x0022D470), the integer-key tree find.
`map->operator[]` (+0xAF) calls ILT 0x0004352C (body 0x00228310), whose ledger row is
the `map<int, AsciiString, Rva00228310Less>` instantiation; the find pin names
the same instantiation.
