// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// readable body of ??0BridgeBehaviorModuleData@@QAE@XZ: game/GameEngine/Source/GameLogic/Object/Behavior/BridgeBehavior.cpp
// Open-BFME5: clean C++ lift of the retail BridgeBehavior module-data constructor.

#include <list>

#include "../../../../Include/Common/ScalarTypes.h"

#include "ascii_string.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BridgeBehavior.h
struct TimeAndLocationInfo
{
	UnsignedInt delay;
	AsciiString boneName;
};

class FXList;
class ObjectCreationList;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BridgeBehavior.h
struct BridgeFXInfo
{
	const FXList *fx;
	TimeAndLocationInfo timeAndLocationInfo;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BridgeBehavior.h
struct BridgeOCLInfo
{
	const ObjectCreationList *ocl;
	TimeAndLocationInfo timeAndLocationInfo;
};

extern "C" const int __identifier("??_7BehaviorModuleData@@6B@")[];
extern "C" const int __identifier("??_7BridgeBehaviorModuleData@@6B@")[];

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModuleData
{
public:
	BehaviorModuleData() {}
	BehaviorModuleData(void *vptr) { m_vptr = vptr; }
	inline ~BehaviorModuleData()
	{
		m_vptr = const_cast<int *>(__identifier("??_7BehaviorModuleData@@6B@"));
	}

	void *m_vptr;

private:
	int m_data;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BridgeBehavior.h
class BridgeBehaviorModuleData : public BehaviorModuleData
{
public:
	BridgeBehaviorModuleData();
	~BridgeBehaviorModuleData();

private:
	float m_lateralScaffoldSpeed;
	float m_verticalScaffoldSpeed;
	std::list<BridgeFXInfo> m_fx;
	std::list<BridgeOCLInfo> m_ocl;
};

BridgeBehaviorModuleData::BridgeBehaviorModuleData()
	: BehaviorModuleData(const_cast<int *>(__identifier("??_7BridgeBehaviorModuleData@@6B@")))
{
	m_lateralScaffoldSpeed = 1.0f;
	m_verticalScaffoldSpeed = 1.0f;
}
