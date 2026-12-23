// cl: /DNDEBUG /MD /EHsc /Oy- /Iinputs/reference/shims/sweep
// Debug::CrashDone, retail 0x0088BB60: Debug vtable 0x01133058 slot 19. It runs
// while the current output type is Crash (2) and titles its dialog "Error hit".
// Twin of the assert finalizer in DebugFinishAssert0088B530.cpp.
//
// The argument is a dword mode: 0 reports, 1 ends the game, 2 only appends the
// report to errors.txt.
#include <windows.h>
#include <string.h>
#include <stdlib.h>
extern "C" __declspec(dllimport) void __stdcall RaiseException(DWORD, DWORD, DWORD, const DWORD *);
extern void *DebugAllocMemory(unsigned);
extern "C" int Rva0088E1A0ShowAssertCrashDialog(const char *, const char *);
int __stdcall EnumThreadWndProc(void *, long);
struct BfmeThingQO
{
    void bfmeFlushQO(int);
};
void bfmeLogQO(BfmeThingQO *, int, const char *, ...);
int d_00889760(void *code, void *info, void *fullMemory);
class Rva0088A1F0Owner
{
  public:
    void broadcast();
};
class DebugStackwalk
{
  public:
    class Signature
    {
      public:
        unsigned count, addresses[256];
        Signature() : count(0)
        {
        }
    };
    static int StackWalk(Signature &, _CONTEXT *, bool);
};
class Debug
{
  public:
    virtual ~Debug();
    virtual void slot04();
    virtual void slot08();
    virtual void slot0c();
    virtual void slot10();
    virtual void slot14();
    virtual void slot18();
    virtual void slot1c();
    virtual void slot20();
    virtual void slot24();
    virtual void slot28();
    virtual void slot2c();
    virtual void slot30();
    virtual Debug &streamInt(int);
    virtual Debug &streamText(const char *);
    virtual void slot3c();
    virtual void slot40();
    virtual void slot44();
    virtual void slot48();
    virtual bool CrashDone(int mode);
    virtual void slot50();
    virtual void slot54();
    virtual void slot58();
    virtual void slot5c();
    virtual void slot60();
    virtual void slot64();
    virtual void slot68();
    virtual void slot6c();
    virtual void slot70();
    virtual void slot74();
    virtual void slot78();
    virtual void slot7c();
    virtual void slot80();
    virtual void slot84();
    virtual void slot88();
    virtual void slot8c();
    virtual void slot90();
    virtual void slot94();
    virtual void slot98();
    virtual bool isWindowed();
    struct FrameHashEntry
    {
        FrameHashEntry *next;
        unsigned frameAddr, frameType;
        const char *fileOrGroup;
        int line, hits, status;
    };
    char pad04[0x9c80];
    struct Buffer
    {
        char *buffer;
        unsigned used, allocated;
        bool lastWasCR;
    } ioBuffer[7];
    int curType;
    char curSource[256];
    long disableAssertsEtc;
    FrameHashEntry *curFrameEntry;
    char pad9e00[0x6d];
    bool m_noStackWalk;
    char pad9e6e[0xdc];
    bool m_fullMemoryDump;
    bool m_logErrorsToFile;
    bool m_noAssertDialog;
    char pad9f4d[0xb];
    bool m_inAssertDialog;

  private:
    void AddPatternEntry(unsigned, bool, const char *);

};
Debug &operator<<(Debug &, const DebugStackwalk::Signature &);
// Retail RVA 0x0088B69C reads the canonical pointer cell at VA 0x01336E5C.
extern void *g_Rva00F36E5C;
#define TheDebug ((Debug *)g_Rva00F36E5C)
struct BfmeCsDWA;
extern BfmeCsDWA g_bfmeCsDWC;
extern bool g_01336E79;
#define DebugLock ((LPCRITICAL_SECTION)&g_bfmeCsDWC)
#define DebugFlag g_01336E79

bool Debug::CrashDone(int mode)
{
    if (curType == 2)
    {
        if (curFrameEntry->hits > 1 && mode != 2)
            streamText(" (hit #").streamInt(curFrameEntry->hits).streamText(")");
        if (!ioBuffer[curType].lastWasCR)
            streamText("\n");
        const char *addInfo = mode == 1 ? "\nBecause of the severity of this error the game will now exit." : "";
        if ((!m_noStackWalk && mode != 2) || mode == 1)
        {
            DebugStackwalk::Signature sig;
            if (DebugStackwalk::StackWalk(sig, 0, mode == 1))
                (*this) << sig;
        }
        char *help = (char *)DebugAllocMemory(ioBuffer[curType].used + strlen(addInfo) + 1);
        strcpy(help, ioBuffer[curType].buffer + 84);
        strcat(help, addInfo);
        streamText("\n\n");
        ((BfmeThingQO *)this)->bfmeFlushQO(1);
        if (mode == 0)
        {
            if (TheDebug->isWindowed() && curFrameEntry->status != 3 && !m_noAssertDialog)
            {
                m_inAssertDialog = true;
                int result = Rva0088E1A0ShowAssertCrashDialog("Error hit", help);
                m_inAssertDialog = false;
                switch (result)
                {
                case 1:
                    DebugFlag = true;
                    break;
                // The intrinsic __debugbreak moves the flag store past the trap in VC7.1.
                case 2:
                    DebugFlag = true;
                    __asm { int 3 }
                    ;
                    break;
                case 3:
                    curFrameEntry = 0;
                    LeaveCriticalSection(DebugLock);
                    exit(1);
                    break;
                case 5: {
                    DebugFlag = true;
                    char pattern[200];
                    wsprintfA(pattern, "%s(%i)", curFrameEntry->fileOrGroup, curFrameEntry->line);
                    AddPatternEntry(1, false, pattern);
                    curFrameEntry->status = 1;
                }
                break;
                case 7: {
                    DebugFlag = true;
                    char pattern[200];
                    wsprintfA(pattern, "%s(%i)", curFrameEntry->fileOrGroup, curFrameEntry->line);
                    AddPatternEntry(1, false, pattern);
                    curFrameEntry->status = 3;
                }
                break;
                }
            }
            else if (curFrameEntry->hits == 20)
            {
                bfmeLogQO((BfmeThingQO *)this, 6, "");
                streamText("Error hit too often - turning check off.\n");
                ((BfmeThingQO *)this)->bfmeFlushQO(1);
                char pattern[200];
                wsprintfA(pattern, "%s(%i)", curFrameEntry->fileOrGroup, curFrameEntry->line);
                AddPatternEntry(2, false, pattern);
                curFrameEntry->status = 1;
            }
        }
        else if (mode == 2)
        {
            if (m_logErrorsToFile)
            {
                HANDLE file = CreateFileA("errors.txt", 0x40000000, 0, 0, 4, 0x80, 0);
                SetFilePointer(file, 0, 0, 2);
                unsigned long written;
                const char *separator =
                    "\r\n---------------------------------------------------------------\r\n\r\n";
                WriteFile(file, separator, strlen(separator), &written, 0);
                WriteFile(file, help, strlen(help), &written, 0);
                CloseHandle(file);
            }
        }
        else
        {
            ((Rva0088A1F0Owner *)this)->broadcast();
            HWND window = 0;
            EnumThreadWindows(GetCurrentThreadId(), (void *)EnumThreadWndProc, (LPARAM)&window);
            if (window)
                ShowWindow(window, 6);
            MessageBoxA(0, help, "Game crash", 0x11010);
            curFrameEntry = 0;
            LeaveCriticalSection(DebugLock);
            ((Rva0088A1F0Owner *)this)->broadcast();
            __try
            {
                RaiseException(0xC0000005, 0, 0, 0);
            }
            __except (d_00889760((void *)GetExceptionCode(), GetExceptionInformation(), (void *)m_fullMemoryDump))
            {
                // Retail has a lone nop here: the handler was not quite empty.
                __asm { nop }
            }
            _exit(1);
        }
    }
    curFrameEntry = 0;
    LeaveCriticalSection(DebugLock);
    InterlockedDecrement(&disableAssertsEtc);
    return false;
}
