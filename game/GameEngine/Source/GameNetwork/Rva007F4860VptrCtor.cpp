#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "??_GRva007F4930Deleting@@UAEPAXI@Z" )() throw( ... );

class Rva007F4860Owner
{
public:
    Rva007F4860Owner();
    
public:
	virtual void slot()
	{
		struct __single_inheritance Body {};
		union { void (*symbol)(); void (Body::*member)(); } call;
		call.symbol = &__identifier( "??_GRva007F4930Deleting@@UAEPAXI@Z" );
		(reinterpret_cast<Body *>( tableSelf() )->*call.member)();
	}
	virtual void rva007F4860OwnerSlot01() = 0;
	virtual void rva007F4860OwnerSlot02() = 0;
	BFME_TABLE_BASE
};

Rva007F4860Owner::Rva007F4860Owner()
{
}
