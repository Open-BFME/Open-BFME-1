// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// Open-BFME5: clean C++ reconstruction of the BFME particle-system FX nugget.

#include "../../Include/Common/ScalarTypes.h"


#include "ascii_string.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
#include "../../../Libraries/Source/math/MathCoord3D.h"

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?bfmeGoFHG@@YGXPAX000@Z" )() throw( ... );
extern "C" void __identifier( "?doFXObj@ParticleSystemFXNugget@@UBEXPBVObject@@0@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGo923A@BfmeThing923A@@QAEXPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeCheckETF@BfmeHostETF@@QAEDPAVBfmeAETF@@0@Z" )() throw( ... );

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/ClientRandomValue.h
class GameClientRandomVariable
{
public:
	enum DistributionType
	{
		CONSTANT
	};

	GameClientRandomVariable() : m_min(0.0f), m_max(0.0f), m_type(CONSTANT) {}
	void setRange(Real min, Real max, DistributionType type);

private:
	Real m_min;
	Real m_max;
	DistributionType m_type;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/FXList.h
class FXNugget
{
public:
	FXNugget();
	virtual ~FXNugget();

protected:
	int m_nuggetType;

private:
	unsigned char m_bfmeBaseData[0xAC];
public:
	BFME_TABLE_BASE
	virtual void fXNuggetSlot01() = 0;
	virtual void fXNuggetSlot02() = 0;
	virtual void fXNuggetSlot03() = 0;
	virtual void fXNuggetSlot04() = 0;
};

class ParticleSystemFXNugget : public FXNugget
{
public:
	ParticleSystemFXNugget();
	virtual ~ParticleSystemFXNugget();

private:
	// BFME FieldParse table 0x00CF2F80 names the extended tail fields.
	AsciiString m_name;
	int m_count;
	Coord3D m_offset;
	GameClientRandomVariable m_radius;
	GameClientRandomVariable m_height;
	GameClientRandomVariable m_delay;
	Real m_rotateX;
	Real m_rotateY;
	Real m_rotateZ;
	Bool m_orientToObject;
	Bool m_attachToObject;
	unsigned char m_padFA[2];
	AsciiString m_attachToBone;
	Bool m_createAtGroundHeight;
	Bool m_ricochet;
	unsigned char m_pad102[2];
	AsciiString m_createBoneOverride;
	AsciiString m_targetBoneOverride;
	Bool m_createBoneAtTarget;
	unsigned char m_pad10D[3];
	Real m_targetCoeff;
	int m_systemLife;
	Bool m_useTargetOffset;
	Bool m_setTargetMatrix;
	Bool m_onlyIfOnLand;
	Bool m_onlyIfOnWater;
	Coord3D m_targetOffset;
public:
	BFME_TABLE_SLOT( fXNuggetSlot01, FXNugget, "?bfmeGoFHG@@YGXPAX000@Z" )
	BFME_TABLE_SLOT( fXNuggetSlot02, FXNugget, "?doFXObj@ParticleSystemFXNugget@@UBEXPBVObject@@0@Z" )
	BFME_TABLE_SLOT( fXNuggetSlot03, FXNugget, "?bfmeGo923A@BfmeThing923A@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( fXNuggetSlot04, FXNugget, "?bfmeCheckETF@BfmeHostETF@@QAEDPAVBfmeAETF@@0@Z" )
};

ParticleSystemFXNugget::ParticleSystemFXNugget()
{
	m_name.clear();
	m_count = 1;
	m_radius.setRange(0.0f, 0.0f, GameClientRandomVariable::CONSTANT);
	m_height.setRange(0.0f, 0.0f, GameClientRandomVariable::CONSTANT);
	m_delay.setRange(-1.0f, -1.0f, GameClientRandomVariable::CONSTANT);
	m_offset.x = m_offset.y = m_offset.z = 0.0f;
	m_orientToObject = false;
	m_attachToObject = false;
	m_createAtGroundHeight = false;
	m_rotateX = m_rotateY = m_rotateZ = 0.0f;
	m_createBoneAtTarget = false;
	m_useTargetOffset = false;
	m_targetOffset.x = m_targetOffset.y = m_targetOffset.z = 0.0f;
	m_setTargetMatrix = false;
	m_onlyIfOnLand = false;
	m_onlyIfOnWater = false;
	m_ricochet = false;
	m_nuggetType = 8;
	m_targetCoeff = 1.0f;
	m_systemLife = -1;
}
