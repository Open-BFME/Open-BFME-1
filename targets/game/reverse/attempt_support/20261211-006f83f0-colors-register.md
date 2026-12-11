# 0x006F83F0 colors ECX/EDX residue (2026-12-11)

Bank `targets/game/reverse/attempts/0x006f83f0.cpp` (618/618 B, 95 diffs) kept;
the cleaner `attempt_history/0x006f83f0/22bbe3c5...json` source reprobes 618 B,
98 diffs, shape 0.990, first +0x156.

Residue: retail moves the Get_Color_Array result into EDX (spilled to the dead
curVertex home [esp+0x5c], reloaded at the loop head); ours uses ECX. With ECX
free, retail hoists the `this` reload (`mov ecx,[esp+0x18]`) into the X row;
ours loads it into EAX after the vertex pointer dies. Everything else in the
loop is the same rotation mirrored.

Ruled out this pass (all 98 diffs or worse, VC7.1 /O2 sweep shim flags):
- colors: const, `!colors ?`, named local, if/else (102), declared before uvs,
  `colors != NULL`, model local for the desc (donor W3DFloor shape)
- vLoc: `position += m_field2c` (donor; frame changes, 116), ctor init (102),
  `vLoc = vertex; vLoc += ...`, operand swap, `const Vector3 &offset` in/out of
  the loop (100-102)
- loop: `Int i` at top / before colors / first, post-increment, vertex decl
  before the uv stores, curVb declared after uvs or before the loop (135)
- upstream rotation toggles (shape_levers "Scratch registers rotate"):
  provider local (614 B), timeOfDay local, direct global view, model local,
  emissive re-peek, uv/colour desc locals (127-131), total local, curVb via
  dest local, alphaByte split, emissive.Set, REF_PTR_RELEASE; those that moved
  anything moved only the x87 row order (102, shape 0.969)
- body compiled in the matched sibling TU Rva006F8720GetModelIndices.cpp
- shape_search over 9 of the above choices: 61 trials, no improvement

Donor: open-bfme-2 e2e99959 Code/.../W3DFloorBuffer.cpp (Rva006F8700Owner::rva006F83F0,
WorldBuilder W3DFloor::getModelVertices evidence) -- names stay address-derived here.
