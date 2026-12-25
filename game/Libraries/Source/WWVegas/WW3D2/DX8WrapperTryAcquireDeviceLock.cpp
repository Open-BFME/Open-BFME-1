// cl: /DNDEBUG /MD /EHsc
// Retail 0x00903120: try-acquire the DX8 device lock with a timeout.

extern "C" unsigned long __stdcall GetCurrentThreadId(void);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void *handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *criticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *criticalSection);

struct BfmeCsVHM
{
	char m_bfmePad[24];
};

extern void *g_bfmeEventVHM;
extern BfmeCsVHM g_bfmeCsVHM;
extern volatile int g_bfmeOwnerVHM;
extern volatile int g_bfmeDepthVHM;

class DX8Wrapper
{
public:
	static unsigned char Try_Acquire_Device_Lock(unsigned long timeout);
};

unsigned char DX8Wrapper::Try_Acquire_Device_Lock(unsigned long timeout)
{
	if (WaitForSingleObject(g_bfmeEventVHM, timeout) == 0x102)
		return 0;
	EnterCriticalSection(&g_bfmeCsVHM);
	g_bfmeOwnerVHM = GetCurrentThreadId();
	g_bfmeDepthVHM = static_cast<unsigned>(g_bfmeDepthVHM) + 1;
	LeaveCriticalSection(&g_bfmeCsVHM);
	return 1;
}
