# INIException ownership and assignment

The exception belongs with the INI reader. WorldBuilder 1.03 records
`Z:\LOTR\Code\Libraries\Source\ini\INI.cpp`. Its separate exception
filename is unknown. We group the class in `Libraries/Source/ini/INIException.cpp`
based on the following code and data relationships.

* The editor's `.?AVINIException@@` type descriptor at RVA 0x00F9EA14
  leads through the eight-byte catchable type to ThrowInfo 0x00EE6C9C.
  Its copy constructor 0x001076E0 clears the pointer and calls 0x00119680.
  Its unwind destructor is 0x00107700. The formatter at 0x00119610
  passes 2047 and VA 0x0141D808 to the formatting import.
* The same walk in retail goes from 0x00EA6FD4 to ThrowInfo 0x00DDFC30.
  See [the ILT proof](00061bd0-iniexception-dtor-copyctor.md) for copy
  0x00061BB0 and unwind 0x00061BD0. The copies are 25 bytes each and
  have identical instructions outside their direct call displacement.
  Retail's 103-byte formatter at 0x00850600 and assignment at 0x00850670
  begin the INI library block. The 2048-byte buffer at VA 0x0130C650 ends
  at the INI block list 0x0130CE50, followed by s_xfer and the macro map.
  The constructor stores its integer at +4 and the new message at +0.
  This and the destructor freeing +0 contradict the reversed field types
  in the majority of the private views reported by class_contract.
* At 0x00850670 replace `?bfmeAssignVSB@BfmeStrVSB@@QAEAAV1@ABV1@@Z`
  with `??4INIException@@QAEAAV0@ABV0@@Z`. The typed copy constructor
  passes its source to this body. Both executables compare this with the
  source, skip self-assignment, free the old array, deep-copy the message
  if present, copy +4 and return this with ret 4. Both functions end at
  +106 before INT3 padding. The shared header preserves the two-field
  layout. VC7.1 needs the array operators declared by <new> for these
  calls to target 0x00881EF0 and 0x00881F70.

Open-BFME-2 e2e999599, Code/GameEngine/Source/Common/INI/INIExceptionCtor.cpp
and reverse/functions.csv, supplies the operator and copy constructor
relationship. Its _mbscpy call, linker alias, and engine placement do
not transfer. BFME2-Rebuild d4b755ce6, include/Common/INIException.h and
src/Code/Libraries/Source/ini/INI.cpp, has the same size and documents
shared exception machinery. GeneralsMD GameEngine/Include/Common/INIException.h
has just the message and cannot provide this layout.

The [library link checks](ini-link-providers.md) cover the separate
floating-point mode provider and INI's other dependencies.
