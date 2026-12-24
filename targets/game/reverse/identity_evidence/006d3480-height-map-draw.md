# 0x006D3480: `Render` and `apply` were draft labels, not recorded names

- The parked draft `attempts/0x006d3480.cpp` called this body
  `HeightMapRenderObjClass::Render`. The name had no ledger row and no pin.
- `tools/ilt_oracle.py check '?Render@HeightMapRenderObjClass@@UAEXAAVRenderInfoClass@@@Z'
  0x006D3480` answers CONTRADICTED (p_false=1.96e-04).
- The body follows Zero Hour's `HeightMapRenderObjClass::Render`, so the source
  says so in its header, but the method keeps its address as its name.
- The draft used `apply` as a placeholder method on several address-named
  classes. 0x006D2480 is recorded as `Rva006D2480Owner::rva006D2480`; 0x006DA2D0
  and 0x00702920 have no known name, so they are named after their addresses.
