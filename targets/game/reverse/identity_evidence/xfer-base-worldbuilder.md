# Xfer base class and retail virtual dispatch

Reviewed against BFME 1 game revision `9dba5ac8ed` and the workshop
WorldBuilder image. All addresses below are BFME 1 game RVAs unless marked VA.

## File ownership

BFME 1 WorldBuilder supplies the direct `Libraries/Source/xfer/Xfer.cpp`
file records at `009D63C0` (XferRawBytes) and `009D67B0` (XferEnum) in
`ea_evidence.csv`. The placement agrees with the header path established
in `332b9101bc` and the Xfer relocation discussed in
`analysis/worldbuilder_evidence.md`. The other 14 file hints between
these records are interpolated. The exported overloads and the base table
independently identify the methods, including the two string overloads
beyond that run. The same translation unit keeps the existing copy and
destruction helpers for XferException used by the transfer code. See
`00065c70-xferexception-destructor.md` for their native RTTI evidence.

This groups the original six compilation units by owner. It does not
establish an original EA file for every inline or exception helper.
The six units keep all 38 game symbols and extents. WorldBuilder reuses
the same file for 11 engine-size and 12 engine-speed bodies.

## Retail table

The constructor at `007E7660` writes VA `01129258`, also recorded as
`??_7Xfer@@6B@`. The 38 pointer cells provide the following witnesses.

| Slots | Target | Evidence |
| --- | --- | --- |
| 5, 6, 7, 11, 37 | `0088C500` | All five point directly to the matched `__purecall` provider. |
| 9, 10, 36 | `009D63C0`, `009D6430`, `009D67B0` | Raw, version and enum transfers. |
| 25, 26 | `009D6A70`, `009D6940` | Unicode and ASCII string transfers. |
| 2 | `007E7680` | IsStoring, also used by the two string transfers and Version. |

Slot 37 is the transfer primitive at +0x94. In the save and load tables
at VA `01144090` and `01144180`, that cell points to `009D6E50` and
`009D8F50` respectively. The base methods can call the shared declaration
directly. The five pure cells establish abstract dispatch, without proving
the exact original signatures of the reserved declarations.

Compared the 38 COFF table relocations with the retail cells after
following ILT jumps. Slots 1 through 37 agree with matched providers.
Slot 0 is separate. Retail follows `0001A357` to the vector deleting
destructor at `007E76E0` (BfmeConv732.cpp). The compiler emits a weak
`??_EXfer` reference with scalar `??_GXfer` as its default. This change
does not claim the vector body or establish a final link binding for it.

## Concrete reader in the load-game caller

`Fade0060F010.cpp` constructs Gen009D8CA0 at `003C48E0` and passes it
as Xfer. The constructor at `009D8CA0` installs VA `01144180`, with
concrete functions at `009D8D10`, `009D8AB0`, `009D8E40`, `009D8CF0`
and `009D8F50` in the five slots above. The caller needs declarations
for these overrides to construct the reader. It retains the inherited
operator overloads. No reader implementation or table is emitted there.

The declarations renumbered the cleanup labels in the same file.
`tools/eh_state_pins.py` traced `0060F010` states 2 and 3 to `00C3E1B3`
and states 5 and 6 to `00C3E1D7`. Both bindings were unique and both
cleanup bodies verified after the tool refreshed the labels.

## Reference comparison and verification

Open-BFME-2 `e2e99959950e`, `Code/GameEngine/Include/Common/BfmeXfer.h`
and `Code/GameEngine/Source/Common/System/Xfer.cpp`, groups the transfer
methods and has an abstract interface. BFME2-Rebuild `d4b755ce6711`,
`include/Common/Xfer.h` and `src/Code/GameEngine/Source/Common/System/Xfer.cpp`,
also documents pure slots 5 through 7 and 11. BFME 2 has a PooledString
overload and a final primitive at slot 38. Its slot numbers, alternate
names, flags and headers do not transfer. Zero Hour's
`GeneralsMD/Code/GameEngine/Source/Common/System/Xfer.cpp` uses named
pointer methods and the older engine path.

MSVC 7.1 with the default game settings and the include paths in Xfer.cpp
reproduced 38/38 rows, including the four-entry enum switch table.
The System include path precedes Include/Common to preserve the original
snapshot.h. Using StringBase::str directly in the ASCII writer removed
the AsciiString::str COMDAT despite matching the same bytes. Retaining
as.str() preserves the set of 54 public COFF symbols. Relative to the
six prior objects, the five unresolved virtual entries are replaced by
one dependency on `__purecall`. The 23 WorldBuilder rows retain their
original body hashes. These are scoped comparisons, with no whole-game
link credit.
