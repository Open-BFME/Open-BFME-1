// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/GameEngine/Source/Common/System /Igame/GameEngine/Include /game/GameEngine/Include/Precompiled /game/Libraries/Source/WWVegas/WWLib
// readable body of ?getFieldParse@DieMuxData@@: game/GameEngine/Source/GameLogic/Object/Die/DieModule.cpp

struct FieldParse;

class DieMuxData
{
public:
    static const FieldParse *getFieldParse();
};

class DieMuxDataGetFieldParseShim
{
public:
    static const FieldParse *run();
};

const FieldParse *DieMuxData::getFieldParse()
{
    return DieMuxDataGetFieldParseShim::run();
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?run@DieMuxDataGetFieldParseShim@@SAPBUFieldParse@@XZ=?m@Gen_00255140@@QAEIXZ")
