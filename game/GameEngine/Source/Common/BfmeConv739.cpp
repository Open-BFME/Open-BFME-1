extern "C" unsigned char __identifier("?g_Rva0107301CEmptyString@@3QBDB")[];
#define bfmeInfoDNG __identifier("?g_Rva0107301CEmptyString@@3QBDB")

// Retail 0x00888BC0 is StringBase<char>::StringBase(const char *)
// (matched in game/Libraries/Source/string/StringBase.cpp).
extern "C" void __identifier("??0?$StringBase@D@@AAE@PBD@Z")() throw(...);

class BfmeOtherDNG {};

class BfmeThingDNG
{
public:
	BfmeOtherDNG *bfmeGoDNG(BfmeOtherDNG *other, void *spare);
};

BfmeOtherDNG *BfmeThingDNG::bfmeGoDNG(BfmeOtherDNG *other, void *spare)
{
	volatile int tmp = 0;
	union { void (*raw)(); void (BfmeOtherDNG::*member)(void *); } call;
	call.raw = &__identifier("??0?$StringBase@D@@AAE@PBD@Z");
	(other->*call.member)(bfmeInfoDNG);
	return other;
}
