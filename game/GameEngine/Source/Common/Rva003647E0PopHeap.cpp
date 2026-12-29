// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /GX

struct Rva00364980HeapElement
{
	Rva00364980HeapElement( const Rva00364980HeapElement &other );
	~Rva00364980HeapElement();
	Rva00364980HeapElement &operator=(
		const Rva00364980HeapElement &other );

	char m_bytes[ 0xB4 ];
};
// Nothing defines this name; its pin is the five-byte ILT ?j_0001fe6f@@YAXXZ
// (game/gen_small/thunks_015.cpp, matched gen-thunk, target 0x00762f30), so bind it there.
#pragma comment(linker, "/alternatename:??0Rva00364980HeapElement@@QAE@ABU0@@Z=??0BfmeOwnVUM@@QAE@ABV0@@Z")
// Nothing defines this name either; its pin is the five-byte ILT ?j_000470f0@@YAXXZ
// (game/gen_small/thunks_034.cpp, matched gen-thunk, target 0x00761b30).
#pragma comment(linker, "/alternatename:??4Rva00364980HeapElement@@QAEAAU0@ABU0@@Z=?copyFrom@LivingWorldArmy@@QAEXABV1@@Z")

struct Rva00364980HeapCompare
{
	void *m_state;
};

void rva00363C80AdjustHeap( Rva00364980HeapElement *first,
	int holeIndex, int length, Rva00364980HeapElement value,
	Rva00364980HeapCompare compare );

void rva003647E0PopHeap( Rva00364980HeapElement *first,
	Rva00364980HeapElement *last, Rva00364980HeapElement *result,
	Rva00364980HeapElement value, Rva00364980HeapCompare compare, int * )
{
	*result = *first;
	rva00363C80AdjustHeap( first, 0, last - first, value, compare );
}
