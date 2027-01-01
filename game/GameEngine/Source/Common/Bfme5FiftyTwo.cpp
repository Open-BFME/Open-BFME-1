class BfmeSlotDV
{
public:
	int m_bfmeHead[2];					// +0x00
	void *m_bfmeKey;					// +0x08
	int m_bfmeTail[4];					// +0x0C
};

class Gen_007F7110
{
public:
	BfmeSlotDV *bfmeFind(void *key) const;

private:
	int m_bfmeHead[14];					// +0x00
	BfmeSlotDV *m_bfmeSlots;				// +0x38
	int m_bfmeCount;					// +0x3C
};

// ?bfmeFind@Gen_007F7110@@QBEPAVBfmeSlotDV@@PAX@Z
BfmeSlotDV *Gen_007F7110::bfmeFind(void *key) const
{
	BfmeSlotDV *first = m_bfmeSlots;
	BfmeSlotDV *last = m_bfmeSlots + m_bfmeCount;

	while (first < last)
	{
		if (first->m_bfmeKey == key)
			return first;

		++first;
	}

	return 0;
}

class BfmeThingDV
{
public:
	int m_bfmeHead[16];					// +0x00
	void *m_bfmeSlots[7];					// +0x40
	unsigned int m_bfmeFlags[7];				// +0x5C
};

// GameSpy 2004 peer piIsPlayerVIP(player, roomType) (pin _piIsPlayerVIP,
// vendored=gamespy-2004): inRoom[roomType] and flags & (OP|VOICE).
extern "C" int __cdecl piIsPlayerVIP(const BfmeThingDV *thing, int index)
{
	if (thing == 0)
		return 0;

	if (thing->m_bfmeSlots[index] == 0)
		return 0;

	return (thing->m_bfmeFlags[index] & 0x60) != 0;
}
