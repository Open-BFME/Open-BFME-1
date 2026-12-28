// ??1Rva007E4A00@@QAE@XZ present-unmatched
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc

extern "C" void *bfmeVft1050F[];

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?init@Rva007E4A00@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?postProcessLoad@SubsystemInterface@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?resetIfNeeded@Rva0081C340Object@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?method@Rva0081C360@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00067940@SubsystemInterface@@UAE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva007E3AD0TailPairForwarder@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?method@Rva0081C370@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?method@Rva0081C380@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?open@Rva007E5080Vp6Player@@QAEPAVRva007E5080Vp6Stream@@VAsciiString@@H@Z" )() throw( ... );
extern "C" void __identifier( "?Rva0081C390Get@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeDrainGM@BfmeThingGM@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?addVideo@VideoPlayer@@UAEXPAUVideo@@@Z" )() throw( ... );
extern "C" void __identifier( "?removeVideo@VideoPlayer@@UAEXPAUVideo@@@Z" )() throw( ... );
extern "C" void __identifier( "?Rva0081C5C0Count@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSlotAt@@YGPAVBfmeRecJD@@H@Z" )() throw( ... );
extern "C" void __identifier( "?getVideo@VideoPlayer@@UAEPBUVideo@@VAsciiString@@@Z" )() throw( ... );
extern "C" void __identifier( "?Rva007E3AB0FixedAddress@@YAPAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva007E3B30Noop@@YGXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?getSubTitleMgrForVideo@VideoPlayer@@UAEPAVSubtitleManager@@ABVAsciiString@@@Z" )() throw( ... );
extern "C" void __identifier( "?recomputeGroupSpeed@AIGroup@@QAEXXZ" )() throw( ... );

class Gen009A4D60_0081C330
{
public:
	void gen009A4D60( void );
	void gen0081C330( void );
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
	virtual void videoPlayerSlot09() = 0;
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
	BFME_TABLE_SLOT( videoPlayerSlot04, VideoPlayer, "?resetIfNeeded@Rva0081C340Object@@QAEXXZ" )
	BFME_TABLE_SLOT( videoPlayerSlot05, VideoPlayer, "?method@Rva0081C360@@QAEXXZ" )
	BFME_TABLE_SLOT( videoPlayerSlot06, VideoPlayer, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( videoPlayerSlot07, VideoPlayer, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( videoPlayerSlot08, VideoPlayer, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
	BFME_TABLE_SLOT( videoPlayerSlot09, VideoPlayer, "?invoke@Rva007E3AD0TailPairForwarder@@QAEXXZ" )
	BFME_TABLE_SLOT( videoPlayerSlot10, VideoPlayer, "?method@Rva0081C370@@QAEXXZ" )
	BFME_TABLE_SLOT( videoPlayerSlot11, VideoPlayer, "?method@Rva0081C380@@QAEXXZ" )
	BFME_TABLE_SLOT( videoPlayerSlot12, VideoPlayer, "?open@Rva007E5080Vp6Player@@QAEPAVRva007E5080Vp6Stream@@VAsciiString@@H@Z" )
	BFME_TABLE_SLOT( videoPlayerSlot13, VideoPlayer, "?Rva0081C390Get@@YAHXZ" )
	BFME_TABLE_SLOT( videoPlayerSlot14, VideoPlayer, "?bfmeDrainGM@BfmeThingGM@@QAEXXZ" )
	BFME_TABLE_SLOT( videoPlayerSlot15, VideoPlayer, "?addVideo@VideoPlayer@@UAEXPAUVideo@@@Z" )
	BFME_TABLE_SLOT( videoPlayerSlot16, VideoPlayer, "?removeVideo@VideoPlayer@@UAEXPAUVideo@@@Z" )
	BFME_TABLE_SLOT( videoPlayerSlot17, VideoPlayer, "?Rva0081C5C0Count@@YAHXZ" )
	BFME_TABLE_SLOT( videoPlayerSlot18, VideoPlayer, "?bfmeSlotAt@@YGPAVBfmeRecJD@@H@Z" )
	BFME_TABLE_SLOT( videoPlayerSlot19, VideoPlayer, "?getVideo@VideoPlayer@@UAEPBUVideo@@VAsciiString@@@Z" )
	BFME_TABLE_SLOT( videoPlayerSlot20, VideoPlayer, "?Rva007E3AB0FixedAddress@@YAPAXXZ" )
	BFME_TABLE_SLOT( videoPlayerSlot21, VideoPlayer, "?Rva007E3B30Noop@@YGXPAX@Z" )
	BFME_TABLE_SLOT( videoPlayerSlot22, VideoPlayer, "?getSubTitleMgrForVideo@VideoPlayer@@UAEPAVSubtitleManager@@ABVAsciiString@@@Z" )
	BFME_TABLE_SLOT( videoPlayerSlot23, VideoPlayer, "?recomputeGroupSpeed@AIGroup@@QAEXXZ" )
};

Rva007E4A00::~Rva007E4A00( void )
{
	((Gen009A4D60_0081C330 *)this)->gen009A4D60();
	((Gen009A4D60_0081C330 *)this)->gen0081C330();
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?gen0081C330@Gen009A4D60_0081C330@@QAEXXZ=?m@Gen_0081c330@@QAEXXZ")
#pragma comment(linker, "/alternatename:?gen009A4D60@Gen009A4D60_0081C330@@QAEXXZ=?m@Gen_009a4d60@@QAEXXZ")
