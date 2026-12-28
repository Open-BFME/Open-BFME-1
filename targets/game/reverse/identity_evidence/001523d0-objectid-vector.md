# `vector<ObjectID>` growth at 0x001523D0 and the ModifierList store append at 0x0036B770

## What was wrong

The ledger held `vector<ObjectID>::_M_insert_overflow` at the five-byte jump
0x00033DAC (to 0x0036B490), `vector<ObjectID>::push_back` at 0x0036B720 and
`Squad::addObjectID` at 0x0036B770.

## Callers

Every direct call to the two incremental-link entries, by the row that owns
the call site:

- 0x00010B8B -> 0x001523D0: `AIGroup::getAllIDs`, `Squad::xfer`,
  `DockUpdate::reserveApproachPosition`, `vector<ObjectID>::_M_fill_insert`,
  the ObjectID vector transfer 0x00372670, the two bodies at 0x0018B950 and
  0x0018B9A0, 0x001DDBE0, 0x0018BDD0, 0x0018BD50, 0x0023FED0, 0x00375A00,
  0x0037CFF0 and the four-byte `push_back` at 0x00152780.
- 0x00033DAC -> 0x0036B490: `parseModifierListDefinition` (0x0036B7C0) and the
  two bodies directly before it, 0x0036B720 and 0x0036B770.

## Bodies

- 0x001523D0 is 282 bytes, STLport's non-trivial-type growth: the shape an
  enum element compiles to. 0x0036B490 is 265 bytes with two `memmove` calls,
  the shape a raw pointer element compiles to.
- `INIModifierList.cpp` with a `vector<definition *>` at store+8 and a by-value
  append method compiles 0x0036B490, 0x0036B720, 0x0036B770 and 0x0036B7C0 byte
  for byte. The parser matches only when it calls the append method, which the
  compiler inlines; the former one-pointer wrapper class is not needed.

## ilt_oracle.py

| name | address | verdict |
|---|---|---|
| `vector<ObjectID>::_M_insert_overflow` | 0x001523D0 | CONFIRMED, p_false 4.57e-04 |
| `vector<ObjectID>::_M_insert_overflow` | 0x0036B490 | CONTRADICTED |
| `vector<ObjectID>::push_back` | 0x0036B720 | CONTRADICTED |
| `Squad::addObjectID(ObjectID)` | 0x0036B770 | CONTRADICTED |
| `Squad::addObjectID(ObjectID)` | 0x0018B9A0 | CONFIRMED, p_false 1.04e-03 |
| `Squad::addObject(Object *)` | 0x0018B950 | CONFIRMED, p_false 1.96e-04 |

`vector<AttributeModifierDefinition *>` is contradicted at 0x0036B490 and
0x0036B720, so the element keeps its address-derived name.

`Squad` therefore keeps its ID vector at +0x04, as 0x0018B950, 0x0018B9A0 and
the BFME view already used in `Squad.cpp` read it; +0x08 was the store's.

`Squad::getSizeOfGroup` at 0x000ED420, which also reads the vector at +0x08, is
contradicted as well. Its row is unchanged here: no better name is known.

The deleted_rows.csv entries for `Squad::removeObject` (0x0018B620) and
`Squad::isOnSquad` (0x0018B520) rested on 0x0036B770 and 0x000ED420 being
Squad's. ilt_oracle.py confirms both names (p_false 6.52e-04 and 4.57e-04), so
the rows are back and the two entries are gone.

The former owner of 0x0036B490, `ObjectIDOverflowShim::insert_overflow`, was a
forwarding class local to ObjectIDPairVectorAssignmentThunk.cpp, removed with
the wrong name it forwarded for.

pin-identity-override: ?_M_insert_overflow@?$vector@PAVRva00369860State@@V?$allocator@PAVRva00369860State@@@_STL@@@_STL@@IAEXPAPAVRva00369860State@@ABQAV3@ABU__true_type@2@I_N@Z 0x0036B490 caller=0x00033DAC the matched ILT entry jumps to the body by this name and INIModifierList.cpp compiles it; the former ObjectIDOverflowShim pin named a forwarding class that is gone
