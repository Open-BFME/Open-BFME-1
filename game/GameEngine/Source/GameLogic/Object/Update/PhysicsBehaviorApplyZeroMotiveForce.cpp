// cl: /DNDEBUG /MD /EHsc
//
// Retail 0x0029B310: PhysicsBehavior thiscall that builds a zero Coord3D and
// passes it to rva0029AC40. ecx is forwarded as this.

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
struct Coord3D
{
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
	Coord3D zero;
	zero.x = 0;
	zero.y = 0;
	zero.z = 0;
	rva0029AC40(&zero);
}

// Retail calls this body through its incremental-link thunk.
#pragma comment(linker, "/alternatename:?rva0029AC40@PhysicsBehavior@@QAEXPBUCoord3D@@@Z=?j_0002a284@@YAXXZ")
