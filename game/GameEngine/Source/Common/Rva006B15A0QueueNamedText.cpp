// cl: /O2 /EHsc /DNDEBUG /DWIN32 /D_WINDOWS /MD /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// Retail 0x006B15A0 (184B), in the 0x006B3C50 owner family.  Under the owner's
// mutex it looks a name up in the hash map from names to Unicode text: a known
// name with text appends that text to one vector, an unknown name is kept in the
// other.  Names are address-derived.

#define _STLP_NO_EXCEPTIONS 1
#include <hash_map>
#include <vector>

#include "ascii_string.h"
#include "unicode_string.h"

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(
	void *handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) int __stdcall ReleaseMutex(void *handle);

// Retail expands both length tests in place.
template <> inline bool StringBase<char>::isEmpty() const { return m_data == 0 || m_data->length == 0; }
template <> inline bool StringBase<unsigned short>::isEmpty() const { return m_data == 0 || m_data->length == 0; }

namespace rts
{
template <class T> struct hash
{
	unsigned int operator()(T value) const;
};
}

struct Rva006A8050Value
{
	AsciiString m_key;
	UnicodeString m_mapped;
};

struct Rva006A8050ExtractKey
{
	const AsciiString &operator()(const Rva006A8050Value &entry) const { return entry.m_key; }
};

typedef _STL::hashtable<Rva006A8050Value, AsciiString, rts::hash<AsciiString>,
	Rva006A8050ExtractKey, _STL::equal_to<AsciiString>,
	_STL::allocator<Rva006A8050Value> > AsciiStringKeyedHash006A8050;

template <> void _STL::vector<AsciiString>::push_back(const AsciiString &);
template <> void _STL::vector<UnicodeString>::push_back(const UnicodeString &);

class Rva006B15A0MutexGuard
{
public:
	Rva006B15A0MutexGuard(void *const handle)
	{
		m_owned = 0;
		m_handle = handle;
		unsigned long status = WaitForSingleObject(handle, 0xFFFFFFFF);
		if (status != 0x102)
			m_owned = 1;
	}

	~Rva006B15A0MutexGuard() { unlock(); }

	void unlock()
	{
		if (m_owned)
		{
			ReleaseMutex(m_handle);
			m_owned = 0;
		}
	}

private:
	void *m_handle;
	char m_owned;
};

class Rva006B15A0Owner
{
public:
	void add006B15A0(const AsciiString &name);

private:
	char m_pad44[0x44];
	int m_state;
	char m_pad48[0x95C - 0x48];
	void *m_mutex;
	char m_pad960[0x0C];
	AsciiStringKeyedHash006A8050 m_lookup;		// +0x96C
	_STL::vector<UnicodeString> m_records;		// +0x980
	_STL::vector<AsciiString> m_names;			// +0x98C
};

void Rva006B15A0Owner::add006B15A0(const AsciiString &name)
{
	if (name.isEmpty())
		return;

	Rva006B15A0MutexGuard guard(m_mutex);
	AsciiStringKeyedHash006A8050::iterator it = m_lookup.find(name);
	if (it == m_lookup.end())
	{
		m_names.push_back(name);
	}
	else if (!(*it).m_mapped.isEmpty())
	{
		m_records.push_back((*it).m_mapped);
	}
}
