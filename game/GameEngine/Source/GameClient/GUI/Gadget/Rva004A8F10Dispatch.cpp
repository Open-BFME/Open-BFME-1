// Retail 0x004A8F10: dispatch a gadget action and optionally refresh its image.

class Rva004A8F10Window
{
public:
	virtual void slot00( void );
	virtual void slot01( void );
	virtual void slot02( void );
	virtual void slot03( void );
	virtual void slot04( void );
	virtual void slot05( void );
	virtual void slot06( void );
	virtual void slot07( void );
	virtual bool isReady( void );
};

extern "C" void __identifier("?inactive@Rva000DF7F0@@QBEHXZ")() throw(...);
class Rva004A8F10Gate
{
public:
	__forceinline bool isSet()
	{
		union { void (*symbol)(); bool (Rva004A8F10Gate::*member)(); } call;
		call.symbol = &__identifier("?inactive@Rva000DF7F0@@QBEHXZ");
		return (this->*call.member)();
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_000330dc@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
};

class Rva004A8F10Sink
{
public:
	int send( void *data, bool second, bool first );
	// Nothing defines this name; its pin is the five-byte ILT ?j_00044409@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?send@Rva004A8F10Sink@@QAEHPAX_N1@Z=?j_00044409@@YAXXZ")
};

class Rva004A8F10CurrentOwner
{
public:
	int current( void );
	// Nothing defines this name; its pin is the five-byte ILT ?j_00035c92@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?current@Rva004A8F10CurrentOwner@@QAEHXZ=?j_00035c92@@YAXXZ")
};

class PlayerList;
extern PlayerList *ThePlayerList;

extern void j_00010e88( void );

extern void j_00038a23( void );


typedef void *(*Rva004A8F10GetData)( void *window );
typedef void (*Rva004A8F10SetImage)( void *window, int image );

class Rva004A8F10
{
public:
	int dispatch( void *window, int mode );
};

int Rva004A8F10::dispatch( void *window, int mode )
{
	if ( window == 0 )
		return 0;

	void *data = ((Rva004A8F10GetData)j_00010e88)( window );
	if ( !((Rva004A8F10Window *)window)->isReady() )
		return 0;
	if ( data == 0 )
		return 0;
	if ( ((Rva004A8F10Gate *)ThePlayerList)->isSet() )
		return 0;

	*(void **)((char *)data + 0xA4) = window;
	int result = ((Rva004A8F10Sink *)this)->send(
		data, mode != 0x4009, mode == 0x400B);

	if ( *(int *)((char *)data + 0x10) != 15 )
	{
		int image = ((Rva004A8F10CurrentOwner *)data)->current();
		((Rva004A8F10SetImage)j_00038a23)( window, image );
	}
	return result;
}
