// cl: /DNDEBUG /DWIN32 /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport

#include <bitset>
#include <string.h>

#include "../../Include/Common/ScalarTypes.h"


// The table at 0x012A6918 is owned as ?Rva00EA6918ModelConditionNames@@3PAPBDA
// (parseModelConditionFlags.cpp); read it under that name.
extern const char *Rva00EA6918ModelConditionNames[];

// Retail calls StringBase<char>::releaseBuffer (0x00887940) and ::concat (0x00887D60)
// directly; there are no AsciiString copies.
template <class T> class StringBase
{
	friend class AsciiString;

public:
	void concat(const T *text, Int length);

private:
	void releaseBuffer();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h
class AsciiString : private StringBase<char>
{
public:
	using StringBase<char>::releaseBuffer;
	using StringBase<char>::concat;
};

template <size_t NUMBITS>
class BitFlags
{
public:
	void buildDescription( AsciiString *str, Int maxPerLine ) const;

private:
	_STL::bitset<NUMBITS> m_bits;
};

template <size_t NUMBITS>
void BitFlags<NUMBITS>::buildDescription( AsciiString *str, Int maxPerLine ) const
{
	if ( str == 0 )
		return;

	str->releaseBuffer();
	Bool first = true;
	Int count = 0;
	for ( Int i = 0; i < static_cast<Int>( NUMBITS ); ++i )
	{
		if ( !m_bits._Unchecked_test( i ) )
			continue;

		const char *bitName = Rva00EA6918ModelConditionNames[i];
		if ( bitName == 0 )
			continue;

		if ( !first )
			str->concat( ", ", 2 );
		if ( count >= maxPerLine )
		{
			count = 0;
			str->concat( "\n", 1 );
		}
		first = false;
		str->concat( bitName, strlen( bitName ) );
		++count;
	}
}

// ?buildDescription@?$BitFlags@$0BDA@@@QAEXPAVAsciiString@@H@Z
template void BitFlags<304>::buildDescription( AsciiString *, Int ) const;
