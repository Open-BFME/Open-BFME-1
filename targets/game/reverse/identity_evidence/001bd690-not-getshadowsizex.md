# 0x001BD690 is not `?getShadowSizeX@ThingTemplate@@QBEMXZ`

The `gen-alias` row at RVA 0x001BD690 (`?dup_001bd690@@YAXXZ`, 7 B,
`object-symbol=?getShadowSizeX@ThingTemplate@@QBEMXZ`) rests only on seven
matching bytes: the body is `fld dword ptr [ecx + 0x1F8]; ret`, and the Zero
Hour donor header that this tree resolves `Common/ThingTemplate.h` to places
`m_shadowSizeX` at +0x1F8, so the donor-derived compile emits the same
instruction. Exact bytes are not an identity (AGENTS.md, "Names and identity").

Two independent matched BFME 1 bodies put the shadow block at +0x3C8:

* 0x007626F0 `?allocateShadows@W3DModelDraw@@UAEXXZ` (363 B) loads the
  template's +0x3C8 / +0x3CC / +0x3D0 / +0x3D4 / +0x3E0 / +0x3E4 / +0x482.
* 0x00763230 `?setTerrainDecal@W3DModelDraw@@UAEXW4TerrainDecalType@@@Z`
  (294 B, a different TU) loads +0x3C8 / +0x3CC into the decal's size fields.

BFME 1 therefore keeps the shadow size at +0x3C8, and a getter with that name
would have to load +0x3C8; the body at 0x001BD690 loads +0x1F8, so it is a
different float accessor of the same cluster (the neighbours at 0x001BD680
read byte +0x3AC of the same class). The address keeps its opaque name; the
`object-symbol` alias is a donor-layout coincidence, not a BFME 1 identity.

Consequence worked in the same commit: `W3DModelDrawAllocateShadows.cpp`
stopped calling that donor inline getter (it now reads its +0x3C8 members
directly, byte-identically), so it no longer emits a
`?getShadowSizeX@ThingTemplate@@QBEMXZ` COMDAT that is not retail's body
(link queue row 46, `losers`, 362 B, census bae96e9c26). The donor header's
+0x1F8 view is still what `W3DModelDraw.cpp` compiles against; that is a
shared-header question, not a per-TU one, and it is recorded here rather than
edited.
