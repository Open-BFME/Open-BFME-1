// cl: /DNDEBUG /MD /EHsc
// Real-C++ reconstruction of GameState::portableMapPathToRealMapPath from
// the donor in GameState.cpp.  This TU carries only the ABI-facing BFME
// StringBase/AsciiString view needed by the method; the shared GameState TU
// and headers remain untouched.

#include <string.h>

static int stringLength(const char *text)
{
    return text ? (int)strlen(text) : 0;
}

class AsciiString;

template <typename T>
class StringBase
{
    friend class AsciiString;

public:
    bool startsWithNoCase(const T *text, int length) const;
    void set(const StringBase<T> &source);
    void concat(const T *text, int length);
    void concat(const StringBase<T> &source);
    void toLower();

    void concat(const T *text)
    {
        concat(text, text ? stringLength(text) : 0);
    }

    bool startsWithNoCase(const T *text) const
    {
        return startsWithNoCase(text, text ? stringLength(text) : 0);
    }

private:
    StringBase(const StringBase<T> &source);
    StringBase(const T *text);

    struct Header
    {
        int ref_count;
        unsigned short length;
        unsigned short capacity;
        T data[1];
    };

    Header *m_data;
private:
	void releaseBuffer(void);
};

class AsciiString
{
public:
    AsciiString() : m_text(0) {}

    AsciiString(const AsciiString &source)
    {
        ((StringBase<char> *)this)->StringBase<char>::StringBase(
            *(const StringBase<char> *)&source);
    }

    AsciiString(const char *text)
    {
        ((StringBase<char> *)this)->StringBase<char>::StringBase(text);
    }

    ~AsciiString() { ((StringBase<char> *)this)->releaseBuffer(); }

    AsciiString &operator=(const AsciiString &source)
    {
        ((StringBase<char> *)this)->set(*(const StringBase<char> *)&source);
        return *this;
    }

    const char *str() const
    {
        return m_text ? m_text + 8 : "";
    }

    int getLength() const
    {
        return m_text ? *(const unsigned short *)(m_text + 4) : 0;
    }

    bool startsWithNoCase(const char *text) const
    {
        return ((const StringBase<char> *)this)->startsWithNoCase(text);
    }

    void concat(const char *text)
    {
        ((StringBase<char> *)this)->concat(text);
    }

    void concat(const AsciiString &source)
    {
        const int length = source.m_text
            ? *(const unsigned short *)(source.m_text + 4) : 0;
        const char *text = source.m_text ? source.m_text + 8 : "";
        ((StringBase<char> *)this)->concat(text, length);
    }

    void toLower()
    {
        ((StringBase<char> *)this)->toLower();
    }

private:
    char *m_text;
};

class MapCache
{
public:
    AsciiString getMapDir() const;
    AsciiString getUserMapDir() const;
};

extern MapCache *TheMapCache;

class GameState
{
public:
    AsciiString getSaveDirectory() const;
    AsciiString getMapLeafName(const AsciiString &path) const;
    AsciiString portableMapPathToRealMapPath(const AsciiString &in) const;
};

const char *PORTABLE_SAVE = "Save\\";
extern const char *PORTABLE_MAPS;
extern const char *PORTABLE_USER_MAPS;

static const char *findLastBackslashInRangeInclusive(const char *start,
                                                       const char *end)
{
    while (end >= start)
    {
        if (*end == '\\')
            return end;
        --end;
    }
    return 0;
}

__declspec(noinline) static AsciiString getMapLeafAndDirName(const AsciiString &in)
{
    const char *start = in.str();
    const char *end = in.str() + in.getLength() - 1;
    const char *leafSeparator = findLastBackslashInRangeInclusive(start, end);
    if (leafSeparator)
    {
        const char *directorySeparator =
            findLastBackslashInRangeInclusive(start, leafSeparator - 1);
        if (directorySeparator)
            return directorySeparator + 1;
        return in;
    }
    return in;
}

AsciiString GameState::portableMapPathToRealMapPath(const AsciiString &in) const
{
    AsciiString prefix;
    const StringBase<char> *input = (const StringBase<char> *)&in;
    if (input->startsWithNoCase(PORTABLE_SAVE, stringLength(PORTABLE_SAVE)))
    {
        prefix = getSaveDirectory();
        prefix.concat(getMapLeafName(in));
    }
    else if (input->startsWithNoCase(PORTABLE_MAPS, stringLength(PORTABLE_MAPS)))
    {
        prefix = TheMapCache->getMapDir();
        ((StringBase<char> *)&prefix)->concat("\\");
        prefix.concat(getMapLeafAndDirName(in));
    }
    else if (input->startsWithNoCase(PORTABLE_USER_MAPS, stringLength(PORTABLE_USER_MAPS)))
    {
        prefix = TheMapCache->getUserMapDir();
        ((StringBase<char> *)&prefix)->concat("\\");
        ((StringBase<char> *)&prefix)->concat(
            *(const StringBase<char> *)&getMapLeafAndDirName(in));
    }
    else
    {
        prefix = in;
    }
    prefix.toLower();
    return prefix;
}

// Callers name these bodies from outside this file differently. A member wrapper would
// call the body and return, so the jump is written on the symbol itself.
extern "C" void __cdecl __identifier( "?m@Gen_009d8d00@@QAEXXZ" )();
// ??1Gen009D8CA0@@QAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Gen009D8CA0@@QAE@XZ" )()
{
	__identifier( "?m@Gen_009d8d00@@QAEXXZ" )();
}
extern "C" void __cdecl __identifier( "?portableMapPathToRealMapPath@GameState@@QBE?AVAsciiString@@ABV2@@Z" )();
// ?portableMapPathToRealMapPath@GameState@@QBE?AV?$StringBase@D@@ABV2@@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "?portableMapPathToRealMapPath@GameState@@QBE?AV?$StringBase@D@@ABV2@@Z" )()
{
	__identifier( "?portableMapPathToRealMapPath@GameState@@QBE?AVAsciiString@@ABV2@@Z" )();
}
