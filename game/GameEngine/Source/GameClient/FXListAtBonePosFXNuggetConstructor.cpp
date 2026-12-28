// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// Clean C++ reconstruction of the BFME FX-at-bone-position nugget constructor.

#include "ascii_string.h"

class FXList;

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?method@Rva00429EB0Owner@@QAEXHHHH@Z" )() throw( ... );
extern "C" void __identifier( "?doFXObj@FXListAtBonePosFXNugget@@UBEXPBVObject@@0@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeForward@Gen_00429F60@@QAEXPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeCheckETF@BfmeHostETF@@QAEDPAVBfmeAETF@@0@Z" )() throw( ... );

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

class FXListAtBonePosFXNugget : public FXNugget
{
public:
	FXListAtBonePosFXNugget();
protected:
	virtual ~FXListAtBonePosFXNugget();
public:

private:
	const FXList *m_fx;
	AsciiString m_boneName;
public:
	BFME_TABLE_SLOT( fXNuggetSlot01, FXNugget, "?method@Rva00429EB0Owner@@QAEXHHHH@Z" )
	BFME_TABLE_SLOT( fXNuggetSlot02, FXNugget, "?doFXObj@FXListAtBonePosFXNugget@@UBEXPBVObject@@0@Z" )
	BFME_TABLE_SLOT( fXNuggetSlot03, FXNugget, "?bfmeForward@Gen_00429F60@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( fXNuggetSlot04, FXNugget, "?bfmeCheckETF@BfmeHostETF@@QAEDPAVBfmeAETF@@0@Z" )
};

FXListAtBonePosFXNugget::FXListAtBonePosFXNugget()
{
	m_fx = 0;
	m_boneName.clear();
	m_nuggetType = 10;
}
