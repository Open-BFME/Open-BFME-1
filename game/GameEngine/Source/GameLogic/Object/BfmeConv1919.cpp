class BfmeHostBU;


class BfmeThingBU
{
public:
	void bfmeStopBU(int mode);
	// Nothing defines this name; its pin is the five-byte ILT ?j_00008337@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeStopBU@BfmeThingBU@@QAEXH@Z=?j_00008337@@YAXXZ")
};

class Radar
{
public:
	void bfmeRemoveBU(BfmeHostBU *o);
	// Nothing defines this name; its pin is the five-byte ILT ?j_000251e4@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeRemoveBU@Radar@@QAEXPAVBfmeHostBU@@@Z=?removeObject@Radar@@QAEXPAVObject@@@Z")
};

extern Radar *TheRadar;

class BfmePathBU
{
public:
	void bfmeDropBU(BfmeHostBU *o);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0000b81b@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeDropBU@BfmePathBU@@QAEXPAVBfmeHostBU@@@Z=?addObjectToPathfindMap@Pathfinder@@QAEXPAVObject@@@Z")
};

class AI
{
public:
	unsigned char m_bfmeHeadBU[0xc];
	BfmePathBU *m_bfmePathBU;
};

extern AI *TheAI;

class BfmeSubBU
{
public:
	void bfmeUnlinkBU(BfmeHostBU *o);
};

class Glo012F4B98Type
{
public:
	unsigned char m_bfmeHeadBU[0x2b8];
	BfmeSubBU m_bfmeSubBU;
};

class AptPalantir;
extern AptPalantir *TheAptPalantir;

class BfmeHostBU
{
public:
	virtual void bfmeSlot00BU();
	virtual void bfmeSlot01BU();
	virtual void bfmeSlot02BU();
	virtual void bfmeSlot03BU();
	virtual void bfmeSlot04BU();
	virtual void bfmeSlot05BU();
	virtual void bfmeSlot06BU();
	virtual void bfmeSlot07BU();
	virtual void bfmeSlot08BU();
	virtual void bfmeSlot09BU();
	virtual BfmeThingBU *bfmeGetBU();

	void bfmeDieBU();
	void bfmeCleanBU();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0002ae5f@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeCleanBU@BfmeHostBU@@QAEXXZ=?j_0002ae5f@@YAXXZ")
	void bfmeFinishBU();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001d2c8@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeFinishBU@BfmeHostBU@@QAEXXZ=?j_0001d2c8@@YAXXZ")
	void bfmeNotifyBU(int what);
	// Nothing defines this name; its pin is the five-byte ILT ?j_00031f7a@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeNotifyBU@BfmeHostBU@@QAEXH@Z=?j_00031f7a@@YAXXZ")

	unsigned char m_bfmeHeadBU[0x90];
	int m_bfmeFlagsBU;
};

void BfmeHostBU::bfmeDieBU()
{
	if ((m_bfmeFlagsBU & 0x40000) != 0)
	{
		BfmeThingBU *t = bfmeGetBU();

		if (t != 0)
			t->bfmeStopBU(0);

		TheRadar->bfmeRemoveBU(this);
		TheAI->m_bfmePathBU->bfmeDropBU(this);

		if (TheAptPalantir != 0)
			reinterpret_cast<Glo012F4B98Type *>(TheAptPalantir)->m_bfmeSubBU.bfmeUnlinkBU(this);

		bfmeCleanBU();
		bfmeFinishBU();
		bfmeNotifyBU(0x32);
	}
}
