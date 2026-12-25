// cl: /DNDEBUG /MD /EHsc
//
// Retail 0x0029B310: PhysicsBehavior thiscall that builds a zero Coord3D and
// passes it to rva0029AC40. ecx is forwarded as this.

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
struct Coord3D
{
	Coord3D()
	{
		x = 0;
		y = 0;
		z = 0;
	}
	float x;
	float y;
	float z;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/PhysicsUpdate.h
class PhysicsBehavior
{
public:
	void rva0029AC40(const Coord3D *force);
	void applyZeroMotiveForce();
};

// ?applyZeroMotiveForce@PhysicsBehavior@@QAEXXZ
void PhysicsBehavior::applyZeroMotiveForce()
{
	rva0029AC40(&Coord3D());
}

// Retail calls this body through its incremental-link thunk.
#pragma comment(linker, "/alternatename:?rva0029AC40@PhysicsBehavior@@QAEXPBUCoord3D@@@Z=?j_0002a284@@YAXXZ")
