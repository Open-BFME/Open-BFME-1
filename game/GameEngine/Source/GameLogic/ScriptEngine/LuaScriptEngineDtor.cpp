// cl: /O2 /EHsc /DNDEBUG /DWIN32 /D_WINDOWS /MD /D_STLP_USE_STATIC_LIB
// stlport

#include <vector>

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?DoXfer@ButterflyDrawModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?Rva002EB5A0@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva002EB5B0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);

struct lua_State;
extern "C" void lua_close(lua_State *state);

class SubsystemInterface
{
public:
	SubsystemInterface();
	virtual ~SubsystemInterface();
	virtual void init() = 0;
	virtual bool loadIniFilesFromLegend();
	virtual void reset() = 0;
	virtual void update() = 0;
	virtual void draw();

private:
	void *m_name;
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot07, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

struct Gen_002df780
{
	unsigned int m_value;
	unsigned char m_active;
	unsigned char m_padding[3];
};

struct BFMERetailAsciiString
{
	void *m_data;
	~BFMERetailAsciiString();
};

struct Mem00887940
{
	~Mem00887940();
};

struct Gen002E1260
{
	char m_lead[4];
	Mem00887940 m_owned;
	char m_trail[7];
};

struct Gen20
{
	BFMERetailAsciiString m_string;
	char m_padding[4];
	_STL::vector<Gen002E1260> m_vector;
};

struct Gen84
{
	char m_data[0x54];
};

struct Gen28
{
	char m_data[0x1c];
};

class LuaScriptEngine : public SubsystemInterface
{
public:
	virtual ~LuaScriptEngine();

private:
	lua_State *m_luaState;
	lua_State *m_luaStateForGame;
	Gen_002df780 m_events[13];
	int m_eventCount;
	_STL::vector<int> m_eventCapacity;
	unsigned char m_eventEnd;
	_STL::vector<Gen20> m_eventBuffer;
	_STL::vector<Gen84> m_eventBufferCapacity;
	_STL::vector<Gen28> m_functionFields;
	int m_functionTable;
	unsigned char m_initialized;
	int m_functionDataTail;
public:
	BFME_TABLE_SLOT( tableSlot09, SubsystemInterface, "?Rva002EB5A0@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot10, SubsystemInterface, "?name@Rva002EB5B0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot11, SubsystemInterface, "?DoXfer@ButterflyDrawModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z" )
};

LuaScriptEngine::~LuaScriptEngine()
{
	if (m_luaState)
	{
		lua_close(m_luaState);
		m_luaState = 0;
	}
	if (m_luaStateForGame)
	{
		lua_close(m_luaStateForGame);
		m_luaStateForGame = 0;
	}
}
