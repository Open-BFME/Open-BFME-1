// cl: /DNDEBUG /MD /EHsc

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?init@VideoPlayer@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?postProcessLoad@SubsystemInterface@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?resetIfNeeded@Rva0081C340Object@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?method@Rva0081C360@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00067940@SubsystemInterface@@UAE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )() throw( ... );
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

class VideoPlayer
{
	friend void forceVideoPlayerDeletingDestructorCopy(const VideoPlayer &that);
public:
	virtual ~VideoPlayer();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( videoPlayerSlot01, VideoPlayer, "?init@VideoPlayer@@UAEXXZ" )
	BFME_TABLE_SLOT( videoPlayerSlot02, VideoPlayer, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( videoPlayerSlot03, VideoPlayer, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( videoPlayerSlot04, VideoPlayer, "?resetIfNeeded@Rva0081C340Object@@QAEXXZ" )
	BFME_TABLE_SLOT( videoPlayerSlot05, VideoPlayer, "?method@Rva0081C360@@QAEXXZ" )
	BFME_TABLE_SLOT( videoPlayerSlot06, VideoPlayer, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( videoPlayerSlot07, VideoPlayer, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( videoPlayerSlot08, VideoPlayer, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
	BFME_TABLE_SLOT( videoPlayerSlot09, VideoPlayer, "?m@Gen_0081c330@@QAEXXZ" )
	BFME_TABLE_SLOT( videoPlayerSlot10, VideoPlayer, "?method@Rva0081C370@@QAEXXZ" )
	BFME_TABLE_SLOT( videoPlayerSlot11, VideoPlayer, "?method@Rva0081C380@@QAEXXZ" )
	BFME_TABLE_SLOT( videoPlayerSlot12, VideoPlayer, "?method@Rva0081C7B0@@QAEPAVVideoStreamInterface@@VAsciiString@@H@Z" )
	BFME_TABLE_SLOT( videoPlayerSlot13, VideoPlayer, "?Rva0081C390Get@@YAHXZ" )
	BFME_TABLE_SLOT( videoPlayerSlot14, VideoPlayer, "?bfmeDrainGM@BfmeThingGM@@QAEXXZ" )
	BFME_TABLE_SLOT( videoPlayerSlot15, VideoPlayer, "?addVideo@VideoPlayer@@UAEXPAUVideo@@@Z" )
	BFME_TABLE_SLOT( videoPlayerSlot16, VideoPlayer, "?removeVideo@VideoPlayer@@UAEXPAUVideo@@@Z" )
	BFME_TABLE_SLOT( videoPlayerSlot17, VideoPlayer, "?Rva0081C5C0Count@@YAHXZ" )
	BFME_TABLE_SLOT( videoPlayerSlot18, VideoPlayer, "?bfmeSlotAt@@YGPAVBfmeRecJD@@H@Z" )
	BFME_TABLE_SLOT( videoPlayerSlot19, VideoPlayer, "?getVideo@VideoPlayer@@UAEPBUVideo@@VAsciiString@@@Z" )
	BFME_TABLE_SLOT( videoPlayerSlot20, VideoPlayer, "?Rva007E3AB0FixedAddress@@YAPAXXZ" )
	BFME_TABLE_SLOT( videoPlayerSlot21, VideoPlayer, "?body@Rva0081C580Body@@QAEXH@Z" )
	BFME_TABLE_SLOT( videoPlayerSlot22, VideoPlayer, "?getSubTitleMgrForVideo@VideoPlayer@@UAEPAVSubtitleManager@@ABVAsciiString@@@Z" )
	BFME_TABLE_SLOT( videoPlayerSlot23, VideoPlayer, "?recomputeGroupSpeed@AIGroup@@QAEXXZ" )
};


void Force_VideoPlayer_Deleting_Destructor(VideoPlayer *p)
{
	delete p;
}

// ~VideoPlayer is matched out of line (VideoPlayerDestructorThunk.cpp). The implicit copy constructor (no
// retail twin) emits the vftable and with it ??_G without a second destructor body.
void forceVideoPlayerDeletingDestructorCopy(const VideoPlayer &that)
{
	VideoPlayer value(that);
}
