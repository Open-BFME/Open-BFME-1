// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /GX /D_STLP_USE_STATIC_LIB
// stlport
//
// Retail 0x009A2030 (125 B): fuzzy twin (tools/fuzzy_twin_scan.py) of the
// Rva003691A0OwnedRecord destructor in Rva0036B6B0OwnedPointerCleanup.cpp.
// Same 8-byte-pair vector at +0 freed through the inline __node_alloc shape,
// but where the twin releases a trailing StringBase member, this body calls
// releaseContents (0x009A1F90, thiscall, no arguments) from the destructor
// body first. Identity unproven; address-derived names.

#include <vector>

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// Counts as a use of the value for the register allocator and emits no code.
#define KEEP_USE(v) { if (v) _ReadWriteBarrier(); else _ReadWriteBarrier(); }

// The second word owns a polymorphic object: releaseContents deletes it
// through its virtual destructor (vtable slot 0, flag 1).
class Rva009A2030Owned
{
public:
	virtual ~Rva009A2030Owned();
};

struct Rva009A2030Pair
{
	Rva009A2030Pair(void *first, Rva009A2030Owned *second) : m_first(first), m_second(second) {}
	Rva009A2030Pair &operator=(const Rva009A2030Pair &that)
	{
		m_first = that.m_first;
		m_second = that.m_second;
		return *this;
	}

	void *m_first;
	Rva009A2030Owned *m_second;
};

class Rva009A2030OwnedRecord
{
public:
	~Rva009A2030OwnedRecord();

private:
	void releaseContents();	// 0x009A1F90

	std::vector<Rva009A2030Pair> m_pairs;
	int m_count;				// +0x0C
};

Rva009A2030OwnedRecord::~Rva009A2030OwnedRecord()
{
	releaseContents();
}

// Retail 0x009A1F90 (93 B, plain ret): deletes the owned object of each pair
// from the back, then clears the vector and resets the count.
void Rva009A2030OwnedRecord::releaseContents()
{
	// The uses of this and of the empty pair settle which registers they get.
	KEEP_USE((int)this > 5);
	KEEP_USE((int)this > 5);
	Rva009A2030Pair *it = m_pairs.end();
	if (it != m_pairs.begin())
	{
		Rva009A2030Pair zero(0, 0);
		Rva009A2030Pair empty(zero);
		do
		{
			delete it[-1].m_second;
			Rva009A2030Pair value(0, 0);
			value = empty;
			it[-1] = value;
			KEEP_USE(empty.m_first);
			KEEP_USE(empty.m_first);
			KEEP_USE(empty.m_second);
			KEEP_USE(empty.m_second);
			--it;
		} while (it != m_pairs.begin());
	}
	m_pairs.clear();
	m_count = 0;
}

// Byte dumps still call this body by its retired dump name.
#pragma comment(linker, "/alternatename:?d_009a1f90@@YAXXZ=?releaseContents@Rva009A2030OwnedRecord@@AAEXXZ")
