// ?run@Rva008CF740@@QAEXPAVRva008CF740Value@@0H@Z
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// Address-derived reconstruction of retail RVA 0x008CF740 (2353 B, thiscall,
// ret 0x0C). Replaces gen-dump ?d_008cf740@@YAXXZ. Byte-exact (modulo
// relocation slots) per tools/probe.py; every relocation resolves to the
// retail operand through existing ledger/pin names (see handoff.md).
// Identity lead (unproven): AptActionInterpreter::callFunction(AptValue *,
// AptValue *, int) -- native (kind 9) / script-function (kind 10, slot4C 1|2)
// dispatch. The address-derived pinned name is kept.
// No naked/inline assembly.

struct Rva008CF740Block { unsigned short refs; };
class EAStringC { public: class StringDataC; };
extern EAStringC::StringDataC g_rva012D5298Empty;
struct BfmeStringPool3AF0 { void *m_alloc; void (__cdecl *m_free)(void *storage); };
extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;

class BfmeStrVKI
{
public:
    BfmeStrVKI() { m_block = &(*(Rva008CF740Block *)&g_rva012D5298Empty); ++(*(Rva008CF740Block *)&g_rva012D5298Empty).refs; }
    BfmeStrVKI(const char *p) { bfmeSetVKI(p); }
    void bfmeSetVKI(const char *p); // 0089E680, ret4
    __forceinline BfmeStrVKI &operator=(const BfmeStrVKI &other)
    {
        ++other.m_block->refs;
        Rva008CF740Block *old = m_block;
        if (--old->refs == 0) g_rva01337A30AllocPair->m_free(old);
        m_block = other.m_block;
        return *this;
    }
    ~BfmeStrVKI()
    {
        Rva008CF740Block *p = m_block;
        --p->refs;
        if (p->refs == 0) g_rva01337A30AllocPair->m_free(p);
    }
    Rva008CF740Block *m_block;
};

struct Rva008CF740StringValue { void *m_00; unsigned m_04; Rva008CF740Block *m_08; };

class Rva008CF740Value
{
public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08(); virtual void slot0C();
    virtual void slot10(); virtual void slot14();
    virtual void slot18(); virtual void slot1C();
    virtual void slot20(); virtual void slot24();
    virtual void slot28(); virtual void slot2C();
    virtual void slot30(); virtual void slot34();
    virtual void slot38(); virtual void slot3C();
    virtual void slot40(); virtual void slot44();
    virtual void slot48(); virtual int slot4C();
    __forceinline Rva008CF740StringValue *stringView()
    {
        int t = m_04 & 0x3f; if (t == 1) return (Rva008CF740StringValue *)this;
        return (Rva008CF740StringValue *)m_20;
    }
    unsigned m_04;
    char m_08[0x18];
    void *m_20;
    unsigned m_24;
    Rva008CF740Value *m_28;
    unsigned m_2C;
    void *m_30;
    unsigned char invalid() const { return (unsigned char)~(m_04 >> 15) & 1; }
    bool marked() const { return ((m_04 >> 30) & 1) != 0; }
};
typedef Rva008CF740Value Value;

class Rva008A0F20Header
{
public:
    int isKind13() const;
    unsigned char invalid() const { return (unsigned char)~(m_04 >> 15) & 1; }
    unsigned m_00;
    unsigned m_04;
    char m_08[0x58];
    unsigned m_60;
};

struct Rva008CF740D1
{
    unsigned m_00;
    int m_04;
    const char **m_08;
    int m_0C;
    int m_10;
    void *m_14;
    unsigned char m_18[1];
};
struct Rva008CF740Formal2 { int m_00; const char *m_04; };
struct Rva008CF740D2
{
    unsigned m_00;
    int m_04;
    unsigned short m_08;
    unsigned char m_0A;
    unsigned char m_0B;
    Rva008CF740Formal2 *m_0C;
    int m_10;
    int m_14;
    void *m_18;
    unsigned char m_1C[1];
};

extern void *Rva008C4890(unsigned bytes);
class Rva008C48C0HeaderedDelete { public: static void operator delete(void *storage, unsigned int size); };
class Rva8CBC80Derived : public Rva008C48C0HeaderedDelete
{
public:
    Rva8CBC80Derived();
    static void *operator new(unsigned bytes) { return Rva008C4890(bytes); }
    char m_00[0x18];
};
class BfmeStackBB { public: void bfmePopN(int); };
class BfmeA1232 { public: void bfmePop1232(int); };
class BfmeItem937E;
class BfmeThing937E { public: void bfmeGo937E(BfmeItem937E *); };
class Rva8D0D80String;
class Rva8D0D80Value;
class Rva8D0D80Table
{
public:
    void add(Rva8D0D80String *, Rva8D0D80Value *);
};
class AptValue;
extern AptValue *g_bfmeFallbackDB;
struct Rva00899C20Registry;
extern Rva00899C20Registry *g_Va013387D8;
// VA 0x01338710 is element 164 of the 178-entry string array the .CRT initializer
// 0x00C6DC90 vector-constructs at VA 0x01338480 (stride 4, count 0xB2), defined once
// as bfmeObjDAE in Rva00C6DC90ArrayInit.cpp; Rva8CE890PushNamedString.cpp passes the
// same element.
extern "C" BfmeStrVKI bfmeObjDAE[178];
// VA 0x01338700: loader-zero four-byte string cell (one block pointer), written by the
// Apt init dump d_008bf100 (references at +0x4143/+0x4170) and read here and by
// Rva008CCED0BytecodeRunner.cpp under the same spelling ?g_Va01338700@@3HA.
int g_Va01338700;

struct Rva008CF740Array
{
    int m_00; unsigned m_04; Value **m_08;
    __forceinline void pop()
    {
        m_08[m_00 - 1]->slot04();
        --m_00;
    }
};

class Rva8CD130String;
class Rva8CD130Value;
class Rva8CD130State { public: void append(void *, void *, Rva8CD130String *, Rva8CD130Value *, int, int, int); };
class Rva00899770;
class Rva008AE770Stack { public: Rva00899770 *createString(void *, int, BfmeStrVKI *, int, int, int); };
// Nothing defines this name; its pin is the 917-byte retail body at 0x008CC940,
// dumps as ?d_008cc940@@YAXXZ (game/gen_asm/d_008cb600.asm, matched gen-dump), so bind it there.
#pragma comment(linker, "/alternatename:?createString@Rva008AE770Stack@@QAEPAVRva00899770@@PAXHPAVBfmeStrVKI@@HHH@Z=?d_008cc940@@YAXXZ")
class Rva008CCED0BytecodeRunner { public: unsigned char *run(void *, void *, int); };

class BfmeNode1220 { public: int bfmeTest1220(int *, int); };

class Rva008CF740
{
public:
    void run(Value *argument1, Value *argument2, int argument3);
    __forceinline Value *rva008CC940(Value *context, int scope, BfmeStrVKI *name, int a, int b, int c)
    { return (Value *)((Rva008AE770Stack *)this)->createString(context, scope, name, a, b, c); }
    int m_00; unsigned m_04; Value **m_08;
    int m_0C; unsigned m_10; Value **m_14;
    char m_18[0x18];
    int m_30; unsigned m_34; Value **m_38;
    int m_3C; unsigned m_40; Value **m_44;
    int m_48; unsigned m_4C; int m_50;
    Value **m_54; Value **m_58;
    int m_5C; void *m_60;
    char m_64[0x18];
    void *m_7C;
};

struct Rva008CF740Frames
{
    int m_count; unsigned m_04; int m_width; Value **m_base; Value **m_top;
    __forceinline void push() { Value **p = m_base + m_width * m_count++; m_top = p; }
    __forceinline void pop1() { if (m_count == 0) m_top = m_base; else { --m_count; m_top = m_base + m_width * (m_count - 1); } }
    __forceinline void pop2() { m_top = m_count == 0 ? m_base : (--m_count, m_base + (m_count - 1) * m_width); }
    __forceinline void pop3() { Value **t; if (m_count == 0) t = m_base; else { Value **b = m_base; --m_count; t = b + (m_count - 1) * m_width; } m_top = t; }
    __forceinline void pop4() { if (m_count == 0) { m_top = m_base; return; } --m_count; m_top = m_base + (m_count - 1) * m_width; }
    __forceinline Value **pushRet() { m_top = m_base + m_width * m_count++; return m_top; }
};

struct Rva008CF740Slot
{
    Value *m_00;
    __forceinline void release() { if (m_00) m_00->slot04(); }
};

static __forceinline const char *entryText(Value *v)
{
    return (const char *)v->stringView()->m_08 + 8;
}

void Rva008CF740::run(Value *argument1, Value *argument2, int argument3)
{
    Value *function = argument2;
    struct Snapshot { int entryCount; int saved5C; void *saved60; };
    Snapshot saved;
    saved.entryCount = m_00;
    if (function != 0)
    {
        unsigned kind = function->m_04 & 0x3f;
        if (kind == 9 && !function->invalid())
        {
            typedef Value *(__cdecl *Callback)(Value *, int);
            Value *result = ((Callback)function->m_20)(argument1, argument3);
            ((BfmeStackBB *)this)->bfmePopN(argument3);
            m_08[m_00++] = result;
            if (!result->marked()) result->slot00();
            goto finished;
        }
        if (kind == 10 && !function->invalid())
        {
            saved.saved5C = m_5C;
            saved.saved60 = m_60;
            if (function->slot4C() == 1)
            {
                Rva008A0F20Header *bound = (Rva008A0F20Header *)function->m_28;
                const int saved3C = m_3C;
                Rva008CF740D1 *body = (Rva008CF740D1 *)function->m_30;
                if (bound->invalid() ||
                    ((unsigned char)bound->isKind13() &&
                     (bound->m_60 & 0xc0000) == 0) ||
                    (bound->m_60 & 0xc0000) == 0x80000)
                {
                    ((BfmeStackBB *)this)->bfmePopN(argument3);
                    Value *value = (*(Value **)&g_bfmeFallbackDB);
                    m_08[m_00++] = value;
                    if (!value->marked()) value->slot00();
                    goto finished;
                }
                m_5C = body->m_10;
                m_60 = body->m_14;
                Value *frame = (Value *)function->m_20;
                if (frame == 0) frame = (Value *)new Rva8CBC80Derived;
                ((BfmeThing937E *)&m_0C)->bfmeGo937E((BfmeItem937E *)frame);
                const int limit = body->m_04 < argument3 ? body->m_04 : argument3;
                for (int i = 0; i < body->m_04; ++i)
                {
                    Value *value = i < limit ? m_08[m_00 - i - 1] : (*(Value **)&g_bfmeFallbackDB);
                    BfmeStrVKI name(body->m_08[i]);
                    ((Rva8CD130State *)this)->append(function->m_28, 0, (Rva8CD130String *)&name, (Rva8CD130Value *)value, 0, 1, 0);
                }
                ((BfmeStackBB *)this)->bfmePopN(argument3);
                m_38[m_30++] = argument1;
                argument1->slot00();
                ((Rva008CCED0BytecodeRunner *)this)->run(body->m_18, function->m_28, body->m_0C);
                ((Rva008CF740Array *)&m_30)->pop();
                if (m_3C > 0 && m_3C != saved3C)
                {
                    int count = m_3C - saved3C;
                    BfmeStrVKI name;
                    for (; count > 0; --count)
                    {
                        name = BfmeStrVKI(entryText(m_44[m_3C - 1]));
                        Value *scope = m_14[m_0C - 1]; ((Rva8D0D80Table *)((char *)scope + 8))->add(
                            (Rva8D0D80String *)&name, 0);
                        m_44[m_3C - 1]->slot04();
                        --m_3C;
                    }
                }
                m_14[m_0C - 1]->slot04();
                --m_0C;
                m_5C = saved.saved5C;
                m_60 = saved.saved60;
                goto finished;
            }
            if (function->slot4C() == 2)
            {
                Rva008A0F20Header *bound = (Rva008A0F20Header *)function->m_28;
                Rva008CF740D2 *body = (Rva008CF740D2 *)function->m_30;
                const int saved3C = m_3C;
                if (bound->invalid() ||
                    ((unsigned char)bound->isKind13() &&
                     (bound->m_60 & 0xc0000) == 0) ||
                    (bound->m_60 & 0xc0000) == 0x80000)
                {
                    ((BfmeStackBB *)this)->bfmePopN(argument3);
                    Value *value = (*(Value **)&g_bfmeFallbackDB);
                    m_08[m_00++] = value;
                    if (!value->marked()) value->slot00();
                    goto finished;
                }
                m_5C = body->m_14;
                m_60 = body->m_18;
                Value *frame = (Value *)function->m_20;
                if (frame == 0) frame = (Value *)new Rva8CBC80Derived;
                ((BfmeThing937E *)&m_0C)->bfmeGo937E((BfmeItem937E *)frame);
                ((Rva008CF740Frames *)&m_48)->push();
                const int width = m_50;
                for (int r = 0; r < width; ++r) m_58[r] = (*(Value **)&g_bfmeFallbackDB);
                const int limit = body->m_04 < argument3 ? body->m_04 : argument3;
                for (int i = 0; i < body->m_04; ++i)
                {
                    Value *value = i < limit ? m_08[m_00 - i - 1] : (*(Value **)&g_bfmeFallbackDB);
                    Rva008CF740Formal2 *formal = body->m_0C + i;
                    if (formal->m_00)
                    {
                        m_58[formal->m_00] = value;
                        value->slot00();
                    }
                    else
                    {
                        BfmeStrVKI name(formal->m_04);
                        ((Rva8CD130State *)this)->append(function->m_28, 0, (Rva8CD130String *)&name, (Rva8CD130Value *)value, 0, 1, 0);
                    }
                }
                ((BfmeStackBB *)this)->bfmePopN(argument3);
                m_38[m_30++] = argument1;
                argument1->slot00();
                int next = 1;
                Value *value = 0;
                if (body->m_0A & 1)
                {
                    value = (Value *)((BfmeNode1220 *)function->m_28)->bfmeTest1220((int *)&bfmeObjDAE[164], 0);
                    m_58[next++] = value;
                    if (value) value->slot00();
                }
                if (body->m_0A & 4)
                {
                    value = (*(Value **)&g_bfmeFallbackDB);
                    m_58[next++] = value;
                    if (value) value->slot00();
                }
                if (body->m_0A & 0x10)
                {
                    value = rva008CC940(argument1, 0, &(*(BfmeStrVKI *)&g_Va01338700), 1, 1, 0);
                    if (value == 0 || (value->m_04 & 0x8000) == 0)
                        value = (Value *)((BfmeNode1220 *)function->m_28)->bfmeTest1220((int *)&(*(BfmeStrVKI *)&g_Va01338700), 0);
                    m_58[next++] = value;
                    if (value) value->slot00();
                }
                if (body->m_0A & 0x40)
                {
                    BfmeStrVKI name("_root");
                    value = (Value *)((BfmeNode1220 *)function->m_28)->bfmeTest1220((int *)&name, 0);
                    m_58[next++] = value;
                    if (value) value->slot00();
                }
                if (body->m_0A & 0x80)
                {
                    BfmeStrVKI name("_parent");
                    value = (Value *)((BfmeNode1220 *)function->m_28)->bfmeTest1220((int *)&name, 0);
                    if (value == 0) value = (*(Value **)&g_bfmeFallbackDB);
                    m_58[next++] = value;
                    if (value) value->slot00();
                }
                if (body->m_0B & 1)
                {
                    m_58[next] = (*(Value **)&g_Va013387D8);
                    // Retail +069D..06B0 retains the previous value, not the global.
                    if (value) value->slot00();
                }
                ((Rva008CCED0BytecodeRunner *)this)->run(body->m_1C, function->m_28, body->m_10);
                ((Rva008CF740Array *)&m_30)->pop();
                if (m_3C > 0 && m_3C != saved3C)
                {
                    int count = m_3C - saved3C;
                    BfmeStrVKI name;
                    for (; count > 0; --count)
                    {
                        name = BfmeStrVKI(entryText(m_44[m_3C - 1]));
                        Value *scope = m_14[m_0C - 1]; ((Rva8D0D80Table *)((char *)scope + 8))->add(
                            (Rva8D0D80String *)&name, 0);
                        m_44[m_3C - 1]->slot04();
                        --m_3C;
                    }
                }
                for (int i = 0; i < body->m_04; ++i)
                {
                    if (body->m_0C[i].m_00)
                    {
                        if (m_58[body->m_0C[i].m_00])
                            m_58[body->m_0C[i].m_00]->slot04();
                        m_58[body->m_0C[i].m_00] = (*(Value **)&g_bfmeFallbackDB);
                    }
                }
                for (int r = 0; r < width; ++r)
                {
                    if (*(unsigned short *)((char *)m_58[r] + 6) & 0xfff)
                    {
                        if (m_58[r]) m_58[r]->slot04();
                    }
                    m_58[r] = (*(Value **)&g_bfmeFallbackDB);
                }
                ((Rva008CF740Frames *)&m_48)->pop2();
                m_14[m_0C - 1]->slot04();
                --m_0C;
                m_5C = saved.saved5C;
                m_60 = saved.saved60;
            }
            goto finished;
        }
    }
unusable:
    ((BfmeStackBB *)this)->bfmePopN(argument3);
    {
        Value *value = (*(Value **)&g_bfmeFallbackDB);
        m_08[m_00++] = value;
        if (!value->marked()) value->slot00();
    }
finished:
    int post = m_00;
    if (m_7C != 0 && post > saved.entryCount - argument3)
        ((BfmeA1232 *)this)->bfmePop1232(post - saved.entryCount + argument3);
}
