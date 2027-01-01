// cl: /EHsc

struct BfmeStringData3AF0
{
	unsigned short m_refCount;
};

struct BfmeStringPool3AF0
{
	void *m_unused;
	void (__cdecl *free)(void *storage);
};

extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;

class BfmeString3AF0
{
public:
	~BfmeString3AF0()
	{
		BfmeStringData3AF0 *data = m_data;
		--data->m_refCount;
		if (data->m_refCount == 0)
			g_rva01337A30AllocPair->free(data);
	}

	BfmeStringData3AF0 *m_data;
};

class Rva00893030Manager;
class BfmeNode95200;
class Gen_00895200
{
public:
	void remove(void *key);

private:
	BfmeNode95200 *m_head;
};

extern Rva00893030Manager *g_rva00893030Manager;

class Rva008A25C0Object
{
public:
	void run(void *value);
};

extern void (__cdecl *g_bfmeSlot08VB)(void);

class BfmeDropObjectA
{
public:
	~BfmeDropObjectA();

private:
	int m_refCount;
	BfmeString3AF0 m_string;
	int m_kind;
	void *m_argument;
	Rva008A25C0Object *m_object;
	void *m_buffer;
};

BfmeDropObjectA::~BfmeDropObjectA()
{
	// The manager starts with the list traversed by remove at 0x00895200.
	reinterpret_cast<Gen_00895200 *>(g_rva00893030Manager)->remove(this);

	if (m_kind == 3 || m_kind == 4 || m_kind == 5)
	{
		((Rva008A25C0Object *)((char *)m_object + 8))->run(m_argument);
		((void (__cdecl *)(void *))g_bfmeSlot08VB)(m_buffer);
	}
}
