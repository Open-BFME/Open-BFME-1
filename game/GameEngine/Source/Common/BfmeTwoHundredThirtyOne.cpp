class BfmeItemLO
{
public:
	virtual void bfmeSpare000LO(void) = 0;
	virtual unsigned char bfmeWantLO(void *one, void *two) = 0;
	virtual void bfmeSpare002LO(void) = 0;
	virtual void bfmeSpare003LO(void) = 0;
	virtual void bfmeSpare004LO(void) = 0;
	virtual void bfmeDoLO(void *one, void *two) = 0;
	virtual void bfmeSpare006LO(void) = 0;
	virtual unsigned char bfmeAskLO(void) = 0;
};

struct BfmeLinkLO
{
	BfmeLinkLO *m_bfmeNext;			// 0x0
	unsigned char m_bfmeGap[4];		// 0x4
	BfmeItemLO *m_bfmeItem;			// 0x8
};

class BfmeThingLO
{
	friend void *forceBfmeThingLOTellLO();
public:
	void bfmeTellLO(void *one, void *two, void *three, void *four);

private:
	unsigned char m_bfmeHead[0x538];	// 0x000
	BfmeLinkLO *m_bfmeRing;			// 0x538
};

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in WeaponRva001E9FD0PrivateFire.cpp.
inline __declspec(noinline) void BfmeThingLO::bfmeTellLO(void *one, void *two, void *three, void *four)
{
	if (two == 0)
		return;

	if (three == 0)
		return;

	BfmeLinkLO *ring = m_bfmeRing;

	for (BfmeLinkLO *at = ring->m_bfmeNext; at != m_bfmeRing; at = at->m_bfmeNext)
	{
		BfmeItemLO *item = at->m_bfmeItem;

		if (item->bfmeAskLO() != 0)
		{
			if (item->bfmeWantLO(one, three) != 0)
				item->bfmeDoLO(one, three);
		}
	}
}

// ?forceBfmeThingLOTellLO@@YAPAXXZ absent-from-retail
void *forceBfmeThingLOTellLO()
{
	void (BfmeThingLO::*function)(void *, void *, void *, void *) = &BfmeThingLO::bfmeTellLO;
	return *(void **)&function;
}
