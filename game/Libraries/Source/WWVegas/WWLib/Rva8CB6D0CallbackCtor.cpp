// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
//
// Same family as game/GameEngine/Source/Common/Rva008B2EF0Constructors.cpp: a
// __thiscall constructor whose first act is the Rva00899F00Base ctor at 0x00899F00.
//
// The base call here can be followed by a THROWING operation
// (retail carries a full SEH frame, scope table @ 0x0105A0? [DIR32, resolved by the
// patcher] and an explicit try-state store of 0 right before the risky call), so the
// generated code must protect the just-completed Rva00899F00Base subobject: if the
// call throws, its destructor must still run. That only happens automatically when
// the compiler sees code in the constructor BODY (not the init list) that can throw
// while a base subobject is already alive.
//
// Retail, byte for byte:
//
//   [SEH prologue, scope table, push regs]
//   push 8 ; mov esi,ecx ; push 0x2A ; mov [esp+0x10],esi
//   call 0x00899F00                   ; Rva00899F00Base(0x2A, 8)
//   mov edi,[esp+0x1C]                ; edi = ctor's own stack parameter (a pointer)
//   mov dword ptr [esi],0x01137180    ; derived vtable (this class overrides ~dtor)
//   mov eax,[edi] ; mov ecx,edi ; mov [esp+0x14],0 (EH try-state -> 0)
//   call dword ptr [eax]              ; edi->vtbl[0]() -- thiscall, no explicit args
//   mov ecx,[esp+0xC]                 ; saved old SEH handler
//   mov [esi+0x20],edi                ; store the pointer AFTER the virtual call
//   [SEH epilogue] ; ret 4
//
// so the parameter is stashed at this+0x20 only once the virtual call it made has
// returned without throwing -- i.e. the constructor body reads "cb->Method(); this->
// field = cb;", not a member initializer (an initializer would store before the call).
//
// The callee's real identity, and the field's true type, are not known: no RTTI, and
// every caller in this address range is still an unconverted gen_asm dump. Spelled
// with an address-derived placeholder per the same policy as the ThreadClass sibling
// and Rva89A110DeletingDestructorThunk.cpp. Only the shape and the two calls are
// claimed.



#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??_GRva00899500HeaderedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva008CB760HeaderedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva008918B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva008918A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeFallback1015@BfmeM1015@@QAEHHPAPBD@Z")() throw(...);
extern "C" void __identifier("?bfmeGo1015M@BfmeM1015@@QAEXHH@Z")() throw(...);
extern "C" void __identifier("?bfmeSub1224@BfmeA1224@@QAEPAVBfmeE1224@@H@Z")() throw(...);
extern "C" void __identifier("?bfmeTotal899410@BfmeThing899410@@QBEHXZ")() throw(...);
extern "C" void __identifier("?contains@Rva008994D0@@QAE_NPAI@Z")() throw(...);
extern "C" void __identifier("?copyLowByte@Rva008994B0@@QAEIPAI@Z")() throw(...);
extern "C" void __identifier("?field@Rva00899490FieldAddress@@QAEPAHXZ")() throw(...);
extern "C" void __identifier("?getBit8@Rva008993E0Owner@@QAEHXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva00891810Object@@QAEXXZ")() throw(...);
extern "C" void __identifier("?notify@Q4Base00D35D68@@QAEXHH@Z")() throw(...);
extern "C" void __identifier("?process@Rva00899460Object@@QAEXXZ")() throw(...);
extern "C" void __identifier("?release@Rva00899560Value@@UAEXXZ")() throw(...);
extern "C" void __identifier("?returnFalse@Rva00891890Object@@QAE_NHHH@Z")() throw(...);
extern "C" void __identifier("?setBit8@Rva008993E0Owner@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?value@Rva00899480True@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva008994A0True@@QBE_NXZ")() throw(...);

// Unknown identity; named for its address.  Rva00899F00Base ctor at 0x00899F00,
// subobject size 0x20 (vptr + 0x1C).  Local ABI-slice replica, same as the
// ThreadClass sibling -- ODR is not violated across translation units for an
// address-derived placeholder that no header ever declares.
class Rva00899F00Base
{
public:
	Rva00899F00Base(unsigned int argument0, int argument1);
	virtual ~Rva00899F00Base();

private:
	char	_bfme_base_slice[0x1c];
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, Rva00899F00Base, "?release@Rva00899560Value@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, Rva00899F00Base, "?invoke@Rva00891810Object@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot03, Rva00899F00Base, "?bfmeTotal899410@BfmeThing899410@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot04, Rva00899F00Base, "?bfmeSub1224@BfmeA1224@@QAEPAVBfmeE1224@@H@Z" )
	BFME_TABLE_SLOT( tableSlot05, Rva00899F00Base, "?value@Rva00899480True@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot06, Rva00899F00Base, "?field@Rva00899490FieldAddress@@QAEPAHXZ" )
	BFME_TABLE_SLOT( tableSlot07, Rva00899F00Base, "?getBit8@Rva008993E0Owner@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot08, Rva00899F00Base, "?setBit8@Rva008993E0Owner@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot09, Rva00899F00Base, "?value@Rva008994A0True@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot10, Rva00899F00Base, "?bfmeFallback1015@BfmeM1015@@QAEHHPAPBD@Z" )
	BFME_TABLE_SLOT( tableSlot11, Rva00899F00Base, "?returnFalse@Rva00891890Object@@QAE_NHHH@Z" )
	BFME_TABLE_SLOT( tableSlot12, Rva00899F00Base, "?apply@Rva008918A0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, Rva00899F00Base, "??_GRva00899500HeaderedDeleting@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot14, Rva00899F00Base, "?Rva008918B0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot15, Rva00899F00Base, "?process@Rva00899460Object@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot16, Rva00899F00Base, "?notify@Q4Base00D35D68@@QAEXHH@Z" )
	BFME_TABLE_SLOT( tableSlot17, Rva00899F00Base, "?copyLowByte@Rva008994B0@@QAEIPAI@Z" )
	BFME_TABLE_SLOT( tableSlot18, Rva00899F00Base, "?contains@Rva008994D0@@QAE_NPAI@Z" )
};

// Unknown identity; the object passed to this constructor.  Only vtbl slot 0
// is exercised, called thiscall with no explicit stack arguments.
class Rva8CB6D0Callback
{
public:
	virtual void Rva8CB6D0Invoke();
};

// Unknown identity; named for its address.  Derived from Rva00899F00Base with
// id=0x2A, kind=8, and one extra pointer field at this+0x20.
class Rva8CB6D0Derived : public Rva00899F00Base
{
public:
	Rva8CB6D0Derived(Rva8CB6D0Callback *callback);
	virtual ~Rva8CB6D0Derived();

private:
	Rva8CB6D0Callback	*_callback;	// retail this+0x20
public:
	BFME_TABLE_SLOT( tableSlot10, Rva00899F00Base, "?bfmeGo1015M@BfmeM1015@@QAEXHH@Z" )
	BFME_TABLE_SLOT( tableSlot13, Rva00899F00Base, "??_GRva008CB760HeaderedDeleting@@UAEPAXI@Z" )
};

Rva8CB6D0Derived::Rva8CB6D0Derived(Rva8CB6D0Callback *callback) :
	Rva00899F00Base(0x2a, 8)
{
	callback->Rva8CB6D0Invoke();
	_callback = callback;
}
