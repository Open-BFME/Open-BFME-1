// cl: /DNDEBUG /MD /EHsc /d1Binl

// The eight cells use the BfmeHandleCX constructor and destructor ILTs
// 0x000110D6 and 0x00030652. Their addresses are passed to the VC7.1
// array constructor iterator at 0x009F6EE4, not called directly here.
typedef void (__thiscall *Rva00906340CellFn)(void *);
extern "C" void __thiscall __identifier("??0BfmeHandleCX@@QAE@XZ")(void *);
extern "C" void __thiscall __identifier("??1BfmeHandleCX@@QAE@XZ")(void *);
void __stdcall __ehvec_ctor(void *, unsigned, int, Rva00906340CellFn, Rva00906340CellFn);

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
	__ehvec_ctor(m_cells, 4, 8, __identifier("??0BfmeHandleCX@@QAE@XZ"),
		__identifier("??1BfmeHandleCX@@QAE@XZ"));
	m_268 = 0;
	m_260 = 0;
	m_264 = 0;
	return this;
}

// The mesh renderer and the slow death module data still use these three names
// for the same retail callees.
#pragma comment(linker, "/alternatename:?rva00906340VecCtor@@YGXPAXIHP6AX0@Z1@Z=??_L@YGXPAXIHP6EX0@Z1@Z")
#pragma comment(linker, "/alternatename:?rva00906340CellCtor@@YAXPAX@Z=??0BfmeHandleCX@@QAE@XZ")
#pragma comment(linker, "/alternatename:?rva00906340CellDtor@@YAXPAX@Z=??1BfmeHandleCX@@QAE@XZ")
