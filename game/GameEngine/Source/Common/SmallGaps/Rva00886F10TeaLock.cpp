// ?enter@BfmeLockTEA@@QAEXXZ
// cl: /DNDEBUG /MD /EHsc
// Conditional enter and leave at 0x00886F10 and 0x00886F20.
// BfmeConv911.cpp supplies the 40-byte guard constructor at 0x00886F30.
struct BfmeLockTEA {
	char m_pad[0x18];
	bool m_armed;
	void enter();
	void leave();
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(BfmeLockTEA* lock);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(BfmeLockTEA* lock);
void BfmeLockTEA::enter()
{
	if (m_armed)
		EnterCriticalSection(this);
}
// ?leave@BfmeLockTEA@@QAEXXZ
void BfmeLockTEA::leave()
{
	if (m_armed)
		LeaveCriticalSection(this);
}
