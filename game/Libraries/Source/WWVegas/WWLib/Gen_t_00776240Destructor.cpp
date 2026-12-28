// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// stlport

#include <list>
#include <vector>
extern "C" void __identifier("??1?$vector@VAsciiString@@V?$allocator@VAsciiString@@@_STL@@@_STL@@QAE@XZ")() throw(...);
extern "C" void __identifier("?release@Rva0076A7C0@@QAEXXZ")() throw(...);
extern "C" void __identifier("??1?$_Rb_tree@W4NameKeyType@@U?$pair@$$CBW4NameKeyType@@UPristineBoneInfo@@@_STL@@U?$_Select1st@U?$pair@$$CBW4NameKeyType@@UPristineBoneInfo@@@_STL@@@3@U?$less@W4NameKeyType@@@3@V?$allocator@U?$pair@$$CBW4NameKeyType@@UPristineBoneInfo@@@_STL@@@3@@_STL@@QAE@XZ")() throw(...);
extern "C" void __identifier("??1?$vector@URva0013C2D0Record@@V?$allocator@URva0013C2D0Record@@@_STL@@@_STL@@QAE@XZ")() throw(...);
extern "C" void __identifier("??1?$vector@URva00770270Elem@@V?$allocator@URva00770270Elem@@@_STL@@@_STL@@QAE@XZ")() throw(...);
extern "C" void __identifier("?invoke@Rva0013B8E0@@QAEXXZ")() throw(...);

class BFMERetailAsciiString
{
public:
	~BFMERetailAsciiString()
	{
		releaseBuffer();
	}

	private:
	void releaseBuffer();
	void *m_data;
};

struct Gen00776240Field2C
{
	__forceinline ~Gen00776240Field2C() { union { void (*raw)(); void (Gen00776240Field2C::*call)(); } u; u.raw = __identifier("??1?$vector@URva00770270Elem@@V?$allocator@URva00770270Elem@@@_STL@@@_STL@@QAE@XZ"); (this->*u.call)(); }
	char m_body[0x18];
	unsigned int m_dword44;
};

extern "C" void __identifier("?releaseBuffer@?$StringBase@D@@AAEXXZ")() throw(...);

struct Z1Elem0013BF00
{
	__forceinline ~Z1Elem0013BF00()
	{
		union { void (*symbol)(); void (Z1Elem0013BF00::*member)(); } call;
		call.symbol = &__identifier("?releaseBuffer@?$StringBase@D@@AAEXXZ");
		(this->*call.member)();
	}
	char m_body[0x24];
};

typedef _STL::list<Z1Elem0013BF00> Gen00776240Field50;

class Open2Elem7716A0
{
	public:
	Open2Elem7716A0(const Open2Elem7716A0 &other);
	__forceinline ~Open2Elem7716A0() { union { void (*raw)(); void (Open2Elem7716A0::*call)(); } u; u.raw = __identifier("?invoke@Rva0013B8E0@@QAEXXZ"); (this->*u.call)(); }
	char m_storage[20];
};

typedef _STL::vector<Open2Elem7716A0> Gen00776240Field54;

struct Gen00776240Field60
{
	__forceinline ~Gen00776240Field60() { union { void (*raw)(); void (Gen00776240Field60::*call)(); } u; u.raw = __identifier("??1?$vector@URva0013C2D0Record@@V?$allocator@URva0013C2D0Record@@@_STL@@@_STL@@QAE@XZ"); (this->*u.call)(); }
	char m_body[0x10];
};

struct Gen00776240Field70
{
	__forceinline ~Gen00776240Field70() { union { void (*raw)(); void (Gen00776240Field70::*call)(); } u; u.raw = __identifier("??1?$_Rb_tree@W4NameKeyType@@U?$pair@$$CBW4NameKeyType@@UPristineBoneInfo@@@_STL@@U?$_Select1st@U?$pair@$$CBW4NameKeyType@@UPristineBoneInfo@@@_STL@@@3@U?$less@W4NameKeyType@@@3@V?$allocator@U?$pair@$$CBW4NameKeyType@@UPristineBoneInfo@@@_STL@@@3@@_STL@@QAE@XZ"); (this->*u.call)(); }
	char m_body[0x0c];
};

struct Gen00776240Field7C
{
	__forceinline ~Gen00776240Field7C() { union { void (*raw)(); void (Gen00776240Field7C::*call)(); } u; u.raw = __identifier("?release@Rva0076A7C0@@QAEXXZ"); (this->*u.call)(); }
	char m_body[0x0c];
};

struct Gen00776240FieldB0
{
	__forceinline ~Gen00776240FieldB0() { union { void (*raw)(); void (Gen00776240FieldB0::*call)(); } u; u.raw = __identifier("??1?$vector@VAsciiString@@V?$allocator@VAsciiString@@@_STL@@@_STL@@QAE@XZ"); (this->*u.call)(); }
	unsigned int m_body[3];
};

class Gen_t_00776240_p128pod : public BFMERetailAsciiString
{
private:
	char m_raw[0x28];
	Gen00776240Field2C m_field2C;
	BFMERetailAsciiString m_string48;
	unsigned int m_dword4C;
	Gen00776240Field50 m_field50;
	Gen00776240Field54 m_field54;
	Gen00776240Field60 m_field60;
	Gen00776240Field70 m_field70;
	Gen00776240Field7C m_field7C[4];
	unsigned char m_byteAC;
	Gen00776240FieldB0 m_fieldB0;

public:
	~Gen_t_00776240_p128pod();
};

Gen_t_00776240_p128pod::~Gen_t_00776240_p128pod()
{
	Gen00776240Field50 &field50 = m_field50;
	field50.clear();
	Gen00776240Field54 &field54 = m_field54;
	field54.erase(field54.begin(), field54.end());
	m_field2C.m_dword44 = 0;
}
