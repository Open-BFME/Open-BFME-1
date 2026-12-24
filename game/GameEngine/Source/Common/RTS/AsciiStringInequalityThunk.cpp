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
