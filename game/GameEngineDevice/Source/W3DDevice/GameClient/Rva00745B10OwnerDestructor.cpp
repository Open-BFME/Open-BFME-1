// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?append@Rva003A3B50Owner@@QAEXPBURva003A3B50Input@@@Z")() throw(...);
extern "C" void __identifier("?build@Rva006E0580State@@QAEXPAVGen_006DFC60@@@Z")() throw(...);
extern "C" void __identifier("?draw@W3DView@@UAEXXZ")() throw(...);
extern "C" void __identifier("?forward@Rva003A3580@@QAEXXZ")() throw(...);
extern "C" void __identifier("?handle@Rva007461A0@@WPM@AEXXZ")() throw(...);
extern "C" void __identifier("?insert@Rva003A3A90Owner@@QAEXABURva003A3A90Input@@@Z")() throw(...);
extern "C" void __identifier("?insertAfterIndex@Rva003A39C0Owner@@QAEXABURva003A39C0Words@@@Z")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?method@Rva003A3770Obj@@QAEXPAX@Z")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?reset@W3DView@@WPM@AEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?setup@Rva003A1080Owner@@QAEXHHMMH_N@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?update@W3DView@@UAEXXZ")() throw(...);

// Open-BFME7: the destructor at 0x007461B0 (390 B) of the 0x2450-byte owner
// whose constructor is the 977-byte dump at 0x00745B10. Three bases: a primary
// base destroyed out of line through the ILT at 0x0003732B, a second base at
// +0xb4 whose destructor only restores its own vtable, and SubsystemInterface
// at +0xfc. Members, in destruction order: two manually released ref-counted
// pointers at +0x108/+0x104, the tgrid member at +0x2448 (ILT 0x0001A933), two
// AsciiStrings, a vector of 24-byte records (inline STLport deallocation), two
// embedded Rva00740AE0Base-derived objects (each owning a record vector
// destroyed through the ILT at 0x00021E18) and the Rva00740BC0 two-array
// member at +0x280 (ILT 0x000063DE).
extern void __cdecl operator delete(void *);

namespace _STL
{
// The node allocator's pool entry points are private STLport members
// (_STL::__node_alloc<true, 0>::_M_allocate at 0x0082E540, _M_deallocate at
// 0x0082E5F0); these TU-local helpers reach them under their real names.
template <bool __threads, int __inst> class __node_alloc;
static void nodePoolDeallocate(void *block, unsigned int bytes);
template <bool __threads, int __inst>
class __node_alloc
{
	friend void nodePoolDeallocate(void *, unsigned int);
	static void *__cdecl _M_allocate(unsigned int __n);
	static void __cdecl _M_deallocate(void *__p, unsigned int __n);
};
static inline void nodePoolDeallocate(void *block, unsigned int bytes) { __node_alloc<true, 0>::_M_deallocate(block, bytes); }
}

#include "ascii_string.h"

class Rva007461B0RefCounted
{
public:
	virtual void Delete_This() = 0;
	int NumRefs;
};

class Rva00459D50Member
{
public:
	~Rva00459D50Member();
private:
	char m_body[8];
};

struct Rva007461B0Record
{
	char m_body[24];
};

template <class T>
class Rva007461B0Vector
{
public:
	~Rva007461B0Vector()
	{
		if (m_start != 0)
		{
			unsigned int bytes = (unsigned int)(m_end_of_storage - m_start) * sizeof(T);
			if (bytes > 0x80)
				::operator delete(m_start);
			else
				_STL::nodePoolDeallocate(m_start, bytes);
		}
	}
	T *m_start;
	T *m_finish;
	T *m_end_of_storage;
};

class GiantBirdNestedTail
{
public:
	~GiantBirdNestedTail();
private:
	char m_body[12];
};

class Rva00740AE0Base
{
public:
	virtual void dummy();
	~Rva00740AE0Base() {}
	char m_body[0x28];
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
};

class Rva007461B0Path : public Rva00740AE0Base
{
public:
	~Rva007461B0Path() {}
private:
	GiantBirdNestedTail m_records;
	char m_tail[0x64 - 0x2c - 12];
public:
	BFME_TABLE_SLOT( tableSlot01, Rva00740AE0Base, "?method@Rva003A3770Obj@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( tableSlot02, Rva00740AE0Base, "?setup@Rva003A1080Owner@@QAEXHHMMH_N@Z" )
	BFME_TABLE_SLOT( tableSlot03, Rva00740AE0Base, "?forward@Rva003A3580@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, Rva00740AE0Base, "?insertAfterIndex@Rva003A39C0Owner@@QAEXABURva003A39C0Words@@@Z" )
	BFME_TABLE_SLOT( tableSlot05, Rva00740AE0Base, "?insert@Rva003A3A90Owner@@QAEXABURva003A3A90Input@@@Z" )
	BFME_TABLE_SLOT( tableSlot06, Rva00740AE0Base, "?append@Rva003A3B50Owner@@QAEXPBURva003A3B50Input@@@Z" )
};

class Rva00740BC0Member
{
public:
	~Rva00740BC0Member();
private:
	char m_body[0x22f4 - 0x280];
};

class Rva0045C1B0Base
{
public:
	virtual ~Rva0045C1B0Base();
	char m_body[0xb4 - 4];
};

class Rva007461B0BaseS
{
public:
	virtual ~Rva007461B0BaseS() {}
	char m_body[0x48 - 4];
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( table2Slot01, Rva007461B0BaseS, "?build@Rva006E0580State@@QAEXPAVGen_006DFC60@@@Z" )
};

class SubsystemInterface
{
public:
	virtual ~SubsystemInterface();
	BFME_TABLE_BASE
	virtual void table3Slot01() = 0;
	BFME_TABLE_SLOT( table3Slot02, SubsystemInterface, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( table3Slot03, SubsystemInterface, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	virtual void table3Slot04() = 0;
	virtual void table3Slot05() = 0;
	BFME_TABLE_SLOT( table3Slot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( table3Slot07, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( table3Slot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

class Rva00745B10Owner : public Rva0045C1B0Base, public Rva007461B0BaseS, public SubsystemInterface
{
public:
	virtual ~Rva00745B10Owner();
private:
	int m_100;
	Rva007461B0RefCounted *m_104;
	Rva007461B0RefCounted *m_108;
	char m_gap10c[0x280 - 0x10c];
	Rva00740BC0Member m_280;
	Rva007461B0Path m_22f4;
	Rva007461B0Path m_2358;
	char m_gap23bc[0x23cc - 0x23bc];
	Rva007461B0Vector<Rva007461B0Record> m_23cc;
	char m_gap23d8[0x242c - 0x23d8];
	AsciiString m_242c;
	AsciiString m_2430;
	char m_gap2434[0x2448 - 0x2434];
	Rva00459D50Member m_2448;
public:
	BFME_TABLE_SLOT( table3Slot01, SubsystemInterface, "?handle@Rva007461A0@@WPM@AEXXZ" )
	BFME_TABLE_SLOT( table3Slot04, SubsystemInterface, "?reset@W3DView@@WPM@AEXXZ" )
	BFME_TABLE_SLOT( table3Slot05, SubsystemInterface, "?update@W3DView@@UAEXXZ" )
	BFME_TABLE_SLOT( table3Slot07, SubsystemInterface, "?draw@W3DView@@UAEXXZ" )
};

Rva00745B10Owner::~Rva00745B10Owner()
{
	Rva007461B0RefCounted *heldReference = m_108;
	if (heldReference)
	{
		if (--heldReference->NumRefs == 0)
			heldReference->Delete_This();
		m_108 = 0;
	}
	heldReference = m_104;
	if (heldReference)
	{
		if (--heldReference->NumRefs == 0)
			heldReference->Delete_This();
		m_104 = 0;
	}
}
