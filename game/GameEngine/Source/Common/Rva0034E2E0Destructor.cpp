// cl: /DNDEBUG /MD /EHsc /O2 /Igame/Libraries/Source/WWVegas/WWLib
//
// Open-BFME5: retail 0x0034E2E0, 110 bytes. BfmeBaseVUQ destructor family:
// own vtable 0x010E7D00 stored at entry, a ThingTemplate-keyed _Rb_tree
// member at +0xC is destroyed and freed if present, an AsciiString member at
// +0x4 is released, then the base vtable 0x01073744 is restored.
//
// The _Rb_tree destructor (retail 0x0003D61D) and the operator delete
// (retail 0x00881EB0) are already pinned/landed callees; the class's real
// name is not recovered, so it keeps an address-derived name.

extern "C" const void *__identifier("??_7BfmeBaseVUQ@@6B@")[];

class __declspec(novtable) BfmeBaseVUQView
{
public:
	virtual ~BfmeBaseVUQView() { *(const void ***)this = __identifier("??_7BfmeBaseVUQ@@6B@"); }
};

#include "ascii_string.h"

class ThingTemplate;

namespace _STL
{
template <class First, class Second>
struct pair
{
};

template <class Pair>
struct _Select1st
{
};

template <class Type>
struct less
{
};

template <class Type>
class allocator
{
};

template <class Key, class Value, class Select, class Compare, class Allocator>
class _Rb_tree
{
public:
	~_Rb_tree();
};
}

typedef _STL::_Rb_tree<ThingTemplate const *,
                        _STL::pair<ThingTemplate const *const, int>,
                        _STL::_Select1st<_STL::pair<ThingTemplate const *const, int> >,
                        _STL::less<ThingTemplate const *>,
                        _STL::allocator<_STL::pair<ThingTemplate const *const, int> > >
	ThingTemplateRbTree;

void __cdecl operator delete(void *block);

class Rva0034C5E0 : public BfmeBaseVUQView
{
public:
	~Rva0034C5E0();

private:
	AsciiString m_str;                                         ///< +0x04
	unsigned int m_pad08;                                      ///< +0x08 (untouched by this body)
	ThingTemplateRbTree *m_tree;                                ///< +0x0C
};

// @??1Rva0034C5E0@@UAE@XZ 0x0034E2E0 (one class with the ctor at 0x0034C5E0;
// see targets/game/reverse/identity_evidence/0034C5E0-one-class-ctor-dtor.md)
Rva0034C5E0::~Rva0034C5E0()
{
	ThingTemplateRbTree *tree = m_tree;

	if (tree != 0)
	{
		tree->~ThingTemplateRbTree();
		operator delete(tree);
	}

	m_tree = 0;
}
