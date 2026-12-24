# ILT 0x0002A284: retire the contradicted applyMotiveForce pin

The pin called the 990-byte body at 0x0029AC40
`?applyMotiveForce@PhysicsBehavior@@QAEXPBUCoord3D@@@Z`. It is now
`?rva0029AC40@PhysicsBehavior@@QAEXPBUCoord3D@@@Z`.

- The name: `python3 tools/ilt_oracle.py check
  '?applyMotiveForce@PhysicsBehavior@@QAEXPBUCoord3D@@@Z' 0x0029AC40` answers
  CONTRADICTED (p_false 4.57e-04).
- The body: Zero Hour's applyMotiveForce sets an expiry frame around applyForce.
  This one reads the terrain height, computes a landing position and flight time
  and passes them to 0x0029AB10 (00132ae0-0029ac40-contracts.md).
- What stays: the class, the thiscall and the one pointer to three floats, which
  the matched callers use. No evidence gives the real name, so the method is
  called by its address.

pin-identity-override: ?rva0029AC40@PhysicsBehavior@@QAEXPBUCoord3D@@@Z 0x0002A284 caller=0x001D64B0 the matched ApplyRandomForceNugget create calls ILT 0x0002A284 under the address name; the old applyMotiveForce pin is retired as ILT-contradicted
