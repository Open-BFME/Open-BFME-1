// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
//
// BfmeAptScreenOnlineChat destructor, retail 0x0052D7C0, 232 bytes.
// Named by AptOnlineChat::InitGadgets string xref and vtable 0x01106F58
// (installed by ctor 0x00536DC0 / S4Guarded0055BB20).

#include "../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h

class BfmeAptGameWindow
{
public:
	virtual ~BfmeAptGameWindow()
	{
		bfmeDestroy();
	}
	void bfmeDestroy();

private:
	unsigned char m_unmodelled[ 0x54 ];
};
// Nothing defines this name; its pin is the five-byte ILT ?j_00021fc1@@YAXXZ
// (game/gen_small/thunks_016.cpp, matched gen-thunk, target 0x00864e20), so bind it there.
#pragma comment(linker, "/alternatename:?bfmeDestroy@BfmeAptGameWindow@@QAEXXZ=?j_00021fc1@@YAXXZ")

class InGameChatSlot
{
public:
	~InGameChatSlot();

private:
	unsigned char m_data[ 0x10 ];
};
// Nothing defines this name; its pin is the five-byte ILT ?j_0004598f@@YAXXZ
// (game/gen_small/thunks_033.cpp, matched gen-thunk, target 0x00879A30), so bind it there.
#pragma comment(linker, "/alternatename:??1InGameChatSlot@@QAE@XZ=?j_0004598f@@YAXXZ")

void _bfme_closeAptScreen( const AsciiString &name );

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
};

class GameSpyInfoInterface;
extern GameSpyInfoInterface *TheGameSpyInfo;
extern class BfmeAptScreenOnlineChat *TheBfmeOnlineChat;

class BfmeAptScreenOnlineChat : public BfmeAptGameWindow
{
public:
	virtual ~BfmeAptScreenOnlineChat();

private:
	InGameChatSlot m_slot0;
	InGameChatSlot m_slot1;
	InGameChatSlot m_slot2;
	InGameChatSlot m_slot3;
	unsigned char m_mid[ 0x20 ];
	AsciiString m_unusedName;
};

BfmeAptScreenOnlineChat::~BfmeAptScreenOnlineChat()
{
	if( this == TheBfmeOnlineChat )
	{
		{
			AsciiString callback( "AptOnlineChat::InitGadgets" );
			_bfme_closeAptScreen( callback );
		}
		TheBfmeOnlineChat = 0;
		if( TheGameSpyInfo )
			reinterpret_cast<GameSpyInfo *>(TheGameSpyInfo)->s07();
	}
}
