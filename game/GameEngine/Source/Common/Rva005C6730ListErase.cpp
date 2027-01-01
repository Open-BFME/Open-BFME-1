// cl: /DNDEBUG /MD /EHsc
// address-derived identity: retail RVA 0x005C6730 (84 bytes), exact.
// Intrusive circular-list erase-by-id: walk from the sentinel, unlink the
// matching node, unlink its value through the shared 0x00013994 handle
// thunk, then free the node through STLport __node_alloc<true,0>.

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

// The 12-byte value at the end of the node is EA's TrackingPtr; the thunk 0x00013994 goes to its destructor.
#include "../../../Libraries/Source/templates/templates_trackingptr.h"

namespace FXParticleSystem
{
class ParticleSystem;
}

// Retail calls this function here instead of expanding it.
template <> TrackingPtr<FXParticleSystem::ParticleSystem>::~TrackingPtr();

struct Rva005C6730Node
{
	Rva005C6730Node *m_next;
	Rva005C6730Node *m_prev;
	TrackingPtr<FXParticleSystem::ParticleSystem> m_value;
};

struct Rva005C6730Key
{
	int m_id;
};

class Rva005C6730List
{
public:
	void erase(Rva005C6730Key *key);

	unsigned char m_head[0x80];
	Rva005C6730Node *m_sentinel;
	unsigned char m_mid[8];
	int m_count;
};

void Rva005C6730List::erase(Rva005C6730Key *key)
{
	Rva005C6730Node *sentinel = m_sentinel;
	Rva005C6730Node *node = sentinel->m_next;

	while (node != sentinel)
	{
		if (reinterpret_cast<int>(node->m_value.m_obj) == key->m_id)
			break;

		node = node->m_next;
	}

	if (node == m_sentinel)
		return;

	Rva005C6730Node *next = node->m_next;
	Rva005C6730Node *prev = node->m_prev;
	prev->m_next = next;
	next->m_prev = prev;

	node->m_value.~TrackingPtr();

	_STL::nodePoolDeallocate(node, 0x14);

	m_count--;
}
