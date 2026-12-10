# Rva0036E650's +0x54 range element is not an AsciiString

All addresses are RVAs. Retail image:
`inputs/baselines/bfme1/retail-1.03-unpacked/files/lotrbfme.exe`, SHA256
`1fbdc0ced8f283732c094c4f0804ce8dc1e3e3675b720bcab066c94fed964e75`.

`game/GameEngine/Source/Common/Rva0036E650BuildListDispatch.cpp` (matched row
`?Rva0036E650BuildListDispatch@@YAXPAVRva0036E650Owner@@PAX1@Z`, 0x0036E650,
433 bytes) spelled the element type of the owner's range at +0x54 as
`AsciiStringBN`. Retail refutes a string type there:

- +0x119..+0x11F: `mov ebp,[ecx+58h]; sub ebp,[ecx+54h]; sar ebp,3` -- the
  element count is the byte span divided by 8.
- +0x139: `lea esi,[eax+edi*8]` -- elements are 8 bytes apart.
- +0x141: the string copy constructor (0x00887B60) runs on `esi`, i.e. +0 of
  the element; +0x146: `mov edx,[esi+4]` copies a second, four-byte field into
  the local copy.
- +0x18E: only the string at +0 is released (0x00887940) when the copy dies.

An AsciiString is one 4-byte pointer, so the element is an 8-byte record of a
string and a four-byte companion, as the unit's own class already modelled
(`AsciiString m_name; Int m_index;`). The spelling came from
`game/GameEngine/Source/Common/BfmeTwoNameResolveBN.cpp`, whose
`AsciiStringBN` is a genuine 4-byte narrow-string view (its pins
`?bfmeFindBN@BfmeRegistryBN@@QAEPAXVAsciiStringBN@@@Z` and
`?bfmeLookupBN@BfmeOtherBN@@QAEPAXABVAsciiStringBN@@@Z` pass it by value and by
reference). Two different classes under one name made both units emit
`??1AsciiStringBN@@QAE@XZ` and `??0AsciiStringBN@@QAE@ABV0@@Z` with different
bodies; with no retail address the link keeps the first copy in link order
(census 2026-12-09: BfmeTwoNameResolveBN.obj, index 9067) and charges
Rva0036E650BuildListDispatch.obj's copy as a loser.

No owning class name for the record is proven, so the record takes the
address-derived name `Rva0036E650NameEntry`, consistent with the unit's
`Rva0036E650Owner` and `Rva0036E650NameMap`. The matched body is unchanged
(`./build.sh`: Functions OK 1/1, DIR32 OK).
