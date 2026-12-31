// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport

#define _STLP_NO_EXCEPTIONS 1
#include <hash_map>

#include "../../string/StringBase.h"

extern "C" int __cdecl memcmp(const void *first, const void *second, unsigned int count);
#pragma intrinsic(memcmp)

class AsciiString
{
public:
    AsciiString(const AsciiString &other) : m_data(other.m_data) {}

    const char *str() const
    {
        return m_data.m_data ? &m_data.m_data->data[0] : "";
    }

    int compare(const AsciiString &other) const
    {
        const int length = other.m_data.m_data ? other.m_data.m_data->length : 0;
        const char *data = other.m_data.m_data ? &other.m_data.m_data->data[0] : "";
        const int myLength = m_data.m_data ? m_data.m_data->length : 0;
        const char *myData = m_data.m_data ? &m_data.m_data->data[0] : "";
        const int result = memcmp(myData, data, myLength < length ? myLength : length);
        if (result != 0)
            return result;
        return myLength - length;
    }

    StringBase<char> m_data;
};

static bool operator==(const AsciiString &left, const AsciiString &right)
{
    return left.compare(right) == 0;
}

namespace rts
{
template <class T>
struct hash
{
    unsigned int operator()(T value) const;
};

template <>
struct hash<AsciiString>
{
    unsigned int operator()(AsciiString value) const
    {
        return static_cast<unsigned int>(_STL::__stl_hash_string(value.str()));
    }
};
}

#include "unicode_string.h"

class GameSpyGroupRoom
{
public:
    GameSpyGroupRoom(const GameSpyGroupRoom &other);
    ~GameSpyGroupRoom();

    AsciiString m_name;
    UnicodeString m_translatedName;
    int m_groupID;
    int m_numWaiting;
    int m_maxWaiting;
    int m_numGames;
    int m_numPlaying;
};

struct Rva00389E10ExtractKey
{
    const AsciiString &operator()(const GameSpyGroupRoom &entry) const
    {
        return entry.m_name;
    }
};

typedef _STL::hashtable<GameSpyGroupRoom, AsciiString, rts::hash<AsciiString>,
    Rva00389E10ExtractKey, _STL::equal_to<AsciiString>,
    _STL::allocator<GameSpyGroupRoom> > Rva00389E10Table;

template void Rva00389E10Table::resize(unsigned int);
