// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/bfmekindof /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main
// stlport
#define BFME_STLP_NODE_ALLOC 1
#define Matrix4x4 Matrix4  // BFME renamed it
#define __PLACEMENT_VEC_NEW_INLINE  // always.h/GameMemory.h define array placement-new themselves

#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#include "Common/KindOf.h"

extern "C" const BitFlags<192> __identifier("?KINDOFMASK_NONE@@3V?$BitFlags@$0MA@@@B");

// Object position and the scalar at +0xBC are read directly in retail.
class Object
{
public:
	unsigned char m_unreconstructed_00[0x38];
	Coord3D m_position;
	unsigned char m_unreconstructed_44[0xbc - 0x44];
	float m_unreconstructed_bc;
};

extern "C" void * const __identifier("??_7PartitionFilter@@6B@");
extern "C" void * const __identifier("??_7PartitionFilterAcceptByKindOf@@6B@");

class PartitionFilter
{
public:
	PartitionFilter() : m_next(0) {}
	PartitionFilter(void *vptr) { m_next = 0; m_vptr = vptr; }
	inline ~PartitionFilter() { m_vptr = const_cast<void *>(static_cast<const void *>(&__identifier("??_7PartitionFilter@@6B@"))); }
	void *m_vptr;
	PartitionFilter *m_next;
};

// The six-word copy view preserves the existing constructor declaration.
// The retail predicate restricts the final word to 21 meaningful bits.
class PartitionFilterAcceptByKindOf : public PartitionFilter
{
public:
	// ??0PartitionFilterAcceptByKindOf@@QAE@ABV?$BitFlags@$0MA@@@0@Z present-unmatched
	__declspec(noinline) PartitionFilterAcceptByKindOf(const BitFlags<192> &mustBeSet, const BitFlags<192> &mustBeClear)
		: PartitionFilter(const_cast<void *>(static_cast<const void *>(&__identifier("??_7PartitionFilterAcceptByKindOf@@6B@")))),
		  m_mustBeSet(mustBeSet), m_mustBeClear(mustBeClear) {}
private:
	BitFlags<192> m_mustBeSet, m_mustBeClear;
};

class PartitionManager
{
public:
	Object *getClosestObject(const Coord3D *pos, float maxDist, int dc, PartitionFilter *filter);
};

extern PartitionManager *ThePartitionManager;
extern float __cdecl GetGameLogicRandomValueReal(float lo, float hi, char *file, int line);

// The matched 0x002C12E0 caller passes this receiver without adjustment.
class Rva002BD940Owner
{
public:
	void bfmeGo002BD940();

	unsigned char m_unreconstructed_00[8];
	Object *m_owner008;
};

// ?bfmeGo002BD940@Rva002BD940Owner@@QAEXXZ
void Rva002BD940Owner::bfmeGo002BD940()
{
	Object *owner = m_owner008;
	float rawRadius = owner->m_unreconstructed_bc;
	Coord3D pos;
	pos.x = owner->m_position.x;
	pos.y = owner->m_position.y;
	pos.z = owner->m_position.z;

	PartitionFilterAcceptByKindOf filterKind(BitFlags<192>(BitFlags<192>::kInit, 7, 10, 11), *(const BitFlags<192> *)&__identifier("?KINDOFMASK_NONE@@3V?$BitFlags@$0MA@@@B"));

	Object *target = ThePartitionManager->getClosestObject(&pos, rawRadius * 2.0f, 0, &filterKind);
	if (target)
	{
		Coord3D delta;
		delta.x = pos.x - target->m_position.x;
		delta.y = pos.y - target->m_position.y;
		delta.z = 0.0f;
		delta.normalize();

		delta.scale(2.0f);
		delta.x += GetGameLogicRandomValueReal(-0.1f, 0.1f, "F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Update\\AIUpdate\\GiantBirdAIUpdate.cpp", 3655);
		delta.y += GetGameLogicRandomValueReal(-0.1f, 0.1f, "F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Update\\AIUpdate\\GiantBirdAIUpdate.cpp", 3656);
		// Preserve the retail x87 load order for the position operands.
		pos.x = *(const volatile float *)&pos.x + delta.x;
		pos.y = *(const volatile float *)&pos.y + delta.y;
		pos.z = *(const volatile float *)&pos.z + delta.z;
		((Thing *)owner)->setPosition(&pos);
	}
}
