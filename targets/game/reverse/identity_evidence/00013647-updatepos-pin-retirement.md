# 0x003E9D80: the Pathfinder method Zero Hour calls updatePos

A pin called this body `?updatePos@Pathfinder@@QAEXPAVObject@@PBUCoord3D@@@Z`.
The pin is now `?rva003E9D80@Pathfinder@@QAE_NPAVObject@@PBUCoord3D@@@Z`.

- `tools/ilt_oracle.py` contradicts `updatePos` for the body behind ILT
  0x00013647 (p_false 1.96e-04), with void and Bool results, public and protected
  access, and pointer and reference parameters.
- The body returns a Bool: its early exits clear al and the last one sets it.
- It does what Zero Hour's `updatePos` does. No export or string gives BFME's
  name, so the pin and its callers use the address.

pin-identity-override: ?rva003E9D80@Pathfinder@@QAE_NPAVObject@@PBUCoord3D@@@Z 0x00013647 caller=0x002284D0 the matched OpenContain::exitObjectViaDoor calls ILT 0x00013647 under the address name; the old updatePos pin is retired as ILT-contradicted
