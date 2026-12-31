// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// ScriptActions::doDisplayCinematicText, retail RVA 0x002F3BD0 (553 bytes).
//
// The retail body uses the BFME string and virtual layouts rather than the
// Zero Hour declarations: GameText::fetch takes an AsciiString by value,
// Display's cinematic methods are slots 79-81, and FontLibrary::getFont takes
// an AsciiString pointer and a Real point size.  Keep those ABI shims local to
// this recovered body. The font parser preserves the retail pointer traversal.

#include <stdlib.h>
#include <string.h>

#include "../../../Include/Common/ScalarTypes.h"




#include "../../../../Libraries/Source/string/StringBase.h"

#include "../../../../Libraries/Source/WWVegas/WWLib/unicode_string.h"
inline UnicodeString::UnicodeString(const UnicodeString &that) { ((StringBase<unsigned short> *)this)->StringBase<unsigned short>::StringBase(*(const StringBase<unsigned short> *)&that); }
inline UnicodeString::UnicodeString() { m_text = 0; }
inline UnicodeString::~UnicodeString() { ((StringBase<unsigned short> *)this)->releaseBuffer(); }


class AsciiString : private StringBase<char>
{
public:
	static AsciiString TheEmptyString;

	AsciiString() {}
	AsciiString(const AsciiString &other)
		: StringBase<char>(other)
	{
	}
	~AsciiString() {}

	void translate(const UnicodeString &source);
	void concatInline(const char *source)
	{
		((StringBase<char> *)this)->concat(source,
			source ? (Int)strlen(source) : 0);
	}
	void concatInline(const char source)
	{
		((StringBase<char> *)this)->concat(&source, 1);
	}
	const char *str() const
	{
		return m_data ? (const char *)m_data + 8 :
			"";
	}
};

class GameTextInterface
{
public:
	virtual void slot00() = 0;
	virtual void slot01() = 0;
	virtual void slot02() = 0;
	virtual void slot03() = 0;
	virtual void slot04() = 0;
	virtual void slot05() = 0;
	virtual void slot06() = 0;
	virtual void slot07() = 0;
	virtual void slot08() = 0;
	virtual UnicodeString fetch(AsciiString label, Bool *exists = 0) = 0;
};

class GameFont;

class FontLibrary
{
public:
	GameFont *getFont(AsciiString *name, Real pointSize, Bool bold);
};

class GlobalLanguageData
{
public:
	Int adjustFontSize(Int pointSize);
};

class BFMERetailDisplayVTable
{
public:
	virtual void slot00() = 0;
	virtual void slot01() = 0;
	virtual void slot02() = 0;
	virtual void slot03() = 0;
	virtual void slot04() = 0;
	virtual void slot05() = 0;
	virtual void slot06() = 0;
	virtual void slot07() = 0;
	virtual void slot08() = 0;
	virtual void slot09() = 0;
	virtual void slot10() = 0;
	virtual void slot11() = 0;
	virtual void slot12() = 0;
	virtual void slot13() = 0;
	virtual void slot14() = 0;
	virtual void slot15() = 0;
	virtual void slot16() = 0;
	virtual void slot17() = 0;
	virtual void slot18() = 0;
	virtual void slot19() = 0;
	virtual void slot20() = 0;
	virtual void slot21() = 0;
	virtual void slot22() = 0;
	virtual void slot23() = 0;
	virtual void slot24() = 0;
	virtual void slot25() = 0;
	virtual void slot26() = 0;
	virtual void slot27() = 0;
	virtual void slot28() = 0;
	virtual void slot29() = 0;
	virtual void slot30() = 0;
	virtual void slot31() = 0;
	virtual void slot32() = 0;
	virtual void slot33() = 0;
	virtual void slot34() = 0;
	virtual void slot35() = 0;
	virtual void slot36() = 0;
	virtual void slot37() = 0;
	virtual void slot38() = 0;
	virtual void slot39() = 0;
	virtual void slot40() = 0;
	virtual void slot41() = 0;
	virtual void slot42() = 0;
	virtual void slot43() = 0;
	virtual void slot44() = 0;
	virtual void slot45() = 0;
	virtual void slot46() = 0;
	virtual void slot47() = 0;
	virtual void slot48() = 0;
	virtual void slot49() = 0;
	virtual void slot50() = 0;
	virtual void slot51() = 0;
	virtual void slot52() = 0;
	virtual void slot53() = 0;
	virtual void slot54() = 0;
	virtual void slot55() = 0;
	virtual void slot56() = 0;
	virtual void slot57() = 0;
	virtual void slot58() = 0;
	virtual void slot59() = 0;
	virtual void slot60() = 0;
	virtual void slot61() = 0;
	virtual void slot62() = 0;
	virtual void slot63() = 0;
	virtual void slot64() = 0;
	virtual void slot65() = 0;
	virtual void slot66() = 0;
	virtual void slot67() = 0;
	virtual void slot68() = 0;
	virtual void slot69() = 0;
	virtual void slot70() = 0;
	virtual void slot71() = 0;
	virtual void slot72() = 0;
	virtual void slot73() = 0;
	virtual void slot74() = 0;
	virtual void slot75() = 0;
	virtual void slot76() = 0;
	virtual void slot77() = 0;
	virtual void slot78() = 0;
	virtual void setCinematicText(AsciiString string) = 0;
	virtual void setCinematicFont(GameFont *font) = 0;
	virtual void setCinematicTextFrames(Int frames) = 0;
};

extern GameTextInterface *TheGameText;
extern FontLibrary *TheFontLibrary;
class GlobalLanguage;
extern GlobalLanguage *TheGlobalLanguageData;
// Retail 0x012F1270 is EA's `Display *TheDisplay`, defined once in
// game/GameEngine/Source/GameClient/Display.cpp.  The cinematic slots are
// observed through the local vtable view, so the cast happens at each use.
class Display;
extern Display *TheDisplay;

class ScriptActions
{
protected:
	void doDisplayCinematicText(const AsciiString &displayText,
		const AsciiString &fontType, Int timeInSeconds);
};

void ScriptActions::doDisplayCinematicText(const AsciiString &displayText,
	const AsciiString &fontType, Int timeInSeconds)
{
	UnicodeString uStr = TheGameText->fetch(displayText);
	AsciiString aStr;
	aStr.translate(uStr);
	((BFMERetailDisplayVTable *)TheDisplay)->setCinematicText(aStr);

	AsciiString fontName = AsciiString::TheEmptyString;
	char buf[256];
	char *c;
	strcpy(buf, fontType.str());
	for (c = buf; c != '\0'; *c++)
	{
		if (*c != ' ' && *c++ != '-')
			fontName.concatInline(c);
		else
			break;
	}
	while (*c != ':')
		*c++;
	*c++;

	AsciiString fontSize = AsciiString::TheEmptyString;
	for (; *c != '\0'; *c++)
	{
		if (*c != '\0' && *c != ' ')
			fontSize.concatInline(*c);
		else
			break;
	}
	Int size = atoi(fontSize.str());

	Bool bold = false;
	if (((const StringBase<char> *)&fontType)->endsWith("[Bold]", 6))
		bold = true;

	GameFont *font = TheFontLibrary->getFont(&fontName,
		(Real)reinterpret_cast<GlobalLanguageData *>(TheGlobalLanguageData)->adjustFontSize(size), bold);
	((BFMERetailDisplayVTable *)TheDisplay)->setCinematicFont(font);

	Int frames = 5 * timeInSeconds;
	((BFMERetailDisplayVTable *)TheDisplay)->setCinematicTextFrames(frames);
}

// 0x0000ABC3 (ILT, body 0x004772D0): the row spells the class and the bold flag differently.
#pragma comment(linker, "/alternatename:?getFont@FontLibrary@@QAEPAVGameFont@@PAVAsciiString@@M_N@Z=?getFont@FontLibraryBFMERetail@@QAEPAVGameFont@@PAVAsciiString@@ME@Z")
