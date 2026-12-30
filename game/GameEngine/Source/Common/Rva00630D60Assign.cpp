// cl: /O2 /Ob0

#include "../../../Libraries/Source/WWVegas/WWLib/string_base.h"

class Rva0036CA00Str
{
private:
	void *m_item;
};

class Rva00630D60
{
	Rva0036CA00Str m_00;
	Rva0036CA00Str m_04;
	Rva0036CA00Str m_08;
	int m_0C;
	int m_10;
	int m_14;
	int m_18;
	int m_1C;
	int m_20;
	int m_24;
	int m_28;
	int m_2C;
	int m_30;

public:
	Rva00630D60 &operator=(const Rva00630D60 &other);
};

Rva00630D60 &Rva00630D60::operator=(const Rva00630D60 &other)
{
	reinterpret_cast<StringBase<char> &>(m_00).set(
		reinterpret_cast<const StringBase<char> &>(other.m_00));
	reinterpret_cast<StringBase<char> &>(m_04).set(
		reinterpret_cast<const StringBase<char> &>(other.m_04));
	reinterpret_cast<StringBase<char> &>(m_08).set(
		reinterpret_cast<const StringBase<char> &>(other.m_08));
	m_0C = other.m_0C;
	m_10 = other.m_10;
	m_14 = other.m_14;
	m_18 = other.m_18;
	m_1C = other.m_1C;
	m_20 = other.m_20;
	m_24 = other.m_24;
	m_28 = other.m_28;
	m_2C = other.m_2C;
	m_30 = other.m_30;
	return *this;
}

class MatchedBodyView {};
extern "C" void __identifier( "??4Rva00630D60@@QAEAAV0@ABV0@@Z" )() throw( ... );

class PlayerInfo
{
public:
	PlayerInfo &operator=( const PlayerInfo &other );
};

// ??4PlayerInfo@@QAEAAV0@ABV0@@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
PlayerInfo &PlayerInfo::operator=( const PlayerInfo &other )
{
	union { void ( *symbol )(); PlayerInfo &( MatchedBodyView::*member )( const PlayerInfo & ); } call;
	call.symbol = &__identifier( "??4Rva00630D60@@QAEAAV0@ABV0@@Z" );
	return ( ( ( MatchedBodyView * )( void * )this )->*call.member )( other );
}
