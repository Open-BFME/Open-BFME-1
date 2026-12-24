// cl: /DNDEBUG /MD /EHsc

class Rva0025D7E0Owner
{
public:
	unsigned char m_lead[ 0x1a4 ];
	int m_gate;
};

class Rva0025D7E0Subject;
class Rva0025D7E0Context;
struct Coord3D;
struct Coord3D_259CD0;

class Rva00259CD0Dispatch
{
public:
	void apply( Coord3D_259CD0 *pos );
};

class Rva0025D7E0FreezingRainDispatch
{
public:
	void run( Rva0025D7E0Subject *subject, Rva0025D7E0Context *context );
	void apply( Rva0025D7E0Subject *subject, Rva0025D7E0Context *context );
	void apply( Coord3D *pos );
	// Nothing defines this name; its pin is the five-byte ILT ?j_000170da@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?apply@Rva0025D7E0FreezingRainDispatch@@QAEXPAVRva0025D7E0Subject@@PAVRva0025D7E0Context@@@Z=?j_000170da@@YAXXZ")
};

void Rva0025D7E0FreezingRainDispatch::run(
	Rva0025D7E0Subject *subject, Rva0025D7E0Context *context )
{
	Rva0025D7E0Owner *owner = *(Rva0025D7E0Owner **)( (char *)this - 8 );
	if ( owner->m_gate != 0 )
		return;
	if ( subject == 0 )
		return;
	apply( subject, context );
	( (Rva0025D7E0FreezingRainDispatch *)( (char *)this - 0x10 ) )->apply( (Coord3D *)subject );
}

class Rva00259DD0Dispatch : public Rva0025D7E0FreezingRainDispatch
{
public:
	void run( Rva0025D7E0Subject *subject, Rva0025D7E0Context *context );
};

void Rva00259DD0Dispatch::run(
	Rva0025D7E0Subject *subject, Rva0025D7E0Context *context )
{
	Rva0025D7E0Owner *owner = *(Rva0025D7E0Owner **)( (char *)this - 8 );
	if ( owner->m_gate != 0 )
		return;
	if ( subject == 0 )
		return;
	apply( subject, context );
	( (Rva00259CD0Dispatch *)( (char *)this - 0x10 ) )->apply( (Coord3D_259CD0 *)subject );
}
