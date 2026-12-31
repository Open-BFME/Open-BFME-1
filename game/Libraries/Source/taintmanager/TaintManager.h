#pragma once

// Include after the engine's SubsystemInterface declaration.
#include "../../../GameEngine/Source/Common/System/snapshot.h"

class TaintManagerImpl;

class TaintManager : public SubsystemInterface, public Snapshot
{
public:
    TaintManager();
    virtual ~TaintManager();
    virtual void init();
    virtual void reset();
    virtual void update();
    virtual void LoadPostProcess();
    virtual const char *GetSnapshotName();
    virtual void DoXfer(Xfer &xfer);
private:
    TaintManagerImpl *m_data;
};

typedef char CheckTaintManagerSize[sizeof(TaintManager) == 0x10 ? 1 : -1];
