// cl: /O2 /Ob2 /DNDEBUG /MD /EHsc

// Open-BFME5: the two-pointer swap helper reached through ILT 0x0003A76F,
// retail body 0x002EA1A0, 162 bytes.  The twenty-byte record is copied to a
// temporary, assigned in both directions, then destroyed.  Its string and
// vector-tail assignments remain out of line at the already identified
// StringBase and BfmeSortElem20Tail setter bodies.

template <typename T>
class StringBase
{
public:
	StringBase<T> &operator=(const StringBase<T> &other)
	{
		set(other);
		return *this;
	}
	~StringBase()
	{
		releaseBuffer();
	}

	void set(const StringBase<T> &other);

private:
	StringBase(const StringBase<T> &other);
	void releaseBuffer();
	void *m_data;
};

extern "C" void __identifier("??4?$vector@UGen_t_002e13b0_p12cd@@V?$allocator@UGen_t_002e13b0_p12cd@@@_STL@@@_STL@@QAEAAV01@ABV01@@Z")() throw(...);
class BfmeSortElem20Tail
{
public:
	BfmeSortElem20Tail(const BfmeSortElem20Tail &other);
	~BfmeSortElem20Tail();
	BfmeSortElem20Tail &operator=(const BfmeSortElem20Tail &other)
	{
		set(other);
		return *this;
	}

	__forceinline void set(const BfmeSortElem20Tail &other)
	{
		union { void (*symbol)(); void (BfmeSortElem20Tail::*member)(const BfmeSortElem20Tail &); } call;
		call.symbol = &__identifier("??4?$vector@UGen_t_002e13b0_p12cd@@V?$allocator@UGen_t_002e13b0_p12cd@@@_STL@@@_STL@@QAEAAV01@ABV01@@Z");
		(this->*call.member)(other);
	}

private:
	int m_bfmeBody[3];
};
// Nothing defines this name; its pin is the five-byte ILT ?j_00033640@@YAXXZ
// (game/gen_small/thunks_024.cpp, matched gen-thunk, target 0x006e13b0), so bind it there.

struct S4SortElem20
{
	StringBase<char> m_bfmeName;
	char m_bfmeFlag;
	BfmeSortElem20Tail m_bfmeTail;

	S4SortElem20(const S4SortElem20 &other);
	S4SortElem20 &operator=(const S4SortElem20 &other)
	{
		m_bfmeName = other.m_bfmeName;
		m_bfmeFlag = other.m_bfmeFlag;
		m_bfmeTail = other.m_bfmeTail;
		return *this;
	}
};

__forceinline void bfmeCopySortElem20Tail(
	const BfmeSortElem20Tail *source, BfmeSortElem20Tail *destination)
{
	destination->set(*source);
}

void bfmeIterSwapS4SortElem20(S4SortElem20 *left, S4SortElem20 *right)
{
	S4SortElem20 temporary = *left;
	left->m_bfmeName = right->m_bfmeName;
	BfmeSortElem20Tail *rightTail = &right->m_bfmeTail;
	left->m_bfmeFlag = right->m_bfmeFlag;
	bfmeCopySortElem20Tail(rightTail, &left->m_bfmeTail);
	right->m_bfmeName = temporary.m_bfmeName;
	right->m_bfmeFlag = temporary.m_bfmeFlag;
	rightTail->operator=(temporary.m_bfmeTail);
}
