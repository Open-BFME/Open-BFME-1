// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// Open-BFME5: clean C++ conversion of the BFME AttachedModel FX constructor.

#include "ascii_string.h"

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?method@Rva00429A80Owner@@QAEXHHHH@Z" )() throw( ... );
extern "C" void __identifier( "?doFXObj@AttachedModelFXNugget@@UBEXPBVObject@@0@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGatherAssets@Rva0042C5A0Nugget@@QBEXPAURva001408C0AssetList@@PAX@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeCheckETF@BfmeHostETF@@QAEDPAVBfmeAETF@@0@Z" )() throw( ... );

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/FXList.h
class FXNugget
{
public:
	FXNugget();
	virtual ~FXNugget();

private:
	unsigned char m_bfmeBaseData[0xB0];
public:
	BFME_TABLE_BASE
	virtual void fXNuggetSlot01() = 0;
	virtual void fXNuggetSlot02() = 0;
	virtual void fXNuggetSlot03() = 0;
	virtual void fXNuggetSlot04() = 0;
};

class AttachedModelFXNugget : public FXNugget
{
public:
	AttachedModelFXNugget();
	virtual ~AttachedModelFXNugget();

private:
	AsciiString m_modelName;
	bool m_randomlyRotate;
	unsigned char m_padding[3];
	int m_expireTimer;
public:
	BFME_TABLE_SLOT( fXNuggetSlot01, FXNugget, "?method@Rva00429A80Owner@@QAEXHHHH@Z" )
	BFME_TABLE_SLOT( fXNuggetSlot02, FXNugget, "?doFXObj@AttachedModelFXNugget@@UBEXPBVObject@@0@Z" )
	BFME_TABLE_SLOT( fXNuggetSlot03, FXNugget, "?bfmeGatherAssets@Rva0042C5A0Nugget@@QBEXPAURva001408C0AssetList@@PAX@Z" )
	BFME_TABLE_SLOT( fXNuggetSlot04, FXNugget, "?bfmeCheckETF@BfmeHostETF@@QAEDPAVBfmeAETF@@0@Z" )
};

AttachedModelFXNugget::AttachedModelFXNugget() :
	m_randomlyRotate(false),
	m_expireTimer(0x28)
{
}
