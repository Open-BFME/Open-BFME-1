// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// Open-BFME7: retail 0x00423280 and 0x00605080 (103 bytes each) are the compiler-generated
// destructors of a plain record holding an AsciiString and a ref-counted pointer: the
// pointer is released first (EH state 0), then the string buffer (releaseBuffer on the
// record itself, since the string is its first member).  Same ref model as the
// Minefield module-data destructor in this directory; address-tagged records.

// A single reference member at +0x24 and nothing else. The class installs its
// own vptr at entry so it is not novtable, and the store of 0x01073744 at the
// end is Snapshot's, from the base destructor inlined last.
//
// The release is `delete this` inside Release_Ref, which is what keeps the
// second null test after the caller has already tested the pointer: once
// inlined, the callee's this is a value the optimiser does not connect to what
// the caller tested, so the delete expansion keeps its own check.
//
// InterlockedDecrement is dllimport. With one call site it stays as
// call dword ptr [__imp__...] rather than being hoisted into a register.
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(long volatile *lpAddend);

class RefCountedThing
{
public:
	virtual ~RefCountedThing();

	void Release_Ref(void)
	{
		if (InterlockedDecrement(&m_refCount) <= 0) {
			delete this;
		}
	}

	long m_refCount;
};

class ThingRef
{
public:
	~ThingRef()
	{
		if (m_ptr) {
			m_ptr->Release_Ref();
		}
	}

private:
	RefCountedThing *m_ptr;
};

#include "ascii_string.h"

struct Rva00423280Record
{
	~Rva00423280Record();
	AsciiString m_name;
	ThingRef m_ref;
};

struct Rva00605080Record
{
	~Rva00605080Record();
	AsciiString m_name;
	ThingRef m_ref;
};

Rva00423280Record::~Rva00423280Record()
{
}

Rva00605080Record::~Rva00605080Record()
{
}

// The animation sound behavior calls the 0x00605080 body under another name.
struct Rva00605800Value
{
	~Rva00605800Value();
};

// ??1Rva00605800Value@@QAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
Rva00605800Value::~Rva00605800Value()
{
	( ( Rva00605080Record * )( void * )this )->~Rva00605080Record();
}
