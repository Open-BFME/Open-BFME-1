// cl: /DNDEBUG /MD /EHsc
// readable body of ??1Radar@@UAE@XZ: game/GameEngine/Source/Common/System/Radar.cpp
// Open-BFME5: lift the retail Radar destructor to clean C++.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva001076C0Empty@@YAXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?newMap@Radar@@UAEXPAVTerrainLogic@@@Z")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?queueTerrainRefresh@Radar@@UAEXXZ")() throw(...);
extern "C" void __identifier("?refreshTerrain@Radar@@UAEXPAVTerrainLogic@@@Z")() throw(...);
extern "C" void __identifier("?reset@Radar@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?update@Rva001077D0Radar@@QAEXXZ")() throw(...);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Snapshot.h
class Xfer;

class Snapshot
{
public:
    virtual ~Snapshot() {}
    virtual void crc(Xfer *) = 0;
    virtual void xfer(Xfer *) = 0;
    virtual void loadPostProcess() = 0;
	BFME_TABLE_BASE
};

class __declspec(novtable) SubsystemInterface
{
public:
    SubsystemInterface();
    virtual ~SubsystemInterface();

private:
    unsigned m_name;
public:
	BFME_TABLE_BASE
	virtual void table2Slot01() = 0;
	BFME_TABLE_SLOT( table2Slot02, SubsystemInterface, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( table2Slot03, SubsystemInterface, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	virtual void table2Slot04() = 0;
	virtual void table2Slot05() = 0;
	BFME_TABLE_SLOT( table2Slot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( table2Slot07, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( table2Slot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

class RadarEventReference
{
public:
    virtual void release(int);
    int m_referenceCount;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Radar.h
class Radar : public Snapshot, public SubsystemInterface
{
protected:
    void deleteListResources();

private:
    struct RadarEvent
    {
        int m_type;
        bool m_active;
        unsigned char m_padding[0x47];
        RadarEventReference *m_reference;

        RadarEvent() : m_reference(0) {}

        ~RadarEvent()
        {
            RadarEventReference *reference = m_reference;
            if (reference != 0)
            {
                int referenceCount = --reference->m_referenceCount;
                if (referenceCount <= 0)
                {
                    reference->release(1);
                }
            }
        }
    };

    bool m_radarHidden;
    bool m_radarForceOn;
    void *m_objectList;
    void *m_localObjectList;
    float m_terrainAverageZ;
    float m_waterAverageZ;
    float m_xSample;
    float m_ySample;
    RadarEvent m_event[64];

public:
    virtual ~Radar();
	BFME_TABLE_SLOT( tableSlot04, Snapshot, "?refreshTerrain@Radar@@UAEXPAVTerrainLogic@@@Z" )
	BFME_TABLE_SLOT( tableSlot05, Snapshot, "?queueTerrainRefresh@Radar@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot06, Snapshot, "?newMap@Radar@@UAEXPAVTerrainLogic@@@Z" )
	virtual void tableSlot07() = 0;
	virtual void tableSlot08() = 0;
	virtual void tableSlot09() = 0;
	virtual void tableSlot10() = 0;
	virtual void tableSlot11() = 0;
	BFME_TABLE_SLOT( table2Slot01, SubsystemInterface, "?Rva001076C0Empty@@YAXXZ" )
	BFME_TABLE_SLOT( table2Slot04, SubsystemInterface, "?reset@Radar@@UAEXXZ" )
	BFME_TABLE_SLOT( table2Slot05, SubsystemInterface, "?update@Rva001077D0Radar@@QAEXXZ" )
};

Radar::~Radar()
{
    deleteListResources();
}
