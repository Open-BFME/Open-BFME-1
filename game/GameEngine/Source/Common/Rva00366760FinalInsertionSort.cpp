// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /GX

struct Rva00364980HeapElement
{
	char m_bytes[ 0xB4 ];
};

struct Rva00364980HeapCompare
{
	void *m_state;
};

extern "C" void __identifier("?rva00366320InsertionSort@@YAXPAURva00364980HeapElement@@0URva00364980HeapCompare@@@Z")() throw(...);
extern "C" void __identifier("?rva00363B80UnguardedInsertionSortAux@@YAXPAURva00364980HeapElement@@00URva00364980HeapCompare@@@Z")() throw(...);

void rva00366760FinalInsertionSort( Rva00364980HeapElement *first,
	Rva00364980HeapElement *last, Rva00364980HeapCompare compare )
{
	if( last - first > 16 )
	{
		Rva00364980HeapElement *middle = first + 16;
		reinterpret_cast<void (*)( Rva00364980HeapElement *,
			Rva00364980HeapElement *, Rva00364980HeapCompare )>(
				&__identifier("?rva00366320InsertionSort@@YAXPAURva00364980HeapElement@@0URva00364980HeapCompare@@@Z"))( first, middle, compare );
		reinterpret_cast<void (*)( Rva00364980HeapElement *,
			Rva00364980HeapElement *, Rva00364980HeapElement *,
			Rva00364980HeapCompare )>( &__identifier("?rva00363B80UnguardedInsertionSortAux@@YAXPAURva00364980HeapElement@@00URva00364980HeapCompare@@@Z") )(
				middle, last, 0, compare );
	}
	else
	{
		reinterpret_cast<void (*)( Rva00364980HeapElement *,
			Rva00364980HeapElement *, Rva00364980HeapCompare )>(
				&__identifier("?rva00366320InsertionSort@@YAXPAURva00364980HeapElement@@0URva00364980HeapCompare@@@Z"))( first, last, compare );
	}
}
