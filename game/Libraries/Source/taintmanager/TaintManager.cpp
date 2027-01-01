// cl: /O2 /Ob2 /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/GameEngine/Source/Common/System /Igame/GameEngine/Include /Igame/GameEngine/Include/Precompiled /Igame/Libraries/Source/WWVegas/WWLib
#include "PreRTS.h"
#include "../subsystem/SubsystemInterface.h"
#include "TaintManager.h"
#include "../xfer/xfer.h"
#include "taintmanager_impl.h"

TaintManager::TaintManager()
{
    m_data = new TaintManagerImpl;
}

TaintManager::~TaintManager()
{
    delete m_data;
}

void TaintManager::init()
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

void TaintManager::reset()
{
    init();
}

void TaintManager::update()
{
    m_data->update();
}

void TaintManager::LoadPostProcess()
{
}

const char *TaintManager::GetSnapshotName()
{
    return "TaintManager";
}

void TaintManager::DoXfer(Xfer &xfer)
{
    Xfer::Version version;
    version.data[0] = 1;
    version.data[1] = 1;
    xfer == version;
    reinterpret_cast<BfmeSinkA *>(m_data)->bfmeAccept(
        reinterpret_cast<BfmeFlagTarget *>(&xfer));
}
