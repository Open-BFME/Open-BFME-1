// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// AptActionInterpreter::_FunctionAptActionImplementsOp (0x008CF030): the
// "implements" instruction. It collects the prototype of every interface on the
// stack, makes one where an interface has none yet, and hands the array to the
// object on top of the stack.
//
// Evidence for the name: the retail opcode table at 0x012D5A68 holds this
// address at index 44. The same table has LessThan at 15 and Random at 48, and
// BFME 2 lists ImplementsOp under 44 with the same loop.

struct BfmeStringData3AF0
{
	unsigned short m_refCount, m_length, m_capacity, m_unknown06;
};
struct BfmeStringPool3AF0
{
	void *m_unknown00;
	void (__cdecl *free)(void *);
};
// Retail 0x012D5298 is ?g_rva012D5298Empty@@3VStringDataC@EAStringC@@A
// (data_rows.csv, Common/Data/Rva012D5298.cpp); g_bfmeDefaultString1284 was only a pin.
class EAStringC
{
public:
	class StringDataC;
};
extern EAStringC::StringDataC g_rva012D5298Empty;
#define g_bfmeDefaultString1284 ( *(BfmeStringData3AF0 *)&g_rva012D5298Empty )
extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;
extern void *(__cdecl *Rva008C5D70Alloc)(unsigned);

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
class BfmeHeld99CB0;

// The unwind funclet frees through the matched sized delete at 0x00897590.
class Rva00897590HeaderedDelete
{
public:
	static void operator delete(void *, unsigned);
};

class Rva89ACB0Holder : public Rva00897590HeaderedDelete
{
public:
	Rva89ACB0Holder(BfmeHeld99CB0 *value);
	static void *operator new(unsigned size)
	{
		void *raw = Rva008C5D70Alloc(size + 8);
		void *object = (char *)raw + 8;
		bfmePush((BfmeItemDX *)object);
		return object;
	}

private:
	char m_gap00[0x1c];
};

class BfmeA1232
{
public:
	void bfmePop1232(int count);
};

class AptActionInterpreter
{
public:
	struct LocalContextT;

	static void _FunctionAptActionImplementsOp(
		AptActionInterpreter *interpreter, LocalContextT *context);

	AptValue *At(int index) { return m_stack[m_count - index - 1]; }
	void popValues(int count) { ((BfmeA1232 *)this)->bfmePop1232(count); }

	int m_count;
	int m_unused;
	AptValue **m_stack;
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
