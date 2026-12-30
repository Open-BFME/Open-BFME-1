// Errands (StopSpecialPower::doSpecialPower moved to its own TU): one charge swapped for another, a part asking its whole first
// and then telling it, a maker set going, and a count let go of.

class BfmeItemGH
{
public:
	virtual void bfmeAddGH(void) = 0;
	virtual void bfmeDropGH(void) = 0;
};

class BfmeThingGH
{
public:
	void bfmeSetGH(BfmeItemGH *item);

private:
	unsigned char m_bfmeHead[0x18];		// 0x00
	BfmeItemGH *m_bfmeItem;			// 0x18
};

void BfmeThingGH::bfmeSetGH(BfmeItemGH *item)
{
	BfmeItemGH *old = m_bfmeItem;

	if (old != 0)
		old->bfmeDropGH();

	m_bfmeItem = item;

	if (item != 0)
		item->bfmeAddGH();
}

class BfmeHostGI
{
public:
	virtual void bfmeSpare000GI(void) = 0;
	virtual void bfmeSpare001GI(void) = 0;
	virtual void bfmeSpare002GI(void) = 0;
	virtual void bfmeDoGI(void *what) = 0;
	virtual unsigned char bfmeAskGI(void *what) = 0;
};

class BfmeSubGI
{
public:
	void bfmeGoGI(void *what, int spare, int more);

	unsigned char m_bfmeHead[4];		// 0x0
};

void BfmeSubGI::bfmeGoGI(void *what, int spare, int more)
{
	BfmeHostGI *host = (BfmeHostGI *)((char *)this - 4);

	if (host->bfmeAskGI(what) != 0)
		host->bfmeDoGI(what);
}

class BfmeCountedGL
{
public:
	virtual void bfmeDoGL(int how) = 0;

	int m_bfmeCount;			// 0x4
};

class BfmeThingGL
{
public:
	void bfmeReleaseGL(void);

private:
	BfmeCountedGL *m_bfmeHeld;		// 0x0
};

void BfmeThingGL::bfmeReleaseGL(void)
{
	BfmeCountedGL *held = m_bfmeHeld;

	if (held == 0)
		return;

	int left = --held->m_bfmeCount;

	if (left <= 0)
		held->bfmeDoGL(1);

	m_bfmeHeld = 0;
}
