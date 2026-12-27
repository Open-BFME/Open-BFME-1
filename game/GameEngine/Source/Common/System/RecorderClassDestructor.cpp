// cl: /DNDEBUG /MD /EHsc
// Open-BFME7: the destructor at 0x00099070 (125 B) is RecorderClass's (the
// class the pinned constructor at 0x000993E0 builds, RecorderClassConstructor.cpp).
// The body frees the file handle at +0xC through the global bfmeFreeUXB import
// if it is set, then the members unwind in reverse declaration order: the
// embedded 0x278-byte ReplayGameInfo store at +0x20 (its destructor is the
// already-landed empty ReplayGameInfo::~ReplayGameInfo at 0x00099000), the
// AsciiString at +0x1C, the AsciiString at +0x10, then the SubsystemInterface
// base.

extern "C" __declspec(dllimport) void __cdecl fclose(void *p) throw();

#include "../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

// Out-of-line: this body is matched at 0x00099000 as
// ReplayGameInfo::~ReplayGameInfo (BfmeOwnerDtorBU.cpp); declare only, so the call
// resolves to that existing definition rather than redefining the layout.
class ReplayGameInfo
{
public:
    ~ReplayGameInfo();
};

class SubsystemInterface
{
public:
    virtual ~SubsystemInterface();
    virtual void init(void) = 0;
    virtual bool loadIniFilesFromLegend(void);
    virtual void postProcessLoad(void);
    virtual void reset(void) = 0;
    virtual void update(void) = 0;
    virtual bool rva00067940(int);
    virtual void unidentifiedSlot07(void);
    virtual void unidentifiedSlot08(int);
};

class RecorderClass : public SubsystemInterface
{
public:
    virtual ~RecorderClass();
    virtual void init(void);
    virtual void reset(void);
    virtual void update(void);

private:
    char m_unreconstructed04[0x0C - 0x04];
    void *m_bfmeFile;					// +0x0C
    AsciiString m_bfmeFileName;		// +0x10
    int m_bfmeCurrentFilePosition;			// +0x14
    int m_bfmeMode;					// +0x18
    AsciiString m_bfmeCurrentReplayFilename;	// +0x1C
    ReplayGameInfo m_bfmeGameInfo;				// +0x20
};

// ??1RecorderClass@@UAE@XZ
RecorderClass::~RecorderClass()
{
    if (m_bfmeFile)
        fclose(m_bfmeFile);
}
