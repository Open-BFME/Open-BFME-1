// ?bfmeGetPosition421AE@Object@@QAEPBUCoord3D@@PAU2@0@Z
// cl: /DNDEBUG /MD /EHs-c- /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Igame/GameEngine/Include /Igame/GameEngine/Source/Common/System /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib
// stlport
#include "../../../Include/GameLogic/TerrainLogic.h"
#include "GameClient/Drawable.h"
#include "Common/BitFlags.h"
// Object::bfmeGetPosition421AE is named by DrawableUpdateDrawable.cpp.

class HordeContainInterface
{
public:
#define HC_SLOT(n) virtual void slot##n();
	HC_SLOT(0) HC_SLOT(1) HC_SLOT(2) HC_SLOT(3) HC_SLOT(4) HC_SLOT(5)
	HC_SLOT(6) HC_SLOT(7) HC_SLOT(8) HC_SLOT(9) HC_SLOT(10) HC_SLOT(11)
	HC_SLOT(12) HC_SLOT(13) HC_SLOT(14) HC_SLOT(15) HC_SLOT(16) HC_SLOT(17)
	HC_SLOT(18) HC_SLOT(19) HC_SLOT(20) HC_SLOT(21) HC_SLOT(22) HC_SLOT(23)
	HC_SLOT(24) HC_SLOT(25) HC_SLOT(26) HC_SLOT(27) HC_SLOT(28) HC_SLOT(29)
	HC_SLOT(30) HC_SLOT(31) HC_SLOT(32) HC_SLOT(33) HC_SLOT(34) HC_SLOT(35)
	HC_SLOT(36) HC_SLOT(37) HC_SLOT(38) HC_SLOT(39) HC_SLOT(40) HC_SLOT(41)
	HC_SLOT(42) HC_SLOT(43) HC_SLOT(44) HC_SLOT(45) HC_SLOT(46) HC_SLOT(47)
	HC_SLOT(48) HC_SLOT(49) HC_SLOT(50) HC_SLOT(51) HC_SLOT(52) HC_SLOT(53)
	HC_SLOT(54) HC_SLOT(55) HC_SLOT(56) HC_SLOT(57) HC_SLOT(58) HC_SLOT(59)
	HC_SLOT(60) HC_SLOT(61) HC_SLOT(62) HC_SLOT(63) HC_SLOT(64) HC_SLOT(65)
	HC_SLOT(66) HC_SLOT(67) HC_SLOT(68) HC_SLOT(69) HC_SLOT(70) HC_SLOT(71)
	HC_SLOT(72) HC_SLOT(73) HC_SLOT(74) HC_SLOT(75) HC_SLOT(76) HC_SLOT(77)
	HC_SLOT(78) HC_SLOT(79) HC_SLOT(80) HC_SLOT(81) HC_SLOT(82) HC_SLOT(83)
	HC_SLOT(84) HC_SLOT(85) HC_SLOT(86) HC_SLOT(87)
	virtual const Coord3D *slot88(Coord3D *position, Coord3D *normal);
#undef HC_SLOT
};

class ContainModuleInterface
{
public:
#define CM_SLOT(n) virtual void slot##n();
	CM_SLOT(0) CM_SLOT(1) CM_SLOT(2) CM_SLOT(3) CM_SLOT(4) CM_SLOT(5)
	CM_SLOT(6) CM_SLOT(7) CM_SLOT(8) CM_SLOT(9) CM_SLOT(10) CM_SLOT(11)
	CM_SLOT(12) CM_SLOT(13) CM_SLOT(14) CM_SLOT(15) CM_SLOT(16) CM_SLOT(17)
	CM_SLOT(18) CM_SLOT(19) CM_SLOT(20) CM_SLOT(21) CM_SLOT(22) CM_SLOT(23)
	CM_SLOT(24) CM_SLOT(25)
	virtual HordeContainInterface *getHordeContainInterface();
#undef CM_SLOT
};

// This view includes the virtuals and fields absent from ObjectStatusBits.h.
class Object
{
public:
	virtual void slot0();
	virtual void slot1();
	virtual void slot2();
	virtual void slot3();
	virtual void slot4();
	virtual void slot5();
	virtual void slot6();
	virtual void slot7();
	virtual void slot8();
	virtual void slot9();
	virtual Drawable *getDrawable() const;

	unsigned char m_pad004[0x8c];
	BitFlags<86> m_status;
	unsigned char m_pad091[0x160];
	ContainModuleInterface *m_contain;
	unsigned char m_pad200[0x114];
	PathfindLayerEnum m_layer;

	const Coord3D *bfmeGetPosition421AE(Coord3D *position, Coord3D *normal);
};

// ?bfmeGetPosition421AE@Object@@QAEPBUCoord3D@@PAU2@0@Z
const Coord3D *Object::bfmeGetPosition421AE(Coord3D *position, Coord3D *normal)
{
	ContainModuleInterface *contain = m_contain;
	if (contain != 0)
	{
		HordeContainInterface *horde = contain->getHordeContainInterface();
		if (horde != 0)
		{
			horde->slot88(position, normal);
			return position;
		}
	}

	Drawable *drawable = getDrawable();
	if (drawable != 0)
	{
		const Matrix3D *matrix = drawable->getTransformMatrix();
		Vector3 translation = matrix->Get_Translation();
		Coord3D sample;
		sample.x = translation.X;
		sample.y = translation.Y;
		sample.z = translation.Z;

		if (m_status.test(6))
		{
			PathfindLayerEnum layer = TheTerrainLogic->getLayerForDestination(this, &sample);
			sample.z = TheTerrainLogic->getLayerHeight(
				sample.x, sample.y, layer, normal, true);
		}
		else if (normal != 0)
		{
			TheTerrainLogic->getLayerHeight(
				translation.X, translation.Y, m_layer, normal, true);
		}

		position->x = sample.x;
		position->y = sample.y;
		position->z = sample.z;
		return position;
	}

	if (normal != 0)
	{
		normal->x = 0.0f;
		normal->y = 0.0f;
		normal->z = 1.0f;
	}
	position->x = 0.0f;
	position->y = 0.0f;
	position->z = 0.0f;
	return position;
}

// Callers name this body from outside this file differently. A member wrapper would
// call the body and return, so the jump is written on the symbol itself.
extern "C" void __cdecl __identifier( "?bfmeGetPosition421AE@Object@@QAEPBUCoord3D@@PAU2@0@Z" )();
// ?bfmeGetPosition421AE@Rva001C86B0Object@@QAE?AURva0075BE60Position@@PAUCoord3D@@@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "?bfmeGetPosition421AE@Rva001C86B0Object@@QAE?AURva0075BE60Position@@PAUCoord3D@@@Z" )()
{
	__identifier( "?bfmeGetPosition421AE@Object@@QAEPBUCoord3D@@PAU2@0@Z" )();
}
