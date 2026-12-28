#pragma once

// The editor's own StringBase<T>. The WorldBuilder image keeps a different buffer
// header from the game's (game/Libraries/Source/WWVegas/WWLib/string_base.h), so
// the two targets cannot share one definition. Members, access and signatures are
// the game header's; only what WorldBuilder's code shows differently is changed:
//
//   * Header starts with one extra dword, so every later field sits four bytes on.
//     length +8: getLength 0x0001E627 reads `movzx eax, word ptr [eax+8]`.
//     data +0xC: peek 0x0001E687 returns `add eax, 0xc`.
//     ref_count +4: releaseBuffer 0x0012C400 does `dec dword ptr [eax+4]`.
//     What the first dword holds is not established.
//   * peek() is a real function here (0x0001E687, exported) that keeps its assertion
//     path, so str() and the members using it call it instead of inlining it.
//
// validate() is empty in both targets. The members below leave the call out, because
// the compiler lists an inlined member as one more body and no WorldBuilder export
// can claim it. The destructor is only declared for the same reason.
template <typename T>
class StringBase {
    friend class AsciiString;
    friend class UnicodeString;
    // Not a retail claim: Xfer's string transfer has getLength(), str() and clear()
    // expanded in place, and a file that spells those calls would list them as its own.
    friend class Xfer;

public:
    void debugIgnoreLeaks();
    bool isEmpty() const;
    bool isNotEmpty() const;
    bool isNone() const;
    bool isNotNone() const;
    int getLength() const
    {
        return m_data ? m_data->length : 0;
    }
    const T *str() const
    {
        static const T TheNullChr = 0;
        return m_data ? peek() : &TheNullChr;
    }
    const T *find(T c) const;
    T getCharAt(int index) const;
    StringBase<T> &operator=(const StringBase<T> &src);
    int compare(const StringBase<T> &str) const;
    int compare(const T *str) const;
    int compare(const T *str, int len) const;
    int compareNoCase(const StringBase<T> &str) const;
    int compareNoCase(const T *str) const;
    int compareNoCase(const T *str, int len) const;
    void concat(const StringBase<T> &str);
    void concat(T c);
    void concat(const T *str);
    void concat(const T *str, int len);
    const T *reverseFind(T c) const;
    bool startsWith(const StringBase<T> &str) const;
    bool startsWith(const T *str) const;
    bool startsWith(const T *str, int len) const;
    bool startsWithNoCase(const StringBase<T> &str) const;
    bool startsWithNoCase(const T *str) const;
    bool startsWithNoCase(const T *str, int len) const;
    bool endsWith(const StringBase<T> &str) const;
    bool endsWith(const T *str) const;
    bool endsWith(const T *str, int len) const;
    bool endsWithNoCase(const StringBase<T> &str) const;
    bool endsWithNoCase(const T *str) const;
    bool endsWithNoCase(const T *str, int len) const;
    void set(const StringBase<T> &src);
    void set(const StringBase<T> &src, int start, int len);
    void set(T c);
    void set(const T *str);
    void set(const T *str, int len);
    void swap(StringBase<T> &other)
    {
        Header *tmp = m_data;
        m_data = other.m_data;
        other.m_data = tmp;
    }
    void clear()
    {
        releaseBuffer();
    }
    void __cdecl format(const T *fmt, ...);
    void format_va(const StringBase<T> &fmt, char *args);
    void format_va(const T *fmt, char *args);
    T *getBufferForRead(int len);
    bool nextToken(StringBase<T> *out, const T *delimiters);
    void removeLastChar();
    void toLower();
    void toUpper();
    void trim();

private:
    StringBase() : m_data(0) {}
    StringBase(T c);
    StringBase(const T *str);
    StringBase(const T *str, int len);
    StringBase(const StringBase<T> &src);
    StringBase(const StringBase<T> &src, int start, int len);
    ~StringBase();
    void validate() const {}
    T *peek() const;
    void releaseBuffer();
    void ensureUniqueBufferOfSize(int newLen, bool keepData, const T *src1, int src1Len, const T *src2, int src2Len);

private:
    struct Header {
        int unknown_00;
        int ref_count;
        unsigned short length;
        unsigned short capacity;
        T data[1];
    };

    Header *m_data;
};

template <typename T>
bool operator<(const StringBase<T> &left, const StringBase<T> &right);

template <typename T>
bool operator==(const StringBase<T> &left, const StringBase<T> &right);

template <typename T>
bool operator==(const StringBase<T> &left, const T *right);

template <typename T>
bool operator==(const T *left, const StringBase<T> &right);

template <typename T>
bool operator!=(const StringBase<T> &left, const StringBase<T> &right);

template <typename T>
bool operator!=(const StringBase<T> &left, const T *right);

class Debug;
Debug &operator<<(Debug &debug, const StringBase<char> &str);

template <typename T>
bool operator!=(const T *left, const StringBase<T> &right);
