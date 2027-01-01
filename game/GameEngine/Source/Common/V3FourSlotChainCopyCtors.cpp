// cl: /EHs-c-
// Four __thiscall copy constructors, 126 to 156 bytes, one level below
// V3HeadNodeCopyCtors.cpp with the head INLINED instead of called.  Retail
// (the four differ only in one vftable and in how many trailing dwords they
// copy):
//
//     push esi ; push edi ; mov edi,[esp+0xC] ; mov esi,ecx
//     lea eax,[edi+4] ; push eax ; lea ecx,[esi+4]
//     mov [esi],     0x0111126C          ; the head's own vptr
//     call 0x005C2170                    ; the list node's copy constructor
//     mov ecx,[edi+0x10] ; mov [esi+0x10],ecx     ; the head's int
//     mov [esi+0x14],0x0110F9AC          ; second base's own vptr
//     mov [esi+0x18],0x011106F4          ; third base's own vptr
//     mov [esi],     0x0111182C          ; the MIDDLE class's three
//     mov [esi+0x14],0x01111828
//     mov [esi+0x18],0x01111824
//     mov [esi+0x1C],0x0110F980          ; fourth base's own vptr
//     mov dl,[edi+0x20] ; mov [esi+0x20],dl       ; its one byte
//     mov [esi+0x1C],<FOURTH BASE VFTABLE>        ; the varying one
//     <N dwords copied from edi+0x24 to esi+0x24>
//     pop edi
//     mov [esi],     <DERIVED VFTABLE 0>
//     mov [esi+0x14],<DERIVED VFTABLE 0x14>
//     mov [esi+0x18],<DERIVED VFTABLE 0x18>
//     mov [esi+0x1C],<DERIVED VFTABLE 0x1C>
//     mov eax,esi ; pop esi ; ret 4
//
// WHAT THE BYTES SHOW.  Four polymorphic slots -- 0, 0x14, 0x18 and 0x1C -- and
// each is written THREE times: once by the subobject that owns it, once by a
// middle class, once by the class being constructed.  The first three writes of
// the middle round land together; the 0x1C one lands later, after the byte copy,
// because the subobject at 0x1C is constructed after the ones below it and
// carries its own two-level chain.
//
// THE HEAD IS INLINED HERE.  V3HeadNodeCopyCtors.cpp landed nine bodies that
// call this head's copy constructor out of line; these four contain it: the
// same vptr 0x0111126C, the same call to the node's copy constructor at
// 0x005C2170, the same int at +0x10, and the same 0x14 width.  Its second base
// is that file's V3Vt0110F9AC.  So the two readings agree and this one sees one
// level deeper.
//
// THE SUBOBJECT AT 0x1C IS A BASE AND ITS FIELDS ARE SCALARS.  Its address is
// never materialised -- the byte comes from a bare [edi+0x20] with no
// null-propagating test/je/lea/jmp/xor -- because every field it copies is a
// scalar and MSVC folds the base adjustment into each displacement.  That check
// only survives when the converted pointer has to exist, which is what happens
// when the base's own members are class types (V3ThirdBaseInlineCopyCtors.cpp)
// or when it is passed to a call (V3ChainedCopyCtorsWithSecondBase.cpp).  Its
// vptr being re-stamped at the end by the most derived class is what makes it a
// base rather than a member: a member's vptr is written once, by the member.
//
// FOUR VARYING FIELDS PICK OUT FOUR CLASSES: the 0x1C vftable of the inner
// class and the derived quadruple both differ per row, and the trailing dword
// count runs 6, 3, 1 and 5 -- so no two rows are the same type.
//
// IDENTITY IS NOT RECOVERED.  Names come from addresses; the vftable dwords are
// DIR32 sites the gate takes from the target.

#include "../../Include/Common/ScalarTypes.h"
#include "../../Include/Common/bfme_table_slot.h"

extern "C" void __identifier("??_GBfmeHolderCU@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_G?$DefaultParticleModule@$04@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?get@Rva005E3350Bool@@QBE_NXZ")() throw(...);
extern "C" void __identifier("??_EEmissionVolumeInfo@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ")() throw(...);
extern "C" void __identifier("?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ")() throw(...);
extern "C" void __identifier("?DoXfer@EmissionVolumeInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")() throw(...);
extern "C" void __identifier("??_ELineEmissionVolumeInfo@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GBoxEmissionVolumeInfo@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_ESphereEmissionVolumeInfo@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_ECylinderEmissionVolumeInfo@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GLineEmissionVolumeModule@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E3540Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005F9890@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?bfmePlotBounds1283@BfmeA1283@@QAEXUBfmeVec1283@@@Z")() throw(...);
extern "C" void __identifier("?get@Rva005E3550Bool@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?getPosition@LineEmissionVolumeModule@FXParticleSystem@@UAE?AVCoord3D@@MMMM@Z")() throw(...);
extern "C" void __identifier("?getVelocity@LineEmissionVolumeModule@FXParticleSystem@@UAE?AVCoord3D@@PBV3@MM@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005E3560@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E3570@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("??_GBoxEmissionVolumeModule@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E3660Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005F8670@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?Rva005F8770Draw@Rva005F8770BoxCallbackView@@UAEXMMM@Z")() throw(...);
extern "C" void __identifier("?Rva005F8890Sample@Rva005F8890BoxEmissionVolumeModule@FXParticleSystem@@UAE?AURva005F8890Coord3D@2@IIII@Z")() throw(...);
extern "C" void __identifier("?Rva005F86C0Velocity@Rva005F86C0BoxCallbackView@@UAE?AVRva005F86C0Coord3D@@PBV2@MI@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005E3670@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E3680@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("??_GSphereEmissionVolumeModule@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E3760Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FA8D0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?bfmeDraw1257@BfmeA1257@@QAEXUBfmeVec1257@@@Z")() throw(...);
extern "C" void __identifier("?getPosition@SphereEmissionVolumeModule@FXParticleSystem@@UAE?AVCoord3D@@MMMM@Z")() throw(...);
extern "C" void __identifier("?getVelocity@SphereEmissionVolumeModule@FXParticleSystem@@UAE?AVCoord3D@@PBV3@MM@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005E3770@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E3780@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("??_GCylinderEmissionVolumeModule@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E3880Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005F9380@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?bfmeDraw1253@BfmeA1253@@QAEXUBfmeVec1253@@@Z")() throw(...);
extern "C" void __identifier("?getPosition@CylinderEmissionVolumeModule@FXParticleSystem@@QAE?AUCoord3D@2@MMMM@Z")() throw(...);
extern "C" void __identifier("?Rva005F93F0CylinderCallback@Rva005F93F0CylinderCallbackView@FXParticleSystem@@UAE?AURva005F93F0Coord3D@2@PBURva005F93F0Input@2@MI@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005E3890@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E38A0@@WBM@AEXXZ")() throw(...);

#define V3Inner0111098C_SLOTS \
	BFME_TABLE_SLOT( t0, V3Vt0110F980, "??_ELineEmissionVolumeInfo@FXParticleSystem@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( t1, V3Vt0110F980, "?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( t2, V3Vt0110F980, "?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( t3, V3Vt0110F980, "?DoXfer@EmissionVolumeInfo@FXParticleSystem@@UAEXAAVXfer@@@Z" )

#define V3Inner011109CC_SLOTS \
	BFME_TABLE_SLOT( t0, V3Vt0110F980, "??_GBoxEmissionVolumeInfo@FXParticleSystem@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( t1, V3Vt0110F980, "?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( t2, V3Vt0110F980, "?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( t3, V3Vt0110F980, "?DoXfer@EmissionVolumeInfo@FXParticleSystem@@UAEXAAVXfer@@@Z" )

#define V3Inner01110A0C_SLOTS \
	BFME_TABLE_SLOT( t0, V3Vt0110F980, "??_ESphereEmissionVolumeInfo@FXParticleSystem@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( t1, V3Vt0110F980, "?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( t2, V3Vt0110F980, "?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( t3, V3Vt0110F980, "?DoXfer@EmissionVolumeInfo@FXParticleSystem@@UAEXAAVXfer@@@Z" )

#define V3Inner01110A4C_SLOTS \
	BFME_TABLE_SLOT( t0, V3Vt0110F980, "??_ECylinderEmissionVolumeInfo@FXParticleSystem@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( t1, V3Vt0110F980, "?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( t2, V3Vt0110F980, "?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( t3, V3Vt0110F980, "?DoXfer@EmissionVolumeInfo@FXParticleSystem@@UAEXAAVXfer@@@Z" )

#define Rva005ED9C0_SLOTS \
	BFME_TABLE_SLOT( head0, V3NodeHead, "??_GLineEmissionVolumeModule@FXParticleSystem@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( head1, V3NodeHead, "?Rva005E3540Noop@@YAXXZ" ) \
	virtual void head2() = 0; \
	BFME_TABLE_SLOT( head3, V3NodeHead, "?bfmeSeed@Gen_005F9890@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( head4, V3NodeHead, "?bfmePlotBounds1283@BfmeA1283@@QAEXUBfmeVec1283@@@Z" ) \
	BFME_TABLE_SLOT( head5, V3NodeHead, "?get@Rva005E3550Bool@@QBE_NXZ" ) \
	BFME_TABLE_SLOT( head6, V3NodeHead, "?getPosition@LineEmissionVolumeModule@FXParticleSystem@@UAE?AVCoord3D@@MMMM@Z" ) \
	BFME_TABLE_SLOT( m0, V3Vt011106F4, "?getVelocity@LineEmissionVolumeModule@FXParticleSystem@@UAE?AVCoord3D@@PBV3@MM@Z" ) \
	BFME_TABLE_SLOT( t0, V3Vt0110F980, "?handle@Rva005E3560@@WBM@AEXXZ" ) \
	BFME_TABLE_SLOT( t1, V3Vt0110F980, "?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( t2, V3Vt0110F980, "?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( t3, V3Vt0110F980, "?handle@Rva005E3570@@WBM@AEXXZ" )

#define Rva005EDB50_SLOTS \
	BFME_TABLE_SLOT( head0, V3NodeHead, "??_GBoxEmissionVolumeModule@FXParticleSystem@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( head1, V3NodeHead, "?Rva005E3660Noop@@YAXXZ" ) \
	virtual void head2() = 0; \
	BFME_TABLE_SLOT( head3, V3NodeHead, "?bfmeSeed@Gen_005F8670@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( head4, V3NodeHead, "?Rva005F8770Draw@Rva005F8770BoxCallbackView@@UAEXMMM@Z" ) \
	BFME_TABLE_SLOT( head5, V3NodeHead, "?get@Rva005E3350Bool@@QBE_NXZ" ) \
	BFME_TABLE_SLOT( head6, V3NodeHead, "?Rva005F8890Sample@Rva005F8890BoxEmissionVolumeModule@FXParticleSystem@@UAE?AURva005F8890Coord3D@2@IIII@Z" ) \
	BFME_TABLE_SLOT( m0, V3Vt011106F4, "?Rva005F86C0Velocity@Rva005F86C0BoxCallbackView@@UAE?AVRva005F86C0Coord3D@@PBV2@MI@Z" ) \
	BFME_TABLE_SLOT( t0, V3Vt0110F980, "?handle@Rva005E3670@@WBM@AEXXZ" ) \
	BFME_TABLE_SLOT( t1, V3Vt0110F980, "?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( t2, V3Vt0110F980, "?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( t3, V3Vt0110F980, "?handle@Rva005E3680@@WBM@AEXXZ" )

#define Rva005EDCC0_SLOTS \
	BFME_TABLE_SLOT( head0, V3NodeHead, "??_GSphereEmissionVolumeModule@FXParticleSystem@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( head1, V3NodeHead, "?Rva005E3760Noop@@YAXXZ" ) \
	virtual void head2() = 0; \
	BFME_TABLE_SLOT( head3, V3NodeHead, "?bfmeSeed@Gen_005FA8D0@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( head4, V3NodeHead, "?bfmeDraw1257@BfmeA1257@@QAEXUBfmeVec1257@@@Z" ) \
	BFME_TABLE_SLOT( head5, V3NodeHead, "?get@Rva005E3350Bool@@QBE_NXZ" ) \
	BFME_TABLE_SLOT( head6, V3NodeHead, "?getPosition@SphereEmissionVolumeModule@FXParticleSystem@@UAE?AVCoord3D@@MMMM@Z" ) \
	BFME_TABLE_SLOT( m0, V3Vt011106F4, "?getVelocity@SphereEmissionVolumeModule@FXParticleSystem@@UAE?AVCoord3D@@PBV3@MM@Z" ) \
	BFME_TABLE_SLOT( t0, V3Vt0110F980, "?handle@Rva005E3770@@WBM@AEXXZ" ) \
	BFME_TABLE_SLOT( t1, V3Vt0110F980, "?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( t2, V3Vt0110F980, "?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( t3, V3Vt0110F980, "?handle@Rva005E3780@@WBM@AEXXZ" )

#define Rva005EDE20_SLOTS \
	BFME_TABLE_SLOT( head0, V3NodeHead, "??_GCylinderEmissionVolumeModule@FXParticleSystem@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( head1, V3NodeHead, "?Rva005E3880Noop@@YAXXZ" ) \
	virtual void head2() = 0; \
	BFME_TABLE_SLOT( head3, V3NodeHead, "?bfmeSeed@Gen_005F9380@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( head4, V3NodeHead, "?bfmeDraw1253@BfmeA1253@@QAEXUBfmeVec1253@@@Z" ) \
	BFME_TABLE_SLOT( head5, V3NodeHead, "?get@Rva005E3350Bool@@QBE_NXZ" ) \
	BFME_TABLE_SLOT( head6, V3NodeHead, "?getPosition@CylinderEmissionVolumeModule@FXParticleSystem@@QAE?AUCoord3D@2@MMMM@Z" ) \
	BFME_TABLE_SLOT( m0, V3Vt011106F4, "?Rva005F93F0CylinderCallback@Rva005F93F0CylinderCallbackView@FXParticleSystem@@UAE?AURva005F93F0Coord3D@2@PBURva005F93F0Input@2@MI@Z" ) \
	BFME_TABLE_SLOT( t0, V3Vt0110F980, "?handle@Rva005E3890@@WBM@AEXXZ" ) \
	BFME_TABLE_SLOT( t1, V3Vt0110F980, "?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( t2, V3Vt0110F980, "?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( t3, V3Vt0110F980, "?handle@Rva005E38A0@@WBM@AEXXZ" )


// ---- the head, landed in V3HeadNodeCopyCtors.cpp; the node call survives ----

#include "../../../Libraries/Source/templates/templates_trackingptr.h"

namespace FXParticleSystem
{
class ParticleSystem;
}

// Retail calls these functions here instead of expanding them.
template <> TrackingPtr<FXParticleSystem::ParticleSystem>::TrackingPtr( const TrackingPtr<FXParticleSystem::ParticleSystem> & );
template <> TrackingPtr<FXParticleSystem::ParticleSystem>::~TrackingPtr();

class V3NodeHead
{
public:
	BFME_TABLE_BASE
	~V3NodeHead() {}
	BFME_TABLE_SLOT( head0, V3NodeHead, "??_GBfmeHolderCU@@MAEPAXI@Z" )
	virtual void head1() = 0;
	TrackingPtr<FXParticleSystem::ParticleSystem> m_node;		// +4
	Int m_unreconstructed_10;		// +0x10
};

class V3Vt0110F9AC
{
public:
	BFME_TABLE_BASE
	virtual void s0() = 0;
	~V3Vt0110F9AC() {}
};

class V3Vt011106F4
{
public:
	BFME_TABLE_BASE
	virtual void m0() = 0;
	~V3Vt011106F4() {}
};

// the middle class: the round that rewrites 0, 0x14 and 0x18 together
class V3Mid0111182C
	: public V3NodeHead, public V3Vt0110F9AC, public V3Vt011106F4
{
public:
	BFME_TABLE_SLOT( head0, V3NodeHead, "??_G?$DefaultParticleModule@$04@FXParticleSystem@@UAEPAXI@Z" )
	virtual void head1() = 0;
	virtual void head2() = 0;
	virtual void head3() = 0;
	virtual void head4() = 0;
	BFME_TABLE_SLOT( head5, V3NodeHead, "?get@Rva005E3350Bool@@QBE_NXZ" )
	virtual void head6() = 0;
};

// ---- the base at 0x1C: a vptr and a byte, then a derived level of dwords ----

class V3Vt0110F980
{
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( t0, V3Vt0110F980, "??_EEmissionVolumeInfo@FXParticleSystem@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( t1, V3Vt0110F980, "?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ" )
	BFME_TABLE_SLOT( t2, V3Vt0110F980, "?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ" )
	BFME_TABLE_SLOT( t3, V3Vt0110F980, "?DoXfer@EmissionVolumeInfo@FXParticleSystem@@UAEXAAVXfer@@@Z" )
	~V3Vt0110F980() {}
	char m_field04;
};

#define V3_INNER_1( NAME )                                                \
	class NAME : public V3Vt0110F980                                      \
	{                                                                     \
	public:                                                               \
		NAME##_SLOTS                                                      \
		Int m_field08;                                                    \
	};

#define V3_INNER_3( NAME )                                                \
	class NAME : public V3Vt0110F980                                      \
	{                                                                     \
	public:                                                               \
		NAME##_SLOTS                                                      \
		Int m_field08, m_field0C, m_field10;                              \
	};

#define V3_INNER_5( NAME )                                                \
	class NAME : public V3Vt0110F980                                      \
	{                                                                     \
	public:                                                               \
		NAME##_SLOTS                                                      \
		Int m_field08, m_field0C, m_field10, m_field14, m_field18;        \
	};

#define V3_INNER_6( NAME )                                                \
	class NAME : public V3Vt0110F980                                      \
	{                                                                     \
	public:                                                               \
		NAME##_SLOTS                                                      \
		Int m_field08, m_field0C, m_field10;                              \
		Int m_field14, m_field18, m_field1C;                              \
	};

V3_INNER_6( V3Inner0111098C )
V3_INNER_3( V3Inner011109CC )
V3_INNER_1( V3Inner01110A0C )
V3_INNER_5( V3Inner01110A4C )

// -------------------------------------------------------------- the rows ----

#define V3_FOUR_SLOT_COPY_CTOR( NAME, INNER )                             \
	class NAME : public V3Mid0111182C, public INNER                       \
	{                                                                     \
	public:                                                               \
		NAME##_SLOTS                                                      \
		NAME( const NAME & );                                             \
	};                                                                    \
	NAME::NAME( const NAME &o ) : V3Mid0111182C( o ), INNER( o ) {}

V3_FOUR_SLOT_COPY_CTOR( Rva005ED9C0, V3Inner0111098C )
V3_FOUR_SLOT_COPY_CTOR( Rva005EDB50, V3Inner011109CC )
V3_FOUR_SLOT_COPY_CTOR( Rva005EDCC0, V3Inner01110A0C )
V3_FOUR_SLOT_COPY_CTOR( Rva005EDE20, V3Inner01110A4C )
