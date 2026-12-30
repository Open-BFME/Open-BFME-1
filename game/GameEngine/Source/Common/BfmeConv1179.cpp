// Open-BFME5 conversions.

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *p);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *p);
extern "C" __declspec(dllimport) void __stdcall ReleaseMutex(void *h);
// Not dllimport: retail calls the import's jump stub at 0x009DB580.
extern "C" unsigned long __stdcall GetCurrentThreadId(void);

extern "C" volatile int __identifier("?g_bfmeOwnerVHM@@3HC");
#define g_bfmeOwner1179 __identifier("?g_bfmeOwnerVHM@@3HC")
extern "C" volatile int __identifier("?g_bfmeDepthVHM@@3HC");
#define g_bfmeCount1179 __identifier("?g_bfmeDepthVHM@@3HC")
extern "C" char __identifier("?g_bfmeCsVHM@@3UBfmeCsVHM@@A")[];
#define g_bfmeCs1179 __identifier("?g_bfmeCsVHM@@3UBfmeCsVHM@@A")
extern "C" void *volatile __identifier("?g_bfmeEventVHM@@3PAXA");
#define g_bfmeEv1179 __identifier("?g_bfmeEventVHM@@3PAXA")

char bfmeUnlock1179(void)
{
	char r;

	if (GetCurrentThreadId() == g_bfmeOwner1179)
		(void)g_bfmeCount1179;

	EnterCriticalSection(g_bfmeCs1179);
	g_bfmeCount1179 = g_bfmeCount1179 - 1;
	r = (char)(g_bfmeCount1179 == 0);

	if (r)
		g_bfmeOwner1179 = 0;

	LeaveCriticalSection(g_bfmeCs1179);
	ReleaseMutex(g_bfmeEv1179);

	return r;
}

// Retail 0x00905B70: int3 before entry; ret at 0x00905C2A, then int3.
// No caller proves the semantic name. The debug strings witness the operation.
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
extern "C" __declspec(dllimport) int __cdecl sprintf(char *, const char *, ...);
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char *);
// The device-lock record DX8Wrapper::rva00903170 fills in; defined there.
extern unsigned long g_013405E0;
extern unsigned long g_Va013405D4;
int g_Va012D6DC4 = 41;
int g_Va013405E4 = 0;
extern int g_Va013405DC;
extern const char *g_Va013405D8;

char Rva00905B70(const char *file, int line)
{
    char buffer[260];
    char result = bfmeUnlock1179();
    if (result && g_013405E0 == GetCurrentThreadId()) {
        g_Va013405E4 = timeGetTime() - g_Va013405D4;
        if (g_Va013405E4 > g_Va012D6DC4) {
            sprintf(buffer, "%s(%d): DX Aquired.  Thread(%08x) \n",
                g_Va013405D8, g_Va013405DC, g_013405E0);
            OutputDebugStringA(buffer);
            sprintf(buffer, "%s(%d): DX Released. Thread(%08X) Time (%d). \n",
                file, line, GetCurrentThreadId(), g_Va013405E4);
            OutputDebugStringA(buffer);
        }
    }
    return result;
}
