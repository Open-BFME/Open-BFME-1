// cl: /Od
// A block asked for through one of two paths according to how big it is, built
// without optimisation. Both callees are pinned by address; nothing here names
// them.

// The large path calls ILT 0x00037C54 -> 0x00060800, _STL::__stl_new, a 5-byte
// jump to 0x00881F30 (global operator new, mem_ops.cpp).
namespace _STL { void *__stl_new(unsigned int bytes); }
typedef void *(*BfmeBigAllocPRFn)(unsigned int bytes);

void *bfmeSmallAllocPR(unsigned int bytes);

void *bfmeAllocPR(unsigned int bytes)
{
	void *got;

	if (bytes > 0x80)
		got = _STL::__stl_new(bytes);
	else
		got = bfmeSmallAllocPR(bytes);

	return got;
}
