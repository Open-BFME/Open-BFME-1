// cl: /DNDEBUG /MD /EHsc
// Retail 0x006C6E20: convert two terrain coordinates and query the map plane.

#include "../../../../GameEngine/Include/Common/ScalarTypes.h"
extern "C" void __identifier("?bfmeBitA@Gen_0074BA50@@QBE_NHH@Z")() throw(...);

#define BFME_AT(type, address) (*reinterpret_cast<type *>(address))

class Gen006C6E20Map
{
public:
	unsigned char m_pad00[0x08];
	int m_width;
	int m_height;
	int m_border;

	private:
	unsigned char m_pad14[0x20];
};

class Gen006C6E20Terrain
{
public:
	Bool query(float first, float second);

private:
	unsigned char m_pad00[0x2ff4];
	Gen006C6E20Map *m_map;
};

Bool Gen006C6E20Terrain::query(float first, float second)
{
	if (m_map == 0)
		return false;

	int firstCoordinate = m_map->m_border -
		(int)(first * -0.1f);
	int secondCoordinate = m_map->m_border -
		(int)(second * -0.1f);
	if (firstCoordinate < 0)
		firstCoordinate = 0;
	if (secondCoordinate < 0)
		secondCoordinate = 0;

	int widthLimit = m_map->m_width - 1;
	if (firstCoordinate >= widthLimit)
	 	firstCoordinate = m_map->m_width - 2;
	int heightLimit = m_map->m_height - 1;
	if (secondCoordinate >= heightLimit)
		secondCoordinate = m_map->m_height - 2;

	typedef Bool (Gen006C6E20Map::*MemberThunk)(int, int) const;
	union
	{
		void (*function)(void);
		MemberThunk member;
	} thunk;
	thunk.function = __identifier("?bfmeBitA@Gen_0074BA50@@QBE_NHH@Z");
	return (m_map->*thunk.member)(firstCoordinate, secondCoordinate);
}
