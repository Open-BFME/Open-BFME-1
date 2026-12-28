// cl: /EHsc
// stlport

#include <cstring>

extern "C" void *(__cdecl *_imp__memmove)(void *, const void *, unsigned int);
#define bfme_memmove_ptr _imp__memmove

#define memmove (*bfme_memmove_ptr)
#include <vector>
#undef memmove

// _M_fill_insert is matched at 0x001DBAB0 in ObjectTypes.cpp.
namespace _STL
{
template <> void vector<int>::_M_fill_insert(int *position, size_t count, const int &value);
}

template class _STL::vector<int>;
template void _STL::vector<int>::_M_initialize_aux<int>(int, int, const _STL::__true_type &);
template _STL::vector<int>::vector(int, int, const _STL::allocator<int> &);
