// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
//
// The constructor stores vtable 0x01136AF8 after calling Rva00899F00Base's
// constructor at 0x00899F00.  The address-derived type name reflects that
// the retail binary does not expose a trusted public class name.

// Retail table at VA 0x01136AF8: 19 slots, ending before 0x01136B44.
// Keep each witnessed ILT target symbolic so the table relocates with the image.
extern "C" void __identifier("?AddRef@AptValue@@UAEXXZ")();
extern "C" void __identifier("?Release@AptValue@@UAEXXZ")();
extern "C" void __identifier("?slotAt08@AptValue@@UAEXXZ")();
extern "C" void __identifier("?slotAt0C@AptObject@@UAEHXZ")();
extern "C" void __identifier("?slotAt10@AptObject@@UAEPAVAptValue@@H@Z")();
extern "C" void __identifier("?slotAt14@AptObject@@UAE_NXZ")();
extern "C" void __identifier("?slotAt18@AptObject@@UAEHXZ")();
extern "C" void __identifier("?slotAt1C@AptObject@@UAEHXZ")();
extern "C" void __identifier("?slotAt20@AptObject@@UAEXH@Z")();
extern "C" void __identifier("?slotAt24@AptObject@@UAE_NXZ")();
extern "C" void __identifier("?Rva008B5940Lookup@@YGPAVBfmeS1083@@PAXPBUString008B5940@@@Z")();
extern "C" void __identifier("?slotAt2C@AptValue@@UAE_NHHH@Z")();
extern "C" void __identifier("?slotAt30@AptValue@@UAEXXZ")();
extern "C" void __identifier("??_GRva008B58B0HeaderedDeleting@@UAEPAXI@Z")();
extern "C" void __identifier("?slotAt38@AptValue@@UAEXXZ")();
extern "C" void __identifier("?slotAt3C@AptObject@@UAEXXZ")();
extern "C" void __identifier("?slotAt40@AptObject@@UAEXPAPAVAptValue@@H@Z")();
extern "C" void __identifier("?slotAt44@AptObject@@UAEPAPAVAptValue@@PAH@Z")();
extern "C" void __identifier("?slotAt48@AptObject@@UAE_NPAVAptValue@@@Z")();
extern "C" void *bfmeVft008B5880[] = {
    reinterpret_cast<void *>(&__identifier("?AddRef@AptValue@@UAEXXZ")),
    reinterpret_cast<void *>(&__identifier("?Release@AptValue@@UAEXXZ")),
    reinterpret_cast<void *>(&__identifier("?slotAt08@AptValue@@UAEXXZ")),
    reinterpret_cast<void *>(&__identifier("?slotAt0C@AptObject@@UAEHXZ")),
    reinterpret_cast<void *>(&__identifier("?slotAt10@AptObject@@UAEPAVAptValue@@H@Z")),
    reinterpret_cast<void *>(&__identifier("?slotAt14@AptObject@@UAE_NXZ")),
    reinterpret_cast<void *>(&__identifier("?slotAt18@AptObject@@UAEHXZ")),
    reinterpret_cast<void *>(&__identifier("?slotAt1C@AptObject@@UAEHXZ")),
    reinterpret_cast<void *>(&__identifier("?slotAt20@AptObject@@UAEXH@Z")),
    reinterpret_cast<void *>(&__identifier("?slotAt24@AptObject@@UAE_NXZ")),
    reinterpret_cast<void *>(&__identifier("?Rva008B5940Lookup@@YGPAVBfmeS1083@@PAXPBUString008B5940@@@Z")),
    reinterpret_cast<void *>(&__identifier("?slotAt2C@AptValue@@UAE_NHHH@Z")),
    reinterpret_cast<void *>(&__identifier("?slotAt30@AptValue@@UAEXXZ")),
    reinterpret_cast<void *>(&__identifier("??_GRva008B58B0HeaderedDeleting@@UAEPAXI@Z")),
    reinterpret_cast<void *>(&__identifier("?slotAt38@AptValue@@UAEXXZ")),
    reinterpret_cast<void *>(&__identifier("?slotAt3C@AptObject@@UAEXXZ")),
    reinterpret_cast<void *>(&__identifier("?slotAt40@AptObject@@UAEXPAPAVAptValue@@H@Z")),
    reinterpret_cast<void *>(&__identifier("?slotAt44@AptObject@@UAEPAPAVAptValue@@PAH@Z")),
    reinterpret_cast<void *>(&__identifier("?slotAt48@AptObject@@UAE_NPAVAptValue@@@Z")),
};

struct Rva008B5880Inner
{
	char m_pad[4];
	void *m_04;
};

struct Rva008B5880Mid
{
	char m_pad[0x0c];
	Rva008B5880Inner *m_0c;
};

struct Rva008B5880Arg
{
	char m_pad[0x50];
	Rva008B5880Mid *m_50;
};

class Rva00899F00Base
{
public:
	Rva00899F00Base(unsigned int argument0, int argument1);
};

class Rva008B5880 : public Rva00899F00Base
{
public:
	Rva008B5880(Rva008B5880Arg *arg);

	int *m_vfptr;
	char m_pad04[0x1c];
	void *m_20;
	void *m_24;
	void *m_28;
};

Rva008B5880::Rva008B5880(Rva008B5880Arg *arg) :
	Rva00899F00Base(0x15, 8)
{
	Rva008B5880Arg *p = arg;
	m_24 = reinterpret_cast<void *>(0);
	m_vfptr = reinterpret_cast<int *>(bfmeVft008B5880);
	int z = 0;
	void *v = p->m_50->m_0c->m_04;
	m_20 = v;
	m_28 = reinterpret_cast<void *>(z);
}
