// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// Body at 0x0048FC90 (898 bytes, __thiscall, RET 8): shows a text for a number
// of seconds. It wraps the text into the owner's lines (0x0048FAC0 adds a word,
// 0x0048F8C0 ends a line), then places the lines below each other and gives
// each one its start time. Reached through ILT 0x000198B2 from the forwarder
// at 0x0043BC10; nothing in retail names it, so the name is address-derived.
// Structure after IngameNoticeDisplay::Start in Open-BFME-2.

#define _STLP_NO_EXCEPTIONS 1
#include <vector>
#include <algorithm>

typedef int Int;
typedef unsigned int UnsignedInt;
typedef unsigned short UnsignedShort;
typedef float Real;
typedef bool Bool;
typedef unsigned short WideChar;

#define NULL 0

// Share of the screen width a line may take. This file's own copy at 0x010F9AA8,
// defined at the end so that the function loads it from memory.
extern const Real g_Va010F9AA8;

// MSVCR71 import (IAT VA 0x01359438); the CRT header's inline wrapper would
// call iswctype instead.
extern "C" __declspec(dllimport) int __cdecl iswspace(WideChar c);

template <typename T> struct StringBaseData
{
	UnsignedShort m_refCount;
	UnsignedShort m_numCharsAllocated;
	UnsignedShort m_length;
	UnsignedShort m_pad06;
	T m_text[1];
};

template <typename T> class StringBase
{
	friend class UnicodeString;

public:
	void concat(const T *text, Int length);

private:
	StringBase(void) : m_data(0) {}
	StringBase(const StringBase<T> &other);
	~StringBase(void) { releaseBuffer(); }

	void releaseBuffer(void);

	StringBaseData<T> *m_data;
};

class UnicodeString : private StringBase<WideChar>
{
public:
	UnicodeString(void) : StringBase<WideChar>() {}
	UnicodeString(const UnicodeString &other) : StringBase<WideChar>(other) {}
	~UnicodeString(void) {}

	Int getLength(void) const { return m_data ? m_data->m_length : 0; }
	WideChar getCharAt(Int index) const { return m_data ? m_data->m_text[index] : 0; }
	void concat(WideChar c) { StringBase<WideChar>::concat(&c, 1); }
	void clear(void) { releaseBuffer(); }
};

class DisplayString
{
public:
	virtual void slot00(void);
	virtual void slot01(void);
	virtual void slot02(void);
	virtual void slot03(void);
	virtual void slot04(void);
	virtual void slot05(void);
	virtual void setFont(void *font); // +0x18
};

// Retail global at VA 0x012F12CC: slot +0x24 hands out a display string and
// +0x28 takes it back.
class Rva0048EC80Manager
{
public:
	virtual void slot00(void);
	virtual void slot01(void);
	virtual void slot02(void);
	virtual void slot03(void);
	virtual void slot04(void);
	virtual void slot05(void);
	virtual void slot06(void);
	virtual void slot07(void);
	virtual void slot08(void);
	virtual DisplayString *newDisplayString(void);         // +0x24
	virtual void freeDisplayString(DisplayString *string); // +0x28
};
extern "C" Rva0048EC80Manager *__identifier("?TheDisplayStringManager@@3PAVDisplayStringManager@@A");
#define Rva0048EC80TheManager __identifier("?TheDisplayStringManager@@3PAVDisplayStringManager@@A")

class Display
{
public:
	virtual void slot00(void);
	virtual void slot01(void);
	virtual void slot02(void);
	virtual void slot03(void);
	virtual void slot04(void);
	virtual void slot05(void);
	virtual void slot06(void);
	virtual void slot07(void);
	virtual void slot08(void);
	virtual void slot09(void);
	virtual void slot10(void);
	virtual UnsignedInt getWidth(void); // +0x2C
};
extern Display *TheDisplay;

class GameClient
{
public:
#define GAME_CLIENT_SLOT(n) virtual void slot##n(void);
	GAME_CLIENT_SLOT(00)
	GAME_CLIENT_SLOT(01) GAME_CLIENT_SLOT(02) GAME_CLIENT_SLOT(03) GAME_CLIENT_SLOT(04) GAME_CLIENT_SLOT(05)
	    GAME_CLIENT_SLOT(06) GAME_CLIENT_SLOT(07) GAME_CLIENT_SLOT(08) GAME_CLIENT_SLOT(09)
	        GAME_CLIENT_SLOT(10) GAME_CLIENT_SLOT(11) GAME_CLIENT_SLOT(12) GAME_CLIENT_SLOT(13)
	            GAME_CLIENT_SLOT(14) GAME_CLIENT_SLOT(15) GAME_CLIENT_SLOT(16) GAME_CLIENT_SLOT(17)
	                GAME_CLIENT_SLOT(18) GAME_CLIENT_SLOT(19) GAME_CLIENT_SLOT(20) GAME_CLIENT_SLOT(21)
	                    GAME_CLIENT_SLOT(22) GAME_CLIENT_SLOT(23) GAME_CLIENT_SLOT(24) GAME_CLIENT_SLOT(25)
#undef GAME_CLIENT_SLOT
	                        virtual Int getFrame(void); // +0x68
};
extern GameClient *TheGameClient;

// Elements of a line, as the matched 0x0048E730 walk sees them; this body
// also writes +0x10/+0x14 and reads +0x0C.
class Rva0048E730Measure
{
public:
	virtual void slot0(void);
	virtual void slot1(void);
	virtual void slot2(void);
	virtual void slot3(void);
	virtual int measure(void); // +0x10
};

// One word of a line: the constructor at 0x0048EC80 fills it.
struct Rva0048E730Element
{
	// Puts the word at a screen position and returns its width.
	Int setPosition(Int x, Int y)
	{
		m_x = x;
		m_y = y;
		return m_width;
	}

	Rva0048E730Measure *m_measure;
	Int m_unused;
	Int m_offset; // +0x08
	Int m_width;  // +0x0C
	Int m_x;      // +0x10
	Int m_y;      // +0x14
};

// Gives each element its start time.
class Rva0048E730Layout
{
public:
	Rva0048E730Layout(int offset) : m_offset(offset) {}
	void operator()(Rva0048E730Element *element)
	{
		element->m_offset = m_offset;
		m_offset += element->m_measure->measure();
	}

	int m_offset;
};

// Matched as its own function in Rva0048E730LayoutRange.cpp; the caller only
// matches when it can see the body, because the compiler then knows that the
// address of the returned value is not kept.
inline __declspec(noinline) Rva0048E730Layout layoutRva0048E730(Rva0048E730Element **first,
                                                                Rva0048E730Element **last,
                                                                Rva0048E730Layout layout)
{
	while (first != last)
	{
		layout(*first);
		++first;
	}
	return layout;
}

// An entry of the owner's list: one finished line, cut into elements.
struct Rva0048F5C0Entry
{
	_STL::vector<Rva0048E730Element *> m_elements;
};

// Lays one line's elements out left to right from x = 20.
class Rva0048FC90Place
{
public:
	Rva0048FC90Place(Int y) : m_x(0x14), m_y(y) {}
	void operator()(Rva0048E730Element *element) { m_x += element->setPosition(m_x, m_y); }

	Int m_x;
	Int m_y;
};

// The stack record the two helpers take.
struct Rva0048FAC0Line
{
	Rva0048FAC0Line(Int maxWidth, Int x, _STL::vector<int> *offsets, DisplayString *displayString)
	    : m_maxWidth(maxWidth), m_x(x), m_offsets(offsets), m_displayString(displayString), m_width(0)
	{
	}

	Int m_maxWidth;                 // +0x00
	Int m_x;                        // +0x04
	_STL::vector<int> *m_offsets;   // +0x08
	DisplayString *m_displayString; // +0x0C
	UnicodeString m_text;           // +0x10
	Int m_width;                    // +0x14
};

struct Rva0048FC90Font
{
	UnsignedInt m_unmodelled00[4];
	Int m_height; // +0x10
};

class Rva0048F5C0Context
{
public:
	virtual void slot00(void);
	virtual void prepare(void); // +0x04

	void setColour(Int colour) { m_colour = colour; }
	Rva0048FC90Font *getFont(void) const { return m_font; }

	Rva0048FC90Font *m_font; // +0x04
	Int m_unmodelled08[4];
	Int m_colour; // +0x18
};

class Rva0048FAC0Owner
{
public:
	virtual void slot00(void);
	virtual void slot01(void);
	virtual void slot02(void);
	virtual void slot03(void);
	virtual void reset(void); // +0x10, body 0x0048FA30

	void rva0048FC90(const UnicodeString &source, Int seconds);
	void flushLine(Rva0048FAC0Line *line);
	void appendWord(Rva0048FAC0Line *line, Int spaces, const UnicodeString &word);

private:
	Int m_unmodelled04;                         // +0x04
	Rva0048F5C0Context *m_context;              // +0x08
	_STL::vector<Rva0048F5C0Entry *> m_entries; // +0x0C
	Int m_startFrame;                           // +0x18
	Int m_endFrame;                             // +0x1C
	Int m_fadeFrame;                            // +0x20
};

void Rva0048FAC0Owner::rva0048FC90(const UnicodeString &source, Int seconds)
{
	reset();
	UnicodeString text(source);
	m_context->prepare();
	Int length = text.getLength();
	if (length == 0)
		return;

	Real center = (Real)(TheDisplay->getWidth() / 2);
	Int maxWidth = (Int)((Real)TheDisplay->getWidth() * g_Va010F9AA8);
	m_startFrame = TheGameClient->getFrame();
	if (seconds)
	{
		m_endFrame = m_startFrame + seconds * 30;
		m_fadeFrame = m_endFrame - 30;
	}
	else
	{
		m_fadeFrame = m_startFrame + 450;
		m_endFrame = 0;
	}
	m_context->setColour(0xFF000000);

	DisplayString *displayString = Rva0048EC80TheManager->newDisplayString();
	if (displayString == NULL)
		return;
	displayString->setFont(m_context->getFont());

	{
		_STL::vector<int> offsets;
		{
			Rva0048FAC0Line line(maxWidth, (Int)center, &offsets, displayString);
			Int spaces = 0;
			UnicodeString word;
			Int index = 0;
			Bool atSpace = true;
			WideChar ch = text.getCharAt(0);
			for (;;)
			{
				if (atSpace)
				{
					if (!iswspace(ch))
					{
						atSpace = false;
						continue;
					}
					if (ch == L' ')
					{
						++spaces;
					}
					else if (ch == L'\n')
					{
						flushLine(&line);
						spaces = 0;
					}
				}
				else
				{
					if (iswspace(ch))
					{
						appendWord(&line, spaces, word);
						spaces = 0;
						word.clear();
						atSpace = true;
						continue;
					}
					word.concat(ch);
				}
				if (++index >= length)
					break;
				ch = text.getCharAt(index);
			}
			if (!atSpace)
				appendWord(&line, spaces, word);
			flushLine(&line);
		}

		Int fontHeight = m_context->getFont()->m_height;
		Int y = 100;
		Int stamp = m_startFrame;
		for (_STL::vector<Rva0048F5C0Entry *>::iterator it = m_entries.begin(); it != m_entries.end(); ++it)
		{
			Int lineY = y;
			y = (Int)((Real)y + (Real)fontHeight * 1.5f);
			_STL::for_each((*it)->m_elements.begin(), (*it)->m_elements.end(), Rva0048FC90Place(lineY));
			layoutRva0048E730((*it)->m_elements.begin(), (*it)->m_elements.end(), Rva0048E730Layout(stamp));
			stamp += 30;
		}

		Rva0048EC80TheManager->freeDisplayString(displayString);
	}
}

extern const Real g_Va010F9AA8 = 0.8333333f;
