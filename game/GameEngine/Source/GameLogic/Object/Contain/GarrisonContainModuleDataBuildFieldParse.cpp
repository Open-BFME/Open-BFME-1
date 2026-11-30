// cl: /DNDEBUG /MD /EHsc

// GarrisonContainModuleData::buildFieldParse, retail 0x00125440, 30 bytes.
//
// The GarrisonContain module data factory at 0x00125470 hands
// INI::initFromINIMultiProc this address, so this body is GarrisonContain's
// field parse builder. The table it registers names
// GarrisonContainModuleData::parseInitialRoster as one of its parsers, which
// says the same thing a second way.
//
// The body calls a base class builder through ILT 0x00019772 and then registers
// the table at 0x0108E660 at offset 0. targets/game/reverse/symbols.csv already carries the
// address-derived name ?buildFieldParse@Gen00019772@@SAXAAVWideMulti@@@Z for
// that thunk, so the base is called by that name rather than a guessed one.
//
// buildFieldParse's own mangled name carries WideMulti, so its parameter keeps
// that spelling; the add at 0x00850920 is called through the defining name
// MultiIniFieldParse::add.

class INI;
struct FieldParse;

class WideFieldParse
{
public:
	const char *m_token;
	void (*m_parse)(INI *, void *, void *, const void *);
	const void *m_userData;
	unsigned int m_offset;
};

class WideMulti;

// The register call at 0x00850920 is MultiIniFieldParse::add, which retail's
// own INI.h declares as void add(const FieldParse *f, unsigned int e).
// No game header carries a body for MultiIniFieldParse, so the TU-scoped
// declaration below follows W3DModelDrawModuleData_buildFieldParse.cpp.
class MultiIniFieldParse
{
public:
	void add(const FieldParse *fields, unsigned int extraOffset);
};

class INI
{
public:
	static void parseBool(INI *ini, void *instance, void *store, const void *userData);
	static void parseDurationReal(INI *ini, void *instance, void *store, const void *userData);
};

// The base class this module data derives from. Its builder is reached through
// ILT 0x00019772 and its own name is not recovered.
class Gen00019772
{
public:
	static void buildFieldParse(WideMulti &p);
};

class GarrisonContainModuleData
// Nothing defines this name; its pin is the ILT ?j_00019772@@YAXXZ
// (IltThunks0002A08B00019772.cpp; target 0x0056f710), so bind it there.
#pragma comment(linker, "/alternatename:?buildFieldParse@Gen00019772@@SAXAAVWideMulti@@@Z=?j_00019772@@YAXXZ")

{
public:
	static void buildFieldParse(WideMulti &p);
	static void parseInitialRoster(INI *ini, void *instance, void *store, const void *userData);
};

static const WideFieldParse s_garrisonContainFieldParse[] =
{
	{ "MobileGarrison",               INI::parseBool,                             0, 0x170 },
	{ "HealObjects",                  INI::parseBool,                             0, 0x168 },
	{ "TimeForFullHeal",              INI::parseDurationReal,                     0, 0x16C },
	{ "InitialRoster",                GarrisonContainModuleData::parseInitialRoster, 0, 0x000 },
	{ "ImmuneToClearBuildingAttacks", INI::parseBool,                             0, 0x171 },
	{ 0, 0, 0, 0 }
};

// ?buildFieldParse@GarrisonContainModuleData@@SAXAAVWideMulti@@@Z
void GarrisonContainModuleData::buildFieldParse(WideMulti &p)
{
	Gen00019772::buildFieldParse(p);
	reinterpret_cast<MultiIniFieldParse &>(p).add(
		reinterpret_cast<const FieldParse *>(s_garrisonContainFieldParse), 0);
}
