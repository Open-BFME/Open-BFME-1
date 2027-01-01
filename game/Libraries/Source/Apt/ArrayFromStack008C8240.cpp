// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// Second native body in the former 008C8160 scaffold: 008C8240..008C834A.
class AptValue {
public:
    virtual void retain();
    virtual void release();
    unsigned m_valueBits;
    int toInteger() const;
    bool flag30() const { return ((m_valueBits >> 30) & 1) != 0; }
};
class BfmeItemDX;
void bfmePush(BfmeItemDX *);
extern void *(__cdecl *Rva008C5D70Alloc)(unsigned);
// The unwind funclet deletes through 0x008A9120, landed as Rva008A9120HeaderedDelete's operator.
class Rva008A9120HeaderedDelete { public:
    static void operator delete(void *p, unsigned n);
};
class Rva008B9C90HeaderedDeleting : public AptValue, public Rva008A9120HeaderedDelete {
public:
    Rva008B9C90HeaderedDeleting();
    char m_unmodelled08[0x24];
    void *operator new(unsigned n) {
        void *raw = Rva008C5D70Alloc(n + 8);
        char *p = (char *)raw + 8;
        bfmePush((BfmeItemDX *)p);
        return p;
    }
};
class BfmeE1242;
class BfmeN1242 { public: void rva008B8E10(int, BfmeE1242 *); };
struct Stack008C8240 {
    int m_count, m_capacity;
    AptValue **m_values;
    __forceinline void pop(int n) {
        for (int i=1; i<=n; ++i) {
            AptValue *v = m_values[m_count-i];
            if (!v->flag30()) v->release();
        }
        m_count -= n;
    }
    __forceinline void push(AptValue *v) {
        m_values[m_count++] = v;
        if (!v->flag30()) v->retain();
    }
};
class AptActionInterpreter
{
public:
	struct LocalContextT;
	static void _FunctionAptActionInitArray(AptActionInterpreter *interpreter, LocalContextT *context);
};

void AptActionInterpreter::_FunctionAptActionInitArray(AptActionInterpreter *interpreter, LocalContextT *)
{
	Stack008C8240 *state = (Stack008C8240 *)interpreter;
    int count = state->m_values[state->m_count-1]->toInteger();
    state->pop(1);
    Rva008B9C90HeaderedDeleting *array = new Rva008B9C90HeaderedDeleting;
    array->retain();
    for (int i=0; i<count; ++i)
        ((BfmeN1242 *)array)->rva008B8E10(i, (BfmeE1242 *)state->m_values[state->m_count-i-1]);
    if (count>0) state->pop(count);
    state->push(array);
    array->release();
}
