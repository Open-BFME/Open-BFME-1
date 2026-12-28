// ??1ExperienceLevelSystem@@UAE@XZ
// The complete destructor for the BFME experience subsystem at retail RVA
// 0x00380D30.  Its constructor and update body establish the member order.
// Retail reaches the scalar-table destructor and cleanup through ILT thunks,
// so both are called through a file-scope member-pointer union over the thunk
// address; the local copy keeps one temp live across the destructor call the
// way `delete` did, which is what the retail register shape requires.
// stlport

#define _STLP_NO_EXCEPTIONS 1
#include <cstring>
void __cdecl operator delete(void *block);
#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);

extern "C" void *(__cdecl *_imp__memmove)(void *, const void *, unsigned int);
#define bfme_memmove_ptr _imp__memmove
#define memmove (*bfme_memmove_ptr)
#include <hash_map>
#include <list>
#include <vector>
#undef memmove

#include "../../Include/Common/ScalarTypes.h"

extern void j_00016e6e();	// ILT -> ExperienceScalarTable::~ExperienceScalarTable
extern void j_00002568();	// ILT -> ExperienceLevelSystem::cleanup

class SubsystemInterface
{
public:
	virtual ~SubsystemInterface();
	virtual void init() = 0;
	virtual void loadIniFilesFromLegend() {}
	virtual void reset() = 0;
	virtual void update() = 0;
	virtual void draw() {}

private:
	void *m_name;
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot07, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

struct Gen_t_003808e0_p12cd
{
	int m_words[3];
	Gen_t_003808e0_p12cd();
	Gen_t_003808e0_p12cd(const Gen_t_003808e0_p12cd &);
	~Gen_t_003808e0_p12cd();
	Gen_t_003808e0_p12cd &operator=(const Gen_t_003808e0_p12cd &);
};

bool operator==(const Gen_t_003808e0_p12cd &, const Gen_t_003808e0_p12cd &);
bool operator<(const Gen_t_003808e0_p12cd &, const Gen_t_003808e0_p12cd &);

typedef _STL::pair<const int, Gen_t_003808e0_p12cd> ExperienceMapPair;
typedef _STL::hash_map<int, Gen_t_003808e0_p12cd, _STL::hash<int>,
	_STL::equal_to<int>, _STL::allocator<ExperienceMapPair> > ExperienceMap;

struct PendingExperienceLevel
{
	int m_objectId;
	void *m_level;
	Bool m_showEffect;
};

struct ExperienceScalarTable
{
	~ExperienceScalarTable();
};

class ExperienceLevelSystem : public SubsystemInterface
{
public:
	virtual ~ExperienceLevelSystem();
	void cleanup();
	virtual void init();
	virtual void reset() {}
	virtual void update();

private:
	ExperienceMap m_levelMap;
	_STL::list<PendingExperienceLevel> m_pending;
	std::vector<ExperienceScalarTable *> m_scalarTables;
	ExperienceScalarTable *m_defaultLevel;
};

ExperienceLevelSystem::~ExperienceLevelSystem()
{
	if (m_defaultLevel)
	{
		typedef void (ExperienceScalarTable::*Dtor)();
		union { void (*fn)(); Dtor call; } dtor = { j_00016e6e };
		ExperienceScalarTable *def = m_defaultLevel;
		(def->*dtor.call)();
		::operator delete(def);
	}
	m_defaultLevel = 0;

	for (unsigned index = 0; index < m_scalarTables.size(); ++index)
	{
		ExperienceScalarTable *level = m_scalarTables[index];
		if (level)
		{
			typedef void (ExperienceScalarTable::*Dtor)();
			union { void (*fn)(); Dtor call; } dtor = { j_00016e6e };
			(level->*dtor.call)();
			::operator delete(level);
		}
	}
	m_scalarTables.clear();
	typedef void (ExperienceLevelSystem::*Cleanup)();
	union { void (*fn)(); Cleanup call; } cleanup = { j_00002568 };
	(this->*cleanup.call)();
}

void bfmeForceExperienceLevelSystemDestructor(ExperienceLevelSystem *system)
{
	system->~ExperienceLevelSystem();
}

void bfmeForceExperienceLevelSystemVtable()
{
	ExperienceLevelSystem system;
}
