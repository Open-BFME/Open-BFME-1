// cl: /DNDEBUG /MD /GX- /O2 /Ob2
// stlport
#include "../../../Libraries/Source/VideoPlayer/SubTitle.h"
// The two 24-slot retail tables and their lifetime methods are documented
// in targets/game/reverse/identity_evidence/video-library-player.md.

class VideoPlayerInterface;
extern VideoPlayerInterface *TheVideoPlayer;

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?postProcessLoad@SubsystemInterface@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00067940@SubsystemInterface@@UAE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?init@VideoPlayer@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?reset@VideoPlayer@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?update@VideoPlayer@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?deinit@VideoPlayer@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?loseFocus@VideoPlayer@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?regainFocus@VideoPlayer@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?open@VideoPlayer@@UAEPAVVideoStreamInterface@@VAsciiString@@H@Z" )() throw( ... );
extern "C" void __identifier( "?firstStream@VideoPlayer@@UAEPAVVideoStreamInterface@@XZ" )() throw( ... );
extern "C" void __identifier( "?closeAllStreams@VideoPlayer@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?addVideo@VideoPlayer@@UAEXPAUVideo@@@Z" )() throw( ... );
extern "C" void __identifier( "?removeVideo@VideoPlayer@@UAEXPAUVideo@@@Z" )() throw( ... );
extern "C" void __identifier( "?getNumVideos@VideoPlayer@@UAEHXZ" )() throw( ... );
extern "C" void __identifier( "?getVideo@VideoPlayer@@UAEPBUVideo@@H@Z" )() throw( ... );
extern "C" void __identifier( "?getVideo@VideoPlayer@@UAEPBUVideo@@VAsciiString@@@Z" )() throw( ... );
extern "C" void __identifier( "?getFieldParse@VideoPlayer@@UBEPBUFieldParse@@XZ" )() throw( ... );
extern "C" void __identifier( "?notifyVideoPlayerOfNewProvider@VideoPlayer@@UAEXE@Z" )() throw( ... );
extern "C" void __identifier( "?getSubTitleMgrForVideo@VideoPlayer@@UAEPAVSubTitleManager@@ABVAsciiString@@@Z" )() throw( ... );
extern "C" void __identifier( "?rva007E3AC0@VideoPlayer@@UAEXXZ" )() throw( ... );

class SubsystemInterface
{
public:
	SubsystemInterface();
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
private:
    char m_pad04[4];
};

class VideoPlayerInterface : public SubsystemInterface
{
public:
	VideoPlayerInterface();
	virtual ~VideoPlayerInterface();
public:
	BFME_TABLE_SLOT( subsystemInterfaceSlot02, SubsystemInterface, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot03, SubsystemInterface, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot07, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

class VideoPlayer : public VideoPlayerInterface
{
public:
	VideoPlayer(AsciiString (__cdecl *makeName)(),
        bool (__cdecl *fetchLabel)(const char *, UnicodeString *), CreateSubtitleEntry createEntry);
    AsciiString (__cdecl *m_makeNameCallback)();
    bool (__cdecl *m_fetchLabel)(const char *, UnicodeString *);
    CreateSubtitleEntry m_createSubtitleEntry;
    bool m_pending;
    virtual __declspec(noinline) ~VideoPlayer();
public:
	BFME_TABLE_SLOT( subsystemInterfaceSlot01, SubsystemInterface, "?init@VideoPlayer@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot04, SubsystemInterface, "?reset@VideoPlayer@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot05, SubsystemInterface, "?update@VideoPlayer@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot09, SubsystemInterface, "?deinit@VideoPlayer@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot10, SubsystemInterface, "?loseFocus@VideoPlayer@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot11, SubsystemInterface, "?regainFocus@VideoPlayer@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot12, SubsystemInterface, "?open@VideoPlayer@@UAEPAVVideoStreamInterface@@VAsciiString@@H@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot13, SubsystemInterface, "?firstStream@VideoPlayer@@UAEPAVVideoStreamInterface@@XZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot14, SubsystemInterface, "?closeAllStreams@VideoPlayer@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot15, SubsystemInterface, "?addVideo@VideoPlayer@@UAEXPAUVideo@@@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot16, SubsystemInterface, "?removeVideo@VideoPlayer@@UAEXPAUVideo@@@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot17, SubsystemInterface, "?getNumVideos@VideoPlayer@@UAEHXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot18, SubsystemInterface, "?getVideo@VideoPlayer@@UAEPBUVideo@@H@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot19, SubsystemInterface, "?getVideo@VideoPlayer@@UAEPBUVideo@@VAsciiString@@@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot20, SubsystemInterface, "?getFieldParse@VideoPlayer@@UBEPBUFieldParse@@XZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot21, SubsystemInterface, "?notifyVideoPlayerOfNewProvider@VideoPlayer@@UAEXE@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot22, SubsystemInterface, "?getSubTitleMgrForVideo@VideoPlayer@@UAEPAVSubTitleManager@@ABVAsciiString@@@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot23, SubsystemInterface, "?rva007E3AC0@VideoPlayer@@UAEXXZ" )
};

// Retail 0x0081C500 and 0x0081C520 install the 24-slot interface table
// at VA 0x0112CC60. Limit inlining for the table's deleting
// destructor, then allow the complete player destructor to fold its base.
#pragma inline_depth(0)
VideoPlayerInterface::VideoPlayerInterface()
{
}

VideoPlayerInterface::~VideoPlayerInterface()
{
}

#pragma inline_depth(8)
// ??1VideoPlayer@@UAE@XZ
VideoPlayer::~VideoPlayer()
{
	if (this == TheVideoPlayer)
		TheVideoPlayer = 0;
}

VideoPlayer::VideoPlayer(AsciiString (__cdecl *makeName)(),
        bool (__cdecl *fetchLabel)(const char *, UnicodeString *), CreateSubtitleEntry createEntry)
{
    m_makeNameCallback = makeName;
    m_fetchLabel = fetchLabel;
    m_createSubtitleEntry = createEntry;
}
