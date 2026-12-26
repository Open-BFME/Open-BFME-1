// cl: /DNDEBUG /MD /EHsc /O2 /Ob2
//
// Open-BFME5: the vector deleting destructor at retail 0x00892CD0, 111 bytes.
// The element destructor is inline, so the scalar branch expands it while the
// array branch still needs the out-of-line copy for the iterator.

class Rva00894D90Accessor
{
public:
	static unsigned int decrement(unsigned int *value);	// retail 0x00894D90
};

void bfmeDropA(void *block);

// Retail 0x01337830 is matched as TheBfmeFree; 0x0133782C is matched as g_bfmeFreeDWF.
extern void (*TheBfmeFree)(void *block, unsigned int size);
extern void (*g_bfmeFreeDWF)(void *block);

class BfmeElemBW
{
public:
	~BfmeElemBW(void)
	{
		if (m_bfmeBlockBW != 0 &&
			Rva00894D90Accessor::decrement((unsigned int *)m_bfmeBlockBW) == 0)
			bfmeDropA(m_bfmeBlockBW);
	}

	static void operator delete(void *block, unsigned int size)
	{
		TheBfmeFree(block, size);
	}

	static void operator delete[](void *block)
	{
		g_bfmeFreeDWF(block);
	}

	void *m_bfmeBlockBW;
};

void bfmeDeleteArrayBW(BfmeElemBW *items)
{
	delete[] items;
}
