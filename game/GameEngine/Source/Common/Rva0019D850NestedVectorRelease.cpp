// cl: /EHsc /MD /D_STLP_USE_STATIC_LIB
// stlport

#include <vector>

// The retail body is the STLport destructor for an outer vector whose element
// is itself a three-pointer vector.  The innermost payload is only constrained
// by the twelve-byte stride visible in the nested vector's deallocation math.
struct Rva0019D850Value
{
	int m_words[3];
};

template class _STL::vector< _STL::vector< Rva0019D850Value > >;

// Callers name this body from outside this file differently. A member wrapper would
// call the body and return, so the jump is written on the symbol itself.
extern "C" void __cdecl __identifier( "??1?$vector@V?$vector@URva0019D850Value@@V?$allocator@URva0019D850Value@@@_STL@@@_STL@@V?$allocator@V?$vector@URva0019D850Value@@V?$allocator@URva0019D850Value@@@_STL@@@_STL@@@2@@_STL@@QAE@XZ" )();
// ??1?$vector@V?$vector@UVectorPoint0019E880@@V?$allocator@UVectorPoint0019E880@@@_STL@@@_STL@@V?$allocator@V?$vector@UVectorPoint0019E880@@V?$allocator@UVectorPoint0019E880@@@_STL@@@_STL@@@2@@_STL@@QAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1?$vector@V?$vector@UVectorPoint0019E880@@V?$allocator@UVectorPoint0019E880@@@_STL@@@_STL@@V?$allocator@V?$vector@UVectorPoint0019E880@@V?$allocator@UVectorPoint0019E880@@@_STL@@@_STL@@@2@@_STL@@QAE@XZ" )()
{
	__identifier( "??1?$vector@V?$vector@URva0019D850Value@@V?$allocator@URva0019D850Value@@@_STL@@@_STL@@V?$allocator@V?$vector@URva0019D850Value@@V?$allocator@URva0019D850Value@@@_STL@@@_STL@@@2@@_STL@@QAE@XZ" )();
}
