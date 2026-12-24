// ?aptExportString@@YAXPBDPAD@Z
// cl: /O2 /DNDEBUG /MD /EHsc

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

struct BfmeStringPool3AF0;
extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;

class BfmeStrVKI
{
public:
	BfmeStrVKI(const char *text) { bfmeSetVKI(text); }
	void __declspec(nothrow) bfmeSetVKI(const char *text);
	~BfmeStrVKI()
	{
		BfmeHdrVKI *data = m_data;
		if (--data->m_refCount == 0)
			(*(BfmeStringPoolVKI **)&g_rva01337A30AllocPair)->free(data);
	}

	BfmeHdrVKI *m_data;
};

class Rva00899770
{
public:
	void exportString(char *out);
};

// Defining spelling: the global is a struct-typed object (?Rva008AE770TheStack@@3U...).
struct Rva008AE770Stack
{
	Rva00899770 *createString(void *, int, BfmeStrVKI *, int, int, int);
};

extern Rva008AE770Stack Rva008AE770TheStack;
class BfmeNestedBE;
extern BfmeNestedBE *Rva008930C0AptLookup(int value);

void aptExportString(const char *name, char *out)
{
	BfmeStrVKI value(name);
	Rva00899770 *result = Rva008AE770TheStack.createString(
		Rva008930C0AptLookup(0), 0, &value, 1, 1, 0);
	result->exportString(out);
}
