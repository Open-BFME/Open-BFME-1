# 0x007D5020: postRender of the filter Rva007D6B70

The saved partial draft used the class name `ScreenZoomFilter` and a by-value
`Coord2D`. Nothing in the retail image supports that name:

- The matched constructor of `Rva007D6B70` installs the vftable at 0x01128B24.
  Slot 3 reaches 0x007D5020 through ILT 0x0003F4AE, and the matched `set` of the
  same class (0x007D62F0) is slot 5.
- `tools/ilt_oracle.py check` answers CONTRADICTED for `postRender` of
  `ScreenZoomFilter` with the old signature and with the current one.
- The body reads the fourth argument as a pointer to two floats and returns with
  `ret 0x10`, so the four arguments are the mode, the scroll delta by reference,
  the extra-render flag by reference and the display size.

The row therefore keeps the address-derived class that its constructor and `set`
already use.
