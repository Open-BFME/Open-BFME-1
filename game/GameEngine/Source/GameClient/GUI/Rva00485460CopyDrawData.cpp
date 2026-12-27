// The retail helper at 0x00485460 copies the three draw-data states from an
// optional source window, falling back to the three supplied state arrays.
// Its callers are the slider/listbox/combobox setup paths in createGadget.

struct WinDrawData
{
	const void *image;
	unsigned int color;
	unsigned int borderColor;
};

enum { MAX_DRAW_DATA = 9 };

class WinInstanceData
{
public:
	char pad[0x18];
	WinDrawData m_enabledDrawData[MAX_DRAW_DATA];
	WinDrawData m_disabledDrawData[MAX_DRAW_DATA];
	WinDrawData m_hiliteDrawData[MAX_DRAW_DATA];
};

extern "C" void __identifier("?winGetInstanceData@GameWindow@@QAEPAVWinInstanceData@@XZ")() throw(...);

class GameWindow
{
};

#pragma intrinsic(memcpy)
extern "C" void * __cdecl memcpy(void *destination, const void *source,
	unsigned int count);

// ?Rva00485460CopyDrawData@@YAXPAVGameWindow@@0PAVWinDrawData@@111@Z
void Rva00485460CopyDrawData(GameWindow *destination, GameWindow *source,
	WinDrawData *enabledData, WinDrawData *disabledData,
	WinDrawData *hiliteData)
{
	WinInstanceData *destinationData;
	WinInstanceData *sourceData;
	typedef WinInstanceData * (GameWindow::*Fn)(void);
	union { void (*thunk)(); Fn call; } u = { __identifier("?winGetInstanceData@GameWindow@@QAEPAVWinInstanceData@@XZ") };

	if (destination == 0)
		return;

	destinationData = (destination->*u.call)();
	if (source != 0)
		sourceData = (source->*u.call)();
	else
		sourceData = 0;

	memcpy(destinationData->m_enabledDrawData,
		sourceData ? sourceData->m_enabledDrawData : enabledData,
		sizeof(WinDrawData) * MAX_DRAW_DATA);
	memcpy(destinationData->m_disabledDrawData,
		sourceData ? sourceData->m_disabledDrawData : disabledData,
		sizeof(WinDrawData) * MAX_DRAW_DATA);
	memcpy(destinationData->m_hiliteDrawData,
		sourceData ? sourceData->m_hiliteDrawData : hiliteData,
		sizeof(WinDrawData) * MAX_DRAW_DATA);
}
