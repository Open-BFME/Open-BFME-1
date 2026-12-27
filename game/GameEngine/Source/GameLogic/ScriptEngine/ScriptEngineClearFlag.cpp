class AsciiString;

template<class T> class StringBase
{
private:
	friend class AsciiString;
	struct Data
	{
		int refs;
		int length;
		T data[1];
	};

	Data *m_data;
	StringBase() : m_data(0) {}
	StringBase(const T *text);
	StringBase(const StringBase &other);
	void releaseBuffer();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h
class AsciiString : private StringBase<char>
{
public:
	AsciiString() { m_data = 0; }
	AsciiString(const char *text) : StringBase<char>(text) {}
	AsciiString(const AsciiString &other) : StringBase<char>(other) {}
	// Retail destroys these strings by calling StringBase<char>::releaseBuffer
	// (0x00887940) directly, not the ~AsciiString forwarder at 0x0005EE90.
	~AsciiString() { releaseBuffer(); }
	void __cdecl format(AsciiString format, ...);
	const char *str() const { return m_data ? m_data->data : ""; }
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/ScriptEngine.h
class ScriptEngine
{
public:
	void clearFlag(const AsciiString &name);
};

// Retail's helper name is unknown, so keep the proven this/by-value ABI local
// instead of assigning an unsupported canonical identity to its 0x00344E10 body.
class BFMEFlagName
{
public:
	BFMEFlagName(const AsciiString &canonical, const AsciiString &name) :
		m_canonical(canonical), m_name(name) {}
	~BFMEFlagName();
	// Nothing defines this name; its pin is the five-byte ILT ?j_000444ea@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??1BFMEFlagName@@QAE@XZ=??1?$pair@$$CBUGen_t_000dfb20_k4@@UGen_t_000dfb20_p12cd@@@_STL@@QAE@XZ")

private:
	AsciiString m_canonical;
	AsciiString m_name;
};

struct BFMEFlagMapNode
{
	void *m_treeLinks[4];
	BFMEFlagName m_key;
	bool m_value;
};

struct BFMEFlagMap
{
	BFMEFlagMapNode *m_header;
	__declspec(nothrow) BFMEFlagMapNode *find(const BFMEFlagName &name);
	// Nothing defines this name; its pin is the five-byte ILT ?j_000243cf@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?find@BFMEFlagMap@@QAEPAUBFMEFlagMapNode@@ABVBFMEFlagName@@@Z=??$_M_find@U?$pair@VAsciiString@@V1@@_STL@@@?$_Rb_tree@U?$pair@VAsciiString@@V1@@_STL@@URva0033FE60Value@@URva0033FE60KeyOfValue@@U?$less@U?$pair@VAsciiString@@V1@@_STL@@@2@V?$allocator@URva0033FE60Value@@@2@@_STL@@ABEPAU?$_Rb_tree_node@URva0033FE60Value@@@1@ABU?$pair@VAsciiString@@V1@@1@@Z")
};

class BFMEScriptEngineFlagLookup
{
public:
	bool *findFlag(AsciiString name);

private:
	AsciiString canonicalFlagName(const AsciiString &name);
	// Nothing defines this name; its pin is the five-byte ILT ?j_00036336@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?canonicalFlagName@BFMEScriptEngineFlagLookup@@AAE?AVAsciiString@@ABV2@@Z=?bfmeName@BfmeScriptEngineSlashName@@QAE?AVAsciiString@@AAV2@@Z")
	char m_flagMapPad[0x1604C];
	BFMEFlagMap m_flags;
};

bool *BFMEScriptEngineFlagLookup::findFlag(AsciiString name)
{
	AsciiString canonical = canonicalFlagName(name);
	// Extending this temporary through both returns preserves retail's one composite cleanup.
	const BFMEFlagName &key = BFMEFlagName(canonical, name);
	BFMEFlagMapNode *found = m_flags.find(key);
	if (found != m_flags.m_header)
		return &found->m_value;
	return 0;
}

void ScriptEngine::clearFlag(const AsciiString &name)
{
	for (int player = 0; player < 32; ++player) {
		AsciiString modifiedName;
		modifiedName.format("%s%d", name.str(), player);
		bool *flag = ((BFMEScriptEngineFlagLookup *)this)->findFlag(modifiedName);
		if (flag != 0)
			*flag = false;
	}
}
