// cl: /DNDEBUG /MD /EHsc

#include "../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"


class UserPreferences
{
public:
	virtual void _bfme_slot0( void ) = 0;
	virtual void _bfme_slot1( void ) = 0;
	virtual void _bfme_slot2( void ) = 0;
	virtual void _bfme_slot3( void ) = 0;
	virtual void _bfme_slot4( void ) = 0;
	virtual void _bfme_slot5( void ) = 0;
	virtual AsciiString _bfme_getAsciiString( AsciiString key, AsciiString defaultValue ) const = 0;
	virtual void _bfme_setAsciiString( AsciiString key, AsciiString value ) = 0;
};

class SkirmishBattleHonors : public UserPreferences
{
public:
	int getRank( AsciiString name ) const;
	int getRankDisplay( AsciiString name ) const;
};

extern "C" void __identifier("?Rva0046F910@@YAHHPAVAsciiString@@@Z")() throw(...);

int SkirmishBattleHonors::getRankDisplay( AsciiString name ) const
{
	int rank = getRank( name );
	return ((int (__cdecl *)( int, AsciiString * ))__identifier("?Rva0046F910@@YAHHPAVAsciiString@@@Z"))( rank, &name );
}
