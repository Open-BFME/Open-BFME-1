struct BfmeEntryFQ
{
	unsigned char m_bfmeHeadFQ[0xe];
	short m_bfmeShortFQ;
	struct BfmeNodeFQ *m_bfmeNodesFQ;
};

struct BfmeNodeFQ
{
	BfmeNodeFQ *m_bfmeNextFQ;
};

class AsciiString;

class BfmeTableFQ;

extern "C" void __identifier("?release@Rva00359530StringRecordTable@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?rva0035C620@Rva00359530StringRecordTable@@QAEHPAVAsciiString@@@Z")() throw(...);
class Rva0035D2B0StringRecordTable
{
	friend class BfmeTableFQ;

	__forceinline int findOrCreateIndex(AsciiString *name)
	{
		union { void (*symbol)(); int (Rva0035D2B0StringRecordTable::*member)(AsciiString *); } call;
		call.symbol = &__identifier("?rva0035C620@Rva00359530StringRecordTable@@QAEHPAVAsciiString@@@Z");
		return (this->*call.member)(name);
	}

public:
	__forceinline void release(int index)
	{
		union { void (*symbol)(); void (Rva0035D2B0StringRecordTable::*member)(int); } call;
		call.symbol = &__identifier("?release@Rva00359530StringRecordTable@@QAEXH@Z");
		(this->*call.member)(index);
	}
};
// Nothing defines this name; its pin is the five-byte ILT ?j_0003e85b@@YAXXZ
// (game/gen_small/thunks_030.cpp, matched gen-thunk, target 0x00759530), so bind it there.
// Nothing defines this name either; its pin is the five-byte ILT ?j_0004599e@@YAXXZ
// (game/gen_small/thunks_033.cpp, matched gen-thunk, target 0x0075c620).
// ?bfmeAdvanceFR@BfmeTableFR@@QAEHHH@Z is pinned at 0x0000A817 (symbols.csv), the 5-byte ILT that game/gen_small/gthunks_010.cpp already defines as ?j_0000a817@@YAXXZ (matched gen-thunk, route 0x0035CDF0 = 85 B ?bfmeMoveXQ@BfmeOwnerXQ@@QAEHHPAX@Z); nothing defines the name. Bind the call there.
#pragma comment(linker, "/alternatename:?bfmeAdvanceFR@BfmeTableFR@@QAEHHH@Z=?j_0000a817@@YAXXZ")

class BfmeTableFQ
{
public:
	int bfmeAdvanceFQ(int index, AsciiString *name);

	unsigned char m_bfmeDataFQ[0x0c];
	BfmeEntryFQ *m_bfmeEntriesFQ;
};

int BfmeTableFQ::bfmeAdvanceFQ(int index, AsciiString *name)
{
	int next = reinterpret_cast<Rva0035D2B0StringRecordTable *>(this)->
		findOrCreateIndex(name);
	if (next == -1)
		return index;

	BfmeNodeFQ *node;
	{
		BfmeEntryFQ *entries = m_bfmeEntriesFQ;
		BfmeEntryFQ *source = &entries[index];
		node = source->m_bfmeNodesFQ;
		source->m_bfmeNodesFQ = node->m_bfmeNextFQ;
	}
	{
		BfmeEntryFQ *entries = m_bfmeEntriesFQ;
		BfmeEntryFQ *destination = &entries[next];
		node->m_bfmeNextFQ = destination->m_bfmeNodesFQ;
		destination->m_bfmeNodesFQ = node;
	}
	reinterpret_cast<Rva0035D2B0StringRecordTable *>(this)->release(index);
	return next;
}

class BfmeStateFQ
{
public:
	unsigned char m_bfmeHeadFQ[4];
	int m_bfmeIndexFQ;
	int m_bfmeValueFQ;
};

class BfmeThingFQ
{
public:
	void bfmeStepFQ(BfmeStateFQ *state, int arg);

	unsigned char m_bfmeHeadFQ[0x2c];
	BfmeTableFQ m_bfmeTableFQ;
};

void BfmeThingFQ::bfmeStepFQ(BfmeStateFQ *state, int arg)
{
	int current = state->m_bfmeIndexFQ;
	int index = m_bfmeTableFQ.bfmeAdvanceFQ(current, reinterpret_cast<AsciiString *>(arg));
	state->m_bfmeIndexFQ = index;
	state->m_bfmeValueFQ = m_bfmeTableFQ.m_bfmeEntriesFQ[index].m_bfmeShortFQ;
}

class BfmeTableFR
{
public:
	int bfmeAdvanceFR(int index, int arg);

	unsigned char m_bfmeDataFR[0x0c];
	BfmeEntryFQ *m_bfmeEntriesFR;
};

class BfmeThingFR
{
public:
	void bfmeStepFR(BfmeStateFQ *state, int arg);

	unsigned char m_bfmeHeadFR[0xc];
	BfmeTableFR m_bfmeTableFR;
};

void BfmeThingFR::bfmeStepFR(BfmeStateFQ *state, int arg)
{
	int current = state->m_bfmeIndexFQ;
	int index = m_bfmeTableFR.bfmeAdvanceFR(current, arg);
	state->m_bfmeIndexFQ = index;
	state->m_bfmeValueFQ = m_bfmeTableFR.m_bfmeEntriesFR[index].m_bfmeShortFQ;
}
