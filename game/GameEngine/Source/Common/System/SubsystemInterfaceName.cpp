// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib

#include "../../../../Libraries/Source/string/StringBase.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h
#include "../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

// GameLogic::init names TheLargeGroupAudio through ILT 0x0001CE9A;
// the by-value argument and member at +4 both use narrow string bodies.
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/SubsystemInterface.h
class SubsystemInterface
{
public:
	virtual ~SubsystemInterface();
	void setName(AsciiString name);

private:
	AsciiString m_name;
};

// ?setName@SubsystemInterface@@QAEXVAsciiString@@@Z
// Select-any COMDAT: a strong definition would collide in the link with the
// inline copies in GameEngineInit.cpp,
// SubsystemInterface.cpp.
inline __declspec(noinline) void SubsystemInterface::setName(AsciiString name)
{
	m_name = name;
}

// ?forceSubsystemInterfaceSetName@@YAPAXXZ absent-from-retail
void *forceSubsystemInterfaceSetName()
{
	void (SubsystemInterface::*function)(AsciiString name) = &SubsystemInterface::setName;
	return *(void **)&function;
}
