// cl: /EHsc
// stlport
//
// Near-twin of ?erase@?$vector@UFXBoneInfo@@...@Z
// (game/GameEngine/Source/Common/Thing/ModuleFactory.cpp), and sibling of
// game/GameEngine/Source/Common/VectorEraseStride44A.cpp (0x00252E70): same
// vector<T>::erase(first,last) shape at the same 44-byte (0x2c) stride, but
// a different element destructor.  Direct (non-vtable) destructor call, so
// no vptr; pinned in targets/game/reverse/symbols.csv as ??1Gen_dtor_0002a8bab@@QAE@XZ.

#include <vector>
extern "C" void __identifier("??1S4Elem007746E0@@QAE@XZ")() throw(...);

struct Gen_dtor_0002a8bab
{
	char m_bytes[ 0x2c ];
	__forceinline ~Gen_dtor_0002a8bab() { union { void (*raw)(); void (Gen_dtor_0002a8bab::*call)(); } u; u.raw = __identifier("??1S4Elem007746E0@@QAE@XZ"); (this->*u.call)(); }
};

template class _STL::vector<Gen_dtor_0002a8bab>;
