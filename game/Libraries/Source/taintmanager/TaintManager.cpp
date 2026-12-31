// cl: /O2 /Ob2 /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/GameEngine/Source/Common/System /Igame/GameEngine/Include /Igame/GameEngine/Include/Precompiled /Igame/Libraries/Source/WWVegas/WWLib
#include "PreRTS.h"
#include "subsystem_interface.h"
#include "snapshot.h"

#include "../../Include/Lib/Coord3D.h"

struct Region3D
{
    Coord3D lo;
    Coord3D hi;
};

struct BfmeFlagPair
{
    bool m_bfmeFirst;
    bool m_bfmeSecond;
};

class BfmeFlagTarget
{
public:
	virtual void bfmeSlot0(void);
	virtual bool bfmeSlot1(void);
	virtual void bfmeSlot2(void);
	virtual bool bfmeSlot3(void);
	virtual bool bfmeSlot4(void);
	virtual void bfmeSlot5(void);
	virtual void bfmeSlot6(void);
	virtual void bfmeSlot7(void);
	virtual void bfmeSlot8(void);
	virtual void bfmeSlot9(void);
	virtual void bfmeDescribe(BfmeFlagPair *flags);		// slot 10, vtable+0x28
};

class BfmeSinkA
{
public:
    void bfmeAccept(BfmeFlagTarget *target);
};

class Gen_008812D0
{
public:
    Gen_008812D0();
    ~Gen_008812D0();
    void update();
    void bfmeReset();
    void bfmeSetRegion(const Region3D *region, Real cellSize);
private:
    unsigned char m_data[0x30];
};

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
    Gen_008812D0 *m_data;
};

Rva00880F00Subsystem::Rva00880F00Subsystem()
{
    m_data = new Gen_008812D0;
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
    m_data->bfmeSetRegion(&region, 0.0f);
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
    BfmeFlagPair flags;
    flags.m_bfmeFirst = true;
    flags.m_bfmeSecond = true;
    BfmeFlagTarget *target = reinterpret_cast<BfmeFlagTarget *>(&xfer);
    target->bfmeDescribe(&flags);
    reinterpret_cast<BfmeSinkA *>(m_data)->bfmeAccept(target);
}
