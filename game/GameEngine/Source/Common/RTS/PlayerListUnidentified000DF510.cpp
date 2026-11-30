// cl: /O2
//
// PlayerList method, unidentified. Retail body at RVA 0x000DF510 (107B) sits
// directly between two other real PlayerList methods (getEachPlayerFromMask
// 0x000DF4A0 and getPlayersMask 0x000DF6F0) and its `this` object matches
// PlayerList's established field layout (m_players[32] at +0x14) exactly,
// so the owning class is not in doubt even though the method's real name is.
//
// Sole caller (BfmePlayerMapState::bfmeNewMap, 0x000C7A30) passes a literal
// bool argument and feeds the int result into a `cmp eax,7/5/4/3` bucket
// cascade selecting a start-position table row, i.e. this counts something
// about the currently-eligible players.
//
// Loops i=0..31 with the same getNthPlayer bounds check used by the
// already-matched getPlayersMask.cpp (hence the redundant i<0 test that a
// plain `i<32` for-loop alone would not produce). Per non-null player it
// makes three `this`-in-ecx calls that reach already-matched Player getters,
// each encoded at retail's 5-byte `jmp rel32` ILT stub rather than at the
// body: 0x0001C503 (-> 0x000C9D40 isPlayableSide, an indirect read through
// the player's +4 pointer), 0x00012EEA (-> 0x000C9D00 isPlayerDead, the byte
// at +0x680) and 0x00020D01 (-> 0x000C9CF0 isPlayerObserver). Those two extra
// encode sites are symbols.csv route= rows: one name, body pin plus the stub
// it is called through, which is exactly the candidate list build.py tries
// per call site. Those three decide whether the player counts at all. When it
// does, and the incoming bool is true, it additionally adds two ints living at
// player+0x40 and player+0x44 into the running total; either way the count
// itself always increments. Those two ints' real field names are not
// established -- only their offsets, from the raw instruction operands.

#include "../../../Include/Common/ScalarTypes.h"

class Rva00DF510PlayerFields
{
public:
	char m_pad[0x10];
	int m_at10;
	int m_at14;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Player.h
class Player
{
public:
	bool isPlayableSide() const;
	bool isPlayerDead() const;
	bool isPlayerObserver() const;

	Rva00DF510PlayerFields *getRva00DF510Fields()
	{
		return (Rva00DF510PlayerFields *)((char *)this + 0x30);
	}
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/PlayerList.h
class PlayerList
{
public:
	int unidentified_000df510(bool includeFields);

private:
	unsigned char m_pad[0x10];
	Int m_playerCount;
	Player *m_players[32];
};

int PlayerList::unidentified_000df510(bool includeFields)
{
	int total = 0;
	for (Int i = 0; i < 32; ++i)
	{
		Player *player = i < 0 || i >= 32 ? 0 : m_players[i];
		if (!player)
			continue;
		if (!player->isPlayableSide())
			continue;
		if (player->isPlayerDead())
			continue;
		if (player->isPlayerObserver())
			continue;
		if (includeFields)
		{
			Rva00DF510PlayerFields *fields = player->getRva00DF510Fields();
			if (fields)
				total += fields->m_at10 + fields->m_at14;
		}
		++total;
	}
	return total;
}
