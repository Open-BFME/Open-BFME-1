// cl: /DNDEBUG /DWIN32 /MD /EHsc
// Open-BFME5: the wide-text copy constructor at retail 0x0049A070, 87 bytes.
//
// The table store lands between the unwind state and the string copy, not at
// the head of the body, so it is issued from the string member's own
// initializer rather than from the table member's.

extern "C" int __identifier("??_7Rva003BD700@@6B@")[];					// retail 0x010EDAD8

extern "C" void __identifier("??0?$StringBase@G@@AAE@ABV0@@Z")() throw(...);
class BfmeWideVY
{
public:
	__forceinline BfmeWideVY(const BfmeWideVY &other)
	{
		union { void (*symbol)(); void (BfmeWideVY::*member)(const BfmeWideVY &); } call;
		call.symbol = &__identifier("??0?$StringBase@G@@AAE@ABV0@@Z");
		(this->*call.member)(other);
	}
	~BfmeWideVY(void);

private:
	unsigned short *m_bfmeData;
};

// An empty base with a destructor: it adds no bytes but gives the body the
// unwind frame and state 0 retail carries.
class BfmeGuardVYBodyView {};
extern "C" void __identifier( "?m@Gen_003bc950@@QAEXXZ" )() throw( ... );

class BfmeGuardVY
{
public:
	// The matched body this destructor reaches, still filed under another name.
	__forceinline ~BfmeGuardVY()
	{
		union { void ( *symbol )(); void ( BfmeGuardVYBodyView::*member )(); } call;
		call.symbol = &__identifier( "?m@Gen_003bc950@@QAEXXZ" );
		( ( ( BfmeGuardVYBodyView * )( void * )this )->*call.member )();
	}
};

class Gen_0049A070;
class Rva00499F30Result;

__forceinline const BfmeWideVY &bfmeInstallVY(Gen_0049A070 *self,
	const BfmeWideVY &value);

class Gen_0049A070 : public BfmeGuardVY
{
public:
	Gen_0049A070(const Gen_0049A070 &other);
	Rva00499F30Result bfmeDuplicateInto();

	int *m_bfmeVtable;					// +0x00
	BfmeWideVY m_bfmeText;					// +0x04
	int m_bfmeValue;					// +0x08
};

__forceinline const BfmeWideVY &bfmeInstallVY(Gen_0049A070 *self,
	const BfmeWideVY &value)
{
	self->m_bfmeVtable = __identifier("??_7Rva003BD700@@6B@");

	return value;
}


// One-word owning result; 0x00499F30 deletes its pointee through virtual slot0.
class Rva00499F30Pointee { public: virtual ~Rva00499F30Pointee(); };
class Rva00499F30Result {
public:
 Rva00499F30Result(Gen_0049A070 *p) : m_ptr(p) {}
 Rva00499F30Result(Rva00499F30Result &other):m_ptr(other.m_ptr) { other.m_ptr=0; }
 ~Rva00499F30Result() { delete reinterpret_cast<Rva00499F30Pointee *>(m_ptr); }
 Gen_0049A070 *m_ptr;
};
Rva00499F30Result Gen_0049A070::bfmeDuplicateInto()
{
 Rva00499F30Result temp(new Gen_0049A070(*this));
 return temp;
}

// ??0Gen_0049A070@@QAE@ABV0@@Z
Gen_0049A070::Gen_0049A070(const Gen_0049A070 &other)
	: m_bfmeText(bfmeInstallVY(this, other.m_bfmeText)),
	  m_bfmeValue(other.m_bfmeValue)
{
}
