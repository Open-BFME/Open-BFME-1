// cl: /DNDEBUG /MD /EHsc
// Open-BFME: Made001E5F00::Made001E5F00, retail 0x002DDBE0, 58 bytes.
//
// One of the Made001E5xxx constructors: run the shared base at 0x002DF2B0 --
// unidentified, so it is named for its own address -- put this class's vftable
// down and set the handful of fields below. The zero is materialised once and
// reused, which is what interleaves the stores the way retail has them.

#include "../../../../Include/Common/ScalarTypes.h"



#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?bfmeCanZE@BfmeHostZE@@QAEDPAXPAVBfmeObjZE@@@Z" )() throw( ... );
extern "C" void __identifier( "?test@Rva002DD290@@QAEEPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva002DAB90@@QAEXHH@Z" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva002DABA0@@QAEXHH@Z" )() throw( ... );
extern "C" void __identifier( "?checkAndDispatch@BfmeBaseD33@@QAEXPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?rva002DD680@MetaImpactNugget@@UAEXPAVWeapon@@PBUCoord3D@@@Z" )() throw( ... );
extern "C" void __identifier( "?Rva002DDC30@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?clear@Rva002DF360@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva002DABB0@@QAEXHH@Z" )() throw( ... );
extern "C" void __identifier( "?value@Rva002DABC0@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?value@Rva002DABD0@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?fill@FillDamageInfo002DD390@@QAE_NPAUIdRecord002DD390@@PAVObject@@PAUBFMEDamageInfo@@@Z" )() throw( ... );
extern "C" void __identifier( "?execute@MetaImpactNugget@@QAEXPAVWeapon@@PAVObject@@@Z" )() throw( ... );

class Made002DF2B0
{
public:
	Made002DF2B0();						// ILT 0x00010D07

	virtual ~Made002DF2B0();

private:
	unsigned char m_unmodelled_004[0x58 - 0x04];
public:
	BFME_TABLE_BASE
	virtual void made002DF2B0Slot01() = 0;
	virtual void made002DF2B0Slot02() = 0;
	virtual void made002DF2B0Slot03() = 0;
	virtual void made002DF2B0Slot04() = 0;
	virtual void made002DF2B0Slot05() = 0;
	virtual void made002DF2B0Slot06() = 0;
	virtual void made002DF2B0Slot07() = 0;
	virtual void made002DF2B0Slot08() = 0;
	virtual void made002DF2B0Slot09() = 0;
	virtual void made002DF2B0Slot10() = 0;
	virtual void made002DF2B0Slot11() = 0;
	virtual void made002DF2B0Slot12() = 0;
	virtual void made002DF2B0Slot13() = 0;
};

class Made001E5F00 : public Made002DF2B0
{
public:
	Made001E5F00();

private:
	Int m_a;						// +0x58
	Int m_b;						// +0x5C
	Real m_angle;						// +0x60
	Int m_c;						// +0x64
	Int m_d;						// +0x68
	Real m_scale;						// +0x6C
	Int m_e;						// +0x70
	Bool m_f;						// +0x74
	Bool m_g;						// +0x75
	unsigned char m_unmodelled_076[2];
	Int m_h;						// +0x78
public:
	BFME_TABLE_SLOT( made002DF2B0Slot01, Made002DF2B0, "?bfmeCanZE@BfmeHostZE@@QAEDPAXPAVBfmeObjZE@@@Z" )
	BFME_TABLE_SLOT( made002DF2B0Slot02, Made002DF2B0, "?test@Rva002DD290@@QAEEPAX0@Z" )
	BFME_TABLE_SLOT( made002DF2B0Slot03, Made002DF2B0, "?invoke@Rva002DAB90@@QAEXHH@Z" )
	BFME_TABLE_SLOT( made002DF2B0Slot04, Made002DF2B0, "?invoke@Rva002DABA0@@QAEXHH@Z" )
	BFME_TABLE_SLOT( made002DF2B0Slot05, Made002DF2B0, "?checkAndDispatch@BfmeBaseD33@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( made002DF2B0Slot06, Made002DF2B0, "?rva002DD680@MetaImpactNugget@@UAEXPAVWeapon@@PBUCoord3D@@@Z" )
	BFME_TABLE_SLOT( made002DF2B0Slot07, Made002DF2B0, "?Rva002DDC30@@YA_NXZ" )
	BFME_TABLE_SLOT( made002DF2B0Slot08, Made002DF2B0, "?clear@Rva002DF360@@QAEXXZ" )
	BFME_TABLE_SLOT( made002DF2B0Slot09, Made002DF2B0, "?invoke@Rva002DABB0@@QAEXHH@Z" )
	BFME_TABLE_SLOT( made002DF2B0Slot10, Made002DF2B0, "?value@Rva002DABC0@@QBEHXZ" )
	BFME_TABLE_SLOT( made002DF2B0Slot11, Made002DF2B0, "?value@Rva002DABD0@@QBEHXZ" )
	BFME_TABLE_SLOT( made002DF2B0Slot12, Made002DF2B0, "?fill@FillDamageInfo002DD390@@QAE_NPAUIdRecord002DD390@@PAVObject@@PAUBFMEDamageInfo@@@Z" )
	BFME_TABLE_SLOT( made002DF2B0Slot13, Made002DF2B0, "?execute@MetaImpactNugget@@QAEXPAVWeapon@@PAVObject@@@Z" )
};

Made001E5F00::Made001E5F00()
{
	m_a = 0;
	m_b = 0;
	m_angle = 3.14159274f;
	m_c = 0;
	m_d = 0;
	m_scale = 1.0f;
	m_e = 0;
	m_f = false;
	m_g = false;
	m_h = 0;
}
