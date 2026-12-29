// cl: /DNDEBUG /DWIN32 /MD /EHsc
// UnitHelpText retail adapter at 0x004B2470. Identity remains address-derived.
// Matched Rva004B2300 copy constructor owns vtable 0x010F5738.
// Its six-slot table has this owning clone operation at slot 1.
// Local donor: ControlBarRva004C1B60.cpp slot04 at 0x004C1AE0.
// The return handle transfers ownership and deletes through virtual slot 0.
#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?m@Gen_004b2180@@QAEHXZ")() throw(...);
extern "C" void __identifier("?method@Rva004B25D0@@QAEXAAVUnicodeString@@000@Z")() throw(...);
extern "C" void __identifier("?bfmeEquals@Gen_004b2190@@QBEHPBV1@@Z")() throw(...);
extern "C" void __identifier("?bfmeGoCWC@@YAHXZ")() throw(...);
class Rva004B2470Handle;
class Rva004B2300Base {
public:
 virtual ~Rva004B2300Base() {}
 virtual Rva004B2470Handle clone() = 0;
 virtual void slot08() = 0;
 virtual void slot0C() = 0;
 virtual void slot10() = 0;
 virtual void slot14() = 0;
};
class Rva004B2470Handle {
public:
 Rva004B2470Handle(Rva004B2300Base *p):m_ptr(p) {}
 Rva004B2470Handle(Rva004B2470Handle &other):m_ptr(other.release()) {}
 ~Rva004B2470Handle() { delete m_ptr; }
 Rva004B2300Base *release() { Rva004B2300Base *p=m_ptr;m_ptr=0;return p; }
private:
 Rva004B2300Base *m_ptr;
};
class Rva004B2300:public Rva004B2300Base {
public:
 BFME_TABLE_BASE
 virtual ~Rva004B2300() {}
 virtual Rva004B2470Handle clone();
 BFME_TABLE_SLOT( slot08, Rva004B2300, "?m@Gen_004b2180@@QAEHXZ" )
 BFME_TABLE_SLOT( slot0C, Rva004B2300, "?method@Rva004B25D0@@QAEXAAVUnicodeString@@000@Z" )
 BFME_TABLE_SLOT( slot10, Rva004B2300, "?bfmeEquals@Gen_004b2190@@QBEHPBV1@@Z" )
 BFME_TABLE_SLOT( slot14, Rva004B2300, "?bfmeGoCWC@@YAHXZ" )
 int m_04;int m_08;
};
Rva004B2470Handle Rva004B2300::clone()
{
 Rva004B2470Handle h(new Rva004B2300(*this));
 return h;
}
