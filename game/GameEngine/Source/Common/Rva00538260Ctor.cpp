// cl: /O2 /Ob0
#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??_G?$basic_ios@DV?$char_traits@D@_STL@@@_STL@@UAEPAXI@Z")() throw(...);

namespace _STL {
class ios_base
{
protected:
	ios_base();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( handle, ios_base, "??_G?$basic_ios@DV?$char_traits@D@_STL@@@_STL@@UAEPAXI@Z" )

private:
	char m_pad[0x50];
};
}

class Rva00538260 : public _STL::ios_base
{
	char m_54;
	int m_58;
	int m_5C;

public:
	Rva00538260();
};

Rva00538260::Rva00538260()
{
	m_54 = 0;
	m_58 = 0;
	m_5C = 0;
}
