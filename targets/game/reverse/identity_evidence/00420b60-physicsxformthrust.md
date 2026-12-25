# 0x00420B60: thrust physics transform of Drawable, now C++

The row was a byte dump under the placeholder `?Rva00420B60@@YAXXZ`. It becomes C++ as the
member `Drawable::calcPhysicsXformThrustRva00420B60( const Locomotor *, PhysicsXformInfo & )`.

- The matched dispatcher `?calcPhysicsXform@Drawable@@IAE_NAAUPhysicsXformInfo@1@@Z` (0x004213F0)
  calls the thunk 0x00027651, which jumps here, for the thrust appearance, next to the matched
  wheels (0x0041F2A0) and treads (0x004143F0) bodies.
- The receiver, `ret 8`, and the uses of the locomotor's stiffness and damping values agree with
  the signature of Zero Hour's `Drawable::calcPhysicsXformThrust`. All 1,743 bytes match.
- The thunk table contradicts the Zero Hour name `Drawable::calcPhysicsXformThrust` for this slot
  (ilt_oracle.py, p 4.6e-04). Its pin on 0x00027651 is retired and replaced by this
  address-qualified name, which `Drawable.cpp` now uses for its call. No caller byte changes.

The codegen blocker recorded in `00420b60-masm-codegen-blocker.md` is solved: both products of each
footprint corner are in parentheses, which the instruction scheduler counts.
