# Outer named-lookup cleanup at 00C61899: return-view unification

## BFME 1 target evidence

The matched 196-byte parent `Rva009EBEC0` at `009EBEC0` pushes handler
`00C618B2`, selecting FuncInfo `00E510C4`. Its state-0 action at `00C61899`
tests guard bit 4 in `[ebp-14]`, clears it, loads the hidden result at
`[ebp+4]`, and tail-jumps through ILT `00027C41` to the already matched
12-byte destructor at `0005C640`. The conditional RET at `00C618B1` and the
next handler at `00C618B2` prove the complete 25-byte extent. The parent and
destructor are independent BFME 1 evidence, not donor addresses.

The old parent claim is
`?Rva009EBEC0@@YA?AVAssetReference@@ABVAssetName@@@Z` at `009EBEC0`. The
corrected claim is
`?Rva009EBEC0@@YA?AVRva009EBCE0AssetReference@@ABVAssetName@@@Z` at the same
RVA. The source now returns the existing address-qualified handle consistently
for the public result and both conditional arms. The canonical `Find_Asset`
provider and its declaration remain unchanged. The one-pointer result
representation, ushort reference count at object +4, and Release_Ref tail are
established by `0005c640-registry-return-lifetime.md` and the matched parent.

## Source repair and verification scope

`game/Libraries/Source/assetmanager/assetmanager.cpp` changes only the
wrapper's return type from the nominal `AssetReference` to the existing
`Rva009EBCE0AssetReference`. The typed member-pointer union and canonical
provider are retained. The parent body and the state-1 cleanup are verified
together by the normal scoped build. The outer state-0 cleanup is then
admitted with its actual compiler label; no new destructor alias or
forwarding body is introduced.

BFME 2 revision `3252f8ecf0ebd738896f2aea4780279ed29538b8`,
`Code/Libraries/Source/WWVegas/WW3D2/RegistryPrototypeLookup.cpp`, supplied
the consistent handle-lifetime pattern. The sibling donor unit was reviewed.
No donor address, header, compiler override, or semantic class name is
imported; the BFME 1 parent, unwind graph, extent, and callee identity above
are independently established.
