// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /GX

// Retail's call lands on the incremental-link ILT 0x000466FF, rowed as ?j_000466ff@@YAXXZ
// and jumping to the matched body this TU only declares. symbols.csv pins the
// name below at that ILT, but a pin is an address, not a definition, so bind the
// name the call emits to the rowed thunk (call-site codegen unchanged).

struct Rva00364980HeapElement
{
	Rva00364980HeapElement( const Rva00364980HeapElement &other );
	~Rva00364980HeapElement();
	Rva00364980HeapElement &operator=(
		const Rva00364980HeapElement &other );
	float priority() const
	{
		return m_priority;
	}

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
		return left.priority() > right.priority();
	}

	void *m_state;
};

struct Rva003653E0RandomAccessIteratorTag
{
};

extern "C" void __identifier("??$__copy_backward@PAURva00364980HeapElement@@PAU1@H@_STL@@YAPAURva00364980HeapElement@@PAU1@00ABUrandom_access_iterator_tag@0@PAH@Z")() throw(...);
static __forceinline Rva00364980HeapElement * rva003624E0CopyBackward(Rva00364980HeapElement *first, Rva00364980HeapElement *last, Rva00364980HeapElement *result, const Rva003653E0RandomAccessIteratorTag &a4, int *a5)
{
    typedef Rva00364980HeapElement * (__cdecl *Function)(Rva00364980HeapElement *, Rva00364980HeapElement *, Rva00364980HeapElement *, const Rva003653E0RandomAccessIteratorTag &, int *);
    return reinterpret_cast<Function>(&__identifier("??$__copy_backward@PAURva00364980HeapElement@@PAU1@H@_STL@@YAPAURva00364980HeapElement@@PAU1@00ABUrandom_access_iterator_tag@0@PAH@Z"))(first, last, result, a4, a5);
}

void rva00362360UnguardedLinearInsert( Rva00364980HeapElement *last,
	Rva00364980HeapElement value, Rva00364980HeapCompare compare );

void rva003653E0LinearInsert( Rva00364980HeapElement *first,
	Rva00364980HeapElement *last, Rva00364980HeapElement value,
	Rva00364980HeapCompare compare )
{
	if( compare( value, *first ) )
	{
		Rva003653E0RandomAccessIteratorTag iteratorTag;
		rva003624E0CopyBackward( first, last, last + 1,
			iteratorTag, 0 );
		*first = value;
	}
	else
	{
		rva00362360UnguardedLinearInsert( last, value, compare );
	}
}
