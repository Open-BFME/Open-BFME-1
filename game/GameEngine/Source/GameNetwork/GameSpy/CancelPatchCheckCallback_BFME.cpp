// cl: /D_STLP_USE_STATIC_LIB /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/asciistring_downloadmanager /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Igame/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad
// stlport

typedef unsigned char Bool;

#include <list>

class QueuedDownload
{
public:
	~QueuedDownload();
};

template<> void _STL::_List_base<QueuedDownload, _STL::allocator<QueuedDownload> >::clear();

struct BfmeThingBHG
{
	char m_bfmeHead[0x259];
	Bool m_bfmeFlag;
};

class BfmeAptScreenMainMenu;
extern BfmeAptScreenMainMenu *g_rva012F49B4MainMenu;
extern Bool s_asyncDNSLookupInProgress;
extern volatile unsigned char g_rva012F7178PatchCheckLayoutActive;
Bool checkingForPatchBeforeGameSpy = 0;	// retail 0x012F7160
extern int checksLeftBeforeOnline;

extern "C" void __identifier("?Rva004C5490@@YAXXZ")() throw(...);
static __forceinline void b_00042a50()
{
    typedef void (__cdecl *Function)();
    reinterpret_cast<Function>(&__identifier("?Rva004C5490@@YAXXZ"))();
}

extern std::list<QueuedDownload> queuedDownloads;
extern char *MOTDBuffer;
char *configBuffer = 0;	// retail 0x012F7174

void CancelPatchCheckCallback(void)
{
	BfmeThingBHG *state = reinterpret_cast<BfmeThingBHG * &>(g_rva012F49B4MainMenu);

	s_asyncDNSLookupInProgress = 0;
	if (state)
		state->m_bfmeFlag = 0;

	checkingForPatchBeforeGameSpy = 0;
	checksLeftBeforeOnline = 0;
	if (g_rva012F7178PatchCheckLayoutActive)
	{
		b_00042a50();
		g_rva012F7178PatchCheckLayoutActive = 0;
	}

	queuedDownloads.clear();

	if (MOTDBuffer)
	{
		delete[] MOTDBuffer;
		MOTDBuffer = 0;
	}
	if (configBuffer)
	{
		delete[] configBuffer;
		configBuffer = 0;
	}
}
