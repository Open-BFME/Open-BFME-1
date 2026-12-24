// cl: /DNDEBUG /MD /GX

// dispatchEvents itself is C++ in GameSpy/Thread/PersistentStorageDispatchEvents.cpp.
// The address this catch trampoline returns, 0x00A5CAEB. No name is recorded
// for it yet, so the address-derived g_Va00A5CAEB stands in; declaring it keeps
// the return value relocatable in a linked build.
extern char g_Va00A5CAEB[];

extern "C" void *BFMENetworkBackendDispatchCatch()
{
	return g_Va00A5CAEB;
}
