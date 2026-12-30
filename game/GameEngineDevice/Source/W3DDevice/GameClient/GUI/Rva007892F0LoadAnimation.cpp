// cl: /O2 /MD /DNDEBUG /Igame/Libraries/Source/WWVegas/WWLib
// Apt animation loader at retail RVA 0x007892F0 (261 bytes).  The donor is
// Open BFME 2 Code/GameEngine/Source/Common/Rva000AB96DLoadAnimation.cpp; BFME 1
// also runs the two extra load steps of Gen_007892D0 (0x00788460, 0x00789010).
// It reads "<name>.const" whole and hands the animation data, the constants and
// the new owner to the Apt manager dispatcher at 0x00893030.

extern "C" __declspec(dllimport) char *__cdecl strchr(const char *text, int c);
void *__cdecl operator new(unsigned int bytes);

#include "ascii_string.h"

class File
{
public:
	virtual ~File();
	virtual void slot04();
	virtual void close();
	virtual int slot0c(void *buffer, int bytes);
	virtual int slot10(const void *buffer, int bytes);
	virtual int slot14(int bytes, int mode);
	virtual void nextLine(char *buffer, int bufferSize);
	virtual bool slot1c();
	virtual bool slot20(int &value);
	virtual bool slot24(float &value);
	virtual bool slot28(AsciiString &value);
	virtual bool slot2c(const char *format, ...);
	virtual int slot30();
	virtual char *readEntireAndClose();
};

class FileSystem
{
public:
	File *openFile(const char *name, int access);
};

extern FileSystem *TheFileSystem;

// Static in Open2Conv007.cpp as well: internal linkage gives the callee its
// private register convention.
static File *Open2OpenPastSeparators(const AsciiString &name)
{
	const char *text = name.str();
	File *file = TheFileSystem->openFile(text, 1);
	while (file == 0)
	{
		text = strchr(text, '\\');
		if (text == 0)
			return 0;
		++text;
		file = TheFileSystem->openFile(text, 1);
	}
	return file;
}

class Rva00894D80Accessor
{
public:
	static unsigned int increment(unsigned int *value);
};

class Rva00894D90Accessor
{
public:
	static unsigned int decrement(unsigned int *value);
};

void bfmeDropA(void *value);

class Rva00893030Ref
{
public:
	Rva00893030Ref(const Rva00893030Ref &other) : m_value(other.m_value)
	{
		if (m_value)
			Rva00894D80Accessor::increment((unsigned int *)m_value);
	}
	~Rva00893030Ref()
	{
		if (m_value && Rva00894D90Accessor::decrement((unsigned int *)m_value) == 0)
			bfmeDropA(m_value);
	}

	void *m_value;
};

void Rva00893030(Rva00893030Ref value, void *first, void *second, void *third);

void Rva007892F0LoadAnimation(const char *name, Rva00893030Ref value) throw();

extern "C" void __identifier("?load@Rva00785930@@QAEXXZ")() throw(...);
extern "C" void __identifier("?enumerateGeometry@Rva00789010Owner@@QAEXXZ")() throw(...);

class Gen_007892D0
{
	friend void Rva007892F0LoadAnimation(const char *name, Rva00893030Ref value) throw();
	__forceinline void bfmeStep1(void)
	{
		union { void (*symbol)(); void (Gen_007892D0::*member)(); } call;
		call.symbol = &__identifier("?load@Rva00785930@@QAEXXZ");
		(this->*call.member)();
	}
	void bfmeStep2(void);
	__forceinline void bfmeStep3(void)
	{
		union { void (*symbol)(); void (Gen_007892D0::*member)(); } call;
		call.symbol = &__identifier("?enumerateGeometry@Rva00789010Owner@@QAEXXZ");
		(this->*call.member)();
	}
};

// Owner built by the matched constructor 0x00789220: name, data, two 100-bucket
// hash tables (0x30 bytes).
class Rva00789220Holder
{
public:
	Rva00789220Holder(void *source);

	void *m_name;
	void *m_data;
	char m_tables[0x28];
};

extern int g_Va01306948;
extern int g_Va0130694C;

void Rva007892F0LoadAnimation(const char *name, Rva00893030Ref value) throw()
{
	Rva00789220Holder *owner = new Rva00789220Holder((void *)&(const AsciiString &)name);
	Gen_007892D0 *steps = reinterpret_cast<Gen_007892D0 *>(owner);
	steps->bfmeStep1();
	steps->bfmeStep2();
	steps->bfmeStep3();

	AsciiString path;
	path.format("%s.const", name);
	File *file = Open2OpenPastSeparators(path);
	char *constants = file ? file->readEntireAndClose() : 0;

	g_Va01306948 = -1;
	g_Va0130694C = -1;
	void *data = owner->m_data;
	Rva00893030(value, data, constants, owner);
}

// Globals this unit owns, read from the retail image.
// retail 0x01306948: int in zero-initialised data
extern "C" unsigned int __identifier("?g_Va01306948@@3HA") = 0;
// retail 0x0130694C: int in zero-initialised data
extern "C" unsigned int __identifier("?g_Va0130694C@@3HA") = 0;
