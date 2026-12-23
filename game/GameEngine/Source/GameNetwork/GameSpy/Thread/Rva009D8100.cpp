// cl: /DNDEBUG /DWIN32 /MD /D_STLP_USE_STATIC_LIB /Iinputs/vendor/stlport
#include <stl/_config.h>
#include <string>

extern "C" void __identifier("??0?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAE@ABV01@@Z")();

struct Rva009D8100Value
{
	void *m_value;
};

struct Rva009D8100StrSlot
{
	char m_raw[sizeof(std::string)];
};

class Rva009D8100Owner
{
public:
	Rva009D8100Owner(const std::string &name, const Rva009D8100Value *value);

private:
	Rva009D8100StrSlot m_name;
	void *m_value;
};

Rva009D8100Owner::Rva009D8100Owner(const std::string &name, const Rva009D8100Value *value)
{
	typedef void (Rva009D8100StrSlot::*CtorFn)(const std::string &);
	union { void (*fn)(); CtorFn call; } u = { __identifier("??0?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAE@ABV01@@Z") };
	(m_name.*u.call)(name);
	m_value = value->m_value;
}
