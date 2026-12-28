// Focused reconstruction of the pinned subobject destructor at 0x002DAB10.
// cl: /O2 /DNDEBUG /DWIN32 /MD /EHsc

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "??_GGen_dtor_002dabe0@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?test@Rva002DF120@@QAEEPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?test@Rva002DF100@@QAEEPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva002DAB90@@QAEXHH@Z" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva002DABA0@@QAEXHH@Z" )() throw( ... );
extern "C" void __identifier( "?clear@Rva002DF360@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva002DABB0@@QAEXHH@Z" )() throw( ... );
extern "C" void __identifier( "?value@Rva002DABC0@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?value@Rva002DABD0@@QBEHXZ" )() throw( ... );

// The +0x50 member is an attribute handle: retail destroys it through ILT
// 0x0001A401, which fronts the real AttributeHandleStandIn destructor at
// 0x0039D550, defined once in
// game/GameEngine/Source/GameLogic/Object/Update/
// AttributeHandleStandInDestructor.cpp (one handle word).
class AttributeHandleStandIn
{
public:
	~AttributeHandleStandIn();

private:
	unsigned int m_bfmeHandle;
};

// The +0x38 and +0x44 members are twelve bytes each and retail destroys both
// through ILT 0x00026AB2. Nothing yet defines a C++ spelling that both keeps
// this reference external and reproduces retail's bytes; naming them as
// _STL::vector<AsciiString> (the real target) also emits the whole STLport
// template body here and the census then rejects four of those COMDAT copies,
// so the address-derived spelling is kept for now.
//
// Measured 2026-10-03: the only two names pinned at 0x00026AB2 that any object
// defines are ??1Gen00252DA0@@QAE@XZ (COMDAT, R5VectorDtorEHFramedMemberOffset
// .obj) and ??1?$vector@VAsciiString@@...@@QAE@XZ (COMDAT, five objects).
// Respelling the members to the first does byte-verify, but link_check then
// reports it as `selected`, not `unresolved`: those COMDAT copies are proven
// not to be retail's body. So there is no definition of this ILT in the build
// that a caller may name.
class Rva00026AB2Vec12
{
public:
	~Rva00026AB2Vec12();

private:
	unsigned int m_words[3];
};

// Retail's vftable for this subobject, 0x010CE8C0, holds a single slot and that
// slot is the scalar-deleting destructor (ILT 0x0043BAC0, which fronts
// ??_GGen_dtor_002dabe0@@UAEPAXI@Z), so retail's destructor is this class's only
// virtual and `anchor` stands in for it. The slot cannot be resolved in this
// TU: declaring `virtual ~Mem002DAB10()` does define the vector-deleting
// wrapper here (and removes the `anchor` reference), but it re-mangles the
// matched destructor from ??1Mem002DAB10@@QAE@XZ to ??1Mem002DAB10@@UAE@XZ,
// which is the name the ledger row pins. 0x010CE8C0 itself is not pinned, so
// there is no other spelling to aim at. `anchor` is therefore pure: the
// COMDAT vftable this TU emits then reaches _purecall, which links, instead
// of a stand-in nothing defines (the vptr store is a DIR32 either way).
class Mem002DAB10
{
public:
	
	~Mem002DAB10();

private:
	unsigned char m_pad04[0x34];
	Rva00026AB2Vec12 m_38;
	Rva00026AB2Vec12 m_44;
	AttributeHandleStandIn m_50;
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( anchor, Mem002DAB10, "??_GGen_dtor_002dabe0@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( mem002DAB10Slot01, Mem002DAB10, "?test@Rva002DF120@@QAEEPAX0@Z" )
	BFME_TABLE_SLOT( mem002DAB10Slot02, Mem002DAB10, "?test@Rva002DF100@@QAEEPAX0@Z" )
	BFME_TABLE_SLOT( mem002DAB10Slot03, Mem002DAB10, "?invoke@Rva002DAB90@@QAEXHH@Z" )
	BFME_TABLE_SLOT( mem002DAB10Slot04, Mem002DAB10, "?invoke@Rva002DABA0@@QAEXHH@Z" )
	virtual void mem002DAB10Slot05() = 0;
	virtual void mem002DAB10Slot06() = 0;
	virtual void mem002DAB10Slot07() = 0;
	BFME_TABLE_SLOT( mem002DAB10Slot08, Mem002DAB10, "?clear@Rva002DF360@@QAEXXZ" )
	BFME_TABLE_SLOT( mem002DAB10Slot09, Mem002DAB10, "?invoke@Rva002DABB0@@QAEXHH@Z" )
	BFME_TABLE_SLOT( mem002DAB10Slot10, Mem002DAB10, "?value@Rva002DABC0@@QBEHXZ" )
	BFME_TABLE_SLOT( mem002DAB10Slot11, Mem002DAB10, "?value@Rva002DABD0@@QBEHXZ" )
};

Mem002DAB10::~Mem002DAB10()
{
}
