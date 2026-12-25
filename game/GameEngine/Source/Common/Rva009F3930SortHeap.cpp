// cl: /DNDEBUG /MD /EHsc
// stlport
#include <algorithm>
struct S4SortElem8 { int m_a; float m_b; };
struct S4Cmp009F3400
{
	bool operator()(const S4SortElem8& left, const S4SortElem8& right) const
	{
		return left.m_b < right.m_b;
	}
};
namespace _STL {
template <class RandomAccessIterator, class Distance, class Tp, class Compare>
void __push_heap(RandomAccessIterator first, Distance holeIndex, Distance topIndex, Tp val, Compare comp);
template <class RandomAccessIterator, class Distance, class Tp, class Compare>
void __adjust_heap(RandomAccessIterator first, Distance holeIndex, Distance len, Tp val, Compare comp);
}
template void _STL::sort_heap<S4SortElem8*, S4Cmp009F3400>(S4SortElem8*, S4SortElem8*, S4Cmp009F3400);
