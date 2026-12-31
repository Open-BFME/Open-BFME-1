# 0x00892DA0 is the AptCIH constructor (vtable 0x01135DB0 is AptCIH's)

Target: retail 1.03 unpacked `lotrbfme.exe`, RVA `0x00892DA0`, 225 bytes,
`__thiscall` with three stack arguments. The row was
`BfmeNestedBE::BfmeNestedBE(int, unsigned int, int)`.

## BFME 1 evidence that the class is AptCIH

- The object this constructor builds is the one `AptCIH::ClearCIH`
  (`0x008C3F10`) and `AptCIH::Remove` (`0x008C4310`) work on. In
  `0x00896AF0` a value is tested with the inline type-range check (type code
  12..19, defined bit set: EA's `isCIH()`), passed to `ClearCIH`, and then a
  replacement is created with this constructor, type code `0x13`, and linked
  in its place through the same `+0x54`/`+0x58` pointers.
- The two views of the class the sources carried have the same layout: flags
  at `+0x04`, `+0x08`, `+0x0C`, `+0x4C`, `+0x50`, the two links at `+0x54` and
  `+0x58`, state at `+0x60`, size 100, and the same first two virtual slots.
- The first constructor argument is stored as the value's type code, and every
  retail caller passes a code in or next to the instance range `AptCIH.h`
  asserts name (`0x13` in `0x008930C0` and `0x00896AF0`).

The class identity of `ClearCIH` itself rests on BFME 1 WorldBuilder's
`AptCIH.h` asserts: see `008c3f10-aptcih-clearcih.md`.

## The destructors belong to the same class

The constructor stores the vtable at `0x01135DB0`. The complete destructor at
`0x008C4270` stores the same vtable and then calls `ClearCIH(0)` on `this`,
and slot 13 of that vtable is the scalar deleting destructor at `0x00892ED0`,
which calls `0x008C4270`. These two were carried under a third stand-in,
`Rva00892ED0HeaderedDeleting`. One vtable is one class, so the three stand-ins
(`BfmeNestedBE`, `Rva00892ED0HeaderedDeleting`, and the already merged
`BfmeObj4310`) are `AptCIH`.

## Label evidence

`targets/game/reverse/ea_evidence.csv` labels `0x00892DA0` `AptCIH::AptCIH`
(route `chain`, basis `strong`). `tools/ea_queue.py` did not serve it because
the stand-in class had more than two rows and only one label.

## Rows whose decorated names follow the class

| RVA | Row | Change |
| --- | --- | --- |
| `0x00892DA0` | constructor | `??0BfmeNestedBE@@QAE@HIH@Z` to `??0AptCIH@@QAE@HIH@Z` |
| `0x008C4270` | destructor | `??1Rva00892ED0HeaderedDeleting@@UAE@XZ` to `??1AptCIH@@UAE@XZ` |
| `0x00892ED0` | scalar deleting destructor | `??_GRva00892ED0HeaderedDeleting@@UAEPAXI@Z` to `??_GAptCIH@@UAEPAXI@Z` |
| `0x008930C0` | `Rva008930C0AptLookup` | return type |
| `0x008BE5A0` | `BfmeQuery1279::bfmeCreate1284` | return type |
| `0x008BD230` | `BfmeQuery1279::bfmeInsert1279` | return and parameter type |

Their own names are unchanged and stay address-derived.

Not established: member names; the identity of the vtable at `0x01135DB0`
beyond its being this class's; the meaning of type code `0x1B`, which
`0x008BE3B0` passes with marker `0xBAADF00D`.
