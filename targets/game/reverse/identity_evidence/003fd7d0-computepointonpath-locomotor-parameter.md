# 0x003FD7D0: locomotor parameter type of Path::computePointOnPath

The draft `attempts/0x003fd7d0.cpp` spelled the second parameter `Locomotor *`.
The landed body spells it `Rva001B7200Locomotor *`.

- symbols.csv pins `?computePointOnPath@Path@@QAEXPAVObject@@PAVRva001B7200Locomotor@@PAURva001B7200PathPoint@@_N@Z`
  on the thunk 0x00008A9E, which jumps to this body.
- `Locomotor_rva001B7200.cpp` and `RunReadyAction0027A7A0.cpp` call it by that name, so a
  definition under any other spelling leaves them unresolved.
- The spelling with `Locomotor` was tried before and refused as contradicted by the
  thunk table (`name_agreed.csv`, `Locomotor_rva001B7200.cpp`).

This does not claim that the class is not Locomotor. The body still calls
`Locomotor::getPreferredHeight` on it; only the type name in the signature follows
the pin.
