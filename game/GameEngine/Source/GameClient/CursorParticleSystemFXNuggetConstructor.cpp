// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// Clean C++ reconstruction of the BFME CursorParticleSystem FX constructor.
// FieldParse at 0x010F31B0 names Anim2DTemplateName, BurstCount, ParticleLife,
// SystemLife, DriftVelX and DriftVelY.

#include "../../Include/Common/ScalarTypes.h"

#include "ascii_string.h"

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?bfmeSendBL@BfmeReportBL@@QAEXHHHH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeSendBM@BfmeReportBM@@QAEXHH@Z" )() throw( ... );
extern "C" void __identifier( "?drop@Rva0042B360@@SGXHH@Z" )() throw( ... );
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

class CursorParticleSystemFXNugget : public FXNugget
{
public:
	CursorParticleSystemFXNugget();
	virtual ~CursorParticleSystemFXNugget();

private:
	AsciiString m_name;
	int m_burstCount;
	GameClientRandomVariable m_particleLife;
	GameClientRandomVariable m_systemLife;
	GameClientRandomVariable m_driftVelX;
	GameClientRandomVariable m_driftVelY;
public:
	BFME_TABLE_SLOT( fXNuggetSlot01, FXNugget, "?bfmeSendBL@BfmeReportBL@@QAEXHHHH@Z" )
	BFME_TABLE_SLOT( fXNuggetSlot02, FXNugget, "?bfmeSendBM@BfmeReportBM@@QAEXHH@Z" )
	BFME_TABLE_SLOT( fXNuggetSlot03, FXNugget, "?drop@Rva0042B360@@SGXHH@Z" )
	BFME_TABLE_SLOT( fXNuggetSlot04, FXNugget, "?bfmeCheckETF@BfmeHostETF@@QAEDPAVBfmeAETF@@0@Z" )
};

CursorParticleSystemFXNugget::CursorParticleSystemFXNugget()
{
	m_nuggetType = 12;
	m_burstCount = 10;
	m_name.clear();
}
