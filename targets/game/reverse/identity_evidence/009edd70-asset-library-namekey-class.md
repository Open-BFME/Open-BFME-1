# 0x00090140 is NameKeyGenerator::nameToLowercaseKey; 0x009EDD70 belongs to another class

Two matched bodies shared one object symbol. `0x009EDD70` held the name and
`0x00090140` was a `dup_` alias.

- `ilt_oracle.py check '?nameToLowercaseKey@NameKeyGenerator@@QAE?AW4NameKeyType@@PBD@Z' 0x00090140`
  answers CONFIRMED. The matched Image.cpp callers `findImageByName` and
  `addImage` reach it through ILT `0x00006DB6`.
- `0x00090140` uses the layout of the matched `NameKeyGenerator` constructor and
  `nameToKey`: buckets with a vtable, `m_sockets` at `+0x08`, `m_nextID` at
  `+0x2BF44`, and the key-to-bucket index.
- `0x009EDD70` has no ILT thunk. Its object starts its 45007 sockets at `+0x04`
  and keeps the next key at `+0x2BF40`, its buckets have no vtable, and it
  returns early on a null name. One class cannot have both layouts.
- Every direct call to `0x009EDD70` comes from the asset library, at
  `0x009EDE30` to `0x009EF1A0`.

Retail does not name the second class, so it is address-named
`Rva009EDD70NameKeyGenerator`.
