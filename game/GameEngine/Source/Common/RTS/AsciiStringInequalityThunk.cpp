// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/GameEngine/Source/Common/System /Igame/GameEngine/Include /Igame/GameEngine/Include/Precompiled /Igame/Libraries/Source/WWVegas/WWLib

class AsciiString;

class AsciiStringLessShim
{
public:
    static bool less(const AsciiString &, const AsciiString &);
};

// Pick-any like the inline copy that ascii_string.h gives every other file.
inline __declspec(noinline) bool operator<(const AsciiString &a, const AsciiString &b)
{
    return AsciiStringLessShim::less(a, b);
}

// ?forceAsciiStringLess@@YA_NABVAsciiString@@0@Z absent-from-retail
// Emits the pick-any body above for the link.
bool forceAsciiStringLess(const AsciiString &a, const AsciiString &b) { return a < b; }

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?less@AsciiStringLessShim@@SA_NABVAsciiString@@0@Z=??$?MDV?$char_traits@D@_STL@@V?$allocator@D@1@@_STL@@YA_NABV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@0@0@Z")
