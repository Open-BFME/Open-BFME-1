// stlport
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// Retail 0x00435A40 (747 bytes): word-wraps a subtitle's wide text into
// (line, colour) entries.  BFME 2's counterpart is SubTitleWindow::rva00260BBF
// (0x00260BBF there), which gave the shape of the wrap loop.  Caller 0x006EE520 (Rva006EE520SubtitleUpdate.cpp)
// passes the text reference and colour through ILT 0x0001CCCE, which is where
// the address-qualified class and method name come from.  The object is the
// one Rva00435270Layout (0x00435270) drives: its +0x08 vector of 8-byte
// elements, +0x14 fade state, +0x1C timer and +0x28 progress are the fields
// this body resets.  The +0x00 member's slots 1 and 0x3C are BFME's
// DisplayString::setText (by-value UnicodeString) and getSize, as in the
// matched Drawable_drawConstructPercent.cpp model.  The element type keeps the
// address-derived name of its matched _M_insert_overflow (0x004358A0).
#define _STLP_USE_STATIC_LIB 1
#define _STLP_NO_EXCEPTIONS 1

#include <vector>
#include "unicode_string.h"

typedef int Int;
typedef float Real;

inline UnicodeString::UnicodeString() : m_text(0) {}
inline UnicodeString::UnicodeString(const wchar_t *s, int len)
{
	((StringBase<unsigned short> *)this)->StringBase<unsigned short>::StringBase((const unsigned short *)s, len);
}
inline UnicodeString::UnicodeString(const UnicodeString &s)
{
	((StringBase<unsigned short> *)this)->StringBase<unsigned short>::StringBase(*(const StringBase<unsigned short> *)&s);
}
inline UnicodeString::UnicodeString(const UnicodeString &s, int start, int len)
{
	((StringBase<unsigned short> *)this)->StringBase<unsigned short>::StringBase(*(const StringBase<unsigned short> *)&s, start, len);
}
inline UnicodeString::~UnicodeString()
{
	((StringBase<unsigned short> *)this)->StringBase<unsigned short>::~StringBase();
}

class GameFont;

class DisplayString
{
public:
	virtual void slot00();
	virtual void setText( UnicodeString text );
	virtual void slot08();
	virtual void slot0c();
	virtual void slot10();
	virtual void slot14();
	virtual void setFont( GameFont *font );
	virtual void slot1c();
	virtual void slot20();
	virtual void slot24();
	virtual void slot28();
	virtual void slot2c();
	virtual void slot30();
	virtual void slot34();
	virtual void slot38();
	virtual void getSize( Int *width, Int *height );
};

namespace _STL
{
struct Rva004358A0Element
{
	Rva004358A0Element( const UnicodeString &text, unsigned int color ) : m_text( text ), m_color( color ) {}
	Rva004358A0Element( const Rva004358A0Element &other ) : m_text( other.m_text ), m_color( other.m_color ) {}

	UnicodeString m_text;
	unsigned int m_color;
};

// The matched _M_insert_overflow of this element (0x004358A0) reaches the
// element construct at 0x00434E40 under this one-type spelling, so push_back
// uses it here too.
template <class Type>
inline void _Construct( Type *destination, const Type &value )
{
	new( destination ) Type( value );
}
}

enum
{
	SUBTITLE_SPACE = 0x20,
	SUBTITLE_BULLET = 0x95,
	SUBTITLE_NEWLINE = 0x0A
};

typedef _STL::Rva004358A0Element SubtitleLine;

// The scans live in inline helpers: written out in publish they make it too
// large for the compiler to expand the vector push_back calls retail expands.
__forceinline const unsigned short *findLineStart( const unsigned short *text )
{
	while( *text && (*text == SUBTITLE_SPACE || *text == SUBTITLE_BULLET) )
		++text;
	return text;
}

__forceinline void skipSeparators( const unsigned short *&text )
{
	while( *text && (*text == SUBTITLE_SPACE || *text == SUBTITLE_BULLET) )
		++text;
}

__forceinline void skipWord( const unsigned short *&text )
{
	while( *text && *text != SUBTITLE_SPACE && *text != SUBTITLE_BULLET && *text != SUBTITLE_NEWLINE )
		++text;
}

class Rva00435A40Sink
{
public:
	void publish( const StringBase<unsigned short> &text, unsigned int color );

private:
	void restart()
	{
		if( m_state14 == 1 || m_state14 == 4 )
			m_progress28 = 0;
		m_timer1c = m_timerStart18;
		if( m_state14 != 3 )
			m_state14 = 0;
	}

	DisplayString *m_displayString;
	char m_unreconstructed04[ 0x04 ];
	_STL::vector<SubtitleLine> m_lines;
	Int m_state14;
	Int m_timerStart18;
	Int m_timer1c;
	char m_unreconstructed20[ 0x08 ];
	Int m_progress28;
	char m_unreconstructed2C[ 0x30 ];
	Real m_textLeft5C;
	char m_unreconstructed60[ 0x04 ];
	Real m_textRight64;
};

// ?publish@Rva00435A40Sink@@QAEXABV?$StringBase@G@@I@Z
void Rva00435A40Sink::publish( const StringBase<unsigned short> &text, unsigned int color )
{
	Int maxWidth = (Int)(m_textRight64 - m_textLeft5C);
	const UnicodeString &source = *(const UnicodeString *)&text;
	const unsigned short *p = text.str();

	while( *p )
	{
		const unsigned short *lineStart = findLineStart( p );
		p = lineStart;
		const unsigned short *lineEnd = lineStart;
		while( *p )
		{
			skipSeparators( p );
			skipWord( p );
			const unsigned short *wordEnd = p;
			UnicodeString candidate( (const wchar_t *)lineStart, wordEnd - lineStart );
			m_displayString->setText( candidate );
			Int width;
			Int height;
			m_displayString->getSize( &width, &height );
			if( width <= maxWidth )
			{
				lineEnd = p;
				if( *p != 0 && *p != SUBTITLE_NEWLINE )
					continue;
			}

			if( lineEnd == lineStart )
				lineEnd = p;
			{
				UnicodeString line( source, lineStart - text.str(), lineEnd - lineStart );
				SubtitleLine entry( line, color );
				m_lines.push_back( entry );
			}
			if( *p == SUBTITLE_NEWLINE )
				++p;
			if( *lineEnd == SUBTITLE_SPACE || *lineEnd == SUBTITLE_BULLET )
				p = lineEnd;
			break;
		}
	}

	m_lines.push_back( SubtitleLine( UnicodeString(), color ) );

	restart();
}
