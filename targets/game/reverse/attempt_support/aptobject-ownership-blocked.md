# AptObject constructor and destructors: bodies exact, naming blocked

Date 2027-01-01, model claude-fable-5-2, about 60 minutes.

## What is proven

With `game/Libraries/Source/Apt/AptObject/AptObject.h` as committed (inline
`__forceinline` destructor) and this constructor added to `AptObject.cpp`

    AptObject::AptObject(unsigned int type, int tableSize)
        : AptValue((int)type), m_members(tableSize)
    {
        m_interfaceCount = 0;
        m_hasClass = 0;
        m_bit9 = 0;
        m_interfaces = 0;
    }

`tools/probe.py` reports EXACT (modulo relocations) for

- `??0AptObject@@QAE@IH@Z` at RVA 0x00899F00, 183 bytes
- `??1AptObject@@UAE@XZ` at RVA 0x00899380, 94 bytes
- `??_GAptObject@@UAEPAXI@Z` at RVA 0x00899500, 42 bytes

and a derived class written on the header reproduces its own destructor:
`??1Rva008B46D0HeaderedDeleting@@UAE@XZ` at RVA 0x008B42F0, 122 bytes
(`aptobject-derived-dtor-008B42F0.cpp.txt`, flags `/EHsc`). The base
destructor has to be `__forceinline`; as a plain inline the derived
destructor calls it instead of carrying its body.

## Why the rows did not move

All three bodies, and every derived destructor, store the table address, so
the objects reference `??_7AptObject@@6B@`. The DIR32 check
(`build.unrecorded_dir32_problem`) refuses a new name for VA 0x01136058
while other names are recorded there, and fourteen are.

- `dir32_record.py retire OLD --for ??_7AptObject@@6B@` needs OLD gone from
  `game/`. Two of the fourteen cannot go: `Gen_uwm_00899380` is used by
  `game/gen_small/uw_gen_016.cpp` and `Rva00899F00Base` by
  `game/gen_asm/d_008592e0.asm` and `d_0089a830.asm`, all built by rows.
- A data row for the table would make the name ledger-owned. 
  `add_data_match.py '??_7AptObject@@6B@' 0x01136058 ... --size 76` fails:
  `+0x34: weak external ??_EAptObject@@UAEPAXI@Z cannot be placed`.
  `tools/data_rows.py` places a weak `??_E` slot only when it is the first
  word of the table; here it is slot 13. A pin for `??_EAptObject` does not
  change that.

## What unblocks it

Either the data-row verifier learns to place a weak `??_E` slot that is not
slot 0 (its target is the `??_G` row at the same address), or the two
generated units stop naming the placeholder classes (the unwind funclets in
`uw_gen_016.cpp` and the dumps `d_008592e0` and `d_0089a830` become real
sources). The other twelve names are private view classes whose units can
take `AptObject.h` as the trial for 0x008B42F0 did.

Tried and ruled out: landing `??_G` first with a temporary pin for the
destructor (works for the row, but the destructor row then fails the DIR32
check); retiring one view name (`??_7Rva008B42F0Middle@@6B@`) for the new
name (the retire is accepted, the reference is still refused because
thirteen names remain).
