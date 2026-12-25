// ?Rva008965B0@Rva00893030Manager@@QAEXXZ
// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
//
// Retail 0x008965B0 (352 bytes): moves every tracked Apt file through its load
// states until a pass changes nothing. State 1 starts the load through the
// host callback, state 3 waits for its dependencies (0x00895B20), then fixes up
// its pointers and hands it to the tracker (0x00896470) in state 4. States 2, 4
// and 5 are left alone. Open-BFME-2 has the same routine in AptLinker.cpp.
// The body at 0x00896710 calls it with the manager at 0x013377D4.

extern void (*TheBfmeFree)(void *, unsigned int);
extern void (__cdecl *g_bfmeSlot07VB)(void);

class Rva008A25C0Object
{
public:
	void rva008A12C0(void *, void *);
};

struct Rva008965B0Name
{
	const char *str() const { return (const char *)m_data + 8; }
	void *m_data;
};

class BfmeDropObjectA
{
public:
	~BfmeDropObjectA();
	void operator delete(void *p, unsigned int bytes) { TheBfmeFree(p, bytes); }
	bool isLinked() const { return m_kind == 4 || m_kind == 5; }

	int m_refCount;
	Rva008965B0Name m_name;
	int m_kind;
	void *m_argument;
	Rva008A25C0Object *m_object;
	void *m_buffer;
};

class BfmeRefHolder
{
public:
	BfmeRefHolder(BfmeDropObjectA *object) : m_obj(object)
	{
		if (object)
			++object->m_refCount;
	}
	BfmeRefHolder(const BfmeRefHolder &other) : m_obj(other.m_obj)
	{
		if (m_obj)
			++m_obj->m_refCount;
	}
	// Same destructor as the other two views of this handle: the release reads
	// the new count through the helper, so every unit emits the same
	// destructor COMDAT.
	~BfmeRefHolder()
	{
		if (m_obj && decrement((unsigned *)m_obj) == 0)
			delete m_obj;
	}
private:
	static unsigned decrement(unsigned *count) { return --*count; }
public:
	BfmeDropObjectA *operator->() const { return m_obj; }

	BfmeDropObjectA *m_obj;
};

// The dependency check takes the same handle under its own recorded name.
class Rva00895B20Ref
{
public:
	Rva00895B20Ref(const BfmeRefHolder &other) : value(other.m_obj)
	{
		if (value)
			++value->m_refCount;
	}
	Rva00895B20Ref(const Rva00895B20Ref &other);
	~Rva00895B20Ref();

	BfmeDropObjectA *value;
};

class Rva00895B20
{
public:
	bool method(Rva00895B20Ref file);
};

void __cdecl bfmeRva00896470(BfmeRefHolder file);
typedef void (__cdecl *Rva008965B0Callback)(const char *, BfmeRefHolder);

struct Rva00893030Node
{
	BfmeDropObjectA *m_object;
	Rva00893030Node *m_next;
};

class Rva00893030Manager
{
public:
	void Rva008965B0();
	Rva00893030Node *m_head;
};

void Rva00893030Manager::Rva008965B0()
{
	bool again;
	do
	{
		again = false;
		for (Rva00893030Node *node = m_head; node; node = node->m_next)
		{
			BfmeRefHolder file(node->m_object);
			BfmeDropObjectA *object = file.m_obj;
			for (;;)
			{
				// Never taken: MSVC drops the test, but reading state 4 here
				// makes it keep the constant in a register, as retail does.
				int kind = file->m_kind;
				if (kind == 4 && file->m_kind != 4)
					break;

				if (file->m_kind == 1)
				{
					file->m_kind = 2;
					((Rva008965B0Callback)g_bfmeSlot07VB)(object->m_name.str(), file);
				}
				else if (file->m_kind == 2)
					break;
				else if (file->m_kind == 3)
				{
					if (!((Rva00895B20 *)this)->method(file))
						break;
					file->m_kind = 4;
					again = true;
					void *buffer = object->m_buffer;
					((Rva008A25C0Object *)((char *)object->m_object + 8))->rva008A12C0(object->m_object, buffer);
					BfmeRefHolder linked(file);
					bfmeRva00896470(linked);
				}
				else if (file->isLinked())
					break;
			}
		}
	} while (again);
}
