// cl: /EHsc /MD /O2 /GR- /EHsc- /D_STLP_USE_STATIC_LIB
// stlport

#include <cstring>

#include <string.h>
#include <vector>

struct Gen_t_000bbe70_m4pod { int a[1]; };
bool operator==(const Gen_t_000bbe70_m4pod &, const Gen_t_000bbe70_m4pod &);
bool operator<(const Gen_t_000bbe70_m4pod &, const Gen_t_000bbe70_m4pod &);

class GameLogic
{
public:
	bool _bfme_isInLivingWorldCampaign( void );
};

extern GameLogic *TheGameLogic;

struct Rva003664A0String
{
	void *m_data;
};

struct Rva003664A0ArmyVector
{
	int m_values[ 3 ];
};

class Rva00366060
{
public:
	Rva00366060 &operator=( const Rva00366060 &other );

	void *m_vtable;
	int m_index;
	unsigned char m_isActive;
	unsigned char m_pad09[ 3 ];
	Rva003664A0String m_name;
	Rva003664A0String m_faction;
	Rva003664A0String m_icon;
	int m_color;
	int m_nightColor;
	int m_startingCommandPoints;
	int m_unmodelled24;
	int m_unmodelled28;
	int m_unmodelled2C;
	Rva003664A0ArmyVector m_armies;
	int m_unmodelled3C;
	int m_unmodelled40;
	int m_survivalThreshold;
	Rva003664A0String m_displayNameTag;
	unsigned char m_unmodelled4C;
	unsigned char m_pad4D[ 3 ];
	int m_minCommandPoints;
	Rva003664A0String m_replenishArmyName;
};

namespace _STL
{
template <> struct __type_traits<Gen_t_000bbe70_m4pod> : __type_traits_aux<1> {};
template <> struct __type_traits<Rva00366060> : __type_traits_aux<1> {};
}

class Rva003664A0Collection
{
public:
	void rva003664A0( _STL::vector< void * > &output );

private:
	char m_pad00[ 0x18 ];
	_STL::vector< Rva00366060 > m_playerArmies;
};

// In the living world campaign, lists the index of every player army whose
// +0x20 value is neither 1 nor 4 and whose +0x4C flag is clear.
void Rva003664A0Collection::rva003664A0( _STL::vector< void * > &output )
{
	_STL::vector<Gen_t_000bbe70_m4pod> &indices = (_STL::vector<Gen_t_000bbe70_m4pod> &)output;
	indices.clear();
	if( !TheGameLogic->_bfme_isInLivingWorldCampaign() )
		return;

	for( unsigned int i = 0; i < m_playerArmies.size(); ++i )
	{
		// Retail assigns the element to itself here.
		Rva00366060 &slot = m_playerArmies[ i ];
		slot = slot;

		if( m_playerArmies[ i ].m_startingCommandPoints == 1 || m_playerArmies[ i ].m_startingCommandPoints == 4 )
			continue;

		Rva00366060 &army = m_playerArmies[ i ];
		if( army.m_unmodelled4C )
			continue;
		Gen_t_000bbe70_m4pod index = { army.m_index };
		indices.push_back( index );
	}
}
