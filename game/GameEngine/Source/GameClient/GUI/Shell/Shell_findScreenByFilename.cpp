// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/asciistring8outofline /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main
// stlport
// readable body of ?findScreenByFilename@Shell@@QAEPAVWindowLayout@@VAsciiString@@@Z: game/GameEngine/Source/GameClient/GUI/Shell/Shell.cpp

#include "../../../../Include/Common/ScalarTypes.h"


#define NULL 0

struct BfmeAsciiStringData
{
	UnsignedShort m_refCount;
	UnsignedShort m_numCharsAllocated;
	UnsignedShort m_len;
	UnsignedShort m_pad;
};

template <typename T>
class StringBase
{
public:
	// Both of these are retail's on the base: ?isEmpty@AsciiString@@QBE_NXZ and
	// ?compareNoCase@AsciiString@@QBEHABV1@@Z are only pins (0x0000C752 and
	// 0x00027471), ILT jmps to the matched 22 B and 91 B bodies
	// ?isEmpty@?$StringBase@D@@QBE_NXZ (0x0005E4C0) and
	// ?compareNoCase@?$StringBase@D@@QBEHABV1@@Z (0x00090570) in
	// string/StringBase.cpp. Declaring them on AsciiString made this TU's kept
	// definitions names retail does not have.
	Bool isEmpty(void) const
	{
		return m_data == 0 || m_data->m_len == 0;
	}

	Int compareNoCase(const StringBase<T> &that) const throw();

private:
	BfmeAsciiStringData *m_data;
private:
	void releaseBuffer(void);
	friend class AsciiString;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h
class AsciiString : public StringBase<char>
{
public:
	AsciiString(const AsciiString &that);
	~AsciiString() { releaseBuffer(); }
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/WindowLayout.h
class WindowLayout
{
public:
	AsciiString getFilename(void) const;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/Shell.h
class Shell
{
public:
	enum { MAX_SHELL_STACK = 16 };
	WindowLayout *findScreenByFilename(AsciiString filename);

protected:
	char m_bfmeBase[8];
	WindowLayout *m_screenStack[16];
};

// ?findScreenByFilename@Shell@@QAEPAVWindowLayout@@VAsciiString@@@Z
WindowLayout *Shell::findScreenByFilename(AsciiString filename)
{
	if (filename.isEmpty())
		return NULL;

	WindowLayout *screen;
	Int i;
	for (i = 0; i < MAX_SHELL_STACK; i++)
	{
		screen = m_screenStack[i];
		if (screen && filename.compareNoCase(screen->getFilename()) == 0)
			return screen;
	}

	return NULL;
}
