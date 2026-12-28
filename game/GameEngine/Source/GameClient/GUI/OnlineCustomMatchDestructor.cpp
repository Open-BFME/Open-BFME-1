// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
//
// BfmeAptScreenOnlineCustomMatch destructor, retail 0x00538CE0, 251 bytes.
// Named by PrimarySort/SecondarySort string xrefs, ctor 0x00545310 /
// S4Guarded0055BCA0, and vtable 0x01107484.

#include "../../../../../inputs/reference/shims/stringinline/StringInline.h"

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?unregisterInitGadgets@BfmeAptScreenOnlineCustomMatch@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?update@OnlineStateUpdate00544E40@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?dispatch@EscapeDispatch00539D40@@QAEHHHEI@Z" )() throw( ... );
extern "C" void __identifier( "?Rva0053FF10@BfmeAptScreenOnlineCustomMatch@@QAEHPAXI00@Z" )() throw( ... );
extern "C" void __identifier( "?ProcessGameSpyResponses@AptOnlineCustomMatch@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva00538E20FieldAddress@@QAEPADXZ" )() throw( ... );
extern "C" void __identifier( "?GameSpyAddText@@YGXVUnicodeString@@W4GameSpyColors@@@Z" )() throw( ... );
extern "C" void __identifier( "?applySlotColor@BfmeAptScreenOnlineCustomMatch@@QAE_NPAVGameSlot@@H@Z" )() throw( ... );
extern "C" void __identifier( "?applySlotPlayerTemplate@BfmeAptScreenOnlineCustomMatch@@QAE_NPAVGameSlot@@H@Z" )() throw( ... );
extern "C" void __identifier( "?applySlotTeam@BfmeAptScreenOnlineCustomMatch@@QAE_NPAVGameSlot@@H@Z" )() throw( ... );
extern "C" void __identifier( "?applySlotState@Rva0053D3D0BfmeAptScreenOnlineCustomMatch@@QAE_NPAVGameSlot@@HH@Z" )() throw( ... );
extern "C" void __identifier( "?applySlotStartPos@Rva0053D7D0OnlineCustomMatch@@QAE_NPAVGameSlot@@H@Z" )() throw( ... );
extern "C" void __identifier( "?applySelectedMap@BfmeAptScreenOnlineCustomMatch@@QAE_NABVAsciiString@@@Z" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva00537A10@@QAE_NPAX@Z" )() throw( ... );
extern "C" void __identifier( "?getHostPlayerName@BfmeAptScreenOnlineCustomMatch@@QAEXAAVUnicodeString@@@Z" )() throw( ... );
extern "C" void __identifier( "?Rva0053AF50PlayerTooltip@@YGXPAVGameSpyGameSlot@@@Z" )() throw( ... );
extern "C" void __identifier( "?rva005379E0@@YAEXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeStartPressed@Rva0053DA20Screen@@QAEX_NPAX@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeAcceptPressed@Rva0053DBE0Screen@@QAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?Rva0053DEA0SendRoomUtmEUI@@YAXXZ" )() throw( ... );

class BfmeAptGameWindow
{
public:
	virtual ~BfmeAptGameWindow()
	{
		bfmeDestroy();
	}
	void bfmeDestroy();

private:
	unsigned char m_unmodelled[ 0x38 ];
public:
	BFME_TABLE_BASE
	virtual void bfmeAptGameWindowSlot01() = 0;
	virtual void bfmeAptGameWindowSlot02() = 0;
	virtual void bfmeAptGameWindowSlot03() = 0;
	virtual void bfmeAptGameWindowSlot04() = 0;
	virtual void bfmeAptGameWindowSlot05() = 0;
};
// Nothing defines this name; its pin is the five-byte ILT ?j_00021fc1@@YAXXZ
// (game/gen_small/thunks_016.cpp, matched gen-thunk, target 0x00864e20), so bind it there.
#pragma comment(linker, "/alternatename:?bfmeDestroy@BfmeAptGameWindow@@QAEXXZ=?j_00021fc1@@YAXXZ")

class BfmeAptScreenSecondary
{
public:
	virtual ~BfmeAptScreenSecondary() {}
public:
	BFME_TABLE_BASE
	virtual void bfmeAptScreenSecondarySlot01() = 0;
	virtual void bfmeAptScreenSecondarySlot02() = 0;
	virtual void bfmeAptScreenSecondarySlot03() = 0;
	virtual void bfmeAptScreenSecondarySlot04() = 0;
	virtual void bfmeAptScreenSecondarySlot05() = 0;
	virtual void bfmeAptScreenSecondarySlot06() = 0;
	virtual void bfmeAptScreenSecondarySlot07() = 0;
	virtual void bfmeAptScreenSecondarySlot08() = 0;
	virtual void bfmeAptScreenSecondarySlot09() = 0;
	virtual void bfmeAptScreenSecondarySlot10() = 0;
	virtual void bfmeAptScreenSecondarySlot11() = 0;
	virtual void bfmeAptScreenSecondarySlot12() = 0;
	virtual void bfmeAptScreenSecondarySlot13() = 0;
	virtual void bfmeAptScreenSecondarySlot14() = 0;
	virtual void bfmeAptScreenSecondarySlot15() = 0;
};

// The member's destructor is the matched body rowed as
// ??1SkirmishScreenState@@QAE@XZ (Skirmish APT state teardown, reached here
// through ILT 0x00027D4F); the class is respelled to that name.
class SkirmishScreenState
{
public:
	~SkirmishScreenState();

private:
	unsigned char m_data[ 0x134 ];
};

class UserPreferences
{
public:
	virtual ~UserPreferences();
	virtual void unused04();
	virtual void unused08();
	virtual bool write();
	void setInt( AsciiString key, int value );

private:
	unsigned char m_data[ 0x6C ];
};

class CustomMatchPreferences : public UserPreferences
{
public:
	virtual ~CustomMatchPreferences();
};

class GameSpyInfo
{
public:
	virtual void s00();
	virtual void s01();
	virtual void s02();
	virtual void s03();
	virtual void s04();
	virtual void s05();
	virtual void s06();
	virtual void s07();
	virtual void s08();
};

class GameSpyInfoInterface;
extern GameSpyInfoInterface *TheGameSpyInfo;
extern class BfmeAptScreenOnlineCustomMatch *TheBfmeOnlineCustomMatch;

class BfmeAptScreenOnlineCustomMatch : public BfmeAptGameWindow, public BfmeAptScreenSecondary
{
public:
	virtual ~BfmeAptScreenOnlineCustomMatch();

private:
	SkirmishScreenState m_mid;
	CustomMatchPreferences m_prefs;
	AsciiString m_unusedName;
	int m_primarySort;
	int m_secondarySort;
public:
	BFME_TABLE_SLOT( bfmeAptScreenSecondarySlot01, BfmeAptScreenSecondary, "?get@Rva00538E20FieldAddress@@QAEPADXZ" )
	BFME_TABLE_SLOT( bfmeAptScreenSecondarySlot02, BfmeAptScreenSecondary, "?GameSpyAddText@@YGXVUnicodeString@@W4GameSpyColors@@@Z" )
	BFME_TABLE_SLOT( bfmeAptScreenSecondarySlot03, BfmeAptScreenSecondary, "?applySlotColor@BfmeAptScreenOnlineCustomMatch@@QAE_NPAVGameSlot@@H@Z" )
	BFME_TABLE_SLOT( bfmeAptScreenSecondarySlot04, BfmeAptScreenSecondary, "?applySlotPlayerTemplate@BfmeAptScreenOnlineCustomMatch@@QAE_NPAVGameSlot@@H@Z" )
	BFME_TABLE_SLOT( bfmeAptScreenSecondarySlot05, BfmeAptScreenSecondary, "?applySlotTeam@BfmeAptScreenOnlineCustomMatch@@QAE_NPAVGameSlot@@H@Z" )
	BFME_TABLE_SLOT( bfmeAptScreenSecondarySlot06, BfmeAptScreenSecondary, "?applySlotState@Rva0053D3D0BfmeAptScreenOnlineCustomMatch@@QAE_NPAVGameSlot@@HH@Z" )
	BFME_TABLE_SLOT( bfmeAptScreenSecondarySlot07, BfmeAptScreenSecondary, "?applySlotStartPos@Rva0053D7D0OnlineCustomMatch@@QAE_NPAVGameSlot@@H@Z" )
	BFME_TABLE_SLOT( bfmeAptScreenSecondarySlot08, BfmeAptScreenSecondary, "?applySelectedMap@BfmeAptScreenOnlineCustomMatch@@QAE_NABVAsciiString@@@Z" )
	BFME_TABLE_SLOT( bfmeAptScreenSecondarySlot09, BfmeAptScreenSecondary, "?invoke@Rva00537A10@@QAE_NPAX@Z" )
	BFME_TABLE_SLOT( bfmeAptScreenSecondarySlot10, BfmeAptScreenSecondary, "?getHostPlayerName@BfmeAptScreenOnlineCustomMatch@@QAEXAAVUnicodeString@@@Z" )
	BFME_TABLE_SLOT( bfmeAptScreenSecondarySlot11, BfmeAptScreenSecondary, "?Rva0053AF50PlayerTooltip@@YGXPAVGameSpyGameSlot@@@Z" )
	BFME_TABLE_SLOT( bfmeAptScreenSecondarySlot12, BfmeAptScreenSecondary, "?rva005379E0@@YAEXZ" )
	BFME_TABLE_SLOT( bfmeAptScreenSecondarySlot13, BfmeAptScreenSecondary, "?bfmeStartPressed@Rva0053DA20Screen@@QAEX_NPAX@Z" )
	BFME_TABLE_SLOT( bfmeAptScreenSecondarySlot14, BfmeAptScreenSecondary, "?bfmeAcceptPressed@Rva0053DBE0Screen@@QAEX_N@Z" )
	BFME_TABLE_SLOT( bfmeAptScreenSecondarySlot15, BfmeAptScreenSecondary, "?Rva0053DEA0SendRoomUtmEUI@@YAXXZ" )
public:
	BFME_TABLE_SLOT( bfmeAptGameWindowSlot01, BfmeAptGameWindow, "?unregisterInitGadgets@BfmeAptScreenOnlineCustomMatch@@QAEXXZ" )
	BFME_TABLE_SLOT( bfmeAptGameWindowSlot02, BfmeAptGameWindow, "?update@OnlineStateUpdate00544E40@@QAEXXZ" )
	BFME_TABLE_SLOT( bfmeAptGameWindowSlot03, BfmeAptGameWindow, "?dispatch@EscapeDispatch00539D40@@QAEHHHEI@Z" )
	BFME_TABLE_SLOT( bfmeAptGameWindowSlot04, BfmeAptGameWindow, "?Rva0053FF10@BfmeAptScreenOnlineCustomMatch@@QAEHPAXI00@Z" )
	BFME_TABLE_SLOT( bfmeAptGameWindowSlot05, BfmeAptGameWindow, "?ProcessGameSpyResponses@AptOnlineCustomMatch@@UAEXXZ" )
};

BfmeAptScreenOnlineCustomMatch::~BfmeAptScreenOnlineCustomMatch()
{
	if( this == TheBfmeOnlineCustomMatch )
	{
		m_prefs.setInt( AsciiString( "PrimarySort" ), m_primarySort );
		m_prefs.setInt( AsciiString( "SecondarySort" ), m_secondarySort );
		m_prefs.write();
		GameSpyInfo *info = reinterpret_cast<GameSpyInfo *>(TheGameSpyInfo);
		TheBfmeOnlineCustomMatch = 0;
		if( info )
			info->s08();
	}
}

BfmeAptScreenOnlineCustomMatch *TheBfmeOnlineCustomMatch;
