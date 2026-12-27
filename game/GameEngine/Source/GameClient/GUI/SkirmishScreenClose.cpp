// cl: /O2 /Ob0 /DNDEBUG /MD
//
// BFME Skirmish.apt close/profile-popup callback, retail 0x0057CE00.

extern "C" void __identifier("?bfmeBuildAN@BfmeLevelAN@@QAEPADIHHHHHHH@Z")() throw(...);
class WindowManager
{
public:
	__forceinline void unidentified_00015235(int movie, const char *function, int argumentCount, const void *argument1, const void *argument2, int unused1, int unused2, int unused3)
	{
		union { void (*symbol)(); void (WindowManager::*member)(int, const char *, int, const void *, const void *, int, int, int); } call;
		call.symbol = &__identifier("?bfmeBuildAN@BfmeLevelAN@@QAEPADIHHHHHHH@Z");
		(this->*call.member)(movie, function, argumentCount, argument1, argument2, unused1, unused2, unused3);
	}
	// Pinned to the scripted-UI dispatcher ILT ?j_00015235@@YAXXZ (body 0x004675F0).
	void hideQuitMenu();
	// Nothing defines this name; its pin is the five-byte ILT ?j_000290d2@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?hideQuitMenu@WindowManager@@QAEXXZ=?j_000290d2@@YAXXZ")
};

extern WindowManager *g_rva012F19E8WindowManager;	// retail 0x012F19E8

class SkirmishPreferences
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void close();

	bool unidentified_00017AF8();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00017af8@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?unidentified_00017AF8@SkirmishPreferences@@QAE_NXZ=?j_00017af8@@YAXXZ")

private:
	char m_unmodelled[ 0x50 ];
};

class SkirmishGameInfoState
{
public:
	virtual void reset( bool resetGame );
};

class SkirmishGameInfo
{
private:
	char m_unmodelled[ 0x58 ];

public:
	SkirmishGameInfoState m_state;
};

extern SkirmishGameInfo *TheSkirmishGameInfo;
class BfmeAptScreenSkirmish;
extern BfmeAptScreenSkirmish *Rva012F4B54Skirmish;

class BfmeAptScreenSkirmish
{
public:
	void _bfme_close( int argument );
	void _bfme_refreshProfile();

private:
	char m_unmodelled_250[ 0x250 ];
	int m_movie;
	char m_unmodelled_254[ 0x158 ];
	SkirmishPreferences m_preferences;
	int m_state;
	char m_unmodelled_404[ 5 ];
	bool m_profileOpen;
};

// ?_bfme_close@BfmeAptScreenSkirmish@@QAEXH@Z
void BfmeAptScreenSkirmish::_bfme_close( int )
{
	int state = m_state;
	if( state == 2 || state == 4 )
	{
		g_rva012F19E8WindowManager->unidentified_00015235(
			m_movie, "PopUpControl", 1, "close", 0, 0, 0, 0 );
		m_profileOpen = true;
		m_state = 7;
		_bfme_refreshProfile();

		if( !m_preferences.unidentified_00017AF8() )
		{
			m_preferences.close();

			if( TheSkirmishGameInfo )
				TheSkirmishGameInfo->m_state.reset( true );

			void *screen = reinterpret_cast<void * &>(Rva012F4B54Skirmish);
			TheSkirmishGameInfo = 0;
			if( screen )
				g_rva012F19E8WindowManager->hideQuitMenu();
		}
		return;
	}

	if( state != 3 )
		return;

	g_rva012F19E8WindowManager->unidentified_00015235(
		m_movie, "PopUpControl", 1, "close", 0, 0, 0, 0 );
	m_profileOpen = true;
	m_state = 7;
	_bfme_refreshProfile();
}
