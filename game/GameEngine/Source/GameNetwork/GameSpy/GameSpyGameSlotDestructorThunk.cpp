// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: lift GameSpyGameSlot dtor __emit thunk to clean C++.
// Five member objects destroyed in reverse order (SEH states 4..0), then the
// out-of-line GameSlot base dtor (pinned).

#include "../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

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
    AsciiString m_a;
    AsciiString m_b;
    AsciiString m_c;
    unsigned char m_pad[0x1C];
    AsciiString m_d;
    AsciiString m_e;
};

// ??1GameSpyGameSlot@@QAE@XZ
GameSpyGameSlot::~GameSpyGameSlot()
{
}
