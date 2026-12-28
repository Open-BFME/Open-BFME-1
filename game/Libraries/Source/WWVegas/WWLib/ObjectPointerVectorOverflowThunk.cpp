extern "C" void __identifier("?_M_insert_overflow@?$vector@UGen_t_00754110_m4pod@@V?$allocator@UGen_t_00754110_m4pod@@@_STL@@@_STL@@IAEXPAUGen_t_00754110_m4pod@@ABU3@ABU__true_type@2@I_N@Z")() throw(...);
class Object;

namespace _STL
{
struct __true_type {};

template <class Type>
class allocator
{
};

template <class Type, class Allocator>
class vector
{
protected:
	void _M_insert_overflow(Type *, Type const &, __true_type const &, unsigned int, bool);
};

class ObjectPointerInsertOverflowShim
{
public:
	__forceinline void insert_overflow(Object ** a0, Object *const & a1, __true_type const & a2, unsigned int a3, bool a4) { union { void (*raw)(); void (ObjectPointerInsertOverflowShim::*call)(Object **, Object *const &, __true_type const &, unsigned int, bool); } u; u.raw = __identifier("?_M_insert_overflow@?$vector@UGen_t_00754110_m4pod@@V?$allocator@UGen_t_00754110_m4pod@@@_STL@@@_STL@@IAEXPAUGen_t_00754110_m4pod@@ABU3@ABU__true_type@2@I_N@Z"); (this->*u.call)(a0, a1, a2, a3, a4); }
};

void vector<Object *, allocator<Object *> >::_M_insert_overflow(
	Object **pos, Object *const &x, __true_type const &tag, unsigned int fill_len, bool at_end)
{
	((ObjectPointerInsertOverflowShim *)this)->insert_overflow(pos, x, tag, fill_len, at_end);
}
}
