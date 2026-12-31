// cl: /O2 /Ob2 /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/GameEngine/Source/Common/System /Igame/GameEngine/Include /Igame/GameEngine/Include/Precompiled /Igame/Libraries/Source/WWVegas/WWLib
#include "PreRTS.h"
#include "subsystem_interface.h"
#include "snapshot.h"
#include "xfer.h"
#include "taintmanager_impl.h"

// GameEngine::init uses this constructor spelling for TaintManager.
class Rva00880F00Subsystem : public SubsystemInterface, public Snapshot
{
public:
    Rva00880F00Subsystem();
    virtual ~Rva00880F00Subsystem();
    virtual void init();
    virtual void reset();
    virtual void update();
    virtual void LoadPostProcess();
    virtual const char *GetSnapshotName();
    virtual void DoXfer(Xfer &xfer);
private:
    TaintManagerImpl *m_data;
};

Rva00880F00Subsystem::Rva00880F00Subsystem()
{
    m_data = new TaintManagerImpl;
}

Rva00880F00Subsystem::~Rva00880F00Subsystem()
{
    delete m_data;
}

void Rva00880F00Subsystem::init()
{
    m_data->bfmeReset();
    Region3D region;
    region.lo.x = 0.0f;
    region.lo.y = 0.0f;
    region.lo.z = 0.0f;
    region.hi.x = 0.0f;
    region.hi.y = 0.0f;
    region.hi.z = 0.0f;
    m_data->SetExtents(&region, 0.0f);
}

void Rva00880F00Subsystem::reset()
{
    init();
}

void Rva00880F00Subsystem::update()
{
    m_data->update();
}

void Rva00880F00Subsystem::LoadPostProcess()
{
}

const char *Rva00880F00Subsystem::GetSnapshotName()
{
    return "TaintManager";
}

void Rva00880F00Subsystem::DoXfer(Xfer &xfer)
{
    Xfer::Version version;
    version.data[0] = 1;
    version.data[1] = 1;
    xfer == version;
    reinterpret_cast<BfmeSinkA *>(m_data)->bfmeAccept(
        reinterpret_cast<BfmeFlagTarget *>(&xfer));
}
