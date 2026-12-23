// cl: /O2 /Ob2 /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
//
// Retail 0x00597A30: refreshes the twelve spell-book buttons of the palantir
// from the local player's command set.  The receiver is the record built by
// the constructor at 0x00597790; Rva00597FC0Client::update calls it.
#include "ascii_string.h"

typedef int (__cdecl *BigObfHook)(void *, void *, __int64);

struct BigObfSlot
{
    BigObfHook m_hook, m_alt;
    char m_pad[0x80];
    void *m_a, *m_b;
};

extern BigObfSlot g_Slot012BC6C8;

enum { OBFUSCATED_TRUE = 0x944ADA98 };

struct BigObfSelectorRecord
{
    unsigned m_key[5], m_seed[5];
};

extern BigObfSelectorRecord g_ObfRecord012B829C;
extern BigObfSelectorRecord g_ObfRecord012B82C4;

// The two state constructors belong to BigObfHookWrappers.cpp.  Their bodies are
// visible here because retail keeps the compared constant out of the clearing
// loop, which the compiler only does when it can see that nothing writes it.

class Obf00590A70
{
public:
    __declspec(noinline) Obf00590A70(int *, int *);
    unsigned m_bits[8];
};

// The selector reads the stack register; the rest is C++.
inline Obf00590A70::Obf00590A70(int *a, int *b)
{
    unsigned selector = 0;
    __asm { mov selector, esp }
    unsigned index = selector & 3;
    unsigned key = g_ObfRecord012B829C.m_key[index];
    m_bits[0] = g_ObfRecord012B829C.m_seed[index];
    m_bits[1] = 0x04A85801;
    m_bits[2] = 0x04A85805;
    m_bits[3] = 0x5C881090;
    m_bits[4] = *a;
    m_bits[5] = *b;
    m_bits[1] ^= key * key;
    m_bits[2] ^= m_bits[1] * key;
    m_bits[3] ^= m_bits[2] * key;
    m_bits[4] ^= m_bits[3] * key;
    m_bits[5] ^= m_bits[4] * key;
    m_bits[6] ^= m_bits[5] * key;
    m_bits[7] ^= m_bits[6] * key;
}

class Obf00590B50
{
public:
    __declspec(noinline) Obf00590B50(int *, int *);
    unsigned m_bits[8];
};

// The selector reads the frame register; the rest is C++.
inline Obf00590B50::Obf00590B50(int *a, int *b)
{
    unsigned selector = 0;
    __asm { mov selector, ebp }
    unsigned index = selector & 3;
    unsigned key = g_ObfRecord012B82C4.m_key[index];
    m_bits[0] = g_ObfRecord012B82C4.m_seed[index];
    m_bits[1] = 0x04A85801;
    m_bits[2] = 0x04A85805;
    m_bits[3] = 0x04A85801;
    m_bits[4] = *a;
    m_bits[5] = *b;
    m_bits[1] ^= key * key;
    m_bits[2] ^= m_bits[1] * key;
    m_bits[3] ^= m_bits[2] * key;
    m_bits[4] ^= m_bits[3] * key;
    m_bits[5] ^= m_bits[4] * key;
    m_bits[6] ^= m_bits[5] * key;
    m_bits[7] ^= m_bits[6] * key;
}


int __cdecl Gen0058C6C0(int, int);
int __cdecl Gen0058C7F0(int, int);

int __cdecl Rva00592FE0(int, int);
int __cdecl Rva00593060(int, int);
int __cdecl Rva005930E0(int, int);

struct Rva00597A30HookArguments
{
    void *pa, *pb;
    __forceinline Rva00597A30HookArguments(void *a, void *b) : pa(a), pb(b) {}
};

// The hook wrappers of BigObfHookWrappers.cpp, expanded in the clearing loop.
static __forceinline int stateDiffers00592FE0(int a, int b)
{
    BigObfHook hook = g_Slot012BC6C8.m_hook;
    if (hook)
        goto hot;
    if (g_Slot012BC6C8.m_alt)
    {
    hot:
        Rva00597A30HookArguments args(g_Slot012BC6C8.m_a, g_Slot012BC6C8.m_b);
        Obf00590A70 o(&a, &b);
        return hook(args.pa, args.pb, (__int64)(int)&o);
    }
    return Gen0058C6C0(a, b);
}

static __forceinline int encode00593060(int a, int b)
{
    BigObfHook hook = g_Slot012BC6C8.m_hook;
    if (hook)
        goto hot;
    if (g_Slot012BC6C8.m_alt)
    {
    hot:
        Rva00597A30HookArguments args(g_Slot012BC6C8.m_a, g_Slot012BC6C8.m_b);
        Obf00590B50 o(&a, &b);
        return hook(args.pa, args.pb, (__int64)(int)&o);
    }
    return Gen0058C7F0(a, b);
}

class GameWindow;
class Object;

class Gen_0049AFE0
{
public:
    int bfmeCurrent() const;
};

class CommandButton
{
public:
    unsigned char m_pad000[0x18];
    unsigned int m_options;
    unsigned char m_pad01c[0x144 - 0x1C];
    int m_flashCount;

    unsigned int getOptions() const { return m_options; }
    int getFlashCount() const { return m_flashCount; }
    void setFlashCount(int count) { m_flashCount = count; }
};

class CommandSet
{
public:
    const CommandButton *getCommandButton(int i) const;
};

class BfmeRva004A4240CommandAvailabilityView
{
public:
    int call(const CommandButton *command, GameWindow *win, Object *obj,
        float *percent, bool forceDisabledEvaluation) const;
};

class ControlBar
{
public:
    unsigned char m_pad000[0x26C];
    int m_buildUpClockColor;
};
extern ControlBar *TheControlBar;

class Player
{
public:
    bool isPlayerActive() const;
};

class PlayerList
{
public:
    unsigned char m_pad000[0xC];
    Player *m_local;
};
extern PlayerList *ThePlayerList;

class GameClient
{
public:
    virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03();
    virtual void slot04(); virtual void slot05(); virtual void slot06(); virtual void slot07();
    virtual void slot08(); virtual void slot09(); virtual void slot10(); virtual void slot11();
    virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
    virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
    virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
    virtual void slot24(); virtual void slot25();
    virtual unsigned int getFrame();
};
extern GameClient *TheGameClient;

// The name -> value store matched at 0x0046C770.
class BfmeThingBIF
{
public:
    void bfmeGoBIF(void *what, void *out);
};

class WindowManager
{
public:
    void _bfme_removeNamedAptGadget(const AsciiString &name);
};
extern WindowManager *g_rva012F19E8WindowManager;

AsciiString bfmeSpellWindowZU(int slot);
void bfmeGoDZEa(int slot);
void bfmeGoEAAa(int slot, bool flag);
void bfmeGoEACb(int slot, int state);

class Rva0058BB30CommandState
{
public:
    void __fastcall refresh();

    Player *m_player;
    const CommandSet *m_commandSet;
    bool m_enabled[20];
};

// Availability to the state number the palantir movie shows.
static __forceinline int spellButtonState(int availability, const CommandButton *button)
{
    switch (availability)
    {
    case 4:
        return 4;
    case 1:
    case 2:
        return (button->getOptions() & 0x10000000) ? 3 : 5;
    case 0:
    case 3:
    case 5:
    case 6:
        return 1;
    default:
        return 1;
    }
}

static __forceinline bool stateDiffers(const int &mine, const int &theirs)
{
    int b = theirs;
    int a = mine;
    return Rva00592FE0(a, b) == OBFUSCATED_TRUE;
}

struct Rva00597790Record
{
    const CommandButton *m_button;
    int at04;
    int m_state;
    float m_percent;
    int m_color;
    bool m_flash;
};

class Rva00597790
{
    Rva0058BB30CommandState m_commands;
    Rva00597790Record m_records[12];

public:
    void update();
};

// ?update@Rva00597790@@QAEXXZ
void Rva00597790::update()
{
    m_commands.refresh();

    int count = 0;
    if (m_commands.m_commandSet)
    {
        for (int i = 0; i < 20; ++i)
        {
            if (count >= 12)
                break;

            bool wasEnabled = m_commands.m_enabled[i];
            m_commands.m_enabled[i] = false;

            CommandButton *button = const_cast<CommandButton *>(m_commands.m_commandSet->getCommandButton(i));
            if (!button)
                continue;

            float percent;
            int state = ((BfmeRva004A4240CommandAvailabilityView *)TheControlBar)->call(button, 0, 0, &percent, false);
            if (state == 3)
                continue;
            if (state != 4)
                percent = 1.0f;

            bool inactive = false;
            Player *local = ThePlayerList->m_local;
            if (m_commands.m_player != local)
            {
                if (local->isPlayerActive())
                    state = 0;
                else
                    inactive = true;
            }

            state = spellButtonState(state, button);

            if (inactive && state == 5)
                state = 6;

            m_commands.m_enabled[i] = state == 5 || state == 3;

            Rva00597790Record &record = m_records[count];
            if (record.m_button != button)
            {
                AsciiString name = bfmeSpellWindowZU(count);
                if (record.m_button)
                    g_rva012F19E8WindowManager->_bfme_removeNamedAptGadget(name);
                record.m_button = button;
                int image = ((Gen_0049AFE0 *)button)->bfmeCurrent();
                if (image)
                    ((BfmeThingBIF *)g_rva012F19E8WindowManager)->bfmeGoBIF(&name, (void *)image);
            }

            if (stateDiffers(record.m_state, Rva00593060(state, state)))
            {
                int encoded = Rva00593060(state, state);
                record.m_state = encoded;
                bfmeGoEACb(count, Rva005930E0(encoded, encoded));
            }

            record.m_percent = percent;
            record.m_color = TheControlBar ? TheControlBar->m_buildUpClockColor : 0xC0000000;

            if (!wasEnabled && m_commands.m_enabled[i])
                bfmeGoDZEa(count);

            if (button->getFlashCount() > 0 && TheGameClient->getFrame() % 10 == 0)
                button->setFlashCount(button->getFlashCount() - 1);

            bool flash = button->getFlashCount() > 0;
            if (flash != record.m_flash)
            {
                bfmeGoEAAa(count, flash);
                record.m_flash = flash;
            }

            ++count;
        }
    }

    for (; count < 12; ++count)
    {
        Rva00597790Record &record = m_records[count];
        if (record.m_button)
        {
            g_rva012F19E8WindowManager->_bfme_removeNamedAptGadget(bfmeSpellWindowZU(count));
            record.m_button = 0;
        }
        if (stateDiffers00592FE0(record.m_state, OBFUSCATED_TRUE) == OBFUSCATED_TRUE)
        {
            bfmeGoEACb(count, 0);
            record.m_state = encode00593060(0, 0);
        }
        record.m_percent = 1.0f;
        record.m_color = 0;
        record.m_flash = false;
    }
}
