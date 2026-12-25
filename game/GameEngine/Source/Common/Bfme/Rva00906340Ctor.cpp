// cl: /DNDEBUG /MD /EHsc

typedef void (*Rva00906340CellFn)(void *);

void __stdcall rva00906340VecCtor(void *ptr, unsigned size, int count, Rva00906340CellFn ctor, Rva00906340CellFn dtor);
void rva00906340CellCtor(void *self);
void rva00906340CellDtor(void *self);

class Rva00906340
{
public:
	Rva00906340 *init();

	int m_tag;
	int m_zero;
	unsigned char m_cells[32];
	unsigned char m_pad[0x238];
	int m_260;
	int m_264;
	int m_268;
};

Rva00906340 *Rva00906340::init()
{
	m_tag = 0x0010441B;
	m_zero = 0;
	rva00906340VecCtor(m_cells, 4, 8, rva00906340CellCtor, rva00906340CellDtor);
	m_268 = 0;
	m_260 = 0;
	m_264 = 0;
	return this;
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?rva00906340VecCtor@@YGXPAXIHP6AX0@Z1@Z=??_L@YGXPAXIHP6EX0@Z1@Z")
#pragma comment(linker, "/alternatename:?rva00906340CellCtor@@YAXPAX@Z=??0BfmeHandleCX@@QAE@XZ")
#pragma comment(linker, "/alternatename:?rva00906340CellDtor@@YAXPAX@Z=??1BfmeHandleCX@@QAE@XZ")
