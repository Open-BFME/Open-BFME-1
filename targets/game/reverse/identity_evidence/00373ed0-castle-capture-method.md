# 0x00373ED0: placeholder `method` replaced by the address name

The banked attempt called this body `method` on a stand-in struct. That word
was never a recovered name.

- The body reads the object at `this+8` and the module data at `this+4`, calls
  `canUnpack` through ILT 0x00019E34 on the same `this`, and calls
  `CastleBehavior::isPlayerAllowedToCapture` through ILT 0x000089F9 on the
  same `this`. So the owner is CastleBehavior.
- The BFME 2 twin (open-bfme-2, `CastleBehaviorRva00398E9A.cpp`) also has only
  an address name for this method.

No source or string gives the original method name, so it stays
`rva00373ED0`.
