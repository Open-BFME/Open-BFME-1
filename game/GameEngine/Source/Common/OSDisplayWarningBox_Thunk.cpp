// cl: /DNDEBUG /MD /EHsc
// OSDisplayWarningBox at retail RVA 0x006BB040, 509 bytes.

#include "../../Include/Common/ScalarTypes.h"
#include "../../Include/Common/ScalarTypes/WideChar.h"

template <typename T> struct StringInlineData
{
    int m_refCount;
    int m_length;
    T m_text[1];
};

template <typename T> class StringBase
{
    friend class AsciiString;
    friend class UnicodeString;

private:
    StringBase() : m_data( 0 ) {}
    StringBase( const T *text );
    StringBase( const StringBase<T> &other );
    void releaseBuffer();
    ~StringBase() { releaseBuffer(); }
    void set( const StringBase<T> &other );

    StringInlineData<T> *m_data;
};

class UnicodeString;
extern const unsigned short BFMEEmptyUnicodeString;

class AsciiString : private StringBase<char>
{
public:
    AsciiString() : StringBase<char>() {}
    AsciiString( const AsciiString &other ) : StringBase<char>( other ) {}
    ~AsciiString() {}

    const char *str() const
    {
        return m_data ? m_data->m_text : "";
    }

    void translate( const UnicodeString &other );
};

class UnicodeString : private StringBase<WideChar>
{
public:
    UnicodeString() : StringBase<WideChar>() {}
    UnicodeString( const WideChar *text ) : StringBase<WideChar>( text ) {}
    UnicodeString( const UnicodeString &other ) : StringBase<WideChar>( other ) {}
    ~UnicodeString() {}

    UnicodeString &operator=( const UnicodeString &other )
    {
        StringBase<WideChar>::set( *(const StringBase<WideChar> *)&other );
        return *this;
    }

    const WideChar *str() const
    {
        return m_data ? m_data->m_text : (const WideChar *)((const char *)&BFMEEmptyUnicodeString);
    }

    void __cdecl format( UnicodeString format, ... );
};

class GameTextInterface
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void slot05();
    virtual void slot06();
    virtual void slot07();
    virtual void slot08();
    virtual UnicodeString fetch( AsciiString label, bool *exists = 0 );
};

extern GameTextInterface *TheGameText;
extern const bool TheSystemIsUnicode;
// @ai-edited: written as Zero Hour's BitTest and enum names, which retail's scheduling follows.
enum { OSDBT_OK_FLAG = 2, OSDBT_CANCEL_FLAG = 1, OSDOF_SYSTEMMODAL = 4, OSDOF_APPLICATIONMODAL = 8,
    OSDOF_TASKMODAL = 0x10, OSDOF_EXCLAMATIONICON = 0x11, OSDOF_INFORMATIONICON = 0x12 };
#define BitTest( x, i ) ( ( (x) & (i) ) != 0 )
static void RTSFlagsToOSFlags( UnsignedInt buttonFlags, UnsignedInt otherFlags,
    UnsignedInt &outWindowsFlags )
{
    outWindowsFlags = 0;
    if ( BitTest( buttonFlags, OSDBT_OK_FLAG ) )
        outWindowsFlags |= 1;
    if ( BitTest( otherFlags, OSDBT_CANCEL_FLAG ) )
        outWindowsFlags |= 0x1000;
    if ( BitTest( otherFlags, OSDOF_SYSTEMMODAL ) )
        outWindowsFlags |= 0x2000;
    if ( BitTest( otherFlags, OSDOF_APPLICATIONMODAL ) )
        outWindowsFlags |= 0x30;
    if ( BitTest( otherFlags, OSDOF_TASKMODAL ) )
        outWindowsFlags |= 0x40;
    if ( BitTest( otherFlags, OSDOF_EXCLAMATIONICON ) )
        outWindowsFlags |= 0x10;
    if ( BitTest( otherFlags, OSDOF_INFORMATIONICON ) )
        outWindowsFlags |= 0x10;
}
// Retail 0x012ED238 is ?ApplicationHWnd@@3PAXA (data_rows.csv,
// Win32Device/GameClient/Win32Mouse_translateEvent.cpp); Rva0048CD50WindowHandle was only a pin.
extern void *ApplicationHWnd;
#define Rva0048CD50WindowHandle ( *(void **)&ApplicationHWnd )

extern "C" __declspec( dllimport ) int __stdcall MessageBoxW(
    void *window, const WideChar *message, const WideChar *caption, UnsignedInt flags );
extern "C" __declspec( dllimport ) int __stdcall MessageBoxA(
    void *window, const char *message, const char *caption, UnsignedInt flags );
extern "C" __declspec( dllimport ) int __stdcall SetWindowPos(
    void *window, int insertAfter, int x, int y, int width, int height, UnsignedInt flags );

enum OSDisplayButtonType
{
    OSDBT_OK = 1,
    OSDBT_CANCEL = 2,
    OSDBT_ERROR = 0x80000000
};

// ?OSDisplayWarningBox@@YA?AW4OSDisplayButtonType@@VAsciiString@@0II@Z
OSDisplayButtonType OSDisplayWarningBox( AsciiString p, AsciiString m,
    UnsignedInt buttonFlags, UnsignedInt otherFlags )
{
    if ( TheGameText == 0 )
        return OSDBT_ERROR;

    UnicodeString promptStr = TheGameText->fetch( p );
    UnicodeString mesgStr = TheGameText->fetch( m );

    UnsignedInt windowsOptionsFlags = 0;
    RTSFlagsToOSFlags( buttonFlags, otherFlags, windowsOptionsFlags );

    int returnResult = 0;
    if ( TheSystemIsUnicode )
    {
        returnResult = MessageBoxW( 0, mesgStr.str(), promptStr.str(), windowsOptionsFlags );
    }
    else
    {
        AsciiString promptA;
        AsciiString mesgA;
        promptA.translate( promptStr );
        mesgA.translate( mesgStr );
        SetWindowPos( Rva0048CD50WindowHandle, -2, 0, 0, 0, 0, 3 );
        returnResult = MessageBoxA( 0, mesgA.str(), promptA.str(), windowsOptionsFlags );
    }

    if ( returnResult == 1 )
        return OSDBT_OK;
    return OSDBT_CANCEL;
}
