// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// Retail 0x008CDE50, 907 bytes. The Apt member lookup action: the stack holds a
// name on top of an object, and both are replaced by the member's value. Arrays
// take a number, extern objects ask the host callback, everything else goes
// through the variable lookup, which then retries along the scope's chain.
// The shape follows _FunctionAptActionGetMember in bfme2-rebuild's
// AptActionInterpreter.cpp; the recorded name stays address-derived.
// Caller contract: PushOperandContinue008CE9E0.cpp.
// String handles and hub ABI: docs/analysis/0x008985c0.md.
struct BfmeStringData3AF0 { unsigned short m_refCount, m_length, m_capacity, m_unknown06; };
struct BfmeStringPool3AF0 { void *m_unknown00; void (__cdecl *free)(void *); };
extern "C" BfmeStringData3AF0 __identifier("?g_rva012D5298Empty@@3VStringDataC@EAStringC@@A");
#define g_bfmeDefaultString1284 __identifier("?g_rva012D5298Empty@@3VStringDataC@EAStringC@@A")
extern "C" BfmeStringPool3AF0 *__identifier("?g_rva01337A30AllocPair@@3PAUBfmeStringPool3AF0@@A");
#define g_bfmeStringPool1284 __identifier("?g_rva01337A30AllocPair@@3PAUBfmeStringPool3AF0@@A")
class BfmeStrVKI;
class BfmeStrVKK { public: void bfmeTruncVKK(unsigned); };
class Rva8CD130String {
public:
    __forceinline Rva8CD130String() { m_data=&g_bfmeDefaultString1284; ++m_data->m_refCount; }
    __forceinline ~Rva8CD130String() {
        BfmeStringData3AF0 *old=m_data;
        if (--old->m_refCount==0) g_bfmeStringPool1284->free(old);
    }
    BfmeStringData3AF0 *m_data;
};
class Rva8CD130Value;
struct Rva008CDE50Link {
    unsigned m_unknown00, m_unknown04, m_tagged08;
    __forceinline Rva8CD130Value *target() const {
        unsigned value=m_tagged08;
        value&=~1u;
        return (Rva8CD130Value *)value;
    }
};
class Rva8CD130Value {
public:
    virtual void rva008CDE50Slot00();
    virtual void rva008CDE50Slot04();
    virtual void rva008CDE50Slot08();
    virtual void rva008CDE50Slot0C();
    virtual void rva008CDE50Slot10();
    virtual void rva008CDE50Slot14();
    virtual Rva008CDE50Link *rva008CDE50Slot18();
    virtual void rva008CDE50Slot1C();
    virtual void rva008CDE50Slot20();
    virtual bool rva008CDE50Slot24();
    unsigned m_flags;
    Rva8CD130String m_string;
    unsigned char m_unknown0C[0x14];
    Rva8CD130Value *m_indirect;
    void getName(Rva8CD130String *);
    __forceinline bool undefined() const { return (~(m_flags>>15)&1)!=0; }
    __forceinline int type() const { return m_flags&0x3f; }
    __forceinline bool isArray() const { return type()==22; }
    // The local keeps the masked type a full register wide, as retail has it.
    __forceinline bool isString() const { int kind=type(); return kind==1; }
    __forceinline bool isExtern() const { return type()==11; }
    __forceinline bool isNumber() const { return type()==7 || type()==6; }
    __forceinline bool retained() const { return ((m_flags>>30)&1)!=0; }
};
class AptValue { public: int toInteger() const; };
class Gen_008B8E50 { public: int bfmeAt(int) const; };
class Rva00899770;
class Rva008AE770Stack { public: Rva00899770 *createString(void *, int, BfmeStrVKI *, int, int, int); };
struct Rva008CDE50ScopeStack {
    int m_count;
    int m_unknown04;
    Rva8CD130Value **m_entries;
    __forceinline Rva8CD130Value *at(int i) const { return m_entries[m_count-1-i]; }
};
class Rva8CEE00State {
public:
    int m_count;
    int m_unknown04;
    Rva8CD130Value **m_entries;
    unsigned char m_unknown0C[0x0C];
    Rva008CDE50ScopeStack m_scopes;
    __forceinline Rva8CD130Value *at(int i) const { return m_entries[m_count-1-i]; }
    __forceinline void pop(int n) {
        for (int i=1;i<=n;++i) {
            Rva8CD130Value *v=m_entries[m_count-i];
            if (!v->retained()) v->rva008CDE50Slot04();
        }
        m_count-=n;
    }
    __forceinline void push(Rva8CD130Value *v) {
        m_entries[m_count]=v;
        ++m_count;
        if (!v->retained()) v->rva008CDE50Slot00();
    }
    __forceinline void popAndPush(int n, Rva8CD130Value *v) { pop(n); push(v); }
};
struct Rva8CEE00Cursor;
extern void *(__cdecl *Rva008C5D70Alloc)(unsigned);
extern void (__cdecl *g_bfmeFreeDWF)(void *);
extern void (__cdecl *g_bfmeSlot13VB)();
typedef void *(__cdecl *ExternLookup)(const char *);
class Rva008A9B00 {
public:
    Rva008A9B00();
    static void *operator new(unsigned n) { return Rva008C5D70Alloc(n); }
    static void operator delete(void *p, unsigned n);
    void *m_vptr;
    unsigned m_flags;
    BfmeStringData3AF0 *m_block;
    Rva008A9B00 *m_next;
};
struct BfmeRegistryKind1 {
    int m_capacity, m_count;
    void **m_entries;
    __forceinline void addOrClear(Rva008A9B00 *obj) {
        int index=m_count;
        int *pcount=&m_count;
        if (index>=m_capacity) { obj->m_flags&=~0x40000000; return; }
        m_entries[index]=obj;
        ++*pcount;
    }
};
extern "C" BfmeRegistryKind1 *__identifier("?g_rva01337810GcRoots@@3PAURva00899560Pool@@A");
#define g_bfmeRegistryVNF __identifier("?g_rva01337810GcRoots@@3PAURva00899560Pool@@A")
extern "C" Rva008A9B00 *__identifier("?g_rva01338478NodeHead@@3PAURva008C3B60Node@@A");
#define g_rva008C3B60Free __identifier("?g_rva01338478NodeHead@@3PAURva008C3B60Node@@A")
extern "C" Rva8CD130Value *__identifier("?g_bfmeFallbackDB@@3PAVAptValue@@A");
#define g_bfmeFallbackDB __identifier("?g_bfmeFallbackDB@@3PAVAptValue@@A")
class Rva008B2EA0Node { public: void append(void *); };

// ?rva8CDE50Continue@@YAXPAVRva8CEE00State@@PAURva8CEE00Cursor@@@Z
void rva8CDE50Continue(Rva8CEE00State *state, Rva8CEE00Cursor *cursor) {
    Rva8CD130Value *top=state->at(0);
    Rva8CD130Value *under=state->at(1);
    if (!under->undefined() && !top->undefined()) {
        if (under->isArray() && top->isNumber()) {
            int number=reinterpret_cast<AptValue *>(top)->toInteger();
            Rva8CD130Value *result=reinterpret_cast<Rva8CD130Value *>(reinterpret_cast<Gen_008B8E50 *>(under)->bfmeAt(number));
            state->popAndPush(2, result);
            return;
        } else if (under->isExtern()) {
            Rva8CD130Value *source=top;
            if (!top->isString()) source=source->m_indirect;
            void *buffer=reinterpret_cast<ExternLookup>(g_bfmeSlot13VB)(reinterpret_cast<const char *>(source->m_string.m_data)+8);
            Rva008A9B00 *node=g_rva008C3B60Free;
            if (node) {
                g_rva008C3B60Free=node->m_next;
                g_bfmeRegistryVNF->addOrClear(node);
                if (node->m_block!=&g_bfmeDefaultString1284) reinterpret_cast<BfmeStrVKK *>(&node->m_block)->bfmeTruncVKK(0);
            } else {
                node=new Rva008A9B00();
            }
            reinterpret_cast<Rva008B2EA0Node *>(node)->append(buffer);
            g_bfmeFreeDWF(buffer);
            state->popAndPush(2, reinterpret_cast<Rva8CD130Value *>(node));
            return;
        } else {
            Rva8CD130String name;
            top->getName(&name);
            Rva8CD130Value *result=reinterpret_cast<Rva8CD130Value *>(reinterpret_cast<Rva008AE770Stack *>(state)->createString(under,0,reinterpret_cast<BfmeStrVKI *>(&name),1,0,1));
            if (result->undefined() && state->m_scopes.m_count && !state->m_scopes.at(0)->undefined()) {
                Rva8CD130Value *scope=state->m_scopes.at(0);
                if (scope->rva008CDE50Slot24()) {
                    Rva8CD130Value *parent=scope;
                    for (Rva008CDE50Link *link=parent->rva008CDE50Slot18(); link; link=parent->rva008CDE50Slot18()) {
                        parent=link->target();
                        if (!parent) break;
                        if (parent==under) {
                            result=reinterpret_cast<Rva8CD130Value *>(reinterpret_cast<Rva008AE770Stack *>(state)->createString(under,reinterpret_cast<int>(scope),reinterpret_cast<BfmeStrVKI *>(&name),0,0,1));
                            if (!result->undefined()) break;
                        }
                    }
                }
            }
            state->popAndPush(2, result);
        }
    } else {
        state->pop(2);
        state->push(g_bfmeFallbackDB);
    }
}
