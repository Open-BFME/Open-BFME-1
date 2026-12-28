// cl: /DNDEBUG /MD /EHsc
#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?body@Rva00782CD0Body@@QBEHXZ")() throw(...);
extern "C" void __identifier("?body@Rva00782CE0Body@@QBEHXZ")() throw(...);
extern "C" void __identifier("?body@Rva00782CF0Body@@QBEHXZ")() throw(...);
extern "C" void __identifier("?get@Rva00785180@@QAEPAXXZ")() throw(...);
extern "C" void __identifier("?parseNoLogOrCrash@@YAHQAPADH@Z")() throw(...);
extern "C" void __identifier("?peek@AsciiStringData@AsciiString@@QAEPADXZ")() throw(...);

extern "C" void __identifier( "?Release_Ref@TextureBaseClass@@QAEXXZ" )() throw( ... );
// The handle-from-plain constructor at 0x00785140 installs VA 0x01126AB8
// and increments its target's WORD count at +4. That vtable's slot 0 reaches
// 0x007851A0 through ILT 0x00017DAA; it calls the destructor at 0x007851D0.
// This is a counted resource handle, not NetCommandRef: it releases through
// 0x009EB7A0 and restores base vtable VA 0x01126A80. Real BFME network refs
// have no vptr and use the 12-byte destructor at 0x00676280.
// The owning class remains address-named, consistent with its proven ctor.
class CountedAsset { public: __forceinline void Release_Ref(  )
	{
		union { void (*symbol)(); void (CountedAsset::*member)(  ); } call;
		call.symbol = &__identifier( "?Release_Ref@TextureBaseClass@@QAEXXZ" );
		(this->*call.member)(  );
	} };
class Rva00782CB0
{
public:
    virtual ~Rva00782CB0() {}
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	BFME_TABLE_SLOT( tableSlot02, Rva00782CB0, "?body@Rva00782CD0Body@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot03, Rva00782CB0, "?body@Rva00782CE0Body@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot04, Rva00782CB0, "?body@Rva00782CF0Body@@QBEHXZ" )
};
class Rva00785140Handle : public Rva00782CB0
{
public:
    virtual ~Rva00785140Handle();
private:
    CountedAsset *m_target;
public:
	BFME_TABLE_SLOT( tableSlot01, Rva00782CB0, "?parseNoLogOrCrash@@YAHQAPADH@Z" )
	BFME_TABLE_SLOT( tableSlot03, Rva00782CB0, "?get@Rva00785180@@QAEPAXXZ" )
	BFME_TABLE_SLOT( tableSlot04, Rva00782CB0, "?peek@AsciiStringData@AsciiString@@QAEPADXZ" )
};
Rva00785140Handle::~Rva00785140Handle()
{
    if (m_target)
        m_target->Release_Ref();
}
