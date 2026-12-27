// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport

// STLport vector<T>::_M_fill_insert for the 28-byte element whose adjacent
// push_back body is retail 0x00426C00.  The element has four inline dwords and
// a twelve-byte tree member.  Its copy, assignment, and vector helper calls
// identify this instantiation independently of the equal-width Eva record.

#include <vector>

extern "C" void __identifier("??0?$_Rb_tree@HU?$pair@$$CBHUGen_t_00424f50_p4pod@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_00424f50_p4pod@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_00424f50_p4pod@@@_STL@@@2@@_STL@@QAE@ABV01@@Z")() throw(...);
extern "C" void __identifier("??1?$_Rb_tree@HU?$pair@$$CBHUGen_t_004247c0_p4pod@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_004247c0_p4pod@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_004247c0_p4pod@@@_STL@@@2@@_STL@@QAE@XZ")() throw(...);

class Rva00426C00Tree
{
public:
	__forceinline Rva00426C00Tree(const Rva00426C00Tree &a1)
	{
		union { void (*symbol)(); void (Rva00426C00Tree::*member)(const Rva00426C00Tree &); } call;
		call.symbol = &__identifier("??0?$_Rb_tree@HU?$pair@$$CBHUGen_t_00424f50_p4pod@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_00424f50_p4pod@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_00424f50_p4pod@@@_STL@@@2@@_STL@@QAE@ABV01@@Z");
		(this->*call.member)(a1);
	}
	Rva00426C00Tree &operator=(const Rva00426C00Tree &);
	__forceinline ~Rva00426C00Tree()
	{
		union { void (*symbol)(); void (Rva00426C00Tree::*member)(); } call;
		call.symbol = &__identifier("??1?$_Rb_tree@HU?$pair@$$CBHUGen_t_004247c0_p4pod@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_004247c0_p4pod@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_004247c0_p4pod@@@_STL@@@2@@_STL@@QAE@XZ");
		(this->*call.member)();
	}

private:
	char m_raw[12];
};

struct Rva00426C00Element
{
	int m_field0;
	int m_field4;
	int m_field8;
	int m_fieldC;
	Rva00426C00Tree m_tree;

	Rva00426C00Element();
	Rva00426C00Element(const Rva00426C00Element &other)
		: m_field0(other.m_field0), m_field4(other.m_field4),
		  m_field8(other.m_field8), m_fieldC(other.m_fieldC),
		  m_tree(other.m_tree)
	{
	}
	Rva00426C00Element &operator=(const Rva00426C00Element &other)
	{
		m_field0 = other.m_field0;
		m_field4 = other.m_field4;
		m_field8 = other.m_field8;
		m_fieldC = other.m_fieldC;
		m_tree = other.m_tree;
		return *this;
	}
	~Rva00426C00Element()
	{
	}
};

template class _STL::vector<Rva00426C00Element>;
