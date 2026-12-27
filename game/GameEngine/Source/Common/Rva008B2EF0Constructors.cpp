// cl: /DNDEBUG /MD /EHsc
extern "C" void _WriteBarrier(void);
#pragma intrinsic(_WriteBarrier)

struct Rva00899560Value;
// Retail 0x01337820: the global table pointer both constructors load. It is
// defined as `class Rva008B38F0Global` in game/Libraries/Source/Apt/Rva008921E0.cpp
// (recorded ?g_01337820@@3PAVRva008B38F0Global@@A); declare it the same way
// here so this TU references the recorded name, not a struct-spelled twin.
class Rva008B38F0Global;
extern Rva008B38F0Global *g_01337820;

struct Rva00899560Pool
{
    int m_capacity;
    int m_count;
    Rva00899560Value **m_items;
    inline void addPooled(Rva00899560Value *value);
};

// 0x01337810: the Apt GC-root registry vector pointer, defined in
// game/Libraries/Source/Apt/Apt.cpp. The view type here is this TU's own.
extern Rva00899560Pool *g_rva01337810GcRoots;

struct Rva00899560Value
{
    virtual ~Rva00899560Value();
    unsigned int m_flags;

    __forceinline Rva00899560Value(unsigned int type)
    {
        unsigned int flags = (((m_flags & ~0x3f) | type) & 0xF000803F) | 0x8000;
        m_flags = flags;
        if (type != 0x1c && type != 0xa)
        {
            m_flags = flags | 0x40000000;
            g_rva01337810GcRoots->addPooled(this);
        }
        else
        {
            m_flags = flags & 0xBFFFFFFF;
        }
    }
};

// ?addPooled@Rva00899560Pool@@ absent-from-retail
inline void Rva00899560Pool::addPooled(Rva00899560Value *value)
{
    if (m_count >= m_capacity)
    {
        value->m_flags &= 0xBFFFFFFF;
        return;
    }
    m_items[m_count] = value;
    ++m_count;
}

// 0x0089C860 is the one body of this constructor; its row names it initialize().
#pragma comment(linker, "/alternatename:??0Rva0089C860State@@QAE@H@Z=?initialize@Rva0089C860State@@QAEPAV1@H@Z")
struct Rva0089C860State
{
    Rva0089C860State(int value);
    int m_value;
    int m_first;
    int m_second;
    int m_third;
};

extern "C" void __identifier("?release@Rva00899560Value@@UAEXXZ")() throw(...);
class Rva00899F00Base : public Rva00899560Value
{
public:
    Rva00899F00Base(unsigned int argument0, int argument1);
    virtual ~Rva00899F00Base();
    virtual void rva008991B0()
    {
        union { void (*symbol)(); void (Rva00899F00Base::*member)(); } call;
        call.symbol = &__identifier("?release@Rva00899560Value@@UAEXXZ");
        (this->*call.member)();
    }

private:
    Rva0089C860State m_state;
    unsigned int m_stateBits;
    unsigned int m_bits;
};

Rva00899F00Base::Rva00899F00Base(unsigned int argument0, int argument1)
    : Rva00899560Value(argument0), m_state(argument1)
{
    *(unsigned char *)&m_bits = 0;
    m_bits &= 0xFFFFFCFF;
    m_stateBits = 0;
}

class Rva008B2EF0 : public Rva00899F00Base {
public:
    __declspec(noinline) Rva008B2EF0(unsigned int argument0, unsigned int argument1);
private:
    unsigned int m_value20;
    unsigned int m_value24;
};

class Rva008B38D0 : public Rva008B2EF0 {
public:
    Rva008B38D0(unsigned int argument0);
    Rva008B38D0(const struct Rva008B38F0Input *argument0);
};

Rva008B2EF0::Rva008B2EF0(unsigned int argument0, unsigned int argument1)
    : Rva00899F00Base(argument0, 8), m_value20(argument1), m_value24(0) {}

Rva008B38D0::Rva008B38D0(unsigned int argument0)
    : Rva008B2EF0(0x21, argument0) {}

struct Rva008B38F0Input
{
    unsigned int m_vftable;
    unsigned int m_flags;
    unsigned int *m_value08;
    unsigned char m_padding0c[20];
    void *m_value20;
};

struct Rva008B38F0Nested
{
    unsigned char m_padding00[8];
    unsigned int *m_value08;
};

class Rva008B38F0Global
{
public:
    virtual void *get(unsigned int *argument0);
};

Rva008B38D0::Rva008B38D0(const Rva008B38F0Input *argument0)
    : Rva008B2EF0(0x21, 0)
{
    unsigned int flags = argument0->m_flags;
    unsigned int type = flags & 0x3f;
    void *value;
    if ((type == 1 || type == 0x2a) && ((((unsigned char)~(flags >> 15)) & 1) == 0))
    {
        Rva008B38F0Nested *source = (Rva008B38F0Nested *)argument0;
        if (type != 1)
        {
            source = (Rva008B38F0Nested *)argument0->m_value20;
        }
        _WriteBarrier();
        value = g_01337820->get(source->m_value08 + 2);
    }
    else
    {
        value = g_01337820->get(0);
    }
    if (value)
    {
        *(void **)((char *)this + 0x20) = value;
    }
}
