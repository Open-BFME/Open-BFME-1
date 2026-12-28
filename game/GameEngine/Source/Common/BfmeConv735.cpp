extern "C" unsigned char __identifier("?TheEmptyString@AsciiString@@2V1@A")[];

extern "C" void __identifier( "??0?$StringBase@D@@AAE@ABV0@@Z" )() throw( ... );
class BfmeOtherDNC
{
public:
	__forceinline void bfmeCallDNC( void * info )
	{
		union { void (*symbol)(); void (BfmeOtherDNC::*member)( void * ); } call;
		call.symbol = &__identifier( "??0?$StringBase@D@@AAE@ABV0@@Z" );
		(this->*call.member)( info );
	}
};

class BfmeThingDNC
{
public:
	BfmeOtherDNC *bfmeGoDNC(BfmeOtherDNC *other, void *spare);
};

BfmeOtherDNC *BfmeThingDNC::bfmeGoDNC(BfmeOtherDNC *other, void *spare)
{
	volatile int tmp = 0;
	other->bfmeCallDNC(__identifier("?TheEmptyString@AsciiString@@2V1@A"));
	return other;
}
