# Draft files git pairs with the wrong source

Not renames. `tools/name_regression.py` compares a deleted draft with the added
source that git considers its rename. Over the range of this set git mixes some
of them up, so names are compared between unrelated functions:

- `attempts/0x001e9fd0.cpp` is paired with `Rva002417E0MemberMove.cpp`.
  That body landed in `WeaponRva001E9FD0PrivateFire.cpp`.
- `attempts/0x002417e0.cpp` is paired with `WeaponRva001E9FD0PrivateFire.cpp`.
  That body landed in `Rva002417E0MemberMove.cpp`.

Each landing commit passed the same check on its own, against the right file.
