// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/gamewindowlist /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad
// Open-BFME: GameWindowTransitionsHandler destructor at retail 0x0048B410.
// The named GameWindowManager::init/delete path, constructor vptr 0x010F9610,
// and the four handler fields establish the owner.  These declarations keep
// the BFME map/list layout local to this destructor TU.  Retail's call below
// is KERNEL32.dll!DeleteCriticalSection at IAT VA 0x01358D0C; bfmeInitDXB is
// retained only as the ABI alias that already reproduces that import.

// stlport
#define _STLP_USE_STATIC_LIB 1
#include <hash_map>
#include <list>

#include "../../../Include/Common/ScalarTypes.h"
#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?initialize@Rva00489390Object@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeClear964@BfmeClear964@@QAEXXZ")() throw(...);
extern "C" void __identifier("?update@GameWindowTransitionsHandler@@QAEXXZ")() throw(...);

class SubsystemInterface
{
public:
	virtual ~SubsystemInterface( void );
	virtual void init( void ) = 0;
	virtual bool loadIniFilesFromLegend( void );
	virtual void postProcessLoad( void );
	virtual void reset( void ) = 0;
	virtual void update( void ) = 0;
	virtual bool rva00067940( int arg );
	virtual void draw( void ) { }
	virtual void unidentifiedSlot08( int arg );

	char m_name[4];
};

class TransitionGroup
{
public:
	void reset( void );
	~TransitionGroup( void );
};

class BFMETransitionGroup
{
public:
	~BFMETransitionGroup( void );
};

// The retail transition map's first member starts at this+0x08 and occupies
// 0x14 bytes.  Its destructor is the existing ICF body reached by ILT 0x99C6.
struct Gen_t_0048b1a0_p12cd
{
	int a[3];
	Gen_t_0048b1a0_p12cd();
	Gen_t_0048b1a0_p12cd(const Gen_t_0048b1a0_p12cd &);
	~Gen_t_0048b1a0_p12cd();
	Gen_t_0048b1a0_p12cd &operator=(const Gen_t_0048b1a0_p12cd &);
};
bool operator==(const Gen_t_0048b1a0_p12cd &, const Gen_t_0048b1a0_p12cd &);
bool operator<(const Gen_t_0048b1a0_p12cd &, const Gen_t_0048b1a0_p12cd &);
typedef _STL::pair<const int, Gen_t_0048b1a0_p12cd> TgPair_hash_int_p12cd_0048b1a0;
typedef _STL::hashtable<TgPair_hash_int_p12cd_0048b1a0, int,
	_STL::hash<int>, _STL::_Select1st<TgPair_hash_int_p12cd_0048b1a0>,
	_STL::equal_to<int>, _STL::allocator<TgPair_hash_int_p12cd_0048b1a0> >
	TransitionMap;

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection( void *criticalSection );

class GameWindowTransitionsHandler : public SubsystemInterface
{
public:
	BFME_TABLE_BASE
	virtual ~GameWindowTransitionsHandler( void );
	BFME_TABLE_SLOT( init, GameWindowTransitionsHandler, "?initialize@Rva00489390Object@@QAEXXZ" )
	BFME_TABLE_SLOT( reset, GameWindowTransitionsHandler, "?bfmeClear964@BfmeClear964@@QAEXXZ" )
	BFME_TABLE_SLOT( update, GameWindowTransitionsHandler, "?update@GameWindowTransitionsHandler@@QAEXXZ" )

private:
	typedef std::list<TransitionGroup *> TransitionGroupList;

	TransitionMap m_transitionMap;
	TransitionGroupList m_transitionGroupList;
	TransitionGroup *m_currentGroup;
	TransitionGroup *m_pendingGroup;
	TransitionGroup *m_drawGroup;
	TransitionGroup *m_secondaryDrawGroup;
	Int m_unknown30;
	Int m_unknown34[6];
	bool m_unknown4C;
	bool m_unknown4D;
	Int m_unknown50;
	bool m_unknown54;
	bool m_unknown55;
};

// ??1GameWindowTransitionsHandler@@UAE@XZ
GameWindowTransitionsHandler::~GameWindowTransitionsHandler( void )
{
	if (m_currentGroup)
	{
		m_currentGroup->reset();
		m_currentGroup = NULL;
	}
	if (m_pendingGroup)
	{
		m_pendingGroup->reset();
		m_pendingGroup = NULL;
	}
	if (m_drawGroup)
	{
		m_drawGroup->reset();
		m_drawGroup = NULL;
	}
	if (m_secondaryDrawGroup)
	{
		m_secondaryDrawGroup->reset();
		m_secondaryDrawGroup = NULL;
	}

	if (m_unknown4C)
	{
		DeleteCriticalSection( &m_unknown34[0] );
		m_unknown4C = 0;
	}

	TransitionGroupList::iterator it = m_transitionGroupList.begin();
	while (it != m_transitionGroupList.end())
	{
		TransitionGroup *g = *it;
		delete reinterpret_cast<BFMETransitionGroup *>(g);
		it = m_transitionGroupList.erase(it);
	}
}
