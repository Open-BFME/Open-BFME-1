// cl: /DNDEBUG /MD /EHsc /O2
//
// The constructor at retail 0x0039B450 belongs to the same multiple-inheritance
// family as the matched Rva0039B560 destructor at 0x0039B560. The constructor
// calls SubsystemInterface at 0x009A1A30, installs the two family vtables, and
// builds the five eight-byte elements at +0x28 through the CRT vector helper.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva0039B010NoOp@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva0039B500Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeGo1058A@BfmeA1058@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeGoDSP@BfmeThingDSP@@QAEXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?m@Gen_0039b510@@QAEIXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?xfer@Rva0039B2B0@@QAEXPAVXfer@@@Z")() throw(...);

class BfmeBaseVUQ
{
public:
	virtual ~BfmeBaseVUQ() { }
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
};

class SubsystemInterface
{
public:
	SubsystemInterface();                                      ///< matched 0x009A1A30
	virtual ~SubsystemInterface();                            ///< matched 0x009A1A40

private:
	unsigned int m_name;
public:
	BFME_TABLE_BASE
	virtual void table2Slot01() = 0;
	BFME_TABLE_SLOT( table2Slot02, SubsystemInterface, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( table2Slot03, SubsystemInterface, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	virtual void table2Slot04() = 0;
	virtual void table2Slot05() = 0;
	BFME_TABLE_SLOT( table2Slot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( table2Slot07, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( table2Slot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

class AttributeHandleStandIn
{
public:
	AttributeHandleStandIn();                                            ///< pinned 0x0003747A
	~AttributeHandleStandIn();                                           ///< pinned 0x0001A401

private:
	unsigned int m_body;
};

class BFMERetailAsciiString
{
public:
	BFMERetailAsciiString() : m_data(0) { }
	~BFMERetailAsciiString();

	void *m_data;
};


// These declarations name the matched bodies behind the retail callback ILTs.
extern "C" void __identifier("??0IPEnumeration@@QAE@XZ")();
extern "C" void __identifier("??1ThingRef@@QAE@XZ")();
extern "C" void __cdecl __identifier("??_L@YGXPAXIHP6EX0@Z1@Z")(void *,unsigned,int,void *,void *) throw(...);
extern "C" void __cdecl __identifier("??_M@YGXPAXIHP6EX0@Z@Z")(void *,unsigned,int,void *) throw(...);
// Preserve the CRT helpers' actual stdcall ABI while retaining their exact
// decorated linker spellings; direct stdcall declarations append an extra @N.
typedef void (__stdcall *BfmeArrayCtorABI)(void *,unsigned,int,void *,void *);
typedef void (__stdcall *BfmeArrayDtorABI)(void *,unsigned,int,void *);
class Rva0039B450Element
{
public:
	Rva0039B450Element();                                      ///< pinned 0x0003C0BA
	~Rva0039B450Element();                                     ///< pinned 0x00048D42

private:
	unsigned int m_words[2];
};


class GlobalWeatherSystem : public SubsystemInterface, public BfmeBaseVUQ
{
public:
	GlobalWeatherSystem();

private:
	unsigned int m_at0C;
	unsigned int m_at10;
	unsigned int m_at14;
	AttributeHandleStandIn m_buffer;                                     ///< +0x18
	BFMERetailAsciiString m_str;                               ///< +0x1C
	unsigned int m_at20;
	unsigned int m_at24;                                       ///< +0x24, untouched
	    // Preserve the established element type and count while spelling the
    // original ILT callbacks explicitly. This is a local lifetime adapter,
    // not a replacement identity for the element class.
    template<class Element, unsigned Count>
    struct ElementArrayLifetime
    {
        typedef char RetainedElementWidth[(sizeof(Element) == 8 && sizeof(unsigned) == 4) ? 1 : -1];
        unsigned m_words[(sizeof(Element) * Count) / sizeof(unsigned)];

        __declspec(dllimport) __forceinline ElementArrayLifetime()
        {
            reinterpret_cast<BfmeArrayCtorABI>(&__identifier("??_L@YGXPAXIHP6EX0@Z1@Z"))(
                this, sizeof(Element), Count,
                reinterpret_cast<void *>(&__identifier("??0IPEnumeration@@QAE@XZ")),
                reinterpret_cast<void *>(&__identifier("??1ThingRef@@QAE@XZ")));
        }

        __declspec(dllimport) __forceinline ~ElementArrayLifetime()
        {
            reinterpret_cast<BfmeArrayDtorABI>(&__identifier("??_M@YGXPAXIHP6EX0@Z@Z"))(
                this, sizeof(Element), Count,
                reinterpret_cast<void *>(&__identifier("??1ThingRef@@QAE@XZ")));
        }
    };

    ElementArrayLifetime<Rva0039B450Element, 5> m_array;                             ///< +0x28
public:
	BFME_TABLE_SLOT( tableSlot01, BfmeBaseVUQ, "?bfmeGoDSP@BfmeThingDSP@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, BfmeBaseVUQ, "?m@Gen_0039b510@@QAEIXZ" )
	BFME_TABLE_SLOT( tableSlot03, BfmeBaseVUQ, "?xfer@Rva0039B2B0@@QAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( table2Slot01, SubsystemInterface, "?Rva0039B010NoOp@@YAXXZ" )
	BFME_TABLE_SLOT( table2Slot04, SubsystemInterface, "?bfmeGo1058A@BfmeA1058@@QAEXXZ" )
	BFME_TABLE_SLOT( table2Slot05, SubsystemInterface, "?Rva0039B500Noop@@YAXXZ" )
};

// ??0GlobalWeatherSystem@@QAE@XZ
GlobalWeatherSystem::GlobalWeatherSystem()
	: m_at0C(0)
	, m_at10(1)
	, m_at14(0)
	, m_at20(0)
{
}
