// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/iniexception /Iinputs/reference/shims/ini_noinline /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Igame/Libraries/Source/WWVegas/WWLib /D_STLP_NO_EXCEPTIONS
// stlport

#define ASCIISTRING_H
#include "ascii_string.h"
#include "PreRTS.h"
#include <functional>

namespace _STL
{
template <> struct less<AsciiString>
{
	bool operator()(const AsciiString &left, const AsciiString &right) const
	{
		return left.compare(right) < 0;
	}
};
}

#include "Common/UserPreferences.h"

class SkirmishBattleHonors : public UserPreferences
{
public:
	virtual Bool write( void );
};

class GameSlot
{
public:
	Int getColor( void ) const
	{
		return *( (const Int *)((const char *)this + 0x0c) );
	}

	Int getPlayerTemplate( void ) const
	{
		return *( (const Int *)((const char *)this + 0x14) );
	}
};

class GameInfo
{
public:
	const GameSlot *getConstSlot( Int slotNum ) const;
	AsciiString getMap( void ) const;
};

class SkirmishGameInfo;
extern SkirmishGameInfo *TheSkirmishGameInfo;

Bool SkirmishBattleHonors::write( void )
{
	if( TheSkirmishGameInfo )
	{
		AsciiString tmp;

		tmp.format( "%d", reinterpret_cast<GameInfo *>(TheSkirmishGameInfo)->getConstSlot( 0 )->getColor() );
		( *this )["Color"] = tmp;

		tmp.format( "%d", reinterpret_cast<GameInfo *>(TheSkirmishGameInfo)->getConstSlot( 0 )->getPlayerTemplate() );
		( *this )["PlayerTemplate"] = tmp;

		( *this )["Map"] = reinterpret_cast<GameInfo *>(TheSkirmishGameInfo)->getMap();
	}

	return UserPreferences::write();
}
