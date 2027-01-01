// ?_FunctionAptActionCallMethod@AptActionInterpreter@@SAXPAV1@PAULocalContextT@1@@Z
// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// RVA 008D0F10, opaque Apt action body shared by the 1212A/1214A/1216A entry
// points. It pops a member name, an object and an argument count, resolves the
// member (handling "super", Function "call"/"apply" and the "this" binding),
// invokes it through 0x008CF740 and special-cases Array "pop"/"shift". No
// proprietary identity claim; types follow Rva008D16A0StringDispatch.cpp.
struct BfmeStringData3AF0 { unsigned short m_refCount, m_length, m_capacity, m_unknown06; };
struct BfmeStringPool3AF0 { void *m_unknown00; void (__cdecl *free)(void *); };
extern "C" BfmeStringData3AF0 __identifier("?g_rva012D5298Empty@@3VStringDataC@EAStringC@@A");
#define g_bfmeDefaultString1284 __identifier("?g_rva012D5298Empty@@3VStringDataC@EAStringC@@A")
extern "C" BfmeStringPool3AF0 *__identifier("?g_rva01337A30AllocPair@@3PAUBfmeStringPool3AF0@@A");
#define g_bfmeStringPool1284 __identifier("?g_rva01337A30AllocPair@@3PAUBfmeStringPool3AF0@@A")
class BfmeStrVKI {
public:
    BfmeStrVKI(const char *text) { bfmeSetVKI(text); }
    void bfmeSetVKI(const char *text);
    __forceinline ~BfmeStrVKI() {
        BfmeStringData3AF0 *old = m_data;
        if (--old->m_refCount == 0) g_bfmeStringPool1284->free(old);
    }
    BfmeStringData3AF0 *m_data;
};
class Rva8CD130String {
public:
    __forceinline Rva8CD130String() { m_data = &g_bfmeDefaultString1284; ++m_data->m_refCount; }
    __forceinline ~Rva8CD130String() {
        BfmeStringData3AF0 *old = m_data;
        if (--old->m_refCount == 0) g_bfmeStringPool1284->free(old);
    }
    __forceinline Rva8CD130String &operator=(const BfmeStrVKI &s) {
        ++s.m_data->m_refCount;
        BfmeStringData3AF0 *old = m_data;
        if (--old->m_refCount == 0) g_bfmeStringPool1284->free(old);
        m_data = s.m_data;
        return *this;
    }
    __forceinline bool is(const char *other) const;
    __forceinline const char *text() const { return reinterpret_cast<const char *>(m_data) + 8; }
    BfmeStringData3AF0 *m_data;
};
class AptValue {
public:
    int toInteger() const;
};
class Rva00899C20Node {
public:
    int rva00899C20();
};
class BfmeA1232 {
public:
    void bfmePop1232(int);
};
class Rva008CF740Value;
class Rva008CF740 {
public:
    void run(Rva008CF740Value *, Rva008CF740Value *, int);
};
class Rva8CD130Value {
public:
    virtual void addRef();
    virtual void release();
    virtual void slot08();
    virtual void slot0c();
    virtual void slot10();
    virtual void slot14();
    virtual Rva8CD130Value *slot18();
    virtual int slot1c();
    virtual void slot20();
    virtual void slot24();
    virtual void slot28();
    virtual void slot2c();
    virtual void slot30();
    virtual void slot34();
    virtual void slot38();
    virtual void slot3c();
    virtual void slot40();
    virtual void slot44();
    virtual void slot48();
    virtual int slot4c();
    unsigned m_flags;
    unsigned m_link;
    unsigned char m_unknown0C[0x0C];
    Rva8CD130Value *m_indirect;
    unsigned m_state1C;
    unsigned *m_items;
    int m_unknown24;
    int m_itemCount;
    unsigned char m_unknown2C[0x20];
    Rva8CD130Value *m_owner4C;
    void getName(Rva8CD130String *);
    __forceinline int toInteger() const { return reinterpret_cast<const AptValue *>(this)->toInteger(); }
    __forceinline int rva00899C20() { return reinterpret_cast<Rva00899C20Node *>(this)->rva00899C20(); }
    __forceinline int type() const { return m_flags & 0x3f; }
    __forceinline bool is(int kind) const { return type() == kind && !undefined(); }
    __forceinline bool isClip() const { return type() >= 0x0c && type() <= 0x13 && !undefined(); }
    __forceinline Rva8CD130Value *item(int i) const { return reinterpret_cast<Rva8CD130Value *>(m_items[i] & ~1u); }
    __forceinline bool undefined() const { return (~(unsigned(m_flags) >> 15) & 1) != 0; }
    __forceinline bool retained() const { return ((unsigned(m_flags) >> 30) & 1) != 0; }
    __forceinline unsigned kindBits() const { return reinterpret_cast<const unsigned short *>(this)[3] & 0xfff; }
};
class Rva00899770;
class Rva008AE770Stack {
public:
    Rva00899770 *createString(void *, int, BfmeStrVKI *, int, int, int);
    __forceinline void bfmePop1232(int n) { reinterpret_cast<BfmeA1232 *>(this)->bfmePop1232(n); }
    __forceinline void invoke(Rva8CD130Value *object, Rva8CD130Value *function, int n) {
        reinterpret_cast<Rva008CF740 *>(this)->run(reinterpret_cast<Rva008CF740Value *>(object),
            reinterpret_cast<Rva008CF740Value *>(function), n);
    }
    int m_count;
    int m_unknown04;
    Rva8CD130Value **m_entries;
    unsigned char m_unknown0C[0x0C];
    struct Scopes {
        int count;
        int unknown04;
        Rva8CD130Value **items;
        __forceinline Rva8CD130Value *top() const { return items[count - 1]; }
    } scopes;
    unsigned char m_unknown24[0x0C];
    int m_frameCount;
    int m_unknown34;
    Rva8CD130Value **m_frames;
    __forceinline Rva8CD130Value *at(int n) const { return m_entries[m_count - 1 - n]; }
    __forceinline void push(Rva8CD130Value *value) {
        m_entries[m_count++] = value;
        if (!value->retained()) value->addRef();
    }
    __forceinline void pushFrame(Rva8CD130Value *value) {
        m_frames[m_frameCount++] = value;
        value->addRef();
    }
    __forceinline Rva8CD130Value *topFrame() const { return m_frames[m_frameCount - 1]; }
    __forceinline void popFrame() { topFrame()->release(); --m_frameCount; }
    __forceinline Rva8CD130Value *topScope() const { return scopes.items[scopes.count - 1]; }
    __forceinline void pushScope(Rva8CD130Value *value) {
        scopes.items[scopes.count++] = value;
        value->addRef();
    }
    __forceinline void popScope() { topScope()->release(); --scopes.count; }
    __forceinline void pop() {
        Rva8CD130Value *old = m_entries[m_count - 1];
        if (!old->retained()) old->release();
        --m_count;
    }
};
struct Rva008D0F10Context {
    int m_unknown00;
    Rva8CD130Value *m_target;
    int m_unknown08;
    int m_unknown0C;
    Rva8CD130Value *m_global;
};
extern "C" Rva8CD130Value *__identifier("?g_bfmeFallbackDB@@3PAVAptValue@@A");
#define g_bfmeFallbackDB __identifier("?g_bfmeFallbackDB@@3PAVAptValue@@A")
// Retail 0x013379C0 is defined in Rva0089ABC0RegisterBuiltins.cpp (data_rows.csv)
// as ?g_Va013379C0@@3PAVRva89ACB0Holder@@A.
class Rva89ACB0Holder;
extern Rva89ACB0Holder *g_Va013379C0;
// Retail 0x009F6FA0 (imports_000.cpp) is _strcmpi.
extern "C" int __cdecl _strcmpi(const char *, const char *);
__forceinline bool Rva8CD130String::is(const char *other) const { return _strcmpi(text(), other) == 0; }

class AptActionInterpreter
{
public:
	struct LocalContextT;
	static void _FunctionAptActionCallMethod(AptActionInterpreter *interpreter, LocalContextT *context);
};

void AptActionInterpreter::_FunctionAptActionCallMethod(AptActionInterpreter *interpreter, LocalContextT *localContext)
{
	Rva008AE770Stack *state = (Rva008AE770Stack *)interpreter;
	Rva008D0F10Context *context = (Rva008D0F10Context *)localContext;
    Rva8CD130Value *function = state->at(0);
    Rva8CD130Value *object = state->at(1);
    Rva8CD130Value *params = state->at(2);
    Rva8CD130String name;
    bool pushed = false;
    Rva8CD130Value *fn = 0;
    if (function == g_bfmeFallbackDB) {
        name = BfmeStrVKI("super");
        fn = object->is(0x1c) ? object->m_indirect : object;
    } else {
        function->getName(&name);
    }
    int count = params->toInteger();
    if (!object->undefined()) {
        state->pushFrame(context->m_target);
        state->pop();
        state->pop();
        state->pop();
        if (fn == 0 || fn == g_bfmeFallbackDB)
            fn = reinterpret_cast<Rva8CD130Value *>(state->createString(object, 0,
                reinterpret_cast<BfmeStrVKI *>(&name), 1, 1, 0));
        if (!fn || fn->undefined()) {
            if (name.is("apply") || name.is("call")) {
                fn = object;
                if (params->is(7) || params->is(6)) {
                    if (count > 0) {
                        Rva8CD130Value *thisValue = state->at(0);
                        object = (!thisValue || thisValue->undefined()) ? g_bfmeFallbackDB : thisValue;
                        state->pop();
                        --count;
                    } else {
                        object = g_bfmeFallbackDB;
                    }
                } else {
                    object = params;
                    count = state->at(0)->toInteger();
                    if (count > 1) {
                        Rva8CD130Value *thisValue = state->at(1);
                        if (thisValue && !thisValue->undefined()) object = thisValue;
                        state->pop();
                        --count;
                    }
                    state->pop();
                }
                if (name.is("apply")) {
                    Rva8CD130Value *array = state->at(0);
                    if (array->is(0x16)) {
                        state->pop();
                        int length = array->m_itemCount;
                        count += length - 1;
                        for (int i = length - 1; i >= 0; --i) state->push(array->item(i));
                    }
                }
            }
        }
        if (object->slot1c()) {
            bool good = true;
            Rva8CD130Value *value = object;
            if (state->scopes.count == 0) {
                if (value == context->m_global) {
                    BfmeStrVKI thisName("this");
                    value = reinterpret_cast<Rva8CD130Value *>(state->createString(context->m_target, 0,
                        &thisName, 1, 1, 0));
                }
            } else {
                Rva8CD130Value *top = state->scopes.top();
                if (value->isClip() && value->m_owner4C == top) {
                } else if (value != top) {
                    Rva8CD130Value *hash = top->slot18();
                    while (hash) {
                        unsigned bits = hash->m_link;
                        unsigned proto = bits & ~1u;
                        if (!proto) break;
                        if (proto == (unsigned)value) {
                            good = false;
                            break;
                        }
                        hash = reinterpret_cast<Rva8CD130Value *>(proto)->slot18();
                    }
                }
            }
            if (good) {
                pushed = true;
                if (value->is(0x1b)) value->m_state1C |= 0x200;
                state->pushScope(value);
            }
        }
        bool stayAlive = false;
        if (object->kindBits() == 1) {
            object->addRef();
            stayAlive = true;
        }
        if (object->rva00899C20()) {
            if (object == reinterpret_cast<Rva8CD130Value *>(g_Va013379C0)) object = state->m_frames[state->m_frameCount - 2];
            if (object == context->m_global) {
                if (fn->is(0x0a)) {
                    if (fn->slot4c() == 1) {
                        int saved = fn->m_itemCount;
                        fn->m_itemCount = (int)context->m_target;
                        state->invoke(object, fn, count);
                        fn->m_itemCount = saved;
                    } else {
                        int saved = fn->m_itemCount;
                        fn->m_itemCount = (int)context->m_target;
                        state->invoke(object, fn, count);
                        fn->m_itemCount = saved;
                    }
                } else {
                    state->invoke(object, fn, count);
                }
            } else {
                state->invoke(object, fn, count);
            }
        } else {
            state->invoke(object, fn, count);
        }
        if (pushed == true) {
            Rva8CD130Value *top = state->topScope();
            if (top->is(0x1b)) top->m_state1C &= ~0x200u;
            state->popScope();
        }
        if (stayAlive) object->release();
        if (state->at(0) != g_bfmeFallbackDB && object->is(0x16) && (name.is("pop") || name.is("shift")))
            state->at(0)->release();
        state->popFrame();
    } else {
        state->bfmePop1232(count + 3);
        state->push(g_bfmeFallbackDB);
    }
}
