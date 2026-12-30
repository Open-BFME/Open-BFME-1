#pragma once

#include "../WWVegas/WWLib/ascii_string.h"
#include "../WWVegas/WWLib/unicode_string.h"
#include <vector>

class INI;
class SubtitleEntry;

typedef SubtitleEntry *(__cdecl *CreateSubtitleEntry)(AsciiString *, int,
    const UnicodeString &, unsigned int, int, int, int, int, int);

// WorldBuilder SubTitle.cpp and SubTitle.h spell the manager and its accessors.
// Retail FieldParse VA 0x0112CDA0 anchors FontName +0x0C, FontPitch +0x10,
// entries +0x14, SubTitleType +0x20 and LineTable +0x24.
class SubTitleManager
{
public:
    SubTitleManager(CreateSubtitleEntry createEntry, bool (__cdecl *fetchLabel)(const char *, UnicodeString *), const AsciiString &name);
    void addSubtitle(const UnicodeString &text, unsigned int color, int style,
        int alignment, int line, int startFrame, int endFrame);
    bool HasBeenDisplayed(int index) const;
    UnicodeString GetText(int index) const;
    void SetDisplayedStats(int index);
    unsigned int GetColor(int index) const;
    int GetStartFrame(int index) const;

    ~SubTitleManager();
    void clear0081DBE0();
    void load0081DD20(const char *filename);

private:
    friend class VideoPlayer;
    friend class Rva006EE520;
    friend void Rva0081D600ParseLineTable(INI *, void *, void *, const void *);
    friend void rva0081DE40ParseSubTitleEntry(INI *, void *, void *, const void *);
    CreateSubtitleEntry m_createEntry;
    bool (__cdecl *m_fetchLabel)(const char *, UnicodeString *);
    AsciiString m_name;
    AsciiString m_fontName;
    int m_fontPitch;
    _STL::vector<SubtitleEntry *> m_entries;
    int m_startFrame;
    int m_state[15];
    bool m_enabled;
};
