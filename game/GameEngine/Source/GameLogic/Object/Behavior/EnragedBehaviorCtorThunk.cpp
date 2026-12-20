// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: EnragedBehavior module ctor.

class Thing;
class ModuleData;
class Object;
#include "../../../../Include/GameLogic/Module/UpdateSleepTime.h"

class PB_DeepBase
{
public:
    PB_DeepBase(Thing *, const ModuleData *);
    virtual ~PB_DeepBase();

protected:
    void *m_p4;
    Object *m_object;
};

class EnragedBehaviorIface1 { public: virtual void slot(); };
class EnragedBehaviorIface2 { public: virtual void slot(); };

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public PB_DeepBase, public EnragedBehaviorIface1,
    public EnragedBehaviorIface2
{
public:
    UpdateModule(Thing *thing, const ModuleData *moduleData)
        : PB_DeepBase(thing, moduleData), m_nextCallFrameAndPhase(0), m_indexInLogic(-1), m_f1c(-1) {}

protected:
    void setWakeFrame(Object *, UpdateSleepTime);
    Object *getObject() const { return m_object; }

private:
    unsigned int m_nextCallFrameAndPhase;
    int m_indexInLogic;
    int m_f1c;
};

class EnragedBehavior : public UpdateModule
{
public:
    EnragedBehavior(Thing *, const ModuleData *);
    virtual ~EnragedBehavior();

private:
    unsigned int m_f20;
};

// ??0EnragedBehavior@@QAE@PAVThing@@PBVModuleData@@@Z
EnragedBehavior::EnragedBehavior(Thing *thing, const ModuleData *moduleData)
    : UpdateModule(thing, moduleData), m_f20(0)
{
    setWakeFrame(getObject(), UPDATE_SLEEP_NONE);
}
