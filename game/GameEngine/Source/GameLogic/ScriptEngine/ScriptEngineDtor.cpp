// cl: /DNDEBUG /DWIN32 /MD /D_STLP_USE_STATIC_LIB /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// ScriptEngine::~ScriptEngine, retail 0x003492A0 (928 B). Body from the banked
// stash targets/game/reverse/attempts/0x003492a0.cpp (probe EXACT 928/928).
// Identity: retail installs ScriptEngine's two vftables at +0x21 (+0x10E7A30)
// and +0x27 (+0x10E7A18, Snapshot), clears TheScriptEngine (+0x4B), empties the
// auto-release holder (+0x2E..+0x69), releases the particle node (+0x6E..+0x8B),
// runs ZH's GetProcAddress(dll, "DestroyDebugDialog") / FreeLibrary teardown
// (+0x8E..+0xBF), reset() (+0xC4) and then destroys the members in order
// (the 25 EH states). Member offsets and order come from the destruction order;
// names follow the ZH ScriptEngine.h members where the type and order agree.
//
// The node pointer retail keeps at 0x012F0754 is file-static here. Internal
// linkage is what gives retail's `mov ecx,[g] / cmp / mov edi,ecx` home at
// +0x6E; an extern or defined global homes the operand in EDI (7 bytes) or
// takes the 929-byte EAX form. 0x00339A80 (the particle sink start) is retail's
// other user of that datum; it stays in Rva00339A80ParticleSystemSinkStart.cpp
// against the data row, because a TU-local static cannot be shared across units
// - retail's single word becomes one static here and the recorded row there.
//
// The auto-release holder at 0x012F0770 is the ledger's two-name model: the
// storage is ?TheBfmeObject_00C6FE50@@3VGen_00C6FE50Target@@A (matched data row
// in BfmeObject00C6FE50Data.cpp) while the vtable retail stores into it at
// +0x51 is ??_7BfmeDualVtableReleaseDtor@@6B@ (0x010E7530, the class
// ScriptEngine_init.cpp casts the same storage to). The class here is therefore
// the POD the data record names, and the vptr is installed explicitly from the
// defining class's vtable rather than by this TU emitting one of its own.

#define _STLP_NO_EXCEPTIONS 1
#include <list>
#include <map>
#include <vector>
#include "ascii_string.h"

typedef void *HMODULE;
typedef int (__stdcall *FARPROC)();
extern "C" __declspec(dllimport) FARPROC __stdcall GetProcAddress(HMODULE module, const char *name);
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(HMODULE module);

// 0x010E7530 is retail's vftable of BfmeDualVtableReleaseDtor (matched
// destructor 0x003367E0, functions.csv), so the stand-in name is replaced by
// the defining mangled name instead of a second vtable this TU would emit.
extern "C" unsigned char __identifier("??_7BfmeDualVtableReleaseDtor@@6B@")[];
#define g_bfmeVftBfmeDualVtableReleaseDtor __identifier("??_7BfmeDualVtableReleaseDtor@@6B@")

class SubsystemInterface
{
public:
	virtual ~SubsystemInterface();
	virtual void init() = 0;
	virtual void reset() = 0;
	virtual void update() = 0;

	int m_name;
};

class Snapshot
{
public:
	virtual ~Snapshot() {}
	virtual void crc(void *xfer) = 0;
	virtual void xfer(void *xfer) = 0;
	virtual void loadPostProcess() = 0;
};

// ScriptEngine's Snapshot vftable is 0x010E7A18, which no ledger row owns yet, so an
// empty layer without a vftable of its own puts that address into the emitted name.
class __declspec(novtable) Rva010E7A18Snapshot : public Snapshot
{
};
typedef Rva010E7A18Snapshot ScriptEngineSnapshot;

// Types whose destructors retail calls out of line (opaque here).
class ActionTemplate { public: ~ActionTemplate(); char m[0x7c]; };
class ConditionTemplate { public: ~ConditionTemplate(); char m[0x7c]; };
class Rva003492A0Member16040 { public: ~Rva003492A0Member16040(); char m[0xc]; };
class Rva003492A0Member1604C { public: ~Rva003492A0Member1604C(); char m[0xc]; };
class Rva003492A0Member16058 { public: ~Rva003492A0Member16058(); char m[0xc]; };
class Rva003492A0Member16064 { public: ~Rva003492A0Member16064(); char m[0xc]; };
// Its destructor is the body the ledger holds as ??1Rva0034C5E0 (0x0034E2E0), pinned
// here to the ILT 0x000268F5 that retail passes to the vector destructor helper.
class AttackPriorityInfo { public: virtual ~AttackPriorityInfo(); char m[0xc]; };
class Rva003492A0Member1709C { public: ~Rva003492A0Member1709C(); char m[0x44]; };
class Rva003492A0Member170E0 { public: ~Rva003492A0Member170E0(); char m[0xc]; };

// Element types the ledger names for these members (ILT-confirmed slots):
// enum ScienceType (W4), enum ObjectID (W4) and the 16-byte NamedReveal record
// NamedRevealVectorDestructor.cpp already owns.
enum ScienceType
{
	SCIENCE_INVALID = -1
};
enum ObjectID
{
	OBJECTID_INVALID = -1
};
struct NamedReveal
{
	AsciiString m_revealName;
	AsciiString m_waypointName;
	float m_radiusToReveal;
	AsciiString m_playerName;
};

struct Rva003492A0NameValue { AsciiString m_name; unsigned m_value; };
struct Rva003492A0NameCoord { AsciiString m_name; float x, y, z; };

typedef _STL::list<AsciiString> ListAsciiString;
typedef _STL::list<Rva003492A0NameValue> ListRva003492A0NameValue;
typedef _STL::list<_STL::pair<AsciiString, ObjectID> > ListAsciiStringObjectID;
typedef _STL::list<Rva003492A0NameCoord> ListRva003492A0NameCoord;

class Rva0033C070TailDtor;
class Rva00339A80ParticleSink
{
public:
	virtual void slot00() = 0;
	virtual void slot01() = 0;
	virtual void attach(void *p) = 0;
	virtual void adopt(Rva0033C070TailDtor *node) = 0;
	virtual void start() = 0;
};

// The auto-release holder the destructor empties. Retail copies it into a
// stack temporary (+0x3F), installs the release vtable (+0x51, 0x010E7530),
// moves the guard and target out of the original, clears both (+0x5D/+0x63 of
// 0x012F0770/+0x012F0774) and calls the temporary's auto-release member
// (+0x69, ILT 0x0002842F, the bfmeForward the singleton forwarder at 0x00C6FE50
// tail-jumps to, functions.csv 0x0002842F). The storage keeps the ledger's name
// for it (?TheBfmeObject_00C6FE50@@3VGen_00C6FE50Target@@A, matched data row at
// 0x012F0770); the vtable it wears is ??_7BfmeDualVtableReleaseDtor@@6B@, the
// class ScriptEngine_init.cpp casts the same storage to.
class Gen_00C6FE50Target
{
public:
	Gen_00C6FE50Target(Gen_00C6FE50Target &other)
		: m_vtable(g_bfmeVftBfmeDualVtableReleaseDtor),
		  m_guard(other.m_guard),
		  m_target(other.m_target)
	{
		other.m_guard = 0;
		other.m_target = 0;
	}
	void bfmeForward();

	void *m_vtable;
	void *m_guard;
	Rva00339A80ParticleSink *m_target;
};
extern Gen_00C6FE50Target TheBfmeObject_00C6FE50;

class Rva00020BA3TailBase
{
public:
	virtual ~Rva00020BA3TailBase();
};
class Rva0033C070TailDtor : public Rva00020BA3TailBase
{
public:
	Rva0033C070TailDtor() : m_value(0), m_flag(0) {}
	virtual ~Rva0033C070TailDtor() {}

	int m_value;
	char m_flag;
};
static Rva0033C070TailDtor *g_rva00339a80Node;

extern HMODULE TheScriptDebugWindowDLL;

class ScriptEngine;
extern ScriptEngine *TheScriptEngine;

class ScriptEngine : public SubsystemInterface, public ScriptEngineSnapshot
{
public:
	virtual ~ScriptEngine();
	virtual void init();
	virtual void reset();
	virtual void update();
	virtual void crc(void *xfer);
	virtual void xfer(void *xfer);
	virtual void loadPostProcess();

	_STL::vector<void *> m_sequentialScripts;			// +0x0C
	int m_18;
	ActionTemplate m_actionTemplates[0x21f];			// +0x1C
	ConditionTemplate m_conditionTemplates[0xb8];		// +0x10720
	Rva003492A0Member16040 m_16040;
	Rva003492A0Member1604C m_1604C;
	Rva003492A0Member16058 m_16058;
	Rva003492A0Member16064 m_16064;
	_STL::map<AsciiString, bool> m_16070;			// +0x16070
	AttackPriorityInfo m_attackPriorityInfo[0x100];		// +0x1607C
	int m_1707C[3];
	AsciiString m_17088;
	char m_1708C[0x10];
	Rva003492A0Member1709C m_1709C;
	Rva003492A0Member170E0 m_objectCounts[0x20];			// +0x170E0
	ListAsciiString m_completedVideo;			// +0x17260
	ListRva003492A0NameValue m_testingSpeech;			// +0x17264
	ListRva003492A0NameValue m_testingAudio;			// +0x17268
	ListAsciiString m_uiInteractions;			// +0x1726C
	ListAsciiString m_17270;
	ListAsciiStringObjectID m_triggeredSpecialPowers[0x20];	// +0x17274
	ListAsciiStringObjectID m_midwaySpecialPowers[0x20];
	ListAsciiStringObjectID m_finishedSpecialPowers[0x20];
	ListAsciiStringObjectID m_completedUpgrades[0x20];
	_STL::vector<ScienceType> m_acquiredSciences[0x20];	// +0x17474
	ListRva003492A0NameCoord m_toppleDirections;		// +0x175F4
	_STL::vector<NamedReveal> m_namedReveals;		// +0x175F8
	char m_17604[0x24];
	_STL::vector<void *> m_allObjectTypeLists;		// +0x17628
};


// The twelve call sites in the tail name retail's incremental-link thunks, not
// bodies: the REL32s at +0x69, +0x80, +0xC4, +0x10D, +0x11F, +0x20A, +0x22D,
// +0x28B, +0x2C8, +0x2D8, +0x2E8, +0x2F8 and +0x308 all land on five-byte `jmp`
// stubs (0x0002842F, 0x00020BA3, 0x0000CE50, 0x0004772B, 0x0002240D,
// 0x000191AF twice, 0x000035D5, 0x00014047, 0x0000D152, 0x0001CD7D, 0x00005A56,
// 0x00003A44). Each callee's stand-in spelling is pinned to its stub in
// symbols.csv, the same address-qualified ILT route the bank uses for
// ??1Rva00020BA3TailBase; the byte gate resolves a call through those pins, not
// through /alternatename (a build.py REL32 resolution reads symbols.csv only).

// ??1ScriptEngine@@UAE@XZ
ScriptEngine::~ScriptEngine()
{
	TheScriptEngine = 0;
	{
		Gen_00C6FE50Target released(TheBfmeObject_00C6FE50);
		released.bfmeForward();
	}

	Rva0033C070TailDtor *object = g_rva00339a80Node;
	if (object)
	{
		object->Rva0033C070TailDtor::~Rva0033C070TailDtor();
		operator delete(object);
	}
	g_rva00339a80Node = 0;

	if (TheScriptDebugWindowDLL)
	{
		FARPROC proc = GetProcAddress(TheScriptDebugWindowDLL, "DestroyDebugDialog");
		if (proc)
			proc();
		FreeLibrary(TheScriptDebugWindowDLL);
		TheScriptDebugWindowDLL = 0;
	}

	reset();
}
