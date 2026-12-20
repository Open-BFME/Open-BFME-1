int g_bfmeRingReset;
bool bfmeRingReady(void);
// Nothing defines this name; its pin is the five-byte ILT ?j_0002c82c@@YAXXZ, a matched
// gen-thunk that pin_consistency routes to the body the call was byte-matched
// against, so bind it there.
#pragma comment(linker, "/alternatename:?bfmeRingReady@@YA_NXZ=?j_0002c82c@@YAXXZ")
void bfmeRingPrepare(void);
// Nothing defines this name; its pin is the five-byte ILT ?j_0002832b@@YAXXZ, a matched
// gen-thunk that pin_consistency routes to the body the call was byte-matched
// against, so bind it there.
#pragma comment(linker, "/alternatename:?bfmeRingPrepare@@YAXXZ=?j_0002832b@@YAXXZ")

struct BfmeResetBlock
{
	bool m_bfmeFlag;
	int m_bfmeWord;
	BfmeResetBlock *m_bfmeNext;
	BfmeResetBlock *m_bfmePrev;
};

class BfmeRingOwnerA
{
public:
	void bfmeRelease(int value);
	// Nothing defines this name; its pin is the five-byte ILT ?j_00039d97@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeRelease@BfmeRingOwnerA@@QAEXH@Z=?j_00039d97@@YAXXZ")
	void bfmeClear(void)
	{
		if (m_bfmeCount != 0)
		{
			bfmeRelease(m_bfmeBlock->m_bfmeWord);
			m_bfmeBlock->m_bfmeNext = m_bfmeBlock;
			m_bfmeBlock->m_bfmeWord = 0;
			m_bfmeBlock->m_bfmePrev = m_bfmeBlock;
			m_bfmeCount = 0;
		}
	}

private:
	BfmeResetBlock *m_bfmeBlock;
	int m_bfmeCount;
};

struct BfmeChainNode;
class Gen_005876D0
{
public:
	void bfmeDisposeChain(BfmeChainNode *node);
};

class BfmeRingOwnerB
{
public:
	void bfmeClear(void)
	{
		if (m_bfmeCount != 0)
		{
			// Both reset paths call 0x005876D0 via ILT 0x00037353.
			reinterpret_cast<Gen_005876D0 *>(this)->bfmeDisposeChain(
				reinterpret_cast<BfmeChainNode *>(m_bfmeBlock->m_bfmeWord));
			m_bfmeBlock->m_bfmeNext = m_bfmeBlock;
			m_bfmeBlock->m_bfmeWord = 0;
			m_bfmeBlock->m_bfmePrev = m_bfmeBlock;
			m_bfmeCount = 0;
		}
	}

private:
	BfmeResetBlock *m_bfmeBlock;
	int m_bfmeCount;
};

class Gen_00587C50
{
public:
	void bfmeReset(void);

private:
	char m_bfme00[0x18];
	BfmeRingOwnerA m_bfmeFirst;
	int m_bfme20;
	BfmeRingOwnerB m_bfmeSecond;
};

// ?bfmeReset@Gen_00587C50@@QAEXXZ
void Gen_00587C50::bfmeReset(void)
{
	g_bfmeRingReset = 0;
	m_bfmeFirst.bfmeClear();
	m_bfmeSecond.bfmeClear();
}

class Gen_00587BB0
{
public:
	void bfmeReset(void);

private:
	char m_bfme00[8];
	int m_bfme08;
	char m_bfme0C;
	char m_bfme0D;
	char m_bfme0E[10];
	BfmeRingOwnerA m_bfmeFirst;
	int m_bfme20;
	BfmeRingOwnerB m_bfmeSecond;
};

// ?bfmeReset@Gen_00587BB0@@QAEXXZ
void Gen_00587BB0::bfmeReset(void)
{
	if (!bfmeRingReady())
		return;

	bfmeRingPrepare();
	m_bfmeFirst.bfmeClear();
	m_bfmeSecond.bfmeClear();
	m_bfme08 = 0;
	m_bfme0D = 0;
	m_bfme0C = 0;
}
