// A newcomer marked when it is not already known.

struct BfmePairIA
{
	unsigned char m_bfmeFirst;		// 0x0
	unsigned char m_bfmeSecond;		// 0x1
};


class BfmeItemIA
{
public:
	virtual void bfmeSpare000IA(void) = 0;
	virtual void bfmeSpare001IA(void) = 0;
	virtual void bfmeSpare002IA(void) = 0;
	virtual void bfmeSpare003IA(void) = 0;
	virtual unsigned char bfmeIsIA(void) = 0;
	virtual void bfmeSpare005IA(void) = 0;
	virtual void bfmeSpare006IA(void) = 0;
	virtual void bfmeSpare007IA(void) = 0;
	virtual void bfmeSpare008IA(void) = 0;
	virtual void bfmeSpare009IA(void) = 0;
	virtual void bfmeMarkIA(BfmePairIA *both) = 0;
};

class BfmeThingIA
{
public:
	void bfmeTakeIA(BfmeItemIA *item);
};

void BfmeThingIA::bfmeTakeIA(BfmeItemIA *item)
{
	if (item->bfmeIsIA() == 0)
	{
		BfmePairIA both;

		both.m_bfmeFirst = 1;
		both.m_bfmeSecond = 1;

		item->bfmeMarkIA(&both);
	}
}
