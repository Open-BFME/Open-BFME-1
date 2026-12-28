// cl: /D_STLP_USE_STATIC_LIB
// stlport
#include <memory>

// Open-BFME5 conversions: bodies whose callees are already named.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva007E3AB0FixedAddress@@YAPAXXZ")() throw(...);
extern "C" void __identifier("?Rva0081C390Get@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva0081C5C0Count@@YAHXZ")() throw(...);
extern "C" void __identifier("?addVideo@VideoPlayer@@UAEXPAUVideo@@@Z")() throw(...);
extern "C" void __identifier("?bfmeDrainGM@BfmeThingGM@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeSlotAt@@YGPAVBfmeRecJD@@H@Z")() throw(...);
extern "C" void __identifier("?body@Rva0081C580Body@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?getSubTitleMgrForVideo@VideoPlayer@@UAEPAVSubtitleManager@@ABVAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?getVideo@VideoPlayer@@UAEPBUVideo@@VAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?init@VideoPlayer@@UAEXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?m@Gen_0081c330@@QAEXXZ")() throw(...);
extern "C" void __identifier("?method@Rva0081C360@@QAEXXZ")() throw(...);
extern "C" void __identifier("?method@Rva0081C370@@QAEXXZ")() throw(...);
extern "C" void __identifier("?method@Rva0081C380@@QAEXXZ")() throw(...);
extern "C" void __identifier("?method@Rva0081C7B0@@QAEPAVVideoStreamInterface@@VAsciiString@@H@Z")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?recomputeGroupSpeed@AIGroup@@QAEXXZ")() throw(...);
extern "C" void __identifier("?removeVideo@VideoPlayer@@UAEXPAUVideo@@@Z")() throw(...);
extern "C" void __identifier("?resetIfNeeded@Rva0081C340Object@@QAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2/texture.h
class TextureClass
{
public:
	void Release_Ref(void);

	int m_bfme00;
	unsigned short m_bfmeRefCount;
};

static void bfme5ReleaseTexture(TextureClass **pp)
{
	TextureClass *t = *pp;

	if (!t)
		return;

	t->Release_Ref();
	*pp = 0;
}

class Bfme5TextureHolderA
{
public:
	void bfmeDropTexture(void);

	char m_bfmePad[0x1c];
	TextureClass *m_bfmeTexture;
};

void Bfme5TextureHolderA::bfmeDropTexture(void)
{
	if (m_bfmeTexture)
		bfme5ReleaseTexture(&m_bfmeTexture);
}

class Bfme5TextureHolderB
{
public:
	void bfmeDropTexture(void);

	char m_bfmePad[0x1c];
	TextureClass *m_bfmeTexture;
};

void Bfme5TextureHolderB::bfmeDropTexture(void)
{
	if (m_bfmeTexture)
		bfme5ReleaseTexture(&m_bfmeTexture);
}

struct Bfme5IntNode
{
	Bfme5IntNode *m_bfmeNext;
	int m_bfmeValue;
};

Bfme5IntNode * __stdcall bfme5MakeIntNode(const int *v)
{
	Bfme5IntNode *n = (Bfme5IntNode *)_STL::__node_alloc<true, 0>::allocate(8);
	int *p = &n->m_bfmeValue;

	n->m_bfmeNext = 0;

	if (p)
		*p = *v;

	return n;
}

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/SubsystemInterface.h
class SubsystemInterface
{
public:
	SubsystemInterface(void);
	virtual ~SubsystemInterface();

	int m_name;
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	BFME_TABLE_SLOT( tableSlot02, SubsystemInterface, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, SubsystemInterface, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	virtual void tableSlot04() = 0;
	virtual void tableSlot05() = 0;
	BFME_TABLE_SLOT( tableSlot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot07, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

class Bfme5TripleSubsystem : public SubsystemInterface
{
public:
	Bfme5TripleSubsystem(int a, int b, int c);
	virtual ~Bfme5TripleSubsystem();

	int m_bfme08;
	int m_bfme0c;
	int m_bfme10;
	BFME_TABLE_SLOT( tableSlot01, SubsystemInterface, "?init@VideoPlayer@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, SubsystemInterface, "?resetIfNeeded@Rva0081C340Object@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, SubsystemInterface, "?method@Rva0081C360@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot09, SubsystemInterface, "?m@Gen_0081c330@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot10, SubsystemInterface, "?method@Rva0081C370@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot11, SubsystemInterface, "?method@Rva0081C380@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot12, SubsystemInterface, "?method@Rva0081C7B0@@QAEPAVVideoStreamInterface@@VAsciiString@@H@Z" )
	BFME_TABLE_SLOT( tableSlot13, SubsystemInterface, "?Rva0081C390Get@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot14, SubsystemInterface, "?bfmeDrainGM@BfmeThingGM@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot15, SubsystemInterface, "?addVideo@VideoPlayer@@UAEXPAUVideo@@@Z" )
	BFME_TABLE_SLOT( tableSlot16, SubsystemInterface, "?removeVideo@VideoPlayer@@UAEXPAUVideo@@@Z" )
	BFME_TABLE_SLOT( tableSlot17, SubsystemInterface, "?Rva0081C5C0Count@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot18, SubsystemInterface, "?bfmeSlotAt@@YGPAVBfmeRecJD@@H@Z" )
	BFME_TABLE_SLOT( tableSlot19, SubsystemInterface, "?getVideo@VideoPlayer@@UAEPBUVideo@@VAsciiString@@@Z" )
	BFME_TABLE_SLOT( tableSlot20, SubsystemInterface, "?Rva007E3AB0FixedAddress@@YAPAXXZ" )
	BFME_TABLE_SLOT( tableSlot21, SubsystemInterface, "?body@Rva0081C580Body@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot22, SubsystemInterface, "?getSubTitleMgrForVideo@VideoPlayer@@UAEPAVSubtitleManager@@ABVAsciiString@@@Z" )
	BFME_TABLE_SLOT( tableSlot23, SubsystemInterface, "?recomputeGroupSpeed@AIGroup@@QAEXXZ" )
};

Bfme5TripleSubsystem::Bfme5TripleSubsystem(int a, int b, int c)
{
	m_bfme08 = a;
	m_bfme0c = b;
	m_bfme10 = c;
}

struct Coord3D;

#include "../../Include/Common/Enums/CellShroudStatus.h"




// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/PartitionManager.h
class PartitionManager
{
public:
	CellShroudStatus getShroudStatusForPlayer(int player, const Coord3D *pos) const;
};

class ShroudManager;
extern ShroudManager *TheShroudManager;


class Bfme5ShroudedThing
{
public:
	char bfmeIsShrouded(int player);

	char m_bfmePad[0x48];
	int m_bfmePos;
};

char Bfme5ShroudedThing::bfmeIsShrouded(int player)
{
	if ((*reinterpret_cast<PartitionManager **>(&TheShroudManager)) &&
	    (*reinterpret_cast<PartitionManager **>(&TheShroudManager))->getShroudStatusForPlayer(player, (const Coord3D *)&m_bfmePos) >= 1)
		return 1;

	return 0;
}

struct Bfme5Link
{
	Bfme5Link *m_bfmeNext;
	Bfme5Link *m_bfmePrev;
	void *m_bfmeValue;
};

struct Bfme5LinkHead
{
	Bfme5Link *m_bfmeNode;
};

class Bfme5LinkPusher
{
public:
	void bfmePushBack(void *x);

	char m_bfmePad[0x10];
	Bfme5LinkHead *m_bfmeList;
};

void Bfme5LinkPusher::bfmePushBack(void *x)
{
	Bfme5Link *pos = m_bfmeList->m_bfmeNode;
	Bfme5Link *n = (Bfme5Link *)_STL::__node_alloc<true, 0>::allocate(0x0c);
	void **p = &n->m_bfmeValue;

	if (p)
		*p = x;

	Bfme5Link *prev = pos->m_bfmePrev;

	n->m_bfmeNext = pos;
	n->m_bfmePrev = prev;
	prev->m_bfmeNext = n;
	pos->m_bfmePrev = n;
}

struct Bfme5Pair8
{
	Bfme5Pair8(void);
	~Bfme5Pair8();

	int m_bfme00;
	int m_bfme04;
};

class Bfme5PairArray
{
public:
	Bfme5PairArray(void);

	int m_bfme00;
	int m_bfme04;
	Bfme5Pair8 *m_bfme08;
	Bfme5Pair8 m_bfmeArray[2];
};

Bfme5PairArray::Bfme5PairArray(void)
	: m_bfme00(0), m_bfme04(0), m_bfme08(m_bfmeArray)
{
}

// retail 0x012F9D28: the shader texture-handle table (BfmeHandleCX[8]),
// defined by Rva00C6C520StaticInit.cpp. Declared by its defining name so the
// object references the real symbol; the table's 4-byte slots are addressed
// through the TextureClass view this TU actually uses.
class BfmeHandleCX;
extern BfmeHandleCX g_bfmeTableDU[8];

void __cdecl bfme5SetTextureSlot(int i, TextureClass **src)
{
	TextureClass **slot = &((TextureClass **)&g_bfmeTableDU)[i];
	TextureClass *t = *src;

	if (t)
		++t->m_bfmeRefCount;

	TextureClass *old = *slot;

	if (old)
		old->Release_Ref();

	*slot = *src;
}

extern void *g_bfme5DetachVtable;

struct Bfme5DetachSink
{
	char m_bfmePad[0x1dc];
	int m_bfme1dc;
};

class Bfme5Detachable
{
public:
	void *bfmeDestroy(int flags);

	void *m_bfmeVptr;
	int m_bfme04;
	Bfme5DetachSink *m_bfmeSink;
};

void *Bfme5Detachable::bfmeDestroy(int flags)
{
	m_bfmeVptr = &g_bfme5DetachVtable;

	Bfme5DetachSink *o = m_bfmeSink;

	if (o) {
		o->m_bfme1dc = m_bfme04;
		m_bfmeSink = 0;
	}

	if (flags & 1)
		operator delete(this);

	return this;
}

class Bfme5TextureArray
{
public:
	void bfmeSetSlot(int i, TextureClass **src);

	char m_bfmePad[0x24];
	TextureClass **m_bfmeSlots;
};

void Bfme5TextureArray::bfmeSetSlot(int i, TextureClass **src)
{
	TextureClass **slot = &m_bfmeSlots[i];
	TextureClass *t = *src;

	if (t)
		++t->m_bfmeRefCount;

	TextureClass *old = *slot;

	if (old)
		old->Release_Ref();

	*slot = *src;
}
