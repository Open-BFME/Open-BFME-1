// ??1Rva007E4A00@@QAE@XZ present-unmatched
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc

extern "C" void *bfmeVft1050F[];

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?init@Rva007E4A00@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?postProcessLoad@SubsystemInterface@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?reset@VideoPlayer@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?update@VideoPlayer@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00067940@SubsystemInterface@@UAE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?loseFocus@VideoPlayer@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?regainFocus@VideoPlayer@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?open@Rva007E5080Vp6Player@@QAEPAVRva007E5080Vp6Stream@@VAsciiString@@H@Z" )() throw( ... );
extern "C" void __identifier( "?firstStream@VideoPlayer@@UAEPAVVideoStreamInterface@@XZ" )() throw( ... );
extern "C" void __identifier( "?closeAllStreams@VideoPlayer@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?addVideo@VideoPlayer@@UAEXPAUVideo@@@Z" )() throw( ... );
extern "C" void __identifier( "?removeVideo@VideoPlayer@@UAEXPAUVideo@@@Z" )() throw( ... );
extern "C" void __identifier( "?getNumVideos@VideoPlayer@@UAEHXZ" )() throw( ... );
extern "C" void __identifier( "?getVideo@VideoPlayer@@UAEPBUVideo@@H@Z" )() throw( ... );
extern "C" void __identifier( "?getVideo@VideoPlayer@@UAEPBUVideo@@VAsciiString@@@Z" )() throw( ... );
extern "C" void __identifier( "?getFieldParse@VideoPlayer@@UBEPBUFieldParse@@XZ" )() throw( ... );
extern "C" void __identifier( "?Rva007E3B30Noop@@YGXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?getSubTitleMgrForVideo@VideoPlayer@@UAEPAVSubTitleManager@@ABVAsciiString@@@Z" )() throw( ... );
extern "C" void __identifier( "?rva007E3AC0@VideoPlayer@@UAEXXZ" )() throw( ... );

class Gen_009a4d60
{
public:
	void m( void );
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/VideoPlayer.h
class VideoPlayer
{
public:
	virtual ~VideoPlayer( void );
public:
	BFME_TABLE_BASE
	virtual void videoPlayerSlot01() = 0;
	virtual void videoPlayerSlot02() = 0;
	virtual void videoPlayerSlot03() = 0;
	virtual void videoPlayerSlot04() = 0;
	virtual void videoPlayerSlot05() = 0;
	virtual void videoPlayerSlot06() = 0;
	virtual void videoPlayerSlot07() = 0;
	virtual void videoPlayerSlot08() = 0;
	virtual void deinit() = 0;
	virtual void videoPlayerSlot10() = 0;
	virtual void videoPlayerSlot11() = 0;
	virtual void videoPlayerSlot12() = 0;
	virtual void videoPlayerSlot13() = 0;
	virtual void videoPlayerSlot14() = 0;
	virtual void videoPlayerSlot15() = 0;
	virtual void videoPlayerSlot16() = 0;
	virtual void videoPlayerSlot17() = 0;
	virtual void videoPlayerSlot18() = 0;
	virtual void videoPlayerSlot19() = 0;
	virtual void videoPlayerSlot20() = 0;
	virtual void videoPlayerSlot21() = 0;
	virtual void videoPlayerSlot22() = 0;
	virtual void videoPlayerSlot23() = 0;
};

class Rva007E4A00 : public VideoPlayer
{
public:
	virtual ~Rva007E4A00( void );
public:
	BFME_TABLE_SLOT( videoPlayerSlot01, VideoPlayer, "?init@Rva007E4A00@@UAEXXZ" )
	BFME_TABLE_SLOT( videoPlayerSlot02, VideoPlayer, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( videoPlayerSlot03, VideoPlayer, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( videoPlayerSlot04, VideoPlayer, "?reset@VideoPlayer@@UAEXXZ" )
	BFME_TABLE_SLOT( videoPlayerSlot05, VideoPlayer, "?update@VideoPlayer@@UAEXXZ" )
	BFME_TABLE_SLOT( videoPlayerSlot06, VideoPlayer, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( videoPlayerSlot07, VideoPlayer, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( videoPlayerSlot08, VideoPlayer, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
	virtual void deinit();
	BFME_TABLE_SLOT( videoPlayerSlot10, VideoPlayer, "?loseFocus@VideoPlayer@@UAEXXZ" )
	BFME_TABLE_SLOT( videoPlayerSlot11, VideoPlayer, "?regainFocus@VideoPlayer@@UAEXXZ" )
	BFME_TABLE_SLOT( videoPlayerSlot12, VideoPlayer, "?open@Rva007E5080Vp6Player@@QAEPAVRva007E5080Vp6Stream@@VAsciiString@@H@Z" )
	BFME_TABLE_SLOT( videoPlayerSlot13, VideoPlayer, "?firstStream@VideoPlayer@@UAEPAVVideoStreamInterface@@XZ" )
	BFME_TABLE_SLOT( videoPlayerSlot14, VideoPlayer, "?closeAllStreams@VideoPlayer@@UAEXXZ" )
	BFME_TABLE_SLOT( videoPlayerSlot15, VideoPlayer, "?addVideo@VideoPlayer@@UAEXPAUVideo@@@Z" )
	BFME_TABLE_SLOT( videoPlayerSlot16, VideoPlayer, "?removeVideo@VideoPlayer@@UAEXPAUVideo@@@Z" )
	BFME_TABLE_SLOT( videoPlayerSlot17, VideoPlayer, "?getNumVideos@VideoPlayer@@UAEHXZ" )
	BFME_TABLE_SLOT( videoPlayerSlot18, VideoPlayer, "?getVideo@VideoPlayer@@UAEPBUVideo@@H@Z" )
	BFME_TABLE_SLOT( videoPlayerSlot19, VideoPlayer, "?getVideo@VideoPlayer@@UAEPBUVideo@@VAsciiString@@@Z" )
	BFME_TABLE_SLOT( videoPlayerSlot20, VideoPlayer, "?getFieldParse@VideoPlayer@@UBEPBUFieldParse@@XZ" )
	BFME_TABLE_SLOT( videoPlayerSlot21, VideoPlayer, "?Rva007E3B30Noop@@YGXPAX@Z" )
	BFME_TABLE_SLOT( videoPlayerSlot22, VideoPlayer, "?getSubTitleMgrForVideo@VideoPlayer@@UAEPAVSubTitleManager@@ABVAsciiString@@@Z" )
	BFME_TABLE_SLOT( videoPlayerSlot23, VideoPlayer, "?rva007E3AC0@VideoPlayer@@UAEXXZ" )
};

// Slot 9 of the derived player table at VA 0x01128D30.
void Rva007E4A00::deinit()
{
    ((Gen_009a4d60 *)this)->m();
    VideoPlayer::deinit();
}

Rva007E4A00::~Rva007E4A00( void )
{
    deinit();
}
