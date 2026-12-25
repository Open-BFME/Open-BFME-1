#include "../../../Include/Common/ScalarTypes.h"

class TerrainRoadType
{
public:
	Real getRoadWidth();

private:
	unsigned char m_padding000[0x14];
	Real m_roadWidth;
};

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copies in TerrainRoads.cpp,
// W3DRoadBuffer.cpp.
inline __declspec(noinline) Real TerrainRoadType::getRoadWidth()
{
	return m_roadWidth;
}

// ?forceTerrainRoadTypeGetRoadWidth@@YAPAXXZ absent-from-retail
void *forceTerrainRoadTypeGetRoadWidth()
{
	Real (TerrainRoadType::*function)() = &TerrainRoadType::getRoadWidth;
	return *(void **)&function;
}
