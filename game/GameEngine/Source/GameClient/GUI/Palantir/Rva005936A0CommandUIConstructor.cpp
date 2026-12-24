// ??0BfmeThingCDA@@QAE@XZ
// Retail 0x005936A0 (584 bytes): the constructor of the palantir command panel
// that ILT 0x00047B6D refreshes.  It binds the portrait background to
// BfmeHostDN::bfmeNotifyDN, then gives each of the six button slots a click
// callback under "Palantir/" and a timer callback that borrows two fields of
// the slot's record.  The three wrapper classes are named by the vtables this
// body stores (0x0110BC7C, 0x0110BC88 and 0x0110BC94).
// cl: /O2 /Ob2 /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
#include "ascii_string.h"

class __single_inheritance BfmeThingCDA;

class __single_inheritance BfmeHostDN { public: void bfmeNotifyDN(void *); };
typedef void (BfmeHostDN::*Rva005936A0MethodPtr)(void *);
struct Rva005936A0MethodBinding
{
    BfmeThingCDA *p;
    Rva005936A0MethodPtr m;
    Rva005936A0MethodBinding(Rva005936A0MethodPtr b, BfmeThingCDA *a) : p(a), m(b) {}
};

struct Rva005936A0IndexBinding
{
    BfmeThingCDA *p;
    int m;
    Rva005936A0IndexBinding(BfmeThingCDA *a, int i) : p(a), m(i) {}
};

struct Rva005936A0TimerBinding
{
    float *first;
    int *second;
    Rva005936A0TimerBinding(float &p, int &q) : first(&p), second(&q) {}
};

class FunctorWrapperHead
{
public:
    virtual ~FunctorWrapperHead();
    int m_refCount;
    FunctorWrapperHead() : m_refCount(0) {}
};

struct Rva0046C000Mapped
{
    FunctorWrapperHead *m_ptr;
    ~Rva0046C000Mapped();
};

class Rva0050F8B0FunctorHolder
{
    FunctorWrapperHead *value;

public:
    ~Rva0050F8B0FunctorHolder()
    {
        reinterpret_cast<Rva0046C000Mapped *>(&value)->~Rva0046C000Mapped();
    }
    Rva0050F8B0FunctorHolder(Rva005936A0MethodBinding);
    Rva0050F8B0FunctorHolder(Rva005936A0IndexBinding);
    Rva0050F8B0FunctorHolder(Rva005936A0TimerBinding);
    Rva0050F8B0FunctorHolder(const Rva0050F8B0FunctorHolder &other)
    {
        value = other.value;
        if (value)
            ++value->m_refCount;
    }
    Rva0050F8B0FunctorHolder(FunctorWrapperHead *p)
    {
        value = p;
        if (p)
            ++p->m_refCount;
    }
};

class Rva0058CF10FunctorSingleWrapper : public FunctorWrapperHead
{
    Rva005936A0MethodBinding m_binding;

public:
    Rva0058CF10FunctorSingleWrapper(const Rva005936A0MethodBinding &binding) : m_binding(binding) {}
    virtual ~Rva0058CF10FunctorSingleWrapper();
    virtual void invoke(void *);
};

class Rva0058CF50FunctorSingleWrapper : public FunctorWrapperHead
{
    Rva005936A0IndexBinding m_binding;

public:
    Rva0058CF50FunctorSingleWrapper(const Rva005936A0IndexBinding &binding) : m_binding(binding) {}
    virtual ~Rva0058CF50FunctorSingleWrapper();
    virtual void invoke(void *);
};

typedef Rva0058CF50FunctorSingleWrapper Rva0110BC88Callback;

struct Rva0058CFB0Pair
{
    int first, second;
};

class Rva0058CF80FunctorSingleWrapper : public FunctorWrapperHead
{
    Rva005936A0TimerBinding m_binding;

public:
    Rva0058CF80FunctorSingleWrapper(const Rva005936A0TimerBinding &binding) : m_binding(binding) {}
    virtual ~Rva0058CF80FunctorSingleWrapper();
    virtual Rva0058CFB0Pair invoke(const void *) const;
};

typedef Rva0058CF80FunctorSingleWrapper Rva0110BC94Callback;

__forceinline Rva0050F8B0FunctorHolder::Rva0050F8B0FunctorHolder(Rva005936A0MethodBinding binding)
{
    FunctorWrapperHead *p = new Rva0058CF10FunctorSingleWrapper(binding);
    value = p;
    if (p)
        ++p->m_refCount;
}

__forceinline Rva0050F8B0FunctorHolder::Rva0050F8B0FunctorHolder(Rva005936A0IndexBinding binding)
{
    FunctorWrapperHead *p = new Rva0110BC88Callback(binding);
    value = p;
    if (p)
        ++p->m_refCount;
}

__forceinline Rva0050F8B0FunctorHolder::Rva0050F8B0FunctorHolder(Rva005936A0TimerBinding binding)
{
    FunctorWrapperHead *p = new Rva0110BC94Callback(binding);
    value = p;
    if (p)
        ++p->m_refCount;
}

class WindowManager
{
public:
    void bfmeBindRva004650F0(const AsciiString &, Rva0050F8B0FunctorHolder);
    void registerPalantirCallback(const AsciiString &, Rva0050F8B0FunctorHolder);
};

// Retail 0x012F19E8 is ?g_rva012F19E8WindowManager@@3PAVWindowManager@@A
// (data_rows.csv, GUI/WindowManager.cpp).
extern WindowManager *g_rva012F19E8WindowManager;

class BfmeLayoutVHH;
void bfmeGoVHH(char, BfmeLayoutVHH *);

class Rva0058B820StateRelease
{
public:
    void release();
};

// The panel's current state at +0x08; its destructor is the release body at
// 0x0058B820, which the constructor's first unwind entry reaches.
struct Rva005936A0State
{
    bool m_00;
    void *m_04;
    bool m_08;
    void *m_0c;
    float m_10;
    bool m_14, m_15, m_16;
    void *m_18, *m_1c;

    Rva005936A0State()
        : m_00(0), m_04(0), m_08(0), m_0c(0), m_10(-1.0f), m_14(0), m_15(0), m_16(0), m_18(0), m_1c(0) {}
    ~Rva005936A0State() { ((Rva0058B820StateRelease *)this)->release(); }
};

struct Rva005936A0Record
{
    void *m_00, *m_04, *m_08, *m_0c;
    float m_10;
    int m_14, m_18;
    bool m_1c, m_1d;

    Rva005936A0Record()
        : m_00(0), m_04(0), m_08(0), m_0c(0), m_10(1.0f), m_14(0), m_18(0), m_1c(0), m_1d(0) {}
};

static __forceinline void appendCharacter(AsciiString &text, char character)
{
    text.StringBase<char>::concat(&character, 1);
}

class BfmeThingCDA
{
public:
    BfmeThingCDA();
    void bfmeStepCDA();

    bool m_bfmeFlag, m_bfmeReady;
    void *m_bfmeVal;
    Rva005936A0State m_08;
    void *m_bfmePortrait;
    Rva005936A0Record m_2c[6];
};

BfmeThingCDA::BfmeThingCDA()
    : m_bfmeFlag(0), m_bfmeReady(0), m_bfmeVal(0), m_bfmePortrait(0)
{
    {
        AsciiString name("Palantir/CommandUI/PortraitBackground");
        g_rva012F19E8WindowManager->bfmeBindRva004650F0(name,
            Rva0050F8B0FunctorHolder(Rva005936A0MethodBinding(&BfmeHostDN::bfmeNotifyDN, this)));
    }

    // Never true: the unsigned comparison is folded late and leaves no code,
    // but the extra block keeps retail's register choice in the loop below.
    unsigned portrait = (unsigned)m_bfmePortrait;
    if (portrait < 0)
        return;

    for (int i = 0; i < 6; ++i)
    {
        AsciiString name;
        bfmeGoVHH((char)i, (BfmeLayoutVHH *)&name);
        appendCharacter(name, '/');
        g_rva012F19E8WindowManager->bfmeBindRva004650F0(AsciiString("Palantir/") + name,
            Rva0050F8B0FunctorHolder(Rva005936A0IndexBinding(this, i)));
        name.StringBase<char>::concat("Timer", 5);
        g_rva012F19E8WindowManager->registerPalantirCallback(name,
            Rva0050F8B0FunctorHolder(Rva005936A0TimerBinding(m_2c[i].m_10, m_2c[i].m_14)));
    }
    bfmeStepCDA();
}
