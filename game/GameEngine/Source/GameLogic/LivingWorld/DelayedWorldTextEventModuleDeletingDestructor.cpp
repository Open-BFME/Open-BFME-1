// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for DelayedWorldTextEventModule.
// Vtable 0x00CED9C0 slots name this class (?rva003BC1E0@DelayedWorldTextEventModule@@UAE_NXZ); its slot zero routes
// through ILT 0x00007F36 to this 30-byte wrapper, whose complete destructor
// route ILT 0x00013183 reaches cleanup body 0x003BC170.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?dup_003bc150@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva003BC160Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?xfer@Rva003BB930@@QAEXPAVGenXferInterface@@@Z" )() throw( ... );
extern "C" void __identifier( "?rva003BC1E0@DelayedWorldTextEventModule@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?reject@Rva11A2A0FalseWithArgumentThunk@@QAE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?rva_114780_constant_two@@YAIXZ" )() throw( ... );

// The scalar-deleting destructor (??_G, matched 30B row) must call the rowed
// complete destructor ??1Rva003BC170 (0x003BC170, defined in
// V4StringMemberEhDtors.cpp) rather than a DelayedWorldTextEventModule
// complete destructor nothing defines. An explicit empty derived destructor
// inlines into the generated ??_G wrapper, leaving the direct base call.
struct Rva003BC170
{
	virtual ~Rva003BC170();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( rva003BC170Slot01, Rva003BC170, "?dup_003bc150@@YAXXZ" )
	BFME_TABLE_SLOT( rva003BC170Slot02, Rva003BC170, "?name@Rva003BC160Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( rva003BC170Slot03, Rva003BC170, "?xfer@Rva003BB930@@QAEXPAVGenXferInterface@@@Z" )
	BFME_TABLE_SLOT( rva003BC170Slot04, Rva003BC170, "?rva003BC1E0@DelayedWorldTextEventModule@@UAE_NXZ" )
	BFME_TABLE_SLOT( rva003BC170Slot05, Rva003BC170, "?reject@Rva11A2A0FalseWithArgumentThunk@@QAE_NH@Z" )
	BFME_TABLE_SLOT( rva003BC170Slot06, Rva003BC170, "?rva_114780_constant_two@@YAIXZ" )
};

class DelayedWorldTextEventModule : public Rva003BC170
{
public:
	virtual ~DelayedWorldTextEventModule();
private:
	friend void forceDelayedWorldTextEventModuleDeletingDestructor();
};

// ??1DelayedWorldTextEventModule@@UAE@XZ present-unmatched
DelayedWorldTextEventModule::~DelayedWorldTextEventModule()
{
}

void forceDelayedWorldTextEventModuleDeletingDestructor()
{
	DelayedWorldTextEventModule value;
}
