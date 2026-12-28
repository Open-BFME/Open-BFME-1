// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: W3DFloorDraw::friend_newModuleData factory, retail 0x006BFA40,
// converted out of a machine byte dump.
//
// Every module's data factory is this same body -- allocate the module data,
// hand it and the class's field-parse table to INI::initFromINI when there is
// an INI to parse from, return it -- so only the registration block names it,
// by pushing this address beside the AsciiString "W3DFloorDraw".
//
// Retail allocates 0x14 bytes, which is sizeof(W3DFloorDrawModuleData) with its
// vptr, and calls the constructor through 0x0003B0A7.


class ModuleData;

void *__cdecl operator new(unsigned int);
void __cdecl operator delete(void *);

class W3DFloorDrawModuleData
{
public:
	W3DFloorDrawModuleData();
	virtual ~W3DFloorDrawModuleData();

private:
	unsigned char m_pad[0x10];
};

class MultiIniFieldParse;

// Retail's module-data factories reach INI through initFromINIMultiProc
// (0x00852130), which takes the class's buildFieldParse proc; the
// FieldParse-table overload this TU used to name lives at 0x008520A0.
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/INI.h
class INI
{
public:
	void initFromINIMultiProc(void *what,
		void (__cdecl *buildFieldParse)(MultiIniFieldParse &));
};

// Retail pushes the incremental-link thunk at 0x00014BAA, not a body: that
// thunk forwards to the 30-byte static field-parse builder at 0x00751690
// (matched row ?buildFieldParse@Rva00751690@@SAXAAVWideMulti@@@Z), so the
// linked name of the value this factory hands initFromINIMultiProc is the
// address-identified thunk ?j_00014baa@@YAXXZ (matched row in
// game/gen_small/gthunks_022.cpp). No retail body carries a free-function
// W3DFloorDraw field-parse alias, so nothing may be declared under that name here.
extern "C" void __identifier("?buildFieldParse@Rva00751690@@SAXAAVWideMulti@@@Z")() throw(...);	// ILT 0x00414BAA, the matched ?j_00014baa@@YAXXZ row

class W3DFloorDraw
{
public:
	static ModuleData *friend_newModuleData(INI *ini);
};

// ?friend_newModuleData@W3DFloorDraw@@SAPAVModuleData@@PAVINI@@@Z
ModuleData *W3DFloorDraw::friend_newModuleData(INI *ini)
{
	W3DFloorDrawModuleData *data = new W3DFloorDrawModuleData;
	if (ini)
		ini->initFromINIMultiProc(data,
			reinterpret_cast<void (__cdecl *)(MultiIniFieldParse &)>(__identifier("?buildFieldParse@Rva00751690@@SAXAAVWideMulti@@@Z")));
	return (ModuleData *)data;
}
