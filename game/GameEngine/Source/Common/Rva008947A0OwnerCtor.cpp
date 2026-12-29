// ??0Rva008947A0Owner@@QAE@XZ
// Constructor: a destructible head member zeroed to 0 two further zeroed
// ints a self-pointer to the trailing array and a two-element array member
// built through the EH vector constructor iterator.
// Identity unrecovered; named from the address.

// The two-element member array's element. Retail records the constructor at
// 0x00C92B80 under this name; the destructor is the 0x004463AD body that the
// out-of-line copies in BfmeElemDeleteBW.cpp and
// Rva00893E00ContainerDestructor.cpp also refer to.
class Rva008947A0Elem
{
public:
	Rva008947A0Elem(void);
	~Rva008947A0Elem();

	int m_data;
};

class Rva008947A0HeadBodyView {};
extern "C" void __identifier( "?bfmeClearVOH@BfmeListVOH@@QAEXXZ" )() throw( ... );

class Rva008947A0Head
{
public:
	Rva008947A0Head(void)
	{
		m_a = 0;
	}
	// The matched body this destructor reaches, still filed under another name.
	__forceinline ~Rva008947A0Head()
	{
		union { void ( *symbol )(); void ( Rva008947A0HeadBodyView::*member )(); } call;
		call.symbol = &__identifier( "?bfmeClearVOH@BfmeListVOH@@QAEXXZ" );
		( ( ( Rva008947A0HeadBodyView * )( void * )this )->*call.member )();
	}

	int m_a;
};

class Rva008947A0Owner
{
public:
	Rva008947A0Owner(void);

	Rva008947A0Head m_head;
	int m_b;
	int m_c;
	Rva008947A0Elem *m_items;
	Rva008947A0Elem m_array[2];
};

Rva008947A0Owner::Rva008947A0Owner(void)
	: m_b(0), m_c(0), m_items(m_array)
{
}
