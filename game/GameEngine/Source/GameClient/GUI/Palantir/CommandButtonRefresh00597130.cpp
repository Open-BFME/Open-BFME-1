// cl: /DNDEBUG /MD /EHsc
// Retail 0x00597130: 1,085 bytes; per-frame refresh of the hero portrait and the
// six command buttons of the Palantir. Copies image, state, progress, count and
// the auto-ability and flash marks of every button window to the interface when
// they changed. The caller at 0x005976B0 gives the owner class its name.
// The statements follow the BFME 2 donor (GUI/Rva005C33DDWindowNotification.cpp).
#include "../../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

enum NameKeyType { NAMEKEY_INVALID = 0 };
class NameKeyGenerator { public: NameKeyType nameToKey(const char *name); };
extern NameKeyGenerator *TheNameKeyGenerator;

class Image;
class Module;
class Object
{
public:
	bool isLocallyControlled() const;
protected:
	Module *findModule(NameKeyType key) const;
	friend class BfmeThingCDA;
};
class GameLogic { public: Object *findObjectByID(int id); };
extern GameLogic *TheGameLogic;

class Player { public: bool isPlayerActive() const; };
class PlayerList
{
public:
	Player *getLocalPlayer() const { return m_local; }
	char m_pad00[0xc];
	Player *m_local;
};
extern PlayerList *ThePlayerList;

class GameWindow
{
public:
	bool winIsHidden();
	unsigned winGetStatus();
	char m_pad00[0x48];
	const Image *m_image;
};

class ControlBar
{
public:
	char m_pad000[0x100];
	GameWindow *m_commandWindows[6];
};
extern ControlBar *TheControlBar;

class WindowManager {};
extern WindowManager *g_rva012F19E8WindowManager;
class BfmeThingBIF { public: void bfmeGoBIF(void *name, void *image); };
class Rva0046B2A0 { public: void invoke(); };

// The recorded thunk takes its manager in ECX and forwards the string pointer.
static __forceinline void removeNamedImage(WindowManager *manager, const AsciiString &name)
{
	union
	{
		void (Rva0046B2A0::*recorded)();
		void (WindowManager::*member)(const AsciiString *);
	} call;
	call.recorded = &Rva0046B2A0::invoke;
	(manager->*call.member)(&name);
}

static __forceinline void installNamedImage(WindowManager *manager, const AsciiString &name, const Image *image)
{
	((BfmeThingBIF *)manager)->bfmeGoBIF((void *)&name, (void *)image);
}

struct CommandButton00597130
{
	char m_pad000[0x18];
	unsigned m_options;
	char m_pad01C[0x144 - 0x1c];
	int m_flashCount;
	char m_pad148[0x14e - 0x148];
	unsigned char m_available;
};

class Gen_001eda90Arg;
class Gen_001eda90 { public: int bfmeCheck(Gen_001eda90Arg *command); };
class Rva00563DA0 { public: static void go(); };
class Gen_00588A30 { public: void bfmeReset(int index); };
class AptPalantir { public: void rva00594740(Object *object); };
class Rva00594AD0 { public: void method(Object *object); };
class BfmeLayoutVHH;
class BfmeKeyLC;
class BfmeObjEHA;

const Image *__stdcall selectPortrait00596D40(Object *object);
void *GadgetButtonGetData(GameWindow *window);
void Rva004BCCE0(GameWindow *window);
int bfmeGo924B(BfmeKeyLC *window);
int bfmeGo924C(BfmeKeyLC *window);
void *bfmeGoEHAb(BfmeObjEHA *window);
void bfmeGoVHH(char index, BfmeLayoutVHH *name);
void bfmeButtonStateEAF(char index, int state);
void bfmeAutoAbilityOnEAD(char index);
void bfmeAutoAbilityOffEAE(char index);
void bfmeFlashEAA(char index, char on);
void bfmeProductionCountZF(int slot, int count);

// What the recorded callees do here.
#define cdaValue bfmeGo924B
#define cdaStateChanged bfmeButtonStateEAF
#define cdaSetActive bfmeAutoAbilityOnEAD
#define cdaClearActive bfmeAutoAbilityOffEAE
#define cdaSetModuleState bfmeFlashEAA
#define cdaUpdateName bfmeGoVHH
#define cdaRefreshEntry bfmeProductionCountZF

// One of the six slots, 0x20 bytes apart. The offsets count from the owner, not
// from the slot: retail addresses a slot as owner + index * 0x20 + field, and so
// does the matched reset at 0x00588A30.
struct CdaEntry
{
	char m_owner[0x2c];
	GameWindow *m_control;
	CommandButton00597130 *m_module;
	const Image *m_portrait;
	int m_state;
	float m_scale;
	void *m_value;
	int m_name;
	bool m_active;
	bool m_hasValue;
};

class BfmeThingCDA
{
public:
	void refresh00597130();
	__forceinline const Image *selectPortrait(Object *object)
	{
		union
		{
			const Image *(__stdcall *recorded)(Object *);
			const Image *(BfmeThingCDA::*member)(Object *);
		} call;
		call.recorded = selectPortrait00596D40;
		return (this->*call.member)(object);
	}

	CdaEntry &getEntry(int index) { return *(CdaEntry *)((char *)this + index * 0x20); }

	bool m_flag;
	bool m_ready;
	int m_value;
	char m_command[0x14];
	char m_cost[0xc];
	const Image *m_portrait;
	char m_entries[6 * 0x20];
};

void BfmeThingCDA::refresh00597130()
{
	if (m_flag && !m_ready)
	{
		Rva00563DA0::go();
		m_ready = true;
	}
	if (m_ready)
	{
		Object *object = 0;
		if (m_value)
			object = TheGameLogic->findObjectByID(m_value);
		const Image *portrait = selectPortrait(object);
		if (portrait != m_portrait)
		{
			if (portrait)
				installNamedImage(g_rva012F19E8WindowManager, AsciiString("CommandUI/Portrait"), portrait);
			else if (m_portrait)
				removeNamedImage(g_rva012F19E8WindowManager, AsciiString("CommandUI/Portrait"));
			m_portrait = portrait;
		}

		Module *module = 0;
		if (object)
		{
			static NameKeyType key = TheNameKeyGenerator->nameToKey("AutoAbilityBehavior");
			module = object->findModule(key);
		}

		for (int index = 0; index < 6; ++index)
		{
			GameWindow *control = TheControlBar->m_commandWindows[index];
			CdaEntry &entry = getEntry(index);
			if (!control)
			{
				if (entry.m_control)
					((Gen_00588A30 *)this)->bfmeReset(index);
				continue;
			}
			if (!entry.m_control)
			{
				CommandButton00597130 *command = (CommandButton00597130 *)GadgetButtonGetData(control);
				if (!command || !command->m_available)
					continue;
				entry.m_module = command;
				entry.m_control = control;
				cdaRefreshEntry(index, entry.m_name);
			}
			if (!entry.m_module)
				continue;
			GameWindow *window = entry.m_control;
			Rva004BCCE0(window);
			const Image *image = window->m_image;
			CommandButton00597130 *command = entry.m_module;
			if (image != entry.m_portrait)
			{
				AsciiString name;
				cdaUpdateName(index, (BfmeLayoutVHH *)&name);
				if (image)
					installNamedImage(g_rva012F19E8WindowManager, name, image);
				else
					removeNamedImage(g_rva012F19E8WindowManager, name);
				entry.m_portrait = image;
			}

			bool foreign = object && !object->isLocallyControlled() && ThePlayerList->getLocalPlayer()->isPlayerActive();
			float scale = 1.0f;
			void *value = 0;
			int state = 0;
			if (!window->winIsHidden())
			{
				unsigned status = window->winGetStatus();
				if (status & 0x400000)
					state = 4;
				else if (status & 8)
					state = command && (command->m_options & 0x10000000) ? 3 : 5;
				else if (status & 0x40000000)
					state = 6;
				else
					state = (window->winGetStatus() & 0x1000000) ? 2 : 1;
				if (!foreign)
				{
					scale = cdaValue((BfmeKeyLC *)window) * 0.01f;
					value = bfmeGoEHAb((BfmeObjEHA *)window);
				}
			}
			if (state != entry.m_state)
			{
				cdaStateChanged(index, state);
				entry.m_state = state;
			}
			entry.m_scale = scale;
			entry.m_value = value;
			if (!foreign)
			{
				if (command && state && module && (unsigned char)((Gen_001eda90 *)module)->bfmeCheck((Gen_001eda90Arg *)command))
				{
					if (!entry.m_active)
					{
						cdaSetActive(index);
						entry.m_active = true;
					}
				}
				else if (entry.m_active)
				{
					cdaClearActive(index);
					entry.m_active = false;
				}
				bool hasValue = command->m_flashCount > 0;
				if (hasValue != entry.m_hasValue)
				{
					cdaSetModuleState(index, hasValue);
					entry.m_hasValue = hasValue;
				}
				int count = bfmeGo924C((BfmeKeyLC *)window);
				if (count != entry.m_name)
				{
					cdaRefreshEntry(index, count);
					entry.m_name = count;
				}
			}
		}
		((AptPalantir *)m_command)->rva00594740(object);
		if (object)
			((Rva00594AD0 *)m_cost)->method(object);
	}
	else
	{
		for (int index = 0; index < 6; ++index)
		{
			if (getEntry(index).m_active)
			{
				cdaClearActive(index);
				getEntry(index).m_active = false;
			}
		}
	}
}
