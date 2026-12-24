// ?Rva008A1E80@@YAPAXPAURva008A1E80State@@H@Z
// Retail 0x008A1E80 (483 bytes): the second callback registered at 0x008949CB,
// next to the byte count at 0x008A1DF0, for the state object constructed by
// 0x008A2CF0.  It numbers every reference the state holds and returns the one
// at `offset`, or null: two single values, both words of each slot in the ring,
// the value stack, the fixed arrays, the chain at +0x122C, and last the values
// of each record in use.  Retail exposes no name, so the address stays.
// cl: /O2 /DNDEBUG /MD /EHsc

class BfmeSlotLD
{
public:
	int m_words[5];
};

class Gen_008A0C90
{
public:
	// The body of 0x008A0C90, which Bfme5NinetySix.cpp owns.  It has to be
	// visible: retail keeps the ring's length across this call, so the compiler
	// knew that the call changes nothing.
	__declspec(noinline) BfmeSlotLD *bfmeAt(int offset) const
	{
		int index = ((m_bfmeEnd - m_bfmeBegin) + offset) % m_bfmeSlots;
		if (index >= 0)
			return m_bfmeBegin + index;
		return m_bfmeBegin + (index + m_bfmeSlots);
	}
private:
	BfmeSlotLD *m_bfmeBegin;
	BfmeSlotLD *m_bfmeEnd;
	int m_bfmeGap[1194];
	int m_bfmeSlots;
};

class BfmeItemGC;
BfmeItemGC *bfmeCheckGC(BfmeItemGC *item);

struct Rva008BD1B0Node
{
	Rva008BD1B0Node *m_next;
	char m_pad[0x54];
	Rva008BD1B0Node *m_link;
	int count() const;
};

class BfmeNodeDB;
class Gen_008BD1D0
{
public:
	BfmeNodeDB *bfmeAdvance(int count) const;
private:
	BfmeNodeDB *m_bfmeHead;
};

struct Rva008A1E80Values
{
	int m_count14;
	int m_value18;
	BfmeItemGC **m_values1c;

	// Counted from the top of the stack.
	BfmeItemGC *at(int index) const { return m_values1c[m_count14 - 1 - index]; }
};

struct Rva008A1E80Record
{
	int m_value00;
	void *m_value04;
	int m_value08;
	int m_value0c;
	int m_value10;
	Rva008A1E80Values m_values;
};

struct Rva008A1E80Block
{
	void *m_value00;
	char m_gap04[0x18];
};

struct Rva008A1E80State
{
	int m_vptr;
	char *m_begin;
	char *m_end;
	void **m_values0c;
	int m_count10;
	int m_value14;
	void *m_inline18[0x200];
	int m_count818;
	Rva008A1E80Block *m_value81c;
	char m_gap820[4];
	BfmeItemGC *m_values824[0x40];
	char m_gap924[4];
	BfmeItemGC *m_values928[0x40];
	char m_gapA28[4];
	void *m_valuesA2C[0x200];
	void *m_node122C;
	Rva008A1E80Record *m_records1230;
	int m_count1234;
	char m_gap1238[0x34];
	void *m_value126C;
	char m_gap1270[0x2c];
	void *m_value129C;
	int m_count12A0;
	int m_count12A4;
	char m_gap12A8[8];
	int m_count12B0;

	// Number of slots in the ring, which may wrap past its end.
	__forceinline int slotCount() const
	{
		int count = (BfmeSlotLD *)m_end - (BfmeSlotLD *)m_begin;
		return count >= 0 ? count : m_count12B0 + count;
	}
};

void *__cdecl Rva008A1E80(Rva008A1E80State *state, int offset)
{
	if (offset == 0)
		return state->m_value126C;
	if (offset == 1)
		return state->m_value129C;

	int index = offset - 2;
	if (index < 2 * state->slotCount())
	{
		BfmeSlotLD *slot = ((Gen_008A0C90 *)state)->bfmeAt(index / 2);
		if (slot->m_words[0] == 0)
			return (index & 1) ? (void *)slot->m_words[4] : 0;
		if (slot->m_words[0] == 1)
		{
			if ((index & 1) != 0)
				return (void *)slot->m_words[2];
			return bfmeCheckGC((BfmeItemGC *)slot->m_words[3]);
		}
	}
	index = index - 2 * state->slotCount();
	if (index < state->m_count10)
		return state->m_values0c[index];
	index -= state->m_count10;
	if (index < 0x200)
		return state->m_inline18[index];
	index -= 0x200;
	if (index < state->m_count818)
		return state->m_value81c[index].m_value00;
	index -= state->m_count818;
	if (index < 0x40)
		return bfmeCheckGC(state->m_values824[index]);
	index -= 0x40;
	if (index < 0x40)
		return bfmeCheckGC(state->m_values928[index]);
	index -= 0x40;
	if (index < 0x200)
		return state->m_valuesA2C[index];
	index -= 0x200;
	if (index < ((Rva008BD1B0Node *)state->m_node122C)->count())
		return ((Gen_008BD1D0 *)state->m_node122C)->bfmeAdvance(index);
	index -= ((Rva008BD1B0Node *)state->m_node122C)->count();

	int recordsRemaining = state->m_count1234;
	for (int i = 0; i < state->m_count12A4; ++i)
	{
		Rva008A1E80Record *record = &state->m_records1230[i];
		if (record->m_value00 == 0)
			continue;
		if (index == 0)
			return state->m_records1230[i].m_value04;
		--index;
		if (index < record->m_values.m_count14)
			return bfmeCheckGC(state->m_records1230[i].m_values.at(index));
		index -= record->m_values.m_count14;
		if (--recordsRemaining == 0)
			return 0;
	}
	return 0;
}
