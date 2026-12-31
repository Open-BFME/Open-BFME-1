// cl: /DNDEBUG /MD /EHsc

#include "../Rva00899F00Base.h"

extern "C" void _WriteBarrier(void);
#pragma intrinsic(_WriteBarrier)

// VA 011369F0 holds the base table. VA 01136A40 overrides slots 10, 13 and 14.

extern "C" void __identifier("?lookup@PropertyLookup008B2F50@@QAEPAURva00899560Value@@PAVNativeProperties008B3C40@@PAUString008B3C40@@@Z")() throw(...);
extern "C" void __identifier("?rva008B2C60NodeProperty@@YG_NPAVRva8CD130Value@@PAVRva8CD130String@@0@Z")() throw(...);
extern "C" void __identifier("??_GRva008B2F20HeaderedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?clearField@Rva008B2BC0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?lookup@NativeProperties008B3C40@@QAEPAXPAV1@PAUString008B3C40@@@Z")() throw(...);
extern "C" void __identifier("??_GRva008B3A10HeaderedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?release@Rva008B3990@@QAEXXZ")() throw(...);

class Rva008B2EF0 : public Rva00899F00Base
{
public:
	__declspec(noinline) Rva008B2EF0(unsigned int argument0, unsigned int argument1);
	BFME_TABLE_SLOT( tableSlot10, Rva00899560Value, "?lookup@PropertyLookup008B2F50@@QAEPAURva00899560Value@@PAVNativeProperties008B3C40@@PAUString008B3C40@@@Z" )
	BFME_TABLE_SLOT( tableSlot11, Rva00899560Value, "?rva008B2C60NodeProperty@@YG_NPAVRva8CD130Value@@PAVRva8CD130String@@0@Z" )
	BFME_TABLE_SLOT( tableSlot13, Rva00899560Value, "??_GRva008B2F20HeaderedDeleting@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot14, Rva00899560Value, "?clearField@Rva008B2BC0@@QAEXXZ" )
protected:
	unsigned int m_value20;
	unsigned int m_value24;
};

Rva008B2EF0::Rva008B2EF0(unsigned int argument0, unsigned int argument1)
	: Rva00899F00Base(argument0, 8), m_value20(argument1), m_value24(0) {}

// Retail 0x01337820: the global table pointer the input constructor loads. It is
// defined as `class Rva008B38F0Global` in game/Libraries/Source/Apt/Rva008921E0.cpp
// (recorded ?gpAptXmlImpl@@3PAVRva008B38F0Global@@A); declare it the same way
// here so this TU references the recorded name, not a struct-spelled twin.
class Rva008B38F0Global;
extern Rva008B38F0Global *gpAptXmlImpl;

class Rva008B38D0 : public Rva008B2EF0
{
public:
	Rva008B38D0(unsigned int argument0);
	Rva008B38D0(const struct Rva008B38F0Input *argument0);
	BFME_TABLE_SLOT( tableSlot10, Rva00899560Value, "?lookup@NativeProperties008B3C40@@QAEPAXPAV1@PAUString008B3C40@@@Z" )
	BFME_TABLE_SLOT( tableSlot13, Rva00899560Value, "??_GRva008B3A10HeaderedDeleting@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot14, Rva00899560Value, "?release@Rva008B3990@@QAEXXZ" )
};

Rva008B38D0::Rva008B38D0(unsigned int argument0)
	: Rva008B2EF0(0x21, argument0) {}

struct Rva008B38F0Input
{
	unsigned int m_vftable;
	unsigned int m_flags;
	unsigned int *m_value08;
	unsigned char m_padding0c[20];
	void *m_value20;
};

struct Rva008B38F0Nested
{
	unsigned char m_padding00[8];
	unsigned int *m_value08;
};

class Rva008B38F0Global
{
public:
	virtual void *get(unsigned int *argument0);
};

Rva008B38D0::Rva008B38D0(const Rva008B38F0Input *argument0)
	: Rva008B2EF0(0x21, 0)
{
	unsigned int flags = argument0->m_flags;
	unsigned int type = flags & 0x3f;
	void *value;
	if ((type == 1 || type == 0x2a) && ((((unsigned char)~(flags >> 15)) & 1) == 0))
	{
		Rva008B38F0Nested *source = (Rva008B38F0Nested *)argument0;
		if (type != 1)
		{
			source = (Rva008B38F0Nested *)argument0->m_value20;
		}
		_WriteBarrier();
		value = gpAptXmlImpl->get(source->m_value08 + 2);
	}
	else
	{
		value = gpAptXmlImpl->get(0);
	}
	if (value)
	{
		m_value20 = (unsigned int)value;
	}
}
