// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// WorldBuilder identifies this unit and the SubTitleManager accessors.
// See targets/game/reverse/identity_evidence/video-library-subtitles.md.
#include "SubTitle.h"
#include <string.h>
#include <float.h>
#include "../../../GameEngine/Include/Common/FieldParse.h"

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

template <>
inline bool StringBase<unsigned short>::isEmpty() const
{
    return m_data == 0 || m_data->length == 0;
}

inline UnicodeString::UnicodeString() : m_text(0) {}
// Retail inlines the UnicodeString forwarding members and calls the
// StringBase<unsigned short> copy and release bodies directly.
inline UnicodeString::UnicodeString(const UnicodeString &other)
{
    ((StringBase<unsigned short> *)this)
        ->StringBase<unsigned short>::StringBase(
            *(const StringBase<unsigned short> *)&other);
}

inline UnicodeString::~UnicodeString()
{
    ((StringBase<unsigned short> *)this)->releaseBuffer();
}

class SubtitleEntry
{
public:
    SubtitleEntry(const UnicodeString &text, unsigned int color, int style,
        int alignment, int line, int startFrame, int endFrame);

protected:
    virtual ~SubtitleEntry();

private:
    UnicodeString m_text;
    unsigned int m_color;
    int m_style;
    int m_alignment;
    int m_line;
    int m_startFrame;
    int m_endFrame;
    bool m_displayed;
    friend class SubTitleManager;
    UnicodeString getString006ED320();

    virtual void tableSlot01() = 0;
};

class SubtitleCrashMessage
{
public:
    virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual void slot0C();
    virtual void slot10(); virtual void slot14(); virtual void slot18(); virtual void slot1C();
    virtual void slot20(); virtual void slot24(); virtual void slot28(); virtual void slot2C();
    virtual void slot30(); virtual void slot34();
    virtual SubtitleCrashMessage *setText(const char *text);
    virtual void slot3C(); virtual void slot40(); virtual void slot44(); virtual void slot48();
    virtual void show(bool visible);
};

struct Rva00889690Obj
{
public:
    virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual void slot0C();
    virtual void slot10(); virtual void slot14(); virtual void slot18(); virtual void slot1C();
    virtual void slot20(); virtual void slot24(); virtual void slot28(); virtual void slot2C();
    virtual void slot30(); virtual void slot34(); virtual void slot38(); virtual void slot3C();
    virtual void slot40(); virtual void slot44(); virtual void slot48(); virtual void slot4C();
    virtual void slot50(); virtual void slot54(); virtual void slot58(); virtual void slot5C();
    virtual void beginReport();
    virtual void slot64(); virtual void slot68();
    virtual SubtitleCrashMessage *getCrashMessage(void *first, void *second);
};

// Retail 0x01336E5C is ?g_Rva00F36E5C@@3PAXA (data_rows.csv,
// debug/Rva00F36E5C.cpp); g_rva00889690 was only a pin.
extern void *g_Rva00F36E5C;
#define g_rva00889690 ( *(Rva00889690Obj **)&g_Rva00F36E5C )
void _bfme_debugRecordCallsite(int kind);

// INI::load uses the same callback signature and 0x848-byte INI as VideoPlayer::init.
class Xfer;
class INI
{
public:
    INI();
    ~INI();
    void load(AsciiString, int, Xfer *, void (*)(INI *));
    const char *getNextToken( const char *separators = 0 );
    void initFromINI( void *instance, const FieldParse *parseTable );
    int getLineNum( void ) const;
    const char *getNextTokenOrNull( const char *separators = 0 );
    const char *getNextSubToken( const char *expected );
    static float scanReal(const char *token);
    static int scanInt( const char *token );
    static int scanIndexList( const char *token, const char * const *nameList );

    AsciiString getFilename( void ) const
    {
        return m_filename;
    }

    const char *getSeps( void ) const { return m_seps; }
    const char *getSepsColon( void ) const { return m_sepsColon; }

    char m_prefix[ 4 ];
    AsciiString m_filename;
    char m_unknown008[ 0x414 - 8 ];
    const char *m_seps;
    const char *m_sepsPercent;
    const char *m_sepsColon;
    char m_tail[0x848 - 0x420];
};

class VideoPlayerInterface
{
public:
    virtual ~VideoPlayerInterface() { }
    virtual void slot01() = 0;
    virtual void slot02() = 0;
    virtual void slot03() = 0;
    virtual void slot04() = 0;
    virtual void slot05() = 0;
    virtual void slot06() = 0;
    virtual void slot07() = 0;
    virtual void slot08() = 0;
    virtual void slot09() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual void slot14() = 0;
    virtual void slot15() = 0;
    virtual void slot16() = 0;
    virtual void slot17() = 0;
    virtual void slot18() = 0;
    virtual void slot19() = 0;
    virtual void slot20() = 0;
    virtual void slot21() = 0;
    virtual SubTitleManager *getSubTitleMgrForVideo( const AsciiString &title ) = 0;
};

extern VideoPlayerInterface *TheVideoPlayer;
class INIException
{
public:
    INIException( int argumentCount, const char *format, ... );
    INIException( const INIException &other );
    ~INIException();

    char *mFailureMessage;
    int m_argumentCount;
};

// The three data rows remain in Rva0081DE40ParseSubTitleEntry.cpp.
extern const FieldParse Rva0081D7C0FieldParseTable[];
extern const char *const Rva012C5190SubtitleStyleNames[];
extern const char *const Rva012C51ACSubtitleAlignNames[];

// 0x0081D400: `mov eax,0x0112CDA0 / ret` after int3 padding, returning the
// subtitle field-parse table parseSubtitle hands to initFromINI. Unreferenced
// in retail; address-derived name.
const FieldParse *Rva0081D400GetFieldParse()
{
    return Rva0081D7C0FieldParseTable;
}

// The render callback at entry slot 1 takes the manager and four coordinates.
class Rva0081D520Owner;
class Rva0081D520Listener
{
public:
    virtual void unknown0();
    virtual void receive(int value, Rva0081D520Owner *owner,
                         float x0, float y0, float x1, float y1);
};
class Rva0081D520Owner
{
public:
    void broadcast(int value, float x0, float y0, float x1, float y1);
private:
    unsigned char unmodelled[0x14];
    Rva0081D520Listener **begin;
    Rva0081D520Listener **end;
};
void Rva0081D520Owner::broadcast(int value, float x0, float y0, float x1, float y1)
{
    for (unsigned i = 0; i < (unsigned)(end - begin); ++i)
        begin[i]->receive(value, this, x0, y0, x1, y1);
}

// Open BFME 2: Code/GameEngine/Source/GameClient/Rva006883F0Finish.cpp.
void Rva0081D600ParseLineTable(INI *ini, void *, void *store, const void *)
{
    float *lineTable = (float *)store;
    SubTitleManager *manager = TheVideoPlayer->getSubTitleMgrForVideo(ini->getFilename());
    if (manager != 0 && lineTable != 0)
    {
        manager->m_enabled = true;
        volatile float lastValue = -FLT_MAX;
        for (int index = 0; index < 15; ++index)
        {
            float value = INI::scanReal(ini->getNextToken(0));
            if (!(value >= 0.0f && value <= 1.0f && value > lastValue + 0.01875f))
                throw INIException(8,
                    "LineTable values must be in the range (0.0 - 1.0) must increase in value. %s line %d",
                    ini->getFilename(), ini->getLineNum());
            lastValue = value;
            lineTable[index] = value;
        }
        return;
    }
    throw INIException(9, "Could not locate SubTitleManager for %s", ini->getFilename());
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
SubtitleEntry::SubtitleEntry(const UnicodeString &text, unsigned int color,
    int style, int alignment, int line, int startFrame, int endFrame) :
    m_text(text),
    m_color(color),
    m_style(style),
    m_alignment(alignment),
    m_line(line),
    m_startFrame(startFrame),
    m_endFrame(endFrame),
    m_displayed(false)
{
}

SubtitleEntry::~SubtitleEntry()
{
}
// ?parseSubtitle@@YAXPAVINI@@PAX1PBX@Z
void parseSubtitle( INI *ini, void *, void *, const void * )
{
    const void *subtitle = TheVideoPlayer->getSubTitleMgrForVideo( ini->getFilename() );
    if ( subtitle != 0 )
    {
        if ( ini->getNextToken( 0 ) != 0 )
        {
            ini->initFromINI( const_cast<void *>( subtitle ), Rva0081D7C0FieldParseTable );
        }
    }
    else
    {
        throw INIException( 8, "Could not get SubTitleMgr * for %s on line %d",
            ini->getFilename(), ini->getLineNum() );
    }
}

bool SubTitleManager::HasBeenDisplayed(int index) const
{
    if (index < (int)m_entries.size())
        return m_entries[index]->m_displayed;

    _bfme_debugRecordCallsite(1);
    Rva00889690Obj *manager = g_rva00889690;
    manager->beginReport();
    manager = g_rva00889690;
    SubtitleCrashMessage *message = manager->getCrashMessage(0, 0);
    message->setText("Index out of range in SubTitleManager::HasBeenDisplayed.")->show(true);
    return false;
}

UnicodeString SubTitleManager::GetText(int index) const
{
    if (index < (int)m_entries.size())
        return m_entries[index]->getString006ED320();

    _bfme_debugRecordCallsite(1);
    Rva00889690Obj *manager = g_rva00889690;
    manager->beginReport();
    manager = g_rva00889690;
    SubtitleCrashMessage *message = manager->getCrashMessage(0, 0);
    message->setText("Index out of range in SubTitleManager::GetText().")->show(true);
    return UnicodeString();
}

void SubTitleManager::SetDisplayedStats(int index)
{
    if (index < (int)m_entries.size())
    {
        m_entries[index]->m_displayed = true;
        return;
    }

    _bfme_debugRecordCallsite(1);
    Rva00889690Obj *manager = g_rva00889690;
    manager->beginReport();
    manager = g_rva00889690;
    SubtitleCrashMessage *message = manager->getCrashMessage(0, 0);
    message->setText("Index out of range in SubTitleManager::SetDisplayedStats().")->show(true);
}

unsigned int SubTitleManager::GetColor(int index) const
{
    if (index < (int)m_entries.size())
        return m_entries[index]->m_color;

    _bfme_debugRecordCallsite(1);
    Rva00889690Obj *manager = g_rva00889690;
    manager->beginReport();
    manager = g_rva00889690;
    SubtitleCrashMessage *message = manager->getCrashMessage(0, 0);
    message->setText("Index out of range in SubTitleManager::GetColor().")->show(true);
    return 0xFFFF00FF;
}

int SubTitleManager::GetStartFrame(int index) const
{
    if (index < (int)m_entries.size())
        return m_entries[index]->m_startFrame;

    _bfme_debugRecordCallsite(1);
    Rva00889690Obj *manager = g_rva00889690;
    manager->beginReport();
    manager = g_rva00889690;
    SubtitleCrashMessage *message = manager->getCrashMessage(0, 0);
    message->setText("Index out of range in SubTitleManager::GetStartFrame.")->show(true);
    return 0x7FFFFFFF;
}

SubTitleManager::SubTitleManager(CreateSubtitleEntry createEntry, bool (__cdecl *fetchLabel)(const char *, UnicodeString *),
    const AsciiString &name) :
    m_createEntry(createEntry),
    m_fetchLabel(fetchLabel),
    m_name(name),
    m_fontName(),
    m_fontPitch(0),
    m_entries(),
    m_enabled(false)
{
    m_startFrame = 0x7FFFFFFF;
    // Keep the sentinel visible before the remaining state is cleared, as retail does.
    _ReadWriteBarrier();
    m_state[0] = 0;
    m_state[1] = 0;
    m_state[2] = 0;
    m_state[3] = 0;
    m_state[4] = 0;
    m_state[5] = 0;
    m_state[6] = 0;
    m_state[7] = 0;
    m_state[8] = 0;
    m_state[9] = 0;
    m_state[10] = 0;
    m_state[11] = 0;
    m_state[12] = 0;
    m_state[13] = 0;
    m_state[14] = 0;
}

void SubTitleManager::addSubtitle(const UnicodeString &text, unsigned int color,
    int style, int alignment, int line, int startFrame, int endFrame)
{
    SubtitleEntry *entry = m_createEntry(&m_fontName, m_fontPitch, text, color,
        style, alignment, line, startFrame, endFrame);
    m_entries.push_back(entry);
}

void SubTitleManager::clear0081DBE0()
{
    for (SubtitleEntry **it = m_entries.begin(); it != m_entries.end(); ++it)
        delete *it;
    m_entries.clear();
    m_name.StringBase<char>::clear();
    m_fontName.StringBase<char>::clear();
    m_fontPitch = 0;
}

SubTitleManager::~SubTitleManager()
{
    clear0081DBE0();
}

extern "C" void __identifier("?parseVideoDefinition@INI@@SAXPAV1@@Z")() throw(...);

static __forceinline AsciiString &assignFileName(AsciiString &name, const char *filename)
{
    name.StringBase<char>::set(filename, filename ? (int)strlen(filename) : 0);
    return name;
}

void SubTitleManager::load0081DD20(const char *filename)
{
    clear0081DBE0();
    assignFileName(m_name, filename);
    INI ini;
    ini.load(AsciiString(filename), 1, 0, (void (*)(INI *))__identifier("?parseVideoDefinition@INI@@SAXPAV1@@Z"));
}

enum
{
    SUBTITLE_FIELD_UNSET = 0x7fffffff,
    SUBTITLE_MAX_LINES = 15
};

// Parses Label/Color/Style/Align/Line/StartFrame/EndFrame and adds one
// subtitle to the video's manager. Copying store first lets text take its dead
// argument slot as retail does; the no-manager throw comes last (EH state 0xC).
void rva0081DE40ParseSubTitleEntry( INI *ini, void *, void *store, const void * )
{
    void *target = store;
    SubTitleManager *manager = TheVideoPlayer->getSubTitleMgrForVideo( ini->getFilename() );
    if ( manager != 0 && target != 0 )
    {
        UnicodeString text;
        unsigned int color = 0;
        int style = SUBTITLE_FIELD_UNSET;
        int align = SUBTITLE_FIELD_UNSET;
        int line = SUBTITLE_FIELD_UNSET;
        int startFrame = SUBTITLE_FIELD_UNSET;
        int endFrame = SUBTITLE_FIELD_UNSET;
        for ( const char *token = ini->getNextTokenOrNull( ini->getSepsColon() ); token != 0;
            token = ini->getNextTokenOrNull( ini->getSepsColon() ) )
        {
            if ( _strcmpi( token, "Label" ) == 0 && text.isEmpty() )
            {
                const char *label = ini->getNextTokenOrNull( ini->getSeps() );
                if ( label == 0 || !text.isEmpty() || !manager->m_fetchLabel( label, &text ) )
                {
                    throw INIException( 8, "Invalid text label while parsing %s on line %d",
                        ini->getFilename(), ini->getLineNum() );
                }
            }
            else if ( _strcmpi( token, "Color" ) == 0 && color == 0 )
            {
                const char *names[ 3 ] = { "R", "G", "B" };
                for ( int i = 0; i < 3; ++i )
                {
                    int value = INI::scanInt( ini->getNextSubToken( names[ i ] ) );
                    if ( value < 0 || value > 255 )
                    {
                        throw INIException( 3, "color value %s=%i out of range (0..255) in %s on line %d",
                            names[ i ], value, ini->getFilename(), ini->getLineNum() );
                    }
                    color = ( color << 8 ) | value;
                }
                color |= 0xff000000;
            }
            else if ( _strcmpi( token, "Style" ) == 0 && style == SUBTITLE_FIELD_UNSET )
            {
                const char *value = ini->getNextTokenOrNull( ini->getSepsColon() );
                if ( value == 0 )
                {
                    throw INIException( 8, "Expected subtitle style type not found in %s on line %d",
                        ini->getFilename(), ini->getLineNum() );
                }
                style = INI::scanIndexList( value, Rva012C5190SubtitleStyleNames );
            }
            else if ( _strcmpi( token, "Align" ) == 0 && align == SUBTITLE_FIELD_UNSET )
            {
                const char *value = ini->getNextTokenOrNull( ini->getSepsColon() );
                if ( value == 0 )
                {
                    throw INIException( 8, "Expected subtitle alignment type not found in %s on line %d",
                        ini->getFilename(), ini->getLineNum() );
                }
                align = INI::scanIndexList( value, Rva012C51ACSubtitleAlignNames );
            }
            else if ( _strcmpi( token, "Line" ) == 0 && line == SUBTITLE_FIELD_UNSET )
            {
                const char *value = ini->getNextTokenOrNull( ini->getSepsColon() );
                if ( value != 0 )
                {
                    line = INI::scanInt( value ) - 1;
                    if ( line < 0 || line >= SUBTITLE_MAX_LINES )
                    {
                        throw INIException( 3, "Subtitle Line value %d out of range (%d..%d) in %s on line %d",
                            line, 1, SUBTITLE_MAX_LINES, ini->getFilename(), ini->getLineNum() );
                    }
                }
                else
                {
                    throw INIException( 8, "Expected subtitle line value for Line: not found in %s on line %d",
                        ini->getFilename(), ini->getLineNum() );
                }
            }
            else if ( _strcmpi( token, "StartFrame" ) == 0 && startFrame == SUBTITLE_FIELD_UNSET )
            {
                const char *value = ini->getNextTokenOrNull( ini->getSepsColon() );
                if ( value != 0 )
                {
                    startFrame = INI::scanInt( value );
                    if ( startFrame < 0 )
                    {
                        throw INIException( 3, "Subtitle StartFrame must be greater than 0 in %s on line %d",
                            ini->getFilename(), ini->getLineNum() );
                    }
                }
                else
                {
                    throw INIException( 8, "Expected subtitle StartFrame value for StartFrame: not found in %s on line %d",
                        ini->getFilename(), ini->getLineNum() );
                }
            }
            else if ( _strcmpi( token, "EndFrame" ) == 0 && endFrame == SUBTITLE_FIELD_UNSET )
            {
                const char *value = ini->getNextTokenOrNull( ini->getSepsColon() );
                if ( value != 0 )
                {
                    endFrame = INI::scanInt( value );
                    if ( endFrame < 0 )
                    {
                        throw INIException( 3, "Subtitle EndFrame must be greater than 0 in %s on line %d",
                            ini->getFilename(), ini->getLineNum() );
                    }
                }
                else
                {
                    throw INIException( 8, "Expected subtitle EndFrame value for EndFrame: not found in %s on line %d",
                        ini->getFilename(), ini->getLineNum() );
                }
            }
            else
            {
                throw INIException( 3, "bad colon spacing, or unexpected token in TransitionDamageFXModuleData::NeighborIDSubobjectNameDataAppend" );
            }
        }
        manager->addSubtitle( text, color, style, align, line, startFrame, endFrame );
    }
    else
    {
        throw INIException( 9, "Could not locate SubTitleManager for %s", ini->getFilename() );
    }
}

// ILT 0x00014952 calls this copy of the entry's wide text.
UnicodeString SubtitleEntry::getString006ED320()
{
    return m_text;
}
