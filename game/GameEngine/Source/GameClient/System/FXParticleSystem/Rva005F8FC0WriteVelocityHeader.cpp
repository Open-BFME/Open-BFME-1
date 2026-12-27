extern "C" void __identifier("?winGetText@GameWindow@@QAE?AVUnicodeString@@XZ")() throw(...);
// Retail 0x005F8FC0. The four velocity-template writeINI methods call this
// category-4 header writer before serializing their module-specific fields.
// The category-0 twin at Rva005F0380WriteDefaultHeader.cpp matches the same
// secondary module-class view and stream-writing sequence.
// cl: /DNDEBUG /MD /EHsc /O2 /Ob2

class File {};

namespace _STL {
template <class T> class char_traits {};
template <class T> class allocator {};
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
template <class C, class T, class A> class basic_string {
public:
	~basic_string() {
		unsigned int bytes = (unsigned int)(m_storageEnd - m_start) * sizeof(C);
		if (m_start) {
			if (bytes > 128)
				::operator delete(m_start);
			else
				_STL::nodePoolDeallocate(m_start, bytes);
		}
	}
	C *m_start;
	C *m_finish;
	C *m_storageEnd;
};
class ios_base {
protected:
	ios_base();
public:
	virtual ~ios_base();
};
template <class C, class T> class basic_streambuf {
public:
	virtual ~basic_streambuf();
};
template <class C, class T> class basic_ios : public ios_base {
public:
	basic_ios();
	virtual ~basic_ios() {}
protected:
	void init(basic_streambuf<C, T> *);
private:
	char padding_[0x50];
	C fill_;
	basic_streambuf<C, T> *streambuf_;
	basic_ios<C, T> *tie_;
};
template <class C, class T> class basic_ostream : virtual public basic_ios<C, T> {
public:
	basic_ostream(basic_streambuf<C, T> *);
	virtual ~basic_ostream();
};
template <class C, class T, class A> class basic_stringbuf : public basic_streambuf<C, T> {
public:
	basic_stringbuf(int);
	virtual ~basic_stringbuf();
private:
	char padding_[0x68];
};
template <class C, class T, class A> class basic_ostringstream : public basic_ostream<C, T> {
public:
	basic_ostringstream(int);
	virtual ~basic_ostringstream();
private:
	basic_stringbuf<C, T, A> buf_;
};
}

typedef _STL::basic_string<char, _STL::char_traits<char>, _STL::allocator<char> >
	StreamText;
typedef _STL::basic_ostringstream<char, _STL::char_traits<char>, _STL::allocator<char> > OutputStream;

class StreamTextAccessor {
public:
	__forceinline StreamText getText() { union { void (*raw)(); StreamText (StreamTextAccessor::*call)(); } u; u.raw = __identifier("?winGetText@GameWindow@@QAE?AVUnicodeString@@XZ"); return (this->*u.call)(); }
};
class StreamWriter {
public:
	void indent(int character);
	void append(const char *text);
	void separate(int character);
};
class FileWriteShim {
public:
	virtual ~FileWriteShim();
	virtual void open();
	virtual void close();
	virtual void read();
	virtual int write(const void *buffer, int bytes);
};

struct ModuleClassEntry {
	const char *key;
	const char *name;
};
class ModuleClassView {
public:
	virtual ModuleClassEntry *getClass(void) const;
};

__forceinline void writeStreamText(File &file, const StreamText &text)
{
	reinterpret_cast<FileWriteShim *>(&file)->write(
		text.m_start, (int)(text.m_finish - text.m_start));
}

namespace FXParticleSystem {

enum ModuleCategory {
	// Retail passes selector 4 for this velocity-template header.
	MODULE_CATEGORY_VELOCITY = 4
};
const char *GetKey(ModuleCategory category);

void Rva005F8FC0WriteVelocityHeader(const void *self, File *file,
	unsigned int *flags)
{
	OutputStream stream(0x10);
	const char *name = ((ModuleClassView *)((unsigned char *)self + 4))
		->getClass()->name;
	for (unsigned int indent = *flags; indent > 0; --indent)
		reinterpret_cast<StreamWriter *>(&stream)->indent(' ');
	reinterpret_cast<StreamWriter *>(&stream)->append(
		GetKey(MODULE_CATEGORY_VELOCITY));
	reinterpret_cast<StreamWriter *>(&stream)->append(" = ");
	reinterpret_cast<StreamWriter *>(&stream)->append(name);
	reinterpret_cast<StreamWriter *>(&stream)->separate('\n');
	writeStreamText(*file,
		reinterpret_cast<StreamTextAccessor *>(&stream)->getText());
	*flags += 2;
}

}
