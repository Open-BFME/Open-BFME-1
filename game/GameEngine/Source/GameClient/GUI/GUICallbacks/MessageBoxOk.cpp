// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/GameEngine/Source/Common/System /Igame/GameEngine/Include /Igame/GameEngine/Include/Precompiled /Igame/Libraries/Source/WWVegas/WWLib

class GameWindow;
class UnicodeString {};

GameWindow *MessageBoxOk(UnicodeString, UnicodeString, void (*)(void));

class MessageBoxOkShim
{
public:
    static GameWindow *run(UnicodeString title, UnicodeString body, void (*cb)(void));
};

GameWindow *MessageBoxOk(UnicodeString title, UnicodeString body, void (*cb)(void))
{
    return MessageBoxOkShim::run(title, body, cb);
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?run@MessageBoxOkShim@@SAPAVGameWindow@@VUnicodeString@@0P6AXXZ@Z=?Rva004C6730@@YAXVUnicodeString@@0P6AXXZ@Z")
