// stlport
// cl: /O2 /Ob0 /MD /D_STLP_USE_STATIC_LIB
#include <string>

extern "C" void __identifier("??0?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAE@ABV01@@Z")();

struct Rva008FF910StrSlot
{
	char m_raw[sizeof(_STL::string)];
};

class Rva008FF910
{
	unsigned m_key;
	Rva008FF910StrSlot m_value;

public:
	Rva008FF910(const Rva008FF910 &other);
	Rva008FF910(const unsigned &key, const _STL::string &value);
};

Rva008FF910::Rva008FF910(const Rva008FF910 &other)
	: m_key(other.m_key)
{
	typedef void (Rva008FF910StrSlot::*CtorFn)(const _STL::string &);
	union { void (*fn)(); CtorFn call; } u = { __identifier("??0?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAE@ABV01@@Z") };
	(m_value.*u.call)(*reinterpret_cast<const _STL::string *>(&other.m_value));
}

// 0x008FF940 (30 B, unreferenced gap body): the pair-style value constructor
// of the same unsigned + string shape, copying the key and copy-constructing
// the string through basic_string<char>'s copy constructor (ILT 0x0001CB11).
Rva008FF910::Rva008FF910(const unsigned &key, const _STL::string &value)
	: m_key(key)
{
	typedef void (Rva008FF910StrSlot::*CtorFn)(const _STL::string &);
	union { void (*fn)(); CtorFn call; } u = { __identifier("??0?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAE@ABV01@@Z") };
	(m_value.*u.call)(value);
}
