# 0x001E9FD0 keeps an address-derived name in place of Weapon::privateFireWeapon

The ILT slot 0x00030A8A (jmp 0x001E9FD0) was pinned as
`?privateFireWeapon@Weapon@@QAE_NPBVObject@@PBUCoord3D@@0H1HHHPAH@Z`. No matched
source called that name: the wrappers in Weapon_privateFireWeaponWrappers.cpp go
through `j_00030a8a`.

- `tools/ilt_oracle.py check` reports the pinned spelling as CONTRADICTED at
  0x001E9FD0, and also the bool-parameter spellings with public, protected and
  private access.
- The pinned signature is wrong as well. The body tests its seventh argument as a
  byte (`mov al,[esp+4Ch]; test al,al` at +0x189), so that argument is a bool.
- The body plays the part of Zero Hour's Weapon::privateFireWeapon. That role is
  not in doubt, only the decorated name.

WeaponStore::createAndFireTempWeapon at 0x001EAAD0 is matched C++ and calls the
slot with the same nine arguments, naming the new symbol.

pin-identity-override: ?rva001E9FD0@Weapon@@QAE_NPBVObject@@PBUCoord3D@@PAV2@H1_N3IPAH@Z 0x00030A8A caller=0x001EAAD0 ilt_oracle CONTRADICTS privateFireWeapon at this slot and the seventh argument is a byte
