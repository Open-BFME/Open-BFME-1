# Link queue #50: ??_7WeaponStore@@6B@ (VA 0x010A13C8)

Census bf1a878182. Three COMDAT emitters: Weapon.cpp (first, kept, `wrong`, 6-slot Zero Hour SubsystemInterface view), WeaponStoreDestructor.cpp and WeaponStoreDeletingDestructor.cpp (`unknown`, 1-virtual views). Queue files: the two destructor TUs.

Retail table, read from the image (RVA = VA - 0x400000):

| slot | retail | target body | ledger row at the target |
| --- | --- | --- | --- |
| 0 | ILT 0x000327DB | 0x001E7F20 | ??_GWeaponStore@@UAEPAXI@Z (WeaponStoreDeletingDestructor.cpp) |
| 1 | ILT 0x00018F5C | 0x001E52C0 | ?Rva001E52C0Noop@@YAXXZ (1 B; WeaponStore::init?) |
| 2 | 0x009A1A50 direct | 0x009A1A50 | ?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ |
| 3 | ILT 0x00031831 | 0x001E4350 | ?notifyAll@Rva001E4350@@QAEXXZ (unnamed WeaponStore override) |
| 4 | ILT 0x0000ACE5 | 0x001E27D0 | ledger: ?reset@WeaponStore@@UAEXXZ |
| 5 | ILT 0x0000FFB0 | 0x001E17B0 | ledger: ?update@WeaponStore@@UAEXXZ |
| 6 | ILT 0x00033497 | 0x00067940 | (unnamed) |
| 7 | 0x009A16C0 direct | 0x009A16C0 | ?method@Rva009A16C0@@UAEXXZ (empty base virtual) |

Weapon.cpp's view orders the slots dtor, init, postProcessLoad, reset, update, draw. BFME's SubsystemInterface has more virtuals (loadIniFilesFromLegend at slot 2, and others), and `?postProcessLoad@WeaponStore@@UAEXXZ` (0x0023E5F0) is not in these first eight slots. Several slot owners have address-derived names, so the class contract cannot be written yet.

Same family as the #208/#211/#221/#222-#224 vftable-slot handoffs (2026-12-15) and #30: needs one canonical BFME SubsystemInterface virtual list with proven slot names, then one TU emitting the full table and the other emitters reduced to it.
