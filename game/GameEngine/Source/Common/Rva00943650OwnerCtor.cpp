// cl: /DNDEBUG /MD /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main
#include "multilist.h"
// The complete RenderObjClass: retail's
// MultiListClass<RenderObjClass>::Remove_Head (0x00711C60) converts the list
// object back with a null-checked `add eax,-8`, which a forward declaration
// turns into a plain jump. Through this unit's include path "rendobj.h" is
// inputs/reference/shims/sweep/rendobj.h, not the
// game/Libraries/Source/WWVegas/WW3D2/rendobj.h that decalsys.cpp includes
// from its own directory; the directories after the unit's own two are
// decalsys.cpp's, and a smaller set gives a different Remove_Head copy.
#include "rendobj.h"
struct Rva00943650Owner
{
    int m_0;
    MultiListClass<RenderObjClass> m_sub;
    Rva00943650Owner();
};

// ??0Rva00943650Owner@@QAE@XZ
Rva00943650Owner::Rva00943650Owner() : m_0(0) {}
