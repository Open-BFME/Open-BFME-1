// cl: /DNDEBUG /MD /O2 /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// ?bfmeMarkAB@BfmeOwnAB@@QAEXPAXABVBfmeRoomAB@@@Z (identity unknown)
// Native one-word string payload: matched Rva006F9900Find.cpp accepts
// AsciiString by value and destroys it; inline copy/dtor forwards to StringBase.

#include "ascii_string.h"
class BfmeRoomAB
{
public:
	AsciiString m_bfmeHandleAB;
};

class ClientRoot4120
{
public:
	virtual void bfmeCrSlot00AB(void);
	virtual void bfmeCrSlot01AB(void);
	virtual void bfmeCrSlot02AB(void);
	virtual void bfmeCrSlot03AB(void);
	virtual void bfmeCrSlot04AB(void);
	virtual void bfmeCrSlot05AB(void);
	virtual void bfmeCrSlot06AB(void);
	virtual void bfmeCrSlot07AB(void);
	virtual void bfmeCrSlot08AB(void);
	virtual void bfmeCrSlot09AB(void);
	virtual void bfmeCrSlot10AB(void);
	virtual int bfmeCheckAB(void *first);
};

extern ClientRoot4120 *TheGameClient;

class Rva006F9900Entry
{
public:
	unsigned char m_bfmeHeadAB[0x95];
	char m_bfmeMarkAB;
};

class Rva006F9900Owner
{
public:
	Rva006F9900Entry *find(int kind, AsciiString name);
};

class BfmeOwnAB
{
public:
	void bfmeMarkAB(void *first, const BfmeRoomAB &room);

	unsigned char m_bfmeHeadAB[0x28];
	char m_bfmeFlagAB;
};

void BfmeOwnAB::bfmeMarkAB(void *first, const BfmeRoomAB &room)
{
	ClientRoot4120 *client = TheGameClient;

	if (client == 0)
		return;

	// The reference binding keeps `this` in EDI and `first` in ESI.
	const int &known = client->bfmeCheckAB(first);
	if (known && m_bfmeFlagAB)
	{
		Rva006F9900Entry *node = reinterpret_cast<Rva006F9900Owner *>(this)->find(
			reinterpret_cast<int>(first), room.m_bfmeHandleAB);
		if (node != 0)
			node->m_bfmeMarkAB = 1;
	}
}
