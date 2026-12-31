#include "Rva89ACB0Holder.h"

#include <math.h>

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
class BfmeStrVKI;
struct Rva008AE770Stack
{
public:
	Rva00899770 *createString(void *, int, BfmeStrVKI *, int, int, int);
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

// ?rva8CF1B0ProcessRecord@@YAXPAVRva8CF1B0State@@PAURva8CF1B0Cursor@@@Z

struct Rva8CF1B0StringBlock { unsigned short m_refs; };

// The Apt allocator-hook pair pointer at VA 0x01337A30, defined once by
// game/Libraries/Source/Apt/Apt.cpp.  Slot +4 is the deallocator this TU calls;
// the view below is the TU-local spelling of that second slot.
struct BfmeStringPool3AF0;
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
class Rva8CD130Value;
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

class AptValue;

void rva8CF1B0ProcessRecord(Rva8CF1B0State *state, Rva8CF1B0Cursor *cursor)
{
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

class AptPrototypeLink;
class Rva008CAAE0String;
class AptValue
{
public:
	virtual void addRef();
	virtual void release();
	virtual void slot2();
	virtual void slot3();
	virtual void slot4();
	virtual bool tagged();
	virtual AptPrototypeLink *getList();
	virtual void slot7();
	virtual void slot8();
	virtual void slot9();
	virtual void slot10();
	virtual void slot11();
	virtual void slot12();
	virtual void slot13();
	virtual void slot14();
	virtual void slot15();
	virtual void consumeArray(AptPrototypeLink **items, int count);

	int toInteger() const;
	float toNumber();
	bool isUndefined() const
	{
		return ((m_valueBits >> 15) & 1) == 0;
	}
	bool GetMaxRefCountHit() const
	{
		return (m_valueBits >> 30 & 1) != 0;
	}
	Rva008CAAE0String &string()
	{
		int type = m_valueBits & 63;
		return *(Rva008CAAE0String *)((char *)(type == 1 ? this : m_stringObject) + 8);
	}

	unsigned int m_valueBits;
	char m_pad08[0x18];
	AptValue *m_stringObject;
};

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
class BfmeTaggedItem;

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

class Rva00899770;

struct AptOperandStack
{
	__forceinline void pop()
	{
		m_values[m_count - 1]->release();
		--m_count;
	}
	int m_count;
	int m_capacity;
	AptCreatedObject **m_values;
};

class AptObject;

class AptActionInterpreter
{
public:
	struct LocalContextT
	{
		const unsigned char *m_pc;
		Rva008CAAE0Instance *m_owner;
		void *m_scope;
	};

	static void _FunctionRva008CAAE0(
		AptActionInterpreter *interpreter, LocalContextT *context);

	static void _FunctionAptActionImplementsOp(
		AptActionInterpreter *interpreter, LocalContextT *context);
	AptValue *At(int index) { return (AptValue *)m_stack.m_values[m_stack.m_count - index - 1]; }
	void popValues(int count) { ((BfmeA1232 *)this)->bfmePop1232(count); }
	AptObject *_createObject(AptValue *context, AptValue *with, const EAStringC *className, int nParams,
	                         bool runConstructor);

private:
	__forceinline AptCreatedObject *object(int n) { return m_stack.m_values[m_stack.m_count - n]; }
	__forceinline AptValue *value(int n) { return (AptValue *)m_stack.m_values[m_stack.m_count - n]; }

	AptOperandStack m_stack;
	unsigned char m_unknown0C[0x30 - 0x0c];
	AptOperandStack m_constructed;
};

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
		AptPrototypeLink *list = value->getList()->next();

		if (!list)
		{
			Rva89ACB0Holder *made = new Rva89ACB0Holder((BfmeHeld99CB0 *)value);
			list = (AptPrototypeLink *)made;
			value->getList()->setNext((AptPrototypeLink *)made);
		}
		items[index] = list;
	}

	top->consumeArray(items, count);
	interpreter->popValues(count + 2);
}

// Apt opcode 0x9E handler (Flash ActionCall slot 0x00ED5CE0 of the table at 0x00ED5A68):
// pops a frame label or number and runs that frame's actions on the calling instance.

struct Rva008CAAE0StringBlock { unsigned short m_refs; };

struct BfmeStringPool3AF0;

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
	int type = value->m_valueBits & 63;
	int frame = -1;

	if ((type == 1 || type == 42) && !value->isUndefined())
	{
		Rva008CAAE0Instance *target;
		Rva008CAAE0String name;
		((Rva008CAAE0ResolveName)d_008c6320)(context->m_owner, context->m_scope,
			&value->string(), &target, &name);
		frame = target->m_character->findFrame(&name);
	}
	else if (type == 7 && !value->isUndefined())
	{
		frame = value->toInteger();
	}

	AptValue *old = interpreter->At(0);
	if (!old->GetMaxRefCountHit())
		old->release();
	interpreter->m_stack.m_count--;

	if (frame != -1)
		context->m_owner->m_character->m_definition->m_frames.bfmeDump1226(context->m_owner, frame);
}

// ?rva8CD520ConfigureState@@YAXPAVRva8CD520State@@PAURva8CD520Context@@@Z
// Apt handler 0x008CD520: resolve a string target, store it with offset and bounds, pop 3 or 7 values.

struct Rva8CD520StringBlock { unsigned short m_refs; };
// Retail 0x008CD56C/577 use the empty block at VA 0x012D5298;
// 0x008CD5E6 loads the allocation pair at VA 0x01337A30, then calls
// its second slot with one pointer and caller cleanup. Both have owners.

struct BfmeStringPool3AF0;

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

class BfmeStrVKI;
class Rva00899770;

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
extern BfmePickWorld1284 *g_bfmeHolderBU;
typedef void (__cdecl *Rva8CD520ResolveName)(void *, void *, Rva8CD520String *, void **,
	Rva8CD520String *);

void rva8CD520ConfigureState(Rva8CD520State *state, Rva8CD520Context *context)
{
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
	reinterpret_cast<Rva8CD520Packet *>(g_bfmeHolderBU)->m_value = value;
	reinterpret_cast<Rva8CD520Packet *>(g_bfmeHolderBU)->m_x = 0.0f;
	reinterpret_cast<Rva8CD520Packet *>(g_bfmeHolderBU)->m_y = 0.0f;
	reinterpret_cast<Rva8CD520Packet *>(g_bfmeHolderBU)->m_a = -9999.0f;
	reinterpret_cast<Rva8CD520Packet *>(g_bfmeHolderBU)->m_b = -9999.0f;
	reinterpret_cast<Rva8CD520Packet *>(g_bfmeHolderBU)->m_c = -9999.0f;
	reinterpret_cast<Rva8CD520Packet *>(g_bfmeHolderBU)->m_d = -9999.0f;

	if (!state->top(1)->isType(7))
	{
		reinterpret_cast<Rva8CD520Packet *>(g_bfmeHolderBU)->m_x = (float)reinterpret_cast<Rva8CD520Packet *>(g_bfmeHolderBU)->m_width - value->m_x;
		reinterpret_cast<Rva8CD520Packet *>(g_bfmeHolderBU)->m_y = (float)reinterpret_cast<Rva8CD520Packet *>(g_bfmeHolderBU)->m_height - value->m_y;
	}

	if (state->top(2)->isType(7))
	{
		popCount = 7;
		reinterpret_cast<Rva8CD520Packet *>(g_bfmeHolderBU)->m_d = state->top(3)->toFloat();
		reinterpret_cast<Rva8CD520Packet *>(g_bfmeHolderBU)->m_c = state->top(4)->toFloat();
		reinterpret_cast<Rva8CD520Packet *>(g_bfmeHolderBU)->m_b = state->top(5)->toFloat();
		reinterpret_cast<Rva8CD520Packet *>(g_bfmeHolderBU)->m_a = state->top(6)->toFloat();
	}
	state->popValues(popCount);
}

// Retail 0x008CDE50, 907 bytes. The Apt member lookup action: the stack holds a
// name on top of an object, and both are replaced by the member's value. Arrays
// take a number, extern objects ask the host callback, everything else goes
// through the variable lookup, which then retries along the scope's chain.
// The shape follows _FunctionAptActionGetMember in bfme2-rebuild's
// AptActionInterpreter.cpp; the recorded name stays address-derived.
// Caller contract: PushOperandContinue008CE9E0.cpp.
// String handles and hub ABI: docs/analysis/0x008985c0.md.

class BfmeStrVKI;
class BfmeStrVKK { public: void bfmeTruncVKK(unsigned); };
class Rva8CD130String {
public:
    Rva8CD130String &rva0089EA60Append(const char *text);
    __forceinline Rva8CD130String() { m_data=&g_bfmeDefaultString1284; ++m_data->m_refCount; }
    __forceinline ~Rva8CD130String() {
        BfmeStringData3AF0 *old=m_data;
        if (--old->m_refCount==0) g_rva01337A30AllocPair->free(old);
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

class Gen_008B8E50 { public: int bfmeAt(int) const; };
class Rva00899770;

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
class Rva008A9B00;
class Rva008CF3C0String;
class Rva008CF3C0State {
public:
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

class Rva8D0D80String;
class Rva8D0D80Value;
class Rva8D0D80Table
{
public:
	void add(Rva8D0D80String *key, Rva8D0D80Value *value);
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

class BfmeItem937E;
class BfmeThing937E { public: void bfmeGo937E(BfmeItem937E *); };
class Rva8D0D80String;
class Rva8D0D80Value;

class AptValue;
struct Rva00899C20Registry;
extern Rva00899C20Registry *g_Va013387D8;
// VA 0x01338710 is element 164 of the 178-entry string array the .CRT initializer
// 0x00C6DC90 vector-constructs at VA 0x01338480 (stride 4, count 0xB2), defined once
// as bfmeObjDAE in Rva00C6DC90ArrayInit.cpp; Rva8CE890PushNamedString.cpp passes the
// same element.
extern "C" BfmeStrVKI bfmeObjDAE[178];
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

class Rva8CD130String;
class Rva8CD130Value;

class Rva00899770;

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

struct AptObjectHash;

class Rva008CF740Value;

class BfmeTab1024
{
public:
	int bfmeFind1024(int key);
};
class BfmeE1242;

struct Rva00899C20Registry;

extern void *(__cdecl *Rva008C5D70Alloc)(unsigned bytes);
class BfmeItemDX;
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
			m_constructed.m_values[m_constructed.m_count++] = created;
			created->addRef();
			((Rva008CF740 *)this)->run((Rva008CF740Value *)created, (Rva008CF740Value *)def, nParams);
			AptCreatedObject *top = m_stack.m_values[m_stack.m_count - 1];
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
