// cl: /O2 /DNDEBUG /MD
// The 5-byte ILT at 0x00030215 forwards to the matched std::find helper over
// BfmeItemKA pointers at 0x00433CF0. The destructor at 0x00435780 calls it.

class BfmeItemKA;

namespace _STL
{
struct random_access_iterator_tag;

template <class Iterator, class T>
Iterator __find(Iterator first, Iterator last, const T &value,
	const random_access_iterator_tag &tag);
}

BfmeItemKA **j_00030215(BfmeItemKA **first, BfmeItemKA **last, BfmeItemKA *const &value,
	const _STL::random_access_iterator_tag &tag)
{
	return _STL::__find(first, last, value, tag);
}
