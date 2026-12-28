// ??0Mem002DAB10@@QAE@XZ
// cl: /O2 /DNDEBUG /DWIN32 /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// The base constructor of the weapon effect nuggets, retail 0x002DF2B0 (138 bytes). The parsers in
// WeaponNuggetParse.cpp and WeaponDamageFieldNuggetParse.cpp call it through ILT 0x00010D07 and then
// store the owning weapon template at +0x34 and the flag at +0x54. Its vftable 0x010CE8C0 is the one
// the matched destructor in Mem002DAB10Destructor.cpp stores.
//
// The two six-word masks are cleared by one memset each, as the game's BitFlags do. The members at
// +0x38 and +0x44 are the string vectors the destructor frees: STLport's own constructor, with its
// allocator argument, places the two unwind states where retail has them.
#include <string.h>
#include <vector>
#include "ascii_string.h"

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

// One handle word; constructed at 0x003A0410 and destroyed at 0x0039D550.
class AttributeHandleStandIn
{
public:
	AttributeHandleStandIn();
	~AttributeHandleStandIn();

private:
	void *m_data;
};

class Mem002DAB10Mask
{
public:
	Mem002DAB10Mask() { memset(m_words, 0, sizeof(m_words)); }

private:
	unsigned int m_words[6];
};

class WeaponTemplate;

class Mem002DAB10
{
public:
	Mem002DAB10();
	

private:
	Mem002DAB10Mask m_04;
	Mem002DAB10Mask m_1c;
	WeaponTemplate *m_owner; // +0x34
	_STL::vector<AsciiString> m_38;
	_STL::vector<AsciiString> m_44;
	AttributeHandleStandIn m_50;
	bool m_flag; // +0x54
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

Mem002DAB10::Mem002DAB10() :
	m_owner(0),
	m_flag(false)
{
}
