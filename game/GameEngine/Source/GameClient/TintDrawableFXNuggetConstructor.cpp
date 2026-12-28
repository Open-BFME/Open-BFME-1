// cl: /DNDEBUG /MD /EHsc
// Clean C++ reconstruction of the BFME tint-drawable FX nugget constructor.

#include "../../Include/Common/ScalarTypes.h"


#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?doFXPos@TintDrawableFXNugget@@UBEXPBUCoord3D@@PBVMatrix3D@@M0@Z" )() throw( ... );
extern "C" void __identifier( "?doFXObj@TintDrawableFXNugget@@UBEXPBVObject@@0@Z" )() throw( ... );
extern "C" void __identifier( "?method@Rva00429DE0Owner@@QAEXHH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeCheckETF@BfmeHostETF@@QAEDPAVBfmeAETF@@0@Z" )() throw( ... );

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
struct RGBColor
{
	RGBColor(Real r, Real g, Real b) : red(r), green(g), blue(b) {}

	Real red;
	Real green;
	Real blue;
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

class TintDrawableFXNugget : public FXNugget
{
public:
	TintDrawableFXNugget();
	virtual ~TintDrawableFXNugget();

private:
	RGBColor m_color;
	UnsignedInt m_preColorTime;
	UnsignedInt m_postColorTime;
	UnsignedInt m_sustainedColorTime;
	Real m_frequency;
	Real m_amplitude;
public:
	BFME_TABLE_SLOT( fXNuggetSlot01, FXNugget, "?doFXPos@TintDrawableFXNugget@@UBEXPBUCoord3D@@PBVMatrix3D@@M0@Z" )
	BFME_TABLE_SLOT( fXNuggetSlot02, FXNugget, "?doFXObj@TintDrawableFXNugget@@UBEXPBVObject@@0@Z" )
	BFME_TABLE_SLOT( fXNuggetSlot03, FXNugget, "?method@Rva00429DE0Owner@@QAEXHH@Z" )
	BFME_TABLE_SLOT( fXNuggetSlot04, FXNugget, "?bfmeCheckETF@BfmeHostETF@@QAEDPAVBfmeAETF@@0@Z" )
};

TintDrawableFXNugget::TintDrawableFXNugget() :
	m_color(1.0f, 1.0f, 1.0f),
	m_preColorTime(2000),
	m_postColorTime(2000),
	m_sustainedColorTime(1000),
	m_frequency(1.0f),
	m_amplitude(1.0f)
{
}
