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

class BfmeRva491F0Object
{
public:
	void activate(void);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0002ae5f@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?activate@BfmeRva491F0Object@@QAEXXZ=?j_0002ae5f@@YAXXZ")
	void setStatus(const ObjectStatusMaskType &, Bool);
	// Nothing defines this name; its pin is the five-byte ILT ?j_000307e7@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?setStatus@BfmeRva491F0Object@@QAEXABV?$BitFlags@$0FG@@@_N@Z=?j_000307e7@@YAXXZ")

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
