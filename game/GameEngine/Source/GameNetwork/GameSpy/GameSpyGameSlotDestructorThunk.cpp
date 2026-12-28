// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: lift GameSpyGameSlot dtor __emit thunk to clean C++.
// Five member objects destroyed in reverse order (SEH states 4..0), then the
// out-of-line GameSlot base dtor (pinned).

class BFMEPlayerTemplateAsciiString
{
public:
    ~BFMEPlayerTemplateAsciiString();

private:
    unsigned int m_dummy;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/GameInfo.h
class GameSlot
{
public:
    ~GameSlot();

private:
    unsigned char m_pad[0x48];
};

class GameSpyGameSlot : public GameSlot
{
public:
    ~GameSpyGameSlot();

private:
    BFMEPlayerTemplateAsciiString m_a;
    BFMEPlayerTemplateAsciiString m_b;
    BFMEPlayerTemplateAsciiString m_c;
    unsigned char m_pad[0x1C];
    BFMEPlayerTemplateAsciiString m_d;
    BFMEPlayerTemplateAsciiString m_e;
};

// ??1GameSpyGameSlot@@QAE@XZ
GameSpyGameSlot::~GameSpyGameSlot()
{
}
