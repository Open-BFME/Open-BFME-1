// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME5: Base64Pipe/Base64Straw scalar-deleting destructors at retail
// 0x009E2500/0x009E2520.  Their adjacent matched constructors install the
// contiguous vtables at 0x011453E4/0x011453F8, whose named virtual slots make
// the class identities unambiguous.

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?Flush@Base64Pipe@@UAEHXZ" )() throw( ... );
extern "C" void __identifier( "?End@Pipe@@UAEHXZ" )() throw( ... );
extern "C" void __identifier( "?Put_To@Pipe@@UAEXPAV1@@Z" )() throw( ... );
extern "C" void __identifier( "?Put@Base64Pipe@@UAEHPBXH@Z" )() throw( ... );
extern "C" void __identifier( "?Get_From@Straw@@UAEXPAV1@@Z" )() throw( ... );
extern "C" void __identifier( "?Get@Base64Straw@@UAEHPAXH@Z" )() throw( ... );

class Base64Pipe
{
public:
	virtual ~Base64Pipe();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( base64PipeSlot01, Base64Pipe, "?Flush@Base64Pipe@@UAEHXZ" )
	BFME_TABLE_SLOT( base64PipeSlot02, Base64Pipe, "?End@Pipe@@UAEHXZ" )
	BFME_TABLE_SLOT( base64PipeSlot03, Base64Pipe, "?Put_To@Pipe@@UAEXPAV1@@Z" )
	BFME_TABLE_SLOT( base64PipeSlot04, Base64Pipe, "?Put@Base64Pipe@@UAEHPBXH@Z" )
};

class Base64Straw
{
public:
	virtual ~Base64Straw();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( base64StrawSlot01, Base64Straw, "?Get_From@Straw@@UAEXPAV1@@Z" )
	BFME_TABLE_SLOT( base64StrawSlot02, Base64Straw, "?Get@Base64Straw@@UAEHPAXH@Z" )
};

void forceBase64DeletingDestructors()
{
	Base64Pipe pipe;
	Base64Straw straw;
}
