// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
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

#include <list>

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

#include "string_base.h"

#include "ascii_string.h"

struct BfmeFontEntry
{
	AsciiString sourcePath;
	AsciiString value;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/GlobalLanguage.h
// BFME added m_period/m_comma/m_colon/m_language and five more FontDesc slots over the
// ZH original; field names past the recovered ones are TU-local placeholders, matching
// GlobalLanguageConstructor.cpp's layout for the same class.
class GlobalLanguage : public SubsystemInterface
{
public:
	virtual ~GlobalLanguage();

private:
	BfmeLiteralString m_period;
	BfmeLiteralString m_comma;
	BfmeLiteralString m_colon;
	BFMERetailAsciiString m_unicodeFontName;
	BFMERetailAsciiString m_unicodeFontFileName;
	BFMERetailAsciiString m_language;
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
	std::list<BfmeFontEntry> m_localFonts;
public:
	BFME_TABLE_SLOT( tableSlot01, SubsystemInterface, "?init@GlobalLanguage@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, SubsystemInterface, "?Rva00438F90Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot05, SubsystemInterface, "?Rva0043A120@@YAXXZ" )
};

// ??1GlobalLanguage@@UAE@XZ
GlobalLanguage::~GlobalLanguage()
{
}
