// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib

#include "ascii_string.h"

// j_000418c6 (game/gen_small/thunks_031.cpp) -> 0x000A3D50
// (game/Libraries/Source/string/StringBase.cpp, operator!= on StringBase<char>).
extern void j_000418c6();
static __forceinline bool bfmeStringNotEqual( const AsciiString &a, const AsciiString &b )
{
	return ( reinterpret_cast<bool (__cdecl *)( const AsciiString &, const AsciiString & )>( j_000418c6 ) )( a, b );
}

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/RadiusDecal.h
class RadiusDecalTemplate
{
public:
	bool operator==( const RadiusDecalTemplate &that ) const;

private:
	AsciiString m_name;
	AsciiString m_secondName;
	int m_shadowType;
	float m_minOpacity;
	float m_maxOpacity;
	float m_opacityThrobTime;
	unsigned int m_color;
	bool m_onlyVisibleToOwningPlayer;
	float m_unmodelled_20;
	float m_unmodelled_24;
	unsigned int m_unmodelled_28;
	float m_unmodelled_2C;
};

bool RadiusDecalTemplate::operator==( const RadiusDecalTemplate &that ) const
{
	if( m_shadowType != that.m_shadowType
		|| m_minOpacity != that.m_minOpacity
		|| m_maxOpacity != that.m_maxOpacity
		|| m_opacityThrobTime != that.m_opacityThrobTime
		|| m_color != that.m_color
		|| bfmeStringNotEqual( m_name, that.m_name )
		|| bfmeStringNotEqual( m_secondName, that.m_secondName )
		|| m_unmodelled_24 != that.m_unmodelled_24
		|| m_unmodelled_20 != that.m_unmodelled_20
		|| m_unmodelled_28 != that.m_unmodelled_28
		|| m_unmodelled_2C != that.m_unmodelled_2C )
		return false;

	return true;
}
