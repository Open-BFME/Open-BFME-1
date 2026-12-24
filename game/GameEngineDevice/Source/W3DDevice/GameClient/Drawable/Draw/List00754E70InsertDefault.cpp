// cl: /DNDEBUG /DWIN32 /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
//
// Retail 0x00754E70, 128 bytes, thiscall, ret 8.
//
// Identity: matched caller 0x00755170
// (?apply@Synchronize00755170@@QAEXPAPAUEntry00755170@@0@Z) reaches this body
// through the ILT entry E9 at 0x0002385D, which the ledger pins as
// ?insertDefault@List00754E70@@QAE?AUIter00754E70@@U2@@Z
//
// ABI read from the retail bytes:
//   thiscall, two 4-byte stack slots popped by `ret 8`:
//     [esp+4]  hidden return buffer for Iter00754E70 (a class with a
//              user-defined copy ctor, so MSVC returns it through a pointer)
//     [esp+8]  the by-value Iter00754E70 argument (its single `node` word)
//   this is never read: STLport's insert(position, value) only rewrites the
//   links around `position`, so ecx is free for the placement-new `this`.
//   - sub esp,0x14 / push esi / push edi frame; a 12-byte default-empty
//     vector temporary is materialised at [esp+0x10] by three inline
//     null stores, a 0x14-byte node is allocated through the matched
//     __node_alloc<true,0>::_M_allocate (0x0082E540), the payload is copy-constructed at
//     node+8 through the matched vector copy ctor (ILT 0x000494AE ->
//     0x00753C60), and the four link stores follow, ending with the node
//     written through the hidden return slot.
// The class vocabulary (Node00754E70 / Iter00754E70 / List00754E70) is the one
// the matched caller file already declares for its list member, so the two TUs
// agree on the names this body is pinned under.
//
// _STLP_NO_EXCEPTIONS is load-bearing: it removes the try/unwind pair from
// _M_create_node (_list.h:236), which is what makes MSVC 7.1 inline the
// allocation and the payload copy. With the pair present the body is 92 bytes
// and never calls the allocator. Same lever as the matched sibling
// Rva000D07A0ListPushBack.cpp.
#define _STLP_NO_EXCEPTIONS 1
#include <list>
#include <vector>

// The payload copy at 0x00753C60 is not vector<Object *>'s: retail's thunk table contradicts that
// name there and confirms it at 0x001D9540. Only the four-byte trivial element is proven.
class Element00754E70;
class Object;

namespace _STL
{
	template <>
	_Vector_base<Object *, allocator<Object *> >::_Vector_base(
		size_t, const allocator<Object *> &);
	template <>
	_Vector_base<Element00754E70 *, allocator<Element00754E70 *> >::_Vector_base(
		size_t, const allocator<Element00754E70 *> &);
}

struct Node00754E70
{
	Node00754E70 *next;
	Node00754E70 *prev;
	_STL::vector<Element00754E70 *> data;
};

struct Iter00754E70
{
	Node00754E70 *node;
	Iter00754E70(Node00754E70 *p) : node(p) {}
	Iter00754E70(const Iter00754E70 &p) : node(p.node) {}
};

class List00754E70
{
public:
	Iter00754E70 insertDefault(Iter00754E70 position);
	void rva00755000();
private:
	_STL::list<_STL::vector<Element00754E70 *> > m_values;
};

Iter00754E70 List00754E70::insertDefault(Iter00754E70 position)
{
	typedef _STL::vector<Element00754E70 *> Value;
	typedef _STL::_List_iterator<Value, _STL::_Nonconst_traits<Value> > RvaIterator;
	RvaIterator where((_STL::_List_node<Value> *)position.node);
	RvaIterator created = m_values.insert(where, Value());
	return Iter00754E70((Node00754E70 *)created._M_node);
}

// ?rva00755000@List00754E70@@QAEXXZ
// Open BFME 2 Code/Libraries/Source/WWVegas/WWLib/stlport_list_int_o1.cpp.
void List00754E70::rva00755000()
{
    insertDefault(Iter00754E70((Node00754E70 *)m_values.end()._M_node));
}

// Emission anchor, absent from retail: instantiates the vector<Object *> copy helpers this TU owns
// (0x0016E260, 0x0016F6B0 and 0x0016FEF0).
void emitObjectVectorCopyHelpers00754E70(const _STL::vector<Object *> &source, _STL::vector<Object *> *copy)
{
	new (copy) _STL::vector<Object *>(source);
}
