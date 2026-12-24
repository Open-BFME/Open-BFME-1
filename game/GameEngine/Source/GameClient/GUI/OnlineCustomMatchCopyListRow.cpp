// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD
//
// AptOnlineCustomMatch::FillPlayerInfo, retail 0x00538290, 277 bytes. Fills the
// lobby's PlayerInfo from a player response, like fillPlayerInfo in Zero Hour's
// WOLLobbyMenu.cpp and WOLGameSetupMenu.cpp. BFME 1 also keeps a copy of the nick
// cut to 255 characters. The body never reads ECX; every caller loads it.
// Identity: targets/game/reverse/identity_evidence/00538290-fill-player-info.md

extern "C" __declspec(dllimport) char *__cdecl strncpy( char *dest, const char *src, unsigned int count );
extern "C" unsigned int __cdecl strlen( const char *str );

#include "../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

class PlayerInfo
{
public:
	AsciiString m_name;
	AsciiString m_baseName;
	AsciiString m_locale;
	int m_wins;
	int m_losses;
	int m_profileID;
	int m_flags;
	int m_rankPoints;
	int m_rva20;
	int m_rva24;
	int m_rva28;
	int m_side;
	int m_preorder;
};

// The strings are STLport ones; only their start pointers are read here.
class PeerResponse
{
public:
	unsigned char pad00[ 0x10 ];
	const char *nick;
	unsigned char pad14[ 0x34 - 0x14 ];
	const char *locale;
	unsigned char pad38[ 0xF4 - 0x38 ];
	struct
	{
		int profileID;
		int wins;
		int losses;
		int roomType;
		int flags;
		unsigned int IP;
		int rankPoints;
		int side;
		int preorder;
		unsigned char pad118[ 0x324 - 0x118 ];
		int rva324;
		int rva328;
		int rva32C;
	} player;
};

class AptOnlineCustomMatch
{
private:
	void FillPlayerInfo( const PeerResponse *resp, PlayerInfo *info );
};

void AptOnlineCustomMatch::FillPlayerInfo( const PeerResponse *resp, PlayerInfo *info )
{
	char buf[ 256 ] = { 0 };
	strncpy( buf, resp->nick, 255 );
	info->m_name.StringBase<char>::set( resp->nick, resp->nick ? (int)strlen( resp->nick ) : 0 );
	info->m_baseName.StringBase<char>::set( buf, (int)strlen( buf ) );
	info->m_profileID = resp->player.profileID;
	info->m_flags = resp->player.flags;
	info->m_wins = resp->player.wins;
	info->m_losses = resp->player.losses;
	const char *extra = resp->locale;
	AsciiString *extraSlot = &info->m_locale;
	extraSlot->StringBase<char>::set( extra, extra ? (int)strlen( extra ) : 0 );
	info->m_rankPoints = resp->player.rankPoints;
	info->m_side = resp->player.side;
	info->m_preorder = resp->player.preorder;
	info->m_rva28 = resp->player.rva32C;
	info->m_rva20 = resp->player.rva324;
	info->m_rva24 = resp->player.rva328;
}
