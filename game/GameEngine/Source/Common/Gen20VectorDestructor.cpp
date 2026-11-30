// cl: /EHsc /D_STLP_USE_STATIC_LIB /MD
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// stlport

// The ILT at 0x00017EF4 is called from LuaScriptEngine::~LuaScriptEngine and
// names the Gen20 vector destructor at retail 0x002EB090.  Gen20 contains the
// BFMERetailAsciiString at offset 0 and the twelve-byte BfmeSortElem20Tail
// vector at offset 8.

class BFMERetailAsciiString
{
public:


	void releaseBuffer();
	void *m_data;
};
// Destroys through a differently named helper so this TU emits no
// ??1BFMERetailAsciiString COMDAT: retail has exactly one selected copy of that
// thunk (the ledger's 0x0000D828 carve) and every emitter here collided with it
// (census duplicate, 28 units). The body is unchanged, so call sites still
// inline to ?releaseBuffer@BFMERetailAsciiString at 0x00887940.
class BfmeRetString : public BFMERetailAsciiString
{
public:
	BfmeRetString() { }
	~BfmeRetString() { releaseBuffer(); }
};


class BfmeSortElem20Tail
{
public:
	~BfmeSortElem20Tail();

	void *m_begin;
	void *m_finish;
	void *m_capacity;
};

struct Gen20
{
	BfmeRetString m_string;
	char m_padding[4];
	BfmeSortElem20Tail m_vector;
};

#include <vector>

template class _STL::vector<Gen20>;
