// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD

// The method name remains address-qualified because no caller proves a
// semantic owner. The body reads the shared stale-cache stamp through the
// dispatcher subobject at this-0xc, then returns an item name by value.
//
// ?method@Rva0076EB50@@QAE?AVBFMERetailAsciiString@@H@Z

class BFMERetailAsciiString
{
public:
	BFMERetailAsciiString() { m_data = 0; }
	BFMERetailAsciiString(const char *s);
	~BFMERetailAsciiString();

private:
	void *m_data;
};

class Rva0076EB50Item
{
public:
	virtual void slot0();
	virtual void slot1();
	virtual const char *slot2();
};

class Rva0076EB50Entry
{
public:
	Rva0076EB50Item *m_item;
	unsigned char m_padding[0x18];
};

// Tail target: ILT 0x00024F5F -> 0x0076C080, matched as
// ?advanceAnimation@Rva0076C080@@QAEXXZ on the same object.
class Rva0076C080
{
public:
	void advanceAnimation();
};

class Rva0076CAF0ConditionalDispatch
{
public:
	unsigned char padding[0x9c];
	int stamp;
};

extern unsigned int g_rva0075b2e0_value;

class Rva0076EB50
{
public:
	int rva0076EB10();
	BFMERetailAsciiString method(int i);

	unsigned char m_padding00[0x90];
	int m_stamp90;
	unsigned char m_padding94[0x3c];
	Rva0076EB50Entry m_entriesD0[3];
};

BFMERetailAsciiString Rva0076EB50::method(int i)
{
	Rva0076CAF0ConditionalDispatch *owner =
		(Rva0076CAF0ConditionalDispatch *)((char *)this - 0xc);

	unsigned int currentStamp = owner->stamp;
	if (g_rva0075b2e0_value != currentStamp)
		((Rva0076C080 *)owner)->advanceAnimation();

	if (i < 0)
		return BFMERetailAsciiString();
	if ((unsigned int)i >= 3)
		return BFMERetailAsciiString();
	Rva0076EB50Item *&item = m_entriesD0[i].m_item;
	if (item != 0)
		return BFMERetailAsciiString(item->slot2());

	return BFMERetailAsciiString();
}

// ?rva0076EB10@Rva0076EB50@@QAEHXZ
// Retail 0x0076EB10, 50 bytes: slot 12 of the same secondary vtables, one before
// method(). Number of leading entries that hold an item.
int Rva0076EB50::rva0076EB10()
{
	Rva0076CAF0ConditionalDispatch *owner =
		(Rva0076CAF0ConditionalDispatch *)((char *)this - 0xc);
	if (g_rva0075b2e0_value != (unsigned int)owner->stamp)
		((Rva0076C080 *)owner)->advanceAnimation();

	unsigned int count = 0;
	Rva0076EB50Entry *entry = m_entriesD0;
	do
	{
		if (entry->m_item == 0)
			break;
		++count;
		++entry;
	} while (count < 3);
	return count;
}
