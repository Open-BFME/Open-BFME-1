// cl: /O2 /DNDEBUG /MD

struct BfmeIterator1285
{
	void *m_data;
	void *m_extra;
};

// The shared empty string block at 0x012D5298, defined once in
// game/GameEngine/Source/Common/Data/Rva012D5298.cpp.  Only its address is
// compared against here.
class EAStringC
{
public:
	class StringDataC;
};

extern EAStringC::StringDataC g_rva012D5298Empty;

class BfmeIteratorList1285
{
	int m_count;
	BfmeIterator1285 *m_array;

public:
	BfmeIterator1285 *bfmeNext1285(BfmeIterator1285 *cur);
};

BfmeIterator1285 *BfmeIteratorList1285::bfmeNext1285(BfmeIterator1285 *cur)
{
	BfmeIterator1285 *arr = m_array;
	if (arr == 0)
		return 0;

	BfmeIterator1285 *p = cur + 1;
	BfmeIterator1285 *end = arr + m_count;
	if (p >= end)
		return 0;

	do
	{
		void *data = p->m_data;
		if (data != 0 && data != (void *)&g_rva012D5298Empty)
			return p;
		++p;
	}
	while (p < end);

	return 0;
}

class BfmeHeldC680
{
public:
	virtual void bfmeAddRefC680(void) = 0;
	virtual void bfmeReleaseC680(void) = 0;
	virtual void bfmeSpare002C680(void) = 0;
	virtual void bfmeSpare003C680(void) = 0;
	virtual void bfmeSpare004C680(void) = 0;
	virtual unsigned char bfmeIsUniqueC680(void) = 0;
};

struct BfmeSlotC680
{
	void *m_bfmeHead;
	void *m_bfmeHeld;
};

class AptNativeHash
{
public:
	void SetAt(int index, BfmeHeldC680 *obj);

private:
	int m_bfmeHead;
	BfmeSlotC680 *m_bfmeSlots;
};

// RVA 0089C680, 83B: EA name from the BFME 1 WorldBuilder label (ea_evidence.csv, chain, strong).
void AptNativeHash::SetAt(int index, BfmeHeldC680 *obj)
{
	BfmeHeldC680 *old = (BfmeHeldC680 *)((unsigned)m_bfmeSlots[index].m_bfmeHeld & ~1u);
	obj->bfmeAddRefC680();
	if (old)
		old->bfmeReleaseC680();
	if (obj->bfmeIsUniqueC680() == 1)
		m_bfmeSlots[index].m_bfmeHeld = (void *)((unsigned)obj | 1);
	else
		m_bfmeSlots[index].m_bfmeHeld = obj;
}
