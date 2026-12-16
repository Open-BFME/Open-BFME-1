// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib

#include "ascii_string.h"

class RecorderClass
{
public:
	static AsciiString getReplayDir();
};

extern "C" __declspec(dllimport) int __stdcall DeleteFileA(const char *fileName);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError(void);

class GameState
{
public:
	AsciiString getFilePathInSaveDirectory(const AsciiString &leaf) const;
};

extern GameState *TheGameState;

struct Rva56E070SelectedItem
{
	AsciiString filename;
};

class BfmeThingME
{
public:
	int bfmeTestME();
};

class Rva005121A0Service
{
public:
	void dispatch( void *first, void *second, bool selected, int state );
	// Nothing defines this name; its pin is the five-byte ILT ?j_000267f1@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?dispatch@Rva005121A0Service@@QAEXPAX0_NH@Z=?j_000267f1@@YAXXZ")
};

extern GameState *TheGameState;
extern unsigned long g_012F4B48;

class Rva56E070StateOwner : public BfmeThingME
{
public:
	char m_pad0[0x258];
	int m_state;
	int m_direction;
	char m_pad260[4];
	void *m_arg264;
	void *m_arg268;
	void *m_context26c;
	int m_mode270;
	int m_value274;
	bool m_flag278;
	char m_pad279[3];
	int m_auxiliaryState;

	void prepareFinish();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00006b3b@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?prepareFinish@Rva56E070StateOwner@@QAEXXZ=?j_00006b3b@@YAXXZ")
	void finishCurrent();
	void finishTail();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0004895f@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?finishTail@Rva56E070StateOwner@@QAEXXZ=?j_0004895f@@YAXXZ")
	void finishState14();
	void finishState15();
	void deleteSelectedFile();
	void beginState(int unused);
	void dispatchLateState(int unused);
};

void Rva56E070StateOwner::finishCurrent()
{
	if (m_auxiliaryState == 4) {
		prepareFinish();
		finishTail();
		return;
	}
	((Rva005121A0Service *)TheGameState)->dispatch(
		m_arg264, m_arg268, m_mode270 == 3, m_auxiliaryState );
	finishTail();
}

void Rva56E070StateOwner::beginState(int unused)
{
	if (m_state != 0)
		return;
	m_direction = bfmeTestME();
	if (m_flag278) {
		m_state = 10;
		return;
	}
	if (m_auxiliaryState == 4) {
		finishState14();
		return;
	}
	m_state = 3;
}

void Rva56E070StateOwner::dispatchLateState(int unused)
{
	if (m_state == 14) {
		if (m_auxiliaryState == 4) {
			finishState14();
			return;
		}
		m_state = 3;
		return;
	}
	if (m_state == 15) {
		finishState15();
		return;
	}
	if (m_state == 16) {
		deleteSelectedFile();
		return;
	}
	if (m_state == 17) {
		m_state = m_direction != 0 ? 3 : 1;
	}
}

void Rva56E070StateOwner::deleteSelectedFile()
{
	if (m_arg264 != 0)
	{
		Rva56E070SelectedItem *selected =
			(Rva56E070SelectedItem *)(unsigned int)bfmeTestME();
		if (selected != 0 && *(void **)&selected->filename != 0 &&
			*(unsigned short *)((char *)*(void **)&selected->filename + 4) != 0)
		{
			AsciiString path;
			if (m_auxiliaryState == 4)
				path = RecorderClass::getReplayDir() + selected->filename;
			else
				path = TheGameState->getFilePathInSaveDirectory(selected->filename);

			void *pathData = *(void **)&path;
			const char *pathText = pathData != 0
				? (const char *)pathData + 8 : "";
			DeleteFileA(pathText);
			g_012F4B48 = GetLastError();
		}
		m_state = 2;
	}
}

extern "C" unsigned long __identifier("?g_012F4B48@@3KA") = 0;
