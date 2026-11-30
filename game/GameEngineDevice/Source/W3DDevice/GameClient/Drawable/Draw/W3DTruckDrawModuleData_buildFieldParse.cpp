// cl: /DNDEBUG /MD /EHsc

// W3DTruckDrawModuleData::buildFieldParse, retail 0x0077F760. Thirty bytes: it
// forwards to the base class builder through the incremental-link thunk at
// 0x00022584, then adds its own table at an offset of zero.
//
// The module data factory for W3DTruckDraw at 0x006BF4F0 pushes this address
// before it calls INI::initFromINIMultiProc, which names the class. The table
// it adds sits at 0x01126280 and runs Dust, DirtSpray, PowerslideSpray and the
// tire bones. Those rows carry member offsets 0x15C through 0x1AC, the same
// twenty-one strings the matched destructor
// ??1W3DTruckDrawModuleData@@UAE@XZ at 0x0077F920 releases in reverse.

#include "../../../../../../GameEngine/Include/Common/ScalarTypes.h"

class INI;
#include "../../../../../../GameEngine/Include/Common/FieldParse.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/INI.h
class MultiIniFieldParse
{
public:
	void add( const FieldParse *table, UnsignedInt offset );
};

extern "C" void __identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);

// The truck-draw module's own table at retail VA 0x01126280: 26 FieldParse
// entries and the all-zero 16-byte terminator, 432 B.  Its offsets run to 0x1B8,
// the same span the matched destructor releases in reverse.
extern const FieldParse TheW3DTruckDrawModuleDataFieldParse[] =
{
	{ "Dust",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x15c },
	{ "DirtSpray",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x160 },
	{ "PowerslideSpray",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x164 },
	{ "LeftFrontTireBone",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x168 },
	{ "RightFrontTireBone",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x16c },
	{ "LeftRearTireBone",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x170 },
	{ "RightRearTireBone",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x174 },
	{ "MidLeftFrontTireBone",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x178 },
	{ "MidRightFrontTireBone",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x17c },
	{ "MidLeftRearTireBone",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x180 },
	{ "MidRightRearTireBone",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x184 },
	{ "MidLeftMidTireBone",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x188 },
	{ "MidRightMidTireBone",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x18c },
	{ "LeftFrontTireBone2",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x190 },
	{ "RightFrontTireBone2",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x194 },
	{ "LeftRearTireBone2",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x198 },
	{ "RightRearTireBone2",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x19c },
	{ "MidLeftMidTireBone2",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x1a0 },
	{ "MidRightMidTireBone2",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x1a4 },
	{ "TireRotationMultiplier",	__identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x1bc },
	{ "PowerslideRotationAddition",	__identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x1c0 },
	{ "CabBone",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x1a8 },
	{ "TrailerBone",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x1ac },
	{ "CabRotationMultiplier",	__identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x1b0 },
	{ "TrailerRotationMultiplier",	__identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x1b4 },
	{ "RotationDamping",	__identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x1b8 },
	{ 0, 0, 0, 0 }
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/Module/W3DModelDraw.h
class W3DModelDrawModuleData
{
public:
	static void buildFieldParse( MultiIniFieldParse &p );
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/Module/W3DTruckDraw.h
class W3DTruckDrawModuleData : public W3DModelDrawModuleData
{
public:
	static void buildFieldParse( MultiIniFieldParse &p );
};

// ?buildFieldParse@W3DTruckDrawModuleData@@SAXAAVMultiIniFieldParse@@@Z
/*static*/ void W3DTruckDrawModuleData::buildFieldParse( MultiIniFieldParse &p )
{
	W3DModelDrawModuleData::buildFieldParse( p );
	p.add( TheW3DTruckDrawModuleDataFieldParse, 0 );
}
