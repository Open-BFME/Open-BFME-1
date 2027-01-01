# AptObject: the 19-slot value table at VA 0x01136058

## Established from BFME 1

- The retail table at VA 0x01136058 has nineteen slots. Slots 0-2, 11, 12
  and 14 are the `AptValue` bodies; the rest are its own. Fifteen dir32
  names are recorded for the address, one per private view.
- The constructor at RVA 0x00899F00 (183 bytes) runs the `AptValue`
  constructor inline, constructs a 16-byte member at +0x08 through RVA
  0x0089C860 with its second argument, clears the low byte and bits 8 and 9
  of the word at +0x1C, clears +0x18 and stores the table.
- The destructor at RVA 0x00899380 (94 bytes) calls RVA 0x008975D0 with
  (0, 0), clears +0x18, destroys the member at +0x08 through RVA 0x0089CC70
  and restores the `AptValue` table. Its deleting form at RVA 0x00899500
  frees the block eight bytes in front of the object through RVA
  0x00897330 and the deallocator pointer at VA 0x01337830.
- Slot 7 (RVA 0x00899400) returns bit 8 of +0x1C; slot 8 (RVA 0x008993E0)
  stores `value != 0` into it. Slot 9 (RVA 0x008994A0) returns true.
- The BFME 1 WorldBuilder asserts
  `pWithStkTop->ContainsNativeHashVirtual() && pWithStkTop->getHasClass()`
  from its Apt sources; the code in front calls table offsets 0x24 and 0x1C
  (see aptvalue-layout.md). This table is the only retail one whose slot 7
  reads a bit, so it is the class that has a "has class" flag.
- WorldBuilder compiles asserts from `AptObject/AptObject.h`
  (`.\AptObject/AptObject.h`, `z:\lotr\code\libraries\source\apt\AptObject/AptObject.h`).
  Its asserts `nInterfaces > 0` and `pInterfaces != NULL` sit in the code
  that builds the pointer array handed to slot 16.
- Slot 16 (RVA 0x008975D0) releases each pointer in the array at +0x18,
  frees the array, stores the new array and a byte count, and adds a
  reference to each new entry. Slot 17 (RVA 0x008994B0) returns the array
  and writes the count; slot 18 (RVA 0x008994D0) searches it.
- A private build of `AptObject.h` and the bodies below reproduces all
  fifteen retail bodies exactly (modulo relocations).

## Carried from the donor

BFME2-Rebuild d4b755ce `include/Apt/AptObject.h`: `AptObject` derives from
`AptValueWithHash`, its constructor takes (type, hash size) and clears
`mnImplementedObjects:8`, `mbHasClass:1`, `mbIsInMainInst:1` at +0x1C, and
it has `setHasClass`, `getHasClass`, `objectMemberLookup`, `SetInterfaces`,
`GetInterfaces`, `DoesImplementObject`. The BFME 1 layout differs (the
interface array pointer sits at +0x18 and the member table is 16 bytes), and
in BFME 1 the three interface functions are virtual. No donor address, slot
index or layout was copied.

## Inferences and open names

- The class name `AptObject` is the header's name; neither image spells
  the class itself. No intermediate `AptValueWithHash` is modelled: retail
  has one constructor and one destructor for this table, which does not
  show whether a base between `AptValue` and this class exists.
- Slot names are table offsets. The donor names (`getHasClass`,
  `setHasClass`, `ContainsNativeHashVirtual`, `objectMemberLookup`,
  `SetInterfaces`, `GetInterfaces`, `DoesImplementObject`,
  `GetNativeHashVirtual`) are leads for the naming lane; two of them are
  witnessed by the WorldBuilder asserts.
- `m_members` keeps the existing placeholder type `Rva0089C860State`.
  WorldBuilder names `AptNativeHash.h`; that this member is an
  `AptNativeHash` is the donor's reading, not proven here.
- `slotAt28` takes two words; the second is used as a pointer to a string
  whose characters start eight bytes into its block. The argument types
  stay `int` because the `AptValue` slot declares them so.
- The retail bodies are not contiguous (0x008975D0, 0x00899380-0x00899500,
  0x00899F00, 0x008A48A0), which suggests header-inline definitions emitted
  from several units. An inline form reproduces the same bytes; the
  sources define them out of line in `AptObject.cpp` because the ledger
  needs one owning unit.
