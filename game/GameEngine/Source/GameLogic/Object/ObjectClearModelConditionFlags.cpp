// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// BFME's 304-condition mask differs from Zero Hour's 320-condition header.
// Object::clearModelConditionFlags, retail 0x001B6E60: forward a zeroed
// set-mask alongside the caller's clear-mask to clearAndSetModelConditionFlags.
#define _STLP_USE_NEWALLOC 1
#define _STLP_NO_EXCEPTIONS 1
#include <bitset>

#include "../../../Include/Common/BitFlags/BitFlags.h"

typedef BitFlags<304> ModelConditionFlags;

class Object
{
public:
	void clearAndSetModelConditionFlags(const ModelConditionFlags &clear,
		const ModelConditionFlags &set);
	void clearModelConditionFlags(const ModelConditionFlags &clear);
};

extern "C" void __identifier("?clearAndSetModelConditionFlags@Object@@QAEXABV?$BitFlags@$0BEA@@@0@Z")();
typedef void (Object::*ClearAndSetModelConditionFlagsCall)(
	const ModelConditionFlags &, const ModelConditionFlags &);

void Object::clearModelConditionFlags(const ModelConditionFlags &clear)
{
	ModelConditionFlags empty;
	union
	{
		void (*freeFunction)();
		ClearAndSetModelConditionFlagsCall memberFunction;
	} clearAndSet;
	clearAndSet.freeFunction = __identifier("?clearAndSetModelConditionFlags@Object@@QAEXABV?$BitFlags@$0BEA@@@0@Z");
	(this->*clearAndSet.memberFunction)(clear, empty);
}
