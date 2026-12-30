// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport
// WorldBuilder names Libraries/Source/VideoPlayer/VideoPlayer.cpp.
// BFME stores the 28-byte Video records in a global vector at VA 0x0130B19C.
#include "../../../GameEngine/Include/GameClient/Video.h"
#include <new.h>
#include <string.h>
#include "SubTitle.h"
#include "../../../GameEngine/Include/Common/FieldParse.h"

extern const FieldParse g_0112CBD8[];

extern _STL::vector<Video> Rva0130B19CVideoTable;
extern const char g_Rva00D2CD30[]; // VideoPlayerQueries.cpp
extern "C" __declspec(dllimport) int __cdecl _memicmp(const void *, const void *, unsigned int);

class Xfer;

enum INILoadType
{
    INI_LOAD_INVALID = 0,
    INI_LOAD_OVERWRITE = 1
};

// sizeof(INI) is 0x848: the two locals sit at [esp+0x20] and [esp+0x868].
// The shared INI.h still declares the earlier (int, void *) tail.
// RVA 0x00853CB0 takes Xfer * and the callback. Both Video.ini loads
// pass the ILT entry at VA 0x0041BB4E for INI::parseVideoDefinition.
extern "C" void __identifier("?parseVideoDefinition@INI@@SAXPAV1@@Z")() throw(...);

class INI
{
public:
    INI();
    ~INI();
    // 0x00853CB0, matched in Libraries/Source/ini/INI.cpp.
    void load(AsciiString filename, int loadType, Xfer *pXfer, void (*parse)(INI *ini));

private:
    char m_storage[0x848];
};

// parseSubtitle (0x0081D7C0) is the callback for the per-movie subtitle INI.
extern void parseSubtitle(INI *, void *, void *, const void *);

class VideoStreamInterface
{
public:
    virtual void streamSlot00() = 0;
    virtual void streamSlot01() = 0;
    virtual void streamSlot02() = 0;
    virtual void streamSlot03() = 0;
    virtual void streamSlot04() = 0;
    virtual void streamSlot05() = 0;
    virtual void streamSlot06() = 0;
    virtual void close() = 0;

    VideoStreamInterface *mpNext; // WorldBuilder VideoPlayer.cpp line 377
};

// VA 0x0130B198. The list insertion helper at 0x0081C420 owns the head.
extern "C" VideoStreamInterface *g_bfmeHeadEQB;

class VideoPlayer
{
public:
    virtual void slot00();
    // Retail table VA 0x0112CCC0. Only the methods used here have signatures.
    virtual void init();
    virtual void videoPlayerSlot02();
    virtual void videoPlayerSlot03();
    virtual void reset();
    virtual void update();
    virtual void videoPlayerSlot06();
    virtual void videoPlayerSlot07();
    virtual void videoPlayerSlot08();
    virtual void deinit();
    virtual void loseFocus();
    virtual void regainFocus();
    virtual VideoStreamInterface *open(AsciiString movieTitle, int initializationFlag);
    virtual VideoStreamInterface *firstStream();
    virtual void closeAllStreams();
    virtual void addVideo(Video *video);
    virtual void removeVideo(Video *video);
    virtual int getNumVideos();
    // MSVC orders overloaded virtuals in reverse declaration order.
    virtual const Video *getVideo(AsciiString movieTitle);
    virtual const Video *getVideo(int index);
    virtual const FieldParse *getFieldParse() const;
    virtual void notifyVideoPlayerOfNewProvider(unsigned char available);
    virtual SubTitleManager *getSubTitleMgrForVideo(const AsciiString &title);
    virtual void rva007E3AC0();

    VideoStreamInterface *rva0081C420(VideoStreamInterface *pNewStream);
    void rva0081C7E0(AsciiString &out);

    char m_pad04[4];
    AsciiString (__cdecl *m_makeNameCallback)(); // +0x08
    bool (__cdecl *m_fetchLabel)(const char *, UnicodeString *); // +0x0c
    CreateSubtitleEntry m_createSubtitleEntry; // +0x10, the entry factory
    bool m_pending; // +0x14, set by slot 23 for the next reset
};

class BfmeAwakenLog
{
public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual void slot0C();
    virtual void slot10();
    virtual void slot14();
    virtual void slot18();
    virtual void slot1C();
    virtual void slot20();
    virtual void slot24();
    virtual void slot28();
    virtual void slot2C();
    virtual void slot30();
    virtual void slot34();
    virtual BfmeAwakenLog *slot38(const char *text);
    virtual void slot3C();
    virtual void slot40();
    virtual void slot44();
    virtual void slot48();
    virtual BfmeAwakenLog *slot4C(int value);
};

class BfmeAwakenDebug
{
public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual void slot0C();
    virtual void slot10();
    virtual void slot14();
    virtual void slot18();
    virtual void slot1C();
    virtual void slot20();
    virtual void slot24();
    virtual void slot28();
    virtual void slot2C();
    virtual void slot30();
    virtual void slot34();
    virtual void slot38();
    virtual void slot3C();
    virtual void slot40();
    virtual void slot44();
    virtual void slot48();
    virtual void slot4C();
    virtual void slot50();
    virtual void slot54();
    virtual void slot58();
    virtual void slot5C();
    virtual void slot60();
    virtual void slot64();
    virtual void slot68();
    virtual BfmeAwakenLog *slot6C(int first, int second);
};

extern void *g_Rva00F36E5C; // VA 01336E5C debug manager cell (data_rows.csv owner)
#define TheBfmeAwakenDebug (static_cast<BfmeAwakenDebug *>(g_Rva00F36E5C))
extern void _bfme_debugRecordCallsite(int kind);

template <bool ignoreCase>
inline int compareVideoNames(const StringBase<char> &left, const StringBase<char> &right)
{
    int thatLength = right.getLength();
    const char *thatText = right.str();
    int selfLength = left.getLength();
    const char *selfText = left.str();
    int count = selfLength < thatLength ? selfLength : thatLength;
    int result = ignoreCase ? _memicmp(selfText, thatText, count)
                            : memcmp(selfText, thatText, count);
    if (result != 0)
        return result;
    return selfLength - thatLength;
}

// WorldBuilder VA 0x010FC32C and retail VA 0x0112CD30 name this method. parseSubtitle calls slot +0x58.
// ?getSubTitleMgrForVideo@VideoPlayer@@UAEPAVSubTitleManager@@ABVAsciiString@@@Z
SubTitleManager *VideoPlayer::getSubTitleMgrForVideo(const AsciiString &title)
{
    for (unsigned int index = 0; index < Rva0130B19CVideoTable.size(); ++index)
    {
        Video &video = Rva0130B19CVideoTable[index];
        SubTitleManager *manager = video.m_subTitleMgr;
        if (manager != 0 && compareVideoNames<true>(title, manager->m_name) == 0)
            return video.m_subTitleMgr;
    }

    _bfme_debugRecordCallsite(1);
    TheBfmeAwakenDebug->slot60();
    BfmeAwakenLog *report = TheBfmeAwakenDebug->slot6C(0, 0);
    report->slot38(g_Rva00D2CD30)->slot4C(1);
    return 0;
}

static unsigned char s_videoPlayerInitialised;

void VideoPlayer::init(void)
{
    if (s_videoPlayerInitialised == 0)
    {
        INI ini;
        ini.load(AsciiString("Data\\INI\\Default\\Video.ini"),
            INI_LOAD_OVERWRITE, 0, (void (*)(INI *))__identifier("?parseVideoDefinition@INI@@SAXPAV1@@Z"));
        ini.load(AsciiString("Data\\INI\\Video.ini"),
            INI_LOAD_OVERWRITE, 0, (void (*)(INI *))__identifier("?parseVideoDefinition@INI@@SAXPAV1@@Z"));

        for (unsigned int index = 0; index < Rva0130B19CVideoTable.size(); ++index)
        {
            Video &video = Rva0130B19CVideoTable[index];
            if (video.m_hasSubtitles)
            {
                if (m_createSubtitleEntry != 0 && m_fetchLabel != 0)
                {
                    AsciiString path;
                    rva0081C7E0(path);

                    // MSVC reuses one header load for both base accessors.
                    const StringBase<char> &name = video.m_internalName;
                    int length = name.getLength();
                    const char *text = name.str();
                    path.StringBase<char>::concat(text, length);
                    path.StringBase<char>::concat(".ini", 4);

                    video.m_subTitleMgr =
                        new SubTitleManager(m_createSubtitleEntry, m_fetchLabel, path);

                    {
                        INI subtitleIni;
                        subtitleIni.load(path, INI_LOAD_OVERWRITE, 0,
                            (void (*)(INI *))parseSubtitle);
                    }
                }
            }
        }

        s_videoPlayerInitialised = 1;
    }
}

void VideoPlayer::reset()
{
    if (!m_pending)
        closeAllStreams();
    m_pending = false;
}

VideoStreamInterface *VideoPlayer::firstStream()
{
    return g_bfmeHeadEQB;
}

void VideoPlayer::closeAllStreams()
{
    VideoStreamInterface *stream;
    while ((stream = firstStream()) != 0)
        stream->close();
}

int VideoPlayer::getNumVideos()
{
    return (int)Rva0130B19CVideoTable.size();
}

const Video *VideoPlayer::getVideo(int index)
{
    if (index >= 0 && index < (int)Rva0130B19CVideoTable.size())
        return &Rva0130B19CVideoTable[index];
    return 0;
}

// ?getVideo@VideoPlayer@@UAEPBUVideo@@VAsciiString@@@Z
const Video *VideoPlayer::getVideo(AsciiString movieTitle)
{
    AsciiString title(movieTitle);
    title.StringBase<char>::trim();

    Video *it = Rva0130B19CVideoTable.begin();
    for (; it != Rva0130B19CVideoTable.end(); ++it)
    {
        AsciiString name(it->m_internalName);
        name.StringBase<char>::trim();
        if (compareVideoNames<true>(name, title) == 0)
            return it;
    }
    return 0;
}

void VideoPlayer::removeVideo(Video *video)
{
    for (_STL::vector<Video>::iterator it = Rva0130B19CVideoTable.begin();
         it != Rva0130B19CVideoTable.end(); ++it)
    {
        if (compareVideoNames<false>(it->m_internalName, video->m_internalName) == 0)
        {
            Rva0130B19CVideoTable.erase(it);
            return;
        }
    }
}

void VideoPlayer::addVideo(Video *video)
{
    for (_STL::vector<Video>::iterator it = Rva0130B19CVideoTable.begin();
         it != Rva0130B19CVideoTable.end(); ++it)
    {
        if (compareVideoNames<false>(it->m_internalName, video->m_internalName) == 0)
        {
            *it = *video;
            return;
        }
    }

    Rva0130B19CVideoTable.push_back(*video);
}

void VideoPlayer::update()
{
}

void VideoPlayer::deinit()
{
}

void VideoPlayer::loseFocus()
{
}

void VideoPlayer::regainFocus()
{
}

VideoStreamInterface *VideoPlayer::open(AsciiString, int)
{
    return 0;
}

const FieldParse *VideoPlayer::getFieldParse() const
{
    return g_0112CBD8;
}

void VideoPlayer::notifyVideoPlayerOfNewProvider(unsigned char)
{
}

// Slot 23 requests that the next reset skip closeAllStreams.
void VideoPlayer::rva007E3AC0()
{
    m_pending = true;
}

VideoStreamInterface *VideoPlayer::rva0081C420(VideoStreamInterface *pNewStream)
{
    for (VideoStreamInterface *p = g_bfmeHeadEQB; p != 0; p = p->mpNext)
        if (p == pNewStream)
            return pNewStream;
    pNewStream->mpNext = g_bfmeHeadEQB;
    g_bfmeHeadEQB = pNewStream;
    return pNewStream;
}

void VideoPlayer::rva0081C7E0(AsciiString &out)
{
    if (m_makeNameCallback != 0)
        out.format(AsciiString("Data/%s/Movies/"), m_makeNameCallback().str());
}
