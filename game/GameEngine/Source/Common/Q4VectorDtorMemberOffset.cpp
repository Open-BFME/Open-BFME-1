// cl: /EHsc
// stlport
//
// Seven 150-byte STLport vector<T> destructors whose element holds ONE
// subobject needing destruction, at a fixed offset, destroyed non-virtually:
//
//     for (p = _M_start; p != _M_finish; p += <SIZE>)
//         lea ecx,[p+<OFFSET>] / call 0x00887940
//     then the same two-arm _M_deallocate as the sibling families
//
// WHAT THE BYTES SHOW.  The element's destructor is INLINED -- there is no
// call to an element destructor, only a `lea` to a subobject and a direct call
// -- so the element is an aggregate whose only non-trivial part is that one
// member.  The call is direct, not through a vtable, so the member's
// destructor is not virtual.  Every one of the seven calls the SAME callee,
// 0x00887940, StringBase<char>::releaseBuffer, which retail exports.
//
// TWO FIELDS VARY: the element size and the subobject's offset within it.
// (0xc, 0x10) twice, (4, 8) four times, (4, 0x10) once -- offset 4 appears
// under two different element sizes and size 0x10 under two different offsets,
// so the two really are independent and neither stands in for the other.
//
// ELEMENT IDENTITY IS NOT RECOVERED.  `m_lead` and `m_trail` place the
// string at the observed offset; 0x00887940 is the release its destructor makes.
// The enclosing element's identity is not claimed.

// Only the destructor is instantiated, and _Destroy names the owned member
// itself: otherwise this file also emits element destructor and __copy_trivial
// copies that are not the retail bodies of those names.

#include <vector>

#include "../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

#define Q4_STRING_ELEM( T, MEMBERS ) \
	struct T { MEMBERS }; \
	_STLP_BEGIN_NAMESPACE \
	_STLP_TEMPLATE_NULL inline void _Destroy<T >( T *p ) { p->m_owned.~AsciiString(); } \
	_STLP_END_NAMESPACE \
	template _STL::vector<T, _STL::allocator<T > >::~vector();

Q4_STRING_ELEM( Gen000FF7D0, char m_lead[ 0xc ]; AsciiString m_owned; )
Q4_STRING_ELEM( Gen00294280, char m_lead[ 0x4 ]; AsciiString m_owned; )
Q4_STRING_ELEM( Gen00369970, char m_lead[ 0x4 ]; AsciiString m_owned; char m_trail[ 0x8 ]; )
Q4_STRING_ELEM( Gen00380820, char m_lead[ 0x4 ]; AsciiString m_owned; )
Q4_STRING_ELEM( Gen004766B0, char m_lead[ 0xc ]; AsciiString m_owned; )
Q4_STRING_ELEM( Gen00574BC0, char m_lead[ 0x4 ]; AsciiString m_owned; )
Q4_STRING_ELEM( Gen00770440, char m_lead[ 0x4 ]; AsciiString m_owned; )
