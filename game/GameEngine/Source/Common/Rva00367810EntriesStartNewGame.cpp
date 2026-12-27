// ?startNewGame@Rva00367810Entries@@QAEXXZ
// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHs-c-
// stlport
// Retail 0x00367470 through RET at 0x00367701: 658 bytes, not ledger 644.
// Identity retained from stash: GameLogic::startNewGame invokes this store.
#include <bitset>
#include "../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"
struct Rva00367810AsciiView { struct Header { int ref; unsigned short length; unsigned short cap; } *m_data; };
static inline bool rva00367810IsEmpty(const AsciiString &s) { const Rva00367810AsciiView &v = (const Rva00367810AsciiView &)s; return (v.m_data ? v.m_data->length : 0) == 0; }
typedef unsigned char ByteBool;
class GameLogic {
    public: bool _bfme_isInLivingWorldCampaign();
    char m_lead[0x90];
    ByteBool m_byte90;
};
extern GameLogic *TheGameLogic;
struct Rva002EE330PlayerList {
    char m_unmodelled[0xc];
    void *m_campaign;
};
class PlayerList;
extern PlayerList *ThePlayerList;
extern "C" void __identifier("?rva000D42A0ReplaceSciences@Player@@QAEXABV?$vector@W4ScienceType@@V?$allocator@W4ScienceType@@@_STL@@@_STL@@@Z")() throw(...);
extern "C" void __identifier("?bfmeFindND@BfmeThingND@@QAEPAUBfmeNodeND@@PBI@Z")() throw(...);
extern "C" void __identifier("?finish@Rva003677B0Entry@@QAEXPBVBfmePointNC@@_N@Z")() throw(...);
// Typed calls through existing ILT symbols retain their address identity.
// 1E056 -> D42A0 takes a three-word campaign value by pointer.
// 1DF16 -> 10B500 selects the next upgrade from a 192-bit mask.
// 3FE09 -> 367010 takes a coordinate pair and a one-byte flag.
struct Call367470 {
};
template<class R, class A> __forceinline R call1(void (*raw)(), void *self, A a) {
    typedef R(Call367470::*F)(A);
    union {
        void(*raw)();
        F member;
    }
    f;
    f.raw=raw;
    return (((Call367470*)self)->*f.member)(a);
}
template<class R, class A, class B> __forceinline R call2(void (*raw)(), void *self, A a, B b) {
    typedef R(Call367470::*F)(A,B);
    union {
        void(*raw)();
        F member;
    }
    f;
    f.raw=raw;
    return (((Call367470*)self)->*f.member)(a,b);
}
class BfmeSharedString : public AsciiString {
public:
    // Retain inline cleanup without emitting a competing standalone destructor.
    __declspec(dllimport) __forceinline ~BfmeSharedString() {}
};
__forceinline bool equal367470(const BfmeSharedString &a,const AsciiString &b) {
    return a.StringBase<char>::compare(b)==0;
}
class Rva00361960 {
    public: BfmeSharedString copyString();
};
struct Entry367470 {
    char field00[8];
    ByteBool field08;
    char field09[15];
    int field18;
    int field1c;
    int m_state;
    char field24[0x34];
    void resetState(int state) {
        if(m_state!=1)m_state=state;
    }
    int delay();
    void activate() {
        field08=1;
    }
};
// Gate debt ?Campaign@@3PAUCampaign367470@@A: reference Glo012F1028.
class Glo012F1028Type;
// Retail 0x012F1028: use the existing data owner; retain the local pointee view.
extern class LivingWorldLogic *TheLivingWorldLogic;
struct Campaign367470 {
    char field00[0x74];
    int field74;
    char field78[0x1c];
    int field94[3];
    int fielda0;
    int fielda4;
    _STL::bitset<192> fielda8;
};
#define Campaign ((Campaign367470 *)reinterpret_cast<Glo012F1028Type *>(TheLivingWorldLogic))
class UpgradeCenter;
extern UpgradeCenter *TheUpgradeCenter;
class Rva000C9870DwordSlot {
    public: void set(int);
};
class Rva000C97B0DwordSlot {
    public: void set(int);
};
class Upgrade;
class UpgradeTemplate;
#include "../../Include/Common/Enums/UpgradeStatusType.h"


struct Player {
    bool addSkillPoints(float,bool);
    Upgrade *addUpgrade(const UpgradeTemplate*,UpgradeStatusType);
    char field00[0x258];
    int m_rankLevel;
    int field25c;
    int field260;
    int m_sciencePurchasePoints;
};
struct Upgrade367470 {
    char field00[0x20];
    unsigned field20;
};
struct GlobalData367470 {
    char field00[0x218];
    int field218;
};
// Native singleton: GlobalData.cpp owns VA012ED5C8.
class GlobalData;
extern GlobalData *TheWritableGlobalData;
inline int Entry367470::delay() {
    return reinterpret_cast<GlobalData367470 *>(TheWritableGlobalData)->field218==4?field1c:field18;
}
class Rva00367810Entries {
    public:
    void startNewGame();
    char m_lead[4];
    AsciiString field04;
    int field08[2];
    ByteBool m_busy;
    char m_pad[3];
    int field14;
    Entry367470 *m_first,*m_last;
};
void Rva00367810Entries::startNewGame() {
    if (!TheGameLogic->_bfme_isInLivingWorldCampaign()) return;
    m_busy=1;
    Player *campaign=(Player*)reinterpret_cast<Rva002EE330PlayerList *>(ThePlayerList)->m_campaign;
    if(campaign) {
        ByteBool saved=TheGameLogic->m_byte90;
        TheGameLogic->m_byte90=0;
        campaign->addSkillPoints((float)Campaign->field74,false);
        ((Rva000C9870DwordSlot*)campaign)->set(campaign->m_rankLevel);
        TheGameLogic->m_byte90=saved;
        campaign->m_sciencePurchasePoints=Campaign->fielda0;
        ((Rva000C97B0DwordSlot*)campaign)->set(Campaign->fielda4);
        call1<void>(__identifier("?rva000D42A0ReplaceSciences@Player@@QAEXABV?$vector@W4ScienceType@@V?$allocator@W4ScienceType@@@_STL@@@_STL@@@Z"),campaign,&Campaign->field94);
        _STL::bitset<192> bits=Campaign->fielda8;
        while((int)bits.count()>0) {
            Upgrade367470 *upgrade=call1<Upgrade367470*>(__identifier("?bfmeFindND@BfmeThingND@@QAEPAUBfmeNodeND@@PBI@Z"),TheUpgradeCenter,&bits);
            if(!upgrade) break;
            campaign->addUpgrade((const UpgradeTemplate*)upgrade,UPGRADE_STATUS_COMPLETE);
            bits._Unchecked_reset(upgrade->field20);
        }
    }
    if(rva00367810IsEmpty(field04)) {
        for(unsigned i=0;i<(unsigned)(m_last-m_first);++i) m_first[i].resetState(0);
        return;
    }
    {
        for(unsigned i=0;i<(unsigned)(m_last-m_first);++i) {
            bool equal;
            equal=equal367470(((Rva00361960*)(m_first+i))->copyString(),field04);
            if(equal) {
                field14=m_first[i].delay();
                m_first[i].activate();
                call2<void>(__identifier("?finish@Rva003677B0Entry@@QAEXPBVBfmePointNC@@_N@Z"),m_first+i,&field08,true);
            }
            else m_first[i].resetState(0);
        }
        m_busy=0;
        field14=(int)0xff000000;
    }
}
