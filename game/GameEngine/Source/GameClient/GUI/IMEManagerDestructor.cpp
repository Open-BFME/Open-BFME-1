// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// BFME IMEManager destructor, retail 0x0048D8B0 (216 bytes).
//
// The owner is established by the IMEManager constructor's 0x010F9978 vtable,
// the existing IMEManager methods in this directory, and GameClient's
// CreateIMEManagerInterface/delete path.  The candidate fields below are the
// offsets read by this body; the long composition buffers are intentionally
// represented by one opaque span because this destructor does not inspect them.

#include "unicode_string.h"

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

// Keep the array form visible so MSVC emits the retail operator delete[]
// target (0x00881EF0), rather than folding this array cleanup onto scalar
// operator delete at 0x00881EB0.
void __cdecl operator delete []( void *memory );

class GameWindow
{
};

class GameWindowManager
{
public:
	virtual void slot00(); virtual void slot01(); virtual void slot02();
	virtual void slot03(); virtual void slot04(); virtual void slot05();
	virtual void slot06(); virtual void slot07(); virtual void slot08();
	virtual void slot09(); virtual void slot10(); virtual void slot11();
	virtual void slot12(); virtual void slot13(); virtual void slot14();
	virtual void slot15(); virtual void slot16(); virtual void slot17();
	virtual void slot18(); virtual void slot19(); virtual void slot20();
	virtual void slot21(); virtual void slot22(); virtual void slot23();
	virtual void slot24(); virtual void slot25(); virtual void slot26();
	virtual void slot27(); virtual void slot28(); virtual void slot29();
	virtual void winDestroy( GameWindow *window );
};

extern GameWindowManager *TheWindowManager;
// Retail 0x012ED238 is ?ApplicationHWnd@@3PAXA (data_rows.csv,
// Win32Device/GameClient/Win32Mouse_translateEvent.cpp); Rva0048CD50WindowHandle was only a pin.
extern void *ApplicationHWnd;
#define Rva0048CD50WindowHandle ( *(void **)&ApplicationHWnd )

extern "C"
{
	void *__stdcall ImmAssociateContext( void *window, void *context );
	int __stdcall ImmReleaseContext( void *window, void *context );
	int __stdcall ImmDestroyContext( void *context );
}

class SubsystemInterface
{
public:
	BFME_TABLE_BASE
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
	virtual ~IMEManager();
	virtual void init();
	BFME_TABLE_SLOT( reset, SubsystemInterface, "?dup_0048cd30@@YAXXZ" )
	BFME_TABLE_SLOT( update, SubsystemInterface, "?Rva0048CD40NoOp@@YAXXZ" )
	BFME_TABLE_SLOT( attach, SubsystemInterface, "?setWindow@Rva0048D2D0Input@@QAEXPAVGameWindow@@@Z" )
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
	BFME_TABLE_SLOT( detatchSlot, SubsystemInterface, "?deactivate@Rva0048CD50Input@@QAEXXZ" )

private:
	int m_result;                                      // +0x08
	GameWindow *m_window;                              // +0x0c
	void *m_context;                                   // +0x10
	void *m_oldContext;                                // +0x14
	int m_disabled;                                    // +0x18
	Bool m_composing;                                  // +0x1c
	char m_padding1d[0x303c - 0x1d];
	int m_candidateCount;                              // +0x303c
	UnicodeString *m_candidateString;                   // +0x3040
	char m_padding3044[8];
	GameWindow *m_candidateWindow;                     // +0x304c
	GameWindow *m_statusWindow;                        // +0x3050
};

// ??1IMEManager@@UAE@XZ
IMEManager::~IMEManager()
{
	if ( m_candidateWindow != 0 )
		TheWindowManager->winDestroy( m_candidateWindow );
	if ( m_statusWindow != 0 )
		TheWindowManager->winDestroy( m_statusWindow );
	if ( m_candidateString != 0 )
	{
		delete [] m_candidateString;
	}

	// IMEManager's vtable slot 10 is the existing 0x000155C3 thunk to
	// the byte-verified detatch body at 0x0048CD50.
	detatchSlot();
	ImmAssociateContext( Rva0048CD50WindowHandle, m_oldContext );
	ImmReleaseContext( Rva0048CD50WindowHandle, m_oldContext );
	if ( m_context != 0 )
		ImmDestroyContext( m_context );
}
