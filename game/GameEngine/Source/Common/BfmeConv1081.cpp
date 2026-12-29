// Open-BFME5 conversions.

struct ExperienceTracker
{
	char m_bfmePad[0x24];
	char m_bfme24;
};

class BfmeE1081
{
public:
	char m_bfmePad[0x38];
	char m_cachedPos;
	char m_bfmePad1[0x1d7];
	ExperienceTracker *m_experienceTracker;
};

class BfmeP1081
{
public:
	virtual void bfmeSlot1081_0(void);
	virtual void bfmeSlot1081_1(void);
	virtual void bfmeSlot1081_2(void);
	virtual void bfmeSlot1081_3(void);
	virtual void bfmeSlot1081_4(void);
	virtual void bfmeSlot1081_5(void);
	virtual void bfmeSlot1081_6(void);
	virtual void bfmeSlot1081_7(void);
	virtual void bfmeSlot1081_8(void);
	virtual void bfmeSlot1081_9(void);
	virtual void bfmeSlot1081_10(void);
	virtual void bfmeSlot1081_11(void);
	virtual void bfmeSlot1081_12(void);
	virtual void bfmeSlot1081_13(void);
	virtual void bfmeSlot1081_14(void);
	virtual void bfmeSlot1081_15(void);
	virtual void bfmeSlot1081_16(void);
	virtual void bfmeSlot1081_17(void);
	virtual void bfmeSlot1081_18(void);
	virtual void bfmeSlot1081_19(void);
	virtual void bfmeSlot1081_20(void);
	virtual void bfmeSlot1081_21(void);
	virtual void bfmeSlot1081_22(void);
	virtual void bfmeSlot1081_23(void);
	virtual void bfmeSlot1081_24(void);
	virtual void bfmeSlot1081_25(void);
	virtual BfmeE1081 * bfmeSlot1081_26(int a);
};

// Retail's ScriptEngine global at 0x012F076C, spelled canonically so this TU
// links against game/GameEngine/Source/GameLogic/ScriptEngine/ScriptEngine.cpp's
// definition; the slot reads go through this TU's own view of the object.
class ScriptEngine;
extern ScriptEngine *TheScriptEngine;

static inline BfmeP1081 *bfmeViewP1081(void)
{
	return (BfmeP1081 *)TheScriptEngine;
}

class AsciiString;
class ExperienceLevel;
class BfmeInfoBW;
class BfmeAgentBW;

class ExperienceLevelSystem
{
public:
	ExperienceLevel *findLevel(const AsciiString &name);
	void bfmeAwardBW(BfmeInfoBW *info, BfmeAgentBW *agent, void *c, char d);
};

// Retail 0x012f0888: use the existing data owner; retain the local pointee view.
extern class ExperienceLevelSystem *TheExperienceLevelSystem;

void __stdcall bfmeGo1081A(int a, int b)
{
	BfmeE1081 *e = bfmeViewP1081()->bfmeSlot1081_26(a);
	ExperienceLevel *f;

	if (!e)
		return;
	f = TheExperienceLevelSystem->findLevel(*(const AsciiString *)b);
	if (!f)
		return;
	TheExperienceLevelSystem->bfmeAwardBW((BfmeInfoBW *)f, (BfmeAgentBW *)e, 0, 1);
	e->m_experienceTracker->m_bfme24 = 0;
}

class BfmeD1081
{
public:
	char bfmeDo1081(BfmeE1081 *a, char *b, char *c, int d);
};

struct AI
{
	char m_bfmePad[0xc];
	BfmeD1081 *m_pathfinder;
};

extern "C" AI *__identifier("?TheAI@@3PAVAI@@A");
#define g_bfmeQ1081 __identifier("?TheAI@@3PAVAI@@A")

char __stdcall bfmeGo1081B(int a, int b)
{
	BfmeE1081 *e = bfmeViewP1081()->bfmeSlot1081_26(a);
	BfmeE1081 *f;

	if (!e)
		return 0;
	f = bfmeViewP1081()->bfmeSlot1081_26(b);
	if (!f)
		return 0;
	{
		BfmeD1081 *d = g_bfmeQ1081->m_pathfinder;

		return d->bfmeDo1081(e, &e->m_cachedPos, &f->m_cachedPos, 0);
	}
}
