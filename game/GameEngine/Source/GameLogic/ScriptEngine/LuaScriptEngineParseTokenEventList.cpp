// ?rva002EC0A0ParseTokenEventList@LuaScriptEngine@@QAEXPAVBfmeLexEAN@@@Z
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /DBFME_STLP_NODE_ALLOC /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// Retail 0x002EC0A0, 1385 bytes, ret 4: parses one Lua "EventList" element.
// The BFME 2 donor LuaScriptEngine.cpp and the WorldBuilder evidence name this
// flow LuaScriptEngine::ProcessEventList, but the thunk table contradicts that
// spelling with the BfmeLexEAN parameter, so the row keeps its address. The matched
// caller 0x002EC770 reaches it through the thunk 0x0003ED33.
// It reads the Name and Inherit attributes, copies the inherited list, adds one
// record per EventHandler child, and replaces or appends the list by name.
#include <string.h>
#include <vector>
#include "../../../../Libraries/Source/string/StringBase.h"
template<> inline bool StringBase<char>::isEmpty() const { return !m_data || m_data->length == 0; }
#include "ascii_string.h"

struct lua_State;
extern "C" void lua_getglobal(lua_State *state, const char *name);
extern "C" int lua_type(lua_State *state, int index);
extern "C" void lua_settop(lua_State *state, int index);

enum NameKeyType { NAMEKEY_INVALID = 0 };
class NameKeyGenerator
{
public:
	NameKeyType nameToKey(const char *name);
};
extern NameKeyGenerator *TheNameKeyGenerator;

static __forceinline void setString(AsciiString &s, const char *value)
{
	((StringBase<char> &)s).set(value, value != 0 ? (int)strlen(value) : 0);
}

struct Gen002E1260
{
	NameKeyType m_key;
	AsciiString m_function;
	bool m_debugSingleStep;
};

namespace _STL
{
template <> vector<Gen002E1260, allocator<Gen002E1260> >::vector(const vector<Gen002E1260, allocator<Gen002E1260> > &);
template <> vector<Gen002E1260, allocator<Gen002E1260> >::~vector();
template <> vector<Gen002E1260, allocator<Gen002E1260> > &vector<Gen002E1260, allocator<Gen002E1260> >::operator=(const vector<Gen002E1260, allocator<Gen002E1260> > &);
}

struct Gen002E9E10
{
	Gen002E9E10(const AsciiString &name);

	AsciiString m_name;
	bool m_inherited;
	_STL::vector<Gen002E1260> m_functions;
};

namespace _STL
{
template <> void vector<Gen002E9E10, allocator<Gen002E9E10> >::_M_insert_overflow(Gen002E9E10 *, const Gen002E9E10 &, const __false_type &, size_type, bool);
template <> inline void vector<Gen002E9E10, allocator<Gen002E9E10> >::push_back(const Gen002E9E10 &value)
{
	if (_M_finish != _M_end_of_storage._M_data)
	{
		_Construct(_M_finish, value);
		++_M_finish;
	}
	else
	{
		// Retail passes the dispatch tag without storing to it.
		__false_type tag;
		_M_insert_overflow(_M_finish, value, tag, 1, true);
	}
}
}

class Rva002E17F0
{
public:
	void operator=(const Rva002E17F0 &other);
};

struct Gen_t_002e19c0_p12cd;
class Rva002E1CB0Records
{
public:
	void insert(const Gen_t_002e19c0_p12cd &entry);
};

class XmlNameSlotList
{
public:
	int count();
	const char *tagAt(int index);
	const char *nameAt(int index);
	int rva0035EE70();
};

class BfmeLexEAN
{
public:
	char *getTailEAN();
};

extern "C" void __identifier("?findSorted@Rva002EBF60Owner@@QAEPAUQ2LowerBoundElement20@@PBVAsciiString@@@Z")() throw(...);
class LuaScriptEngine
{
public:
	__forceinline int rva002EBF60(const AsciiString &name)
	{
		union { void (*symbol)(); int (LuaScriptEngine::*member)(const AsciiString &); } call;
		call.symbol = &__identifier("?findSorted@Rva002EBF60Owner@@QAEPAUQ2LowerBoundElement20@@PBVAsciiString@@@Z");
		return (this->*call.member)(name);
	}
	void rva002EC0A0ParseTokenEventList(BfmeLexEAN *parser);

private:
	char m_pad00[8];
	lua_State *m_luaState;
	char m_pad0C[0x7C];
	bool m_sorted;
	_STL::vector<Gen002E9E10> m_eventLists;
	char m_pad98[0x1C];
	bool m_keepOpen;
};

void LuaScriptEngine::rva002EC0A0ParseTokenEventList(BfmeLexEAN *parser)
{
	XmlNameSlotList *xml = (XmlNameSlotList *)parser;
	AsciiString name;
	AsciiString inherit;
	for (int i = 0; i < xml->count(); ++i)
	{
		const char *value = xml->nameAt(i);
		int cmp = strcmp(xml->tagAt(i), "Name");
		if (cmp == 0)
			setString(name, value);
		else
		{
			cmp = strcmp(xml->tagAt(i), "Inherit");
			if (cmp == 0)
				setString(inherit, value);
		}
	}

	Gen002E9E10 record(name);
	int item = xml->rva0035EE70();
	int base = rva002EBF60(inherit);
	if (base)
		*(Rva002E17F0 *)&record = *(const Rva002E17F0 *)base;

	bool done = false;
	while (!done && item != 0)
	{
		switch (item)
		{
		case 1:
		{
			const char *element = parser->getTailEAN();
			int cmp = strcmp(element, "EventHandler");
			if (cmp == 0)
			{
				AsciiString eventName;
				AsciiString functionName;
				bool debugSingleStep = false;
				for (int i = 0; i < xml->count(); ++i)
				{
					const char *value = xml->nameAt(i);
					int cmp = strcmp(xml->tagAt(i), "EventName");
					if (cmp == 0)
						setString(eventName, value);
					else
					{
						cmp = strcmp(xml->tagAt(i), "ScriptFunctionName");
						if (cmp == 0)
							setString(functionName, value);
						else
						{
							cmp = strcmp(xml->tagAt(i), "DebugSingleStep");
							if (cmp == 0)
							{
								int isTrue = strcmp(value, "true");
								debugSingleStep = isTrue == 0;
							}
						}
					}
				}
				if (!eventName.isEmpty() && !functionName.isEmpty())
				{
					lua_getglobal(m_luaState, functionName.str());
					if (lua_type(m_luaState, -1) != 5)
					{
						AsciiString error;
						if (lua_type(m_luaState, -1) == 1)
							((StringBase<char> &)error).set(" is not defined.", 16);
						else
							((StringBase<char> &)error).set(" is not a lua function.", 23);
					}
					lua_settop(m_luaState, -2);
					Gen002E1260 entry;
					entry.m_key = TheNameKeyGenerator->nameToKey(eventName.str());
					entry.m_function = functionName;
					entry.m_debugSingleStep = debugSingleStep;
					((Rva002E1CB0Records *)&record)->insert(*(const Gen_t_002e19c0_p12cd *)&entry);
				}
				xml->rva0035EE70();
			}
			else
				return;
			break;
		}
		case 2:
			done = true;
			break;
		default:
			return;
		}
		if (!done)
			item = xml->rva0035EE70();
	}

	m_sorted = false;
	if (m_keepOpen)
	{
		for (Gen002E9E10 *it = m_eventLists.begin(); it != m_eventLists.end(); ++it)
		{
			if (record.m_name.compare(it->m_name) == 0)
			{
				*it = record;
				return;
			}
		}
	}
	m_eventLists.push_back(record);
}
