extern "C" void __identifier("?winGetText@GameWindow@@QAE?AVUnicodeString@@XZ")() throw(...);
// cl: /DNDEBUG /MD /EHsc /O2 /Ob2

class File {};
class INI {};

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
			if (bytes > 128) ::operator delete(m_start);
			else _STL::nodePoolDeallocate(m_start, bytes);
		}
	}
	C *m_start; C *m_finish; C *m_storageEnd;
};
class ios_base {
protected: ios_base();
public: virtual ~ios_base();
};
template <class C, class T> class basic_streambuf {
public: virtual ~basic_streambuf();
};
template <class C, class T> class basic_ios : public ios_base {
public: basic_ios(); virtual ~basic_ios() {}
protected: void init(basic_streambuf<C, T> *);
private: char padding_[0x50]; C fill_; basic_streambuf<C, T> *streambuf_; basic_ios<C, T> *tie_;
};
template <class C, class T> class basic_ostream : virtual public basic_ios<C, T> {
public: basic_ostream(basic_streambuf<C, T> *); virtual ~basic_ostream();
};
template <class C, class T, class A> class basic_stringbuf : public basic_streambuf<C, T> {
public: basic_stringbuf(int); virtual ~basic_stringbuf();
private: char padding_[0x68];
};
template <class C, class T, class A> class basic_ostringstream : public basic_ostream<C, T> {
public: basic_ostringstream(int); virtual ~basic_ostringstream();
private: basic_stringbuf<C, T, A> buf_;
};
}

typedef _STL::basic_string<char, _STL::char_traits<char>, _STL::allocator<char> > StreamText;
typedef _STL::basic_ostringstream<char, _STL::char_traits<char>, _STL::allocator<char> > OutputStream;

class StreamTextAccessor { public: __forceinline StreamText getText() { union { void (*raw)(); StreamText (StreamTextAccessor::*call)(); } u; u.raw = __identifier("?winGetText@GameWindow@@QAE?AVUnicodeString@@XZ"); return (this->*u.call)(); } };
class FileWriteShim {
public:
	virtual ~FileWriteShim(); virtual void open(); virtual void close(); virtual void read();
	virtual int write(const void *buffer, int bytes);
};
__forceinline void writeStreamText(File &file, const StreamText &text)
{
	reinterpret_cast<FileWriteShim *>(&file)->write(text.m_start, (int)(text.m_finish - text.m_start));
}

extern const float g_rva01075350;

namespace FXParticleSystem {

struct RandomVariableWriteView {
	unsigned int distribution;
	float minimum;
	float maximum;
};

void writeDefaultPhysicsHeader(const void *self, File *file, unsigned int *flags);
extern "C" void __identifier("?u4Next005F5120@@YAXPAVINI@@PAX1PBX@Z")(INI *stream, void *flags, const void *name, const float *value) throw(...);
#define writePhysicsScalar __identifier("?u4Next005F5120@@YAXPAVINI@@PAX1PBX@Z")
extern "C" void __identifier("?u1Do_005C9030@@YAXPAX00PAVU1Pair@@@Z")(void *stream, void *flags, const void *name, RandomVariableWriteView *value) throw(...);
#define writePhysicsPair __identifier("?u1Do_005C9030@@YAXPAX00PAVU1Pair@@@Z")
extern "C" void __identifier("?u4Next005F8AE0@@YAXPAVINI@@PAX1PBX@Z")(INI *stream, void *flags, const void *name, const float *value) throw(...);
#define writePhysicsVector __identifier("?u4Next005F8AE0@@YAXPAVINI@@PAX1PBX@Z")
void writeINI_part2(File *file, unsigned int *flags);

template <int Category> class DefaultModuleTemplate {};
template <> class DefaultModuleTemplate<3> {
public:
	virtual void writeINI(File &file, unsigned int flags) const;
private:
	unsigned char padding_[0x08];
	float driftVelocity_[3];
	float gravity_;
	RandomVariableWriteView velocityDamping_;
};

// ?writeINI@?$DefaultModuleTemplate@$02@FXParticleSystem@@UBEXAAVFile@@I@Z
void DefaultModuleTemplate<3>::writeINI(File &file, unsigned int flags) const
{
	writeDefaultPhysicsHeader(this, &file, &flags);
	OutputStream stream(0x10);

	if (gravity_ != g_rva01075350)
		writePhysicsScalar((INI *)&stream, (void *)flags, "Gravity", &gravity_);

	RandomVariableWriteView *damping =
		(RandomVariableWriteView *)((unsigned char *)this + 0x1c);
	if (damping->minimum != g_rva01075350 || damping->maximum != g_rva01075350)
		writePhysicsPair((void *)&stream, (void *)flags, "VelocityDamping",
			damping);

	float *drift = (float *)((unsigned char *)this + 0x0c);
	if (drift[0] != g_rva01075350 || drift[1] != g_rva01075350 ||
		drift[2] != g_rva01075350)
		writePhysicsVector((INI *)&stream, (void *)flags, "DriftVelocity",
			drift);

	writeStreamText(file, reinterpret_cast<StreamTextAccessor *>(&stream)->getText());
	writeINI_part2(&file, &flags);
}
}
