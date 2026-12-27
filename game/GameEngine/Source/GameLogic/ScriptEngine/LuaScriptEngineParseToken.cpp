// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// LuaScriptEngine::rva002EC770ParseToken, retail RVA 0x002EC770.
// Sibling of LuaScriptEngineParseTokenFile.cpp's rva002EC840ParseTokenFile,
// which calls this body once per XML tag through the
// ?j_0000ed95@@YAXXZ alternate name. `parser` is the same BfmeLexEAN the
// caller constructs; m_bfmeTailEAN (+0x1C) holds the tag name the lexer just
// consumed. The root element must read "SageLuaScriptSection" and
// XmlNameSlotList::rva0035EE70() must report 1;
// then the tag is re-read and dispatched to one of two sibling handlers --
// "Events" through the still-carved body at 0x002EA5D0 (thunk 0x0000668B)
// and "EventList" through the still-carved body at 0x002EC0A0 (thunk
// 0x0003ED33) -- before a final rva0035EE70() == 1 check.

#include "../../../Include/Common/ScalarTypes.h"


extern "C" int strcmp(const char *, const char *);

class XmlNameSlotList
{
public:
	Int rva0035EE70();
};

class BfmeLexEAN
{
public:
	BfmeLexEAN(char *text, char *buffer, Int limit);
	~BfmeLexEAN();

	char *m_bfmePosEAN;
	char *m_bfmeLineEAN;
	char *m_bfmeSourceEAN;
	Int m_bfmeLineNumberEAN;
	Int m_bfmeTagEAN;
	char *m_bfmeBufEAN;
	Int m_bfmeLimitEAN;
	char *m_bfmeTailEAN;
	Int m_bfmeDepthEAN;
	unsigned char m_bfmeSeenEAN;
	Int m_bfmeMarkEAN;
	Int m_bfmeStackEAN[0x61];
};

class __declspec(novtable) LuaScriptEngine
{
public:
	void rva002EC770ParseToken(BfmeLexEAN *parser);
	void ProcessEventsElement(BfmeLexEAN *parser);

private:
	char m_pad00B4[0xB4];
	unsigned char m_keepOpen;
};

// getTailEAN (ILT 0x000262BA) and the EventList handler (ILT 0x0003ED33) are
// reached through their five-byte thunks, called as thiscall members.
extern "C" void __identifier("?m@Gen_0035ef40@@QAEHXZ")() throw(...);
extern "C" void __identifier("?rva002EC0A0ParseTokenEventList@LuaScriptEngine@@QAEXPAVBfmeLexEAN@@@Z")() throw(...);

extern "C" void __identifier("?rva0035EE70@XmlNameSlotList@@QAEHXZ")() throw(...);

typedef char *(BfmeLexEAN::*BfmeGetTailThunk)(void);
typedef void (LuaScriptEngine::*LuaEventListThunk)(BfmeLexEAN *parser);
typedef Int (XmlNameSlotList::*XmlFinishThunk)(void);

union BfmeGetTailCast
{
	void (*raw)(void);
	BfmeGetTailThunk member;
};

union LuaEventListCast
{
	void (*raw)(void);
	LuaEventListThunk member;
};

union XmlFinishCast
{
	void (*raw)(void);
	XmlFinishThunk member;
};

// ?rva002EC770ParseToken@LuaScriptEngine@@QAEXPAVBfmeLexEAN@@@Z
void LuaScriptEngine::rva002EC770ParseToken(BfmeLexEAN *parser)
{
	XmlFinishCast finishCall;
	finishCall.raw = &__identifier("?rva0035EE70@XmlNameSlotList@@QAEHXZ");
	BfmeGetTailCast tailCall;
	tailCall.raw = &__identifier("?m@Gen_0035ef40@@QAEHXZ");
	char *tail = (parser->*tailCall.member)();
	int cmp = strcmp(tail, "SageLuaScriptSection");
	if (cmp != 0)
		return;

	Int status = ((XmlNameSlotList *)parser->*finishCall.member)();
	while (status != 0)
	{
		if (--status != 0)
			return;

		const char *tag = (parser->*tailCall.member)();
		int cmpEvents = strcmp(tag, "Events");
		if (cmpEvents == 0)
		{
			ProcessEventsElement(parser);
		}
		else
		{
			int cmpEventList = strcmp(tag, "EventList");
			if (cmpEventList != 0)
				return;
			LuaEventListCast eventList;
			eventList.raw = &__identifier("?rva002EC0A0ParseTokenEventList@LuaScriptEngine@@QAEXPAVBfmeLexEAN@@@Z");
			(this->*eventList.member)(parser);
		}
		status = ((XmlNameSlotList *)parser->*finishCall.member)();
	}
}
