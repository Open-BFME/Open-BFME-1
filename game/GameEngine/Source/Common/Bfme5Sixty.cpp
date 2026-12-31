class BfmeItemEG
{
public:
	int m_bfmeHead[4];					// +0x00
	int m_bfmeValue;					// +0x10
};

class Gen_008C4200
{
public:
	int bfmeValue(void) const;

private:
	int m_bfmeHead;						// +0x00
	unsigned int m_bfmeBits;				// +0x04
	int m_bfmeGap[18];					// +0x08
	BfmeItemEG *m_bfmeItem;					// +0x50
};

// ?bfmeValue@Gen_008C4200@@QBEHXZ
int Gen_008C4200::bfmeValue(void) const
{
	unsigned int bits = m_bfmeBits;

	if ((bits & 0x3F) == 0x13)
	{
		unsigned char flag = (unsigned char)(bits >> 15);

		flag = ~flag;

		if ((flag & 1) == 0)
			return 0;
	}

	BfmeItemEG *item = m_bfmeItem;

	if (item != 0 && item != (BfmeItemEG *)0xBAADF00D)
		return item->m_bfmeValue;

	return 0;
}

class BfmeSlotEG
{
public:
	int m_bfmeHead[8];					// +0x00
	bool m_bfmeArmed;					// +0x20
};

class BfmeVecEG
{
public:
	int bfmeSize(void) const
	{
		return m_bfmeFinish - m_bfmeStart;
	}

	BfmeSlotEG *bfmeAt(int index) const
	{
		return m_bfmeStart[index];
	}

	BfmeSlotEG **m_bfmeStart;				// +0x00
	BfmeSlotEG **m_bfmeFinish;				// +0x04
};

class Gen_006ED570
{
public:
	void bfmeClearAll(void);

private:
	int m_bfmeHead[5];					// +0x00
	BfmeVecEG m_bfmeVector;					// +0x14
};

// The bound comes from the accessor each pass, so the size is recomputed
// inside the walk.
// ?bfmeClearAll@Gen_006ED570@@QAEXXZ
void Gen_006ED570::bfmeClearAll(void)
{
	for (int index = 0; index < m_bfmeVector.bfmeSize(); ++index)
		m_bfmeVector.bfmeAt(index)->m_bfmeArmed = false;
}
