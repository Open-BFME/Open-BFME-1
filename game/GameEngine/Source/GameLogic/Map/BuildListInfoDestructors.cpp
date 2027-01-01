// cl: /DNDEBUG /MD /EHsc

#include "../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"
#include "../../Common/System/snapshot.h"
#include "../../../../Libraries/Source/xfer/xfer.h"
#include "../../../../Libraries/Include/Lib/Coord2D.h"
#include "../../../../Libraries/Include/Lib/Coord3D.h"

// Keep the original inline destructor layer over the canonical string type:
// direct AsciiString members exchange ESI/EDI allocation in this retail body.
// This wrapper adds no storage and delegates the same 0x00887940 teardown.
class BuildListInfoAsciiString : public AsciiString
{
public:
    BuildListInfoAsciiString() {}
    BuildListInfoAsciiString(const AsciiString &that) : AsciiString(that) {}
    ~BuildListInfoAsciiString() {}
};

class MidVirtualSlot90Receiver;
Xfer &Rva0010C3C0(MidVirtualSlot90Receiver *receiver, void *value);

// Complete destructor 0x00194320 also emits scalar wrapper 0x00195550.
// Constructor 0x00194210, its installed vtable, and named SidesList callers
// independently establish the BuildListInfo identity and string fields.
// This unit owns the class's four-slot Snapshot table at 0x00C9C004; retail's
// thunk table confirms each virtual's spelling.
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/SidesList.h
class BuildListInfo : public Snapshot
{
public:
    enum { MAX_RESOURCE_GATHERERS = 10 };

    BuildListInfo();

    void deleteInstance()
    {
        delete this;
    }

    BuildListInfo *getNext() const
    {
        return m_nextBuildList;
    }

    void setNextBuildList(BuildListInfo *next)
    {
        m_nextBuildList = next;
    }

    BuildListInfoAsciiString m_buildingName;           // +0x04
    BuildListInfoAsciiString m_templateName;           // +0x08
    Coord3D m_location;                             // +0x0C
    Coord2D m_rallyPointOffset;                     // +0x18
    float m_angle;                                  // +0x20
    bool m_isInitiallyBuilt;                        // +0x24
    unsigned int m_numRebuilds;                     // +0x28
    BuildListInfo *m_nextBuildList;                 // +0x2C
    BuildListInfoAsciiString m_script;                 // +0x30
    int m_health;                                   // +0x34
    bool m_whiner;                                  // +0x38
    bool m_unsellable;                              // +0x39
    bool m_repairable;                              // +0x3A
    bool m_automaticallyBuild;                      // +0x3B
    void *m_renderObj;                              // +0x3C
    void *m_shadowObj;                              // +0x40
    bool m_selected;                                // +0x44
    int m_objectID;                                 // +0x48
    unsigned int m_objectTimestamp;                 // +0x4C
    bool m_underConstruction;                       // +0x50
    int m_resourceGatherers[MAX_RESOURCE_GATHERERS]; // +0x54
    bool m_isSupplyBuilding;                        // +0x7C
    int m_desiredGatherers;                         // +0x80
    int m_currentGatherers;                         // +0x84
    bool m_priorityBuild;                           // +0x88

public:
    virtual ~BuildListInfo();

protected:
    virtual void LoadPostProcess();
    virtual const char *GetSnapshotName();
    virtual void DoXfer(Xfer &xfer);
};

typedef char BuildListInfoSize8C[(sizeof(BuildListInfo) == 0x8C) ? 1 : -1];

// Zero Hour's Coord3D::zero. The inlined call keeps these stores after the
// member initializers' constants, as retail has them.
static inline void zeroCoord3D(Coord3D &value)
{
    value.x = 0.0f;
    value.y = 0.0f;
    value.z = 0.0f;
}

// ??0BuildListInfo@@QAE@XZ
BuildListInfo::BuildListInfo() :
    m_nextBuildList(0),
    m_renderObj(0),
    m_shadowObj(0),
    m_isInitiallyBuilt(false),
    m_numRebuilds(0),
    m_angle(0),
    m_script(AsciiString::TheEmptyString),
    m_health(100),
    m_whiner(true),
    m_unsellable(false),
    m_repairable(true),
    m_objectID(0),
    m_objectTimestamp(0),
    m_underConstruction(false),
    m_isSupplyBuilding(false),
    m_desiredGatherers(0),
    m_currentGatherers(0),
    m_automaticallyBuild(true),
    m_priorityBuild(false),
    m_buildingName(AsciiString::TheEmptyString)
{
    zeroCoord3D(m_location);
    m_rallyPointOffset.x = 0.0f;
    m_rallyPointOffset.y = 0.0f;
    m_selected = false;

    int i;
    for (i = 0; i < MAX_RESOURCE_GATHERERS; i++)
        m_resourceGatherers[i] = 0;
}

// ??1BuildListInfo@@UAE@XZ
BuildListInfo::~BuildListInfo()
{
    register BuildListInfo *next;
    if (m_nextBuildList) {
        register BuildListInfo *cur = m_nextBuildList;
        while (cur) {
            next = cur->getNext();
            cur->setNextBuildList(0);
            cur->deleteInstance();
            cur = next;
        }
    }
}

// ?DoXfer@BuildListInfo@@MAEXAAVXfer@@@Z
void BuildListInfo::DoXfer(Xfer &xfer)
{
    if (xfer.IsLightCRC())
        return;

    Xfer::Version version;
    version.data[0] = 1;
    version.data[1] = 1;
    xfer == version;

    xfer == m_buildingName;
    xfer == m_templateName;
    xfer == (Coord3DBase &)m_location;
    xfer == m_rallyPointOffset;
    xfer == m_angle;
    xfer == m_isInitiallyBuilt;
    xfer == m_numRebuilds;
    xfer == m_script;
    xfer == m_health;
    xfer == m_whiner;
    xfer == m_unsellable;
    xfer == m_repairable;
    xfer == m_automaticallyBuild;
    Rva0010C3C0((MidVirtualSlot90Receiver *)&xfer, &m_objectID);
    xfer == m_objectTimestamp;
    xfer == m_underConstruction;
    for (int i = 0; i < MAX_RESOURCE_GATHERERS; ++i)
        Rva0010C3C0((MidVirtualSlot90Receiver *)&xfer, &m_resourceGatherers[i]);
    xfer == m_isSupplyBuilding;
    xfer == m_desiredGatherers;
    xfer == m_priorityBuild;
    xfer == m_currentGatherers;
}

// ?LoadPostProcess@BuildListInfo@@MAEXXZ
void BuildListInfo::LoadPostProcess()
{
}

// ?GetSnapshotName@BuildListInfo@@MAEPBDXZ
const char *BuildListInfo::GetSnapshotName()
{
    return "BuildListInfo";
}
