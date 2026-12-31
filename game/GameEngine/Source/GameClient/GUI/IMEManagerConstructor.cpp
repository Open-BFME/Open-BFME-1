// cl: /DNDEBUG /MD /O2 /EHsc

#include "../../../Include/Common/ScalarTypes.h"
#include "../../../Include/Common/bfme_table_slot.h"

extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?dup_0048cd30@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva0048CD40NoOp@@YAXXZ")() throw(...);
extern "C" void __identifier("?setWindow@Rva0048D2D0Input@@QAEXPAVGameWindow@@@Z")() throw(...);
extern "C" void __identifier("?deactivate@Rva0048CD50Input@@QAEXXZ")() throw(...);
extern "C" void __identifier("?decrementAndNotify@Rva0048CDD0CounterNotify@@QAEXXZ")() throw(...);
extern "C" void __identifier("?incrementAndNotify@Rva0048CDD0CounterNotify@@QAEXXZ")() throw(...);
extern "C" void __identifier("?test@Rva0048CDD0CounterNotify@@QBEHXZ")() throw(...);
extern "C" void __identifier("?isMatch@Rva0048CDD0CounterNotify@@QBE_NH@Z")() throw(...);
extern "C" void __identifier("?m@Gen_0048ce60@@QAEHXZ")() throw(...);
extern "C" void __identifier("?get@Rva0048CEF0ByteField@@QBEEXZ")() throw(...);
extern "C" void __identifier("?bfmeGoVGI@BfmeThingVGI@@QAEXPAVBfmeWideVGI@@@Z")() throw(...);
extern "C" void __identifier("?get@Rva0048CF00DwordField@@QBEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_0048d050@@QAEHXZ")() throw(...);
extern "C" void __identifier("?get@Rva0048D170DwordField@@QBEHXZ")() throw(...);
extern "C" void __identifier("?bfmeAtYJ@Gen_0048DE20@@QAEPAVAsciiString@@H@Z")() throw(...);
extern "C" void __identifier("?get@Rva0048D180DwordField@@QBEHXZ")() throw(...);
extern "C" void __identifier("?get@Rva0048D190DwordField@@QBEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_0048d1a0@@QAEHXZ")() throw(...);
extern "C" void __identifier("?serviceIMEMessage@IMEManager@@UAE_NPAXIHH@Z")() throw(...);
extern "C" void __identifier("?get@Rva0048CDC0DwordField@@QBEHXZ")() throw(...);

class GameWindow;

class SubsystemInterface
{
public:
	BFME_TABLE_BASE
	SubsystemInterface();
	virtual ~SubsystemInterface();
	virtual void init() = 0;
	virtual Bool loadIniFilesFromLegend();
	virtual void postProcessLoad();
	virtual void reset() = 0;
	virtual void update() = 0;
	BFME_TABLE_SLOT( slot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	virtual void unidentifiedSlot07();
	virtual void unidentifiedSlot08( Int arg );

	void *m_name;
};

class IMEManagerInterface : public SubsystemInterface
{
public:
	virtual ~IMEManagerInterface() {}
	virtual void attach() = 0;
	virtual void detatchSlot() = 0;
	virtual void enable() = 0;
	virtual void disable() = 0;
	virtual void isEnabled() = 0;
	virtual void isAttachedTo() = 0;
	virtual void getWindow() = 0;
	virtual void isComposing() = 0;
	virtual void getCompositionString() = 0;
	virtual void getCompositionCursorPosition() = 0;
	virtual void getIndexBase() = 0;
	virtual void getCandidateCount() = 0;
	virtual void getCandidate() = 0;
	virtual void getSelectedCandidateIndex() = 0;
	virtual void getCandidatePageSize() = 0;
	virtual void getCandidatePageStart() = 0;
	virtual void serviceIMEMessage() = 0;
	virtual void result() = 0;
};

class IMEManager : public IMEManagerInterface
{
public:
	IMEManager();
	virtual ~IMEManager();
	virtual void init();
	BFME_TABLE_SLOT( reset, SubsystemInterface, "?dup_0048cd30@@YAXXZ" )
	BFME_TABLE_SLOT( update, SubsystemInterface, "?Rva0048CD40NoOp@@YAXXZ" )
	BFME_TABLE_SLOT( attach, SubsystemInterface, "?setWindow@Rva0048D2D0Input@@QAEXPAVGameWindow@@@Z" )
	BFME_TABLE_SLOT( detatchSlot, SubsystemInterface, "?deactivate@Rva0048CD50Input@@QAEXXZ" )
	BFME_TABLE_SLOT( enable, SubsystemInterface, "?decrementAndNotify@Rva0048CDD0CounterNotify@@QAEXXZ" )
	BFME_TABLE_SLOT( disable, SubsystemInterface, "?incrementAndNotify@Rva0048CDD0CounterNotify@@QAEXXZ" )
	BFME_TABLE_SLOT( isEnabled, SubsystemInterface, "?test@Rva0048CDD0CounterNotify@@QBEHXZ" )
	BFME_TABLE_SLOT( isAttachedTo, SubsystemInterface, "?isMatch@Rva0048CDD0CounterNotify@@QBE_NH@Z" )
	BFME_TABLE_SLOT( getWindow, SubsystemInterface, "?m@Gen_0048ce60@@QAEHXZ" )
	BFME_TABLE_SLOT( isComposing, SubsystemInterface, "?get@Rva0048CEF0ByteField@@QBEEXZ" )
	BFME_TABLE_SLOT( getCompositionString, SubsystemInterface, "?bfmeGoVGI@BfmeThingVGI@@QAEXPAVBfmeWideVGI@@@Z" )
	BFME_TABLE_SLOT( getCompositionCursorPosition, SubsystemInterface, "?get@Rva0048CF00DwordField@@QBEHXZ" )
	BFME_TABLE_SLOT( getIndexBase, SubsystemInterface, "?m@Gen_0048d050@@QAEHXZ" )
	BFME_TABLE_SLOT( getCandidateCount, SubsystemInterface, "?get@Rva0048D170DwordField@@QBEHXZ" )
	BFME_TABLE_SLOT( getCandidate, SubsystemInterface, "?bfmeAtYJ@Gen_0048DE20@@QAEPAVAsciiString@@H@Z" )
	BFME_TABLE_SLOT( getSelectedCandidateIndex, SubsystemInterface, "?get@Rva0048D180DwordField@@QBEHXZ" )
	BFME_TABLE_SLOT( getCandidatePageSize, SubsystemInterface, "?get@Rva0048D190DwordField@@QBEHXZ" )
	BFME_TABLE_SLOT( getCandidatePageStart, SubsystemInterface, "?m@Gen_0048d1a0@@QAEHXZ" )
	BFME_TABLE_SLOT( serviceIMEMessage, SubsystemInterface, "?serviceIMEMessage@IMEManager@@UAE_NPAXIHH@Z" )
	BFME_TABLE_SLOT( result, SubsystemInterface, "?get@Rva0048CDC0DwordField@@QBEHXZ" )

private:
	Int m_result;
	GameWindow *m_window;
	void *m_context;
	void *m_oldContext;
	Int m_disabled;
	Bool m_composing;
	unsigned short m_compositionString[0x801];
	unsigned short m_resultsString[0x801];
	char m_padding2022[0x1002];
	Int m_compositionCursorPos;
	Int m_compositionStringLength;
	Int m_indexBase;
	Int m_pageStart;
	Int m_pageSize;
	Int m_selectedIndex;
	Int m_candidateCount;
	void *m_candidateString;
	Bool m_unicodeIME;
	char m_padding3045[3];
	Int m_compositionCharsDisplayed;
	GameWindow *m_candidateWindow;
	GameWindow *m_statusWindow;
	GameWindow *m_candidateTextArea;
	GameWindow *m_candidateUpArrow;
	GameWindow *m_candidateDownArrow;
};

IMEManager::IMEManager()
{
	m_result = 0;
	m_window = 0;
	m_context = 0;
	m_oldContext = 0;
	m_disabled = 0;
	m_composing = false;
	m_compositionCursorPos = 0;
	m_compositionStringLength = 0;
	m_indexBase = 1;
	m_pageStart = 0;
	m_pageSize = 0;
	m_selectedIndex = 0;
	m_candidateCount = 0;
	m_candidateString = 0;
	m_unicodeIME = false;
	m_compositionCharsDisplayed = 0;
	m_candidateWindow = 0;
	m_statusWindow = 0;
	m_candidateTextArea = 0;
	m_candidateUpArrow = 0;
	m_candidateDownArrow = 0;
	for ( Int i = 0; i < 0x801; ++i )
	{
		m_compositionString[i] = 0;
		m_resultsString[i] = 0;
	}
}
