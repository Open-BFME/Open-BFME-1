# 0x003E3F70: the Pathfinder method Zero Hour calls removePos

A pin and the bank draft called this body `?removePos@Pathfinder@@QAEXPAVObject@@@Z`.
The pin is now `?rva003E3F70@Pathfinder@@QAEXPAVObject@@@Z`.

- The class: the body calls the matched `?getRadiusAndCenter@Pathfinder@@` and
  `?getCell@Pathfinder@@` on its own `this`, and `Object::setLayer` (0x001BEBB0)
  reaches it on the pathfinder field of TheAI.
- What it does: the same steps as Zero Hour's `Pathfinder::removePos`.
- The member name: `python3 tools/ilt_oracle.py check
  '?removePos@Pathfinder@@QAEXPAVObject@@@Z' 0x003E3F70` answers CONTRADICTED
  (p_false 1.96e-04), also with const, protected, private, virtual and Bool
  spellings. BFME renamed or re-typed the method, and no export or string gives
  the new name. The pin at the
  thunk 0x0001D9DA and its callers use the address-derived name.

pin-identity-override: ?rva003E3F70@Pathfinder@@QAEXPAVObject@@@Z 0x0001D9DA caller=0x002289F0 the matched OpenContain::exitObjectInAHurry calls ILT 0x0001D9DA at +0x241 under the address name; the old removePos pin is retired as ILT-contradicted

Landed: the 424-byte body matches from game/GameEngine/Source/GameLogic/AI/PathfinderRva003E9D80.cpp,
beside the position update. The aligned frame that stopped the bank appears once
getRadiusAndCenter's own body is visible to this caller.
