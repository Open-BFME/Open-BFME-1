// ??0Rva009EB960@@QAE@XZ
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame /Igame/Libraries/Source/WWVegas/WWLib /D_STLP_NO_EXCEPTIONS
// stlport

#define _STLP_USE_STATIC_LIB 1

#include <deque>
#include <hash_map>
#include <new>
#define _BFME_RETAIL_TREE_INSERT_LAYOUT
#include <set>
#include <string.h>
#include <windows.h>

extern "C" __declspec(dllimport) unsigned long __cdecl _beginthread(void (__cdecl *start_address)(void *), unsigned stack_size, void *arglist);

#pragma intrinsic(memset)

// The base is the real SubsystemInterface, not a TU-local stand-in: retail's
// 0x009A1A30/0x009A1A40 bodies are its constructor and destructor, and the
// header's `AsciiString m_name` at +0x04 is the four bytes the old
// `int m_value` placeholder stood for.
typedef bool Bool;
#include "../../../../Libraries/Source/subsystem/SubsystemInterface.h"
#include "GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva009EBA10Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva009EBA20Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva009EBA30@@QAEXXZ")() throw(...);
extern "C" void __identifier("?forward@Rva009EBA00Forward@@QAEXXZ")() throw(...);

struct Gen_t_009f1470_p12cd
{
	int a[3];
	Gen_t_009f1470_p12cd();
	Gen_t_009f1470_p12cd(const Gen_t_009f1470_p12cd &);
	~Gen_t_009f1470_p12cd();
	Gen_t_009f1470_p12cd &operator=(const Gen_t_009f1470_p12cd &);
};

struct Gen_t_009f14c0_p12cd
{
	int a[3];
	Gen_t_009f14c0_p12cd();
	Gen_t_009f14c0_p12cd(const Gen_t_009f14c0_p12cd &);
	~Gen_t_009f14c0_p12cd();
	Gen_t_009f14c0_p12cd &operator=(const Gen_t_009f14c0_p12cd &);
};

struct Gen_t_009edfe0_p12cd
{
	int a[3];
	Gen_t_009edfe0_p12cd();
	Gen_t_009edfe0_p12cd(const Gen_t_009edfe0_p12cd &);
	~Gen_t_009edfe0_p12cd();
	Gen_t_009edfe0_p12cd &operator=(const Gen_t_009edfe0_p12cd &);
};

struct Rva001408C0Target;
typedef Rva001408C0Target *Rva001408C0Key;
typedef _STL::set<Rva001408C0Key> Rva001408C0Set;

struct Rva009F2140AssetSetGroup
{
	Rva001408C0Set m_tree;
	volatile unsigned int m_count;
	volatile bool m_active;
	unsigned char m_padding[3];

	Rva009F2140AssetSetGroup() { clear(); }

	void clear()
	{
		m_count = 0;
		m_active = true;
	}
};

class Rva009EEA70CleanupDeleting
{
public:
	Rva009EEA70CleanupDeleting() : m_last(1)
	{
		for (unsigned int i = 0; i < 0xafcf; ++i)
			m_data[i] = 0;
	}

	virtual ~Rva009EEA70CleanupDeleting();

	unsigned int m_data[0xafcf];
	unsigned int m_last;
};

class AssetManagerImpl;
class AssetRegistry;
extern "C" AssetRegistry *__identifier("?g_q1Receiver0134FAAC@@3PAVQ1Receiver0134FAAC@@A");
#define g_theAssetRegistry __identifier("?g_q1Receiver0134FAAC@@3PAVQ1Receiver0134FAAC@@A")
extern void __cdecl Rva00DEFBE0ThreadProc(void *);

typedef std::hash_map<int, Gen_t_009f1470_p12cd> GenHashMap1470;
typedef std::hash_map<int, Gen_t_009f14c0_p12cd> GenHashMap14C0;
typedef std::deque<Gen_t_009edfe0_p12cd> GenDeque;

class AssetManagerImpl
{
public:
	AssetManagerImpl();
	~AssetManagerImpl();

private:
	uintptr_t m_thread;
	void *m_unknown04;
	bool m_active;
	unsigned char m_pad09[3];
	GenHashMap1470 m_map0c;
	unsigned int m_field20;
	unsigned int m_field24;
	unsigned int m_field28;
	CRITICAL_SECTION m_lock2c;
	GenHashMap14C0 m_map44;
	GenHashMap14C0::iterator m_iterator58;
	CRITICAL_SECTION m_lock60;
	GenDeque m_deques78[7];
	Rva009F2140AssetSetGroup m_set190;
	Rva009F2140AssetSetGroup m_set1a4;
	Rva009F2140AssetSetGroup m_set1b8;
	Rva009F2140AssetSetGroup m_set1cc;
	unsigned int m_field1e0;
	unsigned int m_field1e4;
	unsigned char m_pad1e8[4];
	bool m_flag1ec;
	bool m_flag1ed;
	bool m_flag1ee;
	unsigned char m_pad1ef;
	Rva009EEA70CleanupDeleting *m_hashContext;
};

typedef char GenDtorSizeCheck[sizeof(AssetManagerImpl) == 0x1f4 ? 1 : -1];
typedef char RegistryWorkerSizeCheck[sizeof(Rva009EEA70CleanupDeleting) == 0x2bf44 ? 1 : -1];

class Rva009EB960 : public SubsystemInterface
{
public:
	Rva009EB960();
	virtual ~Rva009EB960();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( init, Rva009EB960, "?Rva009EBA10Noop@@YAXXZ" )
	BFME_TABLE_SLOT( reset, Rva009EB960, "?Rva009EBA20Noop@@YAXXZ" )
	BFME_TABLE_SLOT( update, Rva009EB960, "?invoke@Rva009EBA30@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot09, Rva009EB960, "?forward@Rva009EBA00Forward@@QAEXXZ" )

private:
	AssetManagerImpl *m_renderObject;
};

Rva009EB960::Rva009EB960()
{
	m_renderObject = new AssetManagerImpl;
}

AssetManagerImpl::AssetManagerImpl()
	: m_active(false),
	  m_map0c(100),
	  m_field20(0),
	  m_field24(0x10000000),
	  m_field28(0),
	  m_map44(100)
{
	m_field1e0 = 0;
	m_field1e4 = 0;
	m_flag1ec = true;
	m_flag1ed = true;
	m_flag1ee = false;

	m_iterator58 = m_map44.begin();

	void *workerMemory = ::operator new(0x2bf44);
	Rva009EEA70CleanupDeleting *worker;
	if (workerMemory != 0)
	{
		worker = new (workerMemory) Rva009EEA70CleanupDeleting;
	}
	else
	{
		worker = 0;
	}
	m_hashContext = worker;

	InitializeCriticalSection(&m_lock2c);
	InitializeCriticalSection(&m_lock60);
	g_theAssetRegistry = (AssetRegistry *)this;
	m_thread = _beginthread(Rva00DEFBE0ThreadProc, 0, this);
	Sleep(1);
}
