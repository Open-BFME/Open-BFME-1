// cl: /O2 /MD /D_STLP_USE_STATIC_LIB /EHsc
// stlport
//
// STLport 4.5.3 money_get<char, istreambuf_iterator<char> >::do_get(string&),
// retail 0x0083CB60, 2784 bytes with its jump table.  It is the sibling slot
// that the landed do_get(long double&) at 0x00837620 calls.  The body is the
// vendored template in inputs/vendor/stlport/stl/_monetary.c, unedited.
//
// The helpers below only settle which callees stay out of line, as retail has
// them: equal, _M_getc, sbumpc and mismatch are called, while __get_string and
// the locale destructor are inlined.

#define __BUILDING_STLPORT 1
#define _STLP_REAL_LOCALE_IMPLEMENTED
#include <stl/_config.h>
#include <stl/_ios_base.h>
#include <stl/_stdio_file.h>
#pragma auto_inline(off)
#include <stl/_streambuf.h>
#pragma auto_inline(on)

#include "stlport_prefix.h"

#include <stl/_string.h>
#include <stl/_numpunct.h>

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

	__declspec(noinline) bool equal(const istreambuf_iterator &__i) const
	{
		if (this->_M_buf)
			this->_M_getc();
		if (__i._M_buf)
			__i._M_getc();
		return this->_M_eof == __i._M_eof;
	}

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
	__declspec(noinline) void _M_getc() const
	{
		if (_M_have_c)
			return;
		typename Traits::int_type __c = _M_buf->sgetc();
		_M_c = Traits::to_char_type(__c);
		_M_eof = Traits::eq_int_type(__c, Traits::eof());
		_M_have_c = true;
	}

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

// Retail calls the landed mismatch at 0x0083D640.
template <> pair<istreambuf_iterator<char, char_traits<char> >, const char *>
mismatch(istreambuf_iterator<char, char_traits<char> >,
	 istreambuf_iterator<char, char_traits<char> >, const char *);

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

typedef istreambuf_iterator<char, char_traits<char> > BfmeNarrowGetIterator;

// The vendored assign calls _M_assign_dispatch directly.  VC7.1 then sees that
// the callee ignores the empty tag and drops the store that initializes it, and
// retail keeps that store.  Going through a member pointer compiles to the same
// direct call and keeps the store.  Always inlined, so it has no body of its own.
// ?string::assign present-unmatched
template <>
template <>
__forceinline string &string::assign(char *__first, char *__last)
{
	string &(string::*__f)(char *, char *, const __false_type &) = &string::_M_assign_dispatch;
	return (this->*__f)(__first, __last, __false_type());
}

template <>
__forceinline pair<BfmeNarrowGetIterator, bool> __get_string(
	BfmeNarrowGetIterator __first, BfmeNarrowGetIterator __last,
	char *__str_first, char *__str_last)
{
	pair<BfmeNarrowGetIterator, const char *> __pr =
		mismatch(__first, __last, (const char *)__str_first);
	return make_pair(__pr.first, __pr.second == __str_last);
}

template BfmeNarrowGetIterator
money_get<char, BfmeNarrowGetIterator>::do_get(BfmeNarrowGetIterator,
					       BfmeNarrowGetIterator,
					       bool,
					       ios_base &,
					       ios_base::iostate &,
					       string_type &) const;

_STLP_END_NAMESPACE
