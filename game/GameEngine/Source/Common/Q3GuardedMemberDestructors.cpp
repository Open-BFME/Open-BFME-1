// cl: /EHsc
// Twelve destructors of the same shape, over TWO base classes and four member
// types.
//
// WHAT THE BYTES SHOW.  A __thiscall with no stack arguments, wrapped in an
// SEH frame (`push -1` / `push <funcinfo>` / fs:[0] chain) and NOT returning
// `this` in eax -- which is what separates it from a constructor, since MSVC
// ends every constructor with `mov eax,<this>`.  Between the frame set-up and
// the teardown:
//
//     [this]      = <vftable A>          // this class's vptr
//     ecx         = this + OFFSET
//     ehState     = 0
//     call <a __thiscall taking nothing> // the member's destructor
//     [this]      = <vftable B>          // the BASE's vptr
//
// Setting the vptr, destroying a sub-object, then setting the vptr AGAIN to a
// different value is the destructor sequence: derived vptr on entry, member
// destroyed, base vptr restored by the base destructor -- which is inlined here
// and consists of nothing but that store.  The EH state exists because the
// member's destructor can throw and the base still has to be unwound.
//
// The SEH frame is not optional and not a scheduling choice: this TU carries
// `/EHsc`, and without it the same source tail-jumps in fourteen bytes.  The
// base destructor must be USER-DECLARED and inline-empty -- give the base no
// destructor at all and the second vptr store disappears along with the whole
// frame.
//
// THREE AXES, AND THE GRID IS UNEVEN ON PURPOSE.  The derived vftable is
// distinct in all twelve.  The BASE vftable takes only two values, splitting the
// twelve into a group of six and a group of six.  The member offset takes five
// values (0x08, 0x20, 0x2C, 0x3C, 0x44) and the member destructor four
// (0x005CE820, 0x000658A0, 0x00887940, 0x0089C900).  Offset and destructor do
// NOT track each other -- 0x00887940 turns up at 0x08, 0x20 and 0x44 -- so they
// are genuinely independent axes rather than one axis read twice.
//
// A base whose vptr is at 0 and whose member sits at 0x08 in one derived class
// and 0x44 in another is still ONE base: the extra room belongs to the DERIVED
// class, ahead of its member.  Eight bytes is therefore the base's size, and the
// padding is modelled where the bytes put it.
//
// IDENTITY IS NOT RECOVERED.  Every name is address-derived.  The vftable and
// EH-funcinfo operands are DIR32 sites filled from retail; what they establish
// is only the COUNT of distinct classes -- twelve derived, two base -- which is
// why they are modelled as twelve and two rather than collapsed.  Member
// destructor pins are address-derived and additive.
//
// WHAT THE BYTES CANNOT DECIDE.  How many virtuals any of these declare; what
// the derived classes hold in the space before their member; and whether the
// four member types are related to each other.

struct Q3EhMember000658A0 { ~Q3EhMember000658A0(); };
struct Q3EhMember005CE820 { ~Q3EhMember005CE820(); };
struct Q3EhMember00887940 { ~Q3EhMember00887940(); };
struct Q4Sub00C9CC70 { ~Q4Sub00C9CC70(); };

#define BFME_EH_BASE( NAME )                                                  \
	struct NAME                                                               \
	{                                                                         \
		virtual void slot();                                                  \
		int m_word;                                                           \
		~NAME() {}                                                            \
	};

BFME_EH_BASE( Q3EhBaseOne )
#include "../../Include/Common/bfme_table_slot.h"
// Bodies in the retail tables, read slot by slot.  Slots 3 and 4 of the base table
// at 0x01135D68 hold __purecall (0x0088C500).
extern "C" void __identifier( "?bfmeBump@Gen_008991B0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?release@Rva00899560Value@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva00891810Object@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?value@Rva00891830False@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?value@Rva00891840Zero@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?value@Rva00891850Zero@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?body@Rva00891860Body@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?value@Rva00891870False@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?Init@CComModule@@QAEJPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?returnFalse@Rva00891890Object@@QAE_NHHH@Z" )() throw( ... );
extern "C" void __identifier( "?apply@Rva008918A0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "??_GMemoryPoolObject@@MAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?Rva008918B0Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva008918C0Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeBump@Gen_00899DA0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeRelease99DD0@Rva00899DD0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?next@Rva00899D70@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGo929D@BfmeThing929D@@QAEHH@Z" )() throw( ... );
extern "C" void __identifier( "?rva00899D60@Rva89ACB0Holder@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva00899D40@Rva89ACB0Holder@@QAEPAXXZ" )() throw( ... );
extern "C" void __identifier( "?value@Rva00899D50True@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "??_GRva00899E80HeaderedDeleting@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGo1035B@BfmeB1035@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0089A360Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0089A370Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0089A3C0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0089A3D0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?value@Rva0089A3B0True@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?field@Rva0089A390FieldAddress@@QAEPAHXZ" )() throw( ... );
extern "C" void __identifier( "?value@Rva0089A3A0True@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?CachedCallbackLookup008A6440@@YGPAVRva008A4630Item@@PAXPBUString008A6440@@@Z" )() throw( ... );
extern "C" void __identifier( "??_GRva0089A3E0HeaderedDeleting@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0089A380@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0089A5E0Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0089A5F0Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0089A640@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0089A650@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?value@Rva0089A630True@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?field@Rva0089A610FieldAddress@@QAEPAHXZ" )() throw( ... );
extern "C" void __identifier( "?value@Rva0089A620True@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva008A7270@@YGPAXPAXPAPAX@Z" )() throw( ... );
extern "C" void __identifier( "??_GRva0089A660HeaderedDeleting@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0089A600@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0089A920Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0089A930Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0089A980@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0089A990@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?value@Rva0089A970True@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?field@Rva0089A950FieldAddress@@QAEPAHXZ" )() throw( ... );
extern "C" void __identifier( "?value@Rva0089A960True@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "??_GRva0089A9A0HeaderedDeleting@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0089A940@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0089AAC0Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0089AAD0Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0089AB20@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0089AB30@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?value@Rva0089AB10True@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?field@Rva0089AAF0FieldAddress@@QAEPAHXZ" )() throw( ... );
extern "C" void __identifier( "?value@Rva0089AB00True@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?method@Rva008A6390@@QAEPAVAptValue@@PAXPAVBfmeStrVKI@@@Z" )() throw( ... );
extern "C" void __identifier( "??_GRva0089AB40HeaderedDeleting@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0089AAE0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva008CBD50@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva008CBD60@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?value@Rva008CBD20True@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?field@Rva008CBD30FieldAddress@@QAEPAHXZ" )() throw( ... );
extern "C" void __identifier( "?value@Rva008CBD40True@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "??_GRva008CBD70HeaderedDeleting@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva008CBD10@@QAEXXZ" )() throw( ... );

struct Q3EhBaseTwo
{
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( slot00, Q3EhBaseTwo, "?bfmeBump@Gen_008991B0@@QAEXXZ" )
	BFME_TABLE_SLOT( slot01, Q3EhBaseTwo, "?release@Rva00899560Value@@UAEXXZ" )
	BFME_TABLE_SLOT( slot02, Q3EhBaseTwo, "?invoke@Rva00891810Object@@QAEXXZ" )
	virtual void slot03() = 0;
	virtual void slot04() = 0;
	BFME_TABLE_SLOT( slot05, Q3EhBaseTwo, "?value@Rva00891830False@@QBE_NXZ" )
	BFME_TABLE_SLOT( slot06, Q3EhBaseTwo, "?value@Rva00891840Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( slot07, Q3EhBaseTwo, "?value@Rva00891850Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( slot08, Q3EhBaseTwo, "?body@Rva00891860Body@@QAEXH@Z" )
	BFME_TABLE_SLOT( slot09, Q3EhBaseTwo, "?value@Rva00891870False@@QBE_NXZ" )
	BFME_TABLE_SLOT( slot10, Q3EhBaseTwo, "?Init@CComModule@@QAEJPAX0@Z" )
	BFME_TABLE_SLOT( slot11, Q3EhBaseTwo, "?returnFalse@Rva00891890Object@@QAE_NHHH@Z" )
	BFME_TABLE_SLOT( slot12, Q3EhBaseTwo, "?apply@Rva008918A0@@QAEXXZ" )
	BFME_TABLE_SLOT( slot13, Q3EhBaseTwo, "??_GMemoryPoolObject@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( slot14, Q3EhBaseTwo, "?Rva008918B0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( slot15, Q3EhBaseTwo, "?Rva008918C0Noop@@YAXXZ" )
	int m_word;
	~Q3EhBaseTwo() {}
};

#define BFME_EH_DTOR_PADDED( NAME, BASE, MEMBER, OFFSET )                     \
	struct NAME##Object : public BASE                                         \
	{                                                                         \
		char m_lead[ OFFSET - 8 ];                                            \
		MEMBER m_sub;                                                         \
		virtual void slot();                                                  \
		~NAME##Object();                                                      \
	};                                                                        \
	NAME##Object::~NAME##Object() {}

#define BFME_EH_DTOR_TIGHT( NAME, BASE, MEMBER )                              \
	struct NAME##Object : public BASE                                         \
	{                                                                         \
		MEMBER m_sub;                                                         \
		virtual void slot();                                                  \
		~NAME##Object();                                                      \
	};                                                                        \
	NAME##Object::~NAME##Object() {}

// Address-only views of the two already referenced table starts.
extern "C" unsigned int __identifier("??_7ParticleInfo@@6B@");
// Opaque observed prefix, not a recovered full ParticleInfo object layout.
struct __declspec(novtable) Rva005CE890Object
{
    virtual void slot();
    int m_word;
    char m_lead[0x3C - 8];
    unsigned char m_at3C;
    ~Rva005CE890Object();
};
// Local EH carrier models only the observed base-vptr cleanup, both on normal
// exit and when the known member destructor throws. It is not an engine class.
struct Rva005CE890BaseGuard
{
    Rva005CE890Object *m_object;
    __declspec(dllimport) __forceinline Rva005CE890BaseGuard(Rva005CE890Object *object) : m_object(object)
    {
        *(unsigned int *)object = (unsigned int)&__identifier("??_7ParticleInfo@@6B@");
    }
    __forceinline ~Rva005CE890BaseGuard()
    {
        ((Q3EhBaseOne *)m_object)->~Q3EhBaseOne();
    }
};
Rva005CE890Object::~Rva005CE890Object()
{
    Rva005CE890BaseGuard guard(this);
    ((Q3EhMember005CE820 *)((char *)this + 0x3C))->~Q3EhMember005CE820();
}
BFME_EH_DTOR_TIGHT( Rva00750440, Q3EhBaseOne, Q3EhMember00887940 )
BFME_EH_DTOR_PADDED( Rva007579F0, Q3EhBaseOne, Q3EhMember000658A0, 0x2C )
BFME_EH_DTOR_PADDED( Rva007587E0, Q3EhBaseOne, Q3EhMember00887940, 0x44 )
BFME_EH_DTOR_TIGHT( Rva00759480, Q3EhBaseOne, Q3EhMember00887940 )
BFME_EH_DTOR_PADDED( Rva0077D490, Q3EhBaseOne, Q3EhMember00887940, 0x20 )
// Table 0x011360E8.
struct Rva00899EB0Object : public Q3EhBaseTwo
{
	Q4Sub00C9CC70 m_sub;
	BFME_TABLE_SLOT( slot00, Q3EhBaseTwo, "?bfmeBump@Gen_00899DA0@@QAEXXZ" )
	BFME_TABLE_SLOT( slot01, Q3EhBaseTwo, "?bfmeRelease99DD0@Rva00899DD0@@QAEXXZ" )
	BFME_TABLE_SLOT( slot03, Q3EhBaseTwo, "?next@Rva00899D70@@QAEHXZ" )
	BFME_TABLE_SLOT( slot04, Q3EhBaseTwo, "?bfmeGo929D@BfmeThing929D@@QAEHH@Z" )
	BFME_TABLE_SLOT( slot05, Q3EhBaseTwo, "?rva00899D60@Rva89ACB0Holder@@QAE_NXZ" )
	BFME_TABLE_SLOT( slot06, Q3EhBaseTwo, "?rva00899D40@Rva89ACB0Holder@@QAEPAXXZ" )
	BFME_TABLE_SLOT( slot09, Q3EhBaseTwo, "?value@Rva00899D50True@@QBE_NXZ" )
	BFME_TABLE_SLOT( slot13, Q3EhBaseTwo, "??_GRva00899E80HeaderedDeleting@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( slot15, Q3EhBaseTwo, "?bfmeGo1035B@BfmeB1035@@QAEXXZ" )
	~Rva00899EB0Object();
};
Rva00899EB0Object::~Rva00899EB0Object() {}
// Table 0x011361F8.
struct Rva0089A410Object : public Q3EhBaseTwo
{
	Q4Sub00C9CC70 m_sub;
	BFME_TABLE_SLOT( slot00, Q3EhBaseTwo, "?Rva0089A360Noop@@YAXXZ" )
	BFME_TABLE_SLOT( slot01, Q3EhBaseTwo, "?Rva0089A370Noop@@YAXXZ" )
	BFME_TABLE_SLOT( slot03, Q3EhBaseTwo, "?invoke@Rva0089A3C0@@QAEXXZ" )
	BFME_TABLE_SLOT( slot04, Q3EhBaseTwo, "?invoke@Rva0089A3D0@@QAEXXZ" )
	BFME_TABLE_SLOT( slot05, Q3EhBaseTwo, "?value@Rva0089A3B0True@@QBE_NXZ" )
	BFME_TABLE_SLOT( slot06, Q3EhBaseTwo, "?field@Rva0089A390FieldAddress@@QAEPAHXZ" )
	BFME_TABLE_SLOT( slot09, Q3EhBaseTwo, "?value@Rva0089A3A0True@@QBE_NXZ" )
	BFME_TABLE_SLOT( slot10, Q3EhBaseTwo, "?CachedCallbackLookup008A6440@@YGPAVRva008A4630Item@@PAXPBUString008A6440@@@Z" )
	BFME_TABLE_SLOT( slot13, Q3EhBaseTwo, "??_GRva0089A3E0HeaderedDeleting@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( slot15, Q3EhBaseTwo, "?invoke@Rva0089A380@@QAEXXZ" )
	~Rva0089A410Object();
};
Rva0089A410Object::~Rva0089A410Object() {}
// Table 0x01136288.
struct Rva0089A690Object : public Q3EhBaseTwo
{
	Q4Sub00C9CC70 m_sub;
	BFME_TABLE_SLOT( slot00, Q3EhBaseTwo, "?Rva0089A5E0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( slot01, Q3EhBaseTwo, "?Rva0089A5F0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( slot03, Q3EhBaseTwo, "?invoke@Rva0089A640@@QAEXXZ" )
	BFME_TABLE_SLOT( slot04, Q3EhBaseTwo, "?invoke@Rva0089A650@@QAEXXZ" )
	BFME_TABLE_SLOT( slot05, Q3EhBaseTwo, "?value@Rva0089A630True@@QBE_NXZ" )
	BFME_TABLE_SLOT( slot06, Q3EhBaseTwo, "?field@Rva0089A610FieldAddress@@QAEPAHXZ" )
	BFME_TABLE_SLOT( slot09, Q3EhBaseTwo, "?value@Rva0089A620True@@QBE_NXZ" )
	BFME_TABLE_SLOT( slot10, Q3EhBaseTwo, "?rva008A7270@@YGPAXPAXPAPAX@Z" )
	BFME_TABLE_SLOT( slot13, Q3EhBaseTwo, "??_GRva0089A660HeaderedDeleting@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( slot15, Q3EhBaseTwo, "?invoke@Rva0089A600@@QAEXXZ" )
	~Rva0089A690Object();
};
Rva0089A690Object::~Rva0089A690Object() {}
// Table 0x01136308.
struct Rva0089A9D0Object : public Q3EhBaseTwo
{
	Q4Sub00C9CC70 m_sub;
	BFME_TABLE_SLOT( slot00, Q3EhBaseTwo, "?Rva0089A920Noop@@YAXXZ" )
	BFME_TABLE_SLOT( slot01, Q3EhBaseTwo, "?Rva0089A930Noop@@YAXXZ" )
	BFME_TABLE_SLOT( slot03, Q3EhBaseTwo, "?invoke@Rva0089A980@@QAEXXZ" )
	BFME_TABLE_SLOT( slot04, Q3EhBaseTwo, "?invoke@Rva0089A990@@QAEXXZ" )
	BFME_TABLE_SLOT( slot05, Q3EhBaseTwo, "?value@Rva0089A970True@@QBE_NXZ" )
	BFME_TABLE_SLOT( slot06, Q3EhBaseTwo, "?field@Rva0089A950FieldAddress@@QAEPAHXZ" )
	BFME_TABLE_SLOT( slot09, Q3EhBaseTwo, "?value@Rva0089A960True@@QBE_NXZ" )
	BFME_TABLE_SLOT( slot13, Q3EhBaseTwo, "??_GRva0089A9A0HeaderedDeleting@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( slot15, Q3EhBaseTwo, "?invoke@Rva0089A940@@QAEXXZ" )
	~Rva0089A9D0Object();
};
Rva0089A9D0Object::~Rva0089A9D0Object() {}
// Table 0x01136348.
struct Rva0089AB70Object : public Q3EhBaseTwo
{
	Q4Sub00C9CC70 m_sub;
	BFME_TABLE_SLOT( slot00, Q3EhBaseTwo, "?Rva0089AAC0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( slot01, Q3EhBaseTwo, "?Rva0089AAD0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( slot03, Q3EhBaseTwo, "?invoke@Rva0089AB20@@QAEXXZ" )
	BFME_TABLE_SLOT( slot04, Q3EhBaseTwo, "?invoke@Rva0089AB30@@QAEXXZ" )
	BFME_TABLE_SLOT( slot05, Q3EhBaseTwo, "?value@Rva0089AB10True@@QBE_NXZ" )
	BFME_TABLE_SLOT( slot06, Q3EhBaseTwo, "?field@Rva0089AAF0FieldAddress@@QAEPAHXZ" )
	BFME_TABLE_SLOT( slot09, Q3EhBaseTwo, "?value@Rva0089AB00True@@QBE_NXZ" )
	BFME_TABLE_SLOT( slot10, Q3EhBaseTwo, "?method@Rva008A6390@@QAEPAVAptValue@@PAXPAVBfmeStrVKI@@@Z" )
	BFME_TABLE_SLOT( slot13, Q3EhBaseTwo, "??_GRva0089AB40HeaderedDeleting@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( slot15, Q3EhBaseTwo, "?invoke@Rva0089AAE0@@QAEXXZ" )
	~Rva0089AB70Object();
};
Rva0089AB70Object::~Rva0089AB70Object() {}
// Table 0x011372C0.
struct Rva008CBDA0Object : public Q3EhBaseTwo
{
	Q4Sub00C9CC70 m_sub;
	BFME_TABLE_SLOT( slot03, Q3EhBaseTwo, "?invoke@Rva008CBD50@@QAEXXZ" )
	BFME_TABLE_SLOT( slot04, Q3EhBaseTwo, "?invoke@Rva008CBD60@@QAEXXZ" )
	BFME_TABLE_SLOT( slot05, Q3EhBaseTwo, "?value@Rva008CBD20True@@QBE_NXZ" )
	BFME_TABLE_SLOT( slot06, Q3EhBaseTwo, "?field@Rva008CBD30FieldAddress@@QAEPAHXZ" )
	BFME_TABLE_SLOT( slot09, Q3EhBaseTwo, "?value@Rva008CBD40True@@QBE_NXZ" )
	BFME_TABLE_SLOT( slot13, Q3EhBaseTwo, "??_GRva008CBD70HeaderedDeleting@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( slot15, Q3EhBaseTwo, "?invoke@Rva008CBD10@@QAEXXZ" )
	~Rva008CBDA0Object();
};
Rva008CBDA0Object::~Rva008CBDA0Object() {}
