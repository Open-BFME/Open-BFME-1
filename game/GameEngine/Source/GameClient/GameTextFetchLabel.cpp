// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
#include <string.h>
#include "ascii_string.h"
#include "unicode_string.h"

typedef bool Bool;
typedef int Int;
typedef char Char;
typedef wchar_t WideChar;

#define MAX_UITEXT_LENGTH (10*1024)

inline UnicodeString::UnicodeString()
{
	m_text = 0;
}

inline UnicodeString::UnicodeString( const wchar_t *str )
{
	((StringBase<unsigned short> *)this)->StringBase<unsigned short>::StringBase( (const unsigned short *)str );
}

inline UnicodeString::UnicodeString( const UnicodeString &that )
{
	((StringBase<unsigned short> *)this)->StringBase<unsigned short>::StringBase( *(const StringBase<unsigned short> *)&that );
}

inline UnicodeString &UnicodeString::operator=( const UnicodeString &that )
{
	((StringBase<unsigned short> *)this)->set( *(const StringBase<unsigned short> *)&that );
	return *this;
}

__forceinline UnicodeString::~UnicodeString()
{
	((StringBase<unsigned short> *)this)->releaseBuffer();
}

inline AsciiString &AsciiString::operator=( const char *str )
{
	((StringBase<char> *)this)->set( str, str ? strlen( str ) : 0 );
	return *this;
}

// Retail compares the missing-string text in line: lengths and data of the
// argument first, then a 16-bit element loop and the length difference.
static __forceinline int compareChars( const wchar_t *a, const wchar_t *b, int n )
{
	for( ; n > 0; ++a, ++b, --n )
	{
		if( *a != *b )
			return *a - *b;
	}
	return 0;
}
static __forceinline int compareText( const UnicodeString &text, const UnicodeString &that )
{
	int thatLen = reinterpret_cast<const StringBase<unsigned short> &>(that).getLength();
	const wchar_t *thatData = that.str();
	int thisLen = reinterpret_cast<const StringBase<unsigned short> &>(text).getLength();
	const wchar_t *thisData = text.str();
	int d = compareChars( thisData, thatData, thisLen < thatLen ? thisLen : thatLen );
	if( d != 0 )
		return d;
	return thisLen - thatLen;
}

struct StringInfo
{
	AsciiString label;
	UnicodeString text;
};

struct GameTextStringLookUp
{
	AsciiString *label;
	StringInfo *info;
};

struct GameTextStringCompare
{
};

namespace _STL
{
	template <class T1, class T2>
	struct pair
	{
		T1 first;
		T2 second;
		pair() {}
		pair( const T1 &a, const T2 &b ) : first( a ), second( b ) {}
	};
}

// STLport's lower_bound, upper_bound and __equal_range over the lookup table
// (0x004371E0, 0x00437260 and 0x00437B30, matched in GameTextStringLookUpBounds.cpp
// and Rva00437B30StlEqualRange.cpp). They are templates in retail, so the
// compiler saw their bodies here and knew that &label does not escape.
extern "C" __declspec(dllimport) int __cdecl _strcmpi( const char *left, const char *right );

inline __declspec(noinline) GameTextStringLookUp *__cdecl GameTextLowerBound004371E0(
	GameTextStringLookUp *first, GameTextStringLookUp *last,
	const char *const &value, GameTextStringCompare comp, int *distance)
{
	int length = last - first;
	while (length > 0)
	{
		const char *needle = value;
		int half = length >> 1;
		GameTextStringLookUp *middle = first + half;
		if (_strcmpi(middle->label->str(), needle) < 0)
		{
			first = middle + 1;
			length -= half + 1;
		}
		else
		{
			length = half;
		}
	}
	return first;
}

inline __declspec(noinline) GameTextStringLookUp *__cdecl GameTextUpperBound00437260(
	GameTextStringLookUp *first, GameTextStringLookUp *last,
	const char *const &value, GameTextStringCompare comp, int *distance)
{
	int length = last - first;
	while (length > 0)
	{
		const char *needle = value;
		int half = length >> 1;
		GameTextStringLookUp *middle = first + half;
		if (_strcmpi(needle, middle->label->str()) < 0)
		{
			length = half;
		}
		else
		{
			first = middle + 1;
			length -= half + 1;
		}
	}
	return first;
}

inline __declspec(noinline)
_STL::pair<GameTextStringLookUp *, GameTextStringLookUp *> Rva00437B30EqualRange(
	GameTextStringLookUp *first, GameTextStringLookUp *last,
	const char *const &value, GameTextStringCompare comp, int *distance)
{
	int length = last - first;
	if (length > 0)
	{
		for (;;)
		{
			const char *key = value;
			int half = length >> 1;
			GameTextStringLookUp *middle = first + half;
			if (_strcmpi(middle->label->str(), key) < 0)
			{
				first = middle + 1;
				length = length - half - 1;
			}
			else
			{
				const char *secondKey = value;
				if (_strcmpi(secondKey, middle->label->str()) < 0)
				{
					length = half;
				}
				else
				{
					GameTextStringLookUp *left =
						GameTextLowerBound004371E0(
							first, middle, value, comp, 0);
					GameTextStringLookUp *right =
						GameTextUpperBound00437260(
							middle + 1, first + length, value, comp, 0);
					return _STL::pair<GameTextStringLookUp *, GameTextStringLookUp *>(
						left, right);
				}
			}
			if (length <= 0)
				break;
		}
	}
	return _STL::pair<GameTextStringLookUp *, GameTextStringLookUp *>(
		first, first);
}

template <class Iter, class T, class Compare>
inline _STL::pair<Iter, Iter> equalRange( Iter first, Iter last, const T &value, Compare comp )
{
	return Rva00437B30EqualRange( first, last, value, comp, (int *)0 );
}

struct NoString
{
	NoString *next;
	UnicodeString text;
};

class GameTextManager
{
public:
	virtual UnicodeString fetch( const Char *label, Bool *exists = NULL );

private:
	Int m_subsystemBase;
	Int m_textCount;							// +0x08
	Char m_buffer[ MAX_UITEXT_LENGTH ];
	WideChar m_tbuffer[ MAX_UITEXT_LENGTH ];
	StringInfo *m_stringInfo;					// +0x780C
	GameTextStringLookUp *m_stringLUT;					// +0x7810
	Bool m_initialized;
	NoString *m_noStringList;					// +0x7818
	Int m_useStringFile;
	Int m_language;
	UnicodeString m_failed;						// +0x7824
	StringInfo *m_mapStringInfo;
	GameTextStringLookUp *m_mapStringLUT;				// +0x782C
	Int m_mapTextCount;							// +0x7830
};

typedef _STL::pair<GameTextStringLookUp *, GameTextStringLookUp *> LookUpRange;

// ?fetch@GameTextManager@@UAE?AVUnicodeString@@PBDPA_N@Z, retail 0x00437F60.
UnicodeString GameTextManager::fetch( const Char *label, Bool *exists )
{
	if( m_stringInfo == NULL )
	{
		if( exists )
			*exists = false;
		return m_failed;
	}

	AsciiString lb;
	lb = label;
	LookUpRange range = equalRange( m_stringLUT, m_stringLUT + m_textCount, label, GameTextStringCompare() );
	if( range.first == range.second )
	{
		if( m_mapStringLUT != NULL && m_mapTextCount != 0 )
			range = equalRange( m_mapStringLUT, m_mapStringLUT + m_mapTextCount, label, GameTextStringCompare() );
		if( range.first == range.second )
		{
			if( exists )
				*exists = false;

			UnicodeString missingString;
			missingString.format( UnicodeString( L"MISSING: '%hs'" ), label );

			NoString *noString = m_noStringList;
			while( noString )
			{
				if( compareText( noString->text, missingString ) == 0 )
					return missingString;
				noString = noString->next;
			}

			noString = new NoString;
			noString->text = missingString;
			noString->next = m_noStringList;
			m_noStringList = noString;
			return noString->text;
		}
	}

	if( exists )
		*exists = true;
	return range.first->info->text;
}
