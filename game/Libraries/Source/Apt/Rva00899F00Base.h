#ifndef RVA00899F00_BASE_H
#define RVA00899F00_BASE_H

#include "Rva89ACB0Holder.h"
extern "C" void __identifier("?bfmeBump@Gen_008991B0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?Release@AptValue@@UAEXXZ")() throw(...);
extern "C" void __identifier("??_GMemoryPoolObject@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva00899500HeaderedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva008918C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeFallback1015@BfmeM1015@@QAEHHPAPBD@Z")() throw(...);
extern "C" void __identifier("?bfmeSub1224@BfmeA1224@@QAEPAVBfmeE1224@@H@Z")() throw(...);
extern "C" void __identifier("?bfmeTotal899410@BfmeThing899410@@QBEHXZ")() throw(...);
extern "C" void __identifier("?contains@Rva008994D0@@QAE_NPAI@Z")() throw(...);
extern "C" void __identifier("?copyLowByte@Rva008994B0@@QAEIPAI@Z")() throw(...);
extern "C" void __identifier("?field@Rva00899490FieldAddress@@QAEPAHXZ")() throw(...);
extern "C" void __identifier("?getBit8@Rva008993E0Owner@@QAEHXZ")() throw(...);
extern "C" void __identifier("?notify@Q4Base00D35D68@@QAEXHH@Z")() throw(...);
extern "C" void __identifier("?process@Rva00899460Object@@QAEXXZ")() throw(...);
extern "C" void __identifier("?setBit8@Rva008993E0Owner@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?value@Rva00891830False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891840Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891870False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva00899480True@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva008994A0True@@QBE_NXZ")() throw(...);

class RvaD60Virtual;
// The state at +8 is initialized at 0089C860 and destroyed through
// the jump at 0089CC70. Its last word is a tagged value pointer.
class Q4Sub00C9CC70
{
public:
	__forceinline Q4Sub00C9CC70(int value)
	{
		((Rva0089C860State *)this)->initialize(value);
	}
	~Q4Sub00C9CC70();
	void hold(RvaD60Virtual *value);
	RvaD60Virtual *held() const;

	int m_value;
	int m_first;
	int m_second;
	RvaD60Virtual *m_third;
};

struct Rva00899560Pool;
class Rva00899560Value
{
	friend struct Rva00899560Pool;
public:
	~Rva00899560Value();

protected:
	__forceinline Rva00899560Value(unsigned int type);
	__forceinline Rva00899560Value()
	{
		m_flags = (m_flags & 0xb000800a) | 0x800a;
	}

	unsigned int m_flags;
public:
#include "Rva00899560ValueSlots.inl"
};

// VA 01136058 has nineteen slots. Retail 008D60C0 writes flags at
// +1C before the derived fields at +20. The destructor clears +18.
class Gen_uwm_00899380 : public Rva00899560Value
{
public:
	~Gen_uwm_00899380();

protected:
	__forceinline Gen_uwm_00899380(int stateValue) : m_sub(stateValue)
	{
		m_bits00 = 0;
		m_flag = 0;
		m_bits08 = 0;
	}

	Q4Sub00C9CC70 m_sub;
	unsigned int m_flag;
	unsigned int m_bits00 : 8;
	unsigned int m_bits08 : 2;
	unsigned int m_bits10 : 22;
public:
#include "Rva00899F00BaseSlots.inl"
};

// Constructor view of the same table at VA 01136058. The state spans +08..+17.
class Rva00899F00Base : public Rva00899560Value
{
public:
	Rva00899F00Base(unsigned int argument0, int argument1);

#include "Rva00899F00BaseSlots.inl"

private:
	Q4Sub00C9CC70 m_state;
	unsigned int m_stateBits;
	unsigned int m_bits;
};

#endif
