// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// SoundKeyPair constructor; retail 0x003CFB00 (127 bytes).
// EH cleanup uses the actual retail thunks for the string at +0x0C and
// four-byte vectors at +0x24/+0x30; helper identities stay local.


extern void j_0002874a(void);

class LargeGroupAudioMap;

extern "C" void __identifier("?m@Gen_003d3ba0@@QAEPAXXZ")() throw(...);
class LargeGroupAudioKeyMap
{
public:
	// Import-qualified so the inlined wrapper leaves no out-of-line COMDAT behind.
	__declspec(dllimport) __forceinline LargeGroupAudioKeyMap()
	{
		union { void (*symbol)(); void (LargeGroupAudioKeyMap::*member)(); } call;
		call.symbol = &__identifier("?m@Gen_003d3ba0@@QAEPAXXZ");
		(this->*call.member)();
	}
	~LargeGroupAudioKeyMap();

private:
	void *m_begin;
	void *m_end;
	void *m_capacity;
};
// Nothing defines this name; its pin is the five-byte ILT ?j_0001e84e@@YAXXZ
// (game/gen_small/thunks_014.cpp, matched gen-thunk, target 0x007d3ba0), so bind it there.
// Nothing defines this name either; its pin is the five-byte ILT ?j_000181c9@@YAXXZ
// (game/gen_small/thunks_011.cpp, matched gen-thunk, target 0x007d4490).
#pragma comment(linker, "/alternatename:??1LargeGroupAudioKeyMap@@QAE@XZ=??1LGA_MemberObj@@QAE@XZ")


// The +0x0C member is an AsciiString: retail's EH funclet calls ILT
// 0x0000D828, whose body is the existing AsciiString dtor at 0x0005EE90.
#include "ascii_string.h"

class SoundKeyVector
{
public:
	SoundKeyVector() : m_begin(0), m_end(0), m_capacity(0) {}
	__forceinline ~SoundKeyVector()
	{
		typedef void (SoundKeyVector::*Destroy)();
		union { void (*raw)(void); Destroy member; } target;
		target.raw = j_0002874a;
		(this->*target.member)();
	}

	void *m_begin;
	void *m_end;
	void *m_capacity;
};

// The existing incremental-link ILT 0x0002874A reaches the exact 45-byte
// four-byte STL vector-base destructor at 0x003CE830.

extern "C" void __identifier("?reserve@?$vector@UGen_t_003cf790_p4pod@@V?$allocator@UGen_t_003cf790_p4pod@@@_STL@@@_STL@@QAEXI@Z")() throw(...);

struct Rva003CF790Call
{
	void reserve(unsigned int count);
};

static __forceinline void callRva003CF790(void *receiver, unsigned int count)
{
	typedef void (Rva003CF790Call::*Action)(unsigned int);
	union
	{
		void (*raw)(void);
		Action member;
	} fn;
	fn.raw = __identifier("?reserve@?$vector@UGen_t_003cf790_p4pod@@V?$allocator@UGen_t_003cf790_p4pod@@@_STL@@@_STL@@QAEXI@Z");
	(reinterpret_cast<Rva003CF790Call *>(receiver)->*fn.member)(count);
}

class SoundKeyPair
{
public:
	SoundKeyPair(LargeGroupAudioMap *owner);

private:
	LargeGroupAudioKeyMap m_keyMap;
	AsciiString m_headerKey;
	void *m_groups[4];
	LargeGroupAudioMap *m_owner;
	SoundKeyVector m_second;
	SoundKeyVector m_first;
};

SoundKeyPair::SoundKeyPair(LargeGroupAudioMap *owner)
	: m_owner(owner)
{
	m_groups[0] = 0;
	m_groups[1] = 0;
	m_groups[2] = 0;
	m_groups[3] = 0;
	callRva003CF790(&m_first, 40);
	callRva003CF790(&m_second, 40);
}
