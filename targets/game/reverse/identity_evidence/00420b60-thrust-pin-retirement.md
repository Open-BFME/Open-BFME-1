# 0x00420B60: retire the ILT-contradicted calcPhysicsXformThrust pin

The pin of the Zero Hour name `Drawable::calcPhysicsXformThrust` on the thunk 0x00027651 is
contradicted by `tools/ilt_oracle.py` (p_false=4.57e-04): the name falls outside every window of
the slot. It is replaced by an address-qualified spelling, as in
20261224-optimizedir-00401070-pin-retirement.md. `Drawable.cpp`, the only source that uses the
name, takes the new spelling through a macro in front of its header. No caller byte changes. This
lets the exact C++ body of 0x00420B60 land.

pin-identity-override: ?calcPhysicsXformThrustRva00420B60@Drawable@@IAEXPBVLocomotor@@AAUPhysicsXformInfo@1@@Z 0x00027651 caller=0x004213F0 the matched hand-written Drawable::calcPhysicsXform calls this thunk with the address-qualified name; the old pin is retired as ILT-contradicted
