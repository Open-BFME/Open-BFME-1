// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/scriptenginevtable /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// Script::getUiText, retail RVA 0x00357860, 570 bytes.
// The old 564-byte dump omitted add esp,18h / ret 4; retail then has CC padding.
// BFME StringBase ABI and the condition-template slot of ScriptEngine.

#include <string.h>
#include "../../../../Libraries/Source/string/StringBase.h"

// BFME's script UI strings use the WWLib StringBase<char> ABI: a string is a
// single data pointer, with an eight-byte header, and the set/concat calls take
// an explicit character count.  Keep this view local to the thunk so the
// shared reference headers remain untouched.
#define ASCIISTRING_H
// This unit's AsciiString view emits an inline getLength that differs from
// the retail copies; rename it so only retail-equal copies carry the
// name in the link. The calls in this file are unchanged.
#define getLength getLength_LocalView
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
	int getLength() const
	{
		return m_text ? *(const unsigned short *)(m_text + 4) : 0;
	}
	int compareNoCase(const AsciiString &that) const
	{
		return ((const StringBase<char> *)this)->compareNoCase(
			*(const StringBase<char> *)&that);
	}
	void concatInline(const AsciiString &that)
	{
		((StringBase<char> *)this)->concat(that.str(), that.getLength());
	}

	void concatInline(const char *text)
	{
		((StringBase<char> *)this)->concat(text, text ? (int)strlen(text) : 0);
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
#define Script ZHScriptReference
#include "GameLogic/ScriptEngine.h"
#undef Script

// BFME stores its three clause heads eight bytes earlier than the ZH layout.
// These offsets are read directly by the retail getUiText body.
class Script {
    char prior_fields[0x1c];
    OrCondition *m_condition;
    ScriptAction *m_action;
    ScriptAction *m_actionFalse;
public:
    AsciiString getUiText();
};

AsciiString Script::getUiText(void)
{
	AsciiString uiText("*** IF ***\r\n");
	OrCondition *pOr = m_condition;
	Int count=0;

	while (pOr) {
		Condition *pCond = pOr->getFirstAndCondition();
		if (count>0) uiText.concatInline("  *** OR ***\r\n");
		count = 0;
		while (pCond) {
			if (count>0) {
				uiText.concatInline("    *AND* ");
			} else {
				uiText.concatInline("    ");
			}
			uiText.concatInline(pCond->getUiText());
			uiText.concatInline("\r\n");
			pCond = pCond->getNext();
			count++;
		}
		pOr = pOr->getNextOrCondition();
	}
	uiText.concatInline("*** THEN ***\r\n");
	ScriptAction *pAction = m_action;
	while (pAction) {
		uiText.concatInline("  ");
		uiText.concatInline(pAction->getUiText());
		uiText.concatInline("\r\n");
		pAction = pAction->getNext();
	}
	pAction = m_actionFalse;
	if (pAction) {
		uiText.concatInline("*** ELSE ***\r\n");
		while (pAction) {
			uiText.concatInline("  ");
			uiText.concatInline(pAction->getUiText());
			uiText.concatInline("\r\n");
			pAction = pAction->getNext();
		}
	}
	return uiText;
}
