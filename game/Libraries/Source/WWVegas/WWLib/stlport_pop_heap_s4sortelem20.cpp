// cl: /DNDEBUG /MD /EHsc

extern "C" int memcmp(const void *left, const void *right, unsigned int count);
#pragma intrinsic(memcmp)
extern "C" void __cdecl __identifier("??4?$vector@UGen_t_002e13b0_p12cd@@V?$allocator@UGen_t_002e13b0_p12cd@@@_STL@@@_STL@@QAEAAV01@ABV01@@Z")() throw(...);

#include "ascii_string.h"


// Retail S4+0 is the AsciiString wrapper. Its four-byte StringBase subobject
// keeps the 20-byte record layout, while cleanup resolves the distinct QAE
// AsciiString destructor (RVA 0x005EE90 / ILT 0x0000D828), not the private
// StringBase<char> destructor.

struct BfmeSortTailElement12;

class BfmeSortElem20Tail
{
public:
	BfmeSortElem20Tail(const BfmeSortElem20Tail &other);
	~BfmeSortElem20Tail();
	void set(const BfmeSortElem20Tail &other);

private:
	BfmeSortTailElement12 *m_begin;
	BfmeSortTailElement12 *m_end;
	BfmeSortTailElement12 *m_capacity;
};

struct S4SortElem20
{
	AsciiString m_bfmeName;
	char m_bfmeFlag;
	BfmeSortElem20Tail m_bfmeTail;
};

struct S4Cmp002EB8E0
{
	int m_bfmeSlot;
};

namespace _STL
{

// ?__adjust_heap absent-from-retail
template <class RandomAccessIterator, class Distance, class Tp, class Compare>
void __adjust_heap(RandomAccessIterator first, Distance holeIndex,
	Distance len, Tp val, Compare comp);

}

namespace _STL
{

template <class RandomAccessIterator, class Tp, class Compare, class Distance>
void __pop_heap(RandomAccessIterator, RandomAccessIterator,
    RandomAccessIterator, Tp, Compare, Distance *);

template <>
void __pop_heap<S4SortElem20 *, S4SortElem20, S4Cmp002EB8E0, int>(
    S4SortElem20 *first, S4SortElem20 *last, S4SortElem20 *result,
    S4SortElem20 value, S4Cmp002EB8E0 comp, int *)
{
    S4SortElem20 *source = first;
    result->m_bfmeName = source->m_bfmeName;
    result->m_bfmeFlag = source->m_bfmeFlag;
    typedef void (BfmeSortElem20Tail::*SetTail)(const BfmeSortElem20Tail &);
    union { void *asVoid; SetTail asMember; } setTailCast;
    setTailCast.asVoid = (void *)__identifier("??4?$vector@UGen_t_002e13b0_p12cd@@V?$allocator@UGen_t_002e13b0_p12cd@@@_STL@@@_STL@@QAEAAV01@ABV01@@Z");
    (result->m_bfmeTail.*setTailCast.asMember)(source->m_bfmeTail);
    __adjust_heap(first, 0, (int)(((char *)last - (char *)first) / 20),
        value, comp);
}

}
