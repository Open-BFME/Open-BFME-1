# Matrix3D default constructor and the two three-byte bodies

BFME 1 has two distinct functions with bytes 8B C1 C3. Each returns
ECX in EAX and ends before INT3 padding. Each has its own five-byte
incremental-link thunk. The instructions alone cannot identify either.

* At 0x000C8DD0, the old icf-closed row `??0Matrix3D@@QAE@XZ` disagrees
  with slot 55559 (ILT 0x00044D28). The slot accepts buckets 32604
  through 32615 and the constructor hashes to 33085. A scan of the
  image for pointers to the body and its ILT, plus E8/E9 targets in
  .text, found only the ILT jump to the body. Preserve the observed
  this-returning behavior as `?self@Rva000C8DD0Self@@QAEPAV1@XZ`.
  No more specific role for this function is established.
* At 0x000FC6E0, the previous `?self@Rva000FC6E0Self@@QAEPAV1@XZ`
  is the actual `??0Matrix3D@@QAE@XZ`. Slot 56162 at ILT 0x000458EF
  accepts 33082 through 33089. The oracle confirms an exact fit
  (p_false 5.22e-04). The existing name in symbols.csv and its DIR32
  entry both name the callback at VA 0x004458EF.

Three independent BFME 1 array construction sites push VA 0x004458EF
and a 48-byte stride before calling the vector constructor iterator
through ILT 0x0000AE5C. The offsets below identify the callback operands.

| Operand RVA | Retail caller | Corresponding BFME 1 array |
| --- | --- | --- |
| 0x002D39F5 | BaseUpgrade::upgradeImplementation | boneTransforms[32] |
| 0x007757F8 | W3DModelDraw::getPristineBonePositionsForConditionState | tmpMtx[MAX_BONE_GET] |
| 0x007B2681 | W3DProjectedShadowManager::project007B23F0 | rotations[2] |

This also agrees with the prior Vector3 retirement in deleted_rows.csv.
The separate SpawnPoint handoff at attempt_support/000c8dd0-matrix3d-comdat-odr-20261210.md
concerns a different call shape. At 0x002D1920 retail pushes VA
0x00445561 for three 16-byte Vector4 rows. Its source is unchanged here.

The original Thing.cpp object already emits the correct three-byte
Matrix3D constructor. In BaseUpgradeUpgradeImplementation.cpp the implicit
constructor instead emitted a 35-byte loop over Vector4 constructors.
Declaring the existing constructor explicitly removes that copy. The
578-byte caller retains all its instructions and relocations, including
the Matrix3D callback at +0x85.

BFME2-Rebuild 79181872 include/WWMath/Matrix3D.h also describes a
0x30-byte matrix with three Vector4 rows. Open-BFME-2 e2e99959 records
a 22-byte default constructor in Code/Libraries/Source/WWVegas/WWMath/colmathsphere.cpp.
Its implementation and addresses do not transfer. The BFME 1 decision
follows the three retail operands, ILT slots and emitted BFME 1 copies.
