// cl: /EHs-c-
// Eight 31-byte __thiscall const predicates over one packed dword at +4.  Retail
// (the eight differ only in the compared immediate, which runs 0x13, 0x0C, 0x0F,
// 0x11, 0x0A, 0x10, 0x15 and 0x16; for 0x10 MSVC masks with `and cl,0x3F`
// instead of `and ecx,0x3F`, the same as it does for the other power-of-two
// type checks in ValuePredicates008C4940.cpp):
//
//     mov eax,[ecx+4]
//     mov ecx,eax ; and ecx,0x3F ; cmp cl,<K> ; jne fail
//     shr eax,0xF ; not al ; test al,1 ; jne fail
//     mov eax,1 ; ret
//   fail:
//     xor eax,eax ; ret
//
// WHAT THE BYTES SHOW.  ecx is the base and no argument slot is read, so these
// are const member functions of no arguments; 1 or 0 in a full dword makes the
// return type the four-byte Bool.  0x3F masked and compared as a BYTE is a
// six-bit field at bit 0; bit 15 is tested separately.  Returning 1 needs bit 15
// SET -- `not al` inverts it before the test, so the `jne` fires when it is
// clear.
//
// THE `not` IS IN THE SOURCE AND IT IS BYTE-WIDE.  Every natural spelling of
// "bit 15 is set" folds away: `( bits & 0x8000 ) != 0`, `( bits >> 15 ) & 1`,
// `!!( ( bits >> 15 ) & 1 )` and a one-bit bitfield ALL compile to
// `test ah,ah / jns` in 26 bytes, five short.  Only a byte-wide complement --
// `!( (UnsignedByte)~( bits >> 15 ) & 1 )` -- emits `not al / test al,1`, and
// `F6 D0` rather than `F7 D0` says the complement is on a byte, not a dword.
// So the source tests the NEGATION of a byte-typed flag, which is what an
// inline "is not ..." accessor reads like at its call site.
//
// EIGHT ROWS, EIGHT CONSTANTS, ONE LAYOUT.  Nothing in these bytes distinguishes
// the class at 0x008A0F20 from the one at 0x008AD030; they are spelled as one
// class here because the field offset, the mask and the tested bit are all the
// same, not because anything proves it.
//
// IDENTITY IS NOT RECOVERED.  Names come from addresses.  Nothing relocates:
// all 31 bytes of every row are concrete.

typedef int Bool;
#include "../../../GameEngine/Include/Common/ScalarTypes/Int.h"
#include "../../../GameEngine/Include/Common/ScalarTypes/UnsignedInt.h"
#include "../../../GameEngine/Include/Common/ScalarTypes/UnsignedByte.h"

class Rva008A0F20Header
{
public:
	Int m_unreconstructed_00;
	UnsignedInt m_bits04;

	UnsignedByte isBit15Clear(void) const;
	Bool isKind13(void) const;
	Bool isKind0C(void) const;
	Bool isKind0F(void) const;
	Bool isKind11(void) const;
	Bool isKind0A(void) const;
	Bool isKind10(void) const;
	Bool isKind15(void) const;
	Bool isKind16(void) const;
	Bool isKind12(bool allowClear) const;
	Bool isKind0E(bool allowClear) const;
	Bool isKind0D(bool allowClear) const;
	Bool isKind0CTo13(bool allowClear) const;
	Bool isKind0DOr12(bool allowClear) const;
};

#define RVA_KIND_PREDICATE_AS( LINKAGE, NAME, KIND )                      \
	LINKAGE Bool Rva008A0F20Header::NAME(void) const                      \
	{                                                                     \
		return ( m_bits04 & 0x3f ) == KIND                                \
				&& !( (UnsignedByte)~( m_bits04 >> 15 ) & 1 );            \
	}

#define RVA_KIND_STRONG
#define RVA_KIND_PREDICATE( NAME, KIND )                                  \
	RVA_KIND_PREDICATE_AS( RVA_KIND_STRONG, NAME, KIND )

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in Rva008A15F0TickIntervalTimers.cpp.
RVA_KIND_PREDICATE_AS( inline __declspec(noinline), isKind13, 0x13 )
RVA_KIND_PREDICATE( isKind0C, 0x0c )
RVA_KIND_PREDICATE( isKind0F, 0x0f )
RVA_KIND_PREDICATE( isKind11, 0x11 )
RVA_KIND_PREDICATE( isKind0A, 0x0a )
RVA_KIND_PREDICATE( isKind10, 0x10 )
RVA_KIND_PREDICATE( isKind15, 0x15 )
RVA_KIND_PREDICATE( isKind16, 0x16 )

// Three more unreferenced 43-byte rows (0x00892790, 0x00899290, 0x008A0EF0)
// take one bool stack argument (ret 4) that, when set, skips the bit-15 test:
// `mov cl,[esp+4] / test cl,cl / jne pass` sits between the kind compare and
// the `not al / test al,1` pair above.
#define RVA_KIND_PREDICATE_ALLOW( NAME, KIND )                            \
	Bool Rva008A0F20Header::NAME(bool allowClear) const                    \
	{                                                                     \
		return ( m_bits04 & 0x3f ) == KIND                                \
				&& ( allowClear || !( (UnsignedByte)~( m_bits04 >> 15 ) & 1 ) ); \
	}

RVA_KIND_PREDICATE_ALLOW( isKind12, 0x12 )
RVA_KIND_PREDICATE_ALLOW( isKind0E, 0x0e )
RVA_KIND_PREDICATE_ALLOW( isKind0D, 0x0d )

// 0x008919F0 (49 B): the same rule over the kind range 0x0C..0x13, compared
// as a signed dword (`cmp eax,0x0c / jl`, `cmp eax,0x13 / jg`).
Bool Rva008A0F20Header::isKind0CTo13(bool allowClear) const
{
	Int kind = m_bits04 & 0x3f;
	return kind >= 0x0c && kind <= 0x13
			&& ( allowClear || !( (UnsignedByte)~( m_bits04 >> 15 ) & 1 ) );
}

// 0x008AD0B0 (67 B): isKind0D and isKind12 above, inlined in that order.
Bool Rva008A0F20Header::isKind0DOr12(bool allowClear) const
{
	return isKind0D( allowClear ) || isKind12( allowClear );
}

// 0x008919E0: unreferenced 11-byte const leaf after int3 padding that returns
// the same byte-wide complement of bit 15 the predicates above test
// (mov eax,[ecx+4] / shr eax,0xF / not al / and al,1 / ret). Address-derived
// name.
UnsignedByte Rva008A0F20Header::isBit15Clear(void) const
{
	// Spelled as byte statements: a single expression widens the mask to
	// `and eax,1`, retail keeps `and al,1`.
	UnsignedByte flag = (UnsignedByte)( m_bits04 >> 15 );
	flag = ~flag;
	flag &= 1;
	return flag;
}

// ?forceRva008A0F20HeaderIsKind13@@YAPAXXZ absent-from-retail
void *forceRva008A0F20HeaderIsKind13()
{
	Bool (Rva008A0F20Header::*function)(void) const = &Rva008A0F20Header::isKind13;
	return *(void **)&function;
}
