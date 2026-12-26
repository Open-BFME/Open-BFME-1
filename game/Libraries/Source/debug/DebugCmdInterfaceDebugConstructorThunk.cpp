// cl: /DNDEBUG /MD /EHa /Oy-
// Open-BFME: empty DebugCmdInterfaceDebug ctor. Same two-vtable EH shape
// as DebugIOOds / DebugIONet: inlines the DebugCmdInterface vtable store,
// then stores the derived vtable, with the EH state around the derived
// store because the base has a virtual destructor.

// y: DebugCmdInterface's scalar deleting destructor (0x00889250) has no frame.
#pragma optimize("y", on)
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug/debug_cmd.h
class DebugCmdInterface
{
protected:
	virtual ~DebugCmdInterface() {}

public:
	DebugCmdInterface() {}
};
#pragma optimize("", on)

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug/internal.h
class DebugCmdInterfaceDebug : public DebugCmdInterface
{
public:
	explicit DebugCmdInterfaceDebug(void);
};

// ??0DebugCmdInterfaceDebug@@QAE@XZ
DebugCmdInterfaceDebug::DebugCmdInterfaceDebug(void)
{
}
