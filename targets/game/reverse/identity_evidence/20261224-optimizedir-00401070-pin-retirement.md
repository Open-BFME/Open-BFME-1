# 0x00401070: retire the ILT-contradicted bfmeOptimizeDir pin (2026-12-24)

The descriptive pin at ILT 0x00049DEB is contradicted by
`tools/ilt_oracle.py` (p_false=5.87e-04): the name falls outside every window
of the slot. It is replaced by an address-qualified descriptive alias, as in
20261220-issue-210-pin-retirement.md, and the four sources that declare or
call the ILT use the new spelling. No caller byte changes. This lets the exact
C++ body of 0x00401070 land under an address-qualified name.

pin-identity-override: ?bfmeOptimizeDirRva00401070@Path@@QAEXPBVObject@@PBUCoord3D@@H_N@Z 0x00049DEB caller=0x003E10F0 matched hand-written Pathfinder::buildActualPath calls ILT 0x00049DEB with the address-qualified name; old bfmeOptimizeDir pin retired as ILT-contradicted
