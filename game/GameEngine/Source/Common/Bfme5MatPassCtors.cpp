// Open-BFME5 conversions: two constructors over library base types.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "??_GGen_dtor_007cc390@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?Install_Materials@Rva007CBB30@@UBEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoTDB@@YAXXZ" )() throw( ... );

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2/matpass.h
class MaterialPassClass
{
public:
	MaterialPassClass(void);
	virtual ~MaterialPassClass();

	char m_bfmePad[0x34];
public:
	BFME_TABLE_BASE
	virtual void materialPassClassSlot01() = 0;
	virtual void materialPassClassSlot02() = 0;
	virtual void materialPassClassSlot03() = 0;
};

int g_bfme5MatPassCount;

class Bfme5MaterialPass : public MaterialPassClass
{
public:
	Bfme5MaterialPass(int a, int b);
	virtual ~Bfme5MaterialPass();

	int m_bfme38;
	int m_bfme3c;
	int m_bfme40;
	int m_bfme44;
public:
	BFME_TABLE_SLOT( materialPassClassSlot01, MaterialPassClass, "??_GGen_dtor_007cc390@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( materialPassClassSlot02, MaterialPassClass, "?Install_Materials@Rva007CBB30@@UBEXXZ" )
	BFME_TABLE_SLOT( materialPassClassSlot03, MaterialPassClass, "?bfmeGoTDB@@YAXXZ" )
};

Bfme5MaterialPass::Bfme5MaterialPass(int a, int b)
{
	m_bfme38 = a;
	m_bfme3c = b;
	m_bfme40 = 0;
	m_bfme44 = 0;
	++g_bfme5MatPassCount;
}

// Retail copies this member with ??0?$StringBase@D@@AAE@ABV0@@Z (0x00887B60),
// having inlined the one-line MultiplayerColorDefinition copy ctor away, so the
// member is a narrow string header and the copy has to be spelled through the
// base.  The base copy ctor is private, which is what mangles it AAE.
template <typename Char>
class StringBase
{
	friend class MultiplayerColorDefinition;
	StringBase( const StringBase<Char> &src );
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/MultiplayerSettings.h
class MultiplayerColorDefinition
{
public:
	MultiplayerColorDefinition(const MultiplayerColorDefinition &o)
	{
		((StringBase<char> *)this)->StringBase<char>::StringBase(
			*(const StringBase<char> *)&o );
	}

	int m_tooltipName;
};

class Bfme5ColorRecord
{
public:
	Bfme5ColorRecord(const Bfme5ColorRecord &o);
	virtual ~Bfme5ColorRecord();

	int m_bfme04;
	int m_bfme08;
	MultiplayerColorDefinition m_bfme0c;
	char m_bfme10;
};

Bfme5ColorRecord::Bfme5ColorRecord(const Bfme5ColorRecord &o)
	: m_bfme04(o.m_bfme04), m_bfme08(o.m_bfme08), m_bfme0c(o.m_bfme0c), m_bfme10(o.m_bfme10)
{
}

struct Bfme5ColorTriple
{
	MultiplayerColorDefinition m_bfmeColour;
	int m_bfme04;
	int m_bfme08;
};

class Bfme5TripleRecord
{
public:
	Bfme5TripleRecord(const int *p, const Bfme5ColorTriple &t);

	int m_bfme00;
	Bfme5ColorTriple m_bfme04;
};

Bfme5TripleRecord::Bfme5TripleRecord(const int *p, const Bfme5ColorTriple &t)
	: m_bfme00(*p), m_bfme04(t)
{
}
