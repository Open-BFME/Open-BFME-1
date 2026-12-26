// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// Open-BFME5: retail OrCondition chunky parser in C++.

#include "ascii_string.h"

// Retail vtable 0x00CE84D8 (targets/game/reverse/dir32_addresses.csv,
// 0x010E84D8): ??_7OrCondition@@6B@. The declaration carries no C++ name:
// __identifier spells the retail symbol exactly, so the store below
// references the defining name.
extern "C" const void *__identifier("??_7OrCondition@@6B@")[];

struct DataChunkInfo;
class DataChunkInput;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Scripts.h
class OrCondition
{
public:
	static bool __cdecl ParseOrConditionDataChunk(DataChunkInput &, DataChunkInfo *, void *);
	__forceinline OrCondition()
	{
		m_vtable = (unsigned int)__identifier("??_7OrCondition@@6B@");
		m_nextOr = 0;
		m_firstAnd = 0;
	}
private:
	unsigned int m_vtable;
public:
	OrCondition *m_nextOr;
private:
	void *m_firstAnd;
};

struct DataChunkInfo { AsciiString label; };
class DataChunkInput;
class UserParser;
typedef bool (__cdecl *ChunkParser)(DataChunkInput &, DataChunkInfo *, void *);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/DataChunk.h
class DataChunkInput
{
public:
	UserParser *registerParser(const AsciiString &name, const AsciiString &parent, ChunkParser parser, void *user_data);
	bool parse(void *instance);
};

class ScriptLayout
{
public:
	unsigned char m_prefix[0x1c];
	OrCondition *m_or_condition;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Scripts.h
class Condition
{
public:
	static bool __cdecl ParseConditionDataChunk(DataChunkInput &, DataChunkInfo *, void *);
};

bool __cdecl OrCondition::ParseOrConditionDataChunk(DataChunkInput &file, DataChunkInfo *info, void *user_data)
{
	OrCondition *condition = new OrCondition;
	ScriptLayout *script = (ScriptLayout *)user_data;
	OrCondition *last = script->m_or_condition;
	while (last && last->m_nextOr)
		last = last->m_nextOr;
	if (last)
		last->m_nextOr = condition;
	else
		script->m_or_condition = condition;
	{
		AsciiString name("Condition");
		file.registerParser(name, info->label, Condition::ParseConditionDataChunk, 0);
	}
	return file.parse(condition);
}
