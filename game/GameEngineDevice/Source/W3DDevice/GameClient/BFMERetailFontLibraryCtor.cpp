// cl: /DNDEBUG /MD /EHsc
#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeGo1111A@BfmeW1111@@QAEXXZ")() throw(...);
extern "C" void __identifier("?call1@Rva00476370Owner@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?d_00476360@@YAXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?rva00473500LoadFontSubstitution@@YAXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);

#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// stlport

// ??0BFMERetailFontLibrary@@QAE@XZ
// Retail 0x004769A0 constructs the BFME font-library extension.  The
// createFontLibrary caller in W3DGameClient.cpp and the vtable at 0x010F7650
// establish the owner and the inherited SubsystemInterface layout.

namespace _STL
{

// STLport's node allocator entry point is the private
// _STL::__node_alloc<true, 0>::_M_allocate (retail 0x0082E540); this
// TU-local helper reaches it under its real name.
static void *nodePoolAllocate(unsigned int bytes);
template <bool __threads, int __inst>
class __node_alloc
{
	friend void *nodePoolAllocate(unsigned int);
	static void *__cdecl _M_allocate(unsigned int __n);
};
static inline void *nodePoolAllocate(unsigned int bytes) { return __node_alloc<true, 0>::_M_allocate(bytes); }

}

class BFMERetailAsciiString
{
public:
	BFMERetailAsciiString(const char *str);
	void set(const BFMERetailAsciiString &other);
	void releaseBuffer();
};

class UnicodeString : public BFMERetailAsciiString
{
public:
	UnicodeString(const char *str) : BFMERetailAsciiString(str) {}
	~UnicodeString(void) { releaseBuffer(); }
	void set(const UnicodeString &other);
	UnicodeString &operator=(const UnicodeString &other)
	{
		set(other);
		return *this;
	}
};

class SubsystemInterface
{
public:
	SubsystemInterface(void);
	virtual ~SubsystemInterface(void);

	UnicodeString m_bfmeName;
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	BFME_TABLE_SLOT( tableSlot02, SubsystemInterface, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, SubsystemInterface, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	virtual void tableSlot04() = 0;
	virtual void tableSlot05() = 0;
	BFME_TABLE_SLOT( tableSlot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot07, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

struct BfmeTreeHeader
{
	unsigned char m_color;
	unsigned int m_parent;
	BfmeTreeHeader *m_left;
	BfmeTreeHeader *m_right;
};

extern "C" void __identifier("??1?$_Rb_tree@HU?$pair@$$CBHUGen_t_004759f0_p4pod@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_004759f0_p4pod@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_004759f0_p4pod@@@_STL@@@2@@_STL@@QAE@XZ")() throw(...);
extern "C" void __identifier("??1?$_Rb_tree@HU?$pair@$$CBHUGen_t_00475950_p4pod@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_00475950_p4pod@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_00475950_p4pod@@@_STL@@@2@@_STL@@QAE@XZ")() throw(...);

class BfmeMemACA
{
public:
	BfmeMemACA(void)
	{
		m_node = 0;
		m_node = (BfmeTreeHeader *)_STL::nodePoolAllocate(0x18);
		m_count = 0;
		m_node->m_color = 0;
		m_node->m_parent = 0;
		m_node->m_left = m_node;
		m_node->m_right = m_node;
	}
	__forceinline ~BfmeMemACA(void)
	{
		union { void (*symbol)(); void (BfmeMemACA::*member)(); } call;
		call.symbol = &__identifier("??1?$_Rb_tree@HU?$pair@$$CBHUGen_t_00475950_p4pod@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_00475950_p4pod@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_00475950_p4pod@@@_STL@@@2@@_STL@@QAE@XZ");
		(this->*call.member)();
	}

	BfmeTreeHeader *m_node;
	unsigned int m_count;
	unsigned int m_compare;
};

class BfmeMemBCA
{
public:
	BfmeMemBCA(void)
	{
		m_node = 0;
		m_node = (BfmeTreeHeader *)_STL::nodePoolAllocate(0x18);
		m_count = 0;
		m_node->m_color = 0;
		m_node->m_parent = 0;
		m_node->m_left = m_node;
		m_node->m_right = m_node;
	}
	__forceinline ~BfmeMemBCA(void)
	{
		union { void (*symbol)(); void (BfmeMemBCA::*member)(); } call;
		call.symbol = &__identifier("??1?$_Rb_tree@HU?$pair@$$CBHUGen_t_004759f0_p4pod@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_004759f0_p4pod@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_004759f0_p4pod@@@_STL@@@2@@_STL@@QAE@XZ");
		(this->*call.member)();
	}

	BfmeTreeHeader *m_node;
	unsigned int m_count;
};

class BFMERetailFontLibrary : public SubsystemInterface
{
public:
	BFMERetailFontLibrary(void);
	virtual void anchor(void) = 0;

	unsigned int m_fontList;
	unsigned int m_count;
	BfmeMemACA m_fontTreeA;
	BfmeMemBCA m_fontTreeB;

	BFME_TABLE_SLOT( tableSlot01, SubsystemInterface, "?rva00473500LoadFontSubstitution@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot04, SubsystemInterface, "?bfmeGo1111A@BfmeW1111@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, SubsystemInterface, "?d_00476360@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot10, SubsystemInterface, "?call1@Rva00476370Owner@@QAEXH@Z" )
};

BFMERetailFontLibrary::BFMERetailFontLibrary(void)
{
	m_fontList = 0;
	m_count = 0;

	UnicodeString name("TheFontLibrary");
	m_bfmeName = name;
}
