// cl: /DNDEBUG /MD /GX- /O2 /Ob2

void __cdecl operator delete(void *block);
class Rva006152A0Vector;

// STLport's private node-pool entry point at retail 0x0082E5F0.
namespace _STL
{
template <bool __threads, int __inst>
class __node_alloc
{
	friend class ::Rva006152A0Vector;
	static void __cdecl _M_deallocate(void *block, unsigned int bytes);
};
}

#include "../../../Libraries/Source/templates/templates_trackingptr.h"

namespace FXParticleSystem
{
class ParticleSystem
{
public:
	unsigned char m_unreconstructed00[ 0x98 ];
	TrackingPtr<ParticleSystem> *m_firstTrackingPtr;
	TrackingPtr<ParticleSystem> *m_lastTrackingPtr;
};
}

struct Rva006152A0Node : public TrackingPtr<FXParticleSystem::ParticleSystem>
{
	unsigned int m_value;
};

class Rva006152A0Vector
{
public:
	void destroy();

private:
	Rva006152A0Node *m_begin;
	Rva006152A0Node *m_end;
	Rva006152A0Node *m_capacity;
};

void Rva006152A0Vector::destroy()
{
	Rva006152A0Node *it = m_begin;
	Rva006152A0Node *last = m_end;

	while (it != last) {
		it->~Rva006152A0Node();
		++it;
	}

	if (m_begin != 0) {
		unsigned int bytes = sizeof(Rva006152A0Node) * (m_capacity - m_begin);
		if (bytes > 0x80)
			operator delete(m_begin);
		else
			_STL::__node_alloc<true, 0>::_M_deallocate(m_begin, bytes);
	}
}
