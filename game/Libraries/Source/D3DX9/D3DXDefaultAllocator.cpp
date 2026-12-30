// cl: /O1 /MD /Iinputs/toolchains/vs2003/native/Vc7/PlatformSDK/Include
// D3DX9, DirectX 9.0 SDK Update (Summer 2003), obj\i386\default_allocator.obj.
// The SDK's deflate and inflate callbacks use the process heap and ignore
// the stream's opaque argument.
#include <windows.h>

extern "C" void* __stdcall d3dx_zcalloc(void* /*opaque*/, unsigned int items, unsigned int size)
{
    return HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, items * size);
}

extern "C" void __stdcall d3dx_zcfree(void* /*opaque*/, void* block)
{
    HeapFree(GetProcessHeap(), 0, block);
}
