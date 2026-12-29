// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
#include "../../Include/Common/bfme_table_slot.h"
#include "../../Include/Common/bfme_deleting_body.h"
BFME_DELETING_BODY( Rva001906D0Deleting, "?invoke@Rva0018F0E0@@QAEXXZ" )
extern "C" void __identifier("?destroy@?$Rva001906D0Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("?guard@Rva00190700Guard@@QAE_NPAX0@Z")() throw(...);

// Open-BFME7: the two constructors of the BfmeOwnVVB owner whose destructor
// landed in BfmeOwnVVBDestructor.cpp: 0x001903F0 (id, arg) and 0x00190340
// (arg, id drawn from the global counter PolygonTrigger::s_currentID). The node-list pointer at
// +4 is zeroed before the vptr store, so it lives in a non-virtual base; the
// two AsciiString members default to null, the six-element table is built by
// the CRT vector constructor iterator over an out-of-line element ctor/dtor,
// then init(arg) runs on the finished object.
class BfmeOwnVVBNode;

class BfmeOwnVVBNodeList
{
public:
	BfmeOwnVVBNodeList() : m_nodes(0) {}
	BfmeOwnVVBNode *m_nodes;
};

#include "ascii_string.h"

class BfmeElemBX
{
public:
	BfmeElemBX();
	~BfmeElemBX();
private:
	char m_body[4];
};

// Retail 0x012ACB4C, defined in GameLogic/Map/PolygonTrigger.cpp.
class PolygonTrigger
{
	friend class BfmeOwnVVB;
protected:
	static int s_currentID;
};

class BfmeOwnVVB : public BfmeOwnVVBNodeList
{
public:
	BfmeOwnVVB(int id, void *arg);
	BfmeOwnVVB(void *arg);
	virtual ~BfmeOwnVVB();
private:
	void init(void *arg);
	AsciiString m_name;
	int m_id;
	char *m_owned;
	char m_gap1[0x20];
	AsciiString m_description;
	int m_gap38;
	void *m_extra3c;
	char m_gap40[8];
	BfmeElemBX m_elements[6];
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, BfmeOwnVVB, "?destroy@?$Rva001906D0Deleting@$0A@@@QAEPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot02, BfmeOwnVVB, "?guard@Rva00190700Guard@@QAE_NPAX0@Z" )
};

BfmeOwnVVB::BfmeOwnVVB(int id, void *arg)
	: m_id(id), m_extra3c(0)
{
	init(arg);
}

BfmeOwnVVB::BfmeOwnVVB(void *arg)
	: m_id(PolygonTrigger::s_currentID++), m_extra3c(0)
{
	init(arg);
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?init@BfmeOwnVVB@@AAEXPAX@Z=?init@Rva001901F0@@QAEXH@Z")
#pragma comment(linker, "/alternatename:??0BfmeElemBX@@QAE@XZ=??0AsciiString@@QAE@XZ")
#pragma comment(linker, "/alternatename:??1BfmeElemBX@@QAE@XZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
