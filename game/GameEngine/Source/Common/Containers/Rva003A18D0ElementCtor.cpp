// cl: /DNDEBUG /DWIN32 /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWMath
// stlport
// Default constructor of the 184-byte path record that
// Rva003A3770LinkedRecords.cpp (0x003A3770) fills from linked waypoints.
// The layout is the one proven there and by the element copy at 0x003A2360.
// BFME 2's version is Open-BFME-2 0x003118DF (149 bytes, /O1): same record,
// same reset of the key and the ten value/point pairs.
#include "ascii_string.h"
#include "../../../../Libraries/Source/math/MathCoord3D.h"

struct Rva003A3770Position
{
    float x, y, z;

    // Clears the position. Retail does this between the construction of the
    // name and its unwind-state store, so the call sits in the initializer
    // of the member after the name.
    // ?zero@Rva003A3770Position@@QAEHXZ absent-from-retail
    int zero()
    {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
        return 0;
    }
};

// ?zeroPoint@@YAXAAVCoord3D@@@Z absent-from-retail
static __forceinline void zeroPoint(Coord3D &point)
{
    point.x = 0.0f;
    point.y = 0.0f;
    point.z = 0.0f;
}

struct Rva003A35A0Element
{
    int m_key;
    int m_prefix[10];
    Coord3D m_points[10];
    Rva003A3770Position m_location;
    AsciiString m_name;
    int m_tail;

    Rva003A35A0Element();
    // ?clear@Rva003A35A0Element@@QAEXXZ absent-from-retail
    __forceinline void clear()
    {
        m_key = 0;
        for (int i = 0; i < 10; ++i)
        {
            m_prefix[i] = 0;
            zeroPoint(m_points[i]);
        }
    }
};

// ??0Rva003A35A0Element@@QAE@XZ
Rva003A35A0Element::Rva003A35A0Element()
    : m_tail(m_location.zero())
{
    m_name.StringBase<char>::clear();
    clear();
}
