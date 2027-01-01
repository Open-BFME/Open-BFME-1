// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// Retail 0x006171D0: LivingWorldManager's constructor. It installs the two
// vftables (0x01116BFC and 0x01116BE8) that the matched destructor at
// 0x00617FB0 installs again, and the name fits retail's ILT hash window.
// Members follow LivingWorldManagerDestructor.cpp. The retail unwind map
// (FuncInfo 0x0122E3A8, 18 states) names the destructor of every member,
// including the empty reference at +0x238.

#define _STLP_NO_EXCEPTIONS 1
#include <hash_map>
#include <map>
#include <vector>
#include "ascii_string.h"

typedef bool Bool;
#include "../../../../Libraries/Source/subsystem/SubsystemInterface.h"
#include "GameEngine/Source/Common/System/snapshot.h"

namespace rts
{
	template <class T> struct hash;

	template <> struct hash<AsciiString>
	{
		size_t operator()(AsciiString value) const
		{
			_STL::hash<const char *> tmp;
			return tmp((const char *)value.str());
		}
	};
}

class LwmOwned;
class Rva0060B6B0;
class BfmeItemAM;

// +0x00C: the cloud settings block, constructor 0x0060E8A0.
class BfmeCloudSetEQ
{
public:
	BfmeCloudSetEQ();
	~BfmeCloudSetEQ();
	char m_layout[0x188];
};

extern "C" void __identifier("??0?$hash_map@HUGen_t_00616f40_p12cd@@U?$hash@H@_STL@@U?$equal_to@H@3@V?$allocator@U?$pair@$$CBHUGen_t_00616f40_p12cd@@@_STL@@@3@@_STL@@QAE@XZ")() throw(...);
extern "C" void __identifier("?clear@?$hashtable@U?$pair@$$CBHUGen_t_00614450_m4cd@@@_STL@@HU?$hash@H@2@U?$_Select1st@U?$pair@$$CBHUGen_t_00614450_m4cd@@@_STL@@@2@U?$equal_to@H@2@V?$allocator@U?$pair@$$CBHUGen_t_00614450_m4cd@@@_STL@@@2@@_STL@@QAEXXZ")() throw(...);
extern "C" void __identifier("??1?$hashtable@U?$pair@$$CBHUGen_t_00614820_p12cd@@@_STL@@HU?$hash@H@2@U?$_Select1st@U?$pair@$$CBHUGen_t_00614820_p12cd@@@_STL@@@2@U?$equal_to@H@2@V?$allocator@U?$pair@$$CBHUGen_t_00614820_p12cd@@@_STL@@@2@@_STL@@QAE@XZ")() throw(...);
extern "C" void __identifier("?destroy@Rva006152A0Vector@@QAEXXZ")() throw(...);

// +0x1AC: hash tables keyed by int, one per slot.
class Rva00614820
{
public:
	__forceinline Rva00614820()
	{
		union { void (*symbol)(); void (Rva00614820::*member)(); } call;
		call.symbol = &__identifier("??0?$hash_map@HUGen_t_00616f40_p12cd@@U?$hash@H@_STL@@U?$equal_to@H@3@V?$allocator@U?$pair@$$CBHUGen_t_00616f40_p12cd@@@_STL@@@3@@_STL@@QAE@XZ");
		(this->*call.member)();
	}
	__forceinline ~Rva00614820()
	{
		union { void (*symbol)(); void (Rva00614820::*member)(); } call;
		call.symbol = &__identifier("??1?$hashtable@U?$pair@$$CBHUGen_t_00614820_p12cd@@@_STL@@HU?$hash@H@2@U?$_Select1st@U?$pair@$$CBHUGen_t_00614820_p12cd@@@_STL@@@2@U?$equal_to@H@2@V?$allocator@U?$pair@$$CBHUGen_t_00614820_p12cd@@@_STL@@@2@@_STL@@QAE@XZ");
		(this->*call.member)();
	}
	__forceinline void rva00614450()
	{
		union { void (*symbol)(); void (Rva00614820::*member)(); } call;
		call.symbol = &__identifier("?clear@?$hashtable@U?$pair@$$CBHUGen_t_00614450_m4cd@@@_STL@@HU?$hash@H@2@U?$_Select1st@U?$pair@$$CBHUGen_t_00614450_m4cd@@@_STL@@@2@U?$equal_to@H@2@V?$allocator@U?$pair@$$CBHUGen_t_00614450_m4cd@@@_STL@@@2@@_STL@@QAEXXZ");
		(this->*call.member)();
	}
	char m_00[0x14];
};

class BfmeThingRefEQ
{
public:
	BfmeThingRefEQ() : m_data(0) {}
	~BfmeThingRefEQ();
	void *m_data;
};

// +0x270: the vector of 16-byte particle system records.
class Rva006152A0
{
public:
	Rva006152A0() : m_start(0), m_finish(0), m_endOfStorage(0) {}
	__forceinline ~Rva006152A0()
	{
		union { void (*symbol)(); void (Rva006152A0::*member)(); } call;
		call.symbol = &__identifier("?destroy@Rva006152A0Vector@@QAEXXZ");
		(this->*call.member)();
	}
	void *m_start;
	void *m_finish;
	void *m_endOfStorage;
};

// Value types carry address-derived names: the mangled container names are
// part of the pinned callee identities (retail's thunk table cannot confirm a
// guessed class name, so the placeholder spelling is the honest one).
struct Rva00614150Value { LwmOwned *m_p; };
struct Rva00614280Value { int m_v; };
struct Rva00611500Value { LwmOwned *m_p; };

typedef _STL::hash_map<AsciiString, Rva00614150Value, rts::hash<AsciiString>,
	_STL::equal_to<AsciiString> > Map194;
typedef _STL::hash_map<AsciiString, Rva00614280Value, rts::hash<AsciiString>,
	_STL::equal_to<AsciiString> > Map224;
typedef _STL::hash_map<int, BfmeItemAM *> Map210;
typedef _STL::map<int, Rva00611500Value> TreeMap;

// Retail's two vftables for this class (0x01116BFC primary, 0x01116BE8 for the
// Snapshot base) must be referenced under names that encode their own
// addresses, which the DIR32 gate requires of a vftable no data row owns.  The
// vftable name carries the base-class name, so each base is spelled through a
// thin address-named wrapper.  The wrappers add no members and no stores
// (novtable keeps the inlined Snapshot constructor's own vftable store).
class __declspec(novtable) Rva00D16BFC : public SubsystemInterface {};
class __declspec(novtable) Rva00D16BE8 : public Snapshot {};

typedef Rva00614820 ArrayMap;

class LivingWorldManager : public Rva00D16BFC, public Rva00D16BE8
{
public:
	LivingWorldManager();
	virtual ~LivingWorldManager();
	virtual void init();
	virtual void reset();
	virtual void update();
	virtual const char *GetSnapshotName();
	virtual void LoadPostProcess();
	virtual void DoXfer(Xfer &xfer);

	BfmeCloudSetEQ m_cloud;
	Map194 m_map194;
	int m_field1a8;
	ArrayMap m_array1ac[5];
	Map210 m_map210;
	Map224 m_map224;
	BfmeThingRefEQ m_ref238;
	int m_field23c;
	_STL::vector<int> m_vector240;
	_STL::vector<int> m_vector24c;
	_STL::vector<LwmOwned *> m_vector258;
	_STL::vector<Rva0060B6B0 *> m_vector264;
	Rva006152A0 m_vector270;
	TreeMap m_tree27c;
	unsigned char m_field288;
	LwmOwned *m_field28c;
	int m_field290;
	unsigned char m_field294;
	unsigned char m_field295;
	_STL::vector<int> m_vector298;
};

LivingWorldManager::LivingWorldManager()
	: m_map194(100),
	  m_field1a8(0),
	  m_map210(100),
	  m_map224(100),
	  m_field288(0),
	  m_field28c(0),
	  m_field290(60),
	  m_field294(1),
	  m_field295(0)
{
	m_field23c = 0;
	m_tree27c.clear();
	for (unsigned int i = 0; i < 5; ++i)
		m_array1ac[i].rva00614450();
	m_map210.clear();
	m_vector298.clear();
}

void LivingWorldManager::init()
{
	m_field288 = 0;
}

void LivingWorldManager::reset()
{
	m_field288 = 0;
}

void LivingWorldManager::LoadPostProcess()
{
}

const char *LivingWorldManager::GetSnapshotName()
{
	return "LivingWorldManager";
}
