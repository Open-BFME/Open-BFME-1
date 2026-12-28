// cl: /Igame/Libraries/Source/WWVegas/WWLib
// Open-BFME5: clean reconstruction of the 0x0077C1F0 S4Base destructor.
// The member offsets and unwind order are taken from the retail body.  The
// Member destructor calls name the exact matched STLport specializations.
// Declaration-only one-byte views preserve the existing padding and offsets.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva001139F0@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113A00@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113A10@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113A60@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113A70@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113A90@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113AB0Noop@ModuleData@@UAEXXZ")() throw(...);
extern "C" void __identifier("?Rva00113AC0Name@ModuleData@@UBEPBDXZ")() throw(...);
extern "C" void __identifier("?Rva00113AD0@@YGXH@Z")() throw(...);
extern "C" void __identifier("?bfmeNameForBI@@YG?AVAsciiStringBI@@H@Z")() throw(...);
extern "C" void __identifier("?get@Rva006BFE80Self@@QBEPAXXZ")() throw(...);
extern "C" void __identifier("?get@Rva006BFE90@@QBEEXZ")() throw(...);
extern "C" void __identifier("?get@Rva006BFEA0Dword@@QBEIXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00113a20@@QAE_NXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00113a30@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00113a40@@QAEHXZ")() throw(...);

class Inner01073744
{
public:
	virtual ~Inner01073744() {}
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
};

#include "ascii_string.h"

#define S4_MEMBER( NAME, SIZE ) \
	class NAME \
	{ \
	public: \
		~NAME(); \
	private: \
		char m_body[ SIZE ]; \
	}

struct Gen0002306F;
struct Gen0004A1C4;
struct Rva00779CF0Element;
struct Rva0077AD90Element;
struct Gen0002A8BA;
struct Gen00770440;

namespace _STL
{
template <class Value> class allocator;
template <class Value, class Alloc> class vector
{
public:
    ~vector();
private:
    char m_body[1];
};
}

S4_MEMBER(S4Elem007746E0, 1);
S4_MEMBER( Rva0077CDE0ArrElem, 0x14 );

class S4Base0077C1F0 : public Inner01073744
{
public:
	virtual ~S4Base0077C1F0();

private:
	char m_pad04[ 4 ];
	_STL::vector<Rva0077AD90Element, _STL::allocator<Rva0077AD90Element> > m_at08;
	char m_pad09[ 0x0B ];
	AsciiString m_at14;
	_STL::vector<Gen0002306F, _STL::allocator<Gen0002306F> > m_at18;
	char m_pad19[ 0x0B ];
	_STL::vector<Gen0004A1C4, _STL::allocator<Gen0004A1C4> > m_at24;
	char m_pad25[ 0x0B ];
	_STL::vector<AsciiString, _STL::allocator<AsciiString> > m_at30;
	char m_pad31[ 0x0B ];
	AsciiString m_at3c;
	AsciiString m_at40;
	AsciiString m_at44;
	AsciiString m_at48;
	char m_pad4c[ 0x20 ];
	_STL::vector<Gen0002A8BA, _STL::allocator<Gen0002A8BA> > m_at6c;
	char m_pad6d[ 0x0B ];
	_STL::vector<Rva00779CF0Element, _STL::allocator<Rva00779CF0Element> > m_at78;
	char m_pad79[ 0x0B ];
	S4Elem007746E0 m_at84;
	char m_pad85[ 0x5B ];
	AsciiString m_ate0;
	AsciiString m_ate4;
	AsciiString m_ate8;
	AsciiString m_atec;
	_STL::vector<Gen00770440, _STL::allocator<Gen00770440> > m_atf0;
	char m_padf1[ 0x43 ];
	Rva0077CDE0ArrElem m_items[ 2 ];
public:
	BFME_TABLE_SLOT( tableSlot01, Inner01073744, "?Rva00113AB0Noop@ModuleData@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, Inner01073744, "?Rva00113AC0Name@ModuleData@@UBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, Inner01073744, "?Rva00113AD0@@YGXH@Z" )
	BFME_TABLE_SLOT( tableSlot04, Inner01073744, "?Rva001139F0@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot05, Inner01073744, "?Rva00113A00@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot06, Inner01073744, "?Rva00113A10@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot07, Inner01073744, "?m@Gen_00113a20@@QAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot08, Inner01073744, "?bfmeNameForBI@@YG?AVAsciiStringBI@@H@Z" )
	BFME_TABLE_SLOT( tableSlot09, Inner01073744, "?m@Gen_00113a30@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot10, Inner01073744, "?m@Gen_00113a40@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot11, Inner01073744, "?get@Rva006BFE80Self@@QBEPAXXZ" )
	BFME_TABLE_SLOT( tableSlot12, Inner01073744, "?Rva00113A60@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot13, Inner01073744, "?Rva00113A70@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot14, Inner01073744, "?get@Rva006BFEA0Dword@@QBEIXZ" )
	BFME_TABLE_SLOT( tableSlot15, Inner01073744, "?Rva00113A90@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot16, Inner01073744, "?get@Rva006BFE90@@QBEEXZ" )
};

// ??1S4Base0077C1F0@@UAE@XZ
S4Base0077C1F0::~S4Base0077C1F0()
{
}
