// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/stringbaseunicode /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWLib
// stlport

typedef unsigned short WideChar;
#include "../../Include/Common/ScalarTypes.h"


#include "../../../Libraries/Source/string/StringBase.h"

extern "C" __declspec(dllimport) WideChar *__cdecl wcsrchr(
	const WideChar *text, WideChar c );

class UnicodeString : private StringBase<WideChar>
{
public:
	UnicodeString() : StringBase<WideChar>() {}
	UnicodeString( const WideChar *text ) : StringBase<WideChar>( text ) {}
	UnicodeString( const UnicodeString &other )
		: StringBase<WideChar>( other ) {}
	~UnicodeString() throw() {}

	Int getLengthLocal() const
	{
		return m_data ? m_data->length : 0;
	}

	WideChar getCharAtLocal( Int index ) const
	{
		return m_data ? m_data->data[index] : 0;
	}

	void concatLocal( WideChar c )
	{
		StringBase<WideChar>::concat( &c, 1 );
	}

	void set( const UnicodeString &other )
	{
		StringBase<WideChar>::set( other );
	}
};

class LanguageFilter
{
protected:
	void unHaxor( UnicodeString &word );
};

WideChar ignoredChars[] = L"-_*'\"";

// ?unHaxor@LanguageFilter@@IAEXAAVUnicodeString@@@Z
void LanguageFilter::unHaxor( UnicodeString &word )
{
	Int len = word.getLengthLocal();
	UnicodeString newWord( L"" );
	for( Int i = 0; i < len; ++i )
	{
		WideChar c = word.getCharAtLocal( i );
		if( ( c == L'p' ) || ( c == L'P' ) )
		{
			if( ( ( i + 1 ) < len ) &&
				( ( word.getCharAtLocal( i + 1 ) == L'h' ) ||
				  ( word.getCharAtLocal( i + 1 ) == L'H' ) ) )
			{
				newWord.concatLocal( L'f' );
				++i;
			}
			else
			{
				newWord.concatLocal( c );
			}
		}
		else if( c == L'1' )
			newWord.concatLocal( L'l' );
		else if( c == L'3' )
			newWord.concatLocal( L'e' );
		else if( c == L'4' )
			newWord.concatLocal( L'a' );
		else if( c == L'5' )
			newWord.concatLocal( L's' );
		else if( c == L'6' )
			newWord.concatLocal( L'b' );
		else if( c == L'7' )
			newWord.concatLocal( L't' );
		else if( c == L'0' )
			newWord.concatLocal( L'o' );
		else if( c == L'@' )
			newWord.concatLocal( L'a' );
		else if( c == L'$' )
			newWord.concatLocal( L's' );
		else if( c == L'+' )
			newWord.concatLocal( L't' );
		else if( wcsrchr( ignoredChars, c ) == 0 )
			newWord.concatLocal( c );
	}
	word.set( newWord );
}
