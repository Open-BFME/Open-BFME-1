// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: W3DHordeModelDraw::friend_newModuleData factory, retail 0x006BFC60,
// converted out of a machine byte dump.
//
// Every module's data factory is this same body -- allocate the module data,
// hand it and the class's field-parse table to INI::initFromINI when there is
// an INI to parse from, return it -- so only the registration block names it,
// by pushing this address beside the AsciiString "W3DHordeModelDraw".
//
// Retail allocates 0x198 bytes, which is sizeof(W3DHordeModelDrawModuleData) with its
// vptr, and calls the constructor through 0x00037187.


class ModuleData;

void *__cdecl operator new(unsigned int);
void __cdecl operator delete(void *);

class W3DHordeModelDrawModuleData
{
public:
	W3DHordeModelDrawModuleData();
	virtual ~W3DHordeModelDrawModuleData();

private:
	unsigned char m_pad[0x194];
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

// Retail pushes 0x00427179 here: the ILT thunk at RVA 0x00027179
// (game/gen_small/gthunks_043.cpp, ?j_00027179@@YAXXZ) that reaches the real
// builder at 0x00753A80, so the address taken is the thunk's, not the body's.
extern "C" void __identifier("?buildFieldParse@Rva00753A80@@SAXAAVWideMulti@@@Z")() throw(...);	// ILT 0x00427179, the matched ?j_00027179@@YAXXZ row

class W3DHordeModelDraw
{
public:
	static ModuleData *friend_newModuleData(INI *ini);
};

// ?friend_newModuleData@W3DHordeModelDraw@@SAPAVModuleData@@PAVINI@@@Z
ModuleData *W3DHordeModelDraw::friend_newModuleData(INI *ini)
{
	W3DHordeModelDrawModuleData *data = new W3DHordeModelDrawModuleData;
	if (ini)
		ini->initFromINIMultiProc(data, reinterpret_cast<void (__cdecl *)(MultiIniFieldParse &)>(__identifier("?buildFieldParse@Rva00753A80@@SAXAAVWideMulti@@@Z")));
	return (ModuleData *)data;
}
