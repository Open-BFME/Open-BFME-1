# 0x0109DEF0 is ??_7Locomotor@@6B@

BFME 1 target evidence:
- The matched Locomotor constructor ??0Locomotor@@IAE@PBVLocomotorTemplate@@@Z
  at 0x001B60E0 (LocomotorConstructor.cpp) stores this vtable as the object's
  vptr. The constructor body byte-matches retail.
- Retail .rdata at VA 0x0109DEF0 holds four code pointers then a zero dword:
  slot 0 = VA 0x0043AFDF (ILT ?j_0003afdf -> 0x001B63B0, the scalar deleting
  destructor); slot 1 = VA 0x0040E57A (ILT ?j_0000e57a -> 0x001B6390, a 1-byte
  ret — crc); slot 2 = VA 0x00446709 (ILT ?j_00046709 -> 0x001B63A0, a 6-byte
  literal name getter returning the string "Locomotor"); slot 3 = VA 0x0040E228
  (ILT ?j_0000e228 -> 0x001B6410). The zero dword at +0x10 terminates the
  table; the bytes at +0x14 read "Locomotor" (the class name string).
- Slot 2 returning the literal "Locomotor" is the same identity pattern the
  TurretStateMachine repair used (its slot 2 returns "TurretStateMachine").
- The class name string immediately following the table confirms the identity.
- tools/ilt_oracle.py CONFIRMS ??_GLocomotor@@UAEPAXI@Z at 0x001B63B0
  (p_false=3.78e-03), the slot 0 target.

The dir32 ledger records this address as _bfmeVftTH, an extern C datum name
that no C++ class can emit and no source file spells. The constructor emits
??_7Locomotor@@6B@ through the class definition; this data row gives that name
ledger ownership so the stale _bfmeVftTH record can be retired.
