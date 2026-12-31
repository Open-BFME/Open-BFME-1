// ??0Rva00899560Value@@QAE@H@Z
#include "Rva89A110DeletingDestructorThunk.h"
#include "../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeBump@Gen_008991B0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?release@Rva00899560Value@@UAEXXZ")() throw(...);
extern "C" void __identifier("??_GMemoryPoolObject@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Init@CComModule@@QAEJPAX0@Z")() throw(...);
extern "C" void __identifier("?Rva008918B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva008918C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva008918A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?body@Rva00891860Body@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva00891810Object@@QAEXXZ")() throw(...);
extern "C" void __identifier("?returnFalse@Rva00891890Object@@QAE_NHHH@Z")() throw(...);
extern "C" void __identifier("?value@Rva00891830False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891840Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891850Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891870False@@QBE_NXZ")() throw(...);

// Open-BFME7: Apt script value base constructor (118 B): stores the type in
// the low six bits, clears the transient bits, sets bit 15, and for types
// other than 10 and 28 marks the value pooled (bit 30) and hands it to the
// GC-root pool, whose addPooled clears the pooled bit when it is full.
// The failure path living inside the pool method is what places the
// success block after the failure block.
struct Rva00899560Value
{
	unsigned int m_flags;
	Rva00899560Value(int type);
	Rva00899560Value(int type, int unused);
	// The complete base cleanup at 00891800 restores VA 01135D68.
	~Rva00899560Value() {}
#include "Rva00899560ValueSlots.inl"
};
struct Rva00899560Pool {
	int m_capacity; int m_count; Rva00899560Value** m_items;
	bool add(Rva00899560Value* v) { if (m_count < m_capacity) { m_items[m_count] = v; m_count++; return true; } return false; }
	void addPooled(Rva00899560Value* v) { int& count = m_count; if (count >= m_capacity) { v->m_flags &= 0xBFFFFFFF; return; } m_items[count] = v; count++; }
};
// Retail RVA 0x00899598 reads VA 0x01337810, the verified pointer
// owned by Apt.cpp; keep its existing canonical declaration.
extern Rva00899560Pool* g_rva01337810GcRoots;
Rva00899560Value::Rva00899560Value(int type)
{
	unsigned int flags = (((m_flags & ~0x3f) | type) & 0xF000803F) | 0x8000;
	m_flags = flags;
	if (type != 0x1c && type != 0xa) {
		m_flags = flags | 0x40000000;
		g_rva01337810GcRoots->addPooled(this);
	} else {
		m_flags = flags & 0xBFFFFFFF;
	}
}

// ??0Rva00899560Value@@QAE@HH@Z
// 0x008928D0 (38 B, unreferenced): the two-argument form, ret 8 with the second
// argument never read. Same type packing, but the mask also clears the pooled
// bit (0xB000803F) and nothing is handed to the GC-root pool.
Rva00899560Value::Rva00899560Value(int type, int unused)
{
	m_flags = (((m_flags & ~0x3f) | type) & 0xB000803F) | 0x8000;
}

// The sized deleting destructors in SizedDeleteDestructors.cpp each
// call one complete destructor. Their 12-byte objects end destruction
// with the same base table store. The last word has no proven type.
class Rva00899670SizedDeleting : public Rva00899560Value
{
public:
	virtual ~Rva00899670SizedDeleting();

private:
	char m_pad[4];
};

Rva00899670SizedDeleting::~Rva00899670SizedDeleting()
{
}

class Rva008A11A0SizedDeleting : public Rva00899560Value
{
public:
	virtual ~Rva008A11A0SizedDeleting();

private:
	char m_pad[4];
};

Rva008A11A0SizedDeleting::~Rva008A11A0SizedDeleting()
{
}

class Rva008A4C90SizedDeleting : public Rva00899560Value
{
public:
	virtual ~Rva008A4C90SizedDeleting();

private:
	char m_pad[4];
};

Rva008A4C90SizedDeleting::~Rva008A4C90SizedDeleting()
{
}

class Rva008CB5C0SizedDeleting : public Rva00899560Value
{
public:
	virtual ~Rva008CB5C0SizedDeleting();

private:
	char m_pad[4];
};

Rva008CB5C0SizedDeleting::~Rva008CB5C0SizedDeleting()
{
}

class Rva008CB690SizedDeleting : public Rva00899560Value
{
public:
	virtual ~Rva008CB690SizedDeleting();

private:
	char m_pad[4];
};

Rva008CB690SizedDeleting::~Rva008CB690SizedDeleting()
{
}

// Both eight-byte values consist of the base subobject at offset zero.
// The separate bodies are the targets of the corresponding slot 13 calls.
void Rva89A110DeletingDestructorThunk::destroyBody()
{
	reinterpret_cast<Rva00899560Value *>(this)->Rva00899560Value::~Rva00899560Value();
}

void Rva0089A280::destroyBody()
{
	reinterpret_cast<Rva00899560Value *>(this)->Rva00899560Value::~Rva00899560Value();
}
