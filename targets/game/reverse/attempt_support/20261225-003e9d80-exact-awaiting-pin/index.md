# 0x003E9D80: body exact, landing blocked by its callers' unit

**Landed 2026-12-26.** d37e46b572 retired the pin and 897ff088fa taught the gate the guards; the steps
below are history.

The body is solved: `targets/game/reverse/attempts/0x003e9d80.cpp` compiles to retail's
1213 bytes [0x003E9D80, 0x003EA23D) and passed `add_match.py` (1/1, 5 float constants, 6 DIR32
references) under `?rva003E9D80@Pathfinder@@QAE_NPAVObject@@PBUCoord3D@@@Z`. The row was not
committed. The ledger extent of 1206 stops before the final RET 8.

## Why it did not land

1. The thunk table contradicts `updatePos` (p_false 1.96e-04), so the row needs its address name.
   360 `updatePos`/`UpdatePos` spellings over access, const, return and parameter forms all failed.
2. `pin_consistency --delta` refuses the row while the `updatePos` pin at thunk 0x00013647 exists.
3. Retiring that pin means editing `Object.cpp` (`Object::setLayer` calls it). Any edit there makes
   the hook check the whole unit, which already fails on master at 46587396: eight DIR32 findings
   in four `getModuleNameKey` bodies (ObjectDefectionHelper, ObjectRepulsorHelper, ObjectSMCHelper,
   ObjectWeaponStatusHelper).

## To finish

- Clear those four guard names first. Retail 0x012EF538, 0x012EF548, 0x012EF550 and 0x012EF570 are
  data rows owned by `GlobalFlagClearers_01.cpp` as `g_Va...`; `Object.cpp` emits the same cells as
  the static guards `??_B?1??getModuleNameKey@...@51`. One datum has two owners.
- Apply `retire-updatepos-pin.patch.txt` in its own commit, with the trailer
  `Identity-Override: ?rva003E9D80@Pathfinder@@QAE_NPAVObject@@PBUCoord3D@@@Z 0x00013647`. The gate
  accepted that override (caller 0x002284D0).
- Then land the body with `add_match.py ... 0x003E9D80 1213 ... --replace-rva 0x003E9D80`.

## What made it exact

The bank held a hand-decoded claim helper. Retail is the plain condition
`if (cell && (cell->getPosUnit() == 0 || cell->getGoalUnit() == obj->getID())) cell->setPosUnit(...)`
with accessors that name their result: `ObjectID id = m_info ? m_info->m_posUnitID : 0; return id;`.
The same condition with `return m_info ? ... : 0;` differs in 871 bytes, and with a copied info
pointer in 225. VC7.1 `/DNDEBUG /MD /EHsc`.
