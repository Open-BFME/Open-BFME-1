// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// GameClient::~GameClient -- retail RVA 0x00431380 (1046 bytes; ret at +0x415).
// Identity: the body installs vtables 0x010F37F0 / 0x010F37DC and then the
// Snapshot vtable 0x01073744 before ~SubsystemInterface.  0x010F37F0 is the
// Zero Hour GameClient vtable: its slots hold the matched GameClient::reset
// (0x00431900), setFrame (0x004318A0), registerDrawable (0x0042E530),
// findDrawableByID (0x00430AF0), firstDrawable (0x004318B0),
// iterateDrawablesInRegion (0x0042E570), destroyDrawable (0x00431110) and
// getFrame (0x004318C0) in Zero Hour's declaration order.  The body is Zero
// Hour's ~GameClient (GameClient.cpp) with BFME's subsystem set, followed by
// the member destructors of BFME's layout.
// Zero Hour's GameClient.h has a different member layout, so the class here
// is the BFME layout this body and the matched siblings witness.
//
// The 0x0110C2D8 class that was once filed under this name is
// Rva00597FC0Client (identity_evidence/00431380-gameclient-vs-00597fc0-client.md).
// Levers: /D_STLP_USE_STATIC_LIB (inline node_alloc threshold), an undefined
// explicit specialisation of the drawable hashtable destructor (retail calls
// 0x00430CA0 out of line), and a plain `delete TheDrawGroupInfo`.

class VideoPlayerInterface;
extern VideoPlayerInterface *TheVideoPlayer;

#include "../../../Libraries/Source/string/StringBase.h"
#include "ascii_string.h"
#include <list>
#include <vector>
#include <hash_map>

#include "../../Include/Common/ScalarTypes.h"


typedef UnsignedInt TranslatorID;

enum { MAX_CLIENT_TRANSLATORS = 32 };

class Drawable
{
public:
	Drawable *getNextDrawable() const { return m_nextDrawable; }
	char m_unmodelled_000[0x104];
	Drawable *m_nextDrawable;
};

// Same drawable lookup instantiation as the matched GameClient::reset TU.
struct Gen_t_00430ca0_p12cd { int a[3]; };
typedef _STL::pair<const int, Gen_t_00430ca0_p12cd> GameClientDrawableHashPair;
typedef _STL::hashtable<GameClientDrawableHashPair, int, _STL::hash<int>,
	_STL::_Select1st<GameClientDrawableHashPair>, _STL::equal_to<int>,
	_STL::allocator<GameClientDrawableHashPair> > GameClientDrawableHash;
// Retail calls this instantiation's destructor out of line (0x00430CA0).
template<> GameClientDrawableHash::~hashtable();

class SubsystemInterface
{
public:
	virtual ~SubsystemInterface();
	virtual void init() = 0;
	char *m_name;
};

class Xfer;
class Snapshot
{
public:
	virtual ~Snapshot() {}
	// BFME slot order (Common/System/snapshot.h); ilt_oracle confirms the three
	// GameClient overrides below as protected at 0x00430540, 0x004318E0 and 0x00432010.
	virtual void LoadPostProcess( void ) = 0;
	virtual const char *GetSnapshotName( void ) = 0;
	virtual void DoXfer( Xfer &xfer ) = 0;
};

class MessageStream
{
public:
	void removeTranslator( TranslatorID id );
};
extern MessageStream *TheMessageStream;

struct DrawGroupInfo
{
	AsciiString m_fontName;
};
extern DrawGroupInfo *TheDrawGroupInfo;

#define BFME_DELETABLE(T) class T { public: virtual ~T(); };
BFME_DELETABLE(CampaignManager)
BFME_DELETABLE(RayEffectSystem)
BFME_DELETABLE(HotKeyManager)
BFME_DELETABLE(InGameUI)
BFME_DELETABLE(Shell)
BFME_DELETABLE(IMEManager)
BFME_DELETABLE(GameWindowManager)
BFME_DELETABLE(Mouse)
BFME_DELETABLE(AnimationSoundClientBehaviorGlobal)
BFME_DELETABLE(TerrainVisual)
BFME_DELETABLE(Display)
BFME_DELETABLE(LanguageFilter)
BFME_DELETABLE(VideoPlayer)
BFME_DELETABLE(Anim2DCollection)
BFME_DELETABLE(ImageCollection)
BFME_DELETABLE(Keyboard)
BFME_DELETABLE(Rva0048EC80Manager)
BFME_DELETABLE(SnowManager)
BFME_DELETABLE(CloudEffectSystem)
BFME_DELETABLE(CloudSystem)
#undef BFME_DELETABLE

class FontLibrary
{
public:
	virtual ~FontLibrary();
	virtual void init();
	virtual void slot08();
	virtual void slot0c();
	virtual void reset();			// +0x10
};

// Retail 0x012F19E8: only its slot +0x24 is called here; identity unproven.
struct Rva00579160Manager
{
	virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual void slot0c();
	virtual void slot10(); virtual void slot14(); virtual void slot18(); virtual void slot1c();
	virtual void slot20();
	virtual void slot24();
};

// Header template manager: non-virtual destructor 0x0048C5B0 (ledger name).
class Gen_0048C5B0
{
public:
	~Gen_0048C5B0();
};

extern CampaignManager *TheCampaignManager;
extern RayEffectSystem *TheRayEffects;
extern HotKeyManager *TheHotKeyManager;
extern InGameUI *TheInGameUI;
extern Shell *TheShell;
class IMEManagerInterface;
extern IMEManagerInterface *TheIMEManager;
// Retail 0x012F19E8 is ?g_rva012F19E8WindowManager@@3PAVWindowManager@@A (data_rows.csv,
// GUI/WindowManager.cpp); Rva00579160TheManager was only a pin.
class WindowManager;
extern WindowManager *g_rva012F19E8WindowManager;
#define Rva00579160TheManager ( *(Rva00579160Manager **)&g_rva012F19E8WindowManager )
extern GameWindowManager *TheWindowManager;
extern FontLibrary *TheFontLibrary;
extern Mouse *TheMouse;
class AnimationSoundModuleManager;
extern AnimationSoundModuleManager *TheAnimationSoundModuleManager;
extern TerrainVisual *TheTerrainVisual;
extern Display *TheDisplay;
// Retire ?TheHeaderTemplateManager@@3PAVGen_0048C5B0@@A
extern "C" Gen_0048C5B0 *__identifier("?TheHeaderTemplateManager@@3PAVHeaderTemplateManager@@A");
#define TheHeaderTemplateManager __identifier("?TheHeaderTemplateManager@@3PAVHeaderTemplateManager@@A")
extern LanguageFilter *TheLanguageFilter;

extern Anim2DCollection *TheAnim2DCollection;
extern ImageCollection *TheMappedImageCollection;
extern Keyboard *TheKeyboard;
class DisplayStringManager;
extern DisplayStringManager *TheDisplayStringManager;
extern SnowManager *TheSnowManager;
extern CloudEffectSystem *TheCloudEffectSystem;
extern CloudSystem *TheCloudSystem;

void Gen_00510b50();	// 0x00510B50, BFME shutdown step run first

class CommandTranslator;

class GameClient : public SubsystemInterface, public Snapshot
{
public:
	struct DrawableTOCEntry
	{
		AsciiString name;
		UnsignedShort id;
	};
	typedef _STL::list<DrawableTOCEntry> DrawableTOCList;

	virtual ~GameClient();
	virtual void destroyDrawable( Drawable *draw );
protected:
	virtual void LoadPostProcess( void );
	virtual const char *GetSnapshotName( void );
	virtual void DoXfer( Xfer &xfer );
public:

	UnsignedInt m_frame;					// +0x0c
	Drawable *m_drawableList;				// +0x10
	GameClientDrawableHash m_drawableHash;			// +0x14
	UnsignedInt m_nextDrawableID;				// +0x28
	TranslatorID m_translators[ MAX_CLIENT_TRANSLATORS ];	// +0x2c
	UnsignedInt m_numTranslators;				// +0xac
	CommandTranslator *m_commandTranslator;			// +0xb0
	UnsignedInt m_rva00431380Field0B4;			// +0xb4
	AsciiString m_rva00431380String0B8;			// +0xb8
	char m_unmodelled_0bc[0xe0 - 0xbc];
	// Retail's destructor destroys this list through the incremental-link thunk at
	// 0x00448DD3 (body 0x000FD750), so the DIR32 operand is the thunk. The
	// destructor's decorated spelling, so `repair_queue.py pass-test` can find this
	// unit: ??1?$list@PAVDrawable@@V?$allocator@PAVDrawable@@@_STL@@@_STL@@QAE@XZ.
	// ilt_oracle CONFIRMS it at that slot (p_false 5.9e-4) and symbols.csv pins it
	// there; the same body also backs the game's Drawable list teardown, whose
	// gen_small grid row keeps its own name.
	_STL::list<Drawable *> m_rva00431380List0E0;		// +0xe0
	_STL::vector<Drawable *> m_rva00431380Vector0E4;	// +0xe4
	DrawableTOCList m_drawableTOC;				// +0xf0
	_STL::list<Drawable *> m_rva00431380Lists0F4[ 10 ];	// +0xf4
};

// ??1GameClient@@UAE@XZ
GameClient::~GameClient()
{
	Gen_00510b50();

	delete TheDrawGroupInfo;
	TheDrawGroupInfo = NULL;

	// clear any drawable TOC we might have
	m_drawableTOC.clear();

	if(TheCampaignManager)
		delete TheCampaignManager;
	TheCampaignManager = NULL;

	// destroy all Drawables
	Drawable *draw, *nextDraw;
	for( draw = m_drawableList; draw; draw = nextDraw )
	{
		nextDraw = draw->getNextDrawable();
		destroyDrawable( draw );
	}
	m_drawableList = NULL;

	delete TheRayEffects;
	TheRayEffects = NULL;

	delete TheHotKeyManager;
	TheHotKeyManager = NULL;

	delete TheInGameUI;
	TheInGameUI = NULL;

	delete TheShell;
	TheShell = NULL;

	delete (IMEManager *)TheIMEManager;
	TheIMEManager = NULL;

	if (Rva00579160TheManager)
		Rva00579160TheManager->slot24();

	delete TheWindowManager;
	TheWindowManager = NULL;

	if (TheFontLibrary)
	{
		TheFontLibrary->reset();
		delete TheFontLibrary;
		TheFontLibrary = NULL;
	}

	delete TheMouse;
	TheMouse = NULL;

	delete (AnimationSoundClientBehaviorGlobal *)TheAnimationSoundModuleManager;
	TheAnimationSoundModuleManager = NULL;

	delete TheTerrainVisual;
	TheTerrainVisual = NULL;

	delete TheDisplay;
	TheDisplay = NULL;

	delete TheHeaderTemplateManager;
	TheHeaderTemplateManager = NULL;

	delete TheLanguageFilter;
	TheLanguageFilter = NULL;

	delete ((VideoPlayer *&)TheVideoPlayer);
	((VideoPlayer *&)TheVideoPlayer) = NULL;

	// destroy all translators
	for( UnsignedInt i = 0; i < m_numTranslators; i++ )
		TheMessageStream->removeTranslator( m_translators[ i ] );
	m_numTranslators = 0;
	m_commandTranslator = NULL;

	delete TheAnim2DCollection;
	TheAnim2DCollection = NULL;

	delete TheMappedImageCollection;
	TheMappedImageCollection = NULL;

	delete TheKeyboard;
	TheKeyboard = NULL;

	delete reinterpret_cast<Rva0048EC80Manager *>(TheDisplayStringManager);
	TheDisplayStringManager = NULL;

	delete TheSnowManager;
	TheSnowManager = NULL;

	delete TheCloudEffectSystem;
	TheCloudEffectSystem = NULL;

	delete TheCloudSystem;
	TheCloudSystem = NULL;
}
