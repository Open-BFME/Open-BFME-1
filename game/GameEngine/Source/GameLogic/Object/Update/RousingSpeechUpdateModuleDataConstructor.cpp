// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport
// Open-BFME5: RousingSpeechUpdateModuleData constructor.
// +0x270 is a vector<AsciiString>: the constructor's unwind funclet 0x00C0FB18
// destroys it through ILT 0x00026AB2 -> 0x000658A0, the matched vector<AsciiString>
// destructor. State 1 is established at 0x002654C0 before the +280 filter constructor.
// Original fragment types remain opaque.

#include "../../../../Include/Common/bfme_module_data_slots.h"

// BFME base view: named SpecialAbilityUpdate factory 0x00114140 allocates
// 0x254 bytes and calls ILT 0x0003F503 -> matched constructor 0x002A5AA0.
// This derived constructor calls that same base. Keep its witnessed size:
// BFME puts AudioEventRTS at +8/+78/+e8/+158, unlike the vendored Generals
// header, which begins with AsciiStrings. No compatible Code header exists.
class SpecialAbilityUpdateModuleData
{
public:
    SpecialAbilityUpdateModuleData();
    virtual ~SpecialAbilityUpdateModuleData();

private:
    unsigned char m_pad[0x250];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( SpecialAbilityUpdateModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( SpecialAbilityUpdateModuleData )
};

#include <vector>
#include "../../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

// Matched elsewhere at 0x000658A0; keep it out of this unit.
extern template _STL::vector<AsciiString>::~vector();
extern template _STL::_Vector_base<AsciiString, _STL::allocator<AsciiString> >::~_Vector_base();

class RS_Member
{
public:
    RS_Member();

private:
    unsigned int m_dummy;
};

// Named factory 0x0011C6C0 passes ILT 0x0002009A -> 0x00264AC0.
// Own table RVA 0x00CB6BB8 names BonusRadius/+254, SpeechDuration/+258,
// UpdateInterval/+25c, LeaderFX/+260, FollowerFX/+264, CreateWave/+268,
// WaveWidth/+26c, LevelUp/+27c and ObjectFilter/+280. Keep the existing
// raw four-byte views for floating-point and pointer fields. ModifierName
// uses the vector parser at +270, so its three fragments stay opaque.
class RousingSpeechUpdateModuleData : public SpecialAbilityUpdateModuleData
{
public:
    RousingSpeechUpdateModuleData();

    // Retail scalar wrapper 0x2657D0 calls ILT 0x1CCA1 to the separately
    // matched complete destructor at 0x265800. Do not synthesize it here.
    virtual ~RousingSpeechUpdateModuleData();

private:
    unsigned int m_bonusRadius;
    unsigned int m_speechDuration;
    unsigned int m_updateInterval;
    unsigned int m_leaderFX;
    unsigned int m_followerFX;
    unsigned char m_createWave;
    unsigned int m_waveWidth;
    _STL::vector<AsciiString> m_modifierNames; // +0x270
    unsigned char m_levelUp;
    RS_Member m_objectFilter;
};

// ??0RousingSpeechUpdateModuleData@@QAE@XZ
RousingSpeechUpdateModuleData::RousingSpeechUpdateModuleData()
    : m_bonusRadius(0), m_speechDuration(0), m_updateInterval(0),
      m_leaderFX(0), m_followerFX(0), m_createWave(0), m_waveWidth(0),
      m_levelUp(0)
{
}
