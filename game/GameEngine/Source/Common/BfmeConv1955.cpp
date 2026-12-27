class BfmeModERK;

extern "C" void __identifier("?findModule@Object@@IBEPAVModule@@W4NameKeyType@@@Z")() throw(...);
class BfmeThingERK
{
public:
	__forceinline BfmeModERK *bfmeFindERK(int key)
	{
		union { void (*symbol)(); BfmeModERK * (BfmeThingERK::*member)(int); } call;
		call.symbol = &__identifier("?findModule@Object@@IBEPAVModule@@W4NameKeyType@@@Z");
		return (this->*call.member)(key);
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_0002ae23@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
};

// NameKeyType is an enum, not a typedef of int: retail's mangled callee is
// ?nameToKey@NameKeyGenerator@@QAE?AW4NameKeyType@@PBD@Z (W4 = enum return).
#include "../../Include/Common/NameKeyType.h"




class NameKeyGenerator
{
public:
	NameKeyType nameToKey(const char *name);
};

extern NameKeyGenerator *TheNameKeyGenerator;

class Object;
class CastleBehavior;
int Rva000CDA90Compare(Object *, CastleBehavior *, Object *, CastleBehavior *);

void bfmeApplyERK(BfmeThingERK *first, BfmeThingERK *second)
{
	static int s_bfmeKeyERK =
		TheNameKeyGenerator->nameToKey("CastleBehavior");

	BfmeModERK *firstMod = first->bfmeFindERK(s_bfmeKeyERK);
	BfmeModERK *secondMod = second->bfmeFindERK(s_bfmeKeyERK);

	// The caller discards the comparison result from ILT 0x00043888.
	Rva000CDA90Compare(reinterpret_cast<Object *>(first), reinterpret_cast<CastleBehavior *>(firstMod),
		reinterpret_cast<Object *>(second), reinterpret_cast<CastleBehavior *>(secondMod));
}
