// stlport
// cl: /O2 /Ob2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// Retail 0x002E9AA0 (686 bytes, ret 4): the ObjectStatusEvent entry of the
// Lua script engine's Events XML reader.  The matched dispatcher 0x002EA5D0
// (LuaScriptEngineParseTokenEvents.cpp) calls it for the "ObjectStatusEvent"
// tag.  It is the object-status twin of the ModelConditionEvent reader
// 0x002E9680 (LuaScriptEngineParseModelConditionEvent.cpp): it reads the
// element's "Name" attribute, requires a "Conditions" child whose text is
// parsed twice into 86-bit object-status sets through the matched
// DeathStatusFlags::parse (required, and an excluded set built as flip /
// parse / flip), and appends a 0x1C-byte {name key, required, excluded}
// record to the vector at +0xA4 unless an identical record is already there.
// The try / catch shape is the
// sibling's, without its INIException log.
//
// The record is the element of the vector instantiation whose reallocating
// insert is matched at 0x002E7C50 (reached here through ILT 0x00032272), so
// it carries that body's address-derived element name.

#define _STLP_NO_EXCEPTIONS 1
#include <vector>
#include <string.h>
#pragma intrinsic(strcmp, strlen, memcpy, memset)

typedef int Int;
extern "C" __declspec(dllimport) int __cdecl _strcmpi(const char *left, const char *right);
typedef bool Bool;

#include "ascii_string.h"

// Zero Hour INI.h: the exception carries its failure message first.
class INIException
{
public:
	INIException(Int code, const char *message, ...);
	INIException(const INIException &other);
	~INIException();

private:
	Int m_code;
	const char *m_message;
};

class INI
{
public:
	static Int scanIndexList(const char *token, const char *const *names);
};

// The XML reader the dispatcher already drives (count/finish at 0x0035EF50 /
// 0x0035EE70; attribute name/value getters 0x0035EF60 / 0x0035EF90).
class XmlNameSlotList
{
public:
	Int count();
	Int rva0035EE70();
};

class BfmeLexEAN
{
public:
	char *getTailEAN();
};

class Rva0035EF60
{
public:
	void *get(Int index);
};

class Rva0035EF90
{
public:
	void *get(Int index);
};


// 0x002DF780 (`m_name = 0; return this`) and 0x002DFA00
// (`m_name = TheNameKeyGenerator->nameToKey(text)`), the record's constructor
// and name setter, under their ledger names.
class Gen_002df780
{
public:
	void *m();
};

class BfmeThingBLC
{
public:
	void bfmeGoBLC(void *what);
};

// The 86-bit object-status set: DeathStatusFlags (parse at 0x00209310,
// DeathStatusFlags_parse.cpp) with STLport bitset<86>'s bodies: memset reset,
// word-wise flip, then _Sanitize<22> on the top word.
class DeathStatusFlags
{
public:
	DeathStatusFlags() { memset(m_words, 0, sizeof(m_words)); }
	void parse(AsciiString description);
	void doFlip()
	{
		for (unsigned int i = 0; i < 3; ++i)
			m_words[i] = ~m_words[i];
	}
	static void sanitize(unsigned long &top) { top &= ~((~0UL) << 22); }
	__forceinline void flip()
	{
		doFlip();
		sanitize(m_words[2]);
	}

	unsigned long m_words[3];
};

// The 0x1C-byte object-status event record.
class Rva002E7C50Element
{
public:
	Int m_nameKey;
	unsigned long m_required[3];
	unsigned long m_excluded[3];
};

static inline Bool sameStatus002E9AA0(const unsigned long *left, const unsigned long *right)
{
	for (unsigned int i = 0; i < 3; ++i)
	{
		if (left[i] != right[i])
			return false;
	}
	return true;
}

// The two real parse bodies stand here, as matched at 0x00209310
// (DeathStatusFlags_parse.cpp) and 0x00204770 (BitFlagsParseToken.cpp). Retail
// keeps the flipped top word of the excluded set in a register across the later
// calls, which the compiler only does when it can see that neither body keeps
// the address of the set.
template <int NUMBITS> class BitFlags
{
public:
	static const char **getBitNames() { return s_bitNameList; }

private:
	static const char *s_bitNameList[];
};

class Rva00204770BitFlagsParser
{
public:
	Bool parseToken(const char *token, Bool *foundNormal, Bool *foundAddOrSub);

private:
	void clear() { memset(m_words, 0, sizeof(m_words)); }
	void setBit(unsigned int bit) { m_words[bit / 32] |= 1UL << (bit % 32); }
	void resetBit(unsigned int bit) { m_words[bit / 32] &= ~(1UL << (bit % 32)); }

	unsigned long m_words[3];
};

#define MIX_MESSAGE "you may not mix normal and +- ops in bitstring lists"

inline __declspec(noinline) Bool Rva00204770BitFlagsParser::parseToken(const char *token,
	Bool *foundNormal, Bool *foundAddOrSub)
{
	if (_strcmpi(token, "NONE") == 0)
	{
		if (*foundNormal || *foundAddOrSub)
			throw INIException(2, MIX_MESSAGE);
		clear();
		return false;
	}
	if (token[0] == '+')
	{
		if (*foundNormal)
			throw INIException(2, MIX_MESSAGE);
		setBit(INI::scanIndexList(token + 1, BitFlags<86>::getBitNames()));
		*foundAddOrSub = true;
	}
	else if (token[0] == '-')
	{
		if (*foundNormal)
			throw INIException(2, MIX_MESSAGE);
		resetBit(INI::scanIndexList(token + 1, BitFlags<86>::getBitNames()));
		*foundAddOrSub = true;
	}
	else
	{
		if (*foundAddOrSub)
			throw INIException(2, MIX_MESSAGE);
		if (!*foundNormal)
			clear();
		setBit(INI::scanIndexList(token, BitFlags<86>::getBitNames()));
		*foundNormal = true;
	}
	return true;
}

inline __declspec(noinline) void DeathStatusFlags::parse(AsciiString description)
{
	Bool foundNormal = false;
	Bool foundAddOrSub = false;
	AsciiString token;

	while (description.StringBase<char>::nextToken(&token, 0))
	{
		if (!reinterpret_cast<Rva00204770BitFlagsParser *>(this)->parseToken(
			token.str(), &foundNormal, &foundAddOrSub))
			break;
	}
}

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
};

class __declspec(novtable) LuaScriptEngine : public SubsystemInterface
{
public:
	void rva002E9AA0ParseObjectStatusEvent(BfmeLexEAN *parser);

private:
	char m_beforeFunctionFields[0xA4 - 0x08];
	_STL::vector<Rva002E7C50Element> m_objectStatusEventsA4;
};

// ?rva002E9AA0ParseObjectStatusEvent@LuaScriptEngine@@QAEXPAVBfmeLexEAN@@@Z
void LuaScriptEngine::rva002E9AA0ParseObjectStatusEvent(BfmeLexEAN *parser)
{

	AsciiString name;

	for (Int i = 0; i < ((XmlNameSlotList *)parser)->count(); ++i)
	{
		Int nameCompare = strcmp((const char *)((Rva0035EF60 *)parser)->get(i), "Name");
		if (nameCompare == 0)
		{
			const char *value = (const char *)((Rva0035EF90 *)parser)->get(i);
			name.StringBase<char>::set(value, value != 0 ? (Int)strlen(value) : 0);
		}
	}

	if (((XmlNameSlotList *)parser)->rva0035EE70() != 1)
		return;
	Int conditionsCompare = strcmp(parser->getTailEAN(), "Conditions");
	Bool isConditions = conditionsCompare == 0;
	if (!isConditions)
		return;
	if (((XmlNameSlotList *)parser)->rva0035EE70() != 3)
		return;

	const char *text = parser->getTailEAN();
	try
	{
		AsciiString conditions(text);
		DeathStatusFlags required;
		DeathStatusFlags excluded;
		excluded.flip();
		required.parse(conditions);
		excluded.parse(conditions);
		excluded.flip();

		Rva002E7C50Element record;
		((Gen_002df780 *)&record)->m();
		memcpy(record.m_required, &required, sizeof(record.m_required));
		memcpy(record.m_excluded, &excluded, sizeof(record.m_excluded));
		((BfmeThingBLC *)&record)->bfmeGoBLC((void *)name.str());

		Bool found = false;
		for (Rva002E7C50Element *it = m_objectStatusEventsA4.begin();
			it != m_objectStatusEventsA4.end(); ++it)
		{
			if (record.m_nameKey == it->m_nameKey
				&& sameStatus002E9AA0(record.m_required, it->m_required)
				&& sameStatus002E9AA0(record.m_excluded, it->m_excluded))
			{
				found = true;
				break;
			}
		}
		if (!found)
			m_objectStatusEventsA4.push_back(record);
		else
			return;
	}
	catch (...)
	{
	}

	if (((XmlNameSlotList *)parser)->rva0035EE70() == 2)
		((XmlNameSlotList *)parser)->rva0035EE70();
}
