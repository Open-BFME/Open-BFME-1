# Method name of the lightning emission position callback, RVA 0x005FB530

The earlier draft `targets/game/reverse/attempts/0x005fb530.cpp` called this body
`FXParticleSystem::LightningEmissionModule::getPosition`. The class is kept. The
method name is not supported by the thunk table, so the row uses
`rva005FB530`.

- The body is slot 6 of the primary vtable that the lightning emission module
  constructors install, reached through the incremental-link thunk 0x000285CE.
  This supports the owner, not a method name.
- `python3 tools/ilt_oracle.py check` reports the draft's decorated name,
  `?getPosition@LightningEmissionModule@FXParticleSystem@@UAE?AVCoord3D@@MMHH@Z`,
  as CONTRADICTED at 0x005FB530 (p_false=4.57e-04, outside every window of
  slots 20086 to 20092).
- The same check was run for 23 parameter spellings of `getPosition` with this
  owner, each with `class Coord3D` and `struct Coord3D` results. All 46 names are
  contradicted, so a wrong parameter type does not explain the result.
- The line and sphere emission modules use `getPosition` for the same slot. That
  comes from the Zero Hour emission cases and does not show the retail spelling.

The body itself is byte-exact and does not depend on the method name.
