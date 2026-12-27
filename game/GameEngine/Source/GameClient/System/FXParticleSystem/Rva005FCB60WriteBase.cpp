// cl: /DNDEBUG /MD /EHsc /O2 /Ob2 /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport

// Shared FX particle module header writer, retail 0x005FCB60, 337 bytes.
// LifeEventModuleTemplate::writeINI and TerrainCollisionModuleTemplate::writeINI
// call this helper. The stream vtable at 0x0112EBC4 and the category-8 GetKey
// call identify the STLport stream and collision-header variant.

namespace _STL
{
template <class T> class char_traits
{
};

template <class T> class allocator
{
};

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

template <class CharT, class Traits, class Allocator>
class basic_string
{
public:
	~basic_string()
	{
		unsigned int bytes =
			(unsigned int)(m_storageEnd - m_start) * sizeof(CharT);
		if (m_start)
		{
			if (bytes > 128)
				::operator delete(m_start);
			else
				_STL::nodePoolDeallocate(m_start, bytes);
		}
	}

	CharT *m_start;
	CharT *m_finish;
	CharT *m_storageEnd;
};

class ios_base
{
protected:
	ios_base();

public:
	virtual ~ios_base();
};

template <class CharT, class Traits>
class basic_streambuf
{
public:
	virtual ~basic_streambuf();
};

template <class CharT, class Traits>
class basic_ios : public ios_base
{
public:
	basic_ios();
	virtual ~basic_ios() {}

protected:
	void init(basic_streambuf<CharT, Traits> *streambuf);

private:
	char padding_[0x50];
	CharT fill_;
	basic_streambuf<CharT, Traits> *streambuf_;
	basic_ios<CharT, Traits> *tie_;
};

template <class CharT, class Traits>
class basic_ostream : virtual public basic_ios<CharT, Traits>
{
public:
	basic_ostream(basic_streambuf<CharT, Traits> *streambuf);
	virtual ~basic_ostream();
};

template <class CharT, class Traits, class Alloc>
class basic_stringbuf : public basic_streambuf<CharT, Traits>
{
public:
	basic_stringbuf(int mode);
	virtual ~basic_stringbuf();

private:
	char padding_[0x68];
};

template <class CharT, class Traits, class Alloc>
class basic_ostringstream : public basic_ostream<CharT, Traits>
{
public:
	basic_ostringstream(int mode);
	virtual ~basic_ostringstream();

private:
	basic_stringbuf<CharT, Traits, Alloc> buf_;
};
}

typedef _STL::basic_string<char, _STL::char_traits<char>, _STL::allocator<char> >
	StreamText;
typedef _STL::basic_ostringstream<char, _STL::char_traits<char>, _STL::allocator<char> > OutputStream;

class Rva005CB9F0StreamText
{
public:
	StreamText getText();
};

extern "C" void __identifier("?_M_put_nowiden@?$basic_ostream@DV?$char_traits@D@_STL@@@_STL@@QAEXPBD@Z")() throw(...);
extern "C" void __identifier("?put@?$basic_ostream@DV?$char_traits@D@_STL@@@_STL@@QAEAAV12@D@Z")() throw(...);
class StreamWriter
{
public:
	__forceinline void indent(int character)
	{
		union { void (*symbol)(); void (StreamWriter::*member)(int); } call;
		call.symbol = &__identifier("?put@?$basic_ostream@DV?$char_traits@D@_STL@@@_STL@@QAEAAV12@D@Z");
		(this->*call.member)(character);
	}
	__forceinline void append(const char *text)
	{
		union { void (*symbol)(); void (StreamWriter::*member)(const char *); } call;
		call.symbol = &__identifier("?_M_put_nowiden@?$basic_ostream@DV?$char_traits@D@_STL@@@_STL@@QAEXPBD@Z");
		(this->*call.member)(text);
	}
	void separate(int character);
};

class File
{
};

class FileWriteShim
{
public:
	virtual ~FileWriteShim();
	virtual void open();
	virtual void close();
	virtual void read();
	virtual int write(const void *buffer, int bytes);
};

struct ModuleClassEntry
{
	const char *key;
	const char *name;
};

class ModuleClassView
{
public:
	virtual ModuleClassEntry *getClass(void) const;
};


namespace FXParticleSystem
{
enum ModuleCategory
{
	MODULE_CATEGORY_COLLISION = 8
};

const char *GetKey(ModuleCategory category);
}

__forceinline void writeStreamText(File &file, const StreamText &text)
{
	reinterpret_cast<FileWriteShim *>(&file)->write(
		text.m_start, (int)(text.m_finish - text.m_start));
}

// ?Rva005FCB60WriteBase@@YAXPBXPAVFile@@PAI@Z
void Rva005FCB60WriteBase(const void *self, File *file, unsigned int *flags)
{
	OutputStream stream(0x10);
	const char *name = ((ModuleClassView *)((unsigned char *)self + 4))
		->getClass()->name;
	for (unsigned int indent = *flags; indent > 0; --indent)
		reinterpret_cast<StreamWriter *>(&stream)->indent(' ');
	reinterpret_cast<StreamWriter *>(&stream)->append(
		FXParticleSystem::GetKey(FXParticleSystem::MODULE_CATEGORY_COLLISION));
	reinterpret_cast<StreamWriter *>(&stream)->append(" = ");
	reinterpret_cast<StreamWriter *>(&stream)->append(name);
	reinterpret_cast<StreamWriter *>(&stream)->separate('\n');
	writeStreamText(*file,
		reinterpret_cast<Rva005CB9F0StreamText *>(&stream)->getText());
	*flags += 2;
}

// ?Rva005F2E00WriteCollisionHeader@@YAXPBXPAVFile@@PAI@Z
void Rva005F2E00WriteCollisionHeader(const void *self, File *file,
	unsigned int *flags)
{
	OutputStream stream(0x10);
	const char *name = ((ModuleClassView *)((unsigned char *)self + 4))
		->getClass()->name;
	for (unsigned int indent = *flags; indent > 0; --indent)
		reinterpret_cast<StreamWriter *>(&stream)->indent(' ');
	reinterpret_cast<StreamWriter *>(&stream)->append(
		FXParticleSystem::GetKey((FXParticleSystem::ModuleCategory)6));
	reinterpret_cast<StreamWriter *>(&stream)->append(" = ");
	reinterpret_cast<StreamWriter *>(&stream)->append(name);
	reinterpret_cast<StreamWriter *>(&stream)->separate('\n');
	writeStreamText(*file,
		reinterpret_cast<Rva005CB9F0StreamText *>(&stream)->getText());
	*flags += 2;
}

// The vtable and caller identify this as the DefaultModuleTemplate<0>
// stream writer. The address-derived function name keeps the remaining
// template ownership neutral.
void Rva005EEDA0WriteBase(const void *self, File *file, unsigned int *flags)
{
	OutputStream stream(0x10);
	const char *name = ((ModuleClassView *)((unsigned char *)self + 4))
		->getClass()->name;
	for (unsigned int indent = *flags; indent > 0; --indent)
		reinterpret_cast<StreamWriter *>(&stream)->indent(' ');
	reinterpret_cast<StreamWriter *>(&stream)->append(
		FXParticleSystem::GetKey((FXParticleSystem::ModuleCategory)1));
	reinterpret_cast<StreamWriter *>(&stream)->append(" = ");
	reinterpret_cast<StreamWriter *>(&stream)->append(name);
	reinterpret_cast<StreamWriter *>(&stream)->separate('\n');
	writeStreamText(*file,
		reinterpret_cast<Rva005CB9F0StreamText *>(&stream)->getText());
	*flags += 2;
}
