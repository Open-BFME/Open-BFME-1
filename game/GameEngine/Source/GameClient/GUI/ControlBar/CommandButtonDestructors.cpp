// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// Open-BFME7: CommandButton::~CommandButton at 0x0049C020 (556 B), an
// Overridable-derived record with 26 destructible members (EH states 0..0x19): AsciiStrings, two
// 12-byte member types destroyed through their ILT thunks (0x000351D4, the
// vector<Gen0049B890> destructor, for the twelve consecutive entries at
// +0xa8..+0x134; 0x00026AB2, the PlayerUpgradeSpecialPowerModuleData
// destructor, for the four others), two STLport vectors of 4-byte elements (inline deallocation:
// operator delete above 0x80 bytes, the node allocator below), and finally
// the base destructor that deletes the owned object at +4.
extern void __cdecl operator delete(void *);

#include "ascii_string.h"

class Rva0049B890Elem
{
public:
	~Rva0049B890Elem();
private:
	char m_body[12];
};

class Rva000658A0Elem
{
public:
	~Rva000658A0Elem();
private:
	char m_body[12];
};

namespace _STL
{
// The node allocator's pool entry points are private STLport members
// (_STL::__node_alloc<true, 0>::_M_allocate at 0x0082E540, _M_deallocate at
// 0x0082E5F0); these TU-local helpers reach them under their real names.
template <bool __threads, int __inst> class __node_alloc;
static void nodePoolDeallocate(void *block, unsigned int bytes);
template <bool __threads, int __inst>
class __node_alloc
{
	friend void nodePoolDeallocate(void *, unsigned int);
	static void *__cdecl _M_allocate(unsigned int __n);
	static void __cdecl _M_deallocate(void *__p, unsigned int __n);
};
static inline void nodePoolDeallocate(void *block, unsigned int bytes) { __node_alloc<true, 0>::_M_deallocate(block, bytes); }
}

template <class T>
class Rva0049C020Vector
{
public:
	~Rva0049C020Vector()
	{
		if (m_start != 0)
		{
			unsigned int bytes = (unsigned int)(m_end_of_storage - m_start) * sizeof(T);
			if (bytes > 0x80)
				::operator delete(m_start);
			else
				_STL::nodePoolDeallocate(m_start, bytes);
		}
	}
	T *m_start;
	T *m_finish;
	T *m_end_of_storage;
};

class Rva0049C020Owned
{
public:
	virtual ~Rva0049C020Owned();
};

class BfmeBaseVUH
{
public:
	virtual ~BfmeBaseVUH()
	{
		if (m_owned != 0)
			delete m_owned;
		m_owned = 0;
	}
	Rva0049C020Owned *m_owned;
};

class CommandButton : public BfmeBaseVUH
{
protected:
	virtual ~CommandButton();
private:
	int m_08;
	AsciiString m_str0c;
	char m_gap10[0x18];
	Rva000658A0Elem m_b28;
	char m_gap34[8];
	AsciiString m_cursorName;
	AsciiString m_invalidCursorName;
	Rva000658A0Elem m_textLabel;
	Rva000658A0Elem m_descriptionLabel;
	AsciiString m_purchasedLabel;
	AsciiString m_conflictingLabel;
	AsciiString m_str64;
	AsciiString m_str68;
	char m_gap6c[0x18];
	Rva0049C020Vector<int> m_science;
	int m_commandButtonBorder;
	Rva000658A0Elem m_buttonImageName;
	char m_gapa0[8];
	Rva0049B890Elem m_unitSpecificSound;
	Rva0049B890Elem m_a1;
	Rva0049B890Elem m_a2;
	Rva0049B890Elem m_a3;
	Rva0049B890Elem m_a4;
	Rva0049B890Elem m_a5;
	Rva0049B890Elem m_a6;
	Rva0049B890Elem m_a7;
	Rva0049B890Elem m_a8;
	Rva0049B890Elem m_a9;
	Rva0049B890Elem m_a10;
	Rva0049B890Elem m_a11;
	Rva0049C020Vector<int> m_vec138;
	char m_gap144[0x40];
	AsciiString m_str184;
};

CommandButton::~CommandButton()
{
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:??1Rva000658A0Elem@@QAE@XZ=??1?$vector@VAsciiString@@V?$allocator@VAsciiString@@@_STL@@@_STL@@QAE@XZ")
#pragma comment(linker, "/alternatename:??1Rva0049B890Elem@@QAE@XZ=??1?$vector@UGen0049B890@@V?$allocator@UGen0049B890@@@_STL@@@_STL@@QAE@XZ")
