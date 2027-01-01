// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// deque pop_front of a 4-byte refcounted handle with 0x80-byte blocks.

#include "../../../Libraries/Source/templates/templates_referenceptr.h"

extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(
	long volatile *lpAddend);

namespace _STL
{
	// The node allocator's pool entry points are private STLport members
	// (_STL::__node_alloc<true, 0>::_M_allocate at 0x0082E540, _M_deallocate at
	// 0x0082E5F0); these TU-local helpers reach them under their real names.
	template <bool __threads, int __inst> class __node_alloc;
	static void nodePoolDeallocate(void *block, unsigned int bytes);
	template <bool __threads, int __inst>
	class __node_alloc
	{
		friend void nodePoolDeallocate(void *, unsigned int);
		static void *__cdecl _M_allocate(unsigned int __n);
		static void __cdecl _M_deallocate(void *__p, unsigned int __n);
	};
	static inline void nodePoolDeallocate(void *block, unsigned int bytes) { __node_alloc<true, 0>::_M_deallocate(block, bytes); }
}

class RefCountedThing
{
public:
	virtual ~RefCountedThing();

	void Release_Ref(void)
	{
		if (InterlockedDecrement(&m_refCount) <= 0)
			delete this;
	}

	long m_refCount;
};

// Finish iterator sits at +0x10 of the deque, so the this pointer is the
// deque object and fields are at +0x10/+0x14/+0x18/+0x1c.

class Open269E810DequeFull
{
public:
	void _M_pop_back_aux();

	char m_pad[0x10];
	ReferencePtr<RefCountedThing> *_M_cur;
	ReferencePtr<RefCountedThing> *_M_first;
	ReferencePtr<RefCountedThing> *_M_last;
	ReferencePtr<RefCountedThing> **_M_node;
};

// ?_M_pop_back_aux@Open269E810DequeFull@@QAEXXZ
void Open269E810DequeFull::_M_pop_back_aux()
{
	if (_M_first)
		_STL::nodePoolDeallocate(_M_first, 0x80);

	ReferencePtr<RefCountedThing> **node = _M_node - 1;
	_M_node = node;
	ReferencePtr<RefCountedThing> *first = *node;
	_M_first = first;
	ReferencePtr<RefCountedThing> *last = first + 32;
	_M_last = last;
	_M_cur = last - 1;
	_M_cur->~ReferencePtr<RefCountedThing>();
}
