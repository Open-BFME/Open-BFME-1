# 0x0042A270: the four-argument effect function of ParticleSystemFXNugget

`doFXObj` (0x0042B120, matched in `FXList.cpp`) calls ILT 0x0000F105 with the
position, the matrix, the object and the secondary object. Zero Hour and
Open-BFME-2 call this function `reallyDoFX`. The pin
`?reallyDoFX@ParticleSystemFXNugget@@IBEXPBUCoord3D@@PBVMatrix3D@@PBVObject@@2@Z`
at that ILT is CONTRADICTED by `tools/ilt_oracle.py check`. The same name with a
class `Coord3D` (`IBEXPBVCoord3D@@`) is CONFIRMED, but this project declares
`Coord3D` as a struct. So the pin and the call in `FXList.cpp` get an
address-derived name.

pin-identity-override: ?rva0042A270@ParticleSystemFXNugget@@IBEXPBUCoord3D@@PBVMatrix3D@@PBVObject@@2@Z 0x0000F105 caller=0x0042B120 matched hand-written caller doFXObj calls ILT 0x0000F105 directly; the previous reallyDoFX pin is contradicted by the ILT
