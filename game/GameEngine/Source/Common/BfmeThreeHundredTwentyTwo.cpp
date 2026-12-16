class BfmeSlotRT
{
public:
	void bfmeUseRT();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0003a427@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeUseRT@BfmeSlotRT@@QAEXXZ=?j_0003a427@@YAXXZ")
};

class BfmeMapRT
{
public:
	void *bfmeFindRT(void *key);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0000c7fc@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeFindRT@BfmeMapRT@@QAEPAXPAX@Z=?j_0000c7fc@@YAXXZ")
	BfmeSlotRT *bfmeAtRT(void *key, void *what);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0002d74a@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeAtRT@BfmeMapRT@@QAEPAVBfmeSlotRT@@PAX0@Z=?j_0002d74a@@YAXXZ")
	void *m_bfmeEnd;
};

class BfmeThingRT
{
public:
	void bfmeSetRT(void *key, void *what);
	unsigned char m_bfmeHead[0x20];
	BfmeMapRT m_bfmeMap;
};

void BfmeThingRT::bfmeSetRT(void *key, void *what)
{
	if (m_bfmeMap.bfmeFindRT(key) != m_bfmeMap.m_bfmeEnd)
		m_bfmeMap.bfmeAtRT(key, what)->bfmeUseRT();
}
