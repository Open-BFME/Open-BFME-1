// cl: /O2 /MD /D_STLP_USE_STATIC_LIB /EHsc
// stlport
// STLport 4.5.3 money_put<wchar_t, ostreambuf_iterator<wchar_t> >::do_put(
// ostreambuf_iterator, bool, ios_base&, wchar_t, const string&), retail
// 0x00839850 (2687 bytes).  The canonical body lives in stl/_monetary.c; this
// is the wide twin of the narrow overload in MoneyPutCharString.cpp
// (0x008379C0).
//
// Identity: RTTI type descriptor 0x012C7668 names money_put<wchar_t,
// ostreambuf_iterator<wchar_t> >; vtable 0x0112E9E8 slot 0 is the matched
// scalar-deleting destructor 0x008323F0, slot 1 reaches this body, slot 2 is
// the matched long-double do_put 0x00836140.
//
// BFME's locale release is inline at the end of this body.  STLport's public
// header leaves _Locale_impl opaque, so complete its three-slot ABI here.
#include "stlport_prefix.h"

#include <string>
_STLP_BEGIN_NAMESPACE
void __cdecl bfmeMayThrow();
// Retail keeps the node allocator's deallocate out of line for wide strings.
#pragma inline_depth(0)
template <> __forceinline void allocator<wchar_t>::deallocate(wchar_t* p, size_type n) {
  if (p != 0) __node_alloc<true, 0>::deallocate((void*)p, n * sizeof(wchar_t));
}
#pragma inline_depth(255)
// Declared only: the out-of-line constructor may keep the buffer's address, so
// retail reloads the grouped digits after the grouping helper returns.
template <> _String_base<wchar_t, allocator<wchar_t> >::_String_base(const allocator<wchar_t>&);
// The eight destructor calls compile to nothing.  They raise the inline cost of
// the block release (the device of Open BFME 2 stlport_wide_money_put_string.cpp):
// retail calls it at the temporaries and early exits and inlines it at the end.
enum { _MONEY_LEAKS_CHECK = 0 };
struct _MoneyLeak { ~_MoneyLeak() { if (_MONEY_LEAKS_CHECK) bfmeMayThrow(); } };
struct _MoneyPhantom { _MoneyLeak l; };
template <> inline void _String_base<wchar_t, allocator<wchar_t> >::_M_deallocate_block() {
  _M_end_of_storage.deallocate(_M_start, _M_end_of_storage._M_data - _M_start);
  ((_MoneyPhantom *)this)->_MoneyPhantom::~_MoneyPhantom();
  ((_MoneyPhantom *)this)->_MoneyPhantom::~_MoneyPhantom();
  ((_MoneyPhantom *)this)->_MoneyPhantom::~_MoneyPhantom();
  ((_MoneyPhantom *)this)->_MoneyPhantom::~_MoneyPhantom();
  ((_MoneyPhantom *)this)->_MoneyPhantom::~_MoneyPhantom();
  ((_MoneyPhantom *)this)->_MoneyPhantom::~_MoneyPhantom();
  ((_MoneyPhantom *)this)->_MoneyPhantom::~_MoneyPhantom();
  ((_MoneyPhantom *)this)->_MoneyPhantom::~_MoneyPhantom();
}
_STLP_END_NAMESPACE
#define private public
#include <stl/_monetary.h>
#undef private

class Rva0083A3C0SlotForward { public: void* forward(void*); };
class Rva0083A3E0SlotForward { public: void* forward(void*); };
class Rva0083A400SlotForward { public: void* forward(void*); };
class Rva0083A420SlotForward { public: void* forward(void*); };
class Rva0083A340SlotForward { public: void* forward(void*); };
class Rva0083A360SlotForward { public: void* forward(void*); };
class Rva0083A380SlotForward { public: void* forward(void*); };
class Rva0083A3A0SlotForward { public: void* forward(void*); };

_STLP_BEGIN_NAMESPACE

extern locale::id g_Va012C7458;
extern locale::id g_Va012C7454;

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

typedef ostreambuf_iterator<wchar_t, char_traits<wchar_t> > BfmeWidePutIterator;

template <> __forceinline BfmeWidePutIterator& BfmeWidePutIterator::operator=(wchar_t c) {
  _M_ok = _M_ok && !traits_type::eq_int_type(
      _M_buf->sputc(c), traits_type::eof());
  return *this;
}
// Defined here (retail 0x00835EF0) so the iterator tags can share one slot.
template <> inline BfmeWidePutIterator __copy<const wchar_t*, BfmeWidePutIterator, int>(
    const wchar_t* first, const wchar_t* last, BfmeWidePutIterator result,
    const random_access_iterator_tag&, int*) {
  for (int n = last - first; n > 0; --n) {
    *result = *first;
    ++first;
    ++result;
  }
  return result;
}
_STLP_END_NAMESPACE
// The currency symbol goes through the second copy of the same helper.
_STL::ostreambuf_iterator<wchar_t, _STL::char_traits<wchar_t> > bfmeRva0083A2D0CopyWide(
    const wchar_t* first, const wchar_t* last,
    _STL::ostreambuf_iterator<wchar_t, _STL::char_traits<wchar_t> > result,
    const _STL::random_access_iterator_tag&, int*);
_STLP_BEGIN_NAMESPACE

#pragma inline_depth(0)
static __forceinline BfmeWidePutIterator __money_fill_n(BfmeWidePutIterator first, unsigned int n, const wchar_t& value) {
  for (; n > 0; --n) first = value;
  return first;
}
__forceinline void __money_write_point(BfmeWidePutIterator& out, const wchar_t& value) {
  out = value;
}
__forceinline BfmeWidePutIterator __money_copy_symbol(const wchar_t* first, const wchar_t* last, BfmeWidePutIterator out) {
  random_access_iterator_tag tag;
  return bfmeRva0083A2D0CopyWide(first, last, out, tag, (int*)0);
}
__forceinline BfmeWidePutIterator __money_copy_external(const wchar_t* first, const wchar_t* last, BfmeWidePutIterator out) {
  random_access_iterator_tag tag;
  return __copy(first, last, out, tag, (int*)0);
}
__forceinline BfmeWidePutIterator __money_copy_tail(const wchar_t* first, const wchar_t* last, BfmeWidePutIterator out) {
  for (int n = last - first; n > 0; --n) {
    out = *first;
    ++first;
  }
  return out;
}
#pragma inline_depth(255)

// TU view of the wide forward-range initializer at retail 0x006616A0, whose owner
// is Gen_006616A0::bfmeAssign in Bfme5WideStringRanges.cpp.  The body is here so
// VC7.1 can see that the iterator tag does not escape and reuse its slot.
class BfmeWideRangeView {
public:
  void rva006616A0(const wchar_t* first, const wchar_t* last, const forward_iterator_tag&) {
    int bytes = (const char*)last - (const char*)first;
    size_t count = (size_t)(last - first) + 1;
    if (count <= (size_t)-1 / sizeof(wchar_t) && count > 0) {
      wchar_t* block = (wchar_t*)__node_alloc<true, 0>::allocate(count * sizeof(wchar_t));
      m_end = block + count;
      m_start = block;
      m_finish = block;
    }
    wchar_t* cursor = m_start;
    if (last != first)
      cursor = (wchar_t*)((char*)memmove(cursor, first, bytes) + bytes);
    m_finish = cursor;
    *cursor = 0;
  }
private:
  wchar_t* m_start;
  wchar_t* m_finish;
  wchar_t* m_end;
};
template <> basic_string<wchar_t>::basic_string(const basic_string<wchar_t>&);
#pragma inline_depth(0)
template <> template <> __forceinline basic_string<wchar_t>::basic_string(
    const wchar_t* first, const wchar_t* last, const allocator<wchar_t>& a)
    : _String_base<wchar_t, allocator<wchar_t> >(a) {
  reinterpret_cast<BfmeWideRangeView*>(this)->rva006616A0(first, last, forward_iterator_tag());
}
#pragma inline_depth(255)
// Adapted from Open BFME 2 Code/Libraries/Source/WWVegas/WWLib/stlport_wide_money_put_string.cpp.
template <> inline BfmeWidePutIterator money_put<wchar_t, BfmeWidePutIterator>::do_put(
    BfmeWidePutIterator __s, bool __intl, ios_base& __str,
    char_type __fill, const string_type& __digits) const
{
  typedef wchar_t _CharT;
  typedef BfmeWidePutIterator _OutputIter;
  typedef ctype<_CharT>             _Ctype;
  typedef moneypunct<_CharT, false> _Punct;
  typedef moneypunct<_CharT, true>  _Punct_intl;

  locale __loc = __str.getloc();
  const _Ctype&      __c_type      = use_facet<_Ctype>(__loc) ;
  const _Punct&      __punct      = *static_cast<const _Punct*>(__loc._M_use_facet(g_Va012C7458)) ;
  const _Punct_intl& __punct_intl = *static_cast<const _Punct_intl*>(__loc._M_use_facet(g_Va012C7454)) ;

  char_type __minus = __c_type.widen('-');
  char_type __plus  = __c_type.widen('+');
  char_type __space = __c_type.widen(' ');
  char_type __zero  = __c_type.widen('0');
  char_type __point = __intl ? __c_type.widen(__punct_intl.decimal_point())
			     : __c_type.widen(__punct.decimal_point());

  char_type __sep = __intl ? __punct_intl.thousands_sep()
			   : __punct     .thousands_sep();

  string __grouping = __intl ? ((*reinterpret_cast<const Rva0083A340SlotForward*>(&__punct_intl)).*reinterpret_cast<string (Rva0083A340SlotForward::*)() const>(&Rva0083A340SlotForward::forward))()
		             : ((*reinterpret_cast<const Rva0083A3C0SlotForward*>(&__punct)).*reinterpret_cast<string (Rva0083A3C0SlotForward::*)() const>(&Rva0083A3C0SlotForward::forward))();

  int __frac_digits      = __intl ? __punct_intl.frac_digits()
                                  : __punct.frac_digits();

  string_type __curr_sym = __intl ? ((*reinterpret_cast<const Rva0083A360SlotForward*>(&__punct_intl)).*reinterpret_cast<string_type (Rva0083A360SlotForward::*)() const>(&Rva0083A360SlotForward::forward))()
                                  : ((*reinterpret_cast<const Rva0083A3E0SlotForward*>(&__punct)).*reinterpret_cast<string_type (Rva0083A3E0SlotForward::*)() const>(&Rva0083A3E0SlotForward::forward))();

  if (__digits.size() == 0)
    return __s;

  string_type::const_iterator __digits_first = __digits.begin();
  string_type::const_iterator __digits_last  = __digits.end();

  bool __is_negative = *__digits_first == __minus;
  if (__is_negative)
    ++__digits_first;

  string_type __sign = __intl ?
			 __is_negative ? ((*reinterpret_cast<const Rva0083A3A0SlotForward*>(&__punct_intl)).*reinterpret_cast<string_type (Rva0083A3A0SlotForward::*)() const>(&Rva0083A3A0SlotForward::forward))()
				       : ((*reinterpret_cast<const Rva0083A380SlotForward*>(&__punct_intl)).*reinterpret_cast<string_type (Rva0083A380SlotForward::*)() const>(&Rva0083A380SlotForward::forward))()
			      :
			 __is_negative ? ((*reinterpret_cast<const Rva0083A420SlotForward*>(&__punct)).*reinterpret_cast<string_type (Rva0083A420SlotForward::*)() const>(&Rva0083A420SlotForward::forward))()
				       : ((*reinterpret_cast<const Rva0083A400SlotForward*>(&__punct)).*reinterpret_cast<string_type (Rva0083A400SlotForward::*)() const>(&Rva0083A400SlotForward::forward))();
  string_type::const_iterator __cp = __digits_first;
  while (__cp != __digits_last && __c_type.is(ctype_base::digit, *__cp))
    ++__cp;
  if (__cp == __digits_first)
    return __s;
  __digits_last = __cp;

  string_type __new_digits(__digits_first, __digits_last);

  if (__grouping.size() != 0) {
    if (__grouping.size() == 1)
      __grouping.push_back(__grouping[0]);
    __grouping[0] += __frac_digits;
    _CharT* __data_ptr = __CONST_CAST(_CharT*,__new_digits.data());
    _CharT* __data_end = __data_ptr + __new_digits.size();

    ptrdiff_t __value_length = __insert_grouping(__data_ptr,
	  				         __data_end,
					         __grouping,
					         __sep,
					         __plus, __minus, 0);
    __digits_first = __new_digits.begin();
    __digits_last  = __digits_first + __value_length;
  }

  size_t __width        = __str.width();

#if defined(_STLP_DEBUG) && (defined(__HP_aCC) || (__HP_aCC <= 1))
  size_t __value_length = operator -(__digits_last, __digits_first);
#else
  size_t __value_length = __digits_last - __digits_first;
#endif

  size_t __length       = __value_length;

  __length += __sign.size();
  if (__frac_digits != 0)
    ++__length;

  bool __generate_curr = (__str.flags() & ios_base::showbase) !=0;
  if (__generate_curr)
    __length += __curr_sym.size();

  money_base::pattern __format =
    __intl ? (__is_negative ? __punct_intl.neg_format()
                            : __punct_intl.pos_format())
           : (__is_negative ? __punct.neg_format()
                            : __punct.pos_format());
  {
    unsigned short __lo = ((unsigned short*)&__format)[0];
    unsigned short __hi = ((unsigned short*)&__format)[1];
    if ((char)__lo == (char)money_base::space) ++__length;
    if ((char)(__lo >> 8) == (char)money_base::space) ++__length;
    if ((char)__hi == (char)money_base::space) ++__length;
    if ((char)(__hi >> 8) == (char)money_base::space) ++__length;
  }

  size_t __fill_amt = __length < __width ? __width - __length : 0;

  ios_base::fmtflags __fill_pos = __str.flags() & ios_base::adjustfield;

  if (__fill_amt != 0 &&
      !(__fill_pos & (ios_base::left | ios_base::internal)))
    __s = __money_fill_n(__s, __fill_amt, __fill);

  for (int __i = 0; __i < 4; ++__i) {
    char __ffield = __format.field[__i];
    if (__ffield == money_base::none) {
      if (__fill_amt != 0 && __fill_pos == ios_base::internal)
        __s = __money_fill_n(__s, __fill_amt, __fill);
    }
    else if (__ffield == money_base::space) {
      *__s++ = __space;
      if (__fill_amt != 0 && __fill_pos == ios_base::internal)
        __s = __money_fill_n(__s, __fill_amt, __fill);
    }
    else if (__ffield == money_base::symbol) {
      if (__generate_curr)
        __s = __money_copy_symbol(static_cast<const string_type&>(__curr_sym).begin(), static_cast<const string_type&>(__curr_sym).end(), __s);
    }
    else if (__ffield == money_base::sign) {
      if (__sign.size() != 0)
        *__s++ = __sign[0];
    }
    else if (__ffield == money_base::value) {
      if (__frac_digits == 0)
        __s = __money_copy_external(__digits_first, __digits_last, __s);
      else {
        if ((int)__value_length <= __frac_digits) {
          __money_write_point(__s,__point);
          __s = __money_copy_external(__digits_first, __digits_last, __s);
          __s =  __money_fill_n(__s, __frac_digits - __value_length, __zero);
        }
        else {
          __s = __money_copy_external(__digits_first, __digits_last - __frac_digits, __s);
          if (__frac_digits != 0) {
            __money_write_point(__s,__point);
            __s = __money_copy_external(__digits_last - __frac_digits, __digits_last, __s);
          }
        }
      }
    }
  } 

  if (__sign.size() > 1) {
    const wchar_t* __cp = __sign.begin() + 1;
    __s = __money_copy_tail(__cp, __sign.end(), __s);
  }
  if (!(__fill_pos & (ios_base::right | ios_base::internal)))
    __s = __money_fill_n(__s, __fill_amt, __fill);

  return __s;
}

struct bfmeWideMoneyPutEmitter : money_put<wchar_t, BfmeWidePutIterator>
{
	static void emit(const bfmeWideMoneyPutEmitter *p, BfmeWidePutIterator a, bool b, ios_base &s,
		wchar_t f, const basic_string<wchar_t> &d);
};
#pragma inline_depth(0)

// ?emit@bfmeWideMoneyPutEmitter@_STL@@SAXPBU12@V?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@2@_NAAVios_base@2@GABV?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@2@@Z absent-from-retail
void bfmeWideMoneyPutEmitter::emit(const bfmeWideMoneyPutEmitter *p, BfmeWidePutIterator a, bool b, ios_base &s,
	wchar_t f, const basic_string<wchar_t> &d)
{
	p->money_put<wchar_t, BfmeWidePutIterator>::do_put(a, b, s, f, d);
}
#pragma inline_depth()

}
