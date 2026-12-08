# WeaponTemplate::adjustTargetPositionOnVictim at 0x001E65C0

BFME 1 retail has five callers through ILT 0x00001C17. The matched
Weapon::bfmeGetLOSVictimPos and BezierProjectileBehavior calls pass the
WeaponTemplate in ECX, a result buffer, two Object pointers and a flag.
The callee tests the flag byte, copies three floats to the result buffer and
returns its address in EAX. RET 0x10 at +0x1B9 and INT3 at +0x1BC give 444 bytes.
The diagnostic filename at VA 0x010A1378 names GameLogic/Object/Weapon.cpp
(line 1581 in the random-number call). The WB1 file row and aligned chain/direct
name row in ea_evidence.csv point to the same file and method.

The ILT oracle confirms
`?adjustTargetPositionOnVictim@WeaponTemplate@@QBE?AVCoord3D@@PBVObject@@0_N@Z`
at this address and contradicts the prior explicit-output `getAimPosition`
decoration on the thunk. The target's exact match uses a const member, a
class-keyed return by value, two const Object pointers and a bool. The old
callers establish the machine interface independently of the name in their
declarations.

## Donors and frame layout

Open-BFME-2 e2e99959950e6eebfe1ced5663aa05de320afc52,
`Code/GameEngine/Source/GameLogic/Object/WeaponTemplateTargetPositions.cpp`,
has the same target selection sequence at 0x002CAB3A. It returns a
three-component value, passes the random value directly as a contact query
argument, and keeps a distinct addition on the ordinary height path.
It uses SSE, its own helper layout and a different method decoration.
BFME2-Rebuild 2d1a75fbbfeffeb877935dcdeed26a55a8aa488a,
`include/Common/Coord3D.h`, supplies the componentwise copy constructor shape.
BFME 1's WWMath header declares this constructor and the 12-byte layout. The
canonical BFME 1 Object header supplies m_cachedPos at +0x38 and m_geometryInfo
at +0xAC. The BFME 1 clamp reads a float at GlobalData+0x1274.

The October 30 bank had 34 displacement differences in 444 bytes. With VC7.1
/O2 /DNDEBUG /MD /EHsc, a trivial by-value coordinate copy produced 468 bytes.
A componentwise copy constructor and plain returns produced all 444 bytes,
including the 12-byte frame. Retail reuses the incoming victim slot for the
AsciiString and the incoming bool slot for the height delta. This establishes
the effect of the copy on this body. It does not identify a unique source spelling.

## Relocations and source placement

The compiled body has 17 relocation operands. Ten REL32 calls cover the +0x80
string getter via ILT 0x00022B3D, the Object bone and contact queries via
0x00019F42 and 0x00034E91, the random number, geometry, two kind checks,
two status checks and string release. The other seven cover exception handling
(five operands), the filename literal and TheWritableGlobalData. The random range upper bound is the integer 12345678 (PUSH immediate), also
written in decimal by the donor. The two Object
query providers at 0x001BF9E0 and 0x001C3160 export struct-keyed pointer arguments.
Their checked symbols are used directly with the native member-call ABI.

The ownership map proposes Weapon.cpp for both this row and the string getter
at 0x001E2640. It has no approved entry for this address. Weapon.cpp includes
the Zero Hour struct-keyed Coord3D declaration. This recovery uses the existing
Weapon.cpp split containing that getter so the by-value return can use BFME 1's
class-keyed WWMath coordinate. All four matched C++ callers now name the
typed WeaponTemplate::j_00001c17 entry in Weapon_bfmeGetLOSVictimPos.cpp.
The verified hand-written thunk names the recovered
method in its E9 operand, independently checkable against the retail E9 and
the ILT decoration oracle. The frozen generated ASM caller at 0x001E9380 still
uses the self-addressed symbol for the actual slot. Its E8 was reverified after
retiring the contradicted getAimPosition pin. The two obsolete linker aliases
were removed from the scatter and Bezier update callers.

pin-identity-override: ?adjustTargetPositionOnVictim@WeaponTemplate@@QBE?AVCoord3D@@PBVObject@@0_N@Z 0x001E65C0 caller=0x00001C17 the 5-byte hand-written ILT thunk names the method in its E9 to the body; ILT confirms this signature and contradicts the previous getAimPosition pin, while the verified game callers pass its result buffer, two objects and flag
