# W3DScriptedModelDraw::getRamp at 0x00766AA0

Corrects the address-derived `Rva00766AA0Owner::forward00769C30`.

BFME 1 evidence:
- `ea_evidence.csv` places 0x00766AA0 in EA's `W3DScriptedModelDraw.cpp`, together with its
  callees 0x007629F0 (the transform adjustment) and 0x00763AC0 (the mesh perimeter).
- The body reads the draw's module data at +4 and its drawable at +8, and calls the draw's
  render object getter at vtable slot 46.
- The fields written through argument 1 are the bridge layout: from, to, bridge width, then the
  from and to corners.
- The matched callers 0x00769B60 and 0x00769C30 pass the draw's bone name by value.

Naming evidence: the BFME 2 WorldBuilder names the same body `W3DScriptedModelDraw::getRamp`
(assert at W3DScriptedModelDraw.cpp:7345). The Open-BFME-2 body at 0x000B9EC2 has the same calls,
the same 1/50 height band and the same output record. BFME 2 adds a fifth argument, which BFME 1
does not have (`ret 0x10`).

The C++ source compiles to all 3386 bytes, so the earlier assembly dump is no longer needed.
Structure donor: Open-BFME-2 e2e9995, `W3DScriptedModelDrawGetRamp.cpp`.

The method name keeps the address (`getRampRva00766AA0`): `tools/ilt_oracle.py` contradicts the
decorations tried for plain `getRamp`, so the exact access or parameter types are not known.
`getPolygonRva00763AC0` keeps its address for the same reason.
