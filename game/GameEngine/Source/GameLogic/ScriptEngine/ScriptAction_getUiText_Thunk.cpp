// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/scriptenginevtable /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// readable body of ?getUiStrings@Template@@QBEHQAVAsciiString@@@Z: game/GameEngine/Source/GameLogic/ScriptEngine/Scripts.cpp
// readable body of ?getUiText@ScriptAction@@QAE?AVAsciiString@@XZ: game/GameEngine/Source/GameLogic/ScriptEngine/Scripts.cpp

#include <string.h>
#include "../../../../Libraries/Source/string/StringBase.h"

// BFME's script UI strings use the WWLib StringBase<char> ABI: a string is a
// single data pointer, with an eight-byte header, and the set/concat calls take
// an explicit character count.  Keep this view local to the thunk so the
// shared reference headers remain untouched.
#define ASCIISTRING_H
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h
class AsciiString
{
public:
	static AsciiString TheEmptyString;

	AsciiString() : m_text(0) {}
	AsciiString(const AsciiString &that)
	{
		((StringBase<char> *)this)->StringBase<char>::StringBase(
			*(const StringBase<char> *)&that);
	}
	AsciiString(const char *text)
	{
		((StringBase<char> *)this)->StringBase<char>::StringBase(text);
	}
	~AsciiString()
	{
		((StringBase<char> *)this)->releaseBuffer();
	}

	AsciiString &operator=(const AsciiString &that)
	{
		((StringBase<char> *)this)->set(*(const StringBase<char> *)&that);
		return *this;
	}
	AsciiString &operator=(const char *text)
	{
		((StringBase<char> *)this)->set(text, text ? (int)strlen(text) : 0);
		return *this;
	}

	const char *str() const
	{
		return m_text ? (const char *)(m_text + 8) : "";
	}
	int getLength_LocalView() const
	{
		return m_text ? *(const unsigned short *)(m_text + 4) : 0;
	}
	int compareNoCase(const AsciiString &that) const
	{
		return ((const StringBase<char> *)this)->compareNoCase(
			*(const StringBase<char> *)&that);
	}
	void concat_LocalView(const AsciiString &that)
	{
		((StringBase<char> *)this)->concat(that.str(), that.getLength_LocalView());
	}

private:
	char *m_text;
};

static bool operator==(const AsciiString &left, const AsciiString &right)
{
	return strcmp(left.str(), right.str()) == 0;
}

// The ScriptEngine header includes the game-memory placement-new shim.  Keep
// the CRT's duplicate inline overloads suppressed in this TU.
#define __PLACEMENT_NEW_INLINE
#define __PLACEMENT_VEC_NEW_INLINE
#include "GameLogic/ScriptEngine.h"

// The definitions precede ScriptAction::getUiText just as they do in the
// original Scripts.cpp translation unit.  This keeps the template copy loop
// and ScriptEngine lookup inline at this call site.
Int Template::getUiStrings(AsciiString strings[MAX_PARMS]) const
{
	Int i;
	for (i = 0; i < m_numUiStrings; i++) {
		strings[i] = m_uiStrings[i];
	}
	return m_numUiStrings;
}

// ?getUiText@ScriptAction@@QAE?AVAsciiString@@XZ
AsciiString ScriptAction::getUiText(void)
{
	AsciiString uiText;
	AsciiString strings[MAX_PARMS];
	// ScriptAction::getUiStrings (its own body is in Scripts.cpp), expanded.
	const ActionTemplate *pTemplate = TheScriptEngine->getActionTemplate(m_actionType);
	Int numStrings = pTemplate->getUiStrings(strings);
	Int i;

	if (m_hasWarnings) {
		uiText = "[???]";
	}

	for (i = 0; i < MAX_PARMS; i++) {
		if (i < numStrings) {
			uiText.concat_LocalView(strings[i]);
		}
		if (i < m_numParms) {
			uiText.concat_LocalView(m_parms[i]->getUiText());
		}
	}

	return uiText;
}
