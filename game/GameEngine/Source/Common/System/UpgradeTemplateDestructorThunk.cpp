// cl: /DNDEBUG /MD /EHsc
// readable body of ??1UpgradeTemplate@@MAE@XZ: game/GameEngine/Source/Common/System/Upgrade.cpp
// Open-BFME5: lift MASM dump to standalone C++ thunk.
//
// Named members come from retail's INI field table at 0x00C88B60 joined to
// upstream's m_upgradeFieldParseTable on the key: retail supplies the offset,
// upstream only the name. BuildTime (+0x18) and BuildCost (+0x1C) are named in
// the assignment TU but not here -- this TU covers them with one padding run,
// and a name on a padding array would be a claim about a layout it does not
// make.

// The canonical string: its inlined destructor calls releaseBuffer (0x00887940) in the
// body, while the unwind funclets go through the out-of-line destructor (0x0005EE90).
#include "../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"
typedef AsciiString UpgradeStringMember;

// Both 0x6C-padded members are released through the ILT at 0x00026F35, which
// jumps to the AudioEventRTS destructor at 0x000B31F0, so both carry that
// class's name and its BFME 0x70-byte footprint (vptr + 0x6C).  The destructor
// is declared non-virtual because that call site is the SCALAR AudioEventRTS
// destructor the ledger names at 0x000B31F0; the 77-byte virtual body at
// 0x000CFA40 is a different address.  The vptr is spelled as a member so the
// footprint stays 0x70.
class AudioEventRTS
{
public:
    ~AudioEventRTS();

private:
    void *m_vptr;               // +0x00
    unsigned char m_data[0x6c];
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Upgrade.h
class UpgradeTemplate
{
protected:
    virtual ~UpgradeTemplate();

private:
    unsigned int m_type;
    UpgradeStringMember m_member08;
    unsigned char m_pad0c[4];
    UpgradeStringMember m_displayNameLabel;
    UpgradeStringMember m_member14;
    unsigned char m_pad18[0x0c];
    UpgradeStringMember m_member24;
    AudioEventRTS m_researchSound;
    AudioEventRTS m_unitSpecificSound;
    unsigned char m_pad108[8];
    UpgradeStringMember m_buttonImageName;
    unsigned char m_pad114[4];
    UpgradeStringMember m_member118;
};

// ??1UpgradeTemplate@@MAE@XZ
UpgradeTemplate::~UpgradeTemplate()
{
}
