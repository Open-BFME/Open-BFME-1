// cl: /DNDEBUG /MD /EHsc

struct FieldParse;

void *Rva000C2ED0Get();

// The table 0x01114BB0 is protected, as in EA's TerrainRoads.h; TerrainRoads.cpp
// defines it.
class TerrainRoadType
{
protected:
	static const FieldParse m_terrainRoadFieldParseTable[];
	friend void *Rva000C2ED0Get();
};

void *Rva000C2ED0Get()
{
	return const_cast<FieldParse *>(TerrainRoadType::m_terrainRoadFieldParseTable);
}
