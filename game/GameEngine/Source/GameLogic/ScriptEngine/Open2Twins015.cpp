// cl: /DNDEBUG /MD /EHsc
//
// A flag lookup landed as a relocation-blind twin of the findFlag in
// game/GameEngine/Source/GameLogic/ScriptEngine/ScriptEngineClearFlag.cpp
// (0x00344E10).  It differs from the model in one callee and in its own EH
// table; the key building, the tree probe and the header comparison that
// stands in for end() are all the same.
//
// The declarations are the model's, renamed so the two do not collide.

class AsciiString;

#include "../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/ScriptEngine.h
class ScriptEngine
{
public:
	void clearFlag(const AsciiString &name);
};

// Retail's helper name is unknown, so keep the proven this/by-value ABI local
// instead of assigning an unsupported canonical identity to its 0x00344E10 body.
class Open2FlagName344B20
{
public:
	Open2FlagName344B20(const AsciiString &canonical, const AsciiString &name) :
		m_canonical(canonical), m_name(name) {}
	~Open2FlagName344B20();
	// Nothing defines this name; its pin is the five-byte ILT ?j_000444ea@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??1Open2FlagName344B20@@QAE@XZ=??1?$pair@$$CBUGen_t_000dfb20_k4@@UGen_t_000dfb20_p12cd@@@_STL@@QAE@XZ")

private:
	AsciiString m_canonical;
	AsciiString m_name;
};

struct Open2FlagNode344B20
{
	void *m_treeLinks[4];
	Open2FlagName344B20 m_key;
	bool m_value;
};

struct Open2FlagMap344B20
{
	Open2FlagNode344B20 *m_header;
	__declspec(nothrow) Open2FlagNode344B20 *find(const Open2FlagName344B20 &name);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0003b32c@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?find@Open2FlagMap344B20@@QAEPAUOpen2FlagNode344B20@@ABVOpen2FlagName344B20@@@Z=??$_M_find@U?$pair@VAsciiString@@V1@@_STL@@@?$_Rb_tree@U?$pair@VAsciiString@@V1@@_STL@@URva0033FC40Value@@URva0033FC40KeyOfValue@@U?$less@U?$pair@VAsciiString@@V1@@_STL@@@2@V?$allocator@URva0033FC40Value@@@2@@_STL@@ABEPAU?$_Rb_tree_node@URva0033FC40Value@@@1@ABU?$pair@VAsciiString@@V1@@1@@Z")
};


class Open2Lookup344B20
{
public:
	bool *findFlag(AsciiString name);

private:
	AsciiString canonicalFlagName(const AsciiString &name);
	// Nothing defines this name; its pin is the five-byte ILT ?j_00036336@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?canonicalFlagName@Open2Lookup344B20@@AAE?AVAsciiString@@ABV2@@Z=?bfmeName@BfmeScriptEngineSlashName@@QAE?AVAsciiString@@AAV2@@Z")
	char m_flagMapPad[0x16040];
	Open2FlagMap344B20 m_flags;
};

// @?findFlag@Open2Lookup344B20@@QAEPA_NVAsciiString@@@Z 0x00344B20
bool *Open2Lookup344B20::findFlag(AsciiString name)
{
	AsciiString canonical = canonicalFlagName(name);
	// Extending this temporary through both returns preserves retail's one composite cleanup.
	const Open2FlagName344B20 &key = Open2FlagName344B20(canonical, name);
	Open2FlagNode344B20 *found = m_flags.find(key);
	if (found != m_flags.m_header)
		return &found->m_value;
	return 0;
}
