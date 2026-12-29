// ?UpdatePings@AptOnlineCustomMatch@@AAEXXZ
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/stringinline
// stlport
//
// AptOnlineCustomMatch::UpdatePings, retail 0x00538530, 279 bytes: gives each of
// the staging room's eight slots its connection image in the host or join screen
// (no image for a slot without a human).
//
// Name: open-bfme-2's matched AptOnlineCustomMatch::UpdatePings (its 0x0059ED8B)
// walks the same eight slots and picks the image from the same slot ping. As a
// private member the decorated name fits thunk 0x00014709 exactly
// (tools/ilt_oracle.py: CONFIRMED); public and protected do not fit.

#include "StringInline.h"

typedef bool Bool;

extern "C" __declspec( dllimport ) int __cdecl sprintf( char *destination, const char *format, ... );

class GameSpyGameSlot;

class GameSlot
{
public:
	virtual void slot0() = 0;
	virtual void slot1() = 0;
	virtual GameSpyGameSlot *getGameSpySlot() = 0;

	Bool isHuman() const;

private:
	unsigned char m_unmodelled04[ 0x40 ];
};

class GameSpyGameSlot : public GameSlot
{
private:
	int m_profileID;
	AsciiString m_login;
	AsciiString m_locale;
	AsciiString m_pingString;
public:
	int getPingAsInt() const { return m_ping; }
private:
	int m_ping;
};

class GameInfo
{
public:
	GameSlot *getSlot( int index );
};

class GameSpyStagingRoom : public GameInfo
{
};

#define GAMESPY_SLOT( n ) virtual void gamespySlot##n() = 0
class GameSpyInfo
{
public:
	GAMESPY_SLOT( 0 ); GAMESPY_SLOT( 1 ); GAMESPY_SLOT( 2 ); GAMESPY_SLOT( 3 );
	GAMESPY_SLOT( 4 ); GAMESPY_SLOT( 5 ); GAMESPY_SLOT( 6 ); GAMESPY_SLOT( 7 );
	GAMESPY_SLOT( 8 ); GAMESPY_SLOT( 9 ); GAMESPY_SLOT( 10 ); GAMESPY_SLOT( 11 );
	GAMESPY_SLOT( 12 ); GAMESPY_SLOT( 13 ); GAMESPY_SLOT( 14 ); GAMESPY_SLOT( 15 );
	GAMESPY_SLOT( 16 ); GAMESPY_SLOT( 17 ); GAMESPY_SLOT( 18 ); GAMESPY_SLOT( 19 );
	GAMESPY_SLOT( 20 ); GAMESPY_SLOT( 21 ); GAMESPY_SLOT( 22 ); GAMESPY_SLOT( 23 );
	GAMESPY_SLOT( 24 ); GAMESPY_SLOT( 25 ); GAMESPY_SLOT( 26 ); GAMESPY_SLOT( 27 );
	GAMESPY_SLOT( 28 ); GAMESPY_SLOT( 29 ); GAMESPY_SLOT( 30 ); GAMESPY_SLOT( 31 );
	GAMESPY_SLOT( 32 ); GAMESPY_SLOT( 33 ); GAMESPY_SLOT( 34 ); GAMESPY_SLOT( 35 );
	GAMESPY_SLOT( 36 ); GAMESPY_SLOT( 37 ); GAMESPY_SLOT( 38 ); GAMESPY_SLOT( 39 );
	GAMESPY_SLOT( 40 ); GAMESPY_SLOT( 41 ); GAMESPY_SLOT( 42 ); GAMESPY_SLOT( 43 );
	GAMESPY_SLOT( 44 ); GAMESPY_SLOT( 45 ); GAMESPY_SLOT( 46 ); GAMESPY_SLOT( 47 );
	GAMESPY_SLOT( 48 );
	virtual GameSpyStagingRoom *getCurrentStagingRoom() = 0;
};
#undef GAMESPY_SLOT

extern "C" GameSpyInfo *__identifier("?TheGameSpyInfo@@3PAVGameSpyInfoInterface@@A");
#define TheGameSpyInfo __identifier("?TheGameSpyInfo@@3PAVGameSpyInfoInterface@@A")

struct Rva00579160Manager;
extern "C" Rva00579160Manager *__identifier("?g_rva012F19E8WindowManager@@3PAVWindowManager@@A");
#define Rva00579160TheManager __identifier("?g_rva012F19E8WindowManager@@3PAVWindowManager@@A")

class BfmeThingBIF
{
public:
	void bfmeGoBIF( void *name, void *image );
};

class BfmeAptScreenPickByThreshold
{
public:
	void *pick( int value );
};

class BfmeAptGameWindow
{
public:
	virtual void slot0() = 0;

private:
	unsigned char m_unmodelled[ 0x30 ];
	BfmeAptScreenPickByThreshold *m_picker;
	unsigned char m_tail[ 4 ];

protected:
	BfmeAptScreenPickByThreshold *picker() { return m_picker; }
};

class BfmeAptScreenSecondary
{
public:
	virtual void slot0() = 0;
	virtual void slot1() = 0;
	virtual void slot2() = 0;
	virtual void slot3() = 0;
	virtual void slot4() = 0;
	virtual void slot5() = 0;
	virtual void slot6() = 0;
	virtual void slot7() = 0;
	virtual void slot8() = 0;
	virtual void slot9() = 0;
	virtual void slot10() = 0;
	virtual void slot11() = 0;
	virtual Bool isHost() = 0;
};

class AptOnlineCustomMatch : public BfmeAptGameWindow,
	public BfmeAptScreenSecondary
{
private:
	void UpdatePings();
};

void AptOnlineCustomMatch::UpdatePings()
{
	if ( !TheGameSpyInfo )
		return;
	GameSpyStagingRoom *room = TheGameSpyInfo->getCurrentStagingRoom();
	if ( !room )
		return;

	const char *format = isHost() ? "OnlineCustomMatch/Host_Gadget/Host/Pings/%d"
		: "OnlineCustomMatch/Join_Gadget/Join/Pings/%d";
	for ( int i = 0; i < 8; ++i )
	{
		GameSlot *slot = room->getSlot( i );
		if ( !slot )
			continue;

		GameSpyGameSlot *gameSpySlot = slot->getGameSpySlot();
		char buffer[ 88 ];
		sprintf( buffer, format, i );

		Bool human = slot->isHuman();
		void *image;
		if ( human )
		{
			int ping = gameSpySlot->getPingAsInt();
			image = picker()->pick( ping );
		}
		else
			image = 0;

		AsciiString name( buffer );
		((BfmeThingBIF *)Rva00579160TheManager)->bfmeGoBIF( &name, image );
	}
}
