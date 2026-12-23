// cl: /O2 /MD /D_STLP_USE_STATIC_LIB /EHsc
// stlport
//
// STLport 4.5.3 money_get<wchar_t, istreambuf_iterator<wchar_t> >::
// do_get(wstring&), retail 0x0083D930, 2792 bytes with its jump table.  It is
// the wide twin of stlport_money_get_string.cpp and the sibling slot that the
// landed do_get(long double&) at 0x00839410 calls.  The body is the vendored
// template in inputs/vendor/stlport/stl/_monetary.c, unedited.
//
// The specializations below only settle which callees stay out of line, as
// retail has them.  The bodies are the vendored ones.  Removing any one of them
// changes the frame or the inlining of the string destructors.

#define __BUILDING_STLPORT 1
#define _STLP_REAL_LOCALE_IMPLEMENTED
#include <stl/_config.h>
#include <stl/_string.h>

_STLP_BEGIN_NAMESPACE
template <>
__declspec(noinline)
basic_string<char, char_traits<char>, allocator<char> >::~basic_string()
{
	_Destroy(this->_M_start, this->_M_finish + 1);
}

template <>
__declspec(noinline)
wchar_t *basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::insert(
	wchar_t *__p, wchar_t __c)
{
	if (__p == this->_M_finish) {
		push_back(__c);
		return this->_M_finish - 1;
	}
	return _M_insert_aux(__p, __c);
}
_STLP_END_NAMESPACE

#include <stl/_ios_base.h>
#include <stl/_stdio_file.h>
#pragma auto_inline(off)
#include <stl/_streambuf.h>
#pragma auto_inline(on)

#include "stlport_prefix.h"

#include <stl/_string.h>
#include <stl/_numpunct.h>

_STLP_BEGIN_NAMESPACE
template <>
__declspec(noinline)
void __node_alloc<true, 0>::deallocate(void *p, size_t n) throw()
{
	if (n > (size_t)_MAX_BYTES)
		__stl_delete(p);
	else
		_M_deallocate(p, n);
}

template <>
__declspec(noinline)
basic_streambuf<wchar_t, char_traits<wchar_t> >::int_type
basic_streambuf<wchar_t, char_traits<wchar_t> >::sbumpc()
{
	return _M_gnext < _M_gend ?
		char_traits<wchar_t>::to_int_type(*_M_gnext++) : this->uflow();
}
_STLP_END_NAMESPACE

#define _STLP_INTERNAL_ISTREAMBUF_ITERATOR_H

_STLP_BEGIN_NAMESPACE

template <class CharT, class Traits>
class istreambuf_iterator
{
public:
	typedef CharT char_type;
	typedef Traits traits_type;
	typedef basic_streambuf<CharT, Traits> streambuf_type;

	istreambuf_iterator(streambuf_type * = 0);

	// Both stay declared only.  With either body visible VC7.1 keeps the loop
	// index in a register instead of the error reference.
	__declspec(noinline) bool equal(const istreambuf_iterator &__i) const;

	CharT operator*() const { this->_M_getc(); return _M_c; }
	istreambuf_iterator &operator++()
	{
		_M_buf->sbumpc();
		_M_have_c = false;
		return *this;
	}
	istreambuf_iterator operator++(int)
	{
		istreambuf_iterator __tmp = *this;
		++*this;
		return __tmp;
	}

public:
	__declspec(noinline) void _M_getc() const;

	streambuf_type *_M_buf;
	mutable CharT _M_c;
	mutable unsigned char _M_eof;
	mutable unsigned char _M_have_c;
};

template <class CharT, class Traits>
inline bool operator==(const istreambuf_iterator<CharT, Traits> &x,
		       const istreambuf_iterator<CharT, Traits> &y)
{
	return x.equal(y);
}

template <class CharT, class Traits>
inline bool operator!=(const istreambuf_iterator<CharT, Traits> &x,
		       const istreambuf_iterator<CharT, Traits> &y)
{
	return !x.equal(y);
}

// Retail calls the landed mismatch at 0x0083E420.
template <> pair<istreambuf_iterator<wchar_t, char_traits<wchar_t> >, const wchar_t *>
mismatch(istreambuf_iterator<wchar_t, char_traits<wchar_t> >,
	 istreambuf_iterator<wchar_t, char_traits<wchar_t> >, const wchar_t *);

_STLP_END_NAMESPACE

#include <stl/_monetary.h>

_STLP_BEGIN_NAMESPACE

// Retail inlines the locale destructor here, so its body has to be visible.
// It matches the landed 0x00832170 body.
class _Locale_impl
{
public:
	virtual void _bfme_slot0(void) = 0;
	virtual void _bfme_incr(void) = 0;
	virtual void _bfme_decr(void) = 0;
};

__forceinline locale::~locale() _STLP_NOTHROW
{
	_M_impl->_bfme_decr();
}

typedef istreambuf_iterator<wchar_t, char_traits<wchar_t> > BfmeWideGetIterator;

// ?wstring::assign present-unmatched
template <>
template <>
__declspec(noinline) wstring &wstring::assign(wchar_t *__first, wchar_t *__last)
{
	return _M_assign_dispatch(__first, __last, __false_type());
}

template <>
__forceinline pair<BfmeWideGetIterator, bool> __get_string(
	BfmeWideGetIterator __first, BfmeWideGetIterator __last,
	wchar_t *__str_first, wchar_t *__str_last)
{
	pair<BfmeWideGetIterator, const wchar_t *> __pr =
		mismatch(__first, __last, (const wchar_t *)__str_first);
	return make_pair(__pr.first, __pr.second == __str_last);
}

template BfmeWideGetIterator
money_get<wchar_t, BfmeWideGetIterator>::do_get(BfmeWideGetIterator,
					       BfmeWideGetIterator,
					       bool,
					       ios_base &,
					       ios_base::iostate &,
					       string_type &) const;

_STLP_END_NAMESPACE
