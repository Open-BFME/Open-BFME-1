// cl: /EHsc /D_STLP_USE_STATIC_LIB /MD
// stlport

// The ILT at 0x00017EF4 is called from LuaScriptEngine::~LuaScriptEngine and
// names the Gen20 vector destructor at retail 0x002EB090.  Gen20 contains the
// AsciiString at offset 0 and the twelve-byte BfmeSortElem20Tail
// vector at offset 8.

#include "../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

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
	AsciiString m_string;
	char m_padding[4];
	BfmeSortElem20Tail m_vector;
};

#include <vector>

template class _STL::vector<Gen20>;
