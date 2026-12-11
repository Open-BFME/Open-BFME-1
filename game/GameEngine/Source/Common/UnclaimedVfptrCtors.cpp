// Unclaimed tiny bodies with one shape:
//
//     mov eax,ecx / mov dword ptr [eax],vftable / ret
//
// A constructor of a polymorphic class with no base ctor call, no member
// initialisation and no argument: it copies `this` to eax, stores one relocated
// .rdata address (the vftable) at +0 and returns.  MSVC 7.1 emits exactly
// these nine bytes for `C::C() {}` (precedent: TinyVfptrCtors.cpp).  The
// gate takes the DIR32 site from retail, so the vftable address is not
// reconstructed here.  Only constructors whose vftable has no owner class
// anywhere in the ledger (no matched slot-0 deleting destructor and no
// dir32_addresses.csv name) are kept here; a vftable with an owner gives its
// constructor to that class.
//
// Every body here sat in a .text gap no ledger row covered.  Both ends are
// proven by the retail layout: the start is 16-byte aligned directly after an
// int3 pad run, and the terminal instruction is followed by int3 padding or by
// the next matched row.  Retail was linked without identical-COMDAT folding,
// so each address is its own function even where the bytes repeat.  Most are
// unreferenced (no call, ILT stub or table slot reaches them); the notes column
// of each ledger row lists the references that do exist.  Members before an
// accessed field are spelled as a lead array because only their total size is
// witnessed.
//
// IDENTITY IS NOT RECOVERED.  Every name is derived from an address.

#define BFME_VFPTR_CTOR( NAME ) \
	class NAME \
	{ \
	public: \
		NAME(); \
		virtual void slot(); \
	}; \
	NAME::NAME() \
	{ \
	}

BFME_VFPTR_CTOR( Rva01129D1C )
// ??_7Rva007EFF30VfptrCtor@@6B@: nothing records the table at 0x0112A590, so it
// is taken by its address and the class emits no table of its own.
extern void *g_Va0112A590[];
class Rva007EFF30VfptrCtor
{
public:
	Rva007EFF30VfptrCtor();
	void *m_vftable;
};
Rva007EFF30VfptrCtor::Rva007EFF30VfptrCtor()
{
	m_vftable = g_Va0112A590;
}
// ??_7Rva007F5540VfptrCtor@@6B@: reference recorded ?g_bfmeVftBTWB@@3PAPAXA
extern void *g_bfmeVftBTWB[];
class Rva007F5540VfptrCtor
{
public:
	Rva007F5540VfptrCtor();
	void *m_vftable;
};
Rva007F5540VfptrCtor::Rva007F5540VfptrCtor()
{
	m_vftable = g_bfmeVftBTWB;
}
// ??_7Rva007F8F60VfptrCtor@@6B@: nothing records the table at 0x0112B980, so
// it is taken by its address and the class emits no table of its own.
extern void *g_Va0112B980[];
class Rva007F8F60VfptrCtor
{
public:
	Rva007F8F60VfptrCtor();
	void *m_vftable;
};
Rva007F8F60VfptrCtor::Rva007F8F60VfptrCtor()
{
	m_vftable = g_Va0112B980;
}
// ??_7Rva007F9130VfptrCtor@@6B@: reference recorded ?g_0112B9C0@@3QBQBXB
// (data_rows.csv, 16 B, four readonly pointer cells installed by the matched
// constructors RVA007F9B80/208 and RVA00803820/104). retail 0x0112B9C0 already
// has that owner, so this class takes the table by name instead of emitting a
// second one.
extern "C" void *__identifier("?g_0112B9C0@@3QBQBXB")[];
class Rva007F9130VfptrCtor
{
public:
	Rva007F9130VfptrCtor();
	void *m_vftable;
};
Rva007F9130VfptrCtor::Rva007F9130VfptrCtor()
{
	m_vftable = __identifier("?g_0112B9C0@@3QBQBXB");
}
// ??_7Rva008011C0VfptrCtor@@6B@: reference recorded ?g_bfmeVftBVHW@@3PAHA
extern int g_bfmeVftBVHW[];
class Rva008011C0VfptrCtor
{
public:
	Rva008011C0VfptrCtor();
	~Rva008011C0VfptrCtor();
	void *m_vftable;
};
Rva008011C0VfptrCtor::Rva008011C0VfptrCtor()
{
	m_vftable = g_bfmeVftBVHW;
}
// Retail 0x00801210 (unreferenced, 16-aligned after this class's other bodies):
// it re-seats the same vftable and returns nothing, so it is this class's destructor.
Rva008011C0VfptrCtor::~Rva008011C0VfptrCtor()
{
	m_vftable = g_bfmeVftBVHW;
}
