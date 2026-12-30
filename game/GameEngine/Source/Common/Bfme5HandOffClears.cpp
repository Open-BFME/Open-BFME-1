// Hand off each element through the singleton. The call can change both
// the singleton and the span, so read them again on each pass.

extern "C" __declspec(dllimport) void * __cdecl memmove(void *destination, const void *source, unsigned int bytes);

class BfmeElemY;

class AudioManager
{
public:
	virtual ~AudioManager(void);				// slot +0x00
	virtual void bfmeSlot04(void);
	virtual void bfmeSlot08(void);
	virtual void bfmeSlot0C(void);
	virtual void bfmeSlot10(void);
	virtual void bfmeSlot14(void);
	virtual void bfmeSlot18(void);
	virtual void bfmeSlot1C(void);
	virtual void bfmeSlot20(void);
	virtual void bfmeSlot24(void);
	virtual void bfmeSlot28(void);
	virtual void bfmeSlot2C(void);
	virtual void bfmeSlot30(void);
	virtual void bfmeSlot34(void);
	virtual void bfmeSlot38(void);
	virtual void bfmeSlot3C(void);
	virtual void bfmeSlot40(void);
	virtual void bfmeSlot44(void);
	virtual void bfmeSlot48(void);
	virtual void bfmeHandOff(BfmeElemY *element);		// slot +0x4C
};

extern AudioManager *TheAudio;					// retail 0x012ED668

inline BfmeElemY **bfmeCopyElems(BfmeElemY **destination, BfmeElemY **first, BfmeElemY **last)
{
	if (first == last)
		return destination;

	int bytes = (char *)last - (char *)first;

	return (BfmeElemY **)((char *)memmove(destination, first, bytes) + bytes);
}

class BfmeVecY
{
public:
	unsigned int bfmeSize(void) const
	{
		return (unsigned int)(m_bfmeFinish - m_bfmeStart);
	}

	BfmeElemY *bfmeAt(unsigned int index) const
	{
		return m_bfmeStart[index];
	}

	void bfmeErase(BfmeElemY **first, BfmeElemY **last)
	{
		m_bfmeFinish = bfmeCopyElems(first, last, m_bfmeFinish);
	}

	void bfmeClear(void)
	{
		bfmeErase(m_bfmeStart, m_bfmeFinish);
	}

	BfmeElemY **m_bfmeStart;				// +0x00
	BfmeElemY **m_bfmeFinish;				// +0x04
	BfmeElemY **m_bfmeEnd;					// +0x08
};

class Gen_00613CC0
{
public:
	void bfmeClear(void);

private:
	int m_bfmeHead[166];					// +0x000
	BfmeVecY m_bfmeVector;					// +0x298
};

// ?bfmeClear@Gen_00613CC0@@QAEXXZ
void Gen_00613CC0::bfmeClear(void)
{
	for (unsigned int index = 0; index < m_bfmeVector.bfmeSize(); ++index)
		TheAudio->bfmeHandOff(m_bfmeVector.bfmeAt(index));

	m_bfmeVector.bfmeClear();
}
