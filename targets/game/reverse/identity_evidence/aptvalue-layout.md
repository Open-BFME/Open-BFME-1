# AptValue and AptInteger layout

Basis for `game/Libraries/Source/Apt/AptValue.h`. Facts from the BFME 1
retail image, facts carried from the BFME 2 donor and inferences are kept
apart.

## BFME 1 retail facts

- **Size.** `AptInteger::Create` (RVA 0x008A11E0) allocates 12 bytes, stores
  the table at +0, the flags at +4 and the integer at +8. The base part is
  therefore eight bytes: table pointer and one flags word.
- **Tables.** The base table is at VA 0x01135D68 and has sixteen slots; the
  word after slot 15 is string data. The integer table is at VA 0x01136400.
  `AptInteger::Create` stores the base table, then the integer table, which
  is the order of a base and a derived constructor.
- **Slots of the base table** (RVA, size, what the bytes do):

| Slot | RVA | Bytes | Behaviour |
| --- | --- | --- | --- |
| 0 | 0x008991B0 | 41 | adds one to bits 16-27 of the flags, saturating at 0xFFF |
| 1 | 0x008991E0 | 120 | subtracts one; at zero queues the value in the registry at VA 0x01337810, or calls slot 2 when the registry is full |
| 2 | 0x00891810 | 26 | calls slot 14, slot 15, then slot 13 with 1 |
| 3, 4 | `__purecall` | | pure |
| 5 | 0x00891830 | 3 | returns false (`xor al,al`) |
| 6, 7 | 0x00891840, 0x00891850 | 3 | return zero (`xor eax,eax`) |
| 8 | 0x00891860 | 3 | `ret 4` |
| 9 | 0x00891870 | 3 | returns false |
| 10 | 0x00891880 | 5 | returns zero, `ret 8` |
| 11 | 0x00891890 | 5 | returns false, `ret 0Ch` |
| 12 | 0x008918A0 | 12 | null test, then slot 13 with 1 |
| 13 | 0x008928B0 | 31 | scalar deleting destructor; the plain destructor is 0x00891800 |
| 14, 15 | 0x008918B0, 0x008918C0 | 1 | `ret` |

- **Integer overrides.** Slot 2 (0x008D2A20) and slot 12 (0x008D2A10) push
  the value on the free list at VA 0x013387D0. Slot 3 (0x008A1180) returns
  zero. Slot 4 (0x008A1190) returns zero with `ret 4`. Slot 13 (0x008A11A0)
  calls the destructor 0x008A11D0 and frees 12 bytes through VA 0x01337830.
- **Boolean.** `AptBoolean::Create` (RVA 0x008996B0) has the shape of the
  integer factory: 12 bytes, type 5, the base table then the table at VA
  0x011360A8, a one-byte value at +8, and a free list at VA 0x013387D4.
  That table overrides slot 2 (0x008D2A90) and slot 12 (0x008D2A80), which
  push the value on the free list, slot 3 (0x00899650, zero), slot 4
  (0x00899660, zero with `ret 4`) and slot 13 (0x00899670, which calls the
  destructor 0x008996A0 and frees 12 bytes). Built from the header, the
  factory, the four overrides and both destructors reproduce retail.
- **Float.** The factory at RVA 0x008A4CD0 has the same shape again: 12
  bytes, type 6, the base table then the table at VA 0x01136698, a float
  at +8, and a free list at VA 0x013387CC. That table overrides slot 2
  (0x008D29B0) and slot 12 (0x008D29A0), which push the value on the free
  list, slot 3 (0x008A4C70, zero), slot 4 (0x008A4C80, zero with `ret 4`)
  and slot 13 (0x008A4C90, which calls the destructor 0x008A4CC0 and frees
  12 bytes). Built from the header, all of these reproduce retail.
- **String.** The table at VA 0x011367C8 belongs to a 16-byte value of
  type 1: the constructor at RVA 0x008A9B00 stores the base table, type 1,
  queues the value, stores this table, points the string at +8 at the
  shared empty block (VA 0x012D5298) and clears the link at +0xC. The
  table overrides slot 2 (0x008A9BE0) and slot 12 (0x008A9B90), which push
  the value on the free list at VA 0x01338478 and drop a string whose
  capacity is above 0x21; slot 3 (0x008A9890, zero); slot 4 (0x008A98A0,
  null); slot 10 (0x008AB0E0, the string's member lookup); and slot 13
  (0x008A9B60), which calls the destructor at 0x008A9830 and frees 16
  bytes. Built from `AptValue/AptString.h`, the constructor, destructor,
  deleting destructor and slots 2, 3, 4 and 12 reproduce retail. The
  WorldBuilder image carries `AptValue/AptString.h` and an assert on
  `AptVFT_StringValue`; the class name AptString follows the pattern of
  the three classes below and the BFME 2 rebuild (a lead), and is not
  itself spelled in either image.
- **Constructor form.** The string constructor is out of line and has the
  base constructor inline. It reproduces retail only when the base
  constructor updates `m_flags` in place, without a local copy; the three
  factories reproduce retail with either form.
- **Class names.** The BFME 1 WorldBuilder image carries the header paths
  `..\..\include\apt\AptValue/AptInteger.h`, `AptValue/AptBoolean.h` and
  `AptValue/AptFloat.h`, each beside an assert on `getVtblIndex() ==
  AptVFT_Integer`, `AptVFT_Boolean` and `AptVFT_Float`. The three class
  names are EA's; the type tags 7, 5 and 6 are matched to them by the
  factories above.
- **Flags.** Bits 0-5 hold the type (7 for an integer, 5 for a boolean).
  Bit 15 is set by the constructor and tested as "defined". Bits 16-27 are
  the reference count. Bit 30 is set when the value is queued in the
  registry and cleared when the registry is full. The string pool at
  0x008C3C00 counts in bits 6-13.
- **Constructor.** The out-of-line form is at 0x00899560; the factories and
  several handlers have it inline. Types 0x0A and 0x1C are not queued.

## Verified by compilation

With the header, built by the BFME 1 toolchain, these reproduce retail byte
for byte: `AptInteger::Create` written as `new AptInteger(value)`; every
base slot body as a member of `AptValue`; the four integer overrides; and
the destructors and deleting destructors of both classes (0x00891800,
0x008928B0, 0x008A11D0, 0x008A11A0), which the compiler emits from the
inline destructors. The 7-byte integer destructor stores the base table and
returns, so the base destructor is inline in retail.

## Carried from the donor

BFME2-Rebuild d4b755ce `include/Apt/AptValue.h` and `AptInteger.h` describe
the same family: an eight-byte base, a 12-byte integer, a free list linked
through the payload, `AddRef`/`Release` as the first two slots. Its table has
fifteen slots in another order and its flags word is laid out differently,
so no slot index, bit position or method name was copied. Its slot names
(`ForceDelete`, `DeleteThis`, `PreDestroy`, `DestroyGCPointers`) are leads for
slots 2, 12, 14 and 15 only.

## Inferences and open names

- `AddRef` and `Release` are the names the existing Apt views use for slots
  0 and 1; the bodies are a saturating reference count. The BFME 1
  WorldBuilder assert `nRefCount > 0` sits in `AptValue.cpp`.
- All other slots are named after their table offset (`slotAt08` ...).
- `GetMaxRefCountHit` is kept from the existing sources for bit 30. The
  retail body of slot 1 shows the bit means "queued for release", so the
  name is probably wrong and is not evidence.
- WorldBuilder asserts name `getNumGCPointer` and `getGCPointer` in
  `AptGC.cpp`; they may be the two pure slots. Not proven.

## Open: the base class's own rows

The base constructor (RVA 0x00899560, 118 bytes), destructor (0x00891800,
7 bytes) and deleting destructor (0x008928B0, 31 bytes) are still rows of
the placeholder `Rva00899560Value`, or an alias row. A private build shows
all three reproduce retail from `AptValue.h` (the constructor from a caller
under `#pragma inline_depth(0)`, see docs/shape_levers.md). They were not
renamed, because two things have to change first:

- `Rva00899F00Base.h` declares its own `Rva00899560Value`, and six sources
  call the destructor through it as `??1Rva00899560Value@@QAE@XZ`
  (non-virtual). Its derived classes, the 19-slot table at VA 0x01136058,
  are built on that view's slot shims and on per-file definitions of the
  base constructor and destructor. They need to be rewritten on
  `AptValue.h` before the destructor row can change its name.
- `AptArray.cpp` and `FindStringValue008A9C30.cpp` each hold a private
  `AptValue` view and a private `Rva00899560Value`. Renaming the second
  collides with the first; the two views have to become one.

Thirty-four files use the placeholder name. The second constructor at
0x008928D0 (38 bytes, two arguments, no registry insert) belongs to the
same step.

## Slot names the BFME 1 WorldBuilder proves

`worldbuilder.exe` (workshop 1.03) is built from the same Apt sources with
asserts compiled in. Two asserts spell a virtual call and the code in front
of them shows the table offset:

- `pWithStkTop->ContainsNativeHashVirtual() && pWithStkTop->getHasClass()`:
  at VA 0x00D91664 `call [edx+0x24]`, result tested as a byte; at VA
  0x00D9166F `call [eax+0x1C]`, result tested as an int.
- `pTemp->canCreateScriptObject() && pTemp->ContainsNativeHashVirtual()`
  (VA 0x00DB75BC) and `pSuperClass->ContainsNativeHashVirtual() &&
  pSubClass->ContainsNativeHashVirtual()` (VA 0x00DBCC86, 0x00DBCC91):
  `call [reg+0x24]`, byte result.

So slot 7 (offset 0x1C, int) is `getHasClass` and slot 9 (offset 0x24,
bool) is `ContainsNativeHashVirtual`. The retail bodies agree: the base
returns 0 and false, the override in the table at VA 0x01136058 returns
bit 8 of the word at +0x1C and true. Const-ness is not visible in either
image.

The names are not applied. The pre-commit naming check accepts a real name
for a placeholder only from the naming lane, `ea_evidence.csv` or an existing
header, and an assert expression is none of those. The slots stay
`slotAt1C` and `slotAt24`; this section is the lead for the naming lane.

## The float factory

RVA 0x008A4CD0 (184 bytes) is the float twin of `AptInteger::Create`
(0x008A11E0) and `AptBoolean::Create` (0x008996B0): the same 184-byte
shape, taking the free list at VA 0x013387CC, else allocating 12 bytes and
running the `AptFloat` constructor, and the only difference is the stored
value's type. It was the free function `Rva008A4EA0MakeFloat`; it is now
the static member `AptFloat::Create`, returning `AptFloat *` as its
siblings return their own class. The name `Create` is carried from the
integer factory's row, not separately witnessed for the float class.
