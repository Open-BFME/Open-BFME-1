#include "Rva89ACB0Holder.h"

#include <math.h>
#include <string.h>

extern "C" int __cdecl _strcmpi(const char *, const char *);
extern "C" void *__cdecl memcpy(void *, const void *, unsigned);
#pragma intrinsic(memcpy)

struct AptStringHeader
{
	unsigned short m_refs;
	unsigned short m_length;
	unsigned short m_capacity;
	unsigned short m_unknown06;
	__forceinline const char *text() const { return (const char *)(this + 1); }
};

struct BfmeStringData3AF0
{
	unsigned short m_refCount, m_length, m_capacity, m_flags;
};
struct BfmeStringPool3AF0
{
	void *m_alloc;
	void (__cdecl *free)(void *);
};
// Retail 0x012D5298 is ?g_rva012D5298Empty@@3VStringDataC@EAStringC@@A
// (data_rows.csv, Common/Data/Rva012D5298.cpp); g_bfmeDefaultString1284 was only a pin.
class EAStringC
{
public:
	class StringDataC;
	~EAStringC();
	EAStringC &TrimRight(const char *);
	int Find(char c, int start);              // 0x0089E230
	int rva0089EEF0(int start, int count);
	// UTF-8 slices, retail 0x0089FAC0 (ret 8) and 0x0089FBC0 (ret 12).
	EAStringC utf8Suffix0089FAC0(int start) const;
	EAStringC utf8Mid0089FBC0(int start, int count) const;

private:
	StringDataC *m_pData;
};
extern EAStringC::StringDataC g_rva012D5298Empty;
#define g_bfmeDefaultString1284 ( *(BfmeStringData3AF0 *)&g_rva012D5298Empty )
extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;
extern void *(__cdecl *Rva008C5D70Alloc)(unsigned);

class BfmeStrVKI
{
public:
	BfmeStrVKI(const char *text) { bfmeSetVKI(text); }
	void bfmeSetVKI(const char *text);
	BfmeStrVKI() : m_data((AptStringHeader *)&g_rva012D5298Empty) { ++m_data->m_refs; }
	BfmeStrVKI(const BfmeStrVKI &other) : m_data(other.m_data) { ++m_data->m_refs; }
	__forceinline BfmeStrVKI &operator=(const BfmeStrVKI &other)
	{
		++other.m_data->m_refs;
		AptStringHeader *old = m_data;
		if (--old->m_refs == 0)
			g_rva01337A30AllocPair->free(old);
		m_data = other.m_data;
		return *this;
	}
	__forceinline ~BfmeStrVKI()
	{
		AptStringHeader *data = m_data;
		--data->m_refs;
		if (data->m_refs == 0)
			g_rva01337A30AllocPair->free(data);
	}
	__forceinline bool is(const char *text) const { return _strcmpi(m_data->text(), text) == 0; }

	AptStringHeader *m_data;
};

// ?run@Rva008CCED0BytecodeRunner@@QAEPAEPAX0H@Z
// Bytecode runner with a local execution context and balanced value stacks.

class Rva008CCED0BytecodeRunnerValue
{
public:
	virtual void addRef();
	virtual void release();
	// ?maxRefCountHit@Rva008CCED0BytecodeRunnerValue@@QBE_NXZ absent-from-retail
	bool maxRefCountHit() const
	{
		return ((m_flags >> 30) & 1) != 0;
	}

	unsigned m_flags;
};

class Rva008CCED0BytecodeRunner;
struct Rva008CCED0BytecodeRunnerExecContext
{
	unsigned char *m_cursor;
	int m_unknown04;
	Rva008CCED0BytecodeRunnerValue *m_heldValue;
	unsigned char *m_end;
	Rva008CCED0BytecodeRunnerValue *m_created;
	bool m_stopped;
};

typedef void (__cdecl *Rva008CCED0BytecodeRunnerOpcode)(Rva008CCED0BytecodeRunner *, Rva008CCED0BytecodeRunnerExecContext *);

#define g_bfmeR1226Opcodes g_Va012D5A68
#define g_rva8CCED0RouteMarker g_Va01338700
extern Rva008CCED0BytecodeRunnerOpcode g_bfmeR1226Opcodes[];
extern int g_rva8CCED0RouteMarker;
class AptValue;
extern AptValue *g_bfmeFallbackDB;

// Native 0x008A30C0 consumes the existing registry receiver, no stack args.
#include "AptValue/Rva00899560Pool.h"

class Rva8CCED0IdleHook
{
public:
	int m_unused;
	int m_enabled;
	// ?run@Rva8CCED0IdleHook@@QAEXXZ absent-from-retail
	void run() { ((Rva00899560Pool *)this)->rva008A30C0(); }
};

// The free list at 0x01338478 holds Apt string values.
struct Rva008C3B60Node;
extern Rva008C3B60Node *g_rva01338478NodeHead;

class Rva00899770;
class Rva8CD130Value;
class Rva008AE770Stack
{
public:
	int m_count;
	int m_unknown04;
	Rva8CD130Value **m_entries;
	Rva00899770 *createString(void *, int, BfmeStrVKI *, int, int, int);
	Rva00899770 *createStringFrom(void *const &value, int const &scope, BfmeStrVKI *name, int a, int b, int c)
	{
		return createString(value, scope, name, a, b, c);
	}
	Rva00899770 *createStringFrom(void *const &value, void *const &scope, BfmeStrVKI *name, int a, int b, int c)
	{
		return createString(value, (int)scope, name, a, b, c);
	}
};

class BfmeA1232
{
public:
	void bfmePop1232(int count);
};

class Rva008CCED0BytecodeRunner
{
public:
	unsigned char *run(void *code, void *value, int limit);
	// ?makeValue@Rva008CCED0BytecodeRunner@@QAEPAVRva008CCED0BytecodeRunnerValue@@PAV2@HPAXHHH@Z absent-from-retail
	Rva008CCED0BytecodeRunnerValue *makeValue(Rva008CCED0BytecodeRunnerValue *value, int zero, void *marker, int one1, int one2, int zero2)
	{
		return (Rva008CCED0BytecodeRunnerValue *)((Rva008AE770Stack *)this)->createString(value, zero, (BfmeStrVKI *)marker, one1, one2, zero2);
	}
	// ?popValues@Rva008CCED0BytecodeRunner@@QAEXH@Z absent-from-retail
	void popValues(int count) { ((BfmeA1232 *)this)->bfmePop1232(count); }

	// ?pushValue@Rva008CCED0BytecodeRunner@@QAEXPAVRva008CCED0BytecodeRunnerValue@@@Z absent-from-retail
	void pushValue(Rva008CCED0BytecodeRunnerValue *value)
	{
		m_stack[m_count++] = value;
		if (!value->maxRefCountHit())
			value->addRef();
	}

	int m_count;
	int m_unused;
	Rva008CCED0BytecodeRunnerValue **m_stack;
	char m_gap0c[0x24];
	int m_ownedCount;
	int m_ownedCapacity;
	Rva008CCED0BytecodeRunnerValue **m_ownedValues;
	char m_gap3c[0x40];
	int m_stop;
	int m_savedStackBase;
};

// ?run@Rva008CCED0BytecodeRunner@@QAEPAEPAX0H@Z
unsigned char *Rva008CCED0BytecodeRunner::run(void *code, void *valueArgument, volatile int limit)
{
	unsigned char *start = (unsigned char *)code;
	if (limit == -1)
	{
		m_ownedValues[m_ownedCount++] = (Rva008CCED0BytecodeRunnerValue *)valueArgument;
		((Rva008CCED0BytecodeRunnerValue *)valueArgument)->addRef();
	}
	Rva008CCED0BytecodeRunnerValue *value = (Rva008CCED0BytecodeRunnerValue *)valueArgument;

	int zero = 0;
	Rva008CCED0BytecodeRunnerExecContext execute;
	execute.m_unknown04 = (int)value;
	execute.m_heldValue = (Rva008CCED0BytecodeRunnerValue *)zero;
	execute.m_cursor = start;
	execute.m_end = (unsigned char *)zero;
	execute.m_created = makeValue(value, zero, &g_rva8CCED0RouteMarker, 1, 1, zero);
	execute.m_stopped = (bool)zero;
	volatile int oldStackBase = m_savedStackBase;
	int bound;
	int count;
	m_savedStackBase = m_count;
	if (m_stop != zero)
		goto reloadBound;
loop:
	if (execute.m_end != (unsigned char *)zero && execute.m_cursor == execute.m_end)
	{
		execute.m_heldValue->release();
		execute.m_heldValue = (Rva008CCED0BytecodeRunnerValue *)zero;
		execute.m_end = (unsigned char *)zero;
	}
	{
		unsigned opcode = *execute.m_cursor++;
		bound = limit;
		if (execute.m_stopped)
			goto cleanup;
		if (bound >= zero && execute.m_cursor - start > bound)
			goto pushFallback;
		if (opcode == (unsigned)zero)
			goto nullOpcode;
		g_bfmeR1226Opcodes[opcode](this, &execute);
		if (m_stop == zero)
			goto loop;
	}
reloadBound:
	bound = limit;
cleanup:
	{
		count = m_count;
		if (bound >= zero && count > m_savedStackBase)
		{
			popValues(count - m_savedStackBase - 1);
			goto finishCleanup;
		}
		goto unboundedCleanup;
nullOpcode:
		if (bound < zero)
			goto cleanup;
pushFallback:
		pushValue((Rva008CCED0BytecodeRunnerValue *)g_bfmeFallbackDB);
		goto cleanup;
unboundedCleanup:
		if (count > m_savedStackBase)
			popValues(count - m_savedStackBase);
	}

finishCleanup:
	m_savedStackBase = oldStackBase;

	if (bound == -1)
	{
		m_ownedValues[m_ownedCount - 1]->release();
		--m_ownedCount;
	}

	int finalCount = *(unsigned *)&m_count;
	if ((finalCount == zero || (finalCount == 1 && m_stack[m_count - 1] == (Rva008CCED0BytecodeRunnerValue *)g_bfmeFallbackDB)) &&
		((Rva8CCED0IdleHook *)g_rva01337810GcRoots)->m_enabled != zero)
		((Rva8CCED0IdleHook *)g_rva01337810GcRoots)->run();

	return execute.m_cursor;
}

// Older callers still use the retired dump name.
#pragma comment(linker, "/alternatename:?d_008cced0@@YAXXZ=?run@Rva008CCED0BytecodeRunner@@QAEPAEPAX0H@Z")


// AptActionInterpreter::_FunctionAptActionImplementsOp (0x008CF030): the
// "implements" instruction. It collects the prototype of every interface on the
// stack, makes one where an interface has none yet, and hands the array to the
// object on top of the stack.
//
// Evidence for the name: the retail opcode table at 0x012D5A68 holds this
// address at index 44. The same table has LessThan at 15 and Random at 48, and
// BFME 2 lists ImplementsOp under 44 with the same loop.

// Retail 0x012D5298 is ?g_rva012D5298Empty@@3VStringDataC@EAStringC@@A
// (data_rows.csv, Common/Data/Rva012D5298.cpp); g_bfmeDefaultString1284 was only a pin.

class AptScratchString
{
public:
	AptScratchString() : m_data(&g_bfmeDefaultString1284) { ++m_data->m_refCount; }
	~AptScratchString()
	{
		BfmeStringData3AF0 *old = m_data;
		if (--old->m_refCount == 0)
			g_rva01337A30AllocPair->free(old);
	}

private:
	BfmeStringData3AF0 *m_data;
};

class BfmeTab1024
{
public:
	int bfmeFind1024(int key);
};
struct AptStringData;
struct Rva008C5A60Timeline;
struct StringHandle008C8840;
class AptPrototypeLink;
class Rva008CAAE0String;
#include "AptValue.h"

// What AptValue's subclasses keep behind its eight bytes, as the handlers in
// this file read it: the payload at +8, the string object at +0x20 (0x008CA3A0
// and 0x008CAAE0 both read it) and the timeline at +0x50. Reached by cast.
class Rva008CA3A0ValueView : public AptValue
{
public:
	Rva008CAAE0String &string()
	{
		int type = m_flags & 63;
		return *(Rva008CAAE0String *)((char *)(type == 1 ? this : m_stringObject) + 8);
	}
	Rva008CA3A0ValueView *stringValue() { return getType() == 1 ? this : m_stringObject; }
	AptStringData *stringData() { return m_string; }
	__forceinline const StringHandle008C8840 &text() const
	{
		return *(const StringHandle008C8840 *)&(getType() == 1 ? this : m_stringObject)->m_string;
	}

	// Table slots past AptValue's sixteen, as the subclasses here extend it.
	virtual void consumeArray(AptPrototypeLink **items, int count);
	virtual void slotAt44();
	virtual bool slotAt48(int);

	union
	{
		int m_index;
		AptStringData *m_string;
		BfmeTab1024 m_08;
	};
	char m_pad0C[0x20 - 0x0c];
	Rva008CA3A0ValueView *m_stringObject;
	char m_pad24[0x50 - 0x24];
	Rva008C5A60Timeline *m_timeline;
};
// The same cast for every site.
__forceinline Rva008CA3A0ValueView *fields(AptValue *value) { return (Rva008CA3A0ValueView *)value; }
__forceinline const Rva008CA3A0ValueView *fields(const AptValue *value) { return (const Rva008CA3A0ValueView *)value; }

class AptPrototypeLink
{
public:
	virtual void addRef();
	virtual void release();
	virtual void slot2();
	virtual void slot3();
	virtual void slot4();
	virtual bool tagged();

	// Bit 0 of the link marks a value that answers true to tagged().
	AptPrototypeLink *next() const
	{
		unsigned link = m_nextTagged;
		link &= ~1u;
		return (AptPrototypeLink *)link;
	}
	void setNext(AptPrototypeLink *list)
	{
		AptPrototypeLink *old = next();
		if (list)
			list->addRef();
		if (old)
			old->release();
		if (list == 0)
			m_nextTagged = (unsigned)list;
		else
			m_nextTagged = list->tagged() == 1 ? (unsigned)list | 1 : (unsigned)list;
	}

	char m_gap04[8];
	unsigned m_nextTagged;
};

class BfmeItemDX;
void bfmePush(BfmeItemDX *object);

class Rva008CAAE0Instance;
// Apt's dispatch table at VA 0x012D5A68 points to this body from slot 105.
// Opcode 0x69 is ActionExtends in the SWF bytecode, which fits what the body does;
// no retail string names the function, so the source name remains address-derived.
// It creates an object, gives each of the top two stack values a 0x1C-byte
// holder if it has none, stores the object in the lower value and the upper
// value's holder in the object, and pops both values.

class Rva8D0D80String;
class Rva8D0D80Value
{
public:
	virtual void addRef();
	virtual void release();
	virtual void slot2();
	virtual void slot3();
	virtual void slot4();
	virtual void slot5();
	void getName(Rva8D0D80String *name);
	int toInteger();
	unsigned int m_flags;
};

class Rva8D0D80Result;
extern "C" void __identifier("?_createObject@AptActionInterpreter@@QAEPAVAptObject@@PAVAptValue@@0PBVEAStringC@@H_N@Z")() throw(...);
class Rva8D0D80State
{
public:
	__forceinline Rva8D0D80Result *create(void *const &a1, void *const &a2, void *a3, int a4, int a5)
	{
		union { void (*symbol)(); Rva8D0D80Result * (Rva8D0D80State::*member)(void *, void *, void *, int, int); } call;
		call.symbol = &__identifier("?_createObject@AptActionInterpreter@@QAEPAVAptObject@@PAVAptValue@@0PBVEAStringC@@H_N@Z");
		return (this->*call.member)(a1, a2, a3, a4, a5);
	}
	int m_count;
	int m_unused;
	Rva8D0D80Value **m_stack;
};

struct Rva8D0D80Context
{
	void *m_zero;
	void *m_owner;
	void *m_scope;
};

class Gen_008C5E80
{
public:
	bool bfmeIsKind(void) const;
	int m_bfmeHead;
	unsigned int m_bfmeBits;
};

class BfmeTaggedItem
{
public:
	virtual void bfmeSlot0();
	virtual void bfmeSlot1();
	virtual void bfmeSlot2();
	virtual void bfmeSlot3();
	virtual void bfmeSlot4();
	virtual char bfmeKind();
};

class Rva89ACB0Holder;

class Gen_00899320
{
public:
	// The low bit of the stored pointer is a flag.
	__forceinline Rva89ACB0Holder *getHeld() const
	{
		unsigned int held = m_bfmeTagged;
		held &= ~1U;
		return (Rva89ACB0Holder *)held;
	}
	void bfmeSet(BfmeTaggedItem *value);
	int m_bfmeFields[3];
	unsigned int m_bfmeTagged;
};

class Gen_008992C0
{
public:
	void bfmeSet(BfmeTaggedItem *value);
	int m_bfmeFields[2];
	unsigned int m_bfmeTagged;
};

class Rva008D1CA0ValueView
{
public:
	virtual void addRef();
	virtual void release();
	virtual void slot08();
	virtual void slot0C();
	virtual void slot10();
	virtual void slot14();
	virtual Gen_00899320 *slot18();
	virtual void slot1C();
	virtual void slot20(int);
	virtual void slot24();
	virtual void slot28();
	virtual void slot2C();
	virtual void slot30();
	virtual void slot34();
	virtual void slot38();
	virtual void slot3C();
	virtual void slot40(unsigned int *, int);
};

class Rva008D1CA0ResultView
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0C();
	virtual void slot10();
	virtual void slot14();
	virtual Gen_008992C0 *slot18();
};

// 0x0089C860 is the one body of this constructor; its row names it initialize().
#pragma comment(linker, "/alternatename:??0Rva0089C860State@@QAE@H@Z=?initialize@Rva0089C860State@@QAEPAV1@H@Z")

// The holder cleanup passes 0x1c to the headered delete at 0x00897590.

typedef char CheckHolderSize[sizeof(Rva89ACB0Holder) == 0x1c ? 1 : -1];

extern char g_rva8D0D80CreateTag;
extern void *(__cdecl *Rva008C5D70Alloc)(unsigned int bytes);

void rva008D1CA0(Rva8D0D80State *state, Rva8D0D80Context *context)
{
	Rva8D0D80Value *top = state->m_stack[state->m_count - 1];
	Rva8D0D80Value *under = state->m_stack[state->m_count - 2];
	Rva008D1CA0ValueView *topView = (Rva008D1CA0ValueView *)top;
	Rva008D1CA0ValueView *underView = (Rva008D1CA0ValueView *)under;
	Rva8D0D80Result *created = state->create(context->m_owner, context->m_scope,
		&g_rva8D0D80CreateTag, 0, 0);

	if (created != 0 && ((Gen_008C5E80 *)top)->bfmeIsKind() &&
		((Gen_008C5E80 *)under)->bfmeIsKind())
	{
		Rva89ACB0Holder *topHeld;
		Rva89ACB0Holder *underHeld;
		topHeld = topView->slot18()->getHeld();
		underHeld = underView->slot18()->getHeld();
		if (topHeld == 0)
		{
			topHeld = new Rva89ACB0Holder((BfmeHeld99CB0 *)top);
			topView->slot18()->bfmeSet((BfmeTaggedItem *)topHeld);
		}
		if (underHeld == 0)
		{
			underHeld = new Rva89ACB0Holder((BfmeHeld99CB0 *)under);
			underView->slot18()->bfmeSet((BfmeTaggedItem *)underHeld);
		}

		topView->slot20(1);
		underView->slot20(1);
		underView->slot18()->bfmeSet((BfmeTaggedItem *)created);
		((Rva008D1CA0ResultView *)created)->slot18()->bfmeSet((BfmeTaggedItem *)topHeld);
		unsigned int *holderSlot = (unsigned int *)Rva008C5D70Alloc(4);
		*holderSlot = (unsigned int)topHeld;
		underView->slot40(holderSlot, 1);
	}

	for (int index = 1; index <= 2; ++index)
	{
		Rva8D0D80Value *old = state->m_stack[state->m_count - index];
		if (!((unsigned char)(old->m_flags >> 30) & 1))
			old->release();
	}
	state->m_count -= 2;
}
struct AptObjectHash;

struct AptValueMethods
{
	virtual void addRef();
	virtual void release();
	virtual void slot08();
	virtual void slot0C();
	virtual void slot10();
	virtual unsigned char slot14();
	virtual AptObjectHash *getHash();
	virtual void slot1C();
	virtual void setHasClass(int hasClass);
	virtual void slot24();
	virtual void slot28();
	virtual void slot2C();
	virtual void slot30();
	virtual void slot34();
	virtual void slot38();
	virtual void slot3C();
	virtual void setValues(void *values, int count);
	virtual unsigned *getValues(int *count);
};

// A pointer whose low bit marks one kind of target (Bfme5TaggedSetters.cpp).
struct AptTaggedObjectPtr
{
	__forceinline void set(AptValueMethods *&value)
	{
		AptValueMethods *previous = (AptValueMethods *)(m_bits & ~1u);
		if (value)
			value->addRef();
		if (previous)
			previous->release();
		if (!value)
			m_bits = 0;
		else
		{
			if (value->slot14() == 1)
				value = (AptValueMethods *)((unsigned)value | 1);
			m_bits = (unsigned)value;
		}
	}
	unsigned m_bits;
};
struct AptObjectHash
{
	unsigned char m_unknown00[0x0c];
	AptTaggedObjectPtr m_prototype;
};

struct AptCreatedObject : AptValueMethods
{
	unsigned char undefined() const { return (unsigned char)~(m_flags >> 15) & 1; }
	bool marked() const { return ((unsigned char)(m_flags >> 30) & 1) != 0; }
	__forceinline bool isInteger() const { return (m_flags & 0x3f) == 7 && !undefined(); }
	__forceinline bool isFloat() const { return (m_flags & 0x3f) == 6 && !undefined(); }
	__forceinline bool isObject() const { return (m_flags & 0x3f) == 0x1b && !undefined(); }
	__forceinline bool isScriptFunction() const { return (m_flags & 0x3f) == 10 && !undefined(); }

	unsigned m_flags;
	unsigned char m_unknown08[0x10 - 0x08];
	AptTaggedObjectPtr m_prototype;
	unsigned char m_unknown14[0x1c - 0x14];
	unsigned m_state;
};

struct AptOperandStack
{
	__forceinline void pop()
	{
		m_values[m_count - 1]->Release();
		--m_count;
	}
	int m_count;
	int m_capacity;
	AptValue **m_values;
};

class AptObject;

struct Rva8CD490Holder;
class Rva8CCCE0Value
{
public:
	virtual void addRef();
	virtual void release();
	unsigned m_flags;
	char m_gap[0x44];
	union
	{
		Rva8CD490Holder *m_holder;
		Rva8CCCE0Value *m_4C;
	};
};

class AptActionInterpreter
{
public:
	struct LocalContextT
	{
		const unsigned char *m_pc;
		Rva008CAAE0Instance *m_owner;
		void *m_scope;
	};

	static void _FunctionAptActionEnd(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionAptActionCallMethod(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionAptActionInitArray(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionAptActionInitObject(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionRva008CDC00(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionRva008C7500(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionAptActionEquals2(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionAptActionToNumber(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionRva008CAC20(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionAptActionCallFunction(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionAptActionTry(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionAptActionNewMethod(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionAptActionNewObject(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionAptActionWith(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionAptActionSetTarget(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionAptActionSetTarget2(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionAptActionStopDragMovie(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionAptActionStartDragMovie(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionAptActionToggleQuality(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionAptActionStopSounds(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionAptActionWaitForFrame(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionAptActionGotoLabel(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionRva008C6E20(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionRva008C6EE0(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionRva008C7060(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionRva008C6FA0(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionAptActionEquals(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionAptActionLessThan(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionRva008C72D0(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionRva008C73B0(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionRva008C7BF0(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionAptActionRandom(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionRva008C8160(AptActionInterpreter *interpreter, LocalContextT *context);
	static void rva008C8350StackBuiltin(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionAptActionSwap(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionAptActionBitAnd(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionAptActionBitOr(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionAptActionBitXor(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionAptActionBitLShift(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionAptActionBitRShift(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionRva008CA3A0(AptActionInterpreter *, LocalContextT *);
	static void _FunctionAptActionGotoFrame(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionAptActionStoreRegister(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionAptActionPush(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionRva008CB3C0(AptActionInterpreter *interpreter, LocalContextT *context);
	static void _FunctionRva008CAAE0(
		AptActionInterpreter *interpreter, LocalContextT *context);

	static void _FunctionAptActionImplementsOp(
		AptActionInterpreter *interpreter, LocalContextT *context);
	AptValue *At(int index) { return m_stack.m_values[m_stack.m_count - index - 1]; }
	void popValues(int count) { ((BfmeA1232 *)this)->bfmePop1232(count); }
	AptObject *_createObject(AptValue *context, AptValue *with, const EAStringC *className, int nParams,
	                         bool runConstructor);

private:
	__forceinline AptCreatedObject *object(int n) { return (AptCreatedObject *)m_stack.m_values[m_stack.m_count - n]; }
	__forceinline AptValue *value(int n) { return m_stack.m_values[m_stack.m_count - n]; }

	AptOperandStack m_stack;
	unsigned char m_unknown0C[0x30 - 0x0c];
	AptOperandStack m_constructed;
	char m_unknown3C[0x54 - 0x3c];
	AptValue **m_registers54;
	AptValue **m_registers58;
	char m_pad5C[4];
	AptValue **m_constants;

	void push(AptValue *value)
	{
		m_stack.m_values[m_stack.m_count++] = value;
		if (!value->GetMaxRefCountHit())
			value->AddRef();
	}
};

// ?_FunctionAptActionTry@AptActionInterpreter@@SAXPAV1@PAULocalContextT@1@@Z

struct Rva8CF1B0StringBlock { unsigned short m_refs; };

// The Apt allocator-hook pair pointer at VA 0x01337A30, defined once by
// game/Libraries/Source/Apt/Apt.cpp.  Slot +4 is the deallocator this TU calls;
// the view below is the TU-local spelling of that second slot.
extern struct BfmeStringPool3AF0 *g_rva01337A30AllocPair;

struct Rva01337A30PoolView
{
	void *m_alloc;
	void (__cdecl *m_free)(void *storage);
};

class Rva8CF1B0Value
{
public:
	virtual void addRef();
	virtual void release();
	unsigned m_flags;
};

// Retail 0x008CCED0 is the matched Rva008CCED0BytecodeRunner::run above.

class BfmeR1226
{
public:
};

class Rva8CD130String;
// 0x008CC690 has no converted body yet: symbols.csv names it as the Apt stack
// append helper this TU's interpreter calls, and the retail bytes are already
// in the link as the gen-dump row ?d_008cc690@@YAXXZ (687 B,
// game/gen_asm/d_008cb600.asm). The body is thiscall with six stack
// arguments (it reads context/scope/name/value and the three flags at
// [esp+0x10..0x40] and leaves a plain ret), which is exactly the call shape
// the two sites below emit: push value, name, scope, context and the three
// ints, this in ecx. Bind the ledger name to the retail body rather than
// inventing a second definition; alias_guard compares both pins at
// 0x008CC690 and sees one body. This links the interpreter; it is not
// conversion progress for the helper itself.
#pragma comment(linker, "/alternatename:?append@Rva8CD130State@@QAEXPAX0PAVRva8CD130String@@PAVRva8CD130Value@@HHH@Z=?assignNamed@Rva008CC690State@@QAE_NPAVValue008CC690@@PAXPAVBfmeStrVKI@@0HHH@Z")

class Rva8CD130State
{
public:
	int m_count;
	int m_unused;
	Rva8CD130Value **m_stack;
	void append(void *context, void *scope, Rva8CD130String *name,
		Rva8CD130Value *value, int a, int b, int c);
};

class Rva8CF1B0State
{
public:
	void addSegment(void *data, void *context, int size);
	void append(void *context, void *scope, BfmeStrVKI *name,
		Rva8CF1B0Value *value, int a, int b, int c);
	void popValues(int count);
	unsigned m_count;
	int m_unused04;
	Rva8CF1B0Value **m_stack;
	char m_gap0c[0x4c];
	Rva8CF1B0Value **m_slots;
	char m_gap5c[0x20];
	Rva8CF1B0Value *m_pending;
};

struct Rva8CF1B0Cursor { unsigned char *m_position; void *m_context; };
struct Rva8CF1B0Record
{
	unsigned m_firstSize;
	unsigned m_secondSize;
	unsigned m_thirdSize;
	unsigned char m_flags;
	unsigned char m_unused0d;
	unsigned char m_unused0e;
	unsigned char m_slot;
	const char *m_name;
};

void AptActionInterpreter::_FunctionAptActionTry(AptActionInterpreter *interpreter, LocalContextT *localContext)
{
	// The parameter views are cast at each use: copying them into typed locals
	// changes the load order of the two sizes before the third run() call.
#define state ((Rva8CF1B0State *)interpreter)
#define cursor ((Rva8CF1B0Cursor *)localContext)
	int initialCount = state->m_count;
	unsigned char *aligned = (unsigned char *)(((unsigned)cursor->m_position + 3) & ~3u);
	Rva8CF1B0Record *record = (Rva8CF1B0Record *)aligned;
	cursor->m_position = aligned + 0x14;
	cursor->m_position += record->m_firstSize;
	cursor->m_position += record->m_secondSize;
	cursor->m_position += record->m_thirdSize;

	reinterpret_cast<Rva008CCED0BytecodeRunner *>(state)->run(
		aligned + 0x14, cursor->m_context, record->m_firstSize);
	Rva8CF1B0Value *pending = state->m_pending;
	if (pending != 0 && (record->m_flags & 1) != 0)
	{
		if ((record->m_flags & 4) != 0)
		{
			if (state->m_slots[record->m_slot] != 0)
				state->m_slots[record->m_slot]->release();
			state->m_slots[record->m_slot] = pending;
			pending->addRef();
		}
		else
		{
			BfmeStrVKI name(record->m_name);
			reinterpret_cast<Rva8CD130State *>(state)->append(cursor->m_context, 0,
				reinterpret_cast<Rva8CD130String *>(&name),
				reinterpret_cast<Rva8CD130Value *>(pending), 0, 1, 0);
		}

		state->m_pending->release();
		state->m_pending = 0;
		reinterpret_cast<Rva008CCED0BytecodeRunner *>(state)->run(
			aligned + 0x14 + record->m_firstSize,
			cursor->m_context, record->m_secondSize);
		if ((record->m_flags & 4) != 0)
		{
			state->m_slots[record->m_slot] = (Rva8CF1B0Value *)g_bfmeFallbackDB;
			pending->release();
		}
		else
		{
			BfmeStrVKI name(record->m_name);
			reinterpret_cast<Rva8CD130State *>(state)->append(cursor->m_context, 0,
				reinterpret_cast<Rva8CD130String *>(&name), 0, 0, 1, 0);
		}
	}

	if ((record->m_flags & 2) != 0)
	{
		pending = state->m_pending;
		if (pending != 0)
		{
			pending->addRef();
			state->m_pending->release();
			state->m_pending = 0;
		}
		unsigned *sizes = &record->m_firstSize;
		reinterpret_cast<Rva008CCED0BytecodeRunner *>(state)->run(
			(void *)(sizes[1] + sizes[0] + (unsigned)record + 0x14),
			cursor->m_context, sizes[2]);
		if (pending != 0 && state->m_pending == 0)
		{
			pending->addRef();
			state->m_pending = pending;
			pending->release();
		}
	}

	if (state->m_count > initialCount)
		reinterpret_cast<BfmeA1232 *>(state)->bfmePop1232(
			state->m_count - initialCount);
}
#undef state
#undef cursor

void AptActionInterpreter::_FunctionAptActionImplementsOp(
	AptActionInterpreter *interpreter, LocalContextT *)
{
	AptScratchString unusedString;
	AptValue *top = interpreter->At(0);
	int count = interpreter->At(1)->toInteger();
	AptPrototypeLink **items = (AptPrototypeLink **)Rva008C5D70Alloc(count * 4);

	for (int index = 0; index < count; ++index)
	{
		AptValue *value = interpreter->At(index + 2);
		AptPrototypeLink *list = ((AptPrototypeLink *)value->slotAt18())->next();

		if (!list)
		{
			Rva89ACB0Holder *made = new Rva89ACB0Holder((BfmeHeld99CB0 *)value);
			list = (AptPrototypeLink *)made;
			((AptPrototypeLink *)value->slotAt18())->setNext((AptPrototypeLink *)made);
		}
		items[index] = list;
	}

	fields(top)->consumeArray(items, count);
	interpreter->popValues(count + 2);
}

// Apt opcode 0x9E handler (Flash ActionCall slot 0x00ED5CE0 of the table at 0x00ED5A68):
// pops a frame label or number and runs that frame's actions on the calling instance.

struct Rva008CAAE0StringBlock { unsigned short m_refs; };

class Rva008CAAE0String
{
public:
	Rva008CAAE0String()
	{
		m_block = reinterpret_cast<Rva008CAAE0StringBlock *>(
			&g_rva012D5298Empty);
		++m_block->m_refs;
	}
	~Rva008CAAE0String()
	{
		Rva008CAAE0StringBlock *block = m_block;
		--block->m_refs;
		if (block->m_refs == 0)
			reinterpret_cast<void (__cdecl **)(void *)>(
				g_rva01337A30AllocPair)[1](block);
	}
	Rva008CAAE0StringBlock *m_block;
};

class BfmeF1034
{
public:
	int bfmeGo1034F(int k);
};

class BfmeA1226
{
public:
	void bfmeDump1226(void *a, int k);
	int m_bfme00;
	void *m_bfme04;
};

struct Rva008CAAE0Definition
{
	char m_pad00[8];
	BfmeA1226 m_frames;
};

struct Rva008CAAE0Character
{
	int findFrame(Rva008CAAE0String *name)
	{
		return ((BfmeF1034 *)&m_definition->m_frames)->bfmeGo1034F((int)name);
	}
	char m_pad00[0xc];
	Rva008CAAE0Definition *m_definition;
};

struct Rva008CAAE0Instance
{
	char m_pad00[0x50];
	Rva008CAAE0Character *m_character;
};

extern void d_008c6320();
typedef void (__cdecl *Rva008CAAE0ResolveName)(void *, void *, Rva008CAAE0String *,
	Rva008CAAE0Instance **, Rva008CAAE0String *);

void AptActionInterpreter::_FunctionRva008CAAE0(
	AptActionInterpreter *interpreter, LocalContextT *context)
{
	AptValue *value = interpreter->At(0);
	int type = value->m_flags & 63;
	int frame = -1;

	if ((type == 1 || type == 42) && !value->isUndefined())
	{
		Rva008CAAE0Instance *target;
		Rva008CAAE0String name;
		((Rva008CAAE0ResolveName)d_008c6320)(context->m_owner, context->m_scope,
			&fields(value)->string(), &target, &name);
		frame = target->m_character->findFrame(&name);
	}
	else if (type == 7 && !value->isUndefined())
	{
		frame = value->toInteger();
	}

	AptValue *old = interpreter->At(0);
	if (!old->GetMaxRefCountHit())
		old->Release();
	interpreter->m_stack.m_count--;

	if (frame != -1)
		context->m_owner->m_character->m_definition->m_frames.bfmeDump1226(context->m_owner, frame);
}

// ?_FunctionAptActionStartDragMovie@AptActionInterpreter@@SAXPAV1@PAULocalContextT@1@@Z
// Apt handler 0x008CD520: resolve a string target, store it with offset and bounds, pop 3 or 7 values.

struct Rva8CD520StringBlock { unsigned short m_refs; };
// Retail 0x008CD56C/577 use the empty block at VA 0x012D5298;
// 0x008CD5E6 loads the allocation pair at VA 0x01337A30, then calls
// its second slot with one pointer and caller cleanup. Both have owners.

class Rva8CD520String
{
public:
	Rva8CD520String()
	{
		m_block = reinterpret_cast<Rva8CD520StringBlock *>(&g_rva012D5298Empty);
		++m_block->m_refs;
	}
	~Rva8CD520String()
	{
		Rva8CD520StringBlock *block = m_block;
		--block->m_refs;
		if (block->m_refs == 0)
			reinterpret_cast<void (__cdecl **)(void *)>(g_rva01337A30AllocPair)[1](block);
	}
	Rva8CD520StringBlock *m_block;
};

class Rva8CD520Value
{
public:
	virtual void addRef();
	virtual void release();
	bool isUndefined() const
	{
		return ((unsigned char)~(m_flags >> 15) & 1) != 0;
	}
	bool isString() const
	{
		return ((m_flags & 63) == 1 || (m_flags & 63) == 42) && !isUndefined();
	}
	__forceinline bool isType(int t) const { return (m_flags & 63) == t && !isUndefined(); }
	Rva8CD520String &string()
	{
		int type = m_flags & 63;
		return *(Rva8CD520String *)((char *)(type == 1 ? this : m_inner) + 8);
	}
	float toFloat() { return ((AptValue *)this)->toNumber(); }
	unsigned m_flags;
	char m_gap08[0x18];
	union { Rva8CD520Value *m_inner; float m_x; };
	float m_y;
};

class Rva8CD520State
{
public:
	Rva8CD520Value *top(int i) { return m_stack[m_count - 1 - i]; }
	void popValues(int count) { ((BfmeA1232 *)this)->bfmePop1232(count); }
	int m_count;
	int m_unused;
	Rva8CD520Value **m_stack;
};

struct Rva8CD520Context { void *m_zero; void *m_owner; void *m_scope; };

struct Rva8CD520Packet
{
	char m_gap0000[0x1240];
	Rva8CD520Value *m_value;
	float m_a;
	float m_b;
	float m_c;
	float m_d;
	float m_x;
	float m_y;
	char m_gap125c[0x18];
	int m_width;
	int m_height;
};

// Retail loads from 0x008CD5FC onward read the canonical VA 0x013377D8
// pointer defined by AptInput.cpp. Retain only this TU's packet view.
struct BfmePickWorld1284;
extern BfmePickWorld1284 *gpPool;
typedef void (__cdecl *Rva8CD520ResolveName)(void *, void *, Rva8CD520String *, void **,
	Rva8CD520String *);

void AptActionInterpreter::_FunctionAptActionStartDragMovie(AptActionInterpreter *interpreter, LocalContextT *localContext)
{
	Rva8CD520State *state = (Rva8CD520State *)interpreter;
	Rva8CD520Context *context = (Rva8CD520Context *)localContext;
	Rva8CD520Value *value = state->top(0);
	if (value->isString())
	{
		void *output = 0;
		Rva8CD520String name;
		((Rva8CD520ResolveName)d_008c6320)(context->m_owner, context->m_scope,
			&value->string(), &output, &name);
		value = (Rva8CD520Value *)((Rva008AE770Stack *)state)->createString(output,
			(int)context->m_scope, (BfmeStrVKI *)&name, 1, 1, 0);
	}

	int popCount = 3;
	value->addRef();
	reinterpret_cast<Rva8CD520Packet *>(gpPool)->m_value = value;
	reinterpret_cast<Rva8CD520Packet *>(gpPool)->m_x = 0.0f;
	reinterpret_cast<Rva8CD520Packet *>(gpPool)->m_y = 0.0f;
	reinterpret_cast<Rva8CD520Packet *>(gpPool)->m_a = -9999.0f;
	reinterpret_cast<Rva8CD520Packet *>(gpPool)->m_b = -9999.0f;
	reinterpret_cast<Rva8CD520Packet *>(gpPool)->m_c = -9999.0f;
	reinterpret_cast<Rva8CD520Packet *>(gpPool)->m_d = -9999.0f;

	if (!state->top(1)->isType(7))
	{
		reinterpret_cast<Rva8CD520Packet *>(gpPool)->m_x = (float)reinterpret_cast<Rva8CD520Packet *>(gpPool)->m_width - value->m_x;
		reinterpret_cast<Rva8CD520Packet *>(gpPool)->m_y = (float)reinterpret_cast<Rva8CD520Packet *>(gpPool)->m_height - value->m_y;
	}

	if (state->top(2)->isType(7))
	{
		popCount = 7;
		reinterpret_cast<Rva8CD520Packet *>(gpPool)->m_d = state->top(3)->toFloat();
		reinterpret_cast<Rva8CD520Packet *>(gpPool)->m_c = state->top(4)->toFloat();
		reinterpret_cast<Rva8CD520Packet *>(gpPool)->m_b = state->top(5)->toFloat();
		reinterpret_cast<Rva8CD520Packet *>(gpPool)->m_a = state->top(6)->toFloat();
	}
	state->popValues(popCount);
}

// Retail 0x008CDE50, 907 bytes. The Apt member lookup action: the stack holds a
// name on top of an object, and both are replaced by the member's value. Arrays
// take a number, extern objects ask the host callback, everything else goes
// through the variable lookup, which then retries along the scope's chain.
// The shape follows _FunctionAptActionGetMember in bfme2-rebuild's
// AptActionInterpreter.cpp; the recorded name stays address-derived.
// Caller contract: the 0xA5 handler pushOperandContinue008CE9E0 in this file.
// String handles and hub ABI: docs/analysis/0x008985c0.md.

class BfmeStrVKK { public: void bfmeTruncVKK(unsigned); };
class Rva8CD130String {
public:
    int find0089FF80(const char *needle, int start);   // 0x0089FF80
    __forceinline const char *text() const { return (const char *)(m_data + 1); }
    __forceinline bool operator==(const Rva8CD130String &other) const
    {
        int left = m_data->m_length;
        return left == other.m_data->m_length && (m_data == other.m_data || memcmp(m_data + 1, other.m_data + 1, left) == 0);
    }
    Rva8CD130String &operator=(const Rva8CD130String &source)
    {
        ++source.m_data->m_refCount;
        BfmeStringData3AF0 *old = m_data;
        if (--old->m_refCount == 0) g_rva01337A30AllocPair->free(old);
        m_data = source.m_data;
        return *this;
    }
    Rva8CD130String(const char *text) { ((BfmeStrVKI *)this)->bfmeSetVKI(text); }
    Rva8CD130String(const Rva8CD130String &other) : m_data(other.m_data) { ++m_data->m_refCount; }
    Rva8CD130String &rva0089EA60Append(const char *text);
    __forceinline Rva8CD130String() { m_data=&g_bfmeDefaultString1284; ++m_data->m_refCount; }
    __forceinline ~Rva8CD130String() {
        BfmeStringData3AF0 *old=m_data;
        if (--old->m_refCount==0) g_rva01337A30AllocPair->free(old);
    }
    BfmeStringData3AF0 *m_data;
};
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
    __forceinline void addRef() { rva008CDE50Slot00(); }
    __forceinline bool isType(int t) const { return (m_flags & 63) == t && !undefined(); }
    Rva8CD130String &string() { return ((m_flags & 63) == 1 ? this : m_indirect)->m_string; }
    __forceinline void release() { rva008CDE50Slot04(); }
    __forceinline bool maxRefCountHit() const { return retained(); }
    __forceinline bool isUndefined() const { return undefined(); }
    __forceinline bool undefined() const { return (~(m_flags>>15)&1)!=0; }
    __forceinline int type() const { return m_flags&0x3f; }
    __forceinline bool isArray() const { return type()==22; }
    // The local keeps the masked type a full register wide, as retail has it.
    __forceinline bool isString() const { int kind=type(); return kind==1; }
    __forceinline bool isExtern() const { return type()==11; }
    __forceinline bool isNumber() const { return type()==7 || type()==6; }
    __forceinline bool retained() const { return ((m_flags>>30)&1)!=0; }
};

class Gen_008B8E50 { public: int bfmeAt(int) const; };

struct Rva008CDE50ScopeStack {
    int m_count;
    int m_unknown04;
    Rva8CD130Value **m_entries;
    __forceinline Rva8CD130Value *at(int i) const { return m_entries[m_count-1-i]; }
};
class Rva8CEE00Handler;
class Rva8CEE00State {
public:
    int m_count;
    int m_unknown04;
    Rva8CD130Value **m_entries;
    unsigned char m_unknown0C[0x0C];
    Rva008CDE50ScopeStack m_scopes;
    char m_gap[0x60 - 0x24];
    Rva8CEE00Handler **m_table;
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
extern void (__cdecl *g_bfmeFreeDWF)(void *);
extern void (__cdecl *g_bfmeSlot13VB)();
typedef void *(__cdecl *ExternLookup)(const char *);
class Rva008A9B00
{
public:
	static void *operator new(unsigned bytes) { return Rva008C5D70Alloc(bytes); }
	static void operator delete(void *, unsigned);
	Rva008A9B00();

	void *m_vtable;
	unsigned m_flags;
	BfmeStrVKI m_text;
	Rva008A9B00 *m_next;
};
// ?addOrClear@Rva00899560Pool@@QAEXPAVRva008A9B00@@@Z absent-from-retail
// (always inlined: retail has no standalone body for this helper)
__forceinline void Rva00899560Pool::addOrClear(Rva008A9B00 *obj)
{
	int index = m_count;
	int *pcount = &m_count;
	int cap = m_capacity;
	if (index >= cap)
	{
		obj->m_flags &= ~0x40000000;
		return;
	}

	m_items[index] = obj;
	++*pcount;
}

class Rva008B2EA0Node
{
public:
	virtual void addRef();
	void append(void *);
	bool GetMaxRefCountHit() const { return (m_flags >> 30 & 1) != 0; }

	unsigned m_flags;
	AptStringHeader *m_block;
};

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
            Rva008A9B00 *node=reinterpret_cast<Rva008A9B00 *&>(g_rva01338478NodeHead);
            if (node) {
                reinterpret_cast<Rva008A9B00 *&>(g_rva01338478NodeHead)=node->m_next;
                g_rva01337810GcRoots->addOrClear(node);
                if (node->m_text.m_data!=(AptStringHeader *)&g_rva012D5298Empty) reinterpret_cast<BfmeStrVKK *>(&node->m_text)->bfmeTruncVKK(0);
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
        state->push((Rva8CD130Value *)g_bfmeFallbackDB);
    }
}

// RVA 008CE1E0, 549 bytes. Two cdecl stack arguments; see analyst 008985C0.
// Value +4 flags/+8 string/+20 indirect string; stack +0 count/+8 values.
extern "C" int __cdecl strcmp(const char *, const char *);
#pragma intrinsic(strcmp)

class Rva008CE1E0Value {
public:
    virtual void slot00();
    virtual void release();
    virtual void slot08();
    virtual void slot0c();
    virtual void slot10();
    virtual void slot14();
    virtual void slot18();
    virtual void slot1c();
    virtual void slot20(int);
    virtual unsigned char slot24();
    __forceinline bool undefined() const { return (~(m_flags >> 15) & 1) != 0; }
    __forceinline int kind() const { return m_flags & 63; }
    __forceinline bool kindRange() const { return kind() >= 12 && kind() <= 19 && !undefined(); }
    __forceinline bool held() const { return ((m_flags >> 30) & 1) != 0; }
    unsigned m_flags;
    Rva8CD130String m_string08;
    char m_gap0c[0x14];
    Rva008CE1E0Value *m_value20;
};
class Rva008CF3C0String;
class Rva008CF3C0State {
public:
    void parseAndAppend(void *, void *, Rva008CF3C0String *);
    void append(void *owner, void *scope, Rva008CF3C0String *name, Rva008A9B00 *node, int a, int b, int c);
};
// 0x008A30C0 is ?rva008A30C0@Rva00899560Pool@@QAEXXZ (62 B, matched in
// AptValue/AptValueVector.cpp): the GC-root registry drain. The call below
// spells that body's own name instead of an address-derived stand-in.
struct Rva008CE1E0Registry { int m_capacity, m_count; };

// 0x01337810: the Apt GC-root registry vector pointer, defined in
// game/Libraries/Source/Apt/Apt.cpp. Incomplete here, so the uses below cast.
struct Rva008CE1E0State { int m_count, m_unknown04; Rva008CE1E0Value **m_values; };
struct Rva008CE1E0Context { char m_gap00[8]; void *m_scope08; };
// 0x008B8E10 landed as BfmeN1242::rva008B8E10(int, BfmeE1242 *) (thiscall,
// ret 8); this caller only needs its exact mangled symbol, reached through
// the same member-pointer reinterpretation as before.
class BfmeE1242;
class BfmeN1242 { public: void rva008B8E10(int, BfmeE1242 *); };
typedef void (Rva008CE1E0Value::*Rva008B8E10Store)(int, Rva008CE1E0Value *);
typedef void (__cdecl *Rva008CE1E0Notify)(const char *, const char *);
extern Rva008CE1E0Notify g_rva01337864;

void rva008CE1E0StoreMember(Rva008CE1E0State *state, Rva008CE1E0Context *context)
{
    Rva008CE1E0Value *owner = state->m_values[state->m_count - 3];
    Rva008CE1E0Value *key = state->m_values[state->m_count - 2];
    Rva008CE1E0Value *value = state->m_values[state->m_count - 1];
    if (owner->kind() == 22 && !owner->undefined() &&
        ((key->kind() == 7 && !key->undefined()) || (key->kind() == 6 && !key->undefined()))) {
        union { void (BfmeN1242::*bound)(int, BfmeE1242 *); Rva008B8E10Store member; } call;
        call.bound = &BfmeN1242::rva008B8E10;
        (owner->*call.member)(((AptValue *)key)->toInteger(), value);
    } else if (owner->slot24() || owner->kindRange()) {
        Rva8CD130String name;
        ((Rva8CD130Value *)key)->getName(&name);
        ((Rva008CF3C0State *)state)->append(owner, context->m_scope08,
            (Rva008CF3C0String *)&name, (Rva008A9B00 *)value, 1, 0, 1);
        if (strcmp((const char *)name.m_data + 8, "__proto__") == 0 &&
            ((owner->kind() == 27 && !owner->undefined()) || owner->kindRange()))
            owner->slot20(1);
    } else if (owner->kind() == 11 && !owner->undefined()) {
        Rva8CD130String text;
        ((Rva8CD130Value *)value)->getName(&text);
        int keyKind = key->kind();
        if (keyKind != 1) key = key->m_value20;
        g_rva01337864((const char *)key->m_string08.m_data + 8,
            (const char *)text.m_data + 8);
    }
    for (int index = 1; index <= 3; ++index) {
        Rva008CE1E0Value *old = state->m_values[state->m_count - index];
        if (!old->held()) old->release();
    }
    state->m_count -= 3;
    int count = state->m_count;
    if (((Rva008CE1E0Registry *)g_rva01337810GcRoots)->m_count != 0 && count == 0)
        g_rva01337810GcRoots->rva008A30C0();
}

// Open-BFME7: recursive Apt hierarchy path builder behind bfmeResetEVF and
// bfmeNormalizeEVF; unnamed nodes get an "instance%ld" name registered in the
// parent owner's table.

extern "C" int __cdecl sprintf(char *buffer, const char *format, ...);

struct BfmeHdrVKI
{
	unsigned short m_refCount;
	unsigned short m_length;
	unsigned short m_capacity;
	unsigned short m_flags;
};

struct BfmeStringPoolVKI
{
	void *m_unused;
	void (__cdecl *free)(void *);
};

static inline BfmeStringData3AF0 *sharedEmptyString012D5298()
{
	return (BfmeStringData3AF0 *)&g_rva012D5298Empty;
}

class BfmeStrVKJ
{
public:
	BfmeStrVKJ *bfmeAssignVKJ(const BfmeStrVKJ &other);
	BfmeHdrVKI *m_data;
};

inline EAStringC::~EAStringC()
{
	BfmeHdrVKI *data = (BfmeHdrVKI *)m_pData;
	if (--data->m_refCount == 0)
		(*(BfmeStringPoolVKI **)&g_rva01337A30AllocPair)->free(data);
}

// 0x0089EB30 returns prefix followed by text through hidden return storage.
EAStringC rva0089EB30(const char *prefix, const EAStringC &text);
// 0x0089EDF0 formats its variadic arguments into out.
void rva0089EDF0(BfmeStrVKI *out, const char *format, ...);

struct Rva008C4FA0Node
{
	char m_pad00[8];
	int m_level;
	BfmeStrVKI m_text;
	char m_pad10[0x3c];
	Rva008C4FA0Node *m_parent;
	void *m_owner;
};

class Rva8D0D80Table
{
public:
	void add(Rva8D0D80String *key, Rva8D0D80Value *value);
	void addIfAbsent(Rva8D0D80String *name, Rva8D0D80Value *value);
};

struct Rva008C4FA0Owner
{
	char m_pad00[0x10];
	Rva8D0D80Table *m_table;

	Rva8D0D80Table *table() const
	{
		return m_table;
	}
};

void bfmeApplyEVF(void *raw_node, BfmeStrVKI *text, int mode)
{
	const char *separator = "/";
	if (mode)
		separator = ".";
	Rva008C4FA0Node *node = (Rva008C4FA0Node *)raw_node;
	Rva008C4FA0Node *parent = node->m_parent;

	if (parent == 0)
	{
		if ((mode == 0 && node->m_level != 0) || mode == 1)
		{
			char buffer[16];
			sprintf(buffer, "_level%d", node->m_level);
			*text = BfmeStrVKI(buffer);
		}
		return;
	}

	bfmeApplyEVF(parent, text, mode);
	if (node->m_text.m_data != (AptStringHeader *)sharedEmptyString012D5298())
	{
		((BfmeStrVKJ *)text)->bfmeAssignVKJ(
			(const BfmeStrVKJ &)rva0089EB30(separator, (const EAStringC &)node->m_text));
	}
	else
	{
		int level = node->m_level;
		BfmeStrVKI value;
		((Rva8CD130String *)text)->rva0089EA60Append(separator);
		rva0089EDF0(&value, "instance%ld", level);
		((BfmeStrVKJ *)text)->bfmeAssignVKJ((const BfmeStrVKJ &)value);
		node->m_text = value;
		Rva008C4FA0Owner *owner = (Rva008C4FA0Owner *)parent->m_owner;
		owner->table()->add((Rva8D0D80String *)&value,
			(Rva8D0D80Value *)node);
	}
}

// ?run@Rva008CF740@@QAEXPAVRva008CF740Value@@0H@Z
// Address-derived reconstruction of retail RVA 0x008CF740 (2353 B, thiscall,
// ret 0x0C). Replaces gen-dump ?d_008cf740@@YAXXZ. Byte-exact (modulo
// relocation slots) per tools/probe.py; every relocation resolves to the
// retail operand through existing ledger/pin names (see handoff.md).
// Identity lead (unproven): AptActionInterpreter::callFunction(AptValue *,
// AptValue *, int) -- native (kind 9) / script-function (kind 10, slot4C 1|2)
// dispatch. The address-derived pinned name is kept.
// No naked/inline assembly.

struct Rva008CF740Block { unsigned short refs; };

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
    unsigned char invalid() const { return (unsigned char)~(m_flags >> 15) & 1; }
    unsigned m_unreconstructed_00;
    unsigned m_flags;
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

class BfmeItem937E;
class BfmeThing937E { public: void bfmeGo937E(BfmeItem937E *); };

struct Rva00899C20Registry;
extern Rva00899C20Registry *g_Va013387D8;
// VA 0x01338710 is element 164 of the 178-entry string array the .CRT initializer
// 0x00C6DC90 vector-constructs at VA 0x01338480 (stride 4, count 0xB2), defined once
// as bfmeObjDAE in Rva00C6DC90ArrayInit.cpp; the named string push handler passes the
// same element.
extern "C" BfmeStrVKI bfmeObjDAE[178];
#define g_bfmeRouteKeys1282 bfmeObjDAE
// VA 0x01338700: loader-zero four-byte string cell (one block pointer), written by the
// Apt init dump d_008bf100 (references at +0x4143/+0x4170) and read here and by
// Rva008CCED0BytecodeRunner::run under the same spelling ?g_Va01338700@@3HA.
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

// Older callers still use the retired dump name.
#pragma comment(linker, "/alternatename:?d_008cf740@@YAXXZ=?run@Rva008CF740@@QAEXPAVRva008CF740Value@@0H@Z")

//
// Retail 0x008D0080 (2566 bytes): the Apt interpreter looks a class name up,
// creates the built-in object of that name (Sound, Array, String, Date,
// TextFormat, Color, MovieClip, XML, LoadVars, Error, or a plain object), links
// its prototype and runs the constructor function on request.
// EA's name AptActionInterpreter::_createObject is recorded in ea_evidence.csv;
// the structure comes from the Open-BFME-2 version.

extern void *(__cdecl *Rva008C5D70Alloc)(unsigned bytes);
void bfmePush(BfmeItemDX *item);
inline void *headerAlloc(unsigned bytes)
{
	unsigned *raw = (unsigned *)Rva008C5D70Alloc(bytes + 8);
	void *storage = raw + 2;
	bfmePush((BfmeItemDX *)storage);
	return storage;
}
void *Rva008A3130(unsigned);
void *Rva008A90F0(unsigned);
void *Rva008AB840(unsigned);
void *Rva008C45F0(unsigned);
void *Rva008C46B0(unsigned);
void *Rva008C4710(unsigned);
void *Rva008C4770(unsigned);
void *Rva008C47D0(unsigned);
void *Rva008C4830(unsigned);
void bfmeRemove(BfmeItemDX *item);
extern void (__cdecl *TheBfmeFree)(void *storage, unsigned int size);
class Rva008A3160HeaderedDelete
{
public:
	static void operator delete(void *, unsigned);
};
class Rva008A9120HeaderedDelete
{
public:
	static void operator delete(void *, unsigned);
};
class Rva008AB870HeaderedDelete
{
public:
	static void operator delete(void *, unsigned);
};

// Each class has its own pair of pooled allocation functions; the frees are the
// ones the retail unwind funclets 0x00C5A520 to 0x00C5A602 call.
#define APT_POOLED(alloc)                                           \
    static void *operator new(unsigned bytes)                        \
    {                                                               \
        return alloc(bytes);                                        \
    }                                                               \
    static void operator delete(void *storage, unsigned bytes)       \
    {                                                               \
        bfmeRemove((BfmeItemDX *)storage);                           \
        TheBfmeFree((char *)storage - 8, bytes + 8);                 \
    }
#define APT_HEADERED(alloc, owner)                                                                           \
	static void *operator new(unsigned bytes)                                                                \
	{                                                                                                        \
		return alloc(bytes);                                                                                 \
	}                                                                                                        \
	static __forceinline void operator delete(void *p, unsigned bytes)                                       \
	{                                                                                                        \
		owner::operator delete(p, bytes);                                                                    \
	}

// The same pair where the class inherits its free from the matched owner, so the
// unwind funclet calls that owner's operator delete by its own name.
#define APT_INHERITED_FREE(alloc)                                                                            \
	static void *operator new(unsigned bytes)                                                                \
	{                                                                                                        \
		return alloc(bytes);                                                                                 \
	}

struct Rva008B5880Arg;
class Rva008B5880 // Sound
{
public:
	APT_POOLED(headerAlloc)
	Rva008B5880(Rva008B5880Arg *);
	char m_storage[0x2c];
};
class Rva008B9C90HeaderedDeleting : public Rva008A9120HeaderedDelete // Array
{
public:
	APT_INHERITED_FREE(Rva008A90F0)
	// The same allocation written out: 0x008A90F0 is its out-of-line copy, and
	// the InitArray handler at 0x008C8240 has it inline. The size argument
	// selects this form and pairs with the inherited sized delete on unwind.
	static void *operator new(unsigned bytes, unsigned)
	{
		void *raw = Rva008C5D70Alloc(bytes + 8);
		char *p = (char *)raw + 8;
		bfmePush((BfmeItemDX *)p);
		return p;
	}
	Rva008B9C90HeaderedDeleting();
	char m_storage[0x2c];
};
class Rva8CB6D0Callback;
class Rva8CB6D0Derived : public Rva008A3160HeaderedDelete // String object
{
public:
	APT_INHERITED_FREE(Rva008A3130)
	Rva8CB6D0Derived(Rva8CB6D0Callback *);
	char m_storage[0x24];
};
class Rva8CB8C0Bounds // Date
{
public:
	APT_POOLED(Rva008C45F0)
	Rva8CB8C0Bounds(int, int, int, int, int, int, int);
	char m_storage[0x64];
};
class Rva8CB820Derived // TextFormat
{
public:
	APT_HEADERED(Rva008AB840, Rva008AB870HeaderedDelete)
	Rva8CB820Derived(int, int, int, int, int, int, int, int, int, int, int, int, int);
	char m_storage[0x40];
};
class Rva008B4630Callback;
class Rva008B4630 // Color
{
public:
	APT_POOLED(Rva008C46B0)
	Rva008B4630(Rva008B4630Callback *);
	char m_storage[0x24];
};
class BfmeThingTB // MovieClip
{
public:
	APT_POOLED(Rva008C4710)
	BfmeThingTB();
	char m_storage[0x20];
};
struct Rva008B38F0Input;
class Rva008B38D0 // XML
{
public:
	APT_POOLED(Rva008C4770)
	Rva008B38D0(const Rva008B38F0Input *);
	char m_storage[0x28];
};
class BfmeThingTG // LoadVars
{
public:
	APT_POOLED(Rva008C47D0)
	BfmeThingTG();
	char m_storage[0x24];
};
// Both constructors are matched as methods that return the object
// (BfmeThreeHundredFortyOne.cpp and BfmeThreeHundredFortySix.cpp).
#pragma comment(linker, "/alternatename:??0BfmeThingTB@@QAE@XZ=?bfmeInitTB@BfmeThingTB@@QAEPAV1@XZ")
#pragma comment(linker, "/alternatename:??0BfmeThingTG@@QAE@XZ=?bfmeInitTG@BfmeThingTG@@QAEPAV1@XZ")
class Rva8CBB80Derived // Error
{
public:
	APT_POOLED(Rva008C4830)
	Rva8CBB80Derived();
	Rva8CBB80Derived(BfmeStrVKI);
	char m_storage[0x28];
};
class Rva00899F00Base : public Rva008A3160HeaderedDelete // any other class
{
public:
	APT_INHERITED_FREE(Rva008A3130)
	Rva00899F00Base(unsigned kind, int size);
	char m_storage[0x20];
};

static __forceinline int floatBits(const float &value)
{
	return *(const int *)&value;
}

AptObject *AptActionInterpreter::_createObject(AptValue *context, AptValue *with, const EAStringC *className,
                                               int nParams, bool runConstructor)
{
	AptCreatedObject *created = 0;
	BfmeStrVKI *name = (BfmeStrVKI *)className;
	AptCreatedObject *def =
	    (AptCreatedObject *)((Rva008AE770Stack *)this)->createString(context, (int)with, name, 1, 1, 0);
	if (!def->undefined() && ((Gen_008C5E80 *)def)->bfmeIsKind())
	{
		if (name->is("Sound"))
			created = (AptCreatedObject *)new Rva008B5880((Rva008B5880Arg *)context);
		else if (name->is("Array"))
		{
			Rva008B9C90HeaderedDeleting *array = new Rva008B9C90HeaderedDeleting;
			if (nParams == 1)
			{
				if ((object(1)->isInteger() && value(1)->toInteger() >= 0) ||
				    (object(1)->isFloat() && (float)fmod(value(1)->toNumber(), 1.0f) == 0.0f))
				{
					int size = value(1)->toInteger();
					((BfmeN1242 *)array)->rva008B8E10(size - 1, (BfmeE1242 *)g_bfmeFallbackDB);
					goto filled;
				}
			}
			for (int i = 0; i < nParams; ++i)
				((BfmeN1242 *)array)->rva008B8E10(i, (BfmeE1242 *)value(i + 1));
		filled:
			created = (AptCreatedObject *)array;
		}
		else if (name->is("String"))
		{
			BfmeStrVKI text;
			Rva008A9B00 *string = (Rva008A9B00 *)g_rva01338478NodeHead;
			if (string)
			{
				g_rva01338478NodeHead = (Rva008C3B60Node *)string->m_next;
				g_rva01337810GcRoots->addOrClear(string);
				if (string->m_text.m_data != (AptStringHeader *)&g_rva012D5298Empty)
					((BfmeStrVKK *)&string->m_text)->bfmeTruncVKK(0);
			}
			else
				string = new Rva008A9B00;
			if (nParams == 1)
				((Rva8CD130Value *)value(1))->getName((Rva8CD130String *)&text);
			string->m_text = text;
			def = (AptCreatedObject *)((BfmeTab1024 *)((char *)g_Va013387D8 + 8))
			          ->bfmeFind1024((int)&bfmeObjDAE[157]);
			created = (AptCreatedObject *)new Rva8CB6D0Derived((Rva8CB6D0Callback *)string);
		}
		else if (name->is("Date"))
			created = (AptCreatedObject *)new Rva8CB8C0Bounds(
			    nParams > 0 ? value(1)->toInteger() : -1, nParams > 1 ? value(2)->toInteger() : -1,
			    nParams > 2 ? value(3)->toInteger() : -1, nParams > 3 ? value(4)->toInteger() : -1,
			    nParams > 4 ? value(5)->toInteger() : -1, nParams > 5 ? value(6)->toInteger() : -1,
			    nParams > 6 ? value(7)->toInteger() : -1);
		else if (name->is("TextFormat"))
			created = (AptCreatedObject *)new Rva8CB820Derived(
			    nParams > 0 ? (int)value(1) : (int)g_bfmeFallbackDB,
			    floatBits(nParams > 1 ? value(2)->toNumber() : -1.0f),
			    nParams > 2 ? value(3)->toInteger() : -1, nParams > 3 ? value(4)->toInteger() : -1,
			    nParams > 4 ? value(5)->toInteger() : -1, nParams > 5 ? value(6)->toInteger() : -1,
			    nParams > 6 ? value(7)->toInteger() : 0, nParams > 7 ? value(8)->toInteger() : 0,
			    nParams > 8 ? (int)value(9) : (int)g_bfmeFallbackDB,
			    nParams > 9 ? value(10)->toInteger() : -1, nParams > 10 ? value(11)->toInteger() : -1,
			    nParams > 11 ? value(12)->toInteger() : -1, nParams > 12 ? value(13)->toInteger() : -1);
		else if (name->is("Color"))
			created = (AptCreatedObject *)new Rva008B4630((Rva008B4630Callback *)value(1));
		else if (name->is("MovieClip"))
			created = (AptCreatedObject *)new BfmeThingTB;
		else if (name->is("XML"))
		{
			if (nParams == 1)
				created = (AptCreatedObject *)new Rva008B38D0((Rva008B38F0Input *)value(1));
			else
				created = (AptCreatedObject *)new Rva008B38D0(0);
		}
		else if (name->is("LoadVars"))
			created = (AptCreatedObject *)new BfmeThingTG;
		else if (name->is("Error"))
		{
			if (nParams == 1)
			{
				BfmeStrVKI text;
				((Rva8CD130Value *)value(1))->getName((Rva8CD130String *)&text);
				created = (AptCreatedObject *)new Rva8CBB80Derived(text);
			}
			else
				created = (AptCreatedObject *)new Rva8CBB80Derived;
		}
		else
			created = (AptCreatedObject *)new Rva00899F00Base(0x1b, 8);

		created->addRef();
		AptObjectHash *hash = def->getHash();
		unsigned bits = hash->m_prototype.m_bits;
		AptValueMethods *prototype = (AptValueMethods *)(bits & ~1u);
		if (!prototype)
		{
			prototype = (AptValueMethods *)new Rva89ACB0Holder((BfmeHeld99CB0 *)def);
			((Gen_00899320 *)hash)->bfmeSet((BfmeTaggedItem *)prototype);
		}
		created->setHasClass(1);
		created->m_state |= 0x200;
		created->m_prototype.set(prototype);
		if (def->isObject() || def->isScriptFunction())
		{
			int count;
			unsigned *values = def->getValues(&count);
			if (count > 0)
			{
				unsigned *copy = (unsigned *)Rva008C5D70Alloc(count * 4);
				memcpy(copy, values, count * 4);
				created->setValues(copy, count);
			}
		}
		if (runConstructor)
		{
			m_constructed.m_values[m_constructed.m_count++] = (AptValue *)created;
			created->addRef();
			((Rva008CF740 *)this)->run((Rva008CF740Value *)created, (Rva008CF740Value *)def, nParams);
			AptCreatedObject *top = (AptCreatedObject *)m_stack.m_values[m_stack.m_count - 1];
			if (!top->marked())
				top->release();
			--m_stack.m_count;
			m_constructed.pop();
		}
		created->m_state &= ~0x200;
	}
	else
		((BfmeStackBB *)this)->bfmePopN(nParams);
	return (AptObject *)created;
}

// ActionScript dispatch table at RVA 0x00ED5A68 (VA 0x012D5A68).

// Four EA Apt ActionScript handlers that do nothing in BFME, each a lone
// `ret` in the opcode table based at 0x00ED5A68 (see
// the StoreRegister handler for how the base is fixed):
//   0x00 End            retail 0x008C56F0 (table slot 0x00ED5A68)
//   0x08 ToggleQuality  retail 0x008C5760 (table slot 0x00ED5A88)
//   0x09 StopSounds     retail 0x008C5770 (table slot 0x00ED5A8C)
//   0x8A WaitForFrame   retail 0x008C5A50 (table slot 0x00ED5C90)

void AptActionInterpreter::_FunctionAptActionEnd(AptActionInterpreter *, LocalContextT *)
{
}

void AptActionInterpreter::_FunctionAptActionToggleQuality(AptActionInterpreter *, LocalContextT *)
{
}

void AptActionInterpreter::_FunctionAptActionStopSounds(AptActionInterpreter *, LocalContextT *)
{
}

void AptActionInterpreter::_FunctionAptActionWaitForFrame(AptActionInterpreter *, LocalContextT *)
{
}

// Advance an Apt value's counter and clear its dirty flag.
struct BfmeCounter8C5700
{
	char m_reserved[0x18];
	int m_count;
	unsigned m_flags;
};

class BfmeThingCBC
{
public:
	void bfmeStepCBC(int count);

	char m_reserved[0x50];
	BfmeCounter8C5700 *m_counter;
};

struct BfmeCallback8C5700
{
	int m_unused;
	BfmeThingCBC *m_value;
};

void __cdecl bfmeAdvanceCounter8C5700(void *, BfmeCallback8C5700 *payload)
{
	BfmeThingCBC *value = payload->m_value;
	value->bfmeStepCBC(value->m_counter->m_count + 1);
	value->m_counter->m_flags &= ~0x02000000u;
}

void __cdecl bfmeRetreatCounter8C5730(void *, BfmeCallback8C5700 *payload)
{
	BfmeThingCBC *value = payload->m_value;
	value->bfmeStepCBC(value->m_counter->m_count - 1);
	value->m_counter->m_flags &= ~0x02000000u;
}

// Release a held Apt value before restoring the global fallback.

// The 0x013377D8 slot retail loads here is the picker world pointer, whose one
// definition is game/Libraries/Source/Apt/AptInput.cpp's
// gpPool (?gpPool@@3PAUBfmePickWorld1284@@A).  The Apt slot at
// +0x1240 lives inside whatever that pointer points at, so the arithmetic is
// done on a byte view of it and the global is re-read each time, as retail's
// three separate `mov eax/ecx, [0x013377D8]` do.

void AptActionInterpreter::_FunctionAptActionStopDragMovie(AptActionInterpreter *, LocalContextT *)
{
	AptValue *held = *(AptValue **)((char *)gpPool + 0x1240);
	if (held)
	{
		held->Release();
		*(AptValue **)((char *)gpPool + 0x1240) = g_bfmeFallbackDB;
		return;
	}
	*(AptValue **)((char *)gpPool + 0x1240) = g_bfmeFallbackDB;
}

// Each address below starts immediately after retail INT3 padding and ends
// at RET followed by INT3. Address-derived identities do not assert a class.
// Evidence: build/astra_seat/disassembly.txt (retail-1.03-unpacked).
void Rva008C57C0() {}
void Rva008C57D0() {}
void Rva008C57E0() {}
void Rva008C57F0() {}
void Rva008C5800() {}
void Rva008C5810() {}
void Rva008C5820(void *, unsigned char *value) { value[0x14] = 1; }
void Rva008C5830() {}

// RVA 008C5840: aligned literal pair dispatch. A prefix uses the callback;
// a .swf suffix is removed before the tracker call; empty names are forwarded.
// By-value string layout and ABI are shared with the verified 008ACDC0 callback.

extern EAStringC::StringDataC g_rva012D5298Empty;	// shared empty string block 0x012D5298

class Rva00896AF0Tracker
{
public:
	void rva00896AF0(Rva8CD130String *input, Rva8CD130String text);
};

extern Rva00896AF0Tracker *g_bfmeTracker4310;

extern "C" unsigned strlen(const char *);
extern "C" int strncmp(const char *, const char *, unsigned);
#pragma intrinsic(strlen)
extern const char *rva012D5A08Prefix;
extern void (__cdecl *Callback01337858)(const char *, const char *);
__forceinline bool prefix(const char *text) { return strncmp(text, rva012D5A08Prefix, strlen(rva012D5A08Prefix)) == 0; }
void DispatchLiteral008C5840(void *, const char **cursor)
{
    const char **args = (const char **)(((unsigned)*cursor + 3) & ~3);
    *cursor = (const char *)(args + 2);
    if (prefix(args[0])) {
        unsigned prefixLength = strlen(rva012D5A08Prefix);
        Callback01337858(args[0] + prefixLength, args[1]);
        return;
    }
    char buffer[260];
    const char *src = args[0];
    unsigned delta = (unsigned)buffer - (unsigned)src;
    char c;
    do { c = *src; *(char *)(delta + (unsigned)src) = c; ++src; } while(c);
    unsigned length = strlen(buffer);
    char *end = buffer + length;
    if ((end[-1] == 'f' || end[-1] == 'F') &&
        (end[-2] == 'w' || end[-2] == 'W') &&
        (end[-3] == 's' || end[-3] == 'S') && end[-4] == '.') {
        const char *arg = args[1];
        end[-4] = 0;
        g_bfmeTracker4310->rva00896AF0(&Rva8CD130String(buffer), Rva8CD130String(arg));
    } else if (length == 0) {
        g_bfmeTracker4310->rva00896AF0(&Rva8CD130String(""), Rva8CD130String(args[1]));
    }
}

// Link-Census: the name below has a byte-matched retail definition under another name.
#pragma comment(linker, "/alternatename:?Callback01337858@@3P6AXPBD0@ZA=?g_bfmeSlot10VB@@3P6AXXZA")

// Consume two dwords from a four-byte-aligned instruction stream.
struct BfmeReadCursor8C5A20
{
	unsigned char *m_next;
};

struct BfmeReadPair8C5A20
{
	unsigned char m_reserved[0x5c];
	unsigned m_first;
	unsigned m_second;
};

void __cdecl bfmeReadAlignedPair8C5A20(BfmeReadPair8C5A20 *destination, BfmeReadCursor8C5A20 *cursor)
{
	unsigned *words = (unsigned *)(((unsigned)cursor->m_next + 3) & ~3u);
	cursor->m_next = (unsigned char *)(words + 2);
	destination->m_first = words[0];
	destination->m_second = words[1];
}

// EA Apt ActionScript GoToLabel (opcode 0x8C), retail 0x008C5A60: slot 0x8C of
// the opcode table based at 0x00ED5A68 (see
// the StoreRegister handler), at 0x00ED5C98.
//
// The aligned operand is the label text.  The current target sprite (context
// +0x08, when it is a live sprite value) or else the default target (+0x04)
// looks the label up in its timeline's frame-label table and, when found,
// jumps there and clears the timeline's 0x02000000 flag.  The label string is
// the same ref-counted Apt string the literal dispatch handler models.

struct Rva008C5A60Labels
{
	char m_pad00[8];
	BfmeF1034 m_labels;
};

struct Rva008C5A60Timeline
{
	char m_pad00[0x0c];
	Rva008C5A60Labels *m_labelTable;
	char m_pad10[0x0c];
	unsigned int m_flags;
};

void AptActionInterpreter::_FunctionAptActionGotoLabel(
	AptActionInterpreter *interpreter, LocalContextT *context)
{
	const unsigned char *p = (const unsigned char *)(((unsigned int)context->m_pc + 3) & ~3u);
	context->m_pc = p + 4;
	BfmeStrVKI label(*(const char *const *)p);

	AptValue *target = (AptValue *)context->m_scope;
	if (target == 0 || !target->isSprite())
		target = (AptValue *)context->m_owner;

	Rva008C5A60Timeline *timeline = fields(target)->m_timeline;
	int frame = timeline->m_labelTable->m_labels.bfmeGo1034F((int)&label);
	if (frame >= 0)
	{
		((BfmeThingCBC *)target)->bfmeStepCBC(frame);
		fields(target)->m_timeline->m_flags &= ~0x02000000;
	}
}

// ?aptMarkOwner@@YAXPAXPAURva008C6DC0Holder@@@Z
struct Rva008C6DC0Owner { char m_pad[0x1c]; unsigned int m_flags; };
struct Rva008C6DC0Value {
	int m_0;
	union { unsigned int m_flags; struct { unsigned int m_type : 6; unsigned int m_bits : 9; unsigned int m_pooled : 1; }; };
	char m_pad[0x50 - 8];
	Rva008C6DC0Owner* m_owner;
};
struct Rva008C6DC0Holder { int m_0; Rva008C6DC0Value* m_value; };
void aptMarkOwner(void* self, Rva008C6DC0Holder* holder)
{
	Rva008C6DC0Value* v = holder->m_value;
	bool notPooled = !v->m_pooled;
	if (!notPooled && v->m_type != 0x13)
		v->m_owner->m_flags |= 0x2000000;
}

// RVA 0x008C6DF0: adjacent action-table entry VA 0x012D5A84.
// The matching setter is entry VA 0x012D5A80 -> RVA 0x008C6DC0.
// Identical pooled/type guard and owner layout; this body clears bit 25.
void aptClearOwnerFlag_008C6DF0(void* self, Rva008C6DC0Holder* holder)
{
	Rva008C6DC0Value* v = holder->m_value;
	bool notPooled = !v->m_pooled;
	if (!notPooled && v->m_type != 0x13)
		v->m_owner->m_flags &= ~0x2000000u;
}

// The Apt action at opcode 0x0A (0x008C6E20) adds the top two numeric values.
// The retail callee set and the shared stack layout match the
// divide body, while the Apt handler slot and address identify this body.

unsigned int AptGetSwfVersion();
AptValue *__cdecl Rva008A4EA0MakeFloat(float);	// retail 0x008A4CD0 (AptFloatCreate.cpp)

// ?_FunctionRva008C6E20@AptActionInterpreter@@SAXPAV1@PAULocalContextT@1@@Z
void AptActionInterpreter::_FunctionRva008C6E20(
	AptActionInterpreter *interpreter, LocalContextT *)
{
	AptValue *top = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 1];
	AptValue *under = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 2];
	AptValue *result;

	if (AptGetSwfVersion() == 7
		&& (top->isUndefined() || under->isUndefined())
		&& (result = g_bfmeFallbackDB) != 0)
	{
	}
	else
	{
		float topValue = top->toNumber();
		float underValue = under->toNumber();

		result = ((AptValue *(__cdecl *)(float))Rva008A4EA0MakeFloat)(underValue + topValue);
	}

	for (int index = 1; index <= 2; ++index)
	{
		AptValue *value = interpreter->m_stack.m_values[interpreter->m_stack.m_count - index];

		if (!value->GetMaxRefCountHit())
			value->Release();
	}

	interpreter->m_stack.m_count -= 2;
	interpreter->m_stack.m_values[interpreter->m_stack.m_count++] = result;

	if (!result->GetMaxRefCountHit())
		result->AddRef();
}

// The Apt action handler at 0x008C6EE0 subtracts the top two numeric values.
// Its callee set and stack layout match the converted neighboring handlers.

// ?_FunctionRva008C6EE0@AptActionInterpreter@@SAXPAV1@PAULocalContextT@1@@Z
void AptActionInterpreter::_FunctionRva008C6EE0(
	AptActionInterpreter *interpreter, LocalContextT *)
{
	AptValue *top = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 1];
	AptValue *under = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 2];
	AptValue *result;

	if (AptGetSwfVersion() == 7
		&& (top->isUndefined() || under->isUndefined())
		&& (result = g_bfmeFallbackDB) != 0)
	{
	}
	else
	{
		float topValue = top->toNumber();
		float underValue = under->toNumber();

		result = ((AptValue *(__cdecl *)(float))Rva008A4EA0MakeFloat)(underValue - topValue);
	}

	for (int index = 1; index <= 2; ++index)
	{
		AptValue *value = interpreter->m_stack.m_values[interpreter->m_stack.m_count - index];

		if (!value->GetMaxRefCountHit())
			value->Release();
	}

	interpreter->m_stack.m_count -= 2;
	interpreter->m_stack.m_values[interpreter->m_stack.m_count++] = result;

	if (!result->GetMaxRefCountHit())
		result->AddRef();
}

// Open-BFME7: near-twin of the 0x008C72D0 handler's _FunctionRva008C72D0
// (0x008C72D0, 221 B) and the LessThan handler, retail
// 0x008C7060, 210 bytes. Same SWF-version-7 undefined-operand fast path
// reading g_bfmeFallbackDB, then both operands converted through AptValue::toNumber,
// but this opcode computes underValue / topValue and boxes the float result
// through the already-matched d_008a4cd0 (pinned _bfmeMakeF1239) rather than
// d_008996b0's bool box; a division-by-zero (topValue == g_rva01075350)
// falls back to the same g_bfmeFallbackDB sentinel reloaded fresh.
//
// IDENTITY: address-derived. Real opcode name not recovered (ActionScript
// divide); the callee set (AptGetSwfVersion x1, AptValue::toNumber x2,
// bfmeMakeF1239 x1)
// matches the sibling near-twins.

extern const float g_rva01075350;
void __cdecl d_008a4cd0(void);

// ?_FunctionRva008C7060@AptActionInterpreter@@SAXPAV1@PAULocalContextT@1@@Z
void AptActionInterpreter::_FunctionRva008C7060(
	AptActionInterpreter *interpreter, LocalContextT *)
{
	AptValue *top = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 1];
	AptValue *under = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 2];
	AptValue *result;

	if (AptGetSwfVersion() == 7
		&& (top->isUndefined() || under->isUndefined())
		&& (result = g_bfmeFallbackDB) != 0)
	{
	}
	else
	{
		float topValue = top->toNumber();
		float underValue = under->toNumber();

		if (topValue == g_rva01075350)
			result = g_bfmeFallbackDB;
		else
			result = ((AptValue *(__cdecl *)(float))d_008a4cd0)(underValue / topValue);
	}

	for (int index = 1; index <= 2; ++index)
	{
		AptValue *value = interpreter->m_stack.m_values[interpreter->m_stack.m_count - index];

		if (!value->GetMaxRefCountHit())
			value->Release();
	}

	interpreter->m_stack.m_count -= 2;
	interpreter->m_stack.m_values[interpreter->m_stack.m_count++] = result;

	if (!result->GetMaxRefCountHit())
		result->AddRef();
}

// ?_FunctionRva008C6FA0@AptActionInterpreter@@SAXPAV1@PAULocalContextT@1@@Z
void AptActionInterpreter::_FunctionRva008C6FA0(
	AptActionInterpreter *interpreter, LocalContextT *)
{
	AptValue *top = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 1];
	AptValue *under = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 2];
	AptValue *result;

	if (AptGetSwfVersion() == 7
		&& (top->isUndefined() || under->isUndefined())
		&& (result = g_bfmeFallbackDB) != 0)
	{
	}
	else
	{
		float topValue = top->toNumber();
		float underValue = under->toNumber();

		result = ((AptValue *(__cdecl *)(float))d_008a4cd0)(underValue * topValue);
	}

	for (int index = 1; index <= 2; ++index)
	{
		AptValue *value = interpreter->m_stack.m_values[interpreter->m_stack.m_count - index];

		if (!value->GetMaxRefCountHit())
			value->Release();
	}

	interpreter->m_stack.m_count -= 2;
	interpreter->m_stack.m_values[interpreter->m_stack.m_count++] = result;

	if (!result->GetMaxRefCountHit())
		result->AddRef();
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?d_008a4cd0@@YAXXZ=?Rva008A4EA0MakeFloat@@YAPAVAptValue@@M@Z")

// AptBoolean::Create is retail 0x008996B0.

void AptActionInterpreter::_FunctionAptActionEquals(
	AptActionInterpreter *interpreter, LocalContextT *)
{
	AptValue *top = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 1];
	AptValue *under = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 2];
	AptValue *result;

	if (AptGetSwfVersion() == 7
		&& (top->isUndefined() || under->isUndefined())
		&& (result = g_bfmeFallbackDB) != 0)
	{
	}
	else
	{
		float topValue = top->toNumber();
		float underValue = under->toNumber();
		float difference = topValue - underValue;

		difference = (float)fabs(difference);

		result = ((AptValue *(__cdecl *)(unsigned char))&AptBoolean::Create)(
			difference < 0.001);	// __real@3f50624dd2f1a9fc, retail 0x01075D80
	}

	for (int index = 1; index <= 2; ++index)
	{
		AptValue *value = interpreter->m_stack.m_values[interpreter->m_stack.m_count - index];

		if (!value->GetMaxRefCountHit())
			value->Release();
	}

	interpreter->m_stack.m_count -= 2;
	interpreter->m_stack.m_values[interpreter->m_stack.m_count++] = result;

	if (!result->GetMaxRefCountHit())
		result->AddRef();
}

// retail 0x008996B0, matched as ?Create@AptBoolean@@SAPAV1@_N@Z

void AptActionInterpreter::_FunctionAptActionLessThan(
	AptActionInterpreter *interpreter, LocalContextT *)
{
	AptValue *top = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 1];
	AptValue *under = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 2];
	AptValue *result;

	if (AptGetSwfVersion() == 7
		&& (top->isUndefined() || under->isUndefined())
		&& (result = g_bfmeFallbackDB) != 0)
	{
	}
	else
	{
		float topValue = top->toNumber();
		float underValue = under->toNumber();

		result = ((AptValue *(__cdecl *)(unsigned char))&AptBoolean::Create)(
			underValue < topValue);
	}

	for (int index = 1; index <= 2; ++index)
	{
		AptValue *value = interpreter->m_stack.m_values[interpreter->m_stack.m_count - index];

		if (!value->GetMaxRefCountHit())
			value->Release();
	}

	interpreter->m_stack.m_count -= 2;
	interpreter->m_stack.m_values[interpreter->m_stack.m_count++] = result;

	if (!result->GetMaxRefCountHit())
		result->AddRef();
}

// Open-BFME7: near-twin of AptActionInterpreter::_FunctionAptActionLessThan
// (0x008C7210, the LessThan handler). Same shape (SWF-version-7
// undefined-operand fast path, then the two operands converted through
// bfmeF1239, then a boolean packed through d_008996b0, then the same
// pop-two-refs/push-result stack tail), but this sibling opcode's fast-path
// fallback reads the same retail cell (VA 0x013379BC, owned by
// g_bfmeFallbackDB), and its "compare" is not `underValue < topValue`: both operands are
// tested for exact equality against g_rva01075350 (0.0f), consistent with
// the pinned name's "zero constant" origin -- an is-both-zero test rather
// than a less-than.
//
// IDENTITY: address-derived. Real opcode name not recovered; the callee set
// (AptGetSwfVersion x1, bfmeF1239 x2, d_008996b0 x1) matches the twin exactly.

void __cdecl d_008996b0(void);

// ?_FunctionRva008C72D0@AptActionInterpreter@@SAXPAV1@PAULocalContextT@1@@Z
void AptActionInterpreter::_FunctionRva008C72D0(
	AptActionInterpreter *interpreter, LocalContextT *)
{
	AptValue *top = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 1];
	AptValue *under = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 2];
	AptValue *result;

	if (AptGetSwfVersion() == 7
		&& (top->isUndefined() || under->isUndefined())
		&& (result = g_bfmeFallbackDB) != 0)
	{
	}
	else
	{
		float topValue = top->toNumber();
		float underValue = under->toNumber();
		int flag;

		if (topValue != g_rva01075350 && underValue != g_rva01075350)
			flag = 1;
		else
			flag = 0;

		result = ((AptValue *(__cdecl *)(unsigned char))d_008996b0)(flag);
	}

	for (int index = 1; index <= 2; ++index)
	{
		AptValue *value = interpreter->m_stack.m_values[interpreter->m_stack.m_count - index];

		if (!value->GetMaxRefCountHit())
			value->Release();
	}

	interpreter->m_stack.m_count -= 2;
	interpreter->m_stack.m_values[interpreter->m_stack.m_count++] = result;

	if (!result->GetMaxRefCountHit())
		result->AddRef();
}

// Open-BFME7: near-twin of the 0x008C72D0 handler's _FunctionRva008C72D0
// (0x008C72D0, 221 B) and the LessThan handler. Same shape (SWF
// version 7 undefined-operand fast path reading g_bfmeFallbackDB, then both
// operands converted through AptValue::toNumber, then a boolean packed through
// d_008996b0, then the same pop-two-refs/push-result stack tail), but this
// sibling opcode is an is-either-nonzero test (topValue != 0 || underValue
// != 0) rather than the 0x008C72D0 twin's is-both-nonzero test.
//
// IDENTITY: address-derived. Real opcode name not recovered; the callee set
// (AptGetSwfVersion x1, AptValue::toNumber x2, d_008996b0 x1) matches both twins.

void __cdecl d_008996b0(void);

// ?_FunctionRva008C73B0@AptActionInterpreter@@SAXPAV1@PAULocalContextT@1@@Z
void AptActionInterpreter::_FunctionRva008C73B0(
	AptActionInterpreter *interpreter, LocalContextT *)
{
	AptValue *top = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 1];
	AptValue *under = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 2];
	AptValue *result;

	if (AptGetSwfVersion() == 7
		&& (top->isUndefined() || under->isUndefined())
		&& (result = g_bfmeFallbackDB) != 0)
	{
	}
	else
	{
		float topValue = top->toNumber();
		float underValue = under->toNumber();
		int flag;

		if (topValue != g_rva01075350 || underValue != g_rva01075350)
			flag = 1;
		else
			flag = 0;

		result = ((AptValue *(__cdecl *)(unsigned char))d_008996b0)(flag);
	}

	for (int index = 1; index <= 2; ++index)
	{
		AptValue *value = interpreter->m_stack.m_values[interpreter->m_stack.m_count - index];

		if (!value->GetMaxRefCountHit())
			value->Release();
	}

	interpreter->m_stack.m_count -= 2;
	interpreter->m_stack.m_values[interpreter->m_stack.m_count++] = result;

	if (!result->GetMaxRefCountHit())
		result->AddRef();
}

// Pop the top entry, replace it with a factory product, and tail-release the old top.

class BfmeStack7490
{
public:
	int m_bfmeCount;					// +0x00
	int m_bfmeGap04;					// +0x04
	AptValue **m_bfmeArr;					// +0x08
};

	// retail 0x008996B0, matched as ?Create@AptBoolean@@SAPAV1@_N@Z

// ?bfmeSwapTop@@YAXPAVBfmeStack7490@@@Z
void __cdecl bfmeSwapTop(BfmeStack7490 *stack)
{
	AptValue *top = stack->m_bfmeArr[stack->m_bfmeCount - 1];

	top->AddRef();

	AptValue *again = stack->m_bfmeArr[stack->m_bfmeCount - 1];
	unsigned char mark = (unsigned char)(again->m_flags >> 30);

	if ((mark & 1) == 0)
		again->Release();

	stack->m_bfmeCount = stack->m_bfmeCount - 1;

	AptValue *fresh = ((AptValue *(__cdecl *)(unsigned char))&AptBoolean::Create)(
		!top->rva00898480Check());

	stack->m_bfmeArr[stack->m_bfmeCount] = fresh;
	stack->m_bfmeCount = stack->m_bfmeCount + 1;

	unsigned char freshMark = (unsigned char)(fresh->m_flags >> 30);

	if ((freshMark & 1) == 0)
		fresh->AddRef();

	top->Release();
}

class BfmeE1217
{
public:
	virtual void bfmeV1217A();
	virtual void bfmeV1217B();
	unsigned m_bfme04;
};

class BfmeA1217
{
public:
	int m_bfme00;
	int m_bfme04;
	BfmeE1217 **m_bfme08;
	char m_bfmePad0c[0x80 - 0x0c];
	int m_bfme80;
};

void bfmeGo1217(BfmeA1217 *a, const unsigned char **b)
{
	int n;
	BfmeE1217 *e;
	Rva00899560Pool *g;

	n = a->m_bfme00;
	if (n > a->m_bfme80) {
		e = a->m_bfme08[n - 1];
		if (!((unsigned char)(e->m_bfme04 >> 30) & 1))
			e->bfmeV1217B();
		--a->m_bfme00;
	}
	if (n == 1) {
		g = g_rva01337810GcRoots;
		if (g->m_count)
			g->rva008A30C0();
	}
}


// AptGetSwfVersion is defined in GlobalDwordGetters.cpp and returns
// the SWF version read by the retail undefined-value guard.

void AptActionInterpreter::_FunctionRva008C7BF0(
	AptActionInterpreter *interpreter, LocalContextT *)
{
	AptValue *value = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 1];
	AptValue *result;

	if (AptGetSwfVersion() == 7
		&& value->isUndefined()
		&& (result = g_bfmeFallbackDB) != 0)
	{
	}
	else
	{
		result = AptInteger::Create(value->toInteger());
	}

	AptValue *oldValue = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 1];
	if (!oldValue->GetMaxRefCountHit())
		oldValue->Release();

	interpreter->m_stack.m_count--;
	interpreter->m_stack.m_values[interpreter->m_stack.m_count++] = result;

	if (!result->GetMaxRefCountHit())
		result->AddRef();
}

// Retail 008C7D30, 433 bytes; address-derived name, not recovered identity.
// Layouts and hub ABI: docs/analysis/0x008985c0.md, sections B/C/E.
// +DD calls the landed char-input setter at 008927C0. +128 appends text
// through 0089EA60 (ECX handle, one char pointer, EAX receiver, ret4).

extern BfmeStringData3AF0 *g_stringBlock01338724;
extern void (__cdecl *g_bfmeSlot04VB)(void);

struct Rva008C3B60Node
{
    void *m_unknown00;
    unsigned m_flags;
    BfmeStringData3AF0 *m_data;
    Rva008C3B60Node *m_next;
};

extern Rva00899560Pool *g_rva01337810GcRoots;

static __forceinline Rva008C3B60Node *CreateStringRva008C7D30()
{
    Rva008C3B60Node *node = g_rva01338478NodeHead;
    if (node)
    {
        g_rva01338478NodeHead = node->m_next;
        g_rva01337810GcRoots->addOrClear((Rva008A9B00 *)node);
        if (node->m_data != sharedEmptyString012D5298())
            ((BfmeStrVKK *)&node->m_data)->bfmeTruncVKK(0);
        return node;
    }
    return (Rva008C3B60Node *)new Rva008A9B00;
}

struct TraceStateRva008C7D30
{
    int m_count, m_capacity;
    Rva8CD130Value **m_values;
};

void TraceRva008C7D30(TraceStateRva008C7D30 *state)
{
    Rva8CD130Value *value = state->m_values[state->m_count - 1];
    Rva8CD130String text;
    Rva008C3B60Node *fallback;
    if (AptGetSwfVersion() == 7 && value->isUndefined())
    {
        fallback = CreateStringRva008C7D30();
        // The global holds a string block, whose characters begin at +8.
        ((Rva008B2EA0Node *)fallback)->append((char *)g_stringBlock01338724 + 8);
        ((Rva8CD130Value *)fallback)->getName(&text);
        if (fallback)
            goto converted;
    }
    value->getName(&text);

converted:
    Rva8CD130String line("AptTrace: ");
    ((BfmeStrVKJ *)&line)->bfmeAssignVKJ(*(BfmeStrVKJ *)&text);
    line.rva0089EA60Append("\n");
    ((void (__cdecl *)(const char *, ...))g_bfmeSlot04VB)("%s", (char *)line.m_data + 8);

    Rva8CD130Value *old = state->m_values[state->m_count - 1];
    if (!old->maxRefCountHit())
        old->release();
    --state->m_count;
}

unsigned int bfmeNext1221();

void AptActionInterpreter::_FunctionAptActionRandom(
	AptActionInterpreter *interpreter, LocalContextT *)
{
	AptValue *value = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 1];
	int resultValue;

	if (value->isUndefined())
	{
		resultValue = 0;
	}
	else
	{
		int maximum = value->toInteger();
		resultValue = bfmeNext1221() % maximum;
	}

	AptValue *result = AptInteger::Create(resultValue);
	AptValue *oldValue = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 1];

	if (!oldValue->GetMaxRefCountHit())
		oldValue->Release();

	interpreter->m_stack.m_count--;
	interpreter->m_stack.m_values[interpreter->m_stack.m_count++] = result;

	if (!result->GetMaxRefCountHit())
		result->AddRef();
}

// RVA 008C7F70: convert the top integer to one repeated byte in a pooled string.
// 0089E030 initializes the string and returns this; its constructor ABI controls EH state 1.
// String layout and conversion ABI: docs/analysis/0x008985c0.md.

class RepeatedByteString0089E030 : public Rva8CD130String {
public:
    RepeatedByteString0089E030(int, unsigned);
};

class Value008C7950
{
public:
    virtual void retain();
    virtual void release();
    bool isUndefined() const { return ((m_flags >> 15) & 1) == 0; }
    bool flag30() const { return ((m_flags >> 30) & 1) != 0; }
    unsigned m_flags;
};

// 0x01337810: the Apt GC-root registry vector pointer, defined in
// game/Libraries/Source/Apt/Apt.cpp. The view type below is this TU's own.

struct Stack008C7950
{
    int m_count;
    unsigned m_unknown04;
    Value008C7950 **m_entries;
    __forceinline void pop() {
        Value008C7950 *old = m_entries[m_count - 1];
        if (!old->flag30()) old->release();
        --m_count;
    }
    __forceinline void push(Value008C7950 *v) {
        m_entries[m_count++] = v;
        if (!v->flag30()) v->retain();
    }
};

void IntegerString008C7F70(Stack008C7950 *state)
{
    Value008C7950 *value = state->m_entries[state->m_count - 1];
    if (!value->isUndefined()) {
        Rva008A9B00 *result = (*(Rva008A9B00 **)&g_rva01338478NodeHead);
        if (result) {
            (*(Rva008A9B00 **)&g_rva01338478NodeHead) = result->m_next;
            g_rva01337810GcRoots->addOrClear(result);
            if (((Rva8CD130String &)result->m_text).m_data != sharedEmptyString012D5298())
                reinterpret_cast<BfmeStrVKK *>(&((Rva8CD130String &)result->m_text))->bfmeTruncVKK(0);
        } else result = new Rva008A9B00;
        {
            ((Rva8CD130String &)result->m_text) = RepeatedByteString0089E030(((AptValue *)value)->toInteger(), 1);
        }
        state->pop();
        state->push((Value008C7950 *)result);
    } else {
        state->pop();
        state->push((Value008C7950 *)g_bfmeFallbackDB);
    }
}

// Push an integer Apt value created from the process-global seed.

extern int g_rva00891FA0Value;

struct BfmeStack8C8120
{
	int m_count;
	int m_reserved;
	AptInteger **m_values;
};

void __cdecl bfmePushInteger8C8120(BfmeStack8C8120 *stack)
{
	AptInteger *value = AptInteger::Create(g_rva00891FA0Value);
	stack->m_values[stack->m_count++] = value;
	if (((unsigned char)(value->m_flags >> 30) & 1) == 0)
		value->AddRef();
}

// The address-qualified handler at 0x008C8160 computes the numeric remainder.
// Extent: final ret at +0xDD; two INT3 bytes then independent EH prologue at 008C8240.
// Split the 491-byte scaffold at that witnessed boundary.

AptValue *Rva008A4EA0MakeFloat(float);
extern "C" double fmod(double, double);
#pragma intrinsic(fmod)

// ?_FunctionRva008C8160@AptActionInterpreter@@SAXPAV1@PAULocalContextT@1@@Z
void AptActionInterpreter::_FunctionRva008C8160(
	AptActionInterpreter *interpreter, LocalContextT *)
{
	AptValue *top = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 1];
	AptValue *under = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 2];
	AptValue *result;

	if (AptGetSwfVersion() == 7
		&& (top->isUndefined() || under->isUndefined())
		&& (result = g_bfmeFallbackDB) != 0)
	{
	}
	else
	{
        float topValue = top->toNumber();
        if (topValue == g_rva01075350) result = g_bfmeFallbackDB;
        else {
            float underValue = under->toNumber();
            result = Rva008A4EA0MakeFloat((float)fmod(underValue, topValue));
        }
	}

	for (int index = 1; index <= 2; ++index)
	{
		AptValue *value = interpreter->m_stack.m_values[interpreter->m_stack.m_count - index];

		if (!value->GetMaxRefCountHit())
			value->Release();
	}

	interpreter->m_stack.m_count -= 2;
	interpreter->m_stack.m_values[interpreter->m_stack.m_count++] = result;

	if (!result->GetMaxRefCountHit())
		result->AddRef();
}

// Apt opcode 0x44 handler (Flash ActionTypeOf, slot 0x00ED5B78 of the table at 0x00ED5A68):
// replaces the top value with a new string value whose text names the value's type.

typedef int Bool;

Rva008B2EA0Node *rva008B2EA0Create();

// Retail tests only AL after calling the landed Bool predicate, so the call reads it as bool.
typedef bool (Rva008A0F20Header::*Rva008A0F20BoolPredicate)() const;

extern void *g_rva008B2EA0Base;

// ?rva008C8350StackBuiltin@AptActionInterpreter@@SAXPAV1@PAULocalContextT@1@@Z
void AptActionInterpreter::rva008C8350StackBuiltin(
	AptActionInterpreter *interpreter, LocalContextT *)
{
	AptValue *top = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 1];
	Rva008B2EA0Node *result = rva008B2EA0Create();

	if ((top->m_flags & 0x8000) != 0)
	{
		if (top->isType(7) || top->isType(6))
			result->append((char *)(bfmeObjDAE[99].m_data + 1));
		else if (top->isType(5))
			result->append((char *)(bfmeObjDAE[39].m_data + 1));
		else if (((int)top->getType() == 1 || (int)top->getType() == 0x2a) && !top->isUndefined())
			result->append((char *)(bfmeObjDAE[157].m_data + 1));
		else if (top->isType(0x1b) || top->isType(0x16))
			result->append((char *)(bfmeObjDAE[100].m_data + 1));
		else if ((int)top->getType() >= 0x0c && (int)top->getType() <= 0x13 && !top->isUndefined())
		{
			if ((int)top->getType() == 0x0d || (int)top->getType() == 0x12)
				result->append((char *)(bfmeObjDAE[94].m_data + 1));
			else if ((reinterpret_cast<Rva008A0F20Header *>(top)->*
				reinterpret_cast<Rva008A0F20BoolPredicate>(&Rva008A0F20Header::isKind13))())
				result->append(g_stringBlock01338724 + 1);
			else
				result->append((char *)(bfmeObjDAE[100].m_data + 1));
		}
		else if ((int)top->getType() == 3)
			result->append((char *)g_rva008B2EA0Base + 8);
		else if (top->isUndefined())
			result->append(g_stringBlock01338724 + 1);
		else if ((int)top->getType() == 0x0a || (int)top->getType() == 9)
			result->append((char *)(bfmeObjDAE[55].m_data + 1));
	}
	else
		result->append(g_stringBlock01338724 + 1);

	AptValue *old = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 1];
	if (!old->GetMaxRefCountHit())
		old->Release();

	interpreter->m_stack.m_count--;
	interpreter->m_stack.m_values[interpreter->m_stack.m_count++] =
		reinterpret_cast<AptValue *>(result);

	AptValue *resultValue = reinterpret_cast<AptValue *>(result);
	if (!resultValue->GetMaxRefCountHit())
		resultValue->AddRef();
}

// RVA 008C8500: mixed-value addition. Keep the verified static 008C6C20 helper
// in this TU: VC7.1 uses ECX plus one caller-cleaned stack argument for it.
// Both the 817-byte caller and the copied 413-byte helper were probed exact.

// 0x01337810: the Apt GC-root registry vector pointer, defined in
// game/Libraries/Source/Apt/Apt.cpp. The view type here is this TU's own.

// The 0x008C6C20 body registers the pooled node through a reference to the
// count, unlike the other inline copies in this file.
static __forceinline void addRootRva008C6C20(Rva008C3B60Node *node)
{
    int &count = g_rva01337810GcRoots->m_count;
    if (count >= g_rva01337810GcRoots->m_capacity)
        node->m_flags &= 0xbfffffff;
    else
    {
        g_rva01337810GcRoots->m_items[count] = (Rva008A9B00 *)node;
        ++count;
    }
}
static __forceinline Rva008C3B60Node *CreateStringRva008C6C20()
{
    Rva008C3B60Node *node = g_rva01338478NodeHead;
    if (node)
    {
        g_rva01338478NodeHead = node->m_next;
        addRootRva008C6C20(node);
        if (node->m_data != sharedEmptyString012D5298())
            ((BfmeStrVKK *)&node->m_data)->bfmeTruncVKK(0);
        return node;
    }
    return (Rva008C3B60Node *)new Rva008A9B00;
}

// ?StringConcatRva008C6C20@@YAPAURva008C3B60Node@@PAVRva8CD130Value@@0@Z
static __declspec(noinline) Rva008C3B60Node *StringConcatRva008C6C20(
    Rva8CD130Value *first, Rva8CD130Value *second)
{
    Rva008C3B60Node *node = CreateStringRva008C6C20();
    if (((AptValue *)first)->isString())
        *(Rva8CD130String *)&node->m_data = first->string();
    else
        first->getName((Rva8CD130String *)&node->m_data);
    if (((AptValue *)second)->isString())
        ((BfmeStrVKJ *)&node->m_data)->bfmeAssignVKJ(*(BfmeStrVKJ *)&second->string());
    else
    {
        Rva8CD130String text;
        second->getName(&text);
        ((BfmeStrVKJ *)&node->m_data)->bfmeAssignVKJ(*(BfmeStrVKJ *)&text);
    }
    return node;
}

AptValue *Rva008A4EA0MakeFloat(float);
Rva008B2EA0Node *rva008B2EA0Create();
struct Stack008C8500 {
    int m_count, m_capacity;
    Rva8CD130Value **m_values;
    __forceinline void pop(int n) {
        for(int i=1;i<=n;++i) {
            Rva8CD130Value *v=m_values[m_count-i];
            if (!v->maxRefCountHit()) v->release();
        }
        m_count-=n;
    }
    __forceinline void push(Rva8CD130Value *v) {
        m_values[m_count++]=v;
        if(!v->maxRefCountHit()) v->addRef();
    }
};
void AddValues008C8500(Stack008C8500 *state) {
    Rva8CD130Value *under=state->m_values[state->m_count-2];
    Rva8CD130Value *top=state->m_values[state->m_count-1];
    int version=AptGetSwfVersion();
    if (((AptValue *)top)->isString() || ((AptValue *)under)->isString()) {
        if(version==7) {
            Rva008B2EA0Node *created=rva008B2EA0Create();
            created->append(g_stringBlock01338724+1);
            if(top->isUndefined()) top=(Rva8CD130Value *)created;
            if(under->isUndefined()) under=(Rva8CD130Value *)created;
        }
        Rva008C3B60Node *result=StringConcatRva008C6C20(under,top);
        state->pop(2); state->push((Rva8CD130Value *)result);
    } else if ((top->isType(7) || under->isType(7)) && !top->isType(6) && !under->isType(6)) {
        if(version==7 && (top->isUndefined() || under->isUndefined())) {
            state->pop(2); state->push((Rva8CD130Value *)g_bfmeFallbackDB); return;
        }
        int right=((AptValue *)top)->toInteger();
        int left=((AptValue *)under)->toInteger();
        state->pop(2);
        state->push((Rva8CD130Value *)AptInteger::Create(left+right));
    } else {
        if(version==7 && (top->isUndefined() || under->isUndefined())) {
            state->pop(2); state->push((Rva8CD130Value *)g_bfmeFallbackDB); return;
        }
        float right=((AptValue *)top)->toNumber();
        float left=((AptValue *)under)->toNumber();
        state->pop(2);
        state->push((Rva8CD130Value *)Rva008A4EA0MakeFloat(left+right));
    }
}

// Address-qualified mixed string/integer/float ordering action.
extern "C" int strcmp(const char *, const char *);
struct StringHandle008C8840 { void *data; __forceinline int compare(const StringHandle008C8840 &other) const { return strcmp((const char *)data+8,(const char *)other.data+8); } };

extern "C" void __cdecl __identifier("?Rva008C4A30Check@@YA_NPAVRva8CD130Value@@@Z")();
struct Stack008C8840 {
    int m_count, m_capacity;
    AptValue **m_values;
    __forceinline void pop(int n) {
        for (int i=1;i<=n;++i) {
            AptValue *v=m_values[m_count-i];
            if (!v->GetMaxRefCountHit()) v->Release();
        }
        m_count-=n;
    }
    __forceinline void push(AptValue *v) {
        m_values[m_count++]=v;
        if (!v->GetMaxRefCountHit()) v->AddRef();
    }
};
void LessThan008C8840(Stack008C8840 *state) {
    AptValue *under=state->m_values[state->m_count-2];
    AptValue *top=state->m_values[state->m_count-1];
    if (AptGetSwfVersion()==7 && (top->isUndefined() || under->isUndefined())) {
        state->pop(2); state->push(g_bfmeFallbackDB); return;
    }
    int comparison;
    if (top->isString() && under->isString()) {
        comparison=fields(under)->text().compare(fields(top)->text())<0;
    } else {
        if (((bool (__cdecl *)(AptValue *))__identifier("?Rva008C4A30Check@@YA_NPAVRva8CD130Value@@@Z"))(top) || ((bool (__cdecl *)(AptValue *))__identifier("?Rva008C4A30Check@@YA_NPAVRva8CD130Value@@@Z"))(under)) {
            state->pop(2); state->push(g_bfmeFallbackDB); return;
        }
        if (top->isFloat() || under->isFloat()) {
            float left=under->toNumber();
            float right=top->toNumber();
            comparison=left<right;
        } else {
            int left=under->toInteger();
            int right=top->toInteger();
            comparison=left<right;
        }
    }
    under=AptBoolean::Create(comparison != 0);
    state->pop(2); state->push(under);
}

// RVA 008C9B70, 612 bytes. Opaque name: retail state +0 count, +8 array.
// String layout and conversion ABI: docs/analysis/0x008985c0.md.
// cdecl state pointer; special getter==7 undefined arm and general conversion.

class Value008C9B70
{
public:
    virtual void retain();
    virtual void release();
    bool flag30() const { return ((m_flags >> 30) & 1) != 0; }
    bool isUndefined() const { return ((m_flags >> 15) & 1) == 0; }
    unsigned type() const { return m_flags & 0x3f; }
    unsigned m_flags;
};

struct BfmeRegistryKind1
{
    int m_capacity, m_count;
    void **m_entries;
    void addOrClear(Rva008A9B00 *obj)
    {
        int index = m_count;
        int *pcount = &m_count;
        int cap = m_capacity;
        if (index >= cap) { obj->m_flags &= ~0x40000000; return; }
        m_entries[index] = obj;
        ++*pcount;
    }
};
struct Rva00899560Pool;
struct Stack008C9B70
{
    int m_count;
    unsigned m_unknown04;
    Value008C9B70 **m_entries;
};

extern unsigned int AptGetSwfVersion();

// Retail +DE..EA loads a shared block then passes its characters at +8.
BfmeStringData3AF0 *g_stringBlock01338724 = 0;

__forceinline Rva008A9B00 *makeString008C9B70()
{
    Rva008A9B00 *result = (*(Rva008A9B00 **)&g_rva01338478NodeHead);
    if (result)
    {
        (*(Rva008A9B00 **)&g_rva01338478NodeHead) = result->m_next;
        ((BfmeRegistryKind1 *)g_rva01337810GcRoots)->addOrClear(result);
        if (((Rva8CD130String &)result->m_text).m_data != sharedEmptyString012D5298())
            reinterpret_cast<BfmeStrVKK *>(&((Rva8CD130String &)result->m_text))->bfmeTruncVKK(0);
    }
    else result = new Rva008A9B00;
    return result;
}

void stackString008C9B70(Stack008C9B70 *state)
{
    Value008C9B70 *value = state->m_entries[state->m_count - 1];
    unsigned kind = value->type();
    if ((kind == 1 || kind == 42) && !value->isUndefined()) return;
    if (AptGetSwfVersion() == 7 && value->isUndefined())
    {
        Rva008A9B00 *result = makeString008C9B70();
        reinterpret_cast<Rva008B2EA0Node *>(result)->append(g_stringBlock01338724 + 1);
        Value008C9B70 *old = state->m_entries[state->m_count - 1];
        if (!old->flag30()) old->release();
        --state->m_count;
        state->m_entries[state->m_count++] = (Value008C9B70 *)result;
        if (!((Value008C9B70 *)result)->flag30()) ((Value008C9B70 *)result)->retain();
        return;
    }
    Rva8CD130String text;
    reinterpret_cast<Rva8CD130Value *>(value)->getName(&text);
    Value008C9B70 *old = state->m_entries[state->m_count - 1];
    if (!old->flag30()) old->release();
    --state->m_count;
    Rva008A9B00 *result = makeString008C9B70();
    ((Rva8CD130String &)result->m_text) = text;
    state->m_entries[state->m_count++] = (Value008C9B70 *)result;
    if (!((Value008C9B70 *)result)->flag30()) ((Value008C9B70 *)result)->retain();
}

// Duplicate a stack top and retain its counted value unless saturated.
class BfmeValue8C9DE0
{
public:
	virtual void addRef();
	unsigned m_flags;
};

struct BfmeStack8C9DE0
{
	int m_count;
	int m_reserved;
	BfmeValue8C9DE0 **m_values;
};

void __cdecl bfmeDuplicateStackTop8C9DE0(BfmeStack8C9DE0 *stack)
{
	BfmeValue8C9DE0 *value = stack->m_values[stack->m_count - 1];
	stack->m_values[stack->m_count++] = value;
	if (((unsigned char)(value->m_flags >> 30) & 1) == 0)
		value->addRef();
}

void AptActionInterpreter::_FunctionAptActionSwap(
	AptActionInterpreter *interpreter, LocalContextT *)
{
	AptValue *top = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 1];
	AptValue *under = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 2];

	top->AddRef();
	under->AddRef();

	for (int index = 1; index <= 2; ++index)
	{
		AptValue *value = interpreter->m_stack.m_values[interpreter->m_stack.m_count - index];

		if (!value->GetMaxRefCountHit())
			value->Release();
	}

	interpreter->m_stack.m_count -= 2;
	interpreter->m_stack.m_values[interpreter->m_stack.m_count++] = top;

	if (!top->GetMaxRefCountHit())
		top->AddRef();

	interpreter->m_stack.m_values[interpreter->m_stack.m_count++] = under;

	if (!under->GetMaxRefCountHit())
		under->AddRef();

	top->Release();
	under->Release();
}

class BfmeE1239
{
public:
	virtual void bfmeV1239A();
	virtual void bfmeV1239B();
	unsigned m_bfme04;
};

class BfmeA1239
{
public:
	int m_bfme00;
	int m_bfme04;
	BfmeE1239 **m_bfme08;
};

// Retail calls the numeric coercion and factory bodies owned by the Apt TUs:
// 00898300, 008983D0, 008A11E0 and 008A4CD0. No Apt header exists in game/.

unsigned int AptGetSwfVersion(void);
AptValue *Rva008A4EA0MakeFloat(float value);

void bfmeGo1239(BfmeA1239 *a)
{
	BfmeE1239 *e;
	BfmeE1239 *v;

	e = a->m_bfme08[a->m_bfme00 - 1];

	v = 0;
	if (AptGetSwfVersion() == 7 && ((unsigned char)(~(e->m_bfme04 >> 15)) & 1))
		v = (BfmeE1239 *)g_bfmeFallbackDB;

	if (!v) {
		if ((e->m_bfme04 & 0x3f) == 7 && !((unsigned char)(~(e->m_bfme04 >> 15)) & 1))
			v = (BfmeE1239 *)AptInteger::Create(((AptValue *)e)->toInteger() + 1);
		else
			// VA 01075334 holds the four-byte 1.0f operand, independently
			// verified by data_rows.csv and AptValue::toNumber.
			v = (BfmeE1239 *)Rva008A4EA0MakeFloat(((AptValue *)e)->toNumber() + 1.0f);
	}

	e = a->m_bfme08[a->m_bfme00 - 1];
	if (!((unsigned char)(e->m_bfme04 >> 30) & 1))
		e->bfmeV1239B();
	--a->m_bfme00;
	a->m_bfme08[a->m_bfme00] = v;
	++a->m_bfme00;
	if (!((unsigned char)(v->m_bfme04 >> 30) & 1))
		v->bfmeV1239A();
}

class BfmeE1240
{
public:
	virtual void bfmeV1240A();
	virtual void bfmeV1240B();
	int bfmeVal1240();
	float bfmeF1240();
	unsigned m_bfme04;
};

class BfmeA1240
{
public:
	int m_bfme00;
	int m_bfme04;
	BfmeE1240 **m_bfme08;
};

extern float g_bfmeDefaultBU;

extern "C" int bfmeQuery1240(void);
extern "C" BfmeE1240 *bfmeMake1240(int a);
extern "C" BfmeE1240 *bfmeMakeF1240(float a);

void bfmeGo1240(BfmeA1240 *a)
{
	BfmeE1240 *e;
	BfmeE1240 *v;

	e = a->m_bfme08[a->m_bfme00 - 1];

	v = 0;
	if (bfmeQuery1240() == 7 && ((unsigned char)(~(e->m_bfme04 >> 15)) & 1))
		v = (BfmeE1240 *)g_bfmeFallbackDB;

	if (!v) {
		if ((e->m_bfme04 & 0x3f) == 7 && !((unsigned char)(~(e->m_bfme04 >> 15)) & 1))
			v = bfmeMake1240(e->bfmeVal1240() - 1);
		else
			v = bfmeMakeF1240(e->bfmeF1240() - g_bfmeDefaultBU);
	}

	e = a->m_bfme08[a->m_bfme00 - 1];
	if (!((unsigned char)(e->m_bfme04 >> 30) & 1))
		e->bfmeV1240B();
	--a->m_bfme00;
	a->m_bfme08[a->m_bfme00] = v;
	++a->m_bfme00;
	if (!((unsigned char)(v->m_bfme04 >> 30) & 1))
		v->bfmeV1240A();
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?bfmeF1240@BfmeE1240@@QAEMXZ=?toNumber@AptValue@@QAEMXZ")
#pragma comment(linker, "/alternatename:?bfmeVal1240@BfmeE1240@@QAEHXZ=?toInteger@AptValue@@QBEHXZ")
#pragma comment(linker, "/alternatename:_bfmeMake1240=?Create@AptInteger@@SAPAV1@H@Z")
#pragma comment(linker, "/alternatename:_bfmeMakeF1240=?Rva008A4EA0MakeFloat@@YAPAVAptValue@@M@Z")
#pragma comment(linker, "/alternatename:_bfmeQuery1240=?AptGetSwfVersion@@YAIXZ")

void AptActionInterpreter::_FunctionAptActionBitAnd(
	AptActionInterpreter *interpreter, LocalContextT *)
{
	AptValue *top = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 1];
	AptValue *under = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 2];
	AptValue *result;

	if (AptGetSwfVersion() == 7
		&& (top->isUndefined() || under->isUndefined())
		&& (result = g_bfmeFallbackDB) != 0)
	{
		// SWF 7 preserves undefined instead of coercing it through integer arithmetic.
	}
	else
	{
		int topValue = top->toInteger();
		int underValue = under->toInteger();

		result = AptInteger::Create(underValue & topValue);
	}

	for (int index = 1; index <= 2; ++index)
	{
		AptValue *value = interpreter->m_stack.m_values[interpreter->m_stack.m_count - index];

		if (!value->GetMaxRefCountHit())
			value->Release();
	}

	interpreter->m_stack.m_count -= 2;
	interpreter->m_stack.m_values[interpreter->m_stack.m_count++] = result;

	if (!result->GetMaxRefCountHit())
		result->AddRef();
}

void AptActionInterpreter::_FunctionAptActionBitOr(
	AptActionInterpreter *interpreter, LocalContextT *)
{
	AptValue *top = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 1];
	AptValue *under = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 2];
	AptValue *result;

	if (AptGetSwfVersion() == 7
		&& (top->isUndefined() || under->isUndefined())
		&& (result = g_bfmeFallbackDB) != 0)
	{
		// SWF 7 preserves undefined instead of coercing it through integer arithmetic.
	}
	else
	{
		int topValue = top->toInteger();
		int underValue = under->toInteger();

		result = AptInteger::Create(underValue | topValue);
	}

	for (int index = 1; index <= 2; ++index)
	{
		AptValue *value = interpreter->m_stack.m_values[interpreter->m_stack.m_count - index];

		if (!value->GetMaxRefCountHit())
			value->Release();
	}

	interpreter->m_stack.m_count -= 2;
	interpreter->m_stack.m_values[interpreter->m_stack.m_count++] = result;

	if (!result->GetMaxRefCountHit())
		result->AddRef();
}

void AptActionInterpreter::_FunctionAptActionBitXor(
	AptActionInterpreter *interpreter, LocalContextT *)
{
	AptValue *top = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 1];
	AptValue *under = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 2];
	AptValue *result;

	if (AptGetSwfVersion() == 7
		&& (top->isUndefined() || under->isUndefined())
		&& (result = g_bfmeFallbackDB) != 0)
	{
		// SWF 7 preserves undefined instead of coercing it through integer arithmetic.
	}
	else
	{
		int topValue = top->toInteger();
		int underValue = under->toInteger();

		result = AptInteger::Create(underValue ^ topValue);
	}

	for (int index = 1; index <= 2; ++index)
	{
		AptValue *value = interpreter->m_stack.m_values[interpreter->m_stack.m_count - index];

		if (!value->GetMaxRefCountHit())
			value->Release();
	}

	interpreter->m_stack.m_count -= 2;
	interpreter->m_stack.m_values[interpreter->m_stack.m_count++] = result;

	if (!result->GetMaxRefCountHit())
		result->AddRef();
}

void AptActionInterpreter::_FunctionAptActionBitLShift(
	AptActionInterpreter *interpreter, LocalContextT *)
{
	AptValue *top = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 1];
	AptValue *under = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 2];
	AptValue *result;

	if (AptGetSwfVersion() == 7
		&& (under->isUndefined() || top->isUndefined())
		&& (result = g_bfmeFallbackDB) != 0)
	{
		// SWF 7 preserves undefined instead of coercing it through integer arithmetic.
	}
	else
	{
		int shift = top->toInteger();
		int underValue = under->toInteger();

		result = AptInteger::Create(underValue << shift);
	}

	for (int index = 1; index <= 2; ++index)
	{
		AptValue *value = interpreter->m_stack.m_values[interpreter->m_stack.m_count - index];

		if (!value->GetMaxRefCountHit())
			value->Release();
	}

	interpreter->m_stack.m_count -= 2;
	interpreter->m_stack.m_values[interpreter->m_stack.m_count++] = result;

	if (!result->GetMaxRefCountHit())
		result->AddRef();
}

void AptActionInterpreter::_FunctionAptActionBitRShift(
	AptActionInterpreter *interpreter, LocalContextT *)
{
	AptValue *top = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 1];
	AptValue *under = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 2];
	AptValue *result;

	if (AptGetSwfVersion() == 7
		&& (under->isUndefined() || top->isUndefined())
		&& (result = g_bfmeFallbackDB) != 0)
	{
		// SWF 7 preserves undefined instead of coercing it through integer arithmetic.
	}
	else
	{
		int shift = top->toInteger();
		int underValue = under->toInteger();

		result = AptInteger::Create(underValue >> shift);
	}

	for (int index = 1; index <= 2; ++index)
	{
		AptValue *value = interpreter->m_stack.m_values[interpreter->m_stack.m_count - index];

		if (!value->GetMaxRefCountHit())
			value->Release();
	}

	interpreter->m_stack.m_count -= 2;
	interpreter->m_stack.m_values[interpreter->m_stack.m_count++] = result;

	if (!result->GetMaxRefCountHit())
		result->AddRef();
}

// Apt opcode-table entry 0x66.
// Boundary and ABI evidence: targets/game/reverse/identity_evidence/008CA3A0-boundary.md

struct AptStringData
{
    unsigned short m_refs;
    unsigned short m_length;
    unsigned int m_capacity;
    char m_text[1];
};

// ?_FunctionRva008CA3A0@AptActionInterpreter@@SAXPAV1@PAULocalContextT@1@@Z
void AptActionInterpreter::_FunctionRva008CA3A0(AptActionInterpreter *interpreter, LocalContextT *)
{
    AptValue *under = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 2];
    AptValue *top = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 1];
    int equal = 0;
    if (top->getType() == 19) top = g_bfmeFallbackDB;
    if (under->getType() == 19) under = g_bfmeFallbackDB;
    if (AptGetSwfVersion() == 7)
    {
        if (top->isUndefined()) ++equal;
        if (under->isUndefined()) ++equal;
        if (equal > 0)
        {
            for (int index = 1; index <= 2; ++index)
            {
                AptValue *value = interpreter->m_stack.m_values[interpreter->m_stack.m_count - index];
                if (!value->GetMaxRefCountHit()) value->Release();
            }
            interpreter->m_stack.m_count -= 2;
            AptValue *result = AptBoolean::Create(equal == 2);
            interpreter->m_stack.m_values[interpreter->m_stack.m_count++] = result;
            if (!result->GetMaxRefCountHit()) result->AddRef();
            return;
        }
    }
    if (((top->isInteger() || top->isFloat()) && (under->isInteger() || under->isFloat())) || top->getType() == under->getType())
    {
        switch (top->getType())
        {
        case 1:
        case 42:
        {
            AptValue *topString = fields(top)->stringValue();
            AptValue *underString = fields(under)->stringValue();
            AptStringData *a = fields(topString)->stringData();
            AptStringData *b = fields(underString)->stringData();
            if (b->m_length != a->m_length) break;
            if (b != a && _strcmpi(b->m_text, a->m_text) != 0) break;
            equal = 1;
            break;
        }
        case 6:
        {
            float a = top->toNumber();
            if (under->isInteger()) equal = fabs(a - under->toInteger()) < 0.001f;
            else equal = fabs(a - under->toNumber()) < 0.001f;
            break;
        }
        case 5:
        case 7:
        {
            int a = top->toInteger();
            if (under->isInteger()) equal = a == under->toInteger();
            else equal = fabs((float)a - under->toNumber()) < 0.001f;
            break;
        }
        default:
            equal = top == under;
        }
    }
    for (int index = 1; index <= 2; ++index)
    {
        AptValue *value = interpreter->m_stack.m_values[interpreter->m_stack.m_count - index];
        if (!value->GetMaxRefCountHit()) value->Release();
    }
    interpreter->m_stack.m_count -= 2;
    AptValue *result = AptBoolean::Create(equal != 0);
    interpreter->m_stack.m_values[interpreter->m_stack.m_count++] = result;
    if (!result->GetMaxRefCountHit()) result->AddRef();
}

// Address-qualified mixed string/integer/float ordering action, retail
// 0x008CA6A0: slot 0x67 (SWF ActionGreater) of the Apt opcode table based at
// 0x00ED5A68. It is LessThan008C8840 with the operands' order reversed, no
// 0x008C4A30 guard, and a case-insensitive string compare that treats one
// shared string as equal.
extern "C" int _strcmpi(const char *, const char *);
struct StringHandle008CA6A0 {
    void *data;
    __forceinline int compare(const StringHandle008CA6A0 &other) const {
        if (data == other.data) return 0;
        return _strcmpi((const char *)data+8,(const char *)other.data+8);
    }
};

struct Stack008CA6A0 {
    int m_count, m_capacity;
    AptValue **m_values;
    __forceinline void pop(int n) {
        for (int i=1;i<=n;++i) {
            AptValue *v=m_values[m_count-i];
            if (!v->GetMaxRefCountHit()) v->Release();
        }
        m_count-=n;
    }
    __forceinline void push(AptValue *v) {
        m_values[m_count++]=v;
        if (!v->GetMaxRefCountHit()) v->AddRef();
    }
};
void Greater008CA6A0(Stack008CA6A0 *state) {
    AptValue *under=state->m_values[state->m_count-2];
    AptValue *top=state->m_values[state->m_count-1];
    if (AptGetSwfVersion()==7 && (top->isUndefined() || under->isUndefined())) {
        state->pop(2); state->push(g_bfmeFallbackDB); return;
    }
    int comparison=0;
    if (top->isString() && under->isString()) {
        if (((const StringHandle008CA6A0 &)fields(under)->text()).compare(((const StringHandle008CA6A0 &)fields(top)->text()))>0) comparison=1;
    } else if (top->isFloat() || under->isFloat()) {
        float left=under->toNumber();
        float right=top->toNumber();
        comparison=left>right;
    } else {
        int left=under->toInteger();
        int right=top->toInteger();
        comparison=left>right;
    }
    under=AptBoolean::Create(comparison != 0);
    state->pop(2); state->push(under);
}

// EA Apt ActionScript GotoFrame (opcode 0x81), retail 0x008CA890. The
// interpreter's opcode table is indexed by the Flash action code from
// 0x00ED5A68 (see the StoreRegister handler), which puts this
// body in slot 0x81 at 0x00ED5C6C.
//
// The operand is the frame as an aligned dword. The target is the context's
// +8 object when it is a sprite with its +4 flag word's bit 15 set, else
// the +4 object under the same test (that one is not null-checked, as
// retail reads it unguarded). The sprite goes to the frame through
// 0x008D2130 and its +0x50 record's +0x1C flags lose bit 25. Afterwards the
// idle hook runs when it is enabled and the interpreter's stack is empty.

class AptObject
{
public:
	void bfmeStepCBC( int frame );

	int m_pad00;
	unsigned int m_flags;
	char m_pad08[0x48];
	struct State { char m_pad[0x1C]; unsigned int m_flags; } *m_state;
};
// The 0x008D2130 method's pinned spelling.

static inline bool isTargetSprite( const AptObject *o )
{
	int kind = o->m_flags & 0x3F;
	return kind >= 12 && kind <= 19 && !( (unsigned char)~( o->m_flags >> 15 ) & 1 );
}

// Retail 0x01337810 is ?g_rva01337810GcRoots@@3PAURva00899560Pool@@A (data_rows.csv,
// Apt/Apt.cpp); g_rva8CD130IdleHook was only a pin.
// The native tail jump at 0x008CA917 reaches this existing registry-drain
// owner at 0x008A30C0 with the same ECX and no stack arguments.

#define g_rva8CD130IdleHook ( *(Rva00899560Pool **)&g_rva01337810GcRoots )

void AptActionInterpreter::_FunctionAptActionGotoFrame(
	AptActionInterpreter *interpreter, LocalContextT *context)
{
	const unsigned char *p = (const unsigned char *)(((unsigned int)context->m_pc + 3) & ~3u);
	context->m_pc = p + 4;

	AptObject *target = 0;
	if ( (AptObject *)context->m_scope && isTargetSprite( (AptObject *)context->m_scope ) )
		target = (AptObject *)context->m_scope;
	else if ( isTargetSprite( (AptObject *)context->m_owner ) )
		target = (AptObject *)context->m_owner;
	if ( target )
	{
		( (BfmeThingCBC *)target )->bfmeStepCBC( *(const int *)p );
		target->m_state->m_flags &= ~0x02000000u;
	}

	if ( ( (Rva8CCED0IdleHook *)g_rva8CD130IdleHook )->m_enabled && interpreter->m_stack.m_count == 0 )
		g_rva8CD130IdleHook->rva008A30C0();
}

// EA Apt ActionScript StoreRegister (opcode 0x87), retail 0x008CA920.
// The interpreter's opcode table in .data is indexed by the Flash action
// code: Equals (0x0E, 0x008C7140) sits at 0x00ED5AA0 and BitAnd (0x60,
// 0x008CA030) at 0x00ED5BE8, which puts the table base at 0x00ED5A68 and
// this body in slot 0x87 at 0x00ED5C84.
//
// The operand is the register index as an aligned dword.  The top of the
// stack replaces that register, releasing the old value and adding a
// reference to the new one.  Retail tests whether the +0x58 register array
// is the +0x54 one and then runs the same store in both branches, re-reading
// the operand each time; the two arms are kept that way.

void AptActionInterpreter::_FunctionAptActionStoreRegister(
	AptActionInterpreter *interpreter, LocalContextT *context)
{
	const unsigned char *p = (const unsigned char *)(((unsigned int)context->m_pc + 3) & ~3u);
	context->m_pc = p + 4;
	if (interpreter->m_registers58 != interpreter->m_registers54)
	{
		if (interpreter->m_registers58[*(const int *)p])
			interpreter->m_registers58[*(const int *)p]->Release();
		interpreter->m_registers58[*(const int *)p] = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 1];
		if (interpreter->m_registers58[*(const int *)p])
			interpreter->m_registers58[*(const int *)p]->AddRef();
	}
	else
	{
		if (interpreter->m_registers58[*(const int *)p])
			interpreter->m_registers58[*(const int *)p]->Release();
		interpreter->m_registers58[*(const int *)p] = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 1];
		if (interpreter->m_registers58[*(const int *)p])
			interpreter->m_registers58[*(const int *)p]->AddRef();
	}
}

// ?_FunctionAptActionPush@AptActionInterpreter@@SAXPAV1@PAULocalContextT@1@@Z

// EA Apt ActionScript Push (opcode 0x96), retail 0x008CA9D0: slot 0x96 of
// the opcode table based at 0x00ED5A68 (see
// the StoreRegister handler), at 0x00ED5CC0.
//
// Apt pre-resolves a push into an aligned count and a pointer to the
// pushed values.  A value of type 8 names a constant-pool entry (+0x60) and
// one of type 4 names a register (+0x58, an empty register pushing the
// undefined value); anything else is pushed as it is.

// retail 0x013379BC; defined as g_bfmeFallbackDB (the fallback push handler)

void AptActionInterpreter::_FunctionAptActionPush(
	AptActionInterpreter *interpreter, LocalContextT *context)
{
	const unsigned char *p = (const unsigned char *)(((unsigned int)context->m_pc + 3) & ~3u);
	context->m_pc = p + 8;
	for (int i = 0; i < *(const int *)p; i++)
	{
		AptValue *value = (*(AptValue ***)(p + 4))[i];
		if (value->getType() == 8 && !value->isUndefined())
			interpreter->push(interpreter->m_constants[fields(value)->m_index]);
		else if (value->getType() == 4 && !value->isUndefined())
		{
			// Retail loads the register table before the index: read it first.
			AptValue *r = (*(AptValue **const volatile *)&interpreter->m_registers58)[fields(value)->m_index];
			if (r)
				interpreter->push(r);
			else
				interpreter->push(g_bfmeFallbackDB);
		}
		else
			interpreter->push(value);
	}
}

class BfmeA1218
{
public:
	int m_bfme00;
	int m_bfme04;
	AptValue **m_bfme08;
};

void bfmeGo1218(BfmeA1218 *a, const unsigned char **b)
{
	const unsigned char *p;
	AptValue *e;
	Rva00899560Pool *g;

	p = (const unsigned char *)(((unsigned int)*b + 3) & 0xfffffffc);
	*b = p + 4;
	e = a->m_bfme08[a->m_bfme00 - 1];
	if (!((unsigned char)(e->m_flags >> 30) & 1))
		e->Release();
	--a->m_bfme00;
	if (e->rva00898480Check() == 1)
		*b += *(const int *)p;
	g = g_rva01337810GcRoots;
	if (g->m_count && a->m_bfme00 == 0)
	{
		g->rva008A30C0();
	}
}

// Advance an aligned cursor by a length encoded in its leading dword.
struct BfmeCursor8CAE00
{
	unsigned char *m_next;
};

void __cdecl bfmeAdvanceCursor8CAE00(int *target, BfmeCursor8CAE00 *cursor)
{
	unsigned char *aligned = (unsigned char *)(((unsigned)cursor->m_next + 3) & ~3u);
	cursor->m_next = aligned + 4;
	cursor->m_next += *(unsigned *)aligned;
	if (g_rva01337810GcRoots->m_count != 0 && *target == 0)
		g_rva01337810GcRoots->rva008A30C0();
}

class Rva008CAE40Array
{
public:
    int m_count;
    char m_gap04[4];
    Rva008B2EA0Node **m_values;
};

extern Rva008B2EA0Node *rva008B2EA0Create();
// The default block is element 164 of the existing Apt string array.

// VA 0x01337A30 is Apt.cpp's ?g_rva01337A30AllocPair@@3PAUBfmeStringPool3AF0@@A (data_rows).

void rva008CAE40NodeAppend(Rva008CAE40Array *array)
{
    Rva008B2EA0Node *node = rva008B2EA0Create();

    ++bfmeObjDAE[164].m_data->m_refs;
    AptStringHeader *old_block = node->m_block;
    --old_block->m_refs;
    if (old_block->m_refs == 0)
        g_rva01337A30AllocPair->free(old_block);
    node->m_block = bfmeObjDAE[164].m_data;

    array->m_values[array->m_count] = node;
    ++array->m_count;

    if (!node->GetMaxRefCountHit())
        node->addRef();
}

class Rva008CAEA0Array
{
public:
    int m_count;
    char m_gap04[4];
    Rva008B2EA0Node **m_values;
};

// The default block is element 7 of the existing Apt string array.

// VA 0x01337A30 is Apt.cpp's ?g_rva01337A30AllocPair@@3PAUBfmeStringPool3AF0@@A (data_rows).

void rva008CAEA0NodeAppend(Rva008CAEA0Array *array)
{
    Rva008B2EA0Node *node = rva008B2EA0Create();

    ++bfmeObjDAE[7].m_data->m_refs;
    AptStringHeader *old_block = node->m_block;
    --old_block->m_refs;
    if (old_block->m_refs == 0)
        g_rva01337A30AllocPair->free(old_block);
    node->m_block = bfmeObjDAE[7].m_data;

    array->m_values[array->m_count] = node;
    ++array->m_count;

    if (!node->GetMaxRefCountHit())
        node->addRef();
}

class Rva008CAF00Array
{
public:
    int m_count;
    char m_gap04[4];
    AptValue **m_values;
};

void rva008CAF00IntegerAppend(Rva008CAF00Array *array)
{
    AptValue *value = AptInteger::Create(0);
    array->m_values[array->m_count] = value;
    ++array->m_count;

    if (!value->GetMaxRefCountHit())
        value->AddRef();
}

// Gap boundary evidence: each entry is preceded by int3 and ends in RET
// before the next aligned entry; retail RVA 008CAF30/60/90 are 47 bytes,
// 008CAFC0 is 37 bytes. Slot zero is preserved as in the existing wrapper.

void rva008CAF30Append(Rva008CAF00Array *array)
{
    AptValue *value = AptInteger::Create(1);
    array->m_values[array->m_count] = value;
    ++array->m_count;
    if (!value->GetMaxRefCountHit())
        value->AddRef();
}

void rva008CAF60Append(Rva008CAF00Array *array)
{
    AptValue *value = AptBoolean::Create(true);
    array->m_values[array->m_count] = value;
    ++array->m_count;
    if (!value->GetMaxRefCountHit())
        value->AddRef();
}

void rva008CAF90Append(Rva008CAF00Array *array)
{
    AptValue *value = AptBoolean::Create(false);
    array->m_values[array->m_count] = value;
    ++array->m_count;
    if (!value->GetMaxRefCountHit())
        value->AddRef();
}

void rva008CAFC0Append(Rva008CAF00Array *array)
{
    AptValue *value = g_bfmeFallbackDB;
    array->m_values[array->m_count] = value;
    ++array->m_count;
    if (!value->GetMaxRefCountHit())
        value->AddRef();
}

// Append the global fallback Apt value to an interpreter stack.

AptValue *g_bfmeFallbackDB = 0;

struct BfmeStack8CAFF0
{
	int m_count;
	int m_reserved;
	AptValue **m_values;
};

void __cdecl bfmeAppendFallback8CAFF0(BfmeStack8CAFF0 *stack)
{
	AptValue *value = g_bfmeFallbackDB;
	stack->m_values[stack->m_count++] = value;
	if (((unsigned char)(value->m_flags >> 30) & 1) == 0)
		value->AddRef();
}

// Append a process-global value to an Apt interpreter stack.
class BfmeValue8CB020
{
public:
	virtual void addRef();
	unsigned m_flags;
};

struct BfmeStack8CB020
{
	int m_count;
	int m_reserved;
	BfmeValue8CB020 **m_values;
};

void __cdecl bfmeAppendGlobal8CB020(BfmeStack8CB020 *stack)
{
	BfmeValue8CB020 *value = (BfmeValue8CB020 *)g_Va013387D8;
	stack->m_values[stack->m_count++] = value;
	if (((unsigned char)(value->m_flags >> 30) & 1) == 0)
		value->addRef();
}

// RVA 008CB050: aligned string literal decode and pooled value push.
// String layout and conversion ABI: docs/analysis/0x008985c0.md.

void StringLiteralPush008CB050(Stack008C7950 *state, const char **cursor)
{
    const char **literal = (const char **)(((unsigned)*cursor + 3) & ~3);
    *cursor = (const char *)(literal + 1);
    Rva008A9B00 *result = (*(Rva008A9B00 **)&g_rva01338478NodeHead);
    if (result)
    {
        (*(Rva008A9B00 **)&g_rva01338478NodeHead) = result->m_next;
        ((BfmeRegistryKind1 *)g_rva01337810GcRoots)->addOrClear(result);
        if (((Rva8CD130String &)result->m_text).m_data != sharedEmptyString012D5298())
            reinterpret_cast<BfmeStrVKK *>(&((Rva8CD130String &)result->m_text))->bfmeTruncVKK(0);
    }
    else result = new Rva008A9B00;
    ((Rva8CD130String &)result->m_text) = Rva8CD130String(*literal);
    state->m_entries[state->m_count++] = (Value008C7950 *)result;
    if (!((Value008C7950 *)result)->flag30()) ((Value008C7950 *)result)->retain();
}

// Read a bytecode constant index and push its referenced value.
class BfmeValue8CB180
{
public:
	virtual void addRef();
	unsigned m_flags;
};

struct BfmeCursor8CB180
{
	const unsigned char *m_next;
};

struct BfmeState8CB180
{
	int m_count;
	int m_reserved;
	BfmeValue8CB180 **m_stack;
	char m_other[0x54];
	BfmeValue8CB180 **m_constants;
};

void __cdecl bfmePushConstant8CB180(BfmeState8CB180 *state, BfmeCursor8CB180 *cursor)
{
	unsigned char index = *cursor->m_next++;
	BfmeValue8CB180 *value = state->m_constants[index];
	state->m_stack[state->m_count++] = value;
	if (((unsigned char)(value->m_flags >> 30) & 1) == 0)
		value->addRef();
}

// Two Apt bytecode handlers beside Rva008CB260AppendToken (0x008CB260).
// Address-derived identity: each reads an inline operand from *reader->m_pos
// (advancing the cursor), finds or makes a value node, appends it to the
// target's count/array pair, then returns if bit 30 of the node's flag word
// is set or else tail-dispatches the node's first virtual function.
//
// 0x008CB1C0: two-byte operand indexes the node table at +0x60.
// 0x008CB200: four-byte float operand goes through Rva008A4EA0MakeFloat.

struct Rva008CB1C0Reader
{
	char *m_pos;
};

struct Rva008CB1C0Node
{
	virtual void invoke();
	unsigned int m_flags;
};

AptValue *__cdecl Rva008A4EA0MakeFloat(float value);

struct Rva008CB1C0Target
{
	int m_count;
	void *m_pad4;
	Rva008CB1C0Node **m_items;
	char m_padC[0x54];
	Rva008CB1C0Node **m_table;
};

// ?rva008CB1C0PushIndexed@@YAXPAURva008CB1C0Target@@PAURva008CB1C0Reader@@@Z
void rva008CB1C0PushIndexed(Rva008CB1C0Target *target, Rva008CB1C0Reader *reader)
{
	unsigned short index;
	char *pos = reader->m_pos;
	((char *)&index)[0] = *pos++;
	((char *)&index)[1] = *pos++;
	reader->m_pos = pos;

	Rva008CB1C0Node *node = target->m_table[index];
	target->m_items[target->m_count] = node;
	target->m_count++;

	unsigned char flags = (unsigned char)(node->m_flags >> 30);
	if (flags & 1)
		return;

	node->invoke();
}

// ?rva008CB200PushFloat@@YAXPAURva008CB1C0Target@@PAURva008CB1C0Reader@@@Z
void rva008CB200PushFloat(Rva008CB1C0Target *target, Rva008CB1C0Reader *reader)
{
	float value;
	char *pos = reader->m_pos;
	((char *)&value)[0] = *pos++;
	((char *)&value)[1] = *pos++;
	((char *)&value)[2] = *pos++;
	((char *)&value)[3] = *pos++;
	reader->m_pos = pos;

	Rva008CB1C0Node *node = (Rva008CB1C0Node *)Rva008A4EA0MakeFloat(value);
	target->m_items[target->m_count] = node;
	target->m_count = target->m_count + 1;

	unsigned char flags = (unsigned char)(node->m_flags >> 30);
	if (flags & 1)
		return;

	node->invoke();
}

// Retail 0x008CB260 (60 bytes), address-derived identity: read one char from *reader->m_pos (post-
// incrementing the cursor), look it up through the already-dumped helper at
// 0x008A11E0 (cdecl, one int arg, returns a node pointer), append the node to
// target's array/count pair, then either return (if bit 30 of the node's
// flags word is set) or tail-dispatch the node's first virtual function.
// The narrow flag local preserves retail's shift/test instruction pair.
struct Rva008CB260Reader
{
	char* m_pos;
};

struct Rva008CB260Node
{
	virtual void invoke();
	unsigned int m_flags;
};

struct Rva008CB260Target
{
	int m_count;
	void* m_pad4;
	Rva008CB260Node** m_items;
};

void rva008CB260AppendToken(Rva008CB260Target* target, Rva008CB260Reader* reader)
{
	char c = *reader->m_pos;
	reader->m_pos = reader->m_pos + 1;

	Rva008CB260Node* node = (Rva008CB260Node*)AptInteger::Create(c);

	target->m_items[target->m_count] = node;
	target->m_count = target->m_count + 1;

	unsigned char flags = (unsigned char)(node->m_flags >> 30);
	if (flags & 1)
		return;

	node->invoke();
}

// Decode a little-endian signed immediate and push its AptInteger value.

struct BfmeCursor8CB2A0
{
	const unsigned char *m_next;
};

struct BfmeStack8CB2A0
{
	int m_count;
	int m_reserved;
	AptInteger **m_values;
};

void __cdecl bfmePushShort8CB2A0(BfmeStack8CB2A0 *stack, BfmeCursor8CB2A0 *cursor)
{
	short immediate;
	unsigned char *parts = (unsigned char *)&immediate;
	const unsigned char *source = cursor->m_next;
	parts[0] = *source++;
	parts[1] = *source++;
	cursor->m_next = source;
	AptInteger *value = AptInteger::Create(immediate);
	stack->m_values[stack->m_count++] = value;
	if (((unsigned char)(value->m_flags >> 30) & 1) == 0)
		value->AddRef();
}

// Retail 0x008CB2F0: consume a little-endian integer and append its Apt value.

struct Rva008CB2F0Stack {
    int count;
    int capacity;
    AptValue **values;
};

void rva008CB2F0DecodeInteger(Rva008CB2F0Stack *state, const unsigned char **cursor)
{
    const unsigned char *p = *cursor;
    int value;
    unsigned char *out = (unsigned char *)&value;
    out[0] = *p++;
    out[1] = *p++;
    out[2] = *p++;
    out[3] = *p++;
    *cursor = p;

    AptValue *result = AptInteger::Create(value);
    state->values[state->count] = result;
    ++state->count;
    if (!((unsigned char)(result->m_flags >> 30) & 1))
        result->AddRef();
}

class BfmeA1219
{
public:
	int m_bfme00;
	int m_bfme04;
	AptValue **m_bfme08;
};

void bfmeGo1219(BfmeA1219 *a, const unsigned char **b)
{
	const unsigned char *p;
	AptValue *e;
	Rva00899560Pool *g;

	p = (const unsigned char *)(((unsigned int)*b + 3) & 0xfffffffc);
	*b = p + 4;
	e = a->m_bfme08[a->m_bfme00 - 1];
	if (!((unsigned char)(e->m_flags >> 30) & 1))
		e->Release();
	--a->m_bfme00;
	if (!e->rva00898480Check())
		*b += *(const int *)p;
	g = g_rva01337810GcRoots;
	if (g->m_count && a->m_bfme00 == 0)
	{
		g->rva008A30C0();
	}
}

// Apt opcode-table entry 0x2B: retail RVA 0x008CB3C0 (259 bytes).
//
// Boundary: the body ends in the virtual Release tail jump `jmp [edx+4]` at
// +0x100, followed by int3 padding at +0x103.
// Caller: the opcode table at VA 0x012D5A68 (see identity_evidence/
// 008CA3A0-boundary.md) holds VA 0x00CCB3C0 in entry 0x2B at VA 0x012D5B14;
// the dispatcher calls entries as cdecl (interpreter, context). The body
// reads only the interpreter: stack count at +0x0 and value array at +0x8,
// like the matched BitAnd/StoreRegister/0x66 handlers. It pops two values,
// pushes the top one when its tag/validity tests pass (tag 27 over tag 10
// asks top's virtual slot 18 about the under value's lookup of key slot 120)
// and otherwise pushes g_bfmeFallbackDB. The EA handler name is unproven, so
// the method keeps its address.

// 0x01338480 is g_bfmeRouteKeys1282 (four-byte string slots); 0x01338660 is slot 120,
// the same key BfmeStringList0089CBA0Rva0089D4C0.cpp tests.

// ?_FunctionRva008CB3C0@AptActionInterpreter@@SAXPAV1@PAULocalContextT@1@@Z
void AptActionInterpreter::_FunctionRva008CB3C0(AptActionInterpreter *interpreter, LocalContextT *)
{
	AptValue *result = g_bfmeFallbackDB;
	AptValue *top = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 1];
	AptValue *under = interpreter->m_stack.m_values[interpreter->m_stack.m_count - 2];

	if (top->getType() == 27 && !top->isUndefined()
		&& under->getType() == 10 && !under->isUndefined())
	{
		int found = fields(under)->m_08.bfmeFind1024((int)&g_bfmeRouteKeys1282[120]);
		if (fields(top)->slotAt48(found))
		{
			result = top;
			top->AddRef();
		}
	}
	else if (!(top->getType() == 10 && !top->isUndefined())
		&& !(top->getType() == 27 && !top->isUndefined())
		&& top->getType() == under->getType())
	{
		result = top;
		top->AddRef();
	}

	for (int index = 1; index <= 2; ++index)
	{
		AptValue *value = interpreter->m_stack.m_values[interpreter->m_stack.m_count - index];

		if (!value->GetMaxRefCountHit())
			value->Release();
	}

	interpreter->m_stack.m_count -= 2;
	interpreter->m_stack.m_values[interpreter->m_stack.m_count++] = result;

	if (!result->GetMaxRefCountHit())
		result->AddRef();
	result->Release();
}

// Pop the top stack entry, keep a copy, and release it unless marked.

class BfmeItemB4
{
public:
	virtual void retain(void);
	virtual void release(void);

	unsigned int m_bfmeFlags;				// +0x04
};

class BfmeStackB4
{
public:
	int m_bfmeCount;					// +0x00
	int m_bfmeGap04;					// +0x04
	BfmeItemB4 **m_bfmeArr;					// +0x08
	int m_bfmeGap0C[28];					// +0x0C
	BfmeItemB4 *m_bfmeKept;					// +0x7C
};

// ?bfmePopKeep@@YAXPAVBfmeStackB4@@@Z
void __cdecl bfmePopKeep(BfmeStackB4 *stack)
{
	BfmeItemB4 *top = stack->m_bfmeArr[stack->m_bfmeCount - 1];

	top->retain();
	stack->m_bfmeKept = top;

	BfmeItemB4 *again = stack->m_bfmeArr[stack->m_bfmeCount - 1];
	unsigned char mark = (unsigned char)(again->m_bfmeFlags >> 30);

	if ((mark & 1) == 0)
		again->release();

	stack->m_bfmeCount = stack->m_bfmeCount - 1;
}

// Address-derived Apt handler at 0x008CD210. The top stack value supplies
// a name; an empty name clears context +8, otherwise it resolves the name.
// Retail RVA 0x008CD2CE loads VA 0x01337A30 and calls slot +4
// with one pointer and caller cleanup: Apt.cpp owns this allocation pair.

Rva8CCCE0Value *rva8CC570Resolve(void *, void *, void *);
struct Rva008CD210State { int m_00; int m_04; Rva8CD130Value **m_08; };
struct Rva008CD210Context { unsigned m_00; void *m_04; Rva8CCCE0Value *m_08; unsigned m_0C; };
void AptActionInterpreter::_FunctionAptActionSetTarget2(AptActionInterpreter *interpreter, LocalContextT *localContext)
{
	Rva008CD210State *state = (Rva008CD210State *)interpreter;
	Rva008CD210Context *context = (Rva008CD210Context *)localContext;
 Rva8CD130Value *top=state->m_08[state->m_00-1];
 Rva8CD130String name;
 top->getName(&name);
 if(name.m_data->m_length==0) {
  if(context->m_08) context->m_08->release();
  context->m_08=0;
 } else {
  Rva8CCCE0Value *value=rva8CC570Resolve(context->m_04,context->m_08,&name);
  context->m_0C=0;
  context->m_08=value;
  value->addRef();
 }
 Rva8CD130Value *value=state->m_08[state->m_00-1];
 if(!((unsigned char)(value->m_flags>>30)&1)) value->release();
 --state->m_00;
}

// ?rva8CD2F0GetProperty@@YAXPAVRva8CD2F0State@@PAURva8CD2F0Context@@@Z
// EA Apt ActionScript GetProperty (opcode 0x22), retail 0x008CD2F0: slot 0x22
// of the opcode table based at 0x00ED5A68 (see
// the StoreRegister handler), at 0x00ED5AF0.  The mirror of the
// landed SetProperty handler (the property dispatch handler, 0x008CD3F0): the
// target below the property index is resolved (rva8CCCE0ResolveValue), the
// index is mapped through the same route tables to a property key, and the
// property value is fetched with the interpreter's createString (0x008CC940,
// as the handler at 0x008CDAD0 calls it).  Both operands are popped and the
// value -- or the fallback value when the target does not resolve -- is
// pushed.

struct Rva8CD2F0Context
{
	int m_unused;
	void *m_first;
	void *m_second;
};

class Rva8CD2F0State
{
public:
	int m_count;
	int m_unused;
	Rva8CCCE0Value **m_stack;
};

// VA 0x012D5A10: the property-index table this handler and SetProperty
// (the property dispatch handler, 0x008CD3F0) map an ActionScript property
// number (0..21) through to its key slot in bfmeObjDAE. Retail .data holds
// these 22 dwords; the next absolute reference is the opcode table at
// 0x012D5A68. Open BFME 2 defines the same values as
// g_aptPropertyCodesAtDDC928[22] (AptActionInterpreterConstantHandlers.cpp).
int g_rva8CD3F0RouteIndices[22] = {
	23, 26, 25, 28, 2, 17, 1, 21, 22, 8, 14,
	16, 6, 11, 4, 20, 9, 5, 15, 12, 24, 27
};

void rva8CCCE0ResolveValue(void *first, void *second, Rva8CCCE0Value *value,
	Rva8CCCE0Value **result);

// The key is fetched through an inline lookup taking the mapped route code,
// the shape Open BFME 2's _FunctionAptActionGetProperty (AptActionInterpreterConstantHandlers.cpp
// at b5a7b8290a) spells as
// Rva0070B4F0GetString(g_aptPropertyCodes[n]); it keeps retail's registers.
inline BfmeStrVKI *rva8CD2F0GetString(int code) { return (BfmeStrVKI *)&g_bfmeRouteKeys1282[code]; }

void rva8CD2F0GetProperty(Rva8CD2F0State *state, Rva8CD2F0Context *context)
{
	Rva8CCCE0Value *top = state->m_stack[state->m_count - 1];
	Rva8CCCE0Value *under = state->m_stack[state->m_count - 2];
	Rva8CCCE0Value *resolved;
	rva8CCCE0ResolveValue(context->m_first, context->m_second, under, &resolved);
	Rva8CCCE0Value *target = resolved;
	if (target != 0)
	{
		unsigned int n = ((const AptValue *)top)->toInteger();
		Rva8CCCE0Value *value = (Rva8CCCE0Value *)((Rva008AE770Stack *)state)->createString(
			target, (int)context->m_second, rva8CD2F0GetString(g_rva8CD3F0RouteIndices[n]), 1, 1, 0);
		for (int i = 1; i <= 2; ++i)
		{
			Rva8CCCE0Value *old = state->m_stack[state->m_count - i];
			if (!((unsigned char)(old->m_flags >> 30) & 1))
				old->release();
		}
		state->m_count -= 2;
		state->m_stack[state->m_count++] = value;
		if (!((unsigned char)(value->m_flags >> 30) & 1))
			value->addRef();
	}
	else
	{
		for (int i = 1; i <= 2; ++i)
		{
			Rva8CCCE0Value *old = state->m_stack[state->m_count - i];
			if (!((unsigned char)(old->m_flags >> 30) & 1))
				old->release();
		}
		state->m_count -= 2;
		Rva8CCCE0Value *fallback = (Rva8CCCE0Value *)g_bfmeFallbackDB;
		state->m_stack[state->m_count++] = fallback;
		if (!((unsigned char)(fallback->m_flags >> 30) & 1))
			fallback->addRef();
	}
}

// ?rva8CD3F0RouteDispatch@@YAXPAVRva8CD3F0State@@PAURva8CD3F0Context@@@Z
// readable Apt three-value route dispatch, retail 0x008CD3F0 (155 bytes).

class Rva8CD3F0Value
{
public:
	virtual void addRef();
	virtual void release();

	unsigned m_flags;
};

struct Rva8CD3F0Context
{
	int m_unused;
	void *m_first;
	void *m_second;
};

class Rva8CD3F0State
{
public:
	void append(Rva8CD3F0Value *resolved, void *contextValue, int *routeKey,
		Rva8CD3F0Value *top, int one1, int one2, int zero);

	int m_count;
	int m_unused;
	Rva8CD3F0Value **m_stack;
};

extern int g_rva8CD3F0RouteIndices[];

void rva8CD3F0ResolveValue(void *first, void *second, Rva8CD3F0Value *value,
	Rva8CD3F0Value **result);

void rva8CD3F0RouteDispatch(Rva8CD3F0State *state, Rva8CD3F0Context *context)
{
	Rva8CD3F0State *owner = state;
	int count = owner->m_count;
	Rva8CD3F0Value *top = owner->m_stack[count - 1];
	Rva8CD3F0Value *under = owner->m_stack[count - 2];
	Rva8CD3F0Value *candidate = owner->m_stack[count - 3];
	Rva8CD3F0Value *resolved;
	rva8CD3F0ResolveValue(context->m_first, context->m_second, candidate, &resolved);
	int routeIndex = ((AptValue *)under)->toInteger();
	if (resolved != 0)
	{
		int keyIndex = g_rva8CD3F0RouteIndices[routeIndex];
		owner->append(resolved, context->m_second, (int *)&g_bfmeRouteKeys1282[keyIndex],
			top, 1, 1, 0);
	}

	for (int i = 1; i <= 3; ++i)
	{
		Rva8CD3F0Value *value = owner->m_stack[owner->m_count - i];
		unsigned char flags = (unsigned char)(value->m_flags >> 30);
		if (!(flags & 1))
			value->release();
	}
	owner->m_count -= 3;
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?append@Rva8CD3F0State@@QAEXPAVRva8CD3F0Value@@PAXPAH0HHH@Z=?assignNamed@Rva008CC690State@@QAE_NPAVValue008CC690@@PAXPAVBfmeStrVKI@@0HHH@Z")
#pragma comment(linker, "/alternatename:?rva8CD3F0ResolveValue@@YAXPAX0PAVRva8CD3F0Value@@PAPAV1@@Z=?rva8CCCE0ResolveValue@@YAXPAX0PAVRva8CCCE0Value@@PAPAV1@@Z")

// ?rva8CD490ResolveTop@@YAXPAVRva8CD490State@@PAURva8CD490Context@@@Z
// readable Apt top-of-stack resolver, retail 0x008CD490 (133 bytes).

class Rva8CD490Target;
struct Rva8CD490Holder
{
	char m_gap[0x50];
	Rva8CD490Target *m_target_storage;
};

class Rva8CD490Target
{
public:
	void consume(Rva8CCCE0Value *value);
};

struct Rva8CD490Context
{
	int m_unused;
	void *m_first;
	void *m_second;
};

class Rva8CD490State
{
public:
	int m_count;
	int m_unused;
	Rva8CCCE0Value **m_stack;
};

void rva8CCCE0ResolveValue(void *first, void *second, Rva8CCCE0Value *value,
	Rva8CCCE0Value **result);

void rva8CD490ResolveTop(Rva8CD490State *state, Rva8CD490Context *context)
{
	Rva8CD490State *owner = state;
	Rva8CCCE0Value *value = owner->m_stack[owner->m_count - 1];
	unsigned char shifted = (unsigned char)(value->m_flags >> 15);
	shifted = (unsigned char)~shifted;
	if (!(shifted & 1))
	{
		Rva8CCCE0Value *resolved;
		rva8CCCE0ResolveValue(context->m_first, context->m_second, value, &resolved);
		if (resolved != 0)
		{
			unsigned flags = resolved->m_flags;
			int type = flags & 0x3f;
			unsigned char indirect = (unsigned char)(flags >> 15);
			indirect = (unsigned char)~indirect;
			if (type >= 12 && type <= 19 && !(indirect & 1))
				((Rva8CD490Target *)((char *)resolved->m_holder->m_target_storage + 0x24))->consume(resolved);
		}
	}
	value = owner->m_stack[owner->m_count - 1];
	unsigned char releaseFlags = (unsigned char)(value->m_flags >> 30);
	if (!(releaseFlags & 1))
		value->release();
	--owner->m_count;
}

// ?rva8CDA60StackDispatch@@YAXPAVRva8CDA60State@@PAURva8CDA60Context@@@Z
// readable stack operation, retail 0x008CDA60 (109 bytes).

class Rva8CDA60Value
{
public:
	virtual void unused();
	virtual void release();

	unsigned m_flags;
	char m_gap[0x18];
	Rva8CDA60Value *m_indirect;
};

struct Rva8CDA60Context
{
	int m_unused;
	void *m_first;
	void *m_second;
};

class Rva8CDA60State
{
public:
	int m_count;
	int m_unused;
	Rva8CDA60Value **m_stack;
};

// The seven-argument append at 0x008CC690 is linked as the gen-dump
// ?d_008cc690@@YAXXZ, so the thiscall is reached through a member-pointer call
// (the pattern Rva008AF650SetMember.cpp uses for the same body).
extern void d_008cc690();
typedef void (Rva8CDA60State::*Rva8CDA60Append)(void *first, void *second, void *data, Rva8CDA60Value *value,
	int zero1, int one, int zero2);

void rva8CDA60StackDispatch(Rva8CDA60State *state, Rva8CDA60Context *context)
{
	int count = state->m_count;
	Rva8CDA60Value *value = state->m_stack[count - 1];
	Rva8CDA60Value *dataValue = state->m_stack[count - 2];
	void *data = (char *)(dataValue->m_flags % 64 == 1 ? dataValue : dataValue->m_indirect) + 8;
	union { void (*fn)(); Rva8CDA60Append call; } append = { d_008cc690 };
	(state->*append.call)(context->m_first, context->m_second, data, value, 0, 1, 0);

	for (int i = 1; i <= 2; ++i)
	{
		Rva8CDA60Value *item = state->m_stack[state->m_count - i];
		unsigned char flags = (unsigned char)(item->m_flags >> 30);
		if (!(flags & 1))
			item->release();
	}
	state->m_count -= 2;
}

// Address-derived Apt handler at 0x008CDAD0. Resolve a top-value name in
// the current owner stack or context, install fallback if invalid, then pop.
class Rva008CDAD0Value {
public:
 virtual void addRef(); virtual void release();
 unsigned m_04; char m_08[0x18]; Rva008CDAD0Value *m_20;
 unsigned type() { return m_04&63; }
 BfmeStrVKI *name() { Rva008CDAD0Value *v; if(type()==1) v=this; else v=m_20; return (BfmeStrVKI *)((char *)v+8); }
 unsigned char invalid() { return (unsigned char)~(unsigned char)(m_04>>15); }
};

// Nothing defines this name; its pin is the 687-byte retail body at 0x008CC690,
// dumps as ?d_008cc690@@YAXXZ (game/gen_asm/d_008cb600.asm, matched gen-dump), so bind it there.
#pragma comment(linker, "/alternatename:?append@Rva008CF3C0State@@QAEXPAX0PAVRva008CF3C0String@@PAVRva008A9B00@@HHH@Z=?assignNamed@Rva008CC690State@@QAE_NPAVValue008CC690@@PAXPAVBfmeStrVKI@@0HHH@Z")
struct Rva008CDAD0Stack { int m_count; int m_unused; void **m_items; int size() { return m_count; } void *top() { return m_items[m_count-1]; } };
struct Rva008CDAD0State {
 int sizeOwner() { return m_owner.size(); }
 void *topOwner() { return m_owner.top(); }
 int m_00; int m_04; Rva008CDAD0Value **m_08;
 Rva008CDAD0Stack m_owner;
 char m_18[0x24]; int m_3C; int m_40; Rva008CDAD0Value **m_44;
};
struct Rva008CDAD0Context { unsigned m_00; void *m_04; void *m_08; };
void ensureName008CDAD0(Rva008CDAD0State *state,Rva008CDAD0Context *context) {
 Rva008CDAD0Value *value=state->m_08[state->m_00-1];
 if(state->m_owner.size()>0) {
  Rva008CDAD0Value *found=(Rva008CDAD0Value *)((Rva008AE770Stack *)state)->createString(state->topOwner(),(int)context->m_08,value->name(),0,1,0);
  if(found->invalid()&1) {
   ((Rva008CF3C0State *)state)->append(state->m_owner.top(),context->m_08,(Rva008CF3C0String *)value->name(),(Rva008A9B00 *)g_bfmeFallbackDB,0,1,0);
  }
  state->m_44[state->m_3C]=value;
  ++state->m_3C;
  value->addRef();
 } else {
  Rva008CDAD0Value *found=(Rva008CDAD0Value *)((Rva008AE770Stack *)state)->createString(context->m_04,(int)context->m_08,value->name(),0,1,0);
  if(found->invalid()&1) {
   ((Rva008CF3C0State *)state)->append(context->m_04,context->m_08,(Rva008CF3C0String *)value->name(),(Rva008A9B00 *)g_bfmeFallbackDB,0,1,0);
  }
 }
 value=state->m_08[state->m_00-1];
 if(!((unsigned char)(value->m_04>>30)&1)) value->release();
 --state->m_00;
}

// Dispatch two value references from an Apt instruction payload.
class Rva8CCD60State
{
public:
	void expandPrototypeValues(void *first, void *second);
};

struct BfmePrototypeCall8CDE30
{
	int m_opcode;
	void *m_first;
	void *m_second;
};

void __cdecl bfmeExpandPrototype8CDE30(Rva8CCD60State *state, const BfmePrototypeCall8CDE30 *call)
{
	state->expandPrototypeValues(call->m_first, call->m_second);
}

void __cdecl bfmeExpandPrototype8CE410(Rva8CCD60State *state, const BfmePrototypeCall8CDE30 *call)
{
	state->expandPrototypeValues(call->m_first, call->m_second);
}

// Address-derived Apt operand resolver; retail 0x008CE430.

// Retail RVA 0x008CE50F loads VA 0x01337A30, then calls slot +4
// with one pointer and caller cleanup. Apt.cpp owns this allocation pair.

Rva8CCCE0Value *rva8CC570Resolve(void *,void *,void *);
struct Rva008CE430Context { unsigned m_00; Rva8CCCE0Value *m_04; Rva8CCCE0Value *m_08; unsigned m_0C; };
__forceinline Rva8CCCE0Value *walk008CE430(const char *p,Rva8CCCE0Value *value) {
 while(*p=='.' && p[1]=='.' && value->m_4C) {
  p+=2;
  value=value->m_4C;
 }
 return value;
}
void AptActionInterpreter::_FunctionAptActionSetTarget(AptActionInterpreter *interpreter, LocalContextT *localContext)
{
	void *state = (void *)interpreter;
	Rva008CE430Context *context = (Rva008CE430Context *)localContext;
 const char **operand=(const char **)((context->m_00+3)&~3u);
 context->m_00=(unsigned)(operand+1);
 if(**operand==0) {
  if(context->m_08) context->m_08->release();
  context->m_08=0;
  return;
 }
 BfmeStrVKI name(*operand);
 const char *p=*operand;
 Rva8CCCE0Value *value;
 if(*p!='/' && *p!='.') {
  ((EAStringC *)&name)->TrimRight("/");
  value=rva8CC570Resolve(context->m_04,0,&name);
 } else {
  value=walk008CE430(*operand,context->m_04);
 }
 context->m_0C=0;
 context->m_08=value;
 value->addRef();
}

// ?_FunctionAptActionWith@AptActionInterpreter@@SAXPAV1@PAULocalContextT@1@@Z
// readable Apt pop-and-resolve, retail 0x008CE530 (129 bytes).

void rva8CCCE0ResolveValue(void *first, void *second, Rva8CCCE0Value *value,
	Rva8CCCE0Value **result);

class Rva8CE530State
{
public:
	int m_count;
	int m_unused;
	Rva8CCCE0Value **m_stack;
};

struct Rva8CE530Context
{
	unsigned int m_field0;
	void *m_first;
	Rva8CCCE0Value *m_field8;
	unsigned int m_fieldC;
};

void AptActionInterpreter::_FunctionAptActionWith(AptActionInterpreter *interpreter, LocalContextT *localContext)
{
	Rva8CE530State *state = (Rva8CE530State *)interpreter;
	Rva8CE530Context *context = (Rva8CE530Context *)localContext;
	unsigned char *slot = (unsigned char *)(((unsigned int)context->m_field0 + 3) & ~3u);
	context->m_field0 = (unsigned int)(slot + 4);

	Rva8CCCE0Value *value = state->m_stack[state->m_count - 1];
	unsigned flags = value->m_flags;

	if (((unsigned char)~(unsigned char)(flags >> 15) & 1) != 0)
	{
		context->m_field8 = 0;
		context->m_field0 = *(unsigned int *)slot;
	}
	else
	{
		void *first = context->m_first;
		Rva8CCCE0Value *resolved;
		rva8CCCE0ResolveValue(first, 0, value, &resolved);
		context->m_fieldC = *(unsigned int *)slot;
		context->m_field8 = resolved;
		resolved->addRef();
	}

	value = state->m_stack[state->m_count - 1];

	if (((unsigned char)(value->m_flags >> 30) & 1) == 0)
		value->release();

	state->m_count--;
}

// ?rva8CE5C0AppendRecord@@YAXPAVRva8CE5C0State@@PAURva8CE5C0Cursor@@@Z
// Apt record append, retail 0x008CE5C0 (383 bytes).

extern void *(__cdecl *Rva008C5D70Alloc)(unsigned int);
void Gen00897300(void *block);

class Rva008BA800HeaderedDelete
{
public:
	static void operator delete(void *storage, unsigned int size);
};

class Rva8CE5C0Value
{
public:
	virtual void addRef();
	virtual void release();
	bool maxRefCountHit() const { return ((m_flags >> 30) & 1) != 0; }
	unsigned m_flags;
};

// 0x34-byte value built by the constructor at 0x008D6290; freed through 0x008BA800.
class Rva8CE5C0Object : public Rva8CE5C0Value, public Rva008BA800HeaderedDelete
{
public:
	Rva8CE5C0Object(void *record, Rva8CE5C0Value *top, int property, void *context);
	static void *operator new(unsigned int bytes)
	{
		char *raw = (char *)Rva008C5D70Alloc(bytes + 8);
		char *block = raw + 8;
		Gen00897300(block);
		return block;
	}
	char m_gap08[0x2c];
};

struct Rva8CE5C0Stack
{
	int size() const { return m_count; }
	Rva8CE5C0Value *top() const { return m_stack[m_count - 1]; }

	int m_count;
	int m_unused;
	Rva8CE5C0Value **m_stack;
};

class Rva8CE5C0State : public Rva8CD130State
{
public:
	Rva8CE5C0Stack m_stack0C;
	char m_gap18[0x44];
	int m_line;
	int m_column;
};

struct Rva8CE5C0ContextRoot { char m_gap00[0x0c]; int *m_properties; };
struct Rva8CE5C0Context
{
	int *properties() { return m_root->m_properties; }

	char m_gap00[0x50];
	Rva8CE5C0ContextRoot *m_root;
};
struct Rva8CE5C0Cursor { unsigned char *m_position; Rva8CE5C0Context *m_context; void *m_scope; };
struct Rva8CE5C0Record { const char *m_name; char m_gap04[8]; unsigned m_size; int m_line; int m_column; };

// ?rva8CE5C0AppendRecord@@YAXPAVRva8CE5C0State@@PAURva8CE5C0Cursor@@@Z
void rva8CE5C0AppendRecord(Rva8CE5C0State *state, Rva8CE5C0Cursor *cursor)
{
	Rva8CE5C0Record *record = (Rva8CE5C0Record *)(((unsigned)cursor->m_position + 3) & ~3u);
	cursor->m_position = (unsigned char *)(record + 1);
	cursor->m_position += record->m_size;
	record->m_line = state->m_line;
	record->m_column = state->m_column;

	BfmeStrVKI name(record->m_name);
	Rva8CE5C0Value *top;
	if (state->m_stack0C.size() > 0)
	{
		top = state->m_stack0C.top();
		top->addRef();
	}
	else
		top = 0;
	Rva8CE5C0Value *value = new Rva8CE5C0Object(record, top,
		cursor->m_context->properties()[1], cursor->m_context);

	if (*record->m_name == 0)
	{
		state->m_stack[state->m_count++] = (Rva8CD130Value *)value;
		if (!value->maxRefCountHit())
			value->addRef();
	}
	else
	{
		name = BfmeStrVKI(record->m_name);
		state->append(cursor->m_context, cursor->m_scope, (Rva8CD130String *)&name,
			(Rva8CD130Value *)value, 1, 1, 0);
	}
}

// Retail sibling at 0x008CE740 follows one int3 byte; ends with ret at
// 0x008CE885 and ten int3 bytes. Its record has an additional dword at +0x0c.
struct Rva008CE740Record
{
 const char *m_name;
 char m_gap04[0x0c];
 unsigned m_size;
 int m_line;
 int m_column;
};
// Retail's construction-unwind funclet 0x00C5A310 frees through the 0x008BA870 copy.
class Rva008BA870HeaderedDelete
{
public:
	static void operator delete(void *storage, unsigned int size);
};

class Rva008D62F0Object : public Rva8CE5C0Value, public Rva008BA870HeaderedDelete
{
public:
 Rva008D62F0Object(void *, Rva8CE5C0Value *, int, void *);
 static void *operator new(unsigned int bytes)
 {
  char *raw = (char *)Rva008C5D70Alloc(bytes + 8);
  char *block = raw + 8;
  Gen00897300(block);
  return block;
 }
 char m_gap08[0x2c];
};
// Existing ledger names 0x008D62F0 as bfmeGo1055C. Its full 44-byte body
// calls the base constructor with args 2..4, stores arg1 at +0x30, installs
// the vtable and returns this (ret 16): exactly the constructor ABI here.

void rva008CE740(Rva8CE5C0State *state, Rva8CE5C0Cursor *cursor)
{
 Rva008CE740Record *record = (Rva008CE740Record *)(((unsigned)cursor->m_position + 3) & ~3u);
 cursor->m_position = (unsigned char *)(record + 1);
 cursor->m_position += record->m_size;
 record->m_line = state->m_line;
 record->m_column = state->m_column;
 Rva8CE5C0Value *top;
 if (state->m_stack0C.size() > 0) {
  top = state->m_stack0C.top();
  top->addRef();
 } else top = 0;
 Rva8CE5C0Value *value = new Rva008D62F0Object(record, top,
  cursor->m_context->properties()[1], cursor->m_context);
 if (*record->m_name == 0) {
  state->m_stack[state->m_count++] = (Rva8CD130Value *)value;
  if (!value->maxRefCountHit()) value->addRef();
 } else {
  BfmeStrVKI name(record->m_name);
  state->append(cursor->m_context, cursor->m_scope, (Rva8CD130String *)&name,
   (Rva8CD130Value *)value, 1, 1, 0);
 }
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:??0Rva008D62F0Object@@QAE@PAXPAVRva8CE5C0Value@@H0@Z=?bfmeGo1055C@BfmeB1055@@QAEPAV1@HHHH@Z")
#pragma comment(linker, "/alternatename:??0Rva8CE5C0Object@@QAE@PAXPAVRva8CE5C0Value@@H0@Z=?bfmeGo1055B@BfmeB1055@@QAEPAV1@HHHH@Z")
#pragma comment(linker, "/alternatename:?Gen00897300@@YAXPAX@Z=?bfmePush@@YAXPAVBfmeItemDX@@@Z")

// Apt handler, retail 0x008CE890 (64 bytes), address-derived identity: build a
// string value through Rva008AE770Stack::createString (0x008CC940) from the
// context's two operand words and the fixed string object at 0x01338710,
// push it on the state's count/array pair, and tail-dispatch the value's
// first virtual unless bit 30 of its flag word is set.

class Rva8CE890Value
{
public:
	virtual void invoke();
	unsigned int m_flags;
};

struct Rva8CE890Context
{
	int m_unknown00;
	void *m_unknown04;
	int m_unknown08;
};

// ?rva8CE890PushNamedString@@YAXPAVRva008AE770Stack@@PAURva8CE890Context@@@Z
void rva8CE890PushNamedString(Rva008AE770Stack *state, Rva8CE890Context *context)
{
	Rva8CE890Value *value = reinterpret_cast<Rva8CE890Value *>(state->createString(
		context->m_unknown04, context->m_unknown08, reinterpret_cast<BfmeStrVKI *>(&bfmeObjDAE[164]), 1, 1, 0));
	state->m_entries[state->m_count] = (Rva8CD130Value *)value;
	state->m_count++;

	unsigned char flags = (unsigned char)(value->m_flags >> 30);
	if (flags & 1)
		return;

	value->invoke();
}

// Apt handler, retail 0x008CE8D0 (61 bytes), address-derived identity: push
// AptInteger::Create(0) onto the state's count/array pair, dispatch the new
// node's first virtual unless bit 30 of its flag word is set, then hand the
// same state and context to rva8CD130NamedDispatch (0x008CD130).

class Rva8CE8D0Node
{
public:
	virtual void invoke();
	unsigned int m_flags;
};

struct Rva8CD130Context;

void rva8CD130NamedDispatch(Rva8CD130State *state, Rva8CD130Context *context);

// ?rva8CE8D0PushZeroDispatch@@YAXPAVRva8CD130State@@PAURva8CD130Context@@@Z
void rva8CE8D0PushZeroDispatch(Rva8CD130State *state, Rva8CD130Context *context)
{
	Rva8CE8D0Node *node = (Rva8CE8D0Node *)AptInteger::Create(0);
	state->m_stack[state->m_count] = (Rva8CD130Value *)node;
	state->m_count = state->m_count + 1;

	unsigned char flags = (unsigned char)(node->m_flags >> 30);
	if (!(flags & 1))
		node->invoke();

	rva8CD130NamedDispatch(state, context);
}

// Address-derived Apt handler. Retail 0x008CE910 reads an aligned string
// operand, assigns global 0x012D5140, creates a value and pushes it.

// VA 0x01337A30 is Apt.cpp's ?g_rva01337A30AllocPair@@3PAUBfmeStringPool3AF0@@A (data_rows).

extern BfmeStrVKI g_String012D5140;
class Rva008CE910Value { public: virtual void invoke(); unsigned m_flags; };

struct Rva008CE910Context { unsigned m_00; void *m_04; int m_08; };
void pushString008CE910(Rva008AE770Stack *state, Rva008CE910Context *context) {
 const char **operand=(const char **)((context->m_00+3)&~3u);
 context->m_00=(unsigned)(operand+1);
 g_String012D5140=BfmeStrVKI(*operand);
 Rva008CE910Value *value=(Rva008CE910Value *)state->createStringFrom(context->m_04,context->m_08,&g_String012D5140,1,1,0);
 state->m_entries[state->m_count]=(Rva8CD130Value *)value;
 ++state->m_count;
 unsigned char flags=(unsigned char)(value->m_flags>>30);
 if (!(flags&1)) value->invoke();
}

// BFME's two fused Apt opcodes 0xA6 (retail 0x008CEB20) and 0xA7 (retail
// 0x008CEC60), slots 0x00ED5D00 and 0x00ED5D04 of the opcode table based at
// 0x00ED5A68: each decodes an aligned string literal and pushes it as a
// pooled value exactly like the handler at 0x008CB050 (Push of one
// constant string), then runs the next action in place -- the named
// get-variable dispatch (0x008CD130) for 0xA6, the member store (0x008CE1E0)
// for 0xA7.  The layout below is that file's, verbatim.

void rva8CD130NamedDispatch(Rva8CD130State *state, Rva8CD130Context *context);

void rva008CE1E0StoreMember(Rva008CE1E0State *state, Rva008CE1E0Context *context);

void PushStringGetVariable008CEB20(Stack008C7950 *state, const char **cursor)
{
    const char **literal = (const char **)(((unsigned)*cursor + 3) & ~3);
    *cursor = (const char *)(literal + 1);
    Rva008A9B00 *result = (*(Rva008A9B00 **)&g_rva01338478NodeHead);
    if (result)
    {
        (*(Rva008A9B00 **)&g_rva01338478NodeHead) = result->m_next;
        ((BfmeRegistryKind1 *)g_rva01337810GcRoots)->addOrClear(result);
        if (((Rva8CD130String &)result->m_text).m_data != sharedEmptyString012D5298())
            reinterpret_cast<BfmeStrVKK *>(&((Rva8CD130String &)result->m_text))->bfmeTruncVKK(0);
    }
    else result = new Rva008A9B00;
    ((Rva8CD130String &)result->m_text) = Rva8CD130String(*literal);
    state->m_entries[state->m_count++] = (Value008C7950 *)result;
    if (!((Value008C7950 *)result)->flag30()) ((Value008C7950 *)result)->retain();
    rva8CD130NamedDispatch((Rva8CD130State *)state, (Rva8CD130Context *)cursor);
}

void PushStringStoreMember008CEC60(Stack008C7950 *state, const char **cursor)
{
    const char **literal = (const char **)(((unsigned)*cursor + 3) & ~3);
    *cursor = (const char *)(literal + 1);
    Rva008A9B00 *result = (*(Rva008A9B00 **)&g_rva01338478NodeHead);
    if (result)
    {
        (*(Rva008A9B00 **)&g_rva01338478NodeHead) = result->m_next;
        ((BfmeRegistryKind1 *)g_rva01337810GcRoots)->addOrClear(result);
        if (((Rva8CD130String &)result->m_text).m_data != sharedEmptyString012D5298())
            reinterpret_cast<BfmeStrVKK *>(&((Rva8CD130String &)result->m_text))->bfmeTruncVKK(0);
    }
    else result = new Rva008A9B00;
    ((Rva8CD130String &)result->m_text) = Rva8CD130String(*literal);
    state->m_entries[state->m_count++] = (Value008C7950 *)result;
    if (!((Value008C7950 *)result)->flag30()) ((Value008C7950 *)result)->retain();
    rva008CE1E0StoreMember((Rva008CE1E0State *)state, (Rva008CE1E0Context *)cursor);
}

// ?pushOperandContinue008CE9E0@@YAXPAVRva8CEE00State@@PAURva8CEE00Cursor@@@Z
// Apt opcode 0xA5, retail 0x008CE9E0: the same aligned string literal push as
// 0xA6 and 0xA7 above, followed in place by the handler at 0x008CDE50.
void pushOperandContinue008CE9E0(Rva8CEE00State *state, Rva8CEE00Cursor *cursor)
{
    const char **literal = (const char **)((*(unsigned *)cursor + 3) & ~3u);
    *(unsigned *)cursor = (unsigned)(literal + 1);
    Rva008A9B00 *result = (*(Rva008A9B00 **)&g_rva01338478NodeHead);
    if (result)
    {
        (*(Rva008A9B00 **)&g_rva01338478NodeHead) = result->m_next;
        ((BfmeRegistryKind1 *)g_rva01337810GcRoots)->addOrClear(result);
        if (((Rva8CD130String &)result->m_text).m_data != sharedEmptyString012D5298())
            reinterpret_cast<BfmeStrVKK *>(&((Rva8CD130String &)result->m_text))->bfmeTruncVKK(0);
    }
    else result = new Rva008A9B00;
    ((Rva8CD130String &)result->m_text) = Rva8CD130String(*literal);
    state->push((Rva8CD130Value *)result);
    rva8CDE50Continue(state, cursor);
}

// BFME Apt opcode 0xAE, retail 0x008CEDA0 (93 bytes), slot 0x00ED5D20 of the
// opcode table based at 0x00ED5A68 (see the StoreRegister handler).
// No ledger row covered it.  A one-byte operand indexes the constant pool
// (+0x60); the entry's name string (the entry itself when it is a string
// value, type 1, else its +0x20 string object) is resolved to a value through
// the interpreter's createString (0x008CC940, the call the handler at 0x008CDAD0
// makes), which is pushed with a reference added.

class Rva008CEDA0Value
{
public:
	virtual void addRef();
	virtual void release();

	unsigned int m_flags;
	char m_pad08[0x18];
	Rva008CEDA0Value *m_stringObject;
};

struct Rva008CEDA0State
{
	int m_count;
	int m_capacity;
	Rva008CEDA0Value **m_stack;
	char m_pad0C[0x54];
	Rva008CEDA0Value **m_constants;
};

struct Rva008CEDA0Context
{
	const unsigned char *m_pc;
	void *m_owner;
	int m_scope;
};

void rva8CEDA0PushConstantVariable(Rva008CEDA0State *state, Rva008CEDA0Context *context)
{
	unsigned char index = *context->m_pc++;
	Rva008CEDA0Value *constant = state->m_constants[index];
	if ((constant->m_flags & 0x3f) != 1)
		constant = constant->m_stringObject;
	Rva008CEDA0Value *value = (Rva008CEDA0Value *)((Rva008AE770Stack *)state)->createString(
		context->m_owner, context->m_scope, (BfmeStrVKI *)((char *)constant + 8), 1, 1, 0);
	state->m_stack[state->m_count++] = value;
	if (!((unsigned char)(value->m_flags >> 30) & 1))
		value->addRef();
}

// ?rva8CEE00Dispatch@@YAXPAVRva8CEE00State@@PAURva8CEE00Cursor@@@Z

class Rva8CEE00Handler
{
public:
	virtual void invoke();

	unsigned m_flags;
};

struct Rva8CEE00Cursor
{
	unsigned char *m_ptr;
};

// The continuation is retail 0x008CDE50 (cdecl, two stack arguments), matched
// in Rva008CDE50MemberLookup.cpp.
void rva8CDE50Continue(Rva8CEE00State *state, Rva8CEE00Cursor *cursor);

void rva8CEE00Dispatch(Rva8CEE00State *state, Rva8CEE00Cursor *cursor)
{
	unsigned char code = *cursor->m_ptr++;
	int index = state->m_count;
	Rva8CEE00Handler *handler = state->m_table[code];
	state->m_entries[index] = (Rva8CD130Value *)handler;
	++state->m_count;
	unsigned char flags = (unsigned char)(handler->m_flags >> 30);
	if (!(flags & 1))
		handler->invoke();
	rva8CDE50Continue(state, cursor);
}

class BfmeE1231
{
public:
	virtual void bfmeV1231A();
	virtual void bfmeV1231B();
	unsigned m_bfme04;
};

class BfmeB1231
{
public:
	int m_bfme00;
	void *m_bfme04;
	void *m_bfme08;
};

class BfmeA1231
{
public:
	int m_bfme00;
	int m_bfme04;
	BfmeE1231 **m_bfme08;
};

// The emitter at 0x008CF5A0 (Rva008CF5A0ResolveSubmit.cpp).
class Rva008CF5A0Dispatch
{
public:
	void resolveSubmit(void *first, void *second, Rva8CCCE0Value *input, Rva8CD130Value *nameValue, void *key, int last);
};

void bfmeGo1231(BfmeA1231 *a, BfmeB1231 *b)
{
	BfmeE1231 *e1;
	BfmeE1231 *e2;
	BfmeE1231 *e3;
	BfmeE1231 *e;
	void *v;
	int i;

	e1 = a->m_bfme08[a->m_bfme00 - 1];
	e2 = a->m_bfme08[a->m_bfme00 - 2];
	e3 = a->m_bfme08[a->m_bfme00 - 3];
	v = (void *)((AptValue *)e1)->toInteger();
	((Rva008CF5A0Dispatch *)a)->resolveSubmit(b->m_bfme04, b->m_bfme08, (Rva8CCCE0Value *)e3, (Rva8CD130Value *)e2, v, 0);
	for (i = 1; i <= 3; ++i) {
		e = a->m_bfme08[a->m_bfme00 - i];
		if (!((unsigned char)(e->m_bfme04 >> 30) & 1))
			e->bfmeV1231B();
	}
	a->m_bfme00 -= 3;
}

// ?_FunctionAptActionNewObject@AptActionInterpreter@@SAXPAV1@PAULocalContextT@1@@Z
// EA Apt ActionScript NewObject (opcode 0x40), retail 0x008D0C60: slot 0x40
// of the opcode table based at 0x00ED5A68 (see
// the StoreRegister handler), at 0x00ED5B68.  The class name on
// top of the value stack and the argument count below it are popped, the
// object is built through the same AptActionInterpreter::_createObject the landed
// InitObject handler (0x008D0D80, below) uses, and the
// result -- or the fallback value when creation fails -- is pushed.  Layout
// below is that file's.

struct Rva8D0D80StringBlock { unsigned short m_refs; };
// 0x012D5298: the shared empty EA string block, defined once in
// game/GameEngine/Source/Common/Data/Rva012D5298.cpp.  This TU keeps its own
// Rva8D0D80StringBlock view of it and casts at the use.

// VA 0x01337A30 is Apt.cpp's ?g_rva01337A30AllocPair@@3PAUBfmeStringPool3AF0@@A (data_rows).

class Rva8D0D80String
{
public:
	Rva8D0D80String()
	{
		m_block = (Rva8D0D80StringBlock *)&g_rva012D5298Empty;
		++m_block->m_refs;
	}
	~Rva8D0D80String()
	{
		Rva8D0D80StringBlock *block = m_block;
		--block->m_refs;
		if (block->m_refs == 0)
			g_rva01337A30AllocPair->free(block);
	}
private:
	Rva8D0D80StringBlock *m_block;
};

// Rva8D0D80Table::addIfAbsent is defined below (0x0089DBC0).

class Rva8D0D80Result : public Rva8D0D80Value
{
public:
	Rva8D0D80Table m_table;
};

// Retail 0x008D0080, AptActionInterpreter::_createObject.

// 0x013379BC is the fallback value database pointer, defined as AptValue *
// by the fallback push handler (?g_bfmeFallbackDB@@3PAVAptValue@@A).

void AptActionInterpreter::_FunctionAptActionNewObject(AptActionInterpreter *interpreter, LocalContextT *localContext)
{
	Rva8D0D80State *state = (Rva8D0D80State *)interpreter;
	Rva8D0D80Context *context = (Rva8D0D80Context *)localContext;
	Rva8D0D80Value *nameValue = state->m_stack[state->m_count - 1];
	Rva8D0D80Value *countValue = state->m_stack[state->m_count - 2];
	Rva8D0D80String name;
	((Rva8CD130Value *)nameValue)->getName((Rva8CD130String *)&name);
	int count = ((AptValue *)countValue)->toInteger();

	for (int index = 1; index <= 2; ++index)
	{
		Rva8D0D80Value *old = state->m_stack[state->m_count - index];
		if (!((unsigned char)(old->m_flags >> 30) & 1))
			old->release();
	}
	state->m_count -= 2;

	Rva8D0D80Result *result = reinterpret_cast<Rva8D0D80Result *>(
		reinterpret_cast<AptActionInterpreter *>(state)->_createObject((AptValue *)context->m_owner,
			(AptValue *)context->m_scope, (const EAStringC *)&name, count, true));
	if (result != 0)
	{
		state->m_stack[state->m_count++] = result;
		if (!((unsigned char)(result->m_flags >> 30) & 1))
			result->addRef();
		result->release();
	}
	else
	{
		Rva8D0D80Value *fallback = reinterpret_cast<Rva8D0D80Value *>(g_bfmeFallbackDB);
		state->m_stack[state->m_count++] = fallback;
		if (!((unsigned char)(fallback->m_flags >> 30) & 1))
			fallback->addRef();
	}
}

// RVA 008D1540: cdecl dispatch-table body, 350 bytes.
// docs/analysis/0x008985c0.md: both conversions use the same top value.
// The address-derived types describe only the accessed layout.

// Retail 0x008D0080, AptActionInterpreter::_createObject.

struct Rva008D1540Context { void *m_unknown00; void *m_unknown04; void *m_scope08; };

void AptActionInterpreter::_FunctionAptActionNewMethod(AptActionInterpreter *interpreter, LocalContextT *localContext)
{
	Rva8D0D80State *state = (Rva8D0D80State *)interpreter;
	Rva008D1540Context *context = (Rva008D1540Context *)localContext;
    Rva8CD130Value *under = (Rva8CD130Value *)state->m_stack[state->m_count - 2];
    Rva8CD130Value *number = (Rva8CD130Value *)state->m_stack[state->m_count - 3];
    Rva8CD130Value *top = (Rva8CD130Value *)state->m_stack[state->m_count - 1];
    Rva8CD130String first;
    top->getName(&first);
    int count = ((AptValue *)number)->toInteger();
    Rva8CD130String second;
    top->getName(&second);
    Rva8D0D80Result *result = reinterpret_cast<Rva8D0D80Result *>(
        reinterpret_cast<AptActionInterpreter *>(state)->_createObject(
            (AptValue *)under, (AptValue *)context->m_scope08, (const EAStringC *)&first, count, true));
    for (int index = 1; index <= 3; ++index) {
        Rva8CD130Value *old = (Rva8CD130Value *)state->m_stack[state->m_count - index];
        if (!((unsigned char)(old->m_flags >> 30) & 1)) old->release();
    }
    state->m_count -= 3;
    if (result) {
        state->m_stack[state->m_count++] = (Rva8D0D80Value *)result;
        if (!((unsigned char)(result->m_flags >> 30) & 1)) result->addRef();
        result->release();
    } else {
        Rva8CD130Value *fallback = (Rva8CD130Value *)g_bfmeFallbackDB;
        state->m_stack[state->m_count++] = (Rva8D0D80Value *)fallback;
        if (!((unsigned char)(fallback->m_flags >> 30) & 1)) fallback->addRef();
    }
}

// RVA 008D16A0, opaque Apt dispatch-table body. No proprietary identity claim.
// Hub analysis proves the getName receivers and one-pointer mutable handles.
extern "C" unsigned __cdecl strlen(const char *);
extern "C" int __cdecl strncmp(const char *, const char *, unsigned);
static __forceinline bool startsWith(const char *text, const char *prefix) {
    return strncmp(text,prefix,strlen(prefix))==0;
}

static inline BfmeStringData3AF0 *sharedEmptyString012D5298();

// Rva8CD130String is this TU's handle-only view of the Apt string; the range
// removal it calls at 0x0089EEF0 is defined by EAStringC (see
// game/Libraries/Source/Apt/string/EAStringCRemoveRange.cpp), so the
// call is spelled through the defining owner rather than the stand-in view.
// The handle is one pointer wide in both views, so the cast carries no change.

extern void bfmeResetEVF(void *, BfmeStrVKI *);
struct Rva008D16A0Context { int m_unknown00; void *m_unknown04; int m_unknown08; };
extern void (__cdecl *rva01337858Callback)(const char *, const char *);
static __forceinline void dispatchCommand(const Rva8CD130String &name, const char *value) {
    const char *command=name.text()+strlen(rva012D5A08Prefix);
    rva01337858Callback(command,value);
}

void rva008D16A0Dispatch(Rva008AE770Stack *state, Rva008D16A0Context *context) {
    Rva8CD130Value *top=state->m_entries[state->m_count-1];
    Rva8CD130Value *under=state->m_entries[state->m_count-2];
    Rva8CD130String value;
    Rva8CD130String name;
    under->getName(&name);
    if (startsWith(name.text(),rva012D5A08Prefix)) {
        top->getName(&value);
        dispatchCommand(name,value.text());
    } else {
        int length=name.m_data->m_length;
        Rva8CD130String shortened;
        const unsigned block=(unsigned)name.m_data;
        // Retail +100/+10C reuse the LAST character for uppercase W/S.
        // Preserve that observed check, including its reads before the text
        // for nonempty strings shorter than four characters.
        if (!length || ((*(const char *)(length+block+7)=='f' || *(const char *)(length+block+7)=='F') &&
            (*(const char *)(length+block+6)=='w' || *(const char *)(length+block+7)=='W') &&
            (*(const char *)(length+block+5)=='s' || *(const char *)(length+block+7)=='S') && *(const char *)(length+block+4)=='.')) {
            top->getName(&value);
            shortened=name;
            if (shortened.m_data->m_length>=4) reinterpret_cast<EAStringC *>(&shortened)->rva0089EEF0(shortened.m_data->m_length-4,4);
            Rva8CD130Value *resolved=reinterpret_cast<Rva8CD130Value *>(state->createString(
                context->m_unknown04,context->m_unknown08,reinterpret_cast<BfmeStrVKI *>(&value),1,1,0));
            int type=resolved->m_flags&0x3f;
            if (type>=12 && type<=19 && !resolved->undefined()) bfmeResetEVF(resolved,reinterpret_cast<BfmeStrVKI *>(&value));
            for (int index=1;index<=2;++index) {
                Rva8CD130Value *old=state->m_entries[state->m_count-index];
                if (!old->retained()) old->rva008CDE50Slot04();
            }
            state->m_count-=2;
            g_bfmeTracker4310->rva00896AF0(&shortened,value);
            return;
        } else {
            Rva8CD130Value *resolved;
            int type=top->m_flags&0x3f;
            if ((type==1 || type==42) && !top->undefined()) {
                Rva8CD130Value *source=top;
                if (type!=1) source=source->m_indirect;
                resolved=reinterpret_cast<Rva8CD130Value *>(state->createString(context->m_unknown04,
                    context->m_unknown08,reinterpret_cast<BfmeStrVKI *>(&source->m_string),1,1,0));
            } else resolved=top;
            reinterpret_cast<Rva008CF3C0State *>(state)->parseAndAppend(resolved,
                reinterpret_cast<void *>(context->m_unknown08),reinterpret_cast<Rva008CF3C0String *>(&name));
        }
    }
    for (int index=1;index<=2;++index) {
        Rva8CD130Value *old=state->m_entries[state->m_count-index];
        if (!old->retained()) old->rva008CDE50Slot04();
    }
    state->m_count-=2;
}

// Link-Census: the name below has a byte-matched retail definition under another name.
#pragma comment(linker, "/alternatename:?rva01337858Callback@@3P6AXPBD0@ZA=?g_bfmeSlot10VB@@3P6AXXZA")

// Apt stack wrappers at 0x008D19C0 and 0x008D1A50.
struct Rva008D19C0Value { virtual void s0(); virtual void release(); unsigned int m_bits; };
struct Rva008D19C0Stack { int m_count; int m_4; Rva008D19C0Value** m_values; };

// Each step receives two cdecl arguments. The registry drain uses ECX.
class Rva8D0B00State;
struct Rva8D0B00Context;
struct Rva008D0F10Context;
typedef void (__cdecl *Rva008D19C0Step)(Rva008D19C0Stack*, int);

void aptPopAfter008D19C0(Rva008D19C0Stack* stack, int arg)
{
	(reinterpret_cast<Rva008D19C0Step>(&AptActionInterpreter::_FunctionAptActionCallFunction))(stack, arg);
	Rva008D19C0Value* top = stack->m_values[stack->m_count - 1];
	unsigned char flags = (unsigned char)(top->m_bits >> 30);
	if (!(flags & 1))
		top->release();
	stack->m_count--;
	if (g_rva01337810GcRoots->m_count && stack->m_count == 0)
		g_rva01337810GcRoots->rva008A30C0();
}

void aptPopAfter008D1A50(Rva008D19C0Stack* stack, int arg)
{
	(reinterpret_cast<Rva008D19C0Step>(&AptActionInterpreter::_FunctionAptActionCallMethod))(stack, arg);
	Rva008D19C0Value* top = stack->m_values[stack->m_count - 1];
	unsigned char flags = (unsigned char)(top->m_bits >> 30);
	if (!(flags & 1))
		top->release();
	stack->m_count--;
	if (g_rva01337810GcRoots->m_count && stack->m_count == 0)
		g_rva01337810GcRoots->rva008A30C0();
}

class BfmeG1211
{
public:
	void bfmeStep1211C();
	int m_bfme00;
	int m_bfme04;
};

void rva8CD130NamedDispatch(Rva8CD130State *state, Rva8CD130Context *context);

void bfmeGo1211(int *a, void *b)
{
	BfmeG1211 *g;

	AptActionInterpreter::_FunctionAptActionCallFunction((AptActionInterpreter *)a, (AptActionInterpreter::LocalContextT *)b);
	rva8CD130NamedDispatch((Rva8CD130State *)a, (Rva8CD130Context *)b);
	g = (BfmeG1211 *)g_rva01337810GcRoots;
	if (g->m_bfme04 && *a == 0)
		g->bfmeStep1211C();
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?bfmeStep1211C@BfmeG1211@@QAEXXZ=?rva008A30C0@Rva00899560Pool@@QAEXXZ")

class BfmeG1212
{
public:
	void bfmeStep1212C();
	int m_bfme00;
	int m_bfme04;
};

// The global at VA 0x01337810 is defined once in game/Libraries/Source/Apt/Apt.cpp
// as `struct Rva00899560Pool *g_rva01337810GcRoots`; this TU views it through
// its own local class, so the reference carries the canonical mangled name.

static BfmeG1212 *localBfme1212()
{
	return (BfmeG1212 *)g_rva01337810GcRoots;
}

void rva8CD130NamedDispatch(Rva8CD130State *state, Rva8CD130Context *context);

void bfmeGo1212(int *a, void *b)
{
	BfmeG1212 *g;

	AptActionInterpreter::_FunctionAptActionCallMethod((AptActionInterpreter *)a, (AptActionInterpreter::LocalContextT *)b);
	rva8CD130NamedDispatch((Rva8CD130State *)a, (Rva8CD130Context *)b);
	g = localBfme1212();
	if (g->m_bfme04 && *a == 0)
		g->bfmeStep1212C();
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?bfmeStep1212C@BfmeG1212@@QAEXXZ=?rva008A30C0@Rva00899560Pool@@QAEXXZ")

class BfmeE1215
{
public:
	virtual void bfmeV1215A();
	virtual void bfmeV1215B();
	unsigned m_bfme04;
};

class BfmeA1215
{
public:
	int m_bfme00;
	int m_bfme04;
	BfmeE1215 **m_bfme08;
	char m_bfmePad0c[0x60 - 0x0c];
	BfmeE1215 **m_bfme60;
};


void bfmeGo1215(BfmeA1215 *a, const unsigned char **b)
{
	const unsigned char *p;
	unsigned char c;
	BfmeE1215 *e;
	Rva00899560Pool *g;

	p = *b;
	c = *p;
	*b = p + 1;
	e = a->m_bfme60[c];
	a->m_bfme08[a->m_bfme00] = e;
	++a->m_bfme00;
	if (!((unsigned char)(e->m_bfme04 >> 30) & 1))
		e->bfmeV1215A();
	AptActionInterpreter::_FunctionAptActionCallFunction((AptActionInterpreter *)a, (AptActionInterpreter::LocalContextT *)b);
	e = a->m_bfme08[a->m_bfme00 - 1];
	if (!((unsigned char)(e->m_bfme04 >> 30) & 1))
		e->bfmeV1215B();
	--a->m_bfme00;
	g = g_rva01337810GcRoots;
	if (g->m_count && a->m_bfme00 == 0)
		g->rva008A30C0();
}

class BfmeE1213
{
public:
	virtual void bfmeV1213();
	unsigned m_bfme04;
};

class BfmeA1213
{
public:
	int m_bfme00;
	int m_bfme04;
	BfmeE1213 **m_bfme08;
	char m_bfmePad0c[0x60 - 0x0c];
	BfmeE1213 **m_bfme60;
};


void rva8CD130NamedDispatch(Rva8CD130State *state, Rva8CD130Context *context);

void bfmeGo1213(BfmeA1213 *a, const unsigned char **b)
{
	const unsigned char *p;
	unsigned char c;
	BfmeE1213 *e;
	Rva00899560Pool *g;

	p = *b;
	c = *p;
	*b = p + 1;
	e = a->m_bfme60[c];
	a->m_bfme08[a->m_bfme00] = e;
	++a->m_bfme00;
	if (!((unsigned char)(e->m_bfme04 >> 30) & 1))
		e->bfmeV1213();
	AptActionInterpreter::_FunctionAptActionCallFunction((AptActionInterpreter *)a, (AptActionInterpreter::LocalContextT *)b);
	rva8CD130NamedDispatch((Rva8CD130State *)a, (Rva8CD130Context *)b);
	g = g_rva01337810GcRoots;
	if (g->m_count && a->m_bfme00 == 0)
		g->rva008A30C0();
}

class BfmeE1216
{
public:
	virtual void bfmeV1216A();
	virtual void bfmeV1216B();
	unsigned m_bfme04;
};

class BfmeA1216
{
public:
	int m_bfme00;
	int m_bfme04;
	BfmeE1216 **m_bfme08;
	char m_bfmePad0c[0x60 - 0x0c];
	BfmeE1216 **m_bfme60;
};

void bfmeGo1216(BfmeA1216 *a, const unsigned char **b)
{
	const unsigned char *p;
	unsigned char c;
	BfmeE1216 *e;
	Rva00899560Pool *g;

	p = *b;
	c = *p;
	*b = p + 1;
	e = a->m_bfme60[c];
	a->m_bfme08[a->m_bfme00] = e;
	++a->m_bfme00;
	if (!((unsigned char)(e->m_bfme04 >> 30) & 1))
		e->bfmeV1216A();
	AptActionInterpreter::_FunctionAptActionCallMethod((AptActionInterpreter *)a, (AptActionInterpreter::LocalContextT *)b);
	e = a->m_bfme08[a->m_bfme00 - 1];
	if (!((unsigned char)(e->m_bfme04 >> 30) & 1))
		e->bfmeV1216B();
	--a->m_bfme00;
	g = g_rva01337810GcRoots;
	if (g->m_count && a->m_bfme00 == 0)
		g->rva008A30C0();
}

class BfmeE1214
{
public:
	virtual void bfmeV1214();
	unsigned m_bfme04;
};

class BfmeA1214
{
public:
	int m_bfme00;
	int m_bfme04;
	BfmeE1214 **m_stack;
	char m_bfmePad0c[0x60 - 0x0c];
	BfmeE1214 **m_bfme60;
};

void rva8CD130NamedDispatch(Rva8CD130State *state, Rva8CD130Context *context);

void bfmeGo1214(BfmeA1214 *a, const unsigned char **b)
{
	const unsigned char *p;
	unsigned char index;
	BfmeE1214 *e;
	Rva00899560Pool *g;

	p = *b;
	index = *p;
	*b = p + 1;
	e = a->m_bfme60[index];
	a->m_stack[a->m_bfme00] = e;
	++a->m_bfme00;
	if (!((unsigned char)(e->m_bfme04 >> 30) & 1))
		e->bfmeV1214();
	AptActionInterpreter::_FunctionAptActionCallMethod((AptActionInterpreter *)a, (AptActionInterpreter::LocalContextT *)b);
	rva8CD130NamedDispatch((Rva8CD130State *)a, (Rva8CD130Context *)b);
	g = g_rva01337810GcRoots;
	if (g->m_count && a->m_bfme00 == 0)
		g->rva008A30C0();
}

// ?_FunctionAptActionInitArray@AptActionInterpreter@@SAXPAV1@PAULocalContextT@1@@Z
// Apt opcode 0x42, retail 0x008C8240..0x008C834A.
// This handler has the array allocation inline; its unwind funclet deletes
// through 0x008A9120, the array class's sized delete.
struct Stack008C8240
{
	int m_count, m_capacity;
	AptValue **m_values;
	__forceinline void pop(int n) { for (int i = 1; i <= n; ++i) { AptValue *v = m_values[m_count - i]; if (!v->GetMaxRefCountHit()) v->Release(); } m_count -= n; }
	__forceinline void push(AptValue *v) { m_values[m_count++] = v; if (!v->GetMaxRefCountHit()) v->AddRef(); }
};
void AptActionInterpreter::_FunctionAptActionInitArray(AptActionInterpreter *interpreter, LocalContextT *)
{
	Stack008C8240 *state = (Stack008C8240 *)interpreter;
	int count = state->m_values[state->m_count - 1]->toInteger();
	state->pop(1);
	AptValue *array = (AptValue *)new (sizeof(Rva008B9C90HeaderedDeleting)) Rva008B9C90HeaderedDeleting;
	array->AddRef();
	for (int i = 0; i < count; ++i)
		((BfmeN1242 *)array)->rva008B8E10(i, (BfmeE1242 *)state->m_values[state->m_count - i - 1]);
	if (count > 0) state->pop(count);
	state->push(array);
	array->Release();
}

// Apt opcodes 0x1C and 0x1D: the named get and set on the two top stack values.
struct Rva8CD130Context
{
	int m_unused;
	void *m_first;
	void *m_second;
};

// const& parameters keep retail's register choice for the pushed arguments.
static __forceinline void rva8CD130Append(Rva8CD130State *state, void *const &first, void *const &second,
                                          Rva8CD130String *name, Rva8CD130Value *value)
{
	state->append(first, second, name, value, 1, 1, 0);
}

// ?Rva008CD050@@YAXPAVRva8CD130State@@PAURva8CD130Context@@@Z
// Apt opcode 0x1C, retail 0x008CD050..0x008CD12E, bounded by INT3 padding.
// Resolve the top value's name and replace it on the stack, balancing the two
// virtual references.
void Rva008CD050(Rva8CD130State *state, Rva8CD130Context *context)
{
	Rva8CD130Value *top = state->m_stack[state->m_count - 1];
	if (!top->undefined())
	{
		Rva8CD130String name;
		top->getName(&name);
		Rva8CD130Value *value = (Rva8CD130Value *)((Rva008AE770Stack *)state)->createStringFrom(
		    context->m_first, context->m_second, (BfmeStrVKI *)&name, 1, 1, 0);
		Rva8CD130Value *old = state->m_stack[state->m_count - 1];
		if (!old->maxRefCountHit()) old->release();
		--state->m_count;
		state->m_stack[state->m_count++] = value;
		if (!value->maxRefCountHit()) value->addRef();
	}
}

// ?rva8CD130NamedDispatch@@YAXPAVRva8CD130State@@PAURva8CD130Context@@@Z
// Apt opcode 0x1D, retail 0x008CD130 (224 bytes): store the top value under the
// name of the one below it, pop both, and drain the GC roots on an empty stack.
void rva8CD130NamedDispatch(Rva8CD130State *state, Rva8CD130Context *context)
{
	Rva8CD130State *owner = state;
	Rva8CD130String name;
	int count = owner->m_count;
	Rva8CD130Value *top = owner->m_stack[count - 1];
	Rva8CD130Value *under = owner->m_stack[count - 2];
	under->getName(&name);
	rva8CD130Append(owner, context->m_first, context->m_second, &name, top);

	for (int i = 1; i <= 2; ++i)
	{
		Rva8CD130Value *value = owner->m_stack[owner->m_count - i];
		if (!value->maxRefCountHit())
			value->release();
	}
	owner->m_count -= 2;
	if (g_rva01337810GcRoots->m_count != 0 && owner->m_count == 0)
		g_rva01337810GcRoots->rva008A30C0();
}

// EAStringC's two UTF-8 slices return a string by value. Rva8CD130String is the
// view of that one-pointer class whose copy and destruction this file has
// inline, so the slices are called through it.
typedef Rva8CD130String (Rva8CD130String::*Rva008C7950Suffix)(int) const;
typedef Rva8CD130String (Rva8CD130String::*Rva008C7950Mid)(int, int) const;
static __forceinline void clearString008C7950(Rva8CD130String &text)
{
	BfmeStringData3AF0 *old = text.m_data;
	if (--old->m_refCount == 0) g_rva01337A30AllocPair->free(old);
	text.m_data = sharedEmptyString012D5298();
	++text.m_data->m_refCount;
}

// ?stackSubstring008C7950@@YAXPAUStack008C7950@@@Z
// Apt opcode 0x15 (SWF StringExtract), retail 0x008C7950, 587 bytes.
// String layout and conversion ABI: docs/analysis/0x008985c0.md.
void stackSubstring008C7950(Stack008C7950 *state)
{
	union { EAStringC (EAStringC::*real)(int) const; Rva008C7950Suffix view; } suffix = { &EAStringC::utf8Suffix0089FAC0 };
	union { EAStringC (EAStringC::*real)(int, int) const; Rva008C7950Mid view; } mid = { &EAStringC::utf8Mid0089FBC0 };
	Value008C7950 *topValue = state->m_entries[state->m_count - 1];
	Value008C7950 *value = state->m_entries[state->m_count - 3];
	Value008C7950 *startValue = state->m_entries[state->m_count - 2];
	int count = reinterpret_cast<AptValue *>(topValue)->toInteger();
	int start = reinterpret_cast<AptValue *>(startValue)->toInteger() - 1;
	if (start < 0) start = 0;
	Rva8CD130String text;
	reinterpret_cast<Rva8CD130Value *>(value)->getName(&text);
	Rva008A9B00 *result = (*(Rva008A9B00 **)&g_rva01338478NodeHead);
	if (result)
	{
		(*(Rva008A9B00 **)&g_rva01338478NodeHead) = result->m_next;
		((BfmeRegistryKind1 *)g_rva01337810GcRoots)->addOrClear(result);
		if (((Rva8CD130String &)result->m_text).m_data != sharedEmptyString012D5298())
			reinterpret_cast<BfmeStrVKK *>(&((Rva8CD130String &)result->m_text))->bfmeTruncVKK(0);
	}
	else result = new Rva008A9B00;
	if (count == 0) clearString008C7950((Rva8CD130String &)result->m_text);
	else if (count < 0) ((Rva8CD130String &)result->m_text) = (text.*suffix.view)(start);
	else ((Rva8CD130String &)result->m_text) = (text.*mid.view)(start, count);
	for (int i = 1; i <= 3; ++i)
	{
		Value008C7950 *old = state->m_entries[state->m_count - i];
		if (!old->flag30()) old->release();
	}
	state->m_count -= 3;
	state->m_entries[state->m_count++] = (Value008C7950 *)result;
	if (!((Value008C7950 *)result)->flag30()) ((Value008C7950 *)result)->retain();
}

// ?_FunctionRva008CAC20@AptActionInterpreter@@SAXPAV1@PAULocalContextT@1@@Z
// Apt opcode 0x9F (SWF GotoFrame2, slot 0x00ED5CE4 of the table at 0x00ED5A68):
// pops a frame label or number, moves the target clip there and sets its play flag.
struct Rva008CAC20Character
{
	int findFrame(Rva008CAAE0String *name)
	{
		return ((BfmeF1034 *)&m_definition->m_frames)->bfmeGo1034F((int)name);
	}
	char m_pad00[0xc];
	Rva008CAAE0Definition *m_definition;
	char m_pad10[0xc];
	unsigned int m_flagsLow : 25;
	unsigned int m_playing : 1;
	unsigned int m_flagsHigh : 6;
};
struct Rva008CAC20Instance
{
	AptValue *value() { return (AptValue *)this; }
	void gotoFrame(int frame) { ((BfmeThingCBC *)this)->bfmeStepCBC(frame); }

	char m_pad00[0x50];
	Rva008CAC20Character *m_character;
};
typedef void (__cdecl *Rva008CAC20ResolveName)(Rva008CAC20Instance *, Rva008CAC20Instance *,
	Rva008CAAE0String *, Rva008CAC20Instance **, Rva008CAAE0String *);

// The context fields are read at each use, as retail does (see the Try handler).
#define owner ((Rva008CAC20Instance *)context->m_owner)
#define scope ((Rva008CAC20Instance *)context->m_scope)
void AptActionInterpreter::_FunctionRva008CAC20(
	AptActionInterpreter *interpreter, LocalContextT *context)
{
	const int *play = (const int *)(((unsigned int)context->m_pc + 3) & ~3u);
	context->m_pc = (const unsigned char *)(play + 1);
	AptValue *value = interpreter->At(0);

	Rva008CAC20Instance *target = 0;
	if (scope && scope->value()->isSprite())
		target = scope;
	else if (owner->value()->isSprite())
		target = owner;

	int type = value->m_flags & 63;
	int frame = -1;
	if ((type == 1 || type == 42) && !value->isUndefined())
	{
		Rva008CAC20Instance *found;
		Rva008CAAE0String name;
		((Rva008CAC20ResolveName)d_008c6320)(owner, scope, &fields(value)->string(), &found, &name);
		if (found->value()->isSprite() && (found->value()->getType() == 13 || found->value()->getType() == 18))
			frame = found->m_character->findFrame(&name);
	}
	else if (type == 7 && !value->isUndefined())
	{
		frame = value->toInteger();
	}

	if (frame != -1)
	{
		target->gotoFrame(frame);
		target->m_character->m_playing = *play != 0;
	}

	AptValue *old = interpreter->At(0);
	if (!old->GetMaxRefCountHit())
		old->Release();
	interpreter->m_stack.m_count--;
}
#undef owner
#undef scope

// ?addIfAbsent@Rva8D0D80Table@@QAEXPAVRva8D0D80String@@PAVRva8D0D80Value@@@Z
// Retail 0x0089DBC0: the lookup returns null before the method adds the pair.
void Rva8D0D80Table::addIfAbsent(Rva8D0D80String *name, Rva8D0D80Value *value)
{
	if (!((BfmeTab1024 *)this)->bfmeFind1024((int)name))
		add(name, value);
}

// ?_FunctionAptActionInitObject@AptActionInterpreter@@SAXPAV1@PAULocalContextT@1@@Z
// Apt opcode 0x43, retail 0x008D0D80: create an Object, move the counted
// name and value pairs from the stack into its table, and push it.
void AptActionInterpreter::_FunctionAptActionInitObject(AptActionInterpreter *interpreter, LocalContextT *localContext)
{
	Rva8D0D80State *state = (Rva8D0D80State *)interpreter;
	Rva8D0D80Context *context = (Rva8D0D80Context *)localContext;
	int count = ((AptValue *)state->m_stack[state->m_count - 1])->toInteger();
	Rva8D0D80Value *countValue = state->m_stack[state->m_count - 1];
	if (!((unsigned char)(countValue->m_flags >> 30) & 1))
		countValue->release();
	--state->m_count;

	Rva8D0D80Context *callContext = context;
	Rva8D0D80Result *result = reinterpret_cast<Rva8D0D80Result *>(
		reinterpret_cast<AptActionInterpreter *>(state)->_createObject((AptValue *)callContext->m_owner,
			(AptValue *)callContext->m_scope, (const EAStringC *)&bfmeObjDAE[100], 0, true));
	if (result != 0)
	{
		for (int remaining = count; remaining > 0; --remaining)
		{
			Rva8D0D80Value *value = state->m_stack[state->m_count - 1];
			Rva8D0D80Value *nameValue = state->m_stack[state->m_count - 2];
			Rva8CD130String name;
			((Rva8CD130Value *)nameValue)->getName(&name);
			result->m_table.add((Rva8D0D80String *)&name, value);

			for (int index = 1; index <= 2; ++index)
			{
				Rva8D0D80Value *old = state->m_stack[state->m_count - index];
				if (!((unsigned char)(old->m_flags >> 30) & 1))
					old->release();
			}
			state->m_count -= 2;
		}

		state->m_stack[state->m_count++] = result;
		if (!((unsigned char)(result->m_flags >> 30) & 1))
			result->addRef();
		result->release();
	}
	else
	{
		((BfmeStackBB *)state)->bfmePopN(count + count);
		Rva8D0D80Value *fallback = reinterpret_cast<Rva8D0D80Value *>(g_bfmeFallbackDB);
		state->m_stack[state->m_count++] = fallback;
		if (!((unsigned char)(fallback->m_flags >> 30) & 1))
			fallback->addRef();
	}
}

// ?_FunctionRva008CDC00@AptActionInterpreter@@SAXPAV1@PAULocalContextT@1@@Z
// Apt opcode 0x45 (SWF TargetPath, slot 0x00ED5B7C of the table at 0x00ED5A68):
// replaces the top value with the path string of the clip it resolves to, or
// with g_bfmeFallbackDB.
void bfmeResetEVF(void *ctx, BfmeStrVKI *text);
extern const char g_Rva0107301CEmptyString[];
static __forceinline AptValue *resolveValue008CDC00(AptActionInterpreter::LocalContextT *context, AptValue *value)
{
	AptValue *result;
	rva8CCCE0ResolveValue(context->m_owner, context->m_scope, (Rva8CCCE0Value *)value, (Rva8CCCE0Value **)&result);
	return result;
}
void AptActionInterpreter::_FunctionRva008CDC00(
	AptActionInterpreter *interpreter, LocalContextT *context)
{
	BfmeStrVKI path;
	AptValue *target = resolveValue008CDC00(context, interpreter->At(0));
	if (target)
	{
		int type = target->m_flags & 63;
		if (type >= 12 && type <= 19 && !target->isUndefined())
			bfmeResetEVF(target, &path);
		else
			path = BfmeStrVKI(g_Rva0107301CEmptyString);
		Rva008C3B60Node *result = CreateStringRva008C7D30();
		*(BfmeStrVKI *)&result->m_data = path;
		AptValue *old = interpreter->At(0);
		if (!old->GetMaxRefCountHit())
			old->Release();
		interpreter->m_stack.m_count--;
		interpreter->push((AptValue *)result);
	}
	else
	{
		AptValue *old = interpreter->At(0);
		if (!old->GetMaxRefCountHit())
			old->Release();
		interpreter->m_stack.m_count--;
		interpreter->push(g_bfmeFallbackDB);
	}
}

// Apt target-path parsing (0x008C6320, 0x008C4DA0) and the opcode-0x3D
// handler that uses it (0x008D0B00). VC7.1 /O2 keeps the handler's &selected
// and &key outputs unaliased (retail's register allocation) only while both
// parser bodies are visible to it, transitively
// (targets/game/reverse/identity_evidence/008d0b00-parser-visibility.md).
#pragma intrinsic(strcpy)
struct Root8C4DA0 { char pad[0x58]; BfmeNode1220 *root; };
struct Owner8C4DA0 { Root8C4DA0 *root; };
struct State8C4DA0 { char pad[0x122c]; Owner8C4DA0 *owner; };

// ?ParsePath8C4DA0@@YA_NPAVBfmeNode1220@@0PBVBfmeStrVKI@@PAPAV1@PAD@Z
inline __declspec(noinline) bool ParsePath8C4DA0(BfmeNode1220 *inputScope, BfmeNode1220 *context,
                                                 const BfmeStrVKI *path, BfmeNode1220 **out, char *name)
{
	BfmeNode1220 *scope = inputScope;
	const char *src = path->m_data->text();
	*name = 0;
	bool absolute = false;
	if (*src == '/')
	{
		scope = reinterpret_cast<State8C4DA0 *>(gpPool)->owner->root->root;
		++src;
		*out = scope;
		absolute = true;
	}
	else *out = scope;
	char buffer[256];
	char *dest = buffer;
	while (*src)
	{
		switch (*src)
		{
		case '.':
			if (src[1] == '.')
			{
				*dest++ = *src;
				*dest++ = *++src;
			}
			else
			{
				*dest = 0;
				BfmeNode1220 *next = (BfmeNode1220 *)scope->bfmeTest1220((int *)&Rva8CD130String(buffer), (int)context);
				context = 0;
				if (!next) { *out = 0; return absolute; }
				scope = next;
				dest = buffer;
			}
			break;
		case ':':
		{
			*dest = 0;
			BfmeNode1220 *found = (BfmeNode1220 *)scope->bfmeTest1220((int *)&Rva8CD130String(buffer), (int)context);
			context = 0;
			if (found)
			{
				*out = found;
				strcpy(name, src + 1);
				return absolute;
			}
			dest = buffer;
			break;
		}
		default: *dest++ = *src; break;
		}
		++src;
	}
	*dest = 0;
	if (context) scope = context;
	*out = scope;
	strcpy(name, buffer);
	return absolute;
}

// ?rva008C6320@@YA_NPAVBfmeNode1220@@0PBVBfmeStrVKI@@PAPAV1@PAV2@@Z
inline __declspec(noinline) bool rva008C6320(BfmeNode1220 *context, BfmeNode1220 *scope,
                                             const BfmeStrVKI *path, BfmeNode1220 **targetOut, BfmeStrVKI *nameOut)
{
	BfmeNode1220 *scopePointer = scope;
	const BfmeStrVKI &input = *path;
	AptStringHeader *inputBlock = input.m_data;
	const char *cursor = inputBlock->text();
	char name[256];
	char character = *cursor++;
	while (character != 0)
	{
		if (character < '0' || character == ':')
			goto parse;
		character = *cursor++;
	}
	if (scopePointer == 0)
	{
		++inputBlock->m_refs;
		AptStringHeader *oldBlock = nameOut->m_data;
		if (--oldBlock->m_refs == 0)
			g_rva01337A30AllocPair->free(oldBlock);
		nameOut->m_data = input.m_data;
		*targetOut = context;
		return false;
	}
parse:
	bool absolute = ParsePath8C4DA0(context, scopePointer, &input, targetOut, name);
	Rva8CD130String parsedName(name);
	++parsedName.m_data->m_refCount;
	AptStringHeader *oldBlock = nameOut->m_data;
	if (--oldBlock->m_refs == 0)
		g_rva01337A30AllocPair->free(oldBlock);
	nameOut->m_data = (AptStringHeader *)parsedName.m_data;
	return absolute;
}

// ?_FunctionAptActionCallFunction@AptActionInterpreter@@SAXPAV1@PAULocalContextT@1@@Z
// Apt opcode 0x3D (VA 0x012D5B5C in the table at 0x012D5A68). Its name, params
// and function locals follow Open BFME 2's _FunctionAptActionCallFunction
// (Code/Libraries/Source/Apt/AptActionInterpreterConstantHandlers.cpp at
// b5a7b8290a), the same opcode slot there; BFME 1's body has no debug call stack.
void AptActionInterpreter::_FunctionAptActionCallFunction(AptActionInterpreter *interpreter, LocalContextT *context)
{
	AptOperandStack *owner = &interpreter->m_stack;
	int count = owner->m_count;
	AptValue *name = owner->m_values[count - 1];
	AptValue *params = owner->m_values[count - 2];
	int number = params->toInteger();
	BfmeStrVKI key;
	AptValue *function = 0;
	AptValue *selected = 0;
	{
		unsigned flags = name->m_flags;
		int type = flags & 0x3f;
		if (type == 22)
		{
			flags >>= 15;
			if (!((unsigned char)~flags & 1))
				name = (AptValue *)((const Gen_008B8E50 *)name)->bfmeAt(0);
		}
		flags = name->m_flags;
		type = flags & 0x3f;
		if ((type == 1 || type == 42) && !((unsigned char)~(flags >> 15) & 1))
		{
			AptValue *stringValue = type == 1 ? name : fields(name)->m_stringObject;
			rva008C6320((BfmeNode1220 *)context->m_owner,
				(BfmeNode1220 *)context->m_scope,
				(const BfmeStrVKI *)((char *)stringValue + 8),
				(BfmeNode1220 **)&selected, &key);
			function = (AptValue *)((Rva008AE770Stack *)owner)->createString(
				selected, (int)context->m_scope, &key, 1, 1, 0);
		}
		else
			function = name;
	}
	function->AddRef();
	for (int i = 1; i <= 2; ++i)
	{
		AptValue *value = owner->m_values[owner->m_count - i];
		if (!((unsigned char)(value->m_flags >> 30) & 1))
			value->Release();
	}
	owner->m_count -= 2;
	((Rva008CF740 *)owner)->run(
		(Rva008CF740Value *)(selected != 0 ? selected : (AptValue *)context->m_owner),
		(Rva008CF740Value *)function, number);
	function->Release();
}
// Older callers still use the retired dump name.
#pragma comment(linker, "/alternatename:?d_008c6320@@YAXXZ=?rva008C6320@@YA_NPAVBfmeNode1220@@0PBVBfmeStrVKI@@PAPAV1@PAV2@@Z")

// ?_FunctionAptActionCallMethod@AptActionInterpreter@@SAXPAV1@PAULocalContextT@1@@Z
// Apt opcode 0x52, retail 0x008D0F10. It pops a member name, an object and an
// argument count, resolves the member (handling "super", Function "call" and
// "apply" and the "this" binding), invokes it through 0x008CF740 and
// special-cases Array "pop" and "shift". The value and stack views below are
// this handler's; they reach the shared members through the file's own classes.
class Rva00899C20Node {
public:
    int rva00899C20();
};
// Retail 0x013379C0, defined in Rva0089ABC0RegisterBuiltins.cpp (data_rows.csv).
extern Rva89ACB0Holder *g_Va013379C0;
class Rva008D0F10Value {
public:
    virtual void addRef();
    virtual void release();
    virtual void slot08();
    virtual void slot0c();
    virtual void slot10();
    virtual void slot14();
    virtual Rva008D0F10Value *slot18();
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
    Rva008D0F10Value *m_indirect;
    unsigned m_state1C;
    unsigned *m_items;
    int m_unknown24;
    int m_itemCount;
    unsigned char m_unknown2C[0x20];
    Rva008D0F10Value *m_owner4C;
    __forceinline void getName(Rva8CD130String *name) { reinterpret_cast<Rva8CD130Value *>(this)->getName(name); }
    __forceinline int toInteger() const { return reinterpret_cast<const AptValue *>(this)->toInteger(); }
    __forceinline int rva00899C20() { return reinterpret_cast<Rva00899C20Node *>(this)->rva00899C20(); }
    __forceinline int type() const { return m_flags & 0x3f; }
    __forceinline bool is(int kind) const { return type() == kind && !undefined(); }
    __forceinline bool isClip() const { return type() >= 0x0c && type() <= 0x13 && !undefined(); }
    __forceinline Rva008D0F10Value *item(int i) const { return reinterpret_cast<Rva008D0F10Value *>(m_items[i] & ~1u); }
    __forceinline bool undefined() const { return (~(unsigned(m_flags) >> 15) & 1) != 0; }
    __forceinline bool retained() const { return ((unsigned(m_flags) >> 30) & 1) != 0; }
    __forceinline unsigned kindBits() const { return reinterpret_cast<const unsigned short *>(this)[3] & 0xfff; }
};
class Rva008D0F10Stack {
public:
    __forceinline void bfmePop1232(int n) { reinterpret_cast<BfmeA1232 *>(this)->bfmePop1232(n); }
    __forceinline void invoke(Rva008D0F10Value *object, Rva008D0F10Value *function, int n) {
        reinterpret_cast<Rva008CF740 *>(this)->run(reinterpret_cast<Rva008CF740Value *>(object),
            reinterpret_cast<Rva008CF740Value *>(function), n);
    }
    int m_count;
    int m_unknown04;
    Rva008D0F10Value **m_entries;
    unsigned char m_unknown0C[0x0C];
    struct Scopes {
        int count;
        int unknown04;
        Rva008D0F10Value **items;
        __forceinline Rva008D0F10Value *top() const { return items[count - 1]; }
    } scopes;
    unsigned char m_unknown24[0x0C];
    int m_frameCount;
    int m_unknown34;
    Rva008D0F10Value **m_frames;
    __forceinline Rva008D0F10Value *at(int n) const { return m_entries[m_count - 1 - n]; }
    __forceinline void push(Rva008D0F10Value *value) {
        m_entries[m_count++] = value;
        if (!value->retained()) value->addRef();
    }
    __forceinline void pushFrame(Rva008D0F10Value *value) {
        m_frames[m_frameCount++] = value;
        value->addRef();
    }
    __forceinline Rva008D0F10Value *topFrame() const { return m_frames[m_frameCount - 1]; }
    __forceinline void popFrame() { topFrame()->release(); --m_frameCount; }
    __forceinline Rva008D0F10Value *topScope() const { return scopes.items[scopes.count - 1]; }
    __forceinline void pushScope(Rva008D0F10Value *value) {
        scopes.items[scopes.count++] = value;
        value->addRef();
    }
    __forceinline void popScope() { topScope()->release(); --scopes.count; }
    __forceinline void pop() {
        Rva008D0F10Value *old = m_entries[m_count - 1];
        if (!old->retained()) old->release();
        --m_count;
    }
};
struct Rva008D0F10Context {
    int m_unknown00;
    Rva008D0F10Value *m_target;
    int m_unknown08;
    int m_unknown0C;
    Rva008D0F10Value *m_global;
};
#define fallback008D0F10 (reinterpret_cast<Rva008D0F10Value *>(g_bfmeFallbackDB))
static __forceinline bool is008D0F10(const Rva8CD130String &name, const char *other) { return _strcmpi(name.text(), other) == 0; }
void AptActionInterpreter::_FunctionAptActionCallMethod(AptActionInterpreter *interpreter, LocalContextT *localContext)
{
	Rva008D0F10Stack *state = (Rva008D0F10Stack *)interpreter;
	Rva008D0F10Context *context = (Rva008D0F10Context *)localContext;
    Rva008D0F10Value *function = state->at(0);
    Rva008D0F10Value *object = state->at(1);
    Rva008D0F10Value *params = state->at(2);
    Rva8CD130String name;
    bool pushed = false;
    Rva008D0F10Value *fn = 0;
    if (function == fallback008D0F10) {
        name = Rva8CD130String("super");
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
        if (fn == 0 || fn == fallback008D0F10)
            fn = reinterpret_cast<Rva008D0F10Value *>(reinterpret_cast<Rva008AE770Stack *>(state)->createString(object, 0,
                reinterpret_cast<BfmeStrVKI *>(&name), 1, 1, 0));
        if (!fn || fn->undefined()) {
            if (is008D0F10(name, "apply") || is008D0F10(name, "call")) {
                fn = object;
                if (params->is(7) || params->is(6)) {
                    if (count > 0) {
                        Rva008D0F10Value *thisValue = state->at(0);
                        object = (!thisValue || thisValue->undefined()) ? fallback008D0F10 : thisValue;
                        state->pop();
                        --count;
                    } else {
                        object = fallback008D0F10;
                    }
                } else {
                    object = params;
                    count = state->at(0)->toInteger();
                    if (count > 1) {
                        Rva008D0F10Value *thisValue = state->at(1);
                        if (thisValue && !thisValue->undefined()) object = thisValue;
                        state->pop();
                        --count;
                    }
                    state->pop();
                }
                if (is008D0F10(name, "apply")) {
                    Rva008D0F10Value *array = state->at(0);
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
            Rva008D0F10Value *value = object;
            if (state->scopes.count == 0) {
                if (value == context->m_global) {
                    Rva8CD130String thisName("this");
                    value = reinterpret_cast<Rva008D0F10Value *>(reinterpret_cast<Rva008AE770Stack *>(state)->createString(context->m_target, 0,
                        reinterpret_cast<BfmeStrVKI *>(&thisName), 1, 1, 0));
                }
            } else {
                Rva008D0F10Value *top = state->scopes.top();
                if (value->isClip() && value->m_owner4C == top) {
                } else if (value != top) {
                    Rva008D0F10Value *hash = top->slot18();
                    while (hash) {
                        unsigned bits = hash->m_link;
                        unsigned proto = bits & ~1u;
                        if (!proto) break;
                        if (proto == (unsigned)value) {
                            good = false;
                            break;
                        }
                        hash = reinterpret_cast<Rva008D0F10Value *>(proto)->slot18();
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
            if (object == reinterpret_cast<Rva008D0F10Value *>(g_Va013379C0)) object = state->m_frames[state->m_frameCount - 2];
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
            Rva008D0F10Value *top = state->topScope();
            if (top->is(0x1b)) top->m_state1C &= ~0x200u;
            state->popScope();
        }
        if (stayAlive) object->release();
        if (state->at(0) != fallback008D0F10 && object->is(0x16) && (is008D0F10(name, "pop") || is008D0F10(name, "shift")))
            state->at(0)->release();
        state->popFrame();
    } else {
        state->bfmePop1232(count + 3);
        state->push(fallback008D0F10);
    }
}
#undef fallback008D0F10

struct Rva008C7C80State
{
    int m_count;
    int m_unknown04;
    Rva8CD130Value **m_values;
};

// ?Rva008C7C80@@YAXPAURva008C7C80State@@@Z
// Apt opcode 0x21 (SWF StringAdd), retail 0x008C7C80, the complete 174-byte body.
void Rva008C7C80(Rva008C7C80State *state)
{
    Rva8CD130Value *first = state->m_values[state->m_count - 2];
    Rva8CD130Value *second = state->m_values[state->m_count - 1];
    if (AptGetSwfVersion() == 7)
    {
        Rva008C3B60Node *created = (Rva008C3B60Node *)rva008B2EA0Create();
        ((Rva008B2EA0Node *)created)->append(g_stringBlock01338724 + 1);
        if (((AptValue *)second)->isUndefined())
            second = (Rva8CD130Value *)created;
        if (((AptValue *)first)->isUndefined())
            first = (Rva8CD130Value *)created;
    }
    Rva008C3B60Node *result = StringConcatRva008C6C20(first, second);
    int index = 1;
    do
    {
        Rva8CD130Value *old = state->m_values[state->m_count - index];
        if (!old->maxRefCountHit())
            old->release();
        ++index;
    } while (index <= 2);
    state->m_count -= 2;
    state->m_values[state->m_count] = (Rva8CD130Value *)result;
    ++state->m_count;
    Rva8CD130Value *value = (Rva8CD130Value *)result;
    if (!value->maxRefCountHit())
        value->addRef();
}

// Apt opcodes 0x3A and 0x3B (SWF Delete and Delete2), retail 0x008CD740 and
// 0x008CD8E0. Each clears a named value and replaces its operands with the
// pooled integer 1, which retail creates inline in both bodies.
struct Rva008CD740Context { unsigned m_00; void *m_04; void *m_08; };
struct Rva008CD8E0Context { unsigned m_00; void *m_04; void *m_08; };

// ?clearObjectName008CD740@@YAXPAVRva008CF3C0State@@PAURva008CD740Context@@@Z
void clearObjectName008CD740(Rva008CF3C0State *state, Rva008CD740Context *context)
{
	Rva8CD130State *stack = (Rva8CD130State *)state;
	Rva8CD130Value *top = stack->m_stack[stack->m_count - 1];
	Rva8CD130Value *under = stack->m_stack[stack->m_count - 2];
	if (under->rva008CDE50Slot24())
	{
		Rva8CD130String name;
		top->getName(&name);
		state->append(under, context->m_08, (Rva008CF3C0String *)&name, 0, 1, 1, 0);
	}
	for (int i = 1; i <= 2; ++i)
	{
		Rva8CD130Value *old = stack->m_stack[stack->m_count - i];
		if (!((unsigned char)(old->m_flags >> 30) & 1)) old->release();
	}
	stack->m_count -= 2;
	Rva8CD130Value *value = (Rva8CD130Value *)AptInteger::createInline(1);
	stack->m_stack[stack->m_count] = value;
	++stack->m_count;
	if (!((unsigned char)(value->m_flags >> 30) & 1)) value->addRef();
}

// ?clearNamedValue008CD8E0@@YAXPAVRva008CF3C0State@@PAURva008CD8E0Context@@@Z
void clearNamedValue008CD8E0(Rva008CF3C0State *state, Rva008CD8E0Context *context)
{
	Rva8CD130State *stack = (Rva8CD130State *)state;
	Rva8CD130Value *top = stack->m_stack[stack->m_count - 1];
	Rva8CD130String name;
	top->getName(&name);
	state->append(context->m_04, context->m_08, (Rva008CF3C0String *)&name, 0, 1, 1, 0);
	Rva8CD130Value *old = stack->m_stack[stack->m_count - 1];
	if (!((unsigned char)(old->m_flags >> 30) & 1)) old->release();
	--stack->m_count;
	Rva8CD130Value *value = (Rva8CD130Value *)AptInteger::createInline(1);
	stack->m_stack[stack->m_count] = value;
	++stack->m_count;
	if (!((unsigned char)(value->m_flags >> 30) & 1)) value->addRef();
}

class Rva8C77F0State
{
public:
	int m_count;
	int m_unused;
	Rva8CD130Value **m_stack;
};

// ?rva8C77F0PushStringLength@@YAXPAVRva8C77F0State@@@Z
// Apt opcode 0x14 (SWF StringLength), retail 0x008C77F0: replace the top value
// with an integer holding the length of its text. The integer is created inline.
void rva8C77F0PushStringLength(Rva8C77F0State *state)
{
	Rva8CD130Value *top = state->m_stack[state->m_count - 1];
	Rva8CD130String name;
	top->getName(&name);
	Rva8CD130Value *result = (Rva8CD130Value *)AptInteger::createInline(name.m_data->m_length);
	Rva8CD130Value *old = state->m_stack[state->m_count - 1];
	if (!old->maxRefCountHit())
		old->release();
	state->m_count--;
	state->m_stack[state->m_count] = result;
	state->m_count++;
	if (!result->maxRefCountHit())
		result->addRef();
}

struct Rva008C7500Stack
{
	int m_stackTop;
	int m_stackCapacity;
	Rva8CD130Value **m_stack;
};

// Apt opcode 0x13 (string equality), retail 0x008C7500, 752 bytes. For SWF 7
// two undefined operands are equal and one gives the undefined value; otherwise
// the operands' names are compared. The boolean is created inline.
void AptActionInterpreter::_FunctionRva008C7500(
	AptActionInterpreter *interpreterArg, LocalContextT *)
{
	Rva008C7500Stack *interpreter = (Rva008C7500Stack *)interpreterArg;
	Rva8CD130Value *top = interpreter->m_stack[interpreter->m_stackTop - 1];
	Rva8CD130Value *under = interpreter->m_stack[interpreter->m_stackTop - 2];
	Rva8CD130Value *result = 0;
	int undefinedCount = 0;
	if (AptGetSwfVersion() == 7)
	{
		if (top->isUndefined())
			++undefinedCount;
		if (under->isUndefined())
			++undefinedCount;
		switch (undefinedCount)
		{
		case 1:
			result = (Rva8CD130Value *)g_bfmeFallbackDB;
			break;
		case 2:
			result = (Rva8CD130Value *)AptBoolean::createInline(true);
			break;
		}
	}
	if (result == 0)
	{
		Rva8CD130String topName;
		Rva8CD130String underName;
		top->getName(&topName);
		under->getName(&underName);
		if (topName == underName)
			undefinedCount = 1;
		result = (Rva8CD130Value *)AptBoolean::createInline(undefinedCount != 0);
	}
	for (int index = 1; index <= 2; ++index)
	{
		Rva8CD130Value *value =
			interpreter->m_stack[interpreter->m_stackTop - index];
		if (!value->maxRefCountHit())
			value->release();
	}
	interpreter->m_stackTop -= 2;
	interpreter->m_stack[interpreter->m_stackTop] = result;
	++interpreter->m_stackTop;
	if (!result->maxRefCountHit())
		result->addRef();
}

struct Rva008CEE40Context
{
	int field00;
	void *field04;
	int field08;
};

// ?rva008CEE40@@YAXPAVRva008AE770Stack@@PAURva008CEE40Context@@@Z
// Apt opcode 0x54, retail 0x008CEE40, 491 bytes; semantic identity unproven.
// The two top values are resolved by name; the result is true when the first
// is a defined type 0x1B, the second a defined type 0x1C, and the virtual at
// +0x48 of the first accepts the second. The boolean is created inline.
void rva008CEE40(Rva008AE770Stack *stack, Rva008CEE40Context *context)
{
	Rva8CD130Value *topString;
	Rva8CD130Value *underString;
	{
		Rva8CD130String name;
		Rva8CD130String *out = &name;
		stack->m_entries[stack->m_count - 1]->getName(out);
		topString = (Rva8CD130Value *)stack->createString(
			context->field04, context->field08, (BfmeStrVKI *)&name, 1, 1, 0);
		Rva8CD130Value *under = stack->m_entries[stack->m_count - 2];
		under->getName(&name);
		underString = (Rva8CD130Value *)stack->createString(
			context->field04, context->field08, (BfmeStrVKI *)&name, 1, 1, 0);
	}
	bool equal;
	if ((topString->m_flags & 0x3f) == 0x1b &&
		!topString->isUndefined() &&
		(underString->m_flags & 0x3f) == 0x1c &&
		!underString->isUndefined() &&
		fields((AptValue *)topString)->slotAt48((int)underString))
		equal = 1;
	else
		equal = 0;
	for (int index = 1; index <= 2; ++index)
	{
		Rva8CD130Value *value = stack->m_entries[stack->m_count - index];
		if (!value->maxRefCountHit())
			value->release();
	}
	stack->m_count -= 2;
	AptBoolean *result = AptBoolean::createInline(equal);
	stack->m_entries[stack->m_count] = (Rva8CD130Value *)result;
	++stack->m_count;
	if (!((Rva8CD130Value *)result)->maxRefCountHit())
		((Rva8CD130Value *)result)->addRef();
}

extern "C" long __cdecl strtol(const char *, char **, int);
extern "C" int __cdecl isdigit(int);
#pragma intrinsic(memcmp, fabs)

// The views Equals2 reads its operands through.
class Rva008C8AC0String
{
public:
	Rva008C8AC0String() : m_data((BfmeStringData3AF0 *)&g_rva012D5298Empty)
	{
		++m_data->m_refCount;
	}
	__forceinline ~Rva008C8AC0String()
	{
		BfmeStringData3AF0 *old = m_data;
		if (--old->m_refCount == 0)
			g_rva01337A30AllocPair->free(old);
	}
	int getLength() const { return m_data->m_length; }
	char *text() const { return (char *)(m_data + 1); }
	int find(char c) { return ((EAStringC *)this)->Find(c, 0); }
	int find0089FF80(const char *needle, int start) { return ((Rva8CD130String *)this)->find0089FF80(needle, start); }
	__forceinline bool isEqualTo(const Rva008C8AC0String *other) const
	{
		int length = getLength();
		if (length != other->getLength())
			return false;
		if (m_data == other->m_data)
			return true;
		if (memcmp(text(), other->text(), length) == 0)
			return true;
		return false;
	}
	BfmeStringData3AF0 *m_data;
};

class Rva008C8AC0Value : public AptValue
{
public:
	void toString(Rva008C8AC0String *output)
	{
		((Rva8CD130Value *)this)->getName((Rva8CD130String *)output);
	}
	__forceinline bool isUndefined() const { return !m_valid15; }
	__forceinline bool isInteger() const { return m_type == 7 && !isUndefined(); }
	__forceinline bool isFloat() const { return m_type == 6 && !isUndefined(); }
	__forceinline bool isString() const
	{
		return (m_type == 1 || m_type == 42) && !isUndefined();
	}
	__forceinline bool isNone() const { return m_type == 3; }
	__forceinline bool isBoolean() const { return m_type == 5 && !isUndefined(); }
	__forceinline int getVtblIndex() const { return m_type; }
	__forceinline Rva008C8AC0String *string()
	{
		return (Rva008C8AC0String *)&(m_type == 1 ? this : m_indirect)->m_value;
	}
	int m_value;
	char m_pad0c[0x14];
	Rva008C8AC0Value *m_indirect;
};

struct Rva008C8AC0Stack
{
	Rva008C8AC0Value *at(int index) { return m_stack[m_stackTop - index - 1]; }
	__forceinline void pop(int count)
	{
		for (int index = 1; index <= count; ++index)
		{
			Rva008C8AC0Value *value = m_stack[m_stackTop - index];
			if (!value->GetMaxRefCountHit())
				value->Release();
		}
		m_stackTop -= count;
	}
	__forceinline void push(Rva008C8AC0Value *value)
	{
		m_stack[m_stackTop++] = value;
		if (!value->GetMaxRefCountHit())
			value->AddRef();
	}
	int m_stackTop;
	int m_stackCapacity;
	Rva008C8AC0Value **m_stack;
};

// Expanded in place here; its own body is matched at 0x008C4A30
// (Rva008C4A30Check.cpp).
static __forceinline bool failsNumericConversion008C8AC0(Rva008C8AC0Value *value)
{
	if (value->isInteger() || value->isFloat())
		return false;

	if (value->isString())
	{
		Rva008C8AC0String string;
		value->toString(&string);

		if (string.getLength() == 0)
			return true;

		if (string.text()[0] == '0' && string.getLength() > 2
			&& string.text()[1] == 'x')
		{
			char *end;
			strtol(string.text(), &end, 16);
			if (*end == 0)
				return false;
		}

		bool sawDot = false;
		char last = string.text()[string.getLength() - 1];
		if (last != '-' && last != '+' && last != 'e' && last != '.'
			&& !isdigit(last))
			return true;

		char first = string.text()[0];
		if (first != '.' && first != '-' && first != '+' && !isdigit(first))
			return true;

		for (int index = 1; index < string.getLength(); ++index)
		{
			if (string.text()[index] == '.' && !sawDot)
			{
				sawDot = true;
				continue;
			}
			if (string.text()[index] == 'e' && index != 1)
			{
				if (index == 2 && (string.text()[0] == '+'
					|| string.text()[0] == '-'))
					return true;
				int next = index + 1;
				if (next < string.getLength())
				{
					char following = string.text()[index + 1];
					if (following != '-' && following != '+'
						&& !isdigit(following))
						return true;
					index = next;
				}
				continue;
			}
			if (!isdigit(string.text()[index]))
				return true;
		}
		return false;
	}

	if (!value->isUndefined() && !value->isNone())
		return true;
	if (AptGetSwfVersion() == 7)
		return true;
	return false;
}

// Apt opcode 0x49 (SWF Equals2), retail 0x008C8AC0, 2954 bytes. The
// result boolean is created inline.
void AptActionInterpreter::_FunctionAptActionEquals2(
	AptActionInterpreter *interpreterArg, LocalContextT *)
{
	Rva008C8AC0Stack *interpreter = (Rva008C8AC0Stack *)interpreterArg;
	Rva008C8AC0Value *a = interpreter->at(0);
	Rva008C8AC0Value *b = interpreter->at(1);
	int result = 0;

	if (a->getVtblIndex() == 19)
		a = (Rva008C8AC0Value *)g_bfmeFallbackDB;
	if (b->getVtblIndex() == 19)
		b = (Rva008C8AC0Value *)g_bfmeFallbackDB;

	if (AptGetSwfVersion() == 7)
	{
		if (a->isUndefined())
			result++;
		if (b->isUndefined())
			result++;
		if (result > 0)
		{
			interpreter->pop(2);
			interpreter->push((Rva008C8AC0Value *)AptBoolean::createInline(result == 2));
			return;
		}
	}

	if (((a->isInteger() || a->isFloat() || a->isBoolean() || a->isString())
			&& (b->isInteger() || b->isFloat() || b->isBoolean() || b->isString()))
		|| a->getVtblIndex() == b->getVtblIndex())
	{
		if (a->isUndefined())
			result = 1;
		else if (a->isInteger() && b->isInteger())
			result = a->toInteger() == b->toInteger();
		else if (a->isFloat() && b->isFloat())
			result = a->toNumber() == b->toNumber();
		else if (a->isString() && b->isString())
		{
			// The string itself, or the one a wrapper (type 42) points to.
			Rva008C8AC0Value *sa = a->getVtblIndex() == 1 ? a : a->m_indirect;
			Rva008C8AC0Value *sb = b->getVtblIndex() == 1 ? b : b->m_indirect;
			if (((Rva008C8AC0String *)&sb->m_value)->isEqualTo((Rva008C8AC0String *)&sa->m_value))
				result = 1;
		}
		else if (((a->isInteger() || a->isFloat()) && !failsNumericConversion008C8AC0(b))
			|| ((b->isInteger() || b->isFloat()) && !failsNumericConversion008C8AC0(a)))
		{
			bool aHasDot = false;
			bool bHasDot = false;
			if (a->isString() || a->isFloat())
			{
				if (a->isFloat() || a->string()->find('.') != -1)
					aHasDot = true;
			}
			if (b->isString() || b->isFloat())
			{
				if (b->isFloat() || b->string()->find('.') != -1)
					bHasDot = true;
			}
			if (a->isInteger())
			{
				int na = a->toInteger();
				if (bHasDot)
				{
					float fb = b->toNumber();
					result = (float)fabs(na - fb) < 0.001f;
				}
				else
				{
					int nb = b->toInteger();
					result = na == nb;
				}
			}
			else if (b->isInteger())
			{
				int nb = b->toInteger();
				if (aHasDot)
				{
					float fa = a->toNumber();
					result = (float)fabs(fa - nb) < 0.001f;
				}
				else
				{
					int na = a->toInteger();
					result = na == nb;
				}
			}
			else
			{
				float fa = a->toNumber();
				float fb = b->toNumber();
				result = (float)fabs(fa - fb) < 0.001f;
			}
		}
		else if (a->isString() && !b->isBoolean())
		{
			Rva008C8AC0String textA, textB;
			a->toString(&textA);
			b->toString(&textB);
			result = textA.isEqualTo(&textB) ? 1 : 0;
		}
		else if (a->isBoolean() && !b->isString())
			result = a->toInteger() == b->toInteger() ? 1 : 0;
		else
			result = a == b;
	}
	else if (a->isUndefined() && b->isUndefined())
		result = 1;

	interpreter->pop(2);
	interpreter->push((Rva008C8AC0Value *)AptBoolean::createInline(result != 0));
}

struct Rva008C9650Stack
{
	__forceinline void pop()
	{
		Rva008C8AC0Value *value = m_stack[m_stackTop - 1];
		if (!value->GetMaxRefCountHit())
			value->Release();
		--m_stackTop;
	}
	__forceinline void push(Rva008C8AC0Value *value)
	{
		m_stack[m_stackTop++] = value;
		if (!value->GetMaxRefCountHit())
			value->AddRef();
	}
	int m_stackTop;
	int m_stackCapacity;
	Rva008C8AC0Value **m_stack;
};

// Apt opcode 0x4A (SWF ToNumber), retail 0x008C9650, 1304 bytes: turns the
// value on top of the stack into a number. A string that holds a '.' becomes
// a float, any other numeric value an integer. A value that is no number,
// and an undefined one in SWF 7, becomes "undefined". Both number values are
// created inline.
void AptActionInterpreter::_FunctionAptActionToNumber(
	AptActionInterpreter *interpreterArg, LocalContextT *)
{
	Rva008C9650Stack *interpreter = (Rva008C9650Stack *)interpreterArg;
	Rva008C8AC0Value *value = interpreter->m_stack[interpreter->m_stackTop - 1];
	if (value->isFloat() || value->isInteger())
		return;
	Rva008C8AC0Value *result = (Rva008C8AC0Value *)g_bfmeFallbackDB;
	if (!failsNumericConversion008C8AC0(value))
	{
		if (AptGetSwfVersion() == 7 && value->isUndefined())
		{
			interpreter->pop();
			interpreter->push(result);
			return;
		}
		Rva008C8AC0String text;
		value->toString(&text);
		if (text.find0089FF80(".", 0) != -1)
			result = (Rva008C8AC0Value *)AptFloat::createInline(value->toNumber());
		else
			result = (Rva008C8AC0Value *)AptInteger::createInline(value->toInteger());
	}
	interpreter->pop();
	interpreter->push(result);
}
