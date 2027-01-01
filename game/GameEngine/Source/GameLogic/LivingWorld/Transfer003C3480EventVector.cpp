// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame
// stlport
// ?vector003C3480@Transfer003C3D90@@QAEXPAVXfer@@PAX@Z
// Retail RVA 0x003C3480: 477 bytes of code (ret 8 at +0x1DA), alignment and the
// eight-entry jump table of the event type switch, 512 bytes in all.
//
// Counted transfer of a vector of delayed-event pointers. Load003C4160 and
// Transfer003C3D90 each call it for two vectors. Loading reads each
// "DelayedEventType", builds one of four event classes, transfers it and appends
// it; saving writes each element's type and transfers it. Structure from
// Open-BFME-2 e2e9995 LivingWorldLogicDelayedEventXfer.cpp. The method and event
// class names are not proven, so they keep their addresses.
//
// The order of the cases, 2, 4, 8, 1, decides which arms share the transfer call.
// The vector growth call goes through the thunk at 0x00007E96; symbols.csv pins it
// under this member spelling (as in Rva003C2280VectorAppend.cpp).
#define _M_insert_overflow j_00007e96
#include <vector>
#undef _M_insert_overflow
#include "../../../../Libraries/Source/xfer/xfer.h"

// The enum transfer sits in slot 36 of the retail table; xfer.h places it one
// slot later.
class XferEnumSlotView
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual void slot10();
	virtual void slot11();
	virtual void slot12();
	virtual void slot13();
	virtual void slot14();
	virtual void slot15();
	virtual void slot16();
	virtual void slot17();
	virtual void slot18();
	virtual void slot19();
	virtual void slot20();
	virtual void slot21();
	virtual void slot22();
	virtual void slot23();
	virtual void slot24();
	virtual void slot25();
	virtual void slot26();
	virtual void slot27();
	virtual void slot28();
	virtual void slot29();
	virtual void slot30();
	virtual void slot31();
	virtual void slot32();
	virtual void slot33();
	virtual void slot34();
	virtual void slot35();
	virtual Xfer &XferEnum(const char *name, void *data, unsigned int size);
};

class Rva003C2280Item
{
public:
	virtual void slot0();
	virtual void slot1();
	virtual void slot2();
	virtual void transfer(Xfer *xfer);
	virtual void slot4();
	virtual void slot5();
	virtual int getType();
};

class Rva003C3480Handle
{
public:
	Rva003C3480Handle() : m_ptr(0) {}
	void *m_ptr;
};

// The three constructors are inlined here; their standalone copies are
// 0x003BEA00, 0x003BD6F0 and 0x003BD6D0.
class Rva003BEA00 : public Rva003C2280Item
{
public:
	Rva003BEA00() {}
	virtual void slot0();
	virtual void transfer(Xfer *xfer);
	unsigned char m_gap04[0x0c - 0x04];
	Rva003C3480Handle m_handle; // +0x0C
};

class Rva003BD6F0 : public Rva003C2280Item
{
public:
	Rva003BD6F0() {}
	virtual void slot0();
	virtual void transfer(Xfer *xfer);
	unsigned char m_gap04[0x20 - 0x04];
};

class Rva003C2F40Owner : public Rva003C2280Item
{
public:
	Rva003C2F40Owner();
	unsigned char m_gap04[0x1c - 0x04];
};

class Rva003BD6D0 : public Rva003C2280Item
{
public:
	Rva003BD6D0() {}
	virtual void slot0();
	virtual void transfer(Xfer *xfer);
	unsigned char m_gap04[0x0c - 0x04];
	Rva003C3480Handle m_handle; // +0x0C
};

class Transfer003C3D90
{
public:
	void vector003C3480(Xfer *xfer, void *records);
};

void Transfer003C3D90::vector003C3480(Xfer *xfer, void *records)
{
	_STL::vector<Rva003C2280Item *> *events = (_STL::vector<Rva003C2280Item *> *)records;
	int count = events->size();
	*xfer == count;
	if (xfer->IsLoading())
	{
		for (int i = 0; i < count; ++i)
		{
			int type;
			((XferEnumSlotView *)xfer)->XferEnum("DelayedEventType", &type, sizeof(type));
			switch (type)
			{
			case 2:
			{
				Rva003BEA00 *event = new Rva003BEA00;
				event->transfer(xfer);
				events->push_back(event);
				break;
			}
			case 4:
			{
				Rva003BD6F0 *event = new Rva003BD6F0;
				event->transfer(xfer);
				events->push_back(event);
				break;
			}
			case 8:
			{
				Rva003C2F40Owner *event = new Rva003C2F40Owner;
				event->transfer(xfer);
				events->push_back(event);
				break;
			}
			case 1:
			{
				Rva003BD6D0 *event = new Rva003BD6D0;
				event->transfer(xfer);
				events->push_back(event);
				break;
			}
			}
		}
	}
	else
	{
		for (int i = 0; i < count; ++i)
		{
			int type = (*events)[i]->getType();
			((XferEnumSlotView *)xfer)->XferEnum("DelayedEventType", &type, sizeof(type));
			(*events)[i]->transfer(xfer);
		}
	}
}
