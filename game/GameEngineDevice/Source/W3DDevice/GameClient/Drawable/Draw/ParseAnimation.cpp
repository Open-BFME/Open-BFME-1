// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport

#include "../../../../../../GameEngine/Include/Common/ScalarTypes.h"



struct FieldParse;
class INI;

template <typename T>
class StringBase
{
    friend class AsciiString;
    friend struct Rva00774090Element;

public:
    StringBase()
        : m_data(0)
    {
    }

private:
    StringBase(const StringBase<T> &source); // AAE, retail 0x00887B60
public:
    void set(const StringBase<T> &source);
    StringBase<T> &operator=(const StringBase<T> &source)
    {
        set(source);
        return *this;
    }
    void toLower();
    Bool isNone() const;

private:
    void releaseBuffer();

public:

    struct Header
    {
        int refCount;
        unsigned short length;
        unsigned short capacity;
        T data[1];
    };

    Header *m_data;
};

class AsciiString
    : public StringBase<char>
{
public:
    AsciiString(const AsciiString &source) :
        StringBase<char>(*(const StringBase<char> *)&source)
    {
    }

    ~AsciiString()
    {
        ((StringBase<char> *)this)->releaseBuffer();
    }

    void toLower()
    {
        ((StringBase<char> *)this)->StringBase<char>::toLower();
    }

    void set(const AsciiString &source)
    {
        ((StringBase<char> *)this)->set(
            *(const StringBase<char> *)&source);
    }

    Bool isNone() const
    {
        return ((const StringBase<char> *)this)->isNone();
    }
};

class INI
{
public:
    AsciiString getNextAsciiString();
    void initFromINI(void *instance, const FieldParse *fieldParse);
    const char *getNextToken(const char *seps = 0);
    static float scanReal(const char *token);
    static void parseAsciiString(INI *ini, void *instance, void *store, const void *userData);
    static void parseBool(INI *ini, void *instance, void *store, const void *userData);
    static void parseIndexList(INI *ini, void *instance, void *store, const void *userData);
    static void parseInt(INI *ini, void *instance, void *store, const void *userData);
    static void parseReal(INI *ini, void *instance, void *store, const void *userData);
};
// Copy of the W3DModelDraw.cpp field parser, retail 0x0075B800; it is static there.
// Its two floats sit at +0x1C and +0x20 of the element.
inline __declspec(noinline) void parseRealRange(INI *ini, void *instance, void *, const void *)
{
    struct Rva0075B800RangeView
    {
        char m_rva0075B800Prefix[0x1c];
        Real m_animMinSpeedFactor;
        Real m_animMaxSpeedFactor;
    };
    Rva0075B800RangeView *range = (Rva0075B800RangeView *)instance;
    const char *token = ini->getNextToken();
    range->m_animMinSpeedFactor = ini->scanReal(token);
    token = ini->getNextToken();
    range->m_animMaxSpeedFactor = ini->scanReal(token);
}

struct FieldParse
{
	const char *token;
	void (*parse)( INI *ini, void *instance, void *store, const void *userData );
	const void *userData;
	int offset;
};

extern const char *AnimModeNames012BB5BC[]; // retail VA 0x012BB5BC

// Retail .rdata VA 0x011240A0 (176 B + 16 B terminator): the Animation block
// fields. Slots and offsets are read from the retail table.
extern const FieldParse g_011240A0[];
const FieldParse g_011240A0[] =
{
    { "AnimationName", INI::parseAsciiString, 0, 0x08 },
    { "AnimationMode", INI::parseIndexList, AnimModeNames012BB5BC, 0x14 },
    { "Distance", INI::parseReal, 0, 0x0C },
    { "AnimationBlendTime", INI::parseReal, 0, 0x18 },
    { "AnimationMustCompleteBlend", INI::parseBool, 0, 0x24 },
    { "AnimationSpeedFactorRange", parseRealRange, 0, 0x00 },
    { "UseWeaponTiming", INI::parseBool, 0, 0x25 },
    { "AnimationPriority", INI::parseInt, 0, 0x28 },
    { "FadeBeginFrame", INI::parseReal, 0, 0x2C },
    { "FadeEndFrame", INI::parseReal, 0, 0x30 },
    { "FadingIn", INI::parseBool, 0, 0x34 },
    { 0, 0, 0, 0 }
};

class Gen_uw_000448d2
{
public:
    ~Gen_uw_000448d2();
};

struct AnimationMode
{
    AnimationMode()
        : m_bits(1.40129846e-45f)
    {
    }

    union
    {
        int m_value;
        float m_bits;
    };
};

struct Rva00774090Element : public StringBase<char>
{
public:
    __forceinline Rva00774090Element(const AsciiString &source) :
        StringBase<char>(*(const StringBase<char> *)&source),
        m_secondName(),
        m_animationName(),
        m_distance(0),
        m_unknown(-1.0f),
        m_mode(),
        m_blendTime(5.0f),
        m_speedFactorMin(1.0f),
        m_speedFactorMax(1.0f),
        m_mustCompleteBlend(false),
        m_useWeaponTiming(false),
        m_priority(1),
        m_fadeBeginFrame(-1.0f),
        m_fadeEndFrame(-1.0f),
        m_fadingIn(false)
    {
    }

    ~Rva00774090Element()
    {
        ((Gen_uw_000448d2 *)this)->~Gen_uw_000448d2();
    }

    StringBase<char> m_secondName;
    StringBase<char> m_animationName;
    int m_distance;
    Real m_unknown;
    AnimationMode m_mode;
    Real m_blendTime;
    Real m_speedFactorMin;
    Real m_speedFactorMax;
    Bool m_mustCompleteBlend;
    Bool m_useWeaponTiming;
    int m_priority;
    Real m_fadeBeginFrame;
    Real m_fadeEndFrame;
    Bool m_fadingIn;
};

namespace _STL
{
template <typename T>
class allocator;

template <typename T, typename Allocator>
class vector
{
public:
    void push_back(const T *value);
};
}

__declspec(noinline) void parseAnimation(INI *ini, void *instance, void *store, const void *userData)
{
    AsciiString animationName = ini->getNextAsciiString();
    AsciiString originalAnimationName = animationName;

    animationName.StringBase<char>::toLower();
    Rva00774090Element animation(animationName);

    animation.m_secondName =
        *(const StringBase<char> *)&originalAnimationName;
    if ((UnsignedInt)userData == 1)
        animation.m_mode.m_bits = 2.80259693e-45f;
    ini->initFromINI(&animation, g_011240A0);

    if (animation.m_priority < 0)
        animation.m_priority = 0;
    else if (animation.m_priority > 100)
        animation.m_priority = 100;

    if (animation.m_animationName.m_data != 0 &&
        animation.m_animationName.m_data->length != 0 &&
        animation.m_animationName.isNone() == false)
        ((_STL::vector<Rva00774090Element, _STL::allocator<Rva00774090Element> > *)
            ((char *)instance + 0x2c))->push_back(&animation);
}

void (*volatile g_parseAnimationAnchor)(INI *, void *, void *, const void *) = parseAnimation;

// 0x000448D2 (ILT, body 0x00762250): the Animation element destructor.
#pragma comment(linker, "/alternatename:??1Gen_uw_000448d2@@QAE@XZ=??1Gen_00762250@@QAE@XZ")

// W3DModelDraw's member at +0x13C is a vector; its destructor is matched in
// R5VectorDtorEHFramed.cpp.
class MatchedBodyView {};
extern "C" void __identifier( "??1?$vector@UBfmeDtorMemberBElement@@V?$allocator@UBfmeDtorMemberBElement@@@_STL@@@_STL@@QAE@XZ" )() throw( ... );

class BfmeDtorMemberB
{
public:
	~BfmeDtorMemberB();
};

// ??1BfmeDtorMemberB@@QAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
BfmeDtorMemberB::~BfmeDtorMemberB()
{
	union { void ( *symbol )(); void ( MatchedBodyView::*member )(); } call;
	call.symbol = &__identifier( "??1?$vector@UBfmeDtorMemberBElement@@V?$allocator@UBfmeDtorMemberBElement@@@_STL@@@_STL@@QAE@XZ" );
	( ( ( MatchedBodyView * )( void * )this )->*call.member )();
}
