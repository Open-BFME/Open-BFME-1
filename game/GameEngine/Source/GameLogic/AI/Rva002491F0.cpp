// cl: /DNDEBUG /DWIN32 /MD /D_STLP_USE_STATIC_LIB
// stlport

#define _STLP_NO_EXCEPTIONS 1
#include <bitset>

#include "../../../Include/Common/ScalarTypes.h"


#include "../../../Include/Common/BitFlags/BitFlags.h"

typedef BitFlags<86> ObjectStatusMaskType;

class BfmeRva491F0View
{
public:
	void update(void *, int);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0002ce44@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?update@BfmeRva491F0View@@QAEXPAXH@Z=?j_0002ce44@@YAXXZ")
};

extern "C" void __identifier("?setStatus@Object@@QAEXABV?$BitFlags@$0FG@@@_N@Z")() throw(...);
class BfmeRva491F0Object
{
public:
	void activate(void);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0002ae5f@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?activate@BfmeRva491F0Object@@QAEXXZ=?j_0002ae5f@@YAXXZ")
	__forceinline void setStatus(const ObjectStatusMaskType &a1, Bool a2)
	{
		union { void (*symbol)(); void (BfmeRva491F0Object::*member)(const ObjectStatusMaskType &, Bool); } call;
		call.symbol = &__identifier("?setStatus@Object@@QAEXABV?$BitFlags@$0FG@@@_N@Z");
		(this->*call.member)(a1, a2);
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_000307e7@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.

	char m_head[0x368];
	unsigned char m_active;
};

class Rva002491F0
{
public:
	void apply(BfmeRva491F0Object *);
};

void Rva002491F0::apply(BfmeRva491F0Object *member)
{
	((BfmeRva491F0View *)((char *)this + 0x20))->update(member, 0);
	if (!member->m_active)
		member->activate();

	member->setStatus(ObjectStatusMaskType(ObjectStatusMaskType::kInit, 3), false);
}
