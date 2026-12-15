# Link queue #208, #211, #221: private vftable views are not retail's table

Census 89c4774b53. Same cause as #222-#224 (see the 2026-12-15 note for those).
Facts below come from retail .rdata (dir32 VA = RVA + 0x400000).

## #208 ??_7RAMFile@@6B@ (dir32 0x01143C58)
- RAMFileDestructorThunk.cpp views File with 2 virtuals; retail's table has at
  least 20 slots: 0 scalar dtor 0x9D1C30, 1 open 0x9D1A00, 2 close 0x9D1A40,
  3 read 0x9D1A70, 4 write 0x9D1AD0 (ledger alias of MemoryWriteFile::read, an
  identity to repair), 5 seek 0x9D1AE0, 6 nextLine 0x9D1B30, 7 scanInt, 8
  scanReal, 9 scanString 0x9D1C50, 10-12 File::print/size/position, 13
  readEntireAndClose 0x9D1BF0, 14 0x9D1BE0, 15-16 File lock/unlock, 17 open(File*)
  0x9D2020, 18 openFromArchive 0x9D1CF0, 19 0x9D1BB0. Several of those rows carry
  unrelated Bfme*/Gen* names, so the slot identities are unproven.
- Tried: `extern "C" void *__identifier("??_7RAMFile@@6B@")[]` with novtable
  (as Rva008038F0Tail does for Energy) fails: the class's own `vftable` is the
  same name (C2373 redefinition, C3861 with novtable). Without novtable the
  explicit store compiles but lands after the delete[] (bytes differ) and the
  COMDAT is still emitted.

## #211 ??_7ThingFactory@@6B@ (0x01090E6C) and #221 ??_7DamageFXStore@@6B@ (0x010758F8)
- Both TUs use a 1-virtual private view (ThingFactory) or the ZH header's 6
  SubsystemInterface virtuals (DamageFXStore). Retail's DamageFXStore table has 9
  slots: dtor, 5 ILT thunks (targets 0x67A30, 0x662E0, 0x67930, 0x662F0, 0x66300,
  0x67940, none named), then SubsystemInterface::loadIniFilesFromLegend-adjacent
  slots 0x9A1A50, 0x9A16C0, 0x9A16D0. ThingFactory's table has 11+ slots with the
  same tail. Slot identities are ILT-only; a TU view cannot declare them without
  unresolved or wrongly named externals.

Prerequisite for all three: ILT-confirmed names for the slot targets (or a
canonical class header carrying them), then define the full table in one TU.
