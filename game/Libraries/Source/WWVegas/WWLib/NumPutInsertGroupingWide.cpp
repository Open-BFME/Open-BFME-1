// cl: /O2 /EHsc /MD
// STLport 4.5.3 num_put.cpp, wide half: __insert_grouping_aux<wchar_t> at retail
// 0x00845AA0 (177B) and __insert_grouping(wchar_t*,...) at 0x00845BD0, which forwards to it.

typedef int ptrdiff_t;

extern "C" __declspec(dllimport) void *__cdecl memmove(void *,
	const void *, unsigned int);

namespace _STL
{

template <class CharT>
class char_traits
{
};

template <class CharT>
class allocator
{
};

template <class CharT, class Traits, class Alloc>
class basic_string
{
public:
	typedef unsigned size_type;
	typedef const CharT &const_reference;

	size_type size() const { return (size_type)(_M_finish - _M_start); }
	const_reference operator[](unsigned n) const { return _M_start[n]; }

private:
	CharT *_M_start;
	CharT *_M_finish;
};

typedef basic_string<char, char_traits<char>, allocator<char> > string;

struct __true_type
{
};

inline void *__copy_trivial_backward(const void *first, const void *last,
	void *result)
{
	const ptrdiff_t nbytes = (const char *)last - (const char *)first;
	return nbytes > 0
		? memmove((char *)result - nbytes, first, nbytes)
		: result;
}

template <class InputIter, class OutputIter>
inline OutputIter __copy_backward_ptrs(InputIter first, InputIter last,
	OutputIter result, const __true_type &)
{
	return (OutputIter)__copy_trivial_backward(first, last, result);
}

template <class InputIter, class OutputIter>
inline OutputIter __copy_backward_aux(InputIter first, InputIter last,
	OutputIter result, const __true_type &)
{
	return __copy_backward_ptrs(first, last, result, __true_type());
}

template <class InputIter, class OutputIter>
inline OutputIter copy_backward(InputIter first, InputIter last,
	OutputIter result)
{
	return __copy_backward_aux(first, last, result, __true_type());
}

template <class Char>
ptrdiff_t __cdecl __insert_grouping_aux(Char *first, Char *last,
	const string &grouping, Char separator, Char Plus, Char Minus,
	int basechars)
{
	if (first == last)
		return 0;

	int sign = 0;
	if (*first == Plus || *first == Minus)
	{
		sign = 1;
		++first;
	}

	first += basechars;
	string::size_type n = 0;
	Char *cur_group = last;
	int groupsize = 0;
	while (true)
	{
		groupsize = n < grouping.size()
			? (int)(signed char)grouping[n] : groupsize;
		++n;

		if (groupsize <= 0 || groupsize >= (int)(cur_group - first))
			break;

		cur_group -= groupsize;
		++last;
		copy_backward(cur_group, last, last + 1);
		*cur_group = separator;
	}

	return (last - first) + sign + basechars;
}

ptrdiff_t __cdecl __insert_grouping(unsigned short *first,
	unsigned short *last, const string &grouping, unsigned short separator,
	unsigned short Plus, unsigned short Minus, int basechars)
{
	return __insert_grouping_aux(first, last, grouping, separator, Plus,
		Minus, basechars);
}

} // namespace _STL
