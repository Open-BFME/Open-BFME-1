# RunOffMapBehaviorModuleData's destructors at 0x001279D0 and 0x001279A0

Both bodies were credited to Westwood's `BSurface` (ww3d2/txt.cpp), whose
compiler-generated destructors have the same instructions. The bytes cannot
separate the two classes. These BFME 1 facts do:

- `tools/ilt_oracle.py check`: retail's thunk order CONTRADICTS
  `??1BSurface@@UAE@XZ` at 0x001279D0 and `??_GBSurface@@UAEPAXI@Z` at
  0x001279A0. It CONFIRMS `??1RunOffMapBehaviorModuleData@@UAE@XZ` and
  `??_GRunOffMapBehaviorModuleData@@UAEPAXI@Z` at the same addresses.
- The matched constructor `??0RunOffMapBehaviorModuleData@@QAE@XZ` 0x00126760
  installs the vtable 0x0108E9F0. Its slot 0 is ILT 0x00007716, which jumps to
  0x001279A0, and that body calls 0x001279D0 through ILT 0x0000861B.
- 0x001279D0 releases one string at +0x14 with a direct call to
  `StringBase<char>::releaseBuffer` (0x00887940), then restores the base vtable
  0x01073744. The constructor builds a string at +0x14 over the same base.
- The constructor's unit emits both bodies with retail's bytes, from the
  destructor the compiler generates for the class.

The member is an `AsciiString`: 0x00887C90 is `StringBase<char>::set`, and an
inline `~AsciiString` gives the direct release call above.

The base is BehaviorModuleData. The unwind path of the constructor and of
0x001279D0 destroys it through ILT 0x0001921D, which jumps to 0x00122D10. The
oracle CONFIRMS `??1BehaviorModuleData@@UAE@XZ` there and CONTRADICTS the Snapshot,
ModuleData and UpdateModuleData spellings. The unit
spells this base RunOffMapBehaviorModuleDataBase over the canonical Snapshot,
because the Zero Hour units emit a different BehaviorModuleData vtable and
destructor and the link would keep theirs.

Donor, as a lead only: Open-BFME-2's RunOffMapBehaviorModuleDataCtor.cpp and
BFME2-Rebuild's RunOffMapBehaviorModuleData.h both have the AsciiString
`m_runOffMapWaypointName` at +0x14.

No retail address is known for BSurface's own destructors.
