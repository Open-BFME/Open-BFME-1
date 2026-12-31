#ifndef BFME_TRACKER4310_H
#define BFME_TRACKER4310_H

struct Rva00896710Node;
extern void (__cdecl *TheBfmeFree)(void *, unsigned int);

struct BfmeStringData3AF0;
// The loaded movie; its matched destructor is at 0x00895260.
class BfmeDropObjectA
{
public:
	~BfmeDropObjectA(void);
	static void operator delete(void *p, unsigned int bytes) { TheBfmeFree(p, bytes); }
	int increment(void) { return ++m_refCount; }
	int decrement(void) { return --m_refCount; }

	int m_refCount;
	BfmeStringData3AF0 *m_name; // +0x04
	int m_kind;
	void *m_argument;
	void *m_object;
	void *m_buffer;
};

// Rva00894D80Accessor::increment / Rva00894D90Accessor::decrement (0x00894D80 /
// 0x00894D90, their own TUs) are expanded through inline helpers so the swap
// emits no second COMDAT copy of either.
static __forceinline unsigned int incrementOf(unsigned int *value)
{
	return ++*value;
}

static __forceinline unsigned int decrementOf(unsigned int *value)
{
	return --*value;
}

// Match retail BfmeElemCU dtor from Rva00893030ManagerCopyOut.cpp (3e30e419f464).
class Rva00894D90Accessor
{
public:
	static unsigned int decrement(unsigned int *value);
};
void bfmeDropA(void *value);

class Rva008947A0Elem;

class BfmeElemCU
{
public:
	// Array storage uses the recorded constructor and destructor callbacks.
	typedef Rva008947A0Elem ArrayElement;

	BfmeElemCU();
	BfmeElemCU(BfmeDropObjectA *value) : m_ptr(value)
	{
		if (m_ptr)
			incrementOf((unsigned int *)m_ptr);
	}
	~BfmeElemCU()
	{
		if (m_ptr && Rva00894D90Accessor::decrement((unsigned int *)m_ptr) == 0)
			bfmeDropA(m_ptr);
	}
	BfmeElemCU &operator=(const BfmeElemCU &other)
	{
		if (this != &other)
		{
			if (m_ptr && decrementOf((unsigned int *)m_ptr) == 0)
				delete m_ptr;
			m_ptr = other.m_ptr;
			if (m_ptr)
				incrementOf((unsigned int *)m_ptr);
		}
		return *this;
	}
	BfmeDropObjectA *m_ptr;
};

class Rva008947A0Elem
{
public:
	Rva008947A0Elem();
	~Rva008947A0Elem();

	BfmeElemCU &operator=(const BfmeElemCU &other)
	{
		return m_handle.operator=(other);
	}

	BfmeElemCU m_handle;
};

struct Rva00896710Range
{
	Rva00896710Range(BfmeDropObjectA **first, BfmeDropObjectA **last) : m_first(first), m_last(last) {}
	BfmeDropObjectA **begin(void) const { return m_first; }
	BfmeDropObjectA **end(void) const { return m_last; }

	BfmeDropObjectA **m_first;
	BfmeDropObjectA **m_last;
};

// Two four-byte handles are stored inline. The data pointer can also
// refer to an allocation released by the destructor at 00893E00.
class BfmeDropObjectAVector
{
public:
	BfmeDropObjectAVector()
		: m_count(0), m_capacity(0), m_data((BfmeDropObjectA **)m_inline) {}
	~BfmeDropObjectAVector();
	void swap(BfmeDropObjectAVector &other);
	int size() const { return m_count; }
	BfmeDropObjectA **begin() { return range().begin(); }
	BfmeDropObjectA **end() { return range().end(); }

private:
	Rva00896710Range range() { return Rva00896710Range(m_data, m_data + m_count); }

	int m_count;
	int m_capacity;
	BfmeDropObjectA **m_data;
	Rva008947A0Elem m_inline[2];
};

class BfmeListVOH
{
public:
	BfmeListVOH() : m_chain(0) {}
	__forceinline ~BfmeListVOH() { bfmeClearVOH(); }
	void bfmeClearVOH();
	Rva00896710Node *m_chain;
};

// The constructor at 008947A0 initializes the list and the pending
// handles. Both its cleanup and 00894A10 clear the list at offset zero.
class BfmeTracker4310
{
public:
	~BfmeTracker4310();
	void rva00896710();
	static void operator delete(void *p, unsigned int size) { TheBfmeFree(p, size); }

private:
	BfmeListVOH m_head;
	BfmeDropObjectAVector m_pending;
};

#endif
