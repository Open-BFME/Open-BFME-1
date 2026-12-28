// cl: /O2 /MD /EHsc

class BfmeElemCU
{
public:
    BfmeElemCU();
    ~BfmeElemCU();
    void *m_value;
};
class Rva008947A0Elem : public BfmeElemCU
{
public:
    Rva008947A0Elem();
    ~Rva008947A0Elem();
};
class Rva00893030Manager { public: void rva00892F00(BfmeElemCU *, int); };
extern Rva00893030Manager *g_rva00893030Manager;
extern int g_bfme1017I;
// Retail 0x013377D8: use the existing data owner; retain the local pointee view.
extern struct BfmePickWorld1284 *g_bfmeHolderBU;
extern int g_rva00891FA0Ready;
extern int g_rva00891FA0Value;
extern unsigned char g_rva0133780C;
extern "C" int __identifier("?Rva008AE770TheStack@@3URva008AE770Stack@@A");
#define g_stack01338748 __identifier("?Rva008AE770TheStack@@3URva008AE770Stack@@A")
class BfmeTracker4310 { public: void rva00896710(); };
extern "C" BfmeTracker4310 *__identifier("?g_bfmeTracker4310@@3PAVRva00896AF0Tracker@@A");
#define g_bfmeTracker4310 __identifier("?g_bfmeTracker4310@@3PAVRva00896AF0Tracker@@A")
struct Rva00899560Pool;
// Retail 0x01337810 is ?g_rva01337810GcRoots@@3PAURva00899560Pool@@A (data_rows.csv,
// Apt/Apt.cpp); g_rva8CD130IdleHook was only a pin.
extern Rva00899560Pool *g_rva01337810GcRoots;
#define g_rva8CD130IdleHook g_rva01337810GcRoots
void Rva00894380();
extern void d_00891fa0();
extern "C" void __cdecl __identifier("?rva00896710@BfmeTracker4310@@QAEXXZ")();
extern void d_008a30c0();
extern "C" void __identifier("?rva00897470@@YAX_N@Z")() throw(...);
class Gen_008C6BC0 { public: void bfmeReset(); };
class Rva008A1940Queue { public: void flush(); };
class BfmeSlotDispatcher1281 { public: void bfmeFlushSlots1289(); };
class BfmeFilterWalk1236 { public: void bfmeFilterWalk1236(); };
class Rva008A15F0Owner { public: void tickIntervalTimers(int elapsed); };
class Rva00896710Call { public: void method(); };
class Rva008A30C0Call { public: void method(); };
typedef void (Rva00896710Call::*TrackerCall)();
typedef void (Rva008A30C0Call::*IdleCall)();
template<class T> T memberCall(void (*p)()) { union {void (*plain)(); T member;} call; call.plain = p; return call.member; }
struct Rva00892A70Interval { char pad[0x24]; unsigned interval; };
struct Rva00892A70State { char pad[0xc]; Rva00892A70Interval *movie; char pad10[0x20]; unsigned remainder; };
struct Rva00894660Value
{
    void *vptr;
    union { unsigned flags; struct { unsigned kind:6; unsigned rest:26; }; };
    bool isUndefined() const { return ((flags >> 15) & 1) == 0; }
    char pad08[0x48];
    Rva00892A70State *state;
};
struct Rva00894660Node { char pad[0x58]; Rva00894660Value *value; };
struct Rva00894660Root { char pad[0x122c]; Rva00894660Node **nodes; char pad1230[8]; int count; };
__forceinline Rva00894660Value *currentRva00894660Value() { return (*((Rva00894660Root *)reinterpret_cast<char *>(g_bfmeHolderBU))->nodes)->value; }
__forceinline bool isTickAnimation(Rva00894660Value *value) { return value->kind == 0x12 && !value->isUndefined(); }
// ?Rva00892A70@@YAHI@Z
// Open BFME 2: Code/Libraries/Source/Apt/Apt.cpp.
static int Rva00892A70(unsigned elapsed)
{
    int advanced = 0;
    if (!isTickAnimation(currentRva00894660Value())) return advanced;
    Rva00892A70State *state = currentRva00894660Value()->state;
    elapsed += state->remainder;
    unsigned interval = state->movie->interval;
    while (elapsed >= interval)
    {
        ((Rva008A15F0Owner *)reinterpret_cast<char *>(g_bfmeHolderBU))->tickIntervalTimers(interval);
        ((BfmeFilterWalk1236 *)&((Rva00894660Root *)reinterpret_cast<char *>(g_bfmeHolderBU))->nodes)->bfmeFilterWalk1236();
        ((Rva008A1940Queue *)reinterpret_cast<char *>(g_bfmeHolderBU))->flush();
        ((BfmeSlotDispatcher1281 *)reinterpret_cast<char *>(g_bfmeHolderBU))->bfmeFlushSlots1289();
        g_bfmeTracker4310->rva00896710();
        elapsed -= interval;
        g_rva00891FA0Value += interval;
        advanced = 1;
        if (!isTickAnimation(currentRva00894660Value())) return advanced;
        if (g_rva00891FA0Ready) break;
    }
    if (isTickAnimation(currentRva00894660Value())) currentRva00894660Value()->state->remainder = elapsed;
    return advanced;
}

// ?bfmeRva00894660@@YAXI@Z
// Open BFME 2: Code/Libraries/Source/Apt/Apt.cpp.
void bfmeRva00894660(unsigned elapsed)
{
    Rva008947A0Elem entries[96];
    g_rva00893030Manager->rva00892F00(entries, 96);
    if (g_bfme1017I) Rva00894380();
    else
    {
        Rva00894660Value *value = currentRva00894660Value();
        if (value && isTickAnimation(value))
        {
            if (Rva00892A70(elapsed)) d_00891fa0();
        }
        else
        {
            g_bfmeTracker4310->rva00896710();
            ((Rva00894660Root *)reinterpret_cast<char *>(g_bfmeHolderBU))->count = 0;
        }
    }
    ((Gen_008C6BC0 *)&g_stack01338748)->bfmeReset();
    (((Rva008A30C0Call *)g_rva8CD130IdleHook)->*memberCall<IdleCall>(d_008a30c0))();
    if (g_rva0133780C)
    {
        ((void (__cdecl *)(bool))__identifier("?rva00897470@@YAX_N@Z"))(false);
        g_rva0133780C = 0;
    }
}

// Playback of a saved input file, frame by frame.  From here on only
// Rva00894380 uses these views.
#include <string.h>

extern "C" int __cdecl sprintf(char *, const char *, ...);

struct StringBlock00894380 { unsigned short refs, length, capacity, flags; char text[1]; };
struct StringPool00894380 { void *unused; void (__cdecl *free)(void *); };
struct BfmeStringPool3AF0;
extern "C" BfmeStringPool3AF0 *__identifier("?g_rva01337A30AllocPair@@3PAUBfmeStringPool3AF0@@A");
#define g_bfmeStringPool1284 __identifier("?g_rva01337A30AllocPair@@3PAUBfmeStringPool3AF0@@A")

class BfmeStrVKI
{
public:
    BfmeStrVKI(const char *text) { bfmeSetVKI(text); }
    void bfmeSetVKI(const char *);
    ~BfmeStrVKI()
    {
        StringBlock00894380 *block = m_block;
        if (--block->refs == 0)
            ((StringPool00894380 *)g_bfmeStringPool1284)->free(block);
    }
    StringBlock00894380 *m_block;
};

// One checkpoint: a name and its state.  States 4 and 2 are settled.
struct Item00894380
{
    StringBlock00894380 *m_name;
    int m_state;
};

// Open BFME 2's checked iterators; retail compiles the checks out.
class PlaybackIterator
{
public:
    Item00894380 *m_cur, *m_first, *m_last;

    PlaybackIterator(Item00894380 *cur, Item00894380 *first, Item00894380 *last)
        : m_cur(cur), m_first(first), m_last(last) {}
    PlaybackIterator &operator++() { ++m_cur; return *this; }
    Item00894380 &operator*() { return *m_cur; }
    bool operator!=(const PlaybackIterator &other) { return m_cur != other.m_cur; }
};

class PlaybackRange
{
    Item00894380 *m_first, *m_last;

public:
    PlaybackRange(Item00894380 *first, Item00894380 *last) : m_first(first), m_last(last) {}
    PlaybackIterator begin() { return PlaybackIterator(m_first, m_first, m_last); }
    PlaybackIterator end() { return PlaybackIterator(m_last, m_first, m_last); }
};

class List00894380
{
public:
    int m_count;
    int m_capacity;
    Item00894380 *m_items;

    void rva008941A0(const BfmeStrVKI &name);
    PlaybackIterator begin() { return PlaybackRange(m_items, m_items + m_count).begin(); }
    PlaybackIterator end() { return PlaybackRange(m_items, m_items + m_count).end(); }

    bool allSettled()
    {
        for (PlaybackIterator it = begin(); it != end(); ++it)
            if ((*it).m_state != 4 && (*it).m_state != 2)
                return false;
        return true;
    }

    // The same test over plain pointers.  Retail colours the two copies
    // differently: here the end is a fresh value of each round.
    Item00894380 *endPointer() const
    {
        Item00894380 *first = m_items, *last = m_items + m_count;
        return last;
    }
    bool allSettledByPointer()
    {
        Item00894380 *item = begin().m_cur;
        for (Item00894380 *last; last = endPointer(), item != last; ++item)
            if (item->m_state != 4 && item->m_state != 2)
                return false;
        return true;
    }
};

extern void d_008941a0();
typedef void (List00894380::*ListCall00894380)(const BfmeStrVKI &);
inline void List00894380::rva008941A0(const BfmeStrVKI &name)
{
    (this->*memberCall<ListCall00894380>(d_008941a0))(name);
}

class BfmeJ1017 { public: void bfmeInsert(unsigned word); };

struct Record00894380 { int value; int kind; };

extern void (__cdecl *g_bfmeSlot06VB)(void);
extern void (__cdecl *g_bfmeSlot05VB)(void);
static __forceinline void Rva00891FA0SendText(const char *text)
{
    ((void (__cdecl *)(const char *))g_bfmeSlot06VB)(text);
}
static __forceinline void Rva00891FA0SendRecord(Record00894380 *record, int size)
{
    ((void (__cdecl *)(Record00894380 *, int))g_bfmeSlot05VB)(record, size);
}

// The playback state at 0x013377DC.
struct SavedInputPlayback
{
    char *m_inputs;
    char *m_cursor;
    int m_size;
    int m_unknown0C;
    unsigned m_tick;
    List00894380 *m_checkpoints;
};
#define thePlayback (*(SavedInputPlayback *)&g_bfme1017I)

// ?Rva00894380@@YAXXZ
// Open BFME 2: Code/Libraries/Source/Apt/Apt.cpp, Rva006CEC90Tick.
void Rva00894380()
{
    unsigned target = thePlayback.m_tick + 1;
    while (thePlayback.m_inputs)
    {
        if (thePlayback.m_tick == target)
            break;

        if (thePlayback.m_checkpoints->allSettled())
        {
            while (true)
            {
                unsigned tick = *(unsigned *)thePlayback.m_cursor;
                if (tick > thePlayback.m_tick)
                    break;
                thePlayback.m_cursor += 4;
                switch (*(unsigned char *)thePlayback.m_cursor & 3)
                {
                case 0:
                case 1:
                {
                    unsigned word = *(unsigned *)thePlayback.m_cursor;
                    thePlayback.m_cursor += 4;
                    ((BfmeJ1017 *)g_bfmeHolderBU)->bfmeInsert(word);
                    break;
                }
                case 2:
                {
                    ++thePlayback.m_cursor;
                    const char *name = thePlayback.m_cursor;
                    thePlayback.m_cursor += strlen(name) + 1;
                    thePlayback.m_checkpoints->rva008941A0(BfmeStrVKI(name));
                    break;
                }
                case 3:
                    ++thePlayback.m_cursor;
                    if (!g_rva00891FA0Ready)
                    {
                        char buffer[16];
                        sprintf(buffer, "%06d", thePlayback.m_tick);
                        Rva00891FA0SendText(buffer);
                    }
                    break;
                }
            }
        }

        if (thePlayback.m_cursor - thePlayback.m_inputs >= thePlayback.m_size)
        {
            thePlayback.m_inputs = 0;
            thePlayback.m_cursor = 0;
            if (g_rva00891FA0Ready)
                g_rva00891FA0Ready = 0;
            return;
        }

        Rva00894660Value *value;
        if (thePlayback.m_checkpoints->allSettledByPointer()
            && (value = currentRva00894660Value()) != 0 && isTickAnimation(value))
        {
            if (Rva00892A70(1) && g_rva00891FA0Ready)
            {
                char buffer[16];
                Record00894380 record;
                sprintf(buffer, "%06d", g_rva00891FA0Value);
                Rva00891FA0SendText(buffer);
                record.value = g_rva00891FA0Value;
                record.kind = 3;
                Rva00891FA0SendRecord(&record, 5);
            }
            ++thePlayback.m_tick;
        }
        else
        {
            (((Rva00896710Call *)g_bfmeTracker4310)->*memberCall<TrackerCall>(__identifier("?rva00896710@BfmeTracker4310@@QAEXXZ")))();
            break;
        }
    }
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?d_008941a0@@YAXXZ=?find008941A0@Rva00894120Vector@@QAEXPAX@Z")

// Byte dumps still call this body by its retired dump name.
#pragma comment(linker, "/alternatename:?d_00892a70@@YAXXZ=?Rva00892A70@@YAHI@Z")
