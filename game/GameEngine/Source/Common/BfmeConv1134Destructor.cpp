// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
//
// Destructor of BfmeA1134. The constructor TU zeros the same slots that the
// string default ctor would; this TU is the unwind: five AsciiString members
// in reverse declaration order, then the SubsystemInterface base.

#include "../../../Libraries/Source/string/StringBase.h"

#include "ascii_string.h"
#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?dup_0040b9c0@@YAXXZ")() throw(...);
extern "C" void __identifier("?rva0040b7d0@@YAXXZ")() throw(...);
extern "C" void __identifier("?run@Rva0040B9D0Empty@@SAXXZ")() throw(...);

// The base is the real SubsystemInterface, not a TU-local stand-in: retail's
// 0x009A1A40 body is its destructor, and the header's `AsciiString m_name` at
// +0x04 is the same four bytes the old `int m_bfme04` placeholder stood for.
class SubsystemInterface
{
public:
	virtual ~SubsystemInterface();
	BFME_TABLE_BASE
	virtual void init() = 0;
	virtual bool loadIniFilesFromLegend();
	virtual void postProcessLoad();
	virtual void reset() = 0;
	virtual void update() = 0;
	virtual bool rva00067940(int);
	virtual void unidentifiedSlot07();
	virtual void unidentifiedSlot08(int);
protected:
	AsciiString m_name;
};

template <int N>
class BfmeGap1134
{
public:
	char m_bytes[N];
};

class BfmeA1134 : public SubsystemInterface
{
public:
	virtual ~BfmeA1134();
	BFME_TABLE_SLOT( init, SubsystemInterface, "?dup_0040b9c0@@YAXXZ" )
	BFME_TABLE_SLOT( reset, SubsystemInterface, "?rva0040b7d0@@YAXXZ" )
	BFME_TABLE_SLOT( update, SubsystemInterface, "?run@Rva0040B9D0Empty@@SAXXZ" )

	AsciiString m_at08;
	AsciiString m_at0c;
	AsciiString m_at10;
	BfmeGap1134<0xC> m_pad14;
	AsciiString m_at20;
	BfmeGap1134<0x78> m_pad24;
	AsciiString m_at9c;
};

// ??1BfmeA1134@@UAE@XZ
BfmeA1134::~BfmeA1134()
{
}
