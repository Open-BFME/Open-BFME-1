// cl: /DNDEBUG /DWIN32 /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport

// The t-grid record at 0x00776240 is an anonymous 0xbc-byte value type.  Its
// assignment is used by vector insert at 0x0077CC60.  The surrounding fields
// are the original string, vector, tree, and array members; the helper calls
// are the already-ledgered incremental-link thunks for those member types.

#include "ascii_string.h"

struct Raw10
{
	unsigned int words[10];
};

struct Vec12
{
	void *start;
	void *finish;
	void *endOfStorage;
};

struct List4
{
	void *head;
};

class BfmeCopyReceiver
{
};

union BfmeCopyCall
{
	void (*freeFunction)();
	void (BfmeCopyReceiver::*memberFunction)(const void *);
};

#define BFME_COPY_THUNK(thunk, target, source) do { \
	BfmeCopyCall _call; \
	_call.freeFunction = (thunk); \
	(((BfmeCopyReceiver *)(target))->*_call.memberFunction)((source)); \
} while (0)
extern "C" void __identifier("??4?$vector@UGen00762250@@V?$allocator@UGen00762250@@@_STL@@@_STL@@QAEAAV01@ABV01@@Z")() throw(...);
extern "C" void __identifier("??4?$list@UZ1Elem0013BF00@@V?$allocator@UZ1Elem0013BF00@@@_STL@@@_STL@@QAEAAV01@ABV01@@Z")() throw(...);
extern "C" void __identifier("??4?$_Rb_tree@W4NameKeyType@@U?$pair@$$CBW4NameKeyType@@UPristineBoneInfo@@@_STL@@U?$_Select1st@U?$pair@$$CBW4NameKeyType@@UPristineBoneInfo@@@_STL@@@3@U?$less@W4NameKeyType@@@3@V?$allocator@U?$pair@$$CBW4NameKeyType@@UPristineBoneInfo@@@_STL@@@3@@_STL@@QAEAAV01@ABV01@@Z")() throw(...);
extern "C" void __identifier("??4?$vector@VOpen2Elem771DF0@@V?$allocator@VOpen2Elem771DF0@@@_STL@@@_STL@@QAEAAV01@ABV01@@Z")() throw(...);
extern "C" void __identifier("??4?$vector@URva0013B8F0Element@@V?$allocator@URva0013B8F0Element@@@_STL@@@_STL@@QAEAAV01@ABV01@@Z")() throw(...);
extern "C" void __identifier("??4?$vector@UWeaponBarrelInfo@@V?$allocator@UWeaponBarrelInfo@@@_STL@@@_STL@@QAEAAV01@ABV01@@Z")() throw(...);

struct Gen_t_00776240_p128pod : public AsciiString
{
	Raw10 raw;
	Vec12 vector2c;
	unsigned int dword38;
	unsigned int dword3c;
	unsigned char byte40;
	unsigned int dword44;
	AsciiString string48;
	unsigned int dword4c;
	List4 vector50;
	Vec12 vector54;
	Vec12 vector60;
	unsigned char byte6c;
	Vec12 vector70;
	Vec12 vector7c[4];
	unsigned char byteac;

	Gen_t_00776240_p128pod &operator=(
		const Gen_t_00776240_p128pod &other);
};

Gen_t_00776240_p128pod &Gen_t_00776240_p128pod::operator=(
	const Gen_t_00776240_p128pod &other)
{
	if (this != &other)
	{
		AsciiString::operator=(other);
		raw = other.raw;
		BFME_COPY_THUNK(__identifier("??4?$vector@UGen00762250@@V?$allocator@UGen00762250@@@_STL@@@_STL@@QAEAAV01@ABV01@@Z"), &vector2c, &other.vector2c);
		dword38 = other.dword38;
		byte40 = other.byte40;
		dword44 = other.dword44;
		dword3c = other.dword3c;
		string48 = other.string48;
		BFME_COPY_THUNK(__identifier("??4?$list@UZ1Elem0013BF00@@V?$allocator@UZ1Elem0013BF00@@@_STL@@@_STL@@QAEAAV01@ABV01@@Z"), &vector50, &other.vector50);
		dword4c = other.dword4c;
		BFME_COPY_THUNK(__identifier("??4?$_Rb_tree@W4NameKeyType@@U?$pair@$$CBW4NameKeyType@@UPristineBoneInfo@@@_STL@@U?$_Select1st@U?$pair@$$CBW4NameKeyType@@UPristineBoneInfo@@@_STL@@@3@U?$less@W4NameKeyType@@@3@V?$allocator@U?$pair@$$CBW4NameKeyType@@UPristineBoneInfo@@@_STL@@@3@@_STL@@QAEAAV01@ABV01@@Z"), &vector70, &other.vector70);
		BFME_COPY_THUNK(__identifier("??4?$vector@VOpen2Elem771DF0@@V?$allocator@VOpen2Elem771DF0@@@_STL@@@_STL@@QAEAAV01@ABV01@@Z"), &vector54, &other.vector54);
		BFME_COPY_THUNK(__identifier("??4?$vector@URva0013B8F0Element@@V?$allocator@URva0013B8F0Element@@@_STL@@@_STL@@QAEAAV01@ABV01@@Z"), &vector60, &other.vector60);
		byteac = other.byteac;
		byte6c = other.byte6c;
		for (int i = 0; i < 4; ++i)
		{
			BFME_COPY_THUNK(__identifier("??4?$vector@UWeaponBarrelInfo@@V?$allocator@UWeaponBarrelInfo@@@_STL@@@_STL@@QAEAAV01@ABV01@@Z"), &vector7c[i],
				&other.vector7c[i]);
		}
	}
	return *this;
}
