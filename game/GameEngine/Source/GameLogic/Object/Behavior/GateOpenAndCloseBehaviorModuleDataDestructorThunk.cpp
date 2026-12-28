// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// stlport

// Seven members, destroyed in reverse declaration order with the unwind state
// counting down from 6: two vectors of strings at +0x34 and +0x28, four
// references at +0x24 through +0x18, and a string at +0x14.
//
// The vectors' destructor is CALLED rather than inlined -- an element with its
// own destructor makes the teardown a loop, which MSVC emits once as a COMDAT
// and calls, where a POD element inlines the whole thing. Both forms appear in
// this family and the difference is only the element type.
//
// The class installs its own vptr at entry so it is not novtable, and the store
// of 0x01073744 at the end is Snapshot's from the base destructor inlined last.
// The reference release is `delete this` inside Release_Ref, which is what keeps
// the second null test after the caller has already tested the pointer; with
// four uses the import entry is hoisted into ebx.
#include <vector>

extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(long volatile *lpAddend);

class BFMERetailAsciiString
{
public:


public:
	void releaseBuffer();

	char *m_data;
};
// Destroys through a differently named helper so this TU emits no
// ??1BFMERetailAsciiString COMDAT: retail has exactly one selected copy of that
// thunk (the ledger's 0x0000D828 carve) and every emitter here collided with it
// (census duplicate, 28 units). The body is unchanged, so call sites still
// inline to ?releaseBuffer@BFMERetailAsciiString at 0x00887940.
class BfmeRetStringGateOpenAndCloseBehaviorModuleDataDestructorThunk : public BFMERetailAsciiString
{
public:
	BfmeRetStringGateOpenAndCloseBehaviorModuleDataDestructorThunk() { }
	~BfmeRetStringGateOpenAndCloseBehaviorModuleDataDestructorThunk() { releaseBuffer(); }
};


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

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Snapshot.h
class Xfer;

#include "../../../../Include/Common/bfme_module_data_slots.h"

class Snapshot
{
public:
	virtual ~Snapshot() {}
	virtual void crc(Xfer *) = 0;
	virtual void xfer(Xfer *) = 0;
	virtual void loadPostProcess() = 0;
};

class GateOpenAndCloseBehaviorModuleData : public Snapshot
{
public:
	virtual ~GateOpenAndCloseBehaviorModuleData();

private:
	unsigned char m_gap0[0x10];
	BfmeRetStringGateOpenAndCloseBehaviorModuleDataDestructorThunk m_name;
	ThingRef m_ref0;
	ThingRef m_ref1;
	ThingRef m_ref2;
	ThingRef m_ref3;
	std::vector<BFMERetailAsciiString> m_vec0;
	std::vector<BFMERetailAsciiString> m_vec1;

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_OWN_SLOTS( GateOpenAndCloseBehaviorModuleData )
};

// ??1GateOpenAndCloseBehaviorModuleData@@UAE@XZ present-unmatched
GateOpenAndCloseBehaviorModuleData::~GateOpenAndCloseBehaviorModuleData()
{
}
