// Retail RVA 0x00126460 constructs a three-field STLport base object.
// The allocator proxy callee identifies the Relationship node family.

// Retail calls the proxy constructor through ILT 0x0000C4DC, which jumps to the
// body 0x00124F60 that Player.cpp emits as an _STLP_alloc_proxy instantiation.
#pragma comment(linker, "/alternatename:??0Rva00124F60AllocatorProxy@@QAE@PBXI@Z=?j_0000c4dc@@YAXXZ")

class Rva00124F60AllocatorProxy
{
public:
	Rva00124F60AllocatorProxy(const void *allocator, unsigned int value);

	void *m_value;
};

class Rva00126460
{
public:
	Rva00126460(const void *allocator);

private:
	void *m_start;
	void *m_finish;
	Rva00124F60AllocatorProxy m_storage;
};

Rva00126460::Rva00126460(const void *allocator)
	: m_start(0), m_finish(0), m_storage(allocator, 0)
{
}
