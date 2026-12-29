// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /GX

// Retail's call lands on the incremental-link ILT 0x0002DE8E, rowed as ?j_0002de8e@@YAXXZ
// and jumping to the matched body this TU only declares. symbols.csv pins the
// name below at that ILT, but a pin is an address, not a definition, so bind the
// name the call emits to the rowed thunk (call-site codegen unchanged).
#pragma comment(linker, "/alternatename:?rva00362400PushHeap@@YAXPAURva00364980HeapElement@@HHU1@URva00364980HeapCompare@@@Z=?j_0002de8e@@YAXXZ")

struct Rva00364980HeapElement
{
	Rva00364980HeapElement( const Rva00364980HeapElement &other );
	~Rva00364980HeapElement();
	Rva00364980HeapElement &operator=(
		const Rva00364980HeapElement &other );

	char m_prefix[ 8 ];
	float m_priority;
	char m_suffix[ 0xB4 - 12 ];
};
// Nothing defines this name; its pin is the five-byte ILT ?j_0001fe6f@@YAXXZ
// (game/gen_small/thunks_015.cpp, matched gen-thunk, target 0x00762f30), so bind it there.
#pragma comment(linker, "/alternatename:??0Rva00364980HeapElement@@QAE@ABU0@@Z=??0BfmeOwnVUM@@QAE@ABV0@@Z")
// Nothing defines this name either; its pin is the five-byte ILT ?j_000470f0@@YAXXZ
// (game/gen_small/thunks_034.cpp, matched gen-thunk, target 0x00761b30).
#pragma comment(linker, "/alternatename:??4Rva00364980HeapElement@@QAEAAU0@ABU0@@Z=?copyFrom@LivingWorldArmy@@QAEXABV1@@Z")

struct Rva00364980HeapCompare
{
	bool operator()( const Rva00364980HeapElement &left,
		const Rva00364980HeapElement &right ) const
	{
		return left.m_priority < right.m_priority;
	}

	void *m_state;
};

void rva00362400PushHeap( Rva00364980HeapElement *first,
	int holeIndex, int topIndex, Rva00364980HeapElement value,
	Rva00364980HeapCompare compare );

void rva00363C80AdjustHeap( Rva00364980HeapElement *first,
	int holeIndex, int length, Rva00364980HeapElement value,
	Rva00364980HeapCompare compare )
{
	int topIndex = holeIndex;
	int secondChild = 2 * holeIndex + 2;
	while( secondChild < length )
	{
		if( compare( first[ secondChild - 1 ], first[ secondChild ] ) )
			--secondChild;

		first[ holeIndex ] = first[ secondChild ];
		holeIndex = secondChild;
		secondChild = 2 * ( secondChild + 1 );
	}

	if( secondChild == length )
	{
		first[ holeIndex ] = first[ secondChild - 1 ];
		holeIndex = secondChild - 1;
	}

	rva00362400PushHeap( first, holeIndex, topIndex, value, compare );
}
