// cl: /DNDEBUG /MD /EHsc

struct FieldParse;

void *Rva000C2ED0Get();

// retired debt: ?m_terrainRoadFieldParseTable@TerrainRoadType@@1QBUFieldParse@@B ->
// ?m_terrainRoadFieldParseTable@TerrainRoadType@@2QBUFieldParse@@B (0x01114BB0)
// MSVC encodes a static data member access level in its mangled name: @@0 is
// private, @@1 protected, @@2 public.  dir32_addresses.csv records this table
// at 0x01114BB0 as ?m_terrainRoadFieldParseTable@TerrainRoadType@@2QBUFieldParse@@B,
// so retail declares it public -- the same spelling INITerrainRoad.cpp emits
// from its stand-in.  The earlier `protected` reading of TerrainRoads.h put
// @@1 in the reference and left the address unrecorded.
class TerrainRoadType
{
public:
	static const FieldParse m_terrainRoadFieldParseTable[];
	friend void *Rva000C2ED0Get();
};

void *Rva000C2ED0Get()
{
	return const_cast<FieldParse *>(TerrainRoadType::m_terrainRoadFieldParseTable);
}
