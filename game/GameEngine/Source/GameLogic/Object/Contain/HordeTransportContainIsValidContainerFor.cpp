// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport
// Open-BFME: HordeTransportContain::isValidContainerFor, retail 0x0024BD70.

#define _STLP_USE_NEWALLOC 1
#define _STLP_NO_EXCEPTIONS 1
#define _STLP_USE_STATIC_LIB 1
#include <list>

#include "../../../../Include/Common/ScalarTypes.h"

// Retail's member-count call lands on the ILT thunk at 0x0000C176 (body
// 0x004F88F0). The element type behind that thunk is unproven, so the list is
// viewed through an address-named element of the observed 0x30-byte node
// payload (same one-node list layout); the pin at 0xC176 names this view.
struct Rva0000C176Element
{
	unsigned char m_bytes[0x30];
};

class HordeTransportContainResult
{
};

class HordeTransportContainModuleData
{
public:
	unsigned char m_pad[0x168];
	int m_slotCapacity;
};

class HordeTransportContainInterface
{
public:
	virtual void slot00(void) = 0;
	virtual void slot01(void) = 0;
	virtual void slot02(void) = 0;
	virtual void slot03(void) = 0;
	virtual void slot04(void) = 0;
	virtual void slot05(void) = 0;
	virtual void slot06(void) = 0;
	virtual void slot07(void) = 0;
	virtual void slot08(void) = 0;
	virtual void slot09(void) = 0;
	virtual void slot10(void) = 0;
	virtual void slot11(void) = 0;
	virtual void slot12(void) = 0;
	virtual void slot13(void) = 0;
	virtual void slot14(void) = 0;
	virtual void slot15(void) = 0;
	virtual void slot16(void) = 0;
	virtual void slot17(void) = 0;
	virtual void slot18(void) = 0;
	virtual void slot19(void) = 0;
	virtual void slot20(void) = 0;
	virtual void slot21(void) = 0;
	virtual void slot22(void) = 0;
	virtual void slot23(void) = 0;
	virtual void slot24(void) = 0;
	virtual void slot25(void) = 0;
	virtual HordeTransportContainResult *getResult(void) = 0;
};

class Object
{
public:
	unsigned char m_pad[0x94];
	unsigned char m_status;
	unsigned char m_pad95[0x1fc - 0x95];
	HordeTransportContainInterface *m_contain;
};

extern void j_000237b8();

class BfmeRva493A0Object;
class BfmeRva493A0Result;

class Rva002493A0
{
public:
	BfmeRva493A0Result *find2(BfmeRva493A0Object *object);
};

class HordeTransportContain
{
public:
	unsigned char m_pad04[0x14];
	_STL::list<Rva0000C176Element> m_memberList;

	HordeTransportContainModuleData *getModuleData(void) const
	{
		return *(HordeTransportContainModuleData **)((char *)this - 0x1c);
	}

	virtual Bool isValidContainerFor(const Object *object, Bool checkCapacity) const;
};

// ?isValidContainerFor@HordeTransportContain@@UBE_NPBVObject@@_N@Z
// @ai-edited
Bool HordeTransportContain::isValidContainerFor(const Object *object,
	Bool checkCapacity) const
{
	typedef Bool (HordeTransportContain::*Preflight)(Object *, Bool) const;
	union { void (*fn)(); Preflight call; } preflight = { j_000237b8 };
	if (!(this->*preflight.call)((Object *)object, checkCapacity))
		return false;

	HordeTransportContainInterface *contain =
		((Object *)object)->m_contain;
	if (contain == 0)
	{
		if ((((Object *)object)->m_status & 0x20) == 0)
			goto failed;

	Bool found = ((Rva002493A0 *)((char *)this - 0x20))->find2(
		(BfmeRva493A0Object *)object) != 0;
	return found;
	}

	if (contain->getResult() == 0)
		goto failed;

	if (checkCapacity != true)
		goto success;

	if (m_memberList.size() >=
		(unsigned int)getModuleData()->m_slotCapacity)
		goto failed;

	goto success;

failed:
	return false;

success:
	return true;
}
