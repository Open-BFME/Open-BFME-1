// cl: /DNDEBUG /MD /EHsc
// ?populateSideInfo@@YAXVUnicodeString@@PAUScoreGather@@HI@Z
// ScoreScreen populateSideInfo, retail 0x004E3D40, 1714 bytes.
// ZH twin in ScoreScreen.cpp: pos<0||pos>8 returns; StaticTextPlayer%d = side;
// Observer hidden; eight stats formatted L%d from ScoreGather; GameWindowWinner%d
// image. By-value UnicodeString / AsciiString format args use inline StringBase
// forwarders so the EH saved-esp store lands before mov ecx,esp.
//
// grabSinglePlayerInfo, retail 0x004E8320, 1036 bytes, follows it as in ZH's
// ScoreScreen.cpp.  It needs populateSideInfo's body in view: only then does
// VC7.1 know that the address of `sg` does not escape, and it keeps the running
// totals in registers.

#include <string.h>

#include "../../../../../Include/Common/ScalarTypes.h"

extern "C" int __cdecl memcmp( const void *left, const void *right, unsigned int count );
#pragma intrinsic( memcmp )

typedef unsigned int Color;

// The empty AsciiString fallback, retail 0x0107388B
// (targets/game/reverse/symbols.csv: ?g_bfmeEmptyAscii@@3QBDB).
extern const char g_bfmeEmptyAscii[];

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h
struct AsciiStringData
{
	int m_refCount;
	unsigned short m_length;
	unsigned short m_capacity;
	char m_text[1];
};

template <typename T> class StringBase
{
	friend class AsciiString;
	friend class UnicodeString;

public:
	void set( const T *text, Int length );
	void concat( const T *text, Int length );

private:
	StringBase() : m_data( 0 ) {}
	StringBase( const T *text );
	StringBase( const StringBase<T> &other );
	~StringBase() { releaseBuffer(); }
	void releaseBuffer();

	void *m_data;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h
class AsciiString : private StringBase<char>
{
public:
	AsciiString() : StringBase<char>() {}
	AsciiString( const char *text ) : StringBase<char>( text ) {}
	AsciiString( const AsciiString &other ) : StringBase<char>( other ) {}
	~AsciiString() {}
	void format( AsciiString format, ... );
	const char *str( void ) const
	{
		return m_data ? (const char *)m_data + 8 : g_bfmeEmptyAscii;
	}
	Int getLength( void ) const { return m_data ? ( (const AsciiStringData *)m_data )->m_length : 0; }
	void set( const char *text )
	{
		StringBase<char>::set( text, text ? strlen( text ) : 0 );
	}
	void concat( const char *text )
	{
		StringBase<char>::concat( text, text ? strlen( text ) : 0 );
	}
	void concat( const AsciiString &other )
	{
		Int length = other.getLength();
		StringBase<char>::concat( other.str(), length );
	}
	Int compare( const AsciiString &other ) const
	{
		Int selfLength = getLength();
		const char *selfText = str();
		Int sourceLength = other.getLength();
		const char *sourceText = other.str();
		Int length = sourceLength < selfLength ? sourceLength : selfLength;
		Int result = memcmp( sourceText, selfText, length );
		if( result != 0 )
			return result;
		return sourceLength - selfLength;
	}
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/UnicodeString.h
class UnicodeString : private StringBase<unsigned short>
{
public:
	UnicodeString() : StringBase<unsigned short>() {}
	UnicodeString( const unsigned short *text ) : StringBase<unsigned short>( text ) {}
	UnicodeString( const UnicodeString &other ) : StringBase<unsigned short>( other ) {}
	~UnicodeString() {}
	void format( UnicodeString format, ... );
};

class Image;

struct ScoreGather
{
	Int m_totalMoneyEarned;
	Int m_totalMoneySpent;
	Int m_totalUnitsDestroyed;
	Int m_totalUnitsBuilt;
	Int m_totalUnitsLost;
	Int m_totalBuildingsDestroyed;
	Int m_totalBuildingsBuilt;
	Int m_totalBuildingsLost;
	const Image *m_sideImage;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/GameWindow.h
class GameWindow
{
public:
	int winHide( bool hide );
	int winGetEnabledTextBorderColor( void );
	void winSetEnabledTextColors( int color, int borderColor );
	int winSetEnabledImage( int index, const Image *image );
	unsigned int winGetStatus( void );
	// Retail 0x00478420, the setter that adds bits to the status word.
	unsigned int _bfme_winSetStatus( unsigned int status );
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/NameKeyGenerator.h
// Retail's nameToKey returns this enum by value; MSVC mangles a by-value enum
// return as ?AW4NameKeyType@@, the matched defining symbol (0x0008FFC0).
#include "../../../../../Include/Common/NameKeyType.h"






// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/NameKeyGenerator.h
class NameKeyGenerator
{
public:
	NameKeyType nameToKey( const char *name );
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/GameWindowManager.h
class GameWindowManager
{
public:
	virtual void bfmeSlot00( void ) = 0;
	virtual void bfmeSlot01( void ) = 0;
	virtual void bfmeSlot02( void ) = 0;
	virtual void bfmeSlot03( void ) = 0;
	virtual void bfmeSlot04( void ) = 0;
	virtual void bfmeSlot05( void ) = 0;
	virtual void bfmeSlot06( void ) = 0;
	virtual void bfmeSlot07( void ) = 0;
	virtual void bfmeSlot08( void ) = 0;
	virtual void bfmeSlot09( void ) = 0;
	virtual void bfmeSlot10( void ) = 0;
	virtual void bfmeSlot11( void ) = 0;
	virtual void bfmeSlot12( void ) = 0;
	virtual void bfmeSlot13( void ) = 0;
	virtual void bfmeSlot14( void ) = 0;
	virtual void bfmeSlot15( void ) = 0;
	virtual void bfmeSlot16( void ) = 0;
	virtual void bfmeSlot17( void ) = 0;
	virtual void bfmeSlot18( void ) = 0;
	virtual void bfmeSlot19( void ) = 0;
	virtual void bfmeSlot20( void ) = 0;
	virtual void bfmeSlot21( void ) = 0;
	virtual void bfmeSlot22( void ) = 0;
	virtual void bfmeSlot23( void ) = 0;
	virtual void bfmeSlot24( void ) = 0;
	virtual void bfmeSlot25( void ) = 0;
	virtual void bfmeSlot26( void ) = 0;
	virtual void bfmeSlot27( void ) = 0;
	virtual void bfmeSlot28( void ) = 0;
	virtual void bfmeSlot29( void ) = 0;
	virtual void bfmeSlot30( void ) = 0;
	virtual void bfmeSlot31( void ) = 0;
	virtual void bfmeSlot32( void ) = 0;
	virtual void bfmeSlot33( void ) = 0;
	virtual void bfmeSlot34( void ) = 0;
	virtual void bfmeSlot35( void ) = 0;
	virtual void bfmeSlot36( void ) = 0;
	virtual void bfmeSlot37( void ) = 0;
	virtual void bfmeSlot38( void ) = 0;
	virtual void bfmeSlot39( void ) = 0;
	virtual void bfmeSlot40( void ) = 0;
	virtual void bfmeSlot41( void ) = 0;
	virtual void bfmeSlot42( void ) = 0;
	virtual void bfmeSlot43( void ) = 0;
	virtual void bfmeSlot44( void ) = 0;
	virtual void bfmeSlot45( void ) = 0;
	virtual void bfmeSlot46( void ) = 0;
	virtual void bfmeSlot47( void ) = 0;
	virtual void bfmeSlot48( void ) = 0;
	virtual void bfmeSlot49( void ) = 0;
	virtual void bfmeSlot50( void ) = 0;
	virtual void bfmeSlot51( void ) = 0;
	virtual void bfmeSlot52( void ) = 0;
	virtual void bfmeSlot53( void ) = 0;
	virtual void bfmeSlot54( void ) = 0;
	virtual GameWindow *winGetWindowFromId( GameWindow *window, NameKeyType id ) = 0;
};

class Team;

class ScoreKeeper
{
public:
	Int getTotalMoneyEarned() { return m_totalMoneyEarned; }
	Int getTotalMoneySpent() { return m_totalMoneySpent; }
	Int getTotalUnitsDestroyed();
	Int getTotalUnitsBuilt() { return m_totalUnitsBuilt; }
	Int getTotalUnitsLost() { return m_totalUnitsLost; }
	Int getTotalBuildingsDestroyed();
	Int getTotalBuildingsBuilt() { return m_totalBuildingsBuilt; }
	Int getTotalBuildingsLost() { return m_totalBuildingsLost; }

private:
	void *m_vtable;
	Int m_totalMoneyEarned;
	Int m_totalMoneySpent;
	Int m_totalUnitsDestroyed[32];
	Int m_totalUnitsBuilt;
	Int m_totalUnitsLost;
	Int m_totalBuildingsDestroyed[32];
	Int m_totalBuildingsBuilt;
	Int m_totalBuildingsLost;
};

class PlayerTemplate
{
public:
	const AsciiString &getScoreScreen() const
	{
		return *(const AsciiString *)((const char *)this + 0xCC);
	}

	const Image *getSideIconImage() const;
};

enum PlayerType
{
	PLAYER_HUMAN = 0
};

enum Relationship
{
	ENEMIES = 0,
	ALLIES = 2
};

class Player
{
public:
	Bool isPlayerObserver() const;
	PlayerType getPlayerType() const
	{
		return *(const PlayerType *)((const char *)this + 0x2C);
	}

	const PlayerTemplate *getPlayerTemplate() const
	{
		return *(const PlayerTemplate *const *)((const char *)this + 4);
	}

	const AsciiString &getBaseSide() const
	{
		return *(const AsciiString *)((const char *)this + 0x28);
	}

	Team *getDefaultTeam() const
	{
		return *(Team *const *)((const char *)this + 0x230);
	}

	Relationship getRelationship(const Team *team) const;
	ScoreKeeper *getScoreKeeper()
	{
		return (ScoreKeeper *)((char *)this + 0x348);
	}
	Bool getListInScoreScreen();
	Color getPlayerColor() const
	{
		return *(const Color *)((const char *)this + 0x1C4);
	}
};

class PlayerList
{
public:
	Player *getLocalPlayer()
	{
		return *(Player **)((char *)this + 0x0C);
	}
	Player *getNthPlayer(Int index);
};

class GameLogic
{
public:
	Bool isInSinglePlayerGame();
};

class ImageCollection
{
public:
	const Image *findImageByName(const AsciiString &name);
};

class GameTextInterface
{
public:
	virtual void slot00() = 0;
	virtual void slot04() = 0;
	virtual void slot08() = 0;
	virtual void slot0C() = 0;
	virtual void slot10() = 0;
	virtual void slot14() = 0;
	virtual void slot18() = 0;
	virtual void slot1C() = 0;
	virtual void slot20() = 0;
	virtual UnicodeString fetch(AsciiString label, Bool *exists = 0) = 0;
};

extern NameKeyGenerator *TheNameKeyGenerator;
extern PlayerList *ThePlayerList;
extern GameLogic *TheGameLogic;
extern ImageCollection *TheMappedImageCollection;
extern GameTextInterface *TheGameText;
extern GameWindowManager *TheWindowManager;
extern GameWindow *parent;

void GadgetStaticTextSetText( GameWindow *window, UnicodeString text );
void populatePlayerInfo( Player *player, Int pos );
void hideWindows( Int pos );

enum { MAX_SLOTS = 8 };

void populateSideInfo( UnicodeString side, ScoreGather *sg, Int pos, Color color )
{
	if( pos < 0 || pos > MAX_SLOTS )
		return;

	AsciiString winName;
	UnicodeString winValue;
	GameWindow *win;

	winName.format( (AsciiString)"ScoreScreen.wnd:StaticTextPlayer%d", pos );
	win = TheWindowManager->winGetWindowFromId( parent, TheNameKeyGenerator->nameToKey( winName.str() ) );
	GadgetStaticTextSetText( win, side );
	win->winHide( 0 );
	win->winSetEnabledTextColors( color, win->winGetEnabledTextBorderColor() );

	winName.format( (AsciiString)"ScoreScreen.wnd:StaticTextObserver%d", pos );
	win = TheWindowManager->winGetWindowFromId( parent, TheNameKeyGenerator->nameToKey( winName.str() ) );
	win->winHide( 1 );

	winName.format( (AsciiString)"ScoreScreen.wnd:StaticTextUnitsBuilt%d", pos );
	win = TheWindowManager->winGetWindowFromId( parent, TheNameKeyGenerator->nameToKey( winName.str() ) );
	winValue.format( (UnicodeString)L"%d", sg->m_totalUnitsBuilt );
	GadgetStaticTextSetText( win, winValue );
	win->winSetEnabledTextColors( color, win->winGetEnabledTextBorderColor() );
	win->winHide( 0 );

	winName.format( (AsciiString)"ScoreScreen.wnd:StaticTextUnitsLost%d", pos );
	win = TheWindowManager->winGetWindowFromId( parent, TheNameKeyGenerator->nameToKey( winName.str() ) );
	winValue.format( (UnicodeString)L"%d", sg->m_totalUnitsLost );
	GadgetStaticTextSetText( win, winValue );
	win->winSetEnabledTextColors( color, win->winGetEnabledTextBorderColor() );
	win->winHide( 0 );

	winName.format( (AsciiString)"ScoreScreen.wnd:StaticTextUnitsDestroyed%d", pos );
	win = TheWindowManager->winGetWindowFromId( parent, TheNameKeyGenerator->nameToKey( winName.str() ) );
	winValue.format( (UnicodeString)L"%d", sg->m_totalUnitsDestroyed );
	GadgetStaticTextSetText( win, winValue );
	win->winSetEnabledTextColors( color, win->winGetEnabledTextBorderColor() );
	win->winHide( 0 );

	winName.format( (AsciiString)"ScoreScreen.wnd:StaticTextBuildingsBuilt%d", pos );
	win = TheWindowManager->winGetWindowFromId( parent, TheNameKeyGenerator->nameToKey( winName.str() ) );
	winValue.format( (UnicodeString)L"%d", sg->m_totalBuildingsBuilt );
	GadgetStaticTextSetText( win, winValue );
	win->winSetEnabledTextColors( color, win->winGetEnabledTextBorderColor() );
	win->winHide( 0 );

	winName.format( (AsciiString)"ScoreScreen.wnd:StaticTextBuildingsLost%d", pos );
	win = TheWindowManager->winGetWindowFromId( parent, TheNameKeyGenerator->nameToKey( winName.str() ) );
	winValue.format( (UnicodeString)L"%d", sg->m_totalBuildingsLost );
	GadgetStaticTextSetText( win, winValue );
	win->winSetEnabledTextColors( color, win->winGetEnabledTextBorderColor() );
	win->winHide( 0 );

	winName.format( (AsciiString)"ScoreScreen.wnd:StaticTextBuildingsDestroyed%d", pos );
	win = TheWindowManager->winGetWindowFromId( parent, TheNameKeyGenerator->nameToKey( winName.str() ) );
	winValue.format( (UnicodeString)L"%d", sg->m_totalBuildingsDestroyed );
	GadgetStaticTextSetText( win, winValue );
	win->winSetEnabledTextColors( color, win->winGetEnabledTextBorderColor() );
	win->winHide( 0 );

	winName.format( (AsciiString)"ScoreScreen.wnd:StaticTextResources%d", pos );
	win = TheWindowManager->winGetWindowFromId( parent, TheNameKeyGenerator->nameToKey( winName.str() ) );
	winValue.format( (UnicodeString)L"%d", sg->m_totalMoneyEarned );
	GadgetStaticTextSetText( win, winValue );
	win->winSetEnabledTextColors( color, win->winGetEnabledTextBorderColor() );
	win->winHide( 0 );

	winName.format( (AsciiString)"ScoreScreen.wnd:GameWindowWinner%d", pos );
	win = TheWindowManager->winGetWindowFromId( parent, TheNameKeyGenerator->nameToKey( winName.str() ) );
	if( sg->m_sideImage )
	{
		win->winHide( 0 );
		win->winSetEnabledImage( 0, sg->m_sideImage );
	}
}

enum
{
	MAX_PLAYER_COUNT = 32,
	USA_FRIEND = 0,
	CHINA_FRIEND,
	GLA_FRIEND,
	USA_ENEMY,
	CHINA_ENEMY,
	GLA_ENEMY,
	MAX_RELATIONS // keep me last
};

/**	Grab the single player info */
//-------------------------------------------------------------------------------------------------
void grabSinglePlayerInfo()
{
	Int playerCount = 0;
	Player *localPlayer, *player;
	localPlayer = ThePlayerList->getLocalPlayer();

	if (localPlayer)
	{
		if (!localPlayer->isPlayerObserver())
		{
			populatePlayerInfo(localPlayer, playerCount);
			++playerCount;
		}
		else
		{
			for (Int k = 0; k < MAX_PLAYER_COUNT; ++k)
			{
				localPlayer = ThePlayerList->getNthPlayer(k);
				if (localPlayer->getPlayerType() == PLAYER_HUMAN)
				{
					populatePlayerInfo(localPlayer, playerCount);
					++playerCount;
					break;
				}
				localPlayer = 0;
			}
		}

		const PlayerTemplate *fact = ThePlayerList->getLocalPlayer()->getPlayerTemplate();
		if (fact != 0)
		{
			const Image *image = TheMappedImageCollection->findImageByName(ThePlayerList->getLocalPlayer()->getPlayerTemplate()->getScoreScreen());
			if (image)
			{
				parent->winSetEnabledImage(0, image);
				parent->_bfme_winSetStatus(parent->winGetStatus() | 0x80);
			}
		}
	}

	if (!localPlayer)
		return;

	AsciiString side;
	// okay, there's all kinds of hard coding going on here.  THe reason why! well,
	// We have no way of telling what sides we have in the game.  Hence, the hardcoding.
	for (Int j = 0; j < MAX_RELATIONS; ++j)
	{
		Bool isFriend = true;
		// set the string we'll be compairing to
		switch (j)
		{
		case USA_ENEMY:
			isFriend = false;
		case USA_FRIEND:
			side.set("America");
			break;
		case CHINA_ENEMY:
			isFriend = false;
		case CHINA_FRIEND:
			side.set("China");
			break;
		case GLA_ENEMY:
			isFriend = false;
		case GLA_FRIEND:
			side.set("GLA");
			break;
		}

		ScoreGather sg;
		sg.m_totalBuildingsBuilt = 0;
		sg.m_totalBuildingsDestroyed = 0;
		sg.m_totalBuildingsLost = 0;
		sg.m_totalMoneyEarned = 0;
		sg.m_totalMoneySpent = 0;
		sg.m_totalUnitsBuilt = 0;
		sg.m_totalUnitsDestroyed = 0;
		sg.m_totalUnitsLost = 0;
		sg.m_sideImage = 0;
		Bool populate = false;
		Color color = 0x00FFFFFF;

		for (Int i = 0; i < MAX_PLAYER_COUNT; ++i)
		{
			player = ThePlayerList->getNthPlayer(i);
			if (player && player != localPlayer && side.compare(player->getBaseSide()) == 0)
			{
				if ((TheGameLogic->isInSinglePlayerGame() == false) ||
					(player->getListInScoreScreen() == true))
				{
					if ((isFriend == true && localPlayer->getRelationship(player->getDefaultTeam()) == ALLIES) ||
						(isFriend == false && localPlayer->getRelationship(player->getDefaultTeam()) == ENEMIES))
					{
						ScoreKeeper *sk = player->getScoreKeeper();
						sg.m_totalBuildingsBuilt += sk->getTotalBuildingsBuilt();
						sg.m_totalBuildingsDestroyed += sk->getTotalBuildingsDestroyed();
						sg.m_totalBuildingsLost += sk->getTotalBuildingsLost();
						sg.m_totalMoneyEarned += sk->getTotalMoneyEarned();
						sg.m_totalMoneySpent += sk->getTotalMoneySpent();
						sg.m_totalUnitsBuilt += sk->getTotalUnitsBuilt();
						sg.m_totalUnitsDestroyed += sk->getTotalUnitsDestroyed();
						sg.m_totalUnitsLost += sk->getTotalUnitsLost();
						sg.m_sideImage = player->getPlayerTemplate()->getSideIconImage();
						color = player->getPlayerColor();
						populate = true;
					}
				}
			}
		}

		if (populate)
		{
			AsciiString label;
			label.set("GUI:");
			label.concat(side);
			if (isFriend)
				label.concat("Allies");
			else
				label.concat("Enemies");
			populateSideInfo(TheGameText->fetch(label), &sg, playerCount, color);
			++playerCount;
		}
	}
	hideWindows(playerCount);
}
