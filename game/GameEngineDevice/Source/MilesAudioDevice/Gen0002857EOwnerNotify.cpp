// ?notify@Gen0002857EOwner@@QAEXPAVGen0002857E@@@Z
// Called when the last user of a cached audio file lets go of it. Under the
// cache's mutex, an active file goes into the set of files that can be evicted,
// keyed by its stamp and name; an inactive one is destroyed.
// Siblings: MilesAudioCache.cpp takes the same key out of the set,
// Gen0002857EOwnerDestroy.cpp is the destroy call.
// cl: /O2 /EHsc /DNDEBUG /DWIN32 /D_WINDOWS /MD /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/stringinline
// stlport

// Built with STLport exceptions off: retail inlines the node creation.
#define _STLP_NO_EXCEPTIONS 1
#include "StringInline.h"
#include <set>
#include "../../../GameEngine/Include/Common/ScalarTypes.h"

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(
	void *handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) int __stdcall ReleaseMutex(void *handle);

class Rva00691ED0Key
{
public:
	Rva00691ED0Key(UnsignedInt primary, AsciiString name);

	UnsignedInt m_primary;
	AsciiString m_name;
};

// The set's own insert is matched under this second view of the key.
struct Rva006934C0Key
{
	UnsignedInt m_id;
	AsciiString m_name;
};

namespace _STL
{
template<> struct less<Rva006934C0Key>
{
	bool operator()(const Rva006934C0Key &a, const Rva006934C0Key &b) const;
};
}

typedef _STL::_Rb_tree<Rva006934C0Key, Rva006934C0Key,
	_STL::_Identity<Rva006934C0Key>, _STL::less<Rva006934C0Key>,
	_STL::allocator<Rva006934C0Key> > Rva006934C0Tree;

class Gen0002857E
{
public:
	UnsignedInt getStamp() const { return m_stamp; }

	AsciiString m_name;
	UnsignedByte m_beforeStamp[0x38 - 4];
	UnsignedInt m_stamp;
	Int m_bucket;
	UnsignedByte m_compressed;
	Bool m_active;
	UnsignedByte m_reserved;
};

// The guard of the neighbouring cache methods (0x00693B90, 0x00694230).
class ScopedMutex
{
public:
	ScopedMutex(void *handle)
	{
		m_enabled = 0;
		m_owned = handle;
		unsigned long status = WaitForSingleObject(handle, 0xffffffff);
		if (status != 0x102)
			m_enabled = 1;
	}
	~ScopedMutex()
	{
		if (m_enabled)
			ReleaseMutex(m_owned);
	}

private:
	void *m_owned;
	char m_enabled;
};

class Gen0002857EOwner
{
public:
	void notify(Gen0002857E *file);
	void destroy(Gen0002857E *file, Int release);

private:
	UnsignedByte m_beforeSet[0x20];
	Rva006934C0Tree m_set;
	UnsignedByte m_afterSet[0x48 - 0x20 - sizeof(Rva006934C0Tree)];
	void *m_mutex;
};

void Gen0002857EOwner::notify(Gen0002857E *file)
{
	ScopedMutex lock(m_mutex);

	if (file->m_active)
	{
		Rva00691ED0Key key(file->getStamp(), file->m_name);
		m_set.insert_unique(reinterpret_cast<const Rva006934C0Key &>(key));
	}
	else
	{
		destroy(file, 1);
	}
}
