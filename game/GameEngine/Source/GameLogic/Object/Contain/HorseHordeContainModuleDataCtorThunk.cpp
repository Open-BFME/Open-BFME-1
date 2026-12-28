// Open-BFME5: HorseHordeContainModuleData constructor reconstruction.
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport

#include <list>
#include <set>
#include <vector>

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

class BFMERetailAsciiString
{
public:
    BFMERetailAsciiString() : m_data(0) {}
    ~BFMERetailAsciiString() { releaseBuffer(); }
    void releaseBuffer();
    void set(const BFMERetailAsciiString &);
private:
    void *m_data;
};

// The three declarations below (StringBase<char>::set, and the two class
// destructors) are layout-only in this TU: retail 0x002472D0 initialises the
// Horse/HordeContain module data with plain stores and reaches no such call, so
// no reference to them is emitted and no route to a retail body is needed.

#include "ascii_string.h"

class BfmeHordeContainSplitResultList
{
public:
    virtual void slot0();
    ~BfmeHordeContainSplitResultList();
};

class AudioEventRTS
{
public:
    ~AudioEventRTS();
private:
    unsigned char m_data[0x70];
};

class Rva002472D0AudioEntry
{
private:
    BFMERetailAsciiString m_00;
    BFMERetailAsciiString m_04;
    AudioEventRTS m_08;
    AudioEventRTS m_78;
};
class Rva002472D0TwoAsciiEntry
{
private:
    BFMERetailAsciiString m_00;
    BFMERetailAsciiString m_04;
};
class Rva002472D0OneAsciiEntry
{
private:
    BFMERetailAsciiString m_00;
};

typedef _STL::_Rb_tree<int, int,
    _STL::_Identity<int>, _STL::less<int>,
    _STL::allocator<int> > Rva002472D0TreeK4;

#include "../../../../Include/Common/bfme_module_data_slots.h"
extern "C" void __identifier( "?m@Gen_00115f10@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva00115F20Self@@QBEPAXXZ" )() throw( ... );

// The constructor calls this shared ICF-folded base body through its named
// ILT.  The Horse identity is established by the factory/vtable path; this
// base spelling only selects the existing 0x3D055 constructor candidate.
class HordeGarrisonContainModuleDataBase
{
public:
    HordeGarrisonContainModuleDataBase();
    virtual ~HordeGarrisonContainModuleDataBase();
private:
    unsigned char m_004_to_223[0x220];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( HordeGarrisonContainModuleDataBase )
	BFME_MODULE_DATA_OWN_SLOTS( HordeGarrisonContainModuleDataBase )
};
struct Rva002472D0Config
{
    unsigned int m_268;
    unsigned int m_26c;
    unsigned char m_thisFormationIsTheMainFormation;
    unsigned char m_pad271[3];
    unsigned int m_backUpMinDelayTime;
    unsigned int m_backUpMaxDelayTime;
    float m_backUpMinDistance;
    float m_backUpMaxDistance;
    float m_backupPercentage;
    unsigned int m_cowerRadius;

    Rva002472D0Config()
    {
        m_268 = 0;
        m_26c = 0;
        m_backUpMinDelayTime = 2;
        m_backUpMaxDelayTime = 15;
        m_backUpMinDistance = 3.0f;
        m_backUpMaxDistance = 5.0f;
        m_backupPercentage = 0.5f;
        m_cowerRadius = 0;
        m_thisFormationIsTheMainFormation = 1;
    }
};

typedef char Rva002472D0ConfigSizeCheck[(sizeof(Rva002472D0Config) == 0x24) ? 1 : -1];

struct Rva002472D0Pod298
{
    unsigned int m_298;
    unsigned int m_29c;
    unsigned int m_2a0;

    Rva002472D0Pod298()
    {
        m_298 = 0;
        m_29c = 0;
        m_2a0 = 0;
    }
};

struct Rva002472D0Tail
{
    volatile unsigned char m_usePorcupineBody;
    unsigned char m_pad2c9[3];
    unsigned int m_forcedLocomotorSet;
    volatile unsigned char m_machineAllowed;
    unsigned char m_pad2d1[3];
    volatile unsigned int m_machineType;
    unsigned char m_useSlowHordeMovement;
    unsigned char m_pad2d9[3];
    float m_narrowPassageScale;
    float m_meleeAttackLeashDistance;
    unsigned int m_evaEventLastMemberDeath;
    unsigned char m_rankSplit;
    unsigned char m_pad2e9[3];
    unsigned int m_splitHordeNumber;
    unsigned char m_notComboFormation;
    unsigned char m_updateWeaponSetFlagsOnHordeToo;
    unsigned char m_useMarchingAnims;
    unsigned char m_2f3;

    Rva002472D0Tail()
    {
        unsigned int minusOne = 0xffffffff;
        m_forcedLocomotorSet = minusOne;
        m_usePorcupineBody = 0;
        _ReadWriteBarrier();
        m_machineAllowed = 0;
        m_machineType = 0;
        _ReadWriteBarrier();
        m_evaEventLastMemberDeath = minusOne;
        m_useSlowHordeMovement = 1;
        m_rankSplit = 0;
        m_splitHordeNumber = 0;
        m_notComboFormation = 0;
        m_updateWeaponSetFlagsOnHordeToo = 0;
        m_useMarchingAnims = 0;
        m_narrowPassageScale = 0.4f;
        m_meleeAttackLeashDistance = 60.0f;
    }
};
typedef char Rva002472D0TailSizeCheck[(sizeof(Rva002472D0Tail) == 0x2c) ? 1 : -1];

class HorseHordeContainModuleData : public HordeGarrisonContainModuleDataBase
{
public:
    HorseHordeContainModuleData();
    virtual ~HorseHordeContainModuleData();
private:
    std::vector<BfmeHordeContainSplitResultList *> m_224;
    std::vector<Rva002472D0AudioEntry *> m_230;
    std::vector<Rva002472D0TwoAsciiEntry *> m_23c;
    AsciiString m_248;
    std::list<int> m_24c;
    Rva002472D0TreeK4 m_250;
    Rva002472D0TreeK4 m_25c;
    Rva002472D0Config m_config;
    std::vector<AsciiString> m_28c;
    Rva002472D0Pod298 m_pod298;
    std::vector<Rva002472D0OneAsciiEntry *> m_2a4;
    std::vector<AsciiString> m_2b0;
    std::vector<AsciiString> m_2bc;
    Rva002472D0Tail m_tail;

public:
	BFME_TABLE_SLOT( moduleDataSlot06, HordeGarrisonContainModuleDataBase, "?m@Gen_00115f10@@QAE_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot13, HordeGarrisonContainModuleDataBase, "?get@Rva00115F20Self@@QBEPAXXZ" )
};
typedef char Rva002472D0SizeCheck[(sizeof(HorseHordeContainModuleData) == 0x2f4) ? 1 : -1];

HorseHordeContainModuleData::HorseHordeContainModuleData()
{
}
