// cl: /DNDEBUG /DWIN32 /MD /EHsc /Iinputs/reference/shims/iniexception /Iinputs/reference/shims/asciistring8outofline /Iinputs/reference/shims/ini_bfme /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport
#define Matrix4x4 Matrix4  // BFME renamed it
#include "PreRTS.h"
#include "Common/ThingTemplate.h"

// BFME has four 12-byte ModuleInfo objects, one more than the Zero Hour
// layout. All four calls use ILT 0x4AC69 to ModuleInfo at RVA 0x13F2B0.
// ?setCopiedFromDefault@ThingTemplate@@QAEXXZ
void ThingTemplate::setCopiedFromDefault(void)
{
	ModuleInfo *first = (ModuleInfo *)((unsigned char *)this + 0x294);
	*(unsigned char *)((unsigned char *)this + 0x489) = 1;
	*(unsigned char *)((unsigned char *)this + 0x48A) = 1;
	first->setCopiedFromDefault(true);
	ModuleInfo *second = (ModuleInfo *)((unsigned char *)this + 0x2A0);
	second->setCopiedFromDefault(true);
	ModuleInfo *third = (ModuleInfo *)((unsigned char *)this + 0x2AC);
	third->setCopiedFromDefault(true);
	ModuleInfo *fourth = (ModuleInfo *)((unsigned char *)this + 0x2B8);
	fourth->setCopiedFromDefault(true);
}

