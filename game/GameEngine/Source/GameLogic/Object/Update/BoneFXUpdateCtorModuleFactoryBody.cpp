// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/vendor/stlport /Igame/Libraries/Source/WWVegas/WWMath
// readable body of ??1BoneFXUpdate@@MAE@XZ: game/GameEngine/Source/GameLogic/Object/Update/BoneFXUpdate.cpp
// ModuleFactory reaches this body through the named BoneFXUpdate constructor
// ILT at 0x0000264E, whose jump target is the retail body at 0x00288C50.

#include <vector>

#include "../../../../../Libraries/Source/math/MathCoord3D.h"

class Thing;
class ModuleData;
class Object;

enum ParticleSystemID
{
    INVALID_PARTICLE_SYSTEM_ID = 0
};

class BFU_DeepBase
{
public:
    BFU_DeepBase(Thing *, const ModuleData *);
    virtual ~BFU_DeepBase();

protected:
    const ModuleData *m_moduleData;
    Object *m_object;
};

class BFU_Iface1 { public: virtual void slot(); };
class BFU_Iface2 { public: virtual void slot(); };

class BFU_BehaviorBase : public BFU_DeepBase, public BFU_Iface1
{
public:
	BFU_BehaviorBase(Thing *thing, const ModuleData *moduleData)
		: BFU_DeepBase(thing, moduleData) {}
	virtual ~BFU_BehaviorBase() {}
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public BFU_BehaviorBase, public BFU_Iface2
{
public:
    UpdateModule(Thing *thing, const ModuleData *moduleData)
        : BFU_BehaviorBase(thing, moduleData),
          m_nextCallFrameAndPhase(0), m_indexInLogic(-1), m_updateState(-1)
    {
    }
	virtual ~UpdateModule() {}

private:
    unsigned int m_nextCallFrameAndPhase;
    int m_indexInLogic;
    int m_updateState;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BoneFXUpdate.h
class BoneFXUpdate : public UpdateModule
{
public:
    BoneFXUpdate(Thing *, const ModuleData *);

protected:
    virtual ~BoneFXUpdate();
	void killRunningParticleSystems();

private:
    std::vector<ParticleSystemID> m_particleSystemIDs;
    int m_nextFXFrame[4][8];
    int m_nextOCLFrame[4][8];
    int m_nextParticleSystemFrame[4][8];
    Coord3D m_FXBonePositions[4][8];
    Coord3D m_OCLBonePositions[4][8];
    Coord3D m_PSBonePositions[4][8];
    int m_curBodyState;
    bool m_bonesResolved[4];
    bool m_active;
};

// ??0BoneFXUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
BoneFXUpdate::BoneFXUpdate(Thing *thing, const ModuleData *moduleData)
    : UpdateModule(thing, moduleData)
{
    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 8; ++j)
        {
            m_nextFXFrame[i][j] = -1;
            m_nextOCLFrame[i][j] = -1;
            m_nextParticleSystemFrame[i][j] = -1;
            m_FXBonePositions[i][j].x = 0.0f;
            m_FXBonePositions[i][j].y = 0.0f;
            m_FXBonePositions[i][j].z = 0.0f;
            m_OCLBonePositions[i][j].x = 0.0f;
            m_OCLBonePositions[i][j].y = 0.0f;
            m_OCLBonePositions[i][j].z = 0.0f;
            m_PSBonePositions[i][j].x = 0.0f;
            m_PSBonePositions[i][j].y = 0.0f;
            m_PSBonePositions[i][j].z = 0.0f;
        }
        m_bonesResolved[i] = false;
    }
    m_particleSystemIDs.clear();
    m_active = false;
    m_curBodyState = 0;
}

// ??1BoneFXUpdate@@MAE@XZ
BoneFXUpdate::~BoneFXUpdate()
{
	killRunningParticleSystems();
}
