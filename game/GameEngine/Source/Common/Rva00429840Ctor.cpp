// cl: /O2 /Ob0

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "??_GCameraShakerVolumeFXNugget@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?doFXPos@CameraShakerVolumeFXNugget@@UBEXPBUCoord3D@@PBVMatrix3D@@M0@Z" )() throw( ... );
extern "C" void __identifier( "?doFXObj@CameraShakerVolumeFXNugget@@UBEXPBVObject@@0@Z" )() throw( ... );
extern "C" void __identifier( "?noop@Rva004298E0Object@@QAEXHH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeCheckETF@BfmeHostETF@@QAEDPAVBfmeAETF@@0@Z" )() throw( ... );

class GenBase000426E0
{
public:
	GenBase000426E0();
	// Pure: nothing defines GenBase000426E0::handle, and retail's derived
	// tables (pinned by DIR32) carry five type-specific slots instead.
	virtual void handle() = 0;
public:
	BFME_TABLE_BASE
	virtual void genBase000426E0Slot01() = 0;
	virtual void genBase000426E0Slot02() = 0;
	virtual void genBase000426E0Slot03() = 0;
	virtual void genBase000426E0Slot04() = 0;
};
// Nothing defines this name; its pin is the five-byte ILT ?j_000426e0@@YAXXZ
// (game/gen_small/thunks_032.cpp, matched gen-thunk, target 0x00828590), so bind it there.
#pragma comment(linker, "/alternatename:??0GenBase000426E0@@QAE@XZ=?j_000426e0@@YAXXZ")

class Rva00429840 : public GenBase000426E0
{
	int m_04;
	char m_gap[0xAC];
	int m_B4;
	int m_B8;
	int m_BC;
	int m_C0;
	int m_C4;
	int m_C8;

public:
	Rva00429840();
public:
	BFME_TABLE_SLOT( handle, GenBase000426E0, "??_GCameraShakerVolumeFXNugget@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( genBase000426E0Slot01, GenBase000426E0, "?doFXPos@CameraShakerVolumeFXNugget@@UBEXPBUCoord3D@@PBVMatrix3D@@M0@Z" )
	BFME_TABLE_SLOT( genBase000426E0Slot02, GenBase000426E0, "?doFXObj@CameraShakerVolumeFXNugget@@UBEXPBVObject@@0@Z" )
	BFME_TABLE_SLOT( genBase000426E0Slot03, GenBase000426E0, "?noop@Rva004298E0Object@@QAEXHH@Z" )
	BFME_TABLE_SLOT( genBase000426E0Slot04, GenBase000426E0, "?bfmeCheckETF@BfmeHostETF@@QAEDPAVBfmeAETF@@0@Z" )
};

Rva00429840::Rva00429840()
{
	m_C0 = 0;
	m_C4 = 0;
	m_C8 = 0;
	m_B4 = 0;
	m_B8 = 0;
	m_BC = 0;
	m_04 = 5;
}
