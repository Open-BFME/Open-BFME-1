# 0x0023E5F0: HordeContainModuleData::parseComboInfo, not WeaponStore::postProcessLoad

- The FieldParse table at rva 0x00CAF700 pairs the key "ComboHorde" (string at
  rva 0x00CAF664) with the ILT thunk 0x0004A417, whose target is 0x0023E5F0. The
  same table holds "SplitResult" with `parseHordeContainSplitResult` (0x0023E420).
- The body is a cdecl INI field parser: it reads tokens from argument 1 and
  appends to the vector in argument 3. A `WeaponStore` virtual without arguments
  cannot do that.
- Its messages name the caller: "' in HordeContain's ComboHorde line" and
  "' requested for HordeContain's InitiateVoice".
- The ILT order contradicts `?postProcessLoad@WeaponStore@@UAEXXZ` for this
  address (`ilt_contradicted_baseline.txt`), and the first eight slots of the
  `WeaponStore` vtable do not reach it.
- `ilt_oracle.py` confirms `?parseComboInfo@HordeContainModuleData@@SAXPAVINI@@PAX1PBX@Z`
  as exact (p_false 2.1e-3). It was one of 57 spellings tried, 56 of them were
  not confirmed, so the oracle alone would leave about a 1 in 9 chance of an
  accident. The form is that of the neighbour that fills RankInfo,
  `?parseRankInfo@HordeContainModuleData@@SAXPAVINI@@PAX1PBX@Z` (0x00244B10).
