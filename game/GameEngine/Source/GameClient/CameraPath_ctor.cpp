#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?configure@Rva0073C700@@QAEXHHHHHH@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva00740BB0Ret4@@QAEXI@Z")() throw(...);

extern "C" void __identifier("??0Rva00740940@@QAE@XZ")() throw(...);
// cl: /DNDEBUG /MD /EHsc
//
// Retail 0x00740AE0: constructor of the class whose destructor is 0x00740BC0.
// Inlined base constructor stores the base vftable, calls set(0,0,1.0) on the
// subobject at +0x10 and zeroes the scalar fields; then the derived vftable
// is installed and the two 0x14-byte arrays (255 then 4) are vector-constructed.

class Rva00740BC0Elem
{
public:
	__forceinline Rva00740BC0Elem() { union { void (*raw)(); void (Rva00740BC0Elem::*call)(); } u; u.raw = __identifier("??0Rva00740940@@QAE@XZ"); (this->*u.call)(); }
	~Rva00740BC0Elem();

private:
	unsigned char m_body[0x14];
};

extern "C" void __identifier("?setEaseTimes@ParabolicEase@@QAEXMMM@Z")() throw(...);

class Gen0002A1B2
{
public:
	__forceinline void set(int a, int b, float c)
	{
		union { void (*symbol)(); void (Gen0002A1B2::*member)(int, int, float); } call;
		call.symbol = &__identifier("?setEaseTimes@ParabolicEase@@QAEXMMM@Z");
		(this->*call.member)(a, b, c);
	}

private:
	unsigned char m_body[8];
};

extern "C" void __identifier("??_GGiantBirdNestedBase@@UAEPAXI@Z")() throw(...);
#include "../../Include/Common/bfme_deleting_body.h"
BFME_DELETING_BODY( Rva00740C50Deleting, "??1Rva00740BC0@@QAE@XZ" )
extern "C" void __identifier("?destroy@?$Rva00740C50Deleting@$0A@@@QAEPAXI@Z")() throw(...);
class Rva00740AE0Base
{
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( dummy, Rva00740AE0Base, "??_GGiantBirdNestedBase@@UAEPAXI@Z" )
	Rva00740AE0Base();
	~Rva00740AE0Base() {}

	int m_04;
	int m_08;
	unsigned char m_0c[4];
	Gen0002A1B2 m_sub;
	int m_18;
	int m_1c;
	int m_20;
	char m_24;
	int m_28;
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
};

// ?Rva00740AE0Base::Rva00740AE0Base present-unmatched
Rva00740AE0Base::Rva00740AE0Base()
{
	Gen0002A1B2 *sub = &m_sub;
	sub->set(0, 0, 1.0f);
	m_04 = 0;
	m_08 = 0;
	m_18 = 0;
	m_1c = 0;
	m_20 = 0;
	m_24 = 0;
	m_28 = 0;
}

class Rva00740AE0 : public Rva00740AE0Base
{
public:
	Rva00740AE0();
	BFME_TABLE_SLOT( dummy, Rva00740AE0Base, "?destroy@?$Rva00740C50Deleting@$0A@@@QAEPAXI@Z" )

private:
	Rva00740BC0Elem m_arr255[255];
	Rva00740BC0Elem m_arr4[4];
public:
	BFME_TABLE_SLOT( tableSlot01, Rva00740AE0Base, "?invoke@Rva00740BB0Ret4@@QAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot02, Rva00740AE0Base, "?configure@Rva0073C700@@QAEXHHHHHH@Z" )
};

Rva00740AE0::Rva00740AE0() {}
