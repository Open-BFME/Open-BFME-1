// cl: /DNDEBUG /MD /GX- /O2 /Ob2
// readable body of ??1VideoPlayer@@UAE@XZ: game/GameEngine/Source/GameClient/VideoPlayer.cpp

// Open-BFME5: VideoPlayer destructor ? clear global singleton then chain bases

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/SubsystemInterface.h
class VideoPlayerInterface;
extern VideoPlayerInterface *TheVideoPlayer;

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?postProcessLoad@SubsystemInterface@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00067940@SubsystemInterface@@UAE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?init@VideoPlayer@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?resetIfNeeded@Rva0081C340Object@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?method@Rva0081C360@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0081c330@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?method@Rva0081C370@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?method@Rva0081C380@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?method@Rva0081C7B0@@QAEPAVVideoStreamInterface@@VAsciiString@@H@Z" )() throw( ... );
extern "C" void __identifier( "?Rva0081C390Get@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeDrainGM@BfmeThingGM@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?addVideo@VideoPlayer@@UAEXPAUVideo@@@Z" )() throw( ... );
extern "C" void __identifier( "?removeVideo@VideoPlayer@@UAEXPAUVideo@@@Z" )() throw( ... );
extern "C" void __identifier( "?Rva0081C5C0Count@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSlotAt@@YGPAVBfmeRecJD@@H@Z" )() throw( ... );
extern "C" void __identifier( "?getVideo@VideoPlayer@@UAEPBUVideo@@VAsciiString@@@Z" )() throw( ... );
extern "C" void __identifier( "?Rva007E3AB0FixedAddress@@YAPAXXZ" )() throw( ... );
extern "C" void __identifier( "?body@Rva0081C580Body@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?getSubTitleMgrForVideo@VideoPlayer@@UAEPAVSubtitleManager@@ABVAsciiString@@@Z" )() throw( ... );
extern "C" void __identifier( "?recomputeGroupSpeed@AIGroup@@QAEXXZ" )() throw( ... );

class SubsystemInterface
{
public:
	virtual ~SubsystemInterface();
public:
	BFME_TABLE_BASE
	virtual void subsystemInterfaceSlot01() = 0;
	virtual void subsystemInterfaceSlot02() = 0;
	virtual void subsystemInterfaceSlot03() = 0;
	virtual void subsystemInterfaceSlot04() = 0;
	virtual void subsystemInterfaceSlot05() = 0;
	virtual void subsystemInterfaceSlot06() = 0;
	virtual void subsystemInterfaceSlot07() = 0;
	virtual void subsystemInterfaceSlot08() = 0;
	virtual void subsystemInterfaceSlot09() = 0;
	virtual void subsystemInterfaceSlot10() = 0;
	virtual void subsystemInterfaceSlot11() = 0;
	virtual void subsystemInterfaceSlot12() = 0;
	virtual void subsystemInterfaceSlot13() = 0;
	virtual void subsystemInterfaceSlot14() = 0;
	virtual void subsystemInterfaceSlot15() = 0;
	virtual void subsystemInterfaceSlot16() = 0;
	virtual void subsystemInterfaceSlot17() = 0;
	virtual void subsystemInterfaceSlot18() = 0;
	virtual void subsystemInterfaceSlot19() = 0;
	virtual void subsystemInterfaceSlot20() = 0;
	virtual void subsystemInterfaceSlot21() = 0;
	virtual void subsystemInterfaceSlot22() = 0;
	virtual void subsystemInterfaceSlot23() = 0;
};

class VideoPlayerBase : public SubsystemInterface
{
public:
	virtual ~VideoPlayerBase();
public:
	BFME_TABLE_SLOT( subsystemInterfaceSlot02, SubsystemInterface, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot03, SubsystemInterface, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot07, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/VideoPlayer.h
class VideoPlayer : public VideoPlayerBase
{
public:
	virtual ~VideoPlayer();
public:
	BFME_TABLE_SLOT( subsystemInterfaceSlot01, SubsystemInterface, "?init@VideoPlayer@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot04, SubsystemInterface, "?resetIfNeeded@Rva0081C340Object@@QAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot05, SubsystemInterface, "?method@Rva0081C360@@QAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot09, SubsystemInterface, "?m@Gen_0081c330@@QAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot10, SubsystemInterface, "?method@Rva0081C370@@QAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot11, SubsystemInterface, "?method@Rva0081C380@@QAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot12, SubsystemInterface, "?method@Rva0081C7B0@@QAEPAVVideoStreamInterface@@VAsciiString@@H@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot13, SubsystemInterface, "?Rva0081C390Get@@YAHXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot14, SubsystemInterface, "?bfmeDrainGM@BfmeThingGM@@QAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot15, SubsystemInterface, "?addVideo@VideoPlayer@@UAEXPAUVideo@@@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot16, SubsystemInterface, "?removeVideo@VideoPlayer@@UAEXPAUVideo@@@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot17, SubsystemInterface, "?Rva0081C5C0Count@@YAHXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot18, SubsystemInterface, "?bfmeSlotAt@@YGPAVBfmeRecJD@@H@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot19, SubsystemInterface, "?getVideo@VideoPlayer@@UAEPBUVideo@@VAsciiString@@@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot20, SubsystemInterface, "?Rva007E3AB0FixedAddress@@YAPAXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot21, SubsystemInterface, "?body@Rva0081C580Body@@QAEXH@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot22, SubsystemInterface, "?getSubTitleMgrForVideo@VideoPlayer@@UAEPAVSubtitleManager@@ABVAsciiString@@@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot23, SubsystemInterface, "?recomputeGroupSpeed@AIGroup@@QAEXXZ" )
};



// empty intermediate so MSVC emits its vtbl store then jumps to SubsystemInterface
// ??1VideoPlayerBase@@ present-unmatched
VideoPlayerBase::~VideoPlayerBase()
{
}

// ??1VideoPlayer@@UAE@XZ
VideoPlayer::~VideoPlayer()
{
	if (this == ((VideoPlayer *&)TheVideoPlayer))
		((VideoPlayer *&)TheVideoPlayer) = 0;
}
