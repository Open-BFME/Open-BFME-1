// cl: /DNDEBUG /MD /EHsc

#include "AptValue/Rva00899560Pool.h"
#include "BfmeTracker4310.h"
#include "AptAnimationPoolData.h"

// The Apt allocator-hook pair pointer at VA 0x01337A30, and the Apt GC-root
// registry vector pointer at VA 0x01337810.  Evidence:
// build/report_0x01337A30.md, sections "0x01337A30 -- Apt operator-new/delete
// pair pointer" and "0x01337810 -- the Apt GC root registry vector".
//
// 0x01337A30 holds a POINTER to the two-slot table, not the table: RVA
// 0x0089487A initialises it to 0x01337828, the address of the global operator
// new hook, so pool->m_alloc is *(0x01337828) and pool->m_free is
// *(0x0133782C) (the global operator delete).  Only slot +4 is ever called, at
// 276 sites, e.g. RVA 0x00891B80 (`?release@Rva00891B80@@QAEXXZ`) and RVA
// 0x00891BC0.  The setter RVA 0x00891C40 and clearer RVA 0x00891C50 confirm an
// externally driven API.
//
// 0x01337810 points at a heap-allocated twelve-byte {int capacity; int count;
// void **items;} object built by `??0Gen_008A3070@@QAE@H@Z` at RVA 0x008948BC
// out of this module's bootstrap.  Every Apt value-class constructor appends
// `this` to it in the inlined form `mov esi,[0x1337810]; ebx=[esi]; ecx=esi+4;
// edi=[ecx]; cmp edi,ebx; jl <append>`, and the overflow path clears
// 0x40000000 of the new value's flag word instead of appending -- so the list
// is the GC root list.
//
// Both names are address-derived: the report found no RTTI (the vftable at
// 0x01135D68 has a null COL), no string literal, no export and no ea_evidence
// name row for this library, and it is owned by the Apt library rather than
// GameEngine (docs/naming_evidence.md).  The class spellings are the proven
// shapes already claiming these VAs in targets/game/reverse/dir32_addresses.csv,
// so referencing files need only the variable renamed.

struct BfmeStringPool3AF0
{
    void *m_alloc;
    void (__cdecl *m_free)(void *storage);
};

BfmeStringPool3AF0 *g_rva01337A30AllocPair = 0;
Rva00899560Pool *g_rva01337810GcRoots = 0;
struct Registry008C3F10;
Registry008C3F10 *g_registry01337814 = 0;

// Raw configuration byte at VA 0x0133781D, initially loader-zeroed.
// Bootstrap RVA 0x00894800+0x53/+0x56 copies config+0x4D here. Readers
// separately test nonzero, compare with 1, or copy bit 0 into a bitfield.
// Keep the existing address-qualified name and the full byte representation.
unsigned char flag0133781D = 0;

// The 34-byte store body below writes four independent dwords at retail
// VA 0x013377DC/0x013377E0/0x013377E4/0x013377EC. Each is initially zero;
// data_rows.csv verifies the scalar widths and initial bytes.
int g_bfme1017I = 0;
int g_013377E0 = 0;
int g_013377E4 = 0;
int g_013377EC = 0;

// Retail 0x00891AA0 consumes only the first cdecl stack argument and forwards
// it to the allocator table's second slot. The original name and formal
// parameter count are unknown: no direct or absolute reference survives.
// An unused second formal preserves the retail call/pop/ret instead of VC7.1's
// one-argument tail jump. This is an ABI-compatible codegen view, not an
// identification as a sized delete. See identity_evidence/0x00891aa0.md.
void Rva00891AA0(void *storage, unsigned int)
{
    g_rva01337A30AllocPair->m_free(storage);
}

// Retail RVA 0x00892170, 34 bytes. EA file evidence places this body in Apt.cpp;
// its original function name and the meanings of these globals are unproved.
void Rva00892170Store(int first, int second)
{
    g_bfme1017I = first;
    g_013377E0 = first;
    g_013377E4 = second;
    g_013377EC = 0;
}

struct Rva00892A00First
{
    char m_prefix[0x58];
    void *m_value;
};

struct Rva00892A00Root
{
    Rva00892A00First *m_first;
};

struct Rva00892A00Value
{
    char m_prefix[4];
    unsigned flags;
    char m_middle[0x48];
    void *m_output;
};

struct Rva00892A00Output
{
    char m_prefix[0xc];
    void *m_nested;
};

struct Rva00892A00Nested
{
    char m_prefix[0x1c];
    void *m_first;
    void *m_second;
};

// Layout stand-in for the retail singleton at 0x013377D8; the defining
// spelling is AptInput.cpp's BfmePickWorld1284 (struct -> ?PAU).
struct BfmePickWorld1284
{
    char m_prefix[0x122c];
    Rva00892A00Root *m_root;
};

extern BfmePickWorld1284 *g_bfmeHolderBU;

// ?query@Rva00892A00@@YAXPAPAX0@Z
void __cdecl Rva00892A00Query(void **firstResult, void **secondResult)
{
      BfmePickWorld1284 *holder = g_bfmeHolderBU;
      if (!holder)
          return;

      Rva00892A00Root *root = holder->m_root;
      Rva00892A00First *first = root->m_first;
      Rva00892A00Value *value = (Rva00892A00Value *)first->m_value;
      if (!value)
          goto fail;
      unsigned flags = value->flags;
      unsigned char highFlag = (unsigned char)(flags >> 15);
      if ((flags & 0x3f) != 0x12 || (((unsigned char)~highFlag) & 1) != 0)
          goto fail;

      Rva00892A00Output *output = (Rva00892A00Output *)value->m_output;
      if (firstResult)
      {
          Rva00892A00Nested *nested = (Rva00892A00Nested *)output->m_nested;
          *firstResult = nested->m_first;
      }
      if (secondResult)
      {
          Rva00892A00Nested *nested = (Rva00892A00Nested *)output->m_nested;
          *secondResult = nested->m_second;
      }
      return;

  fail:
      if (firstResult)
          *firstResult = 0;
      if (secondResult)
          *secondResult = 0;
  }

// Retail RVA 0x00894800, 524 bytes: the Apt library bootstrap.  EA file
// evidence (wb1) places it in Apt.cpp; its original name is unproved, so the
// name keeps the address.  WindowManager::init (0x0046C5F0) passes its
// Gen_004659D0 parameter block; a null block selects a default-constructed
// local.  The body installs the default sized-free hook, then allocates the
// GC-root and registry vectors, the manager, tracker, item-table and
// BfmeThingUEW singletons through each class's inline operator new (the
// allocator hook at VA 0x01337828).  Retail's five unwind states call each
// class's out-of-line sized operator delete, a `jmp [TheBfmeFree]` body at
// 0x008917F0 (Gen_008A3070, states 0 and 1), 0x00891700 (Rva008947A0Owner),
// 0x00891750 (Gen_uw_00893e70) and 0x00891690 (BfmeThingUEW); those rows
// are still generated import scaffolds, so the deletes stay declarations
// (identity_evidence/00894800-apt-bootstrap-class-deletes.md).  Class views
// are TU-local: sizes come from the allocation requests, the ctor names
// from the ledger.

typedef unsigned int size_t;

extern void *(*Rva008C5D70Alloc)(unsigned int size);
extern void (*TheBfmeFree)(void *storage, unsigned int size);
extern void (*g_bfmeFreeDWF)(void *storage);

class Gen_004659D0
{
public:
	Gen_004659D0();
	int m_bfmeA;
	int m_bfmeB;
	int m_bfmeC;
	int m_bfmeD;
	int m_bfmeE;
	int m_bfmeF;
	int m_bfmeG;
	int m_bfmeH;
	int m_bfmeI;
	int m_bfmeJ;
	int m_bfmeK;
	int m_bfmeL;
	int m_bfmeM;
	int m_bfmeN;
	int m_bfmeO;
	int m_bfmeP;
	int m_bfmeQ;
	int m_bfmeR;
	int m_bfmeS;
	unsigned char m_bfmeT;
	unsigned char m_bfmeU;
};

struct Rva00893410Block { unsigned short refs, length, capacity, flags; };

// The shared empty EA string block at 0x012D5298 is one global, EA's
// EAStringC::StringDataC g_rva012D5298Empty (defined in
// game/GameEngine/Source/Common/Data/Rva012D5298.cpp).  MSVC mangles the type
// into a global's name, so the reference must carry that exact spelling; the
// TU-local Rva00893410Block view is only reached through a cast.
class EAStringC { public: class StringDataC; };
extern EAStringC::StringDataC g_rva012D5298Empty;
static __forceinline Rva00893410Block *localEmptyString1284() { return (Rva00893410Block *)&g_rva012D5298Empty; }
class BfmeStrVKI {
public:
    BfmeStrVKI(const char *p) { bfmeSetVKI(p); }
    void __declspec(nothrow) bfmeSetVKI(const char *p);
    ~BfmeStrVKI() { Rva00893410Block *p = block; if (--p->refs == 0) g_rva01337A30AllocPair->m_free(p); }
    Rva00893410Block *block;
};

extern BfmeStrVKI g_String012D5140;

extern unsigned char g_bfmeDispatchEnabled1281;

class BfmeSpecXA;
class BfmePoolXA
{
public:
	void bfmeSetupXA(BfmeSpecXA *spec);
};
struct Rva008AE770Stack;
extern Rva008AE770Stack Rva008AE770TheStack;

void bfmeResetAll();
void bfmeAppend(int, int, int);
void bfmeArenaInit(unsigned int);
extern int g_bfme1017H;
void d_008bf100();
void Rva0089BBF0InitGlobals();
struct Rva008A1DF0State;
void *Rva008A1DF0(Rva008A1DF0State *, int);
struct Rva008A1E80State;
void *Rva008A1E80(Rva008A1E80State *, int);

class Gen_008A3070
{
public:
	Gen_008A3070(int capacity);
	static void *operator new(size_t size) { return Rva008C5D70Alloc(size); }
	static void operator delete(void *storage, size_t size);
private:
	int m_capacity, m_count;
	void **m_items;
};

extern Registry008C3F10 *g_registry01337814;

class Rva00893030Manager
{
public:
	Rva00893030Manager() : m_value(0) {}
	void rva00892F00(BfmeElemCU *, int);
	static void *operator new(size_t size) { return Rva008C5D70Alloc(size); }
private:
	int m_value;
};
extern Rva00893030Manager *g_rva00893030Manager;

class Rva008947A0Owner
{
public:
	Rva008947A0Owner();
	static void *operator new(size_t size) { return Rva008C5D70Alloc(size); }
	static void operator delete(void *storage, size_t size);
private:
	int m_fields[6];
};
class BfmeTracker4310;
extern "C" BfmeTracker4310 *__identifier("?g_bfmeTracker4310@@3PAVRva00896AF0Tracker@@A");
#define g_bfmeTracker4310 __identifier("?g_bfmeTracker4310@@3PAVRva00896AF0Tracker@@A")

class Rva00892640Item
{
public:
	Rva00892640Item();
	~Rva00892640Item();
private:
	int m_fields[2];
};
class Gen_uw_00893e70
{
public:
	Gen_uw_00893e70() : m_first(0), m_second(0), m_items(m_storage) {}
	static void *operator new(size_t size) { return Rva008C5D70Alloc(size); }
	static void operator delete(void *storage, size_t size);
private:
	int m_first;
	int m_second;
	Rva00892640Item *m_items;
	Rva00892640Item m_storage[2];
};
extern Gen_uw_00893e70 *g_rva013377F0;		// 0x013377F0, defined in Rva00896470RefHolderSubmit.cpp

struct BfmeThingUEWConfig;
struct BfmeThingUEW
{
	BfmeThingUEW(BfmeThingUEWConfig *config);
	static void *operator new(size_t size) { return Rva008C5D70Alloc(size); }
	static void operator delete(void *storage, size_t size);
	char m_fields[0x12b4];
};

// Retail RVA 0x00891C90, 13 bytes: the default sized-free hook the bootstrap
// stores into TheBfmeFree.  It forwards only the pointer to the free hook at
// VA 0x0133782C; the unused size formal keeps retail's call/pop/ret.
void Rva00891C90(void *storage, unsigned int)
{
	g_bfmeFreeDWF(storage);
}

void Rva00894800(Gen_004659D0 *parameters)
{
	Gen_004659D0 defaults;
	Gen_004659D0 *config = parameters ? parameters : &defaults;

	if (!g_String012D5140.block)
	{
		++localEmptyString1284()->refs;
		g_String012D5140.block = localEmptyString1284();
	}
	g_bfmeDispatchEnabled1281 = config->m_bfmeT;
	flag0133781D = config->m_bfmeU;
	((BfmePoolXA *)&Rva008AE770TheStack)->bfmeSetupXA((BfmeSpecXA *)config);

	if (!TheBfmeFree)
		TheBfmeFree = Rva00891C90;
	g_rva01337A30AllocPair = (BfmeStringPool3AF0 *)&Rva008C5D70Alloc;
	bfmeResetAll();

	g_rva01337810GcRoots = (Rva00899560Pool *)new Gen_008A3070(config->m_bfmeN);
	g_registry01337814 = (Registry008C3F10 *)new Gen_008A3070(config->m_bfmeS);
	((void (__cdecl *)(int))(void *)d_008bf100)(config->m_bfmeO);
	Rva0089BBF0InitGlobals();
	g_rva00893030Manager = new Rva00893030Manager;
	g_bfmeTracker4310 = (BfmeTracker4310 *)new Rva008947A0Owner;
	g_rva013377F0 = new Gen_uw_00893e70;
	BfmeThingUEW *thing = new BfmeThingUEW((BfmeThingUEWConfig *)config);
	g_bfmeHolderBU = (BfmePickWorld1284 *)thing;
	bfmeAppend((int)thing, (int)Rva008A1DF0, (int)Rva008A1E80);
	bfmeArenaInit(0x800);
	g_bfme1017H = 1;
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?d_008bf100@@YAXXZ=?Rva008BF100Initialize@@YAXH@Z")

// ?rva00893410InvokeStrings@@YAXPBDPAD0HZZ
// 00893410, 601B. cdecl varargs: name, output, scope, count, trailing strings.
// Physical contracts: docs/analysis/0x008cf740.md and retail entry through ret+258.
// The fixed nine-argument bfmeAssembleAN pin is a caller's incomplete prototype;
// this body walks trailing arguments from the fourth parameter and is variadic.
// Reused 16-byte string values: vptr+00 flags+04 holder+08 free-next+0C.
// Rva008A9B00RegistryCtor.cpp witnesses the same 16-byte constructor layout.
// Registry VA01337810: capacity+00 count+04 array+08. Free list VA01338478.
// Interpreter VA01338748: count+00 array+08. Allocation callback VA01337828.
// Calls in retail order: 89E680/8930C0/8CC940; alternative 8930C0;
// 89EC50/8A9B00/8927C0; 89E680/8CC940/8CF740/899770.
// EH states 0 and 2 destroy four-byte holders at EBP-98 and EBP-9C.
// EH state 1 (VA01056DAB) calls sized delete 00891A80 with pointer and 16;
// all three unwind predecessors are -1. No semantic class identity inferred.
#include <stdarg.h>

class BfmeStrVKK { public: void bfmeTruncVKK(unsigned n); };
extern void * (__cdecl *Rva008C5D70Alloc)(unsigned);
class Rva008B2EA0Node { public: void append(void *); };
class Rva00899770 { public: void exportString(char *); };
class Rva008CF740Value;
class Rva008CF740 { public: void run(Rva008CF740Value *, Rva008CF740Value *, int); };

class Rva008A9B00 {
public:
    virtual void retain();
    virtual void release();
    bool permanent() const { return ((flags >> 30) & 1) != 0; }
    bool Rva00893670Eligible() const {
        int type = flags & 63;
        return type >= 12 && type <= 19 && !((unsigned char)~(flags >> 15) & 1);
    }
    unsigned flags;
    Rva00893410Block *block;
    Rva008A9B00 *next;
    Rva008A9B00();
    static void *operator new(unsigned n) { return Rva008C5D70Alloc(n); }
    static void operator delete(void *p, unsigned size);
};
struct Rva00893410Registry {
    int capacity, count;
    Rva008A9B00 **values;
    void addOrClear(Rva008A9B00 *v) {
        if (count >= capacity) v->flags &= 0xbfffffff;
        else values[count++] = v;
    }
};
// Retail 0x01337810 is ?g_rva01337810GcRoots@@3PAURva00899560Pool@@A (data_rows.csv,
// Apt/Apt.cpp); g_rva8CD130IdleHook was only a pin.
struct Rva00899560Pool;
extern Rva00899560Pool *g_rva01337810GcRoots;
#define g_rva8CD130IdleHook ( *(Rva00893410Registry **)&g_rva01337810GcRoots )
struct Rva008C3B60Node;
extern Rva008C3B60Node *g_rva01338478NodeHead;
class BfmeNestedBE;
extern BfmeNestedBE *Rva008930C0AptLookup(int);
// Retail's object at 0x01338748 is `struct Rva008AE770Stack` (Rva00C6DCC0StaticInit.cpp
// defines it), and MSVC 7.1 mangles a global's class type 3V for `class` but 3U for
// `struct`, so this must be spelled `struct` to reference ?Rva008AE770TheStack@@3U...
struct Rva008AE770Stack {
    int count, unused;
    Rva008A9B00 **values;
    Rva008A9B00 *top() { return values[count - 1]; }
    Rva00899770 *createString(void *, int, BfmeStrVKI *, int, int, int);
    void push(Rva008A9B00 *v) {
        values[count++] = v;
        if (!v->permanent()) v->retain();
    }
};

class Rva008A0C20DwordSlot { public: void set(int); };
struct BfmePickWorld1284;

// Retail 00893670..0089379D; INT3 before entry and after final RET.
// An optional name resolves an Apt value before setting the holder slot.
bool Rva00893670(const char *name)
{
    if (name == 0) {
        ((Rva008A0C20DwordSlot *)(*(char **)&g_bfmeHolderBU))->set(0);
        return true;
    }
    BfmeStrVKI value(name);
    Rva008A9B00 *found = (Rva008A9B00 *)Rva008AE770TheStack.createString(
        Rva008930C0AptLookup(0), 0, &value, 1, 1, 0);
    if (found == 0) return false;
    if (!found->Rva00893670Eligible()) return false;
    ((Rva008A0C20DwordSlot *)(*(char **)&g_bfmeHolderBU))->set((int)found);
    return true;
}

static __forceinline Rva008A9B00 *createValue() {
    Rva008A9B00 *value = (*(Rva008A9B00 **)&g_rva01338478NodeHead);
    if (value) {
        (*(Rva008A9B00 **)&g_rva01338478NodeHead) = value->next;
        g_rva8CD130IdleHook->addOrClear(value);
        if (value->block != localEmptyString1284())
            ((BfmeStrVKK *)&value->block)->bfmeTruncVKK(0);
        return value;
    }
    return new Rva008A9B00;
}

void rva00893410InvokeStrings(const char *name, char *output, const char *scope, int count, ...)
{
    Rva008A9B00 *arguments[32];
    void *receiver;
    int i = 0;
    if (scope) {
        BfmeStrVKI value(scope);
        receiver = Rva008AE770TheStack.createString(Rva008930C0AptLookup(0), 0, &value, 1, 1, 0);
    } else receiver = Rva008930C0AptLookup(0);
    int total = count;
    va_list args;
    va_start(args, count);
    for (; i < total; ++i) {
        Rva008A9B00 *value = createValue();
        arguments[i] = value;
        ((Rva008B2EA0Node *)value)->append(va_arg(args, void *));
    }
    va_end(args);
    for (; i < 32; ++i) arguments[i] = 0;
    for (int j = total - 1; j >= 0; --j) Rva008AE770TheStack.push(arguments[j]);
    BfmeStrVKI functionName(name);
    Rva00899770 *function = Rva008AE770TheStack.createString(receiver, 0, &functionName, 1, 1, 0);
    ((Rva008CF740 *)&Rva008AE770TheStack)->run((Rva008CF740Value *)receiver, (Rva008CF740Value *)function, total);
    if (output) ((Rva00899770 *)Rva008AE770TheStack.top())->exportString(output);
    Rva008A9B00 *top = Rva008AE770TheStack.top();
    if (!top->permanent()) top->release();
    --Rva008AE770TheStack.count;
}

class Rva00896060Owner { public: ~Rva00896060Owner(); };
class Rva008A2CF0Owner { public: ~Rva008A2CF0Owner(); };
class Rva008A30A0Object { public: void clear(); };
class Rva008C6220ScoreBuffers { public: void clear(); };

class Rva00894110Call { public: void dispatch(); };

extern void bfmeGoDWG();
void bfmeCall936F(int);

extern void rva00897360(bool);
void AptValueShutdown(int);
extern void d_008acac0();
extern void rva008B8B80ReleaseAll();
extern void rva008B61D0ReleaseGlobals();
extern void rva008A4630ReleaseGlobals();
extern void rva008A47B0ReleaseGlobals();
extern void bfmeGo1062B();
extern void rva008A48D0ReleaseGlobals();
extern void bfmeGo1083A();
extern void bfmeGo1082C();
extern void bfmeGo1082B();
extern void rva008B2BD0ReleaseGlobals();
extern void rva008A98B0ReleaseAll();
extern void Rva008A4AA0Invoke();
extern void Rva00898D60Invoke();
extern void bfmeClearHash3AF0();

class Rva00894350SizedDeleting { public: virtual ~Rva00894350SizedDeleting(); };
#define POOL_DELETE static void operator delete(void *p, unsigned n) { TheBfmeFree(p, n); }
class Rva00896060Delete { public: ~Rva00896060Delete() { ((Rva00896060Owner *)this)->~Rva00896060Owner(); } POOL_DELETE char pad[4]; };
class Rva00894110Delete { public: ~Rva00894110Delete() { ((Rva00894350SizedDeleting *)this)->Rva00894350SizedDeleting::~Rva00894350SizedDeleting(); } POOL_DELETE char pad[0x1c]; };
class Rva008A2CF0Delete { public: ~Rva008A2CF0Delete() { ((Rva008A2CF0Owner *)this)->~Rva008A2CF0Owner(); } POOL_DELETE char pad[0x12b4]; };
class Rva008A30A0Delete { public: ~Rva008A30A0Delete() { ((Rva008A30A0Object *)this)->clear(); } POOL_DELETE char pad[0xc]; };

// ?dup_00894A90@@YAXH@Z
// Open BFME 2: Code/Libraries/Source/Apt/AptShutdownRva006CFAB0.cpp.
void dup_00894A90(int mode)
{
	bfmeGoDWG();
	((AptAnimationPoolData *)(*(char **)&g_bfmeHolderBU))->PreDestroy();
	bfmeCall936F(1);

	void *zero = 0;
	delete g_bfmeTracker4310;
	delete (Rva00896060Delete *)g_rva00893030Manager;
	delete (Rva00894110Delete *)g_rva013377F0;

	AptValueShutdown(mode);
	rva008B8B80ReleaseAll();
	rva008B61D0ReleaseGlobals();
	rva008A4630ReleaseGlobals();
	rva008A47B0ReleaseGlobals();
	bfmeGo1062B();
	rva008A48D0ReleaseGlobals();
	bfmeGo1083A();
	bfmeGo1082C();
	bfmeGo1082B();
	rva008B2BD0ReleaseGlobals();
	d_008acac0();
	rva008A98B0ReleaseAll();
	Rva008A4AA0Invoke();
	rva00897360(true);
	Rva00898D60Invoke();

	g_rva01337810GcRoots->rva008A30C0();

	delete (Rva008A2CF0Delete *)(*(char **)&g_bfmeHolderBU);
	(*(char **)&g_bfmeHolderBU) = 0;
	delete (Rva008A30A0Delete *)g_registry01337814;

	Rva00893410Block *data = g_String012D5140.block;
	g_registry01337814 = 0;
	--data->refs;
	if (data->refs == 0) {
		g_rva01337A30AllocPair->m_free(data);
	}
	++localEmptyString1284()->refs;
	g_String012D5140.block = localEmptyString1284();
	bfmeClearHash3AF0();

	g_rva01337810GcRoots->rva008A30C0();
	delete (Rva008A30A0Delete *)g_rva01337810GcRoots;

	g_rva01337810GcRoots = 0;
	g_rva01337A30AllocPair = 0;
	((Rva008C6220ScoreBuffers *)&Rva008AE770TheStack)->clear();
	g_bfme1017H = 0;
}

// 00894A10 destroys the vector at +4, then clears the list at +0.
BfmeTracker4310::~BfmeTracker4310()
{
}

extern int g_bfme1017I;

extern int g_rva00891FA0Ready;
extern int g_rva00891FA0Value;
extern unsigned char g_rva0133780C;

void Rva00894380();
extern void d_00891fa0();
extern "C" void __cdecl __identifier("?rva00896710@BfmeTracker4310@@QAEXXZ")();
extern "C" void __identifier("?rva00897470@@YAX_N@Z")() throw(...);
class Gen_008C6BC0 { public: void bfmeReset(); };
class Rva008A1940Queue { public: void flush(); };
class BfmeSlotDispatcher1281 { public: void bfmeFlushSlots1289(); };
class BfmeFilterWalk1236 { public: void bfmeFilterWalk1236(); };

class Rva00896710Call { public: void method(); };
typedef void (Rva00896710Call::*TrackerCall)();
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
        ((AptAnimationPoolData *)reinterpret_cast<char *>(g_bfmeHolderBU))->tickIntervalTimers(interval);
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
    g_rva00893030Manager->rva00892F00(&entries[0].m_handle, 96);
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
    ((Gen_008C6BC0 *)&Rva008AE770TheStack)->bfmeReset();
    g_rva01337810GcRoots->rva008A30C0();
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
