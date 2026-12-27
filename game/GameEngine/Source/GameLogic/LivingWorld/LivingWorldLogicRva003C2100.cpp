// ?rva003C2100@LivingWorldLogic@@QAEXPAVLivingWorldRegion@@@Z
// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Include
// stlport
// Retail 0x003C2100: for every army name of a region (+0xD4), strips the AutoSummon marker, looks the
// army up, picks a place for it and hands it to the game logic.
// Reached through ILT 0x00035FF3 from the region selection:
// Retail 0x003C3850: selects a LivingWorldLogic region (+0x28 manager, +0x30 name, +0x84 objective vector).
// The method name is not recoverable, so it keeps the body address.
#include <vector>
#include "Lib/Coord2D.h"
#include "ascii_string.h"

class Rva003C0110Owner
{
public:
	struct Rva003C0110ElementResult;
	Rva003C0110ElementResult *findByName(StringBase<char> *key);
};

class Gen003BD8D0Built;

class Gen003BD7D0Node
{
public:
	Gen003BD8D0Built *build();
	AsciiString rva003a4390();
};

// The count is taken from the raw pointers; the elements go through the vector.
struct ArmyNameVector
{
	AsciiString *m_begin;
	AsciiString *m_finish;
	AsciiString *m_endOfStorage;
};

struct Rva003C3850IntRange
{
	int *m_begin;
	int *m_finish;

	unsigned int size() const
	{
		return (unsigned int)(m_finish - m_begin);
	}
};

class LivingWorldRegion
{
	public:
	char m_unmodelled00[4];
	AsciiString m_name;
	char m_unmodelled08[0x4c];
	Rva003C3850IntRange m_firstRange;
	char m_unmodelled5c[4];
	Rva003C3850IntRange m_secondRange;
	char m_unmodelled68[0x6c];
	_STL::vector<AsciiString> m_armyNames;

	unsigned int missionObjectiveCount() const
	{
		return m_firstRange.size() + m_secondRange.size();
	}

};

class GameLogic
{
public:
	void rva003838A0(const AsciiString &name, int index, const Coord2D *position, bool autoSummon);
};

extern "C" GameLogic *__identifier("?TheGameLogic@@3PAVGameLogic@@A");
#define TheBfmeGameLogic __identifier("?TheGameLogic@@3PAVGameLogic@@A")

struct Rva003BFB80String;

class Rva003BFB80Owner
{
public:
	bool rva003BFB80(Rva003BFB80String *name, Rva003BFB80String *filtered);
};

class LivingWorldLogic
{
public:
	int select(void *region, void *built, Coord2D *position);
	void rva003C2100(LivingWorldRegion *region);
};

void LivingWorldLogic::rva003C2100(LivingWorldRegion *region)
{
	LivingWorldLogic *self = this;
	for (unsigned int i = 0; i < (unsigned int)(((const ArmyNameVector &)region->m_armyNames).m_finish - ((const ArmyNameVector &)region->m_armyNames).m_begin); ++i)
	{
		AsciiString filtered;
		bool autoSummon = ((Rva003BFB80Owner *)self)->rva003BFB80(
			(Rva003BFB80String *)(region->m_armyNames.begin() + i), (Rva003BFB80String *)&filtered);
		Gen003BD7D0Node *army = (Gen003BD7D0Node *)(autoSummon
			? ((Rva003C0110Owner *)self)->findByName((StringBase<char> *)&filtered)
			: ((Rva003C0110Owner *)self)->findByName((StringBase<char> *)&region->m_armyNames[i]));
		if (army != 0)
		{
			Coord2D position;
			int index;
			if ((index = self->select(region, army->build(), &position)) != -1)
				TheBfmeGameLogic->rva003838A0(army->rva003a4390(), index, &position, autoSummon);
		}
	}
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?rva003838A0@GameLogic@@QAEXABVAsciiString@@HPBUCoord2D@@_N@Z=?invoke@Rva003838A0@@QAEXXZ")
#pragma comment(linker, "/alternatename:?rva003a4390@Gen003BD7D0Node@@QAE?AVAsciiString@@XZ=?j_0004958a@@YAXXZ")
