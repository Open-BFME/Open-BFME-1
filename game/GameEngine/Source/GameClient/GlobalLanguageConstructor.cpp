// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB
#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva00438F90Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva0043A120@@YAXXZ")() throw(...);
extern "C" void __identifier("?init@GlobalLanguage@@UAEXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);

#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// stlport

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

class SubsystemInterface
{
public:
	SubsystemInterface();
	virtual ~SubsystemInterface();

private:
	unsigned int m_name;
public:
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

class BFMERetailAsciiString
{
public:
	BFMERetailAsciiString() : m_data(0) {}
	BFMERetailAsciiString(const char *text);
	~BFMERetailAsciiString() { releaseBuffer(); }

	void clear() { releaseBuffer(); }
	void releaseBuffer();

private:
	void *m_data;
};

class BfmeLiteralString : public BFMERetailAsciiString
{
public:
	BfmeLiteralString(const char *text) : BFMERetailAsciiString(text) {}
};

struct FontDesc
{
	FontDesc();
	BFMERetailAsciiString name;
	int size;
	unsigned char bold;
};

class HeaderTemplateString
{
	public:
	HeaderTemplateString();
	HeaderTemplateString(const HeaderTemplateString &other);
	~HeaderTemplateString();

private:
	void *m_text;
};

// ?HeaderTemplateGetRegistryLanguage@@YA?AVHeaderTemplateString@@XZ => jmp ?GetRegistryLanguage@@YA?AVAsciiString@@XZ
HeaderTemplateString HeaderTemplateGetRegistryLanguage();
// Pinned at ILT 0x000132AF, which jumps to the matched GetRegistryLanguage.
#pragma comment(linker, "/alternatename:?HeaderTemplateGetRegistryLanguage@@YA?AVHeaderTemplateString@@XZ=?GetRegistryLanguage@@YA?AVAsciiString@@XZ")

struct BfmeFontListNode
{
	BfmeFontListNode *next;
	BfmeFontListNode *prev;
};

class BfmeFontList
{
public:
	__forceinline BfmeFontList()
	{
		m_node = 0;
		BfmeFontListNode *node = (BfmeFontListNode *)_STL::nodePoolAllocate(0x10);
		node->next = node;
		node->prev = node;
		m_node = node;
	}
	~BfmeFontList();

private:
	BfmeFontListNode *m_node;
};

class GlobalLanguage : public SubsystemInterface
{
public:
	GlobalLanguage();
	virtual ~GlobalLanguage();

private:
	BfmeLiteralString m_period;
	BfmeLiteralString m_comma;
	BfmeLiteralString m_colon;
	BFMERetailAsciiString m_unicodeFontName;
	BFMERetailAsciiString m_unicodeFontFileName;
	HeaderTemplateString m_language;
	unsigned char m_useHardWrap;
	int m_militaryCaptionSpeed;
	FontDesc m_copyrightFont;
	FontDesc m_messageFont;
	FontDesc m_militaryCaptionTitleFont;
	FontDesc m_militaryCaptionFont;
	FontDesc m_font04;
	FontDesc m_superweaponCountdownNormalFont;
	FontDesc m_superweaponCountdownReadyFont;
	FontDesc m_namedTimerCountdownNormalFont;
	FontDesc m_namedTimerCountdownReadyFont;
	FontDesc m_drawableCaptionFont;
	FontDesc m_defaultWindowFont;
	FontDesc m_defaultDisplayStringFont;
	FontDesc m_tooltipFontName;
	FontDesc m_nativeDebugDisplay;
	FontDesc m_drawGroupInfoFont;
	FontDesc m_creditsTitleFont;
	FontDesc m_creditsPositionFont;
	FontDesc m_creditsNormalFont;
	FontDesc m_font18;
	FontDesc m_font19;
	FontDesc m_font20;
	FontDesc m_font21;
	float m_resolutionFontSizeAdjustment;
	BfmeFontList m_localFonts;
public:
	BFME_TABLE_SLOT( tableSlot01, SubsystemInterface, "?init@GlobalLanguage@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, SubsystemInterface, "?Rva00438F90Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot05, SubsystemInterface, "?Rva0043A120@@YAXXZ" )
};

// ??0GlobalLanguage@@QAE@XZ
GlobalLanguage::GlobalLanguage()
	: SubsystemInterface()
	, m_period(".")
	, m_comma(",")
	, m_colon(":")
	, m_unicodeFontName()
	, m_unicodeFontFileName()
	, m_language(HeaderTemplateGetRegistryLanguage())
	, m_useHardWrap(0)
	, m_militaryCaptionSpeed(0)
	, m_resolutionFontSizeAdjustment(0.7f)
	, m_localFonts()
{
	m_unicodeFontName.clear();
	m_unicodeFontFileName.clear();
	m_unicodeFontName.clear();
}

// Nothing defines ??1BfmeFontList@@QAE@XZ; its pin 0x00439E40 is the matched list-base body at 0x00439E40,
// so bind the declaration there instead of adding a second body.
#pragma comment(linker, "/alternatename:??1BfmeFontList@@QAE@XZ=??1?$_List_base@UGen_t_00439e40_p8cd@@V?$allocator@UGen_t_00439e40_p8cd@@@_STL@@@_STL@@QAE@XZ")
// Nothing defines ??1HeaderTemplateString@@QAE@XZ; its pin 0x00887940 is the matched StringBase<char> releaseBuffer body at 0x00887940,
// so bind the declaration there instead of adding a second body.
#pragma comment(linker, "/alternatename:??1HeaderTemplateString@@QAE@XZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
