// cl: /DNDEBUG /MD /EHsc /Igame/GameEngine/Source/Common/System
//
// Open-BFME5: convert d_0010d090 (dump game/gen_asm/d_00104e40.asm) to standalone C++.
//
// GameState::DoXfer: slot 3 of GameState's Snapshot table 0x010893CC, confirmed by the
// thunk table. "this" is the Snapshot subobject at GameState+8, which is why the body's
// raw offsets are 8 below GameState's own.
//
// Callees resolved from targets/game/reverse/symbols.csv / targets/game/reverse/functions.csv:
//   Xfer::Version1() (game/GameEngine/Source/Common/System/Xfer.cpp) matches the
//     version-tag call exactly: Version{1,1} then operator==(Version&) at slot 0x28.
//   0x00048FAE -> Rva0010BFA0 (MidVirtualSlot90 xferUser-style forwarder,
//     game/GameEngine/Source/Common/MidVirtualSlot90Forwarders.cpp), called on the
//     saveFileType-shaped field.
//   0x000044CB -> ultimately CampaignManager::getCurrentCampaign (0x005BB510, pinned
//     in targets/game/reverse/symbols.csv).
//   0x0001D5A2 -> ultimately CampaignManager::getCurrentMissionNumber (0x005BBDB0,
//     matched in game/GameEngine/Source/GameClient/System/CampaignManager.cpp).
//   0x01336E50 -> AsciiString::TheEmptyString (targets/game/reverse/symbols.csv).
//   0x00887C90 -> UnicodeString::set(const UnicodeString&) (string_base.cpp); retail
//     folds AsciiString::set into the same address, so AsciiString-typed fields are
//     reinterpreted as UnicodeString for the .set() call only.
//   0x012F4CB0 -> TheCampaignManager.
//   __imp__GetLocalTime@4 -> 0x01358DB8.
//
// Xfer vtable slots (0x28 Version, 0x64 UnicodeString, 0x68 AsciiString, 0x78 int,
// 0x7c unsigned short) reused verbatim from the already-tracked
// game/Libraries/Source/xfer/xfer.h shim -- its comment documents the same
// slot table, derived from this family's retail bodies.

#include <windows.h>
#include "../../../../../Libraries/Source/xfer/xfer.h"

// ---- minimal string wrappers completing xfer.h's forward declarations ----
class UnicodeString {
public:
    char *m_data;
    void set(const UnicodeString &s);
};

#include "../../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

// ---- MidVirtualSlot90 forwarder (already matched/pinned) ----
class MidVirtualSlot90Receiver;
void Rva0010BFA0(MidVirtualSlot90Receiver *receiver, void *context);

// ---- CampaignManager (already-matched methods this body calls) ----
class Campaign;
class CampaignManager {
public:
    Campaign *getCurrentCampaign();
    int getCurrentMissionNumber();
};
extern CampaignManager *TheCampaignManager;

// ---- GameState as far as this body reads it ----
class SubsystemInterface {
public:
    virtual ~SubsystemInterface();
private:
    void *m_name;
};

class Snapshot {
public:
    virtual ~Snapshot();
protected:
    virtual void LoadPostProcess() = 0;
    virtual const char *GetSnapshotName() = 0;
    virtual void DoXfer(Xfer &xfer) = 0;
};

class GameState : public SubsystemInterface, public Snapshot {
protected:
    virtual void DoXfer(Xfer &xfer);

private:
    char _pad[0x10];             // +0x0c
    AsciiString srcLabel;        // +0x1c
    AsciiString mapLabel;        // +0x20
    unsigned short date[8];      // +0x24 .. +0x34 (year,month,day,dow,hour,min,sec,ms)
    AsciiString campaignSide;    // +0x34
    int missionNumber;           // +0x38
    UnicodeString description;   // +0x3c
    int saveFileType;            // +0x40
    AsciiString missionMapName;  // +0x44
};

void GameState::DoXfer(Xfer &xferRef)
{
    Xfer *xfer = &xferRef;
    Xfer::Version version;
    version.data[0] = 1;
    version.data[1] = 1;
    *xfer == version;

    Rva0010BFA0((MidVirtualSlot90Receiver *)(void *)xfer, &saveFileType);
    *xfer == missionMapName;

    SYSTEMTIME st;
    GetLocalTime(&st);

    date[0] = st.wYear;
    *xfer == date[0];
    date[1] = st.wMonth;
    *xfer == date[1];
    date[2] = st.wDay;
    *xfer == date[2];
    date[3] = st.wDayOfWeek;
    *xfer == date[3];
    date[4] = st.wHour;
    *xfer == date[4];
    date[5] = st.wMinute;
    *xfer == date[5];
    date[6] = st.wSecond;
    *xfer == date[6];
    date[7] = st.wMilliseconds;
    *xfer == date[7];

    *xfer == description;

    ((UnicodeString *)&mapLabel)->set(*(const UnicodeString *)&srcLabel);
    *xfer == mapLabel;

    CampaignManager *cm = TheCampaignManager;
    Campaign *camp = cm->getCurrentCampaign();
    if (camp)
    {
        UnicodeString *name = (UnicodeString *)((char *)camp + 4);
        ((UnicodeString *)&campaignSide)->set(*name);
        *xfer == campaignSide;

        cm = TheCampaignManager;
        missionNumber = cm->getCurrentMissionNumber();
        *xfer == missionNumber;
    }
    else
    {
        ((UnicodeString *)&campaignSide)->set(*(const UnicodeString *)&AsciiString::TheEmptyString);
        *xfer == campaignSide;

        missionNumber = -1;
        *xfer == missionNumber;
    }
}
