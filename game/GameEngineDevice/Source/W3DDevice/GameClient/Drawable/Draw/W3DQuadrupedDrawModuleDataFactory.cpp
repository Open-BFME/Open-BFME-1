// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: W3DQuadrupedDraw::friend_newModuleData factory.

class INI;
class ModuleData;

void *__cdecl operator new(unsigned int);
void __cdecl operator delete(void *);

class W3DQuadrupedDrawModuleData
{
public:
	W3DQuadrupedDrawModuleData();
	virtual ~W3DQuadrupedDrawModuleData();

private:
	unsigned char m_pad[0x168];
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

// The pushed immediate is 0x0041E2A9 = the five-byte ILT thunk at 0x0001E2A9,
// which the ledger defines as ?j_0001e2a9@@YAXXZ and which chains to the
// W3DQuadrupedDraw field-parse builder (0x00759700).  Naming the real method
// would link straight to the builder and change the bytes, so the thunk is
// referenced and the cast keeps the proc type initFromINIMultiProc declares for
// its second argument.
extern "C" void __identifier("?buildFieldParse@Rva00759700@@SAXAAVWideMulti@@@Z")() throw(...);	// ILT 0x0041E2A9, the matched ?j_0001e2a9@@YAXXZ row

class W3DQuadrupedDraw
{
public:
	static ModuleData *friend_newModuleData(INI *ini);
};

// ?friend_newModuleData@W3DQuadrupedDraw@@SAPAVModuleData@@PAVINI@@@Z
ModuleData *W3DQuadrupedDraw::friend_newModuleData(INI *ini)
{
	W3DQuadrupedDrawModuleData *data = new W3DQuadrupedDrawModuleData;
	if (ini)
		ini->initFromINIMultiProc(data, reinterpret_cast<void (__cdecl *)(MultiIniFieldParse &)>(__identifier("?buildFieldParse@Rva00759700@@SAXAAVWideMulti@@@Z")));
	return (ModuleData *)data;
}
