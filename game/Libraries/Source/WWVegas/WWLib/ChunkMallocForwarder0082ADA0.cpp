// cl: /O2 /DNDEBUG /MD
// Retail 0x0082ADA0 is a 5-byte jump to operator new. Only the two copies of
// STLport's __node_alloc::_S_chunk_alloc (0x0082B3A0 and 0x0082B550) call it, so
// it is the library's chunk allocator; which STLport helper it is, the bytes do
// not say. The name is the one symbols.csv pins for BfmeConv1149.cpp.
void *__cdecl operator new( unsigned int size );

extern "C" void *__cdecl bfmeMalloc1149( unsigned int size )
{
	return ::operator new( size );
}
