# 0x00410E10: Drawable's LOCO_WINGS transform keeps an address name

- `tools/ilt_oracle.py check` answers CONTRADICTED for
  `?calcPhysicsXformHoverOrWings@Drawable@@IAEXPBVLocomotor@@AAUPhysicsXformInfo@1@@Z`
  at `0x00410E10` (p_false=7.83e-04), also with public and private access.
- The control: the same signature is CONFIRMED for `calcPhysicsXformWheels` at
  `0x0041F2A0`, and the caller `calcPhysicsXform` is CONFIRMED at `0x004213F0`.
  So the signature is right and the method name is what differs.
- The two pins with that name were already in `ilt_contradicted_baseline.txt`.
- The 195-byte body eases one float at Drawable+0x13c toward a value from the
  object's AI and limits it to 0.8. Zero Hour's calcPhysicsXformHoverOrWings
  compiles to 1202 bytes of pitch and roll physics.
- Open BFME 2 has the same body as `Drawable::rva00270B0F`, also unnamed.

The caller, the ILT thunk pin and the body therefore all use
`Drawable::rva00410E10`. The real name is still open.

pin-identity-override: ?rva00410E10@Drawable@@IAEXPBVLocomotor@@AAUPhysicsXformInfo@1@@Z 0x00020865 caller=0x004213F0 the matched hand-written calcPhysicsXform calls ILT 0x00020865 in its LOCO_WINGS case under the address name; the calcPhysicsXformHoverOrWings pins are retired as ILT-contradicted
