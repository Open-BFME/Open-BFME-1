// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWDebug /Igame/Libraries/Source/WWVegas/WWSaveLoad
// stlport
// ?Rva00941C60_Method@Render2DSentenceClass@@AAE?AVVector2@@PBGPAH1_N@Z
//
// Retail RVA 0x00941C60, 1999 bytes, ret 0x14 at +0x7CC.
//
// Thai sentence builder. Build_Sentence_Not_Centered (0x00942430) hands it the
// whole text when a character is in the Thai range. The text is turned into
// glyph indices first, with a fallback to the alternate font, and the layout
// then walks the text and the glyphs together.
//
// Identity: that matched caller proves the receiver, the arguments and the
// result; no evidence names the method, so the address stays in the name.
// Structure from Open-BFME-2 Render2DSentenceBuildThaiBFME2.cpp (retail
// 0x00158E90 there), with the locked surface kept in the BFME 1 members.
// Centering_Shift is a separate inline because the call decides when VC7.1
// stores its result.

#include <math.h>
#define _OPERATOR_NEW_DEFINED_
#include <vector>
#include "vector2i.h"
#include "vector2.h"
#include "../WWLib/vector.h"

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const unsigned short *);

namespace _STL
{
template <> void vector<unsigned short>::resize(unsigned int, unsigned short);
}

struct FontCharsClassCharDataStruct
{
	unsigned short Value;
	short Width;
	short ExtraSpacing;
};

class FontCharsClass
{
public:
	const FontCharsClassCharDataStruct *Get_Char_Data(unsigned short character);
	void Blit_Char(unsigned short character, unsigned int *dest, int stride, int x, int y);
	__forceinline int Get_Char_Height() const { return CharHeight; }
	__forceinline int Get_Extra_Overlap() const { return PixelOverlap; }
	__forceinline FontCharsClass *AlternateFont() const { return AlternateUnicodeFont; }
	__forceinline int Get_Left_Adjust(unsigned short ch, Vector2 &cursor)
	{
		const FontCharsClassCharDataStruct *data = Get_Char_Data(ch);
		if (data)
		{
			int adjustment = data->ExtraSpacing;
			if (adjustment < 0)
			{
				cursor.X += (float)adjustment;
				return adjustment;
			}
		}
		return 0;
	}
	__forceinline int Get_Glyph_Advance(unsigned short ch)
	{
		const FontCharsClassCharDataStruct *data = Get_Char_Data(ch);
		return data ? data->ExtraSpacing + data->Width : 0;
	}

private:
	char Fields00[0x08];
	FontCharsClass *AlternateUnicodeFont;
	char Fields0C[0x20];
	int CharHeight;
	char Fields30[0x08];
	int PixelOverlap;
};

// Whole-pixel shift that centers one line of the given width in the text block.
static inline float Centering_Shift(float extent, float width, float left)
{
	return floor((extent - width) * 0.5f - left + 0.5f);
}

class Rva0093C4A0Target
{
public:
	bool Check(const unsigned short *, unsigned short *, int);
};
class Rva00941700Owner
{
public:
	void Rva00941700_Method(FontCharsClass *, const unsigned short *, unsigned short *, bool);
};

class W3DRadarResetSurface
{
public:
	~W3DRadarResetSurface();
	void *m_surface;
};
class SurfaceClass : public W3DRadarResetSurface
{
public:
	void *Lock(int *pitch, bool discard);
};
class Render2DClass;

class Render2DSentenceClass
{
public:
	struct SentenceDataStruct : public W3DRadarResetSurface
	{
		bool operator==(const SentenceDataStruct &) { return false; }
		bool operator!=(const SentenceDataStruct &) { return true; }
		float screen_left;
		float screen_top;
		float screen_right;
		float screen_bottom;
		float uv_left;
		float uv_top;
		float uv_right;
		float uv_bottom;
	};
	virtual void Reset();
	void Rva0093F980_Method(FontCharsClass *);

private:
	Vector2 Rva00941C60_Method(const unsigned short *, int *, int *, bool);
	__forceinline void Rva00941700_Call(FontCharsClass *f, const unsigned short *t, unsigned short *g, bool c)
	{
		reinterpret_cast<Rva00941700Owner *>(this)->Rva00941700_Method(f, t, g, c);
	}

	DynamicVectorClass<SentenceDataStruct> SentenceData;
	char PendingSurfaces[0x18];
	char Renderers[0x18];
	FontCharsClass *Font;
	Vector2 BaseLocation;
	Vector2 Location;
	Vector2 Cursor;
	Vector2i TextureOffset;
	int TextureStartX;
	int CurrTextureSize;
	int TextureSizeHint;
	W3DRadarResetSurface CurSurface;
	bool MonoSpaced;
	float WrapWidth;
	bool Centered;
	char remaining89[0xAD - 0x89];
	bool ParseHotKey;
	bool useHardWordWrap;
	unsigned int *LockedPtr;
	int LockedStride;
};

Vector2 Render2DSentenceClass::Rva00941C60_Method(const unsigned short *text, int *hkX, int *hkY,
                                                  bool justCalcExtents)
{
	float maxX = 0;
	int hotKeyPosX = 0, hotKeyPosY = 0;
	bool calcHotKeyX = false;
	int length = (int)wcslen(text);
	_STL::vector<unsigned short> glyphs;
	glyphs.resize(length + 1, 0);
	unsigned short *glyph = glyphs.begin();
	FontCharsClass *active;
	if (!reinterpret_cast<Rva0093C4A0Target *>(Font)->Check(text, glyph, length) && Font->AlternateFont())
	{
		reinterpret_cast<Rva0093C4A0Target *>(Font->AlternateFont())->Check(text, glyph, length);
		active = Font->AlternateFont();
	}
	else
		active = Font;
	Vector2 extent;
	glyph[length] = 0xFFFF;
	// Ensure we have a surface to start with
	if (!CurSurface.m_surface)
		Rva00941700_Call(active, text, glyph, justCalcExtents);
	TextureOffset.Set(2, 0);
	TextureStartX = 2;
	float char_height = active->Get_Char_Height();
	unsigned short *glyphPtr = glyph;
	// Loop over all the characters in the string
	while (text)
	{
		unsigned short ch = *text++;
		unsigned short glyphCh = *glyphPtr;
		++glyphPtr;
		bool dontBlit = false;
		bool retry;
		float char_spacing;
		do
		{
			retry = false;
			dontBlit = false;
			// Determine how much horizontal space this character requires
			if (ParseHotKey && ch == '&' && *text != 0 && *text > ' ' && *text != '\n' && *text != 0x95)
			{
				hotKeyPosY = (int)Cursor.Y;
				if (calcHotKeyX)
					hotKeyPosX = 0;
				else
					hotKeyPosX = (int)(Cursor.X + TextureOffset.I - TextureStartX);
				ch = *text++;
				glyphCh = *glyphPtr;
				++glyphPtr;
				dontBlit = true;
			}
			char_spacing = (float)active->Get_Glyph_Advance(glyphCh);
			bool encountered_break_char = (ch == ' ' || ch == '\n' || ch == 0x95 || ch == 0);
			bool wordBiggerThenLine =
			    useHardWordWrap && WrapWidth != 0 &&
			    (Cursor.X + TextureOffset.I - TextureStartX + char_spacing) >= WrapWidth;
			// Do we need to record this portion of the sentence to its own chunk?
			if (encountered_break_char || wordBiggerThenLine)
			{
				if (!justCalcExtents)
					Rva0093F980_Method(active);
				// Adjust the positions
				Cursor.X += TextureOffset.I - TextureStartX;
				maxX = max(maxX, Cursor.X);
				TextureStartX = TextureOffset.I;
				// Adjust the output coordinates
				if (ch == ' ' || ch == 0x95)
				{
					// Check to see if we need to wrap on this word-break
					if (WrapWidth > 0)
					{
						// Find the length of the next word
						const unsigned short *word = text;
						const unsigned short *wordGlyph = glyphPtr;
						float word_width = char_spacing;
						while (*word != 0 && *word > ' ' && *word != 0x95)
						{
							if (ParseHotKey && *word == '&')
							{
								++wordGlyph;
								++word;
							}
							word_width += active->Get_Glyph_Advance(*wordGlyph++);
							++word;
						}
						// Should we wrap the next word?
						if (Cursor.X + word_width >= WrapWidth)
						{
							Cursor.X = 0;
							Cursor.Y += char_height;
							calcHotKeyX = true;
							do
							{
								ch = *text++;
								glyphCh = *glyphPtr;
								++glyphPtr;
							} while (ch == ' ' || ch == 0x95);
							retry = true;
						}
					}
					if (ch == 0x95)
					{
						do
						{
							ch = *text++;
							glyphCh = *glyphPtr;
							++glyphPtr;
						} while (ch == 0x95);
						retry = true;
					}
				}
				else if (ch == '\n')
				{
					Cursor.X = 0;
					Cursor.Y += char_height;
					do
					{
						ch = *text++;
						glyphCh = *glyphPtr;
						++glyphPtr;
					} while (ch == ' ');
					retry = true;
				}
				else if (wordBiggerThenLine)
				{
					Cursor.X = 0;
					Cursor.Y += char_height;
				}
			}
		} while (ch && retry);
		if (!ch)
			break;
		// Did the text extend past the edge of the texture?
		if (TextureOffset.I + char_spacing >= CurrTextureSize)
		{
			if (!justCalcExtents)
				Rva0093F980_Method(active);
			Cursor.X += TextureOffset.I - TextureStartX;
			maxX = max(maxX, Cursor.X);
			int adjustment = active->Get_Left_Adjust(glyphCh, Cursor);
			TextureStartX = 2;
			TextureOffset.I = 2 - adjustment;
			TextureOffset.J += char_height;
			// Did the text extent completely off the texture?
			if (TextureOffset.J + char_height >= CurrTextureSize)
			{
				Rva00941700_Call(active, text, glyphPtr, justCalcExtents);
			}
		}
		// Blit the character to the surface
		if (!justCalcExtents)
		{
			if (!LockedPtr)
				LockedPtr = (unsigned int *)((SurfaceClass *)&CurSurface)->Lock(&LockedStride, false);
			if (!dontBlit)
				active->Blit_Char(glyphCh, LockedPtr, LockedStride, TextureOffset.I, TextureOffset.J);
		}
		TextureOffset.I += char_spacing;
	}
	extent.X = maxX + active->Get_Extra_Overlap();
	extent.Y = Cursor.Y + active->Get_Char_Height();
	if (!justCalcExtents && Centered)
	{
		const int count = SentenceData.Count();
		if (count > 0)
		{
			int start = 0;
			float top = SentenceData[0].screen_top;
			float left = SentenceData[0].screen_left;
			float right = SentenceData[0].screen_right;
			for (int i = 1;; ++i)
			{
				if (i >= count || SentenceData[i].screen_top != top)
				{
					float width = (active->Get_Extra_Overlap() * 0.5f + right) - left;
					float shift = Centering_Shift(extent.X, width, left);
					for (int j = start; j < i; ++j)
					{
						SentenceData[j].screen_left = SentenceData[j].screen_left + shift;
						SentenceData[j].screen_right += shift;
					}
					if (i >= count)
						break;
					start = i;
					top = SentenceData[i].screen_top;
					left = SentenceData[i].screen_left;
				}
				right = SentenceData[i].screen_right;
			}
		}
	}

	if (hkX)
	{
		*hkX = hotKeyPosX;
		*hkY = hotKeyPosY;
	}
	return extent;
}
