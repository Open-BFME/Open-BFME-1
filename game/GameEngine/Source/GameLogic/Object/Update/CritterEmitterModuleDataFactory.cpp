// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// Keeping the constructor out of this TU preserves retail cleanup if construction throws.
// The registration proves the CritterEmitter role; the derived class and factory spellings remain unknown.
#include <vector>
// Retail create 0x001219D0 pushes ILT 0x00002D10 (-> the 17-byte forwarder
// 0x0028BBA0) as the field-parse builder; nothing defines this spelling.
#pragma comment(linker, "/alternatename:?buildFieldParse@Rva0028BB10ModuleData@@SAXAAVMultiIniFieldParse@@@Z=?j_00002d10@@YAXXZ")

class INI;
class MultiIniFieldParse;
class FXList;
class ObjectCreationList;

extern "C" const void *__identifier("??_7Snapshot@@6B@")[];

class __declspec(novtable) SnapshotView
{
public:
	virtual ~SnapshotView() { *(const void ***)this = __identifier("??_7Snapshot@@6B@"); }
};

class ModuleData : public SnapshotView
{
private:
	unsigned int m_moduleTag;
};

class Rva0028BB10ModuleData : public ModuleData
{
public:
	Rva0028BB10ModuleData();
	virtual ~Rva0028BB10ModuleData();
	static ModuleData *create(INI *ini);
	static void buildFieldParse(MultiIniFieldParse &parse);
private:
	std::vector<const FXList *> m_fx;
	std::vector<const ObjectCreationList *> m_spawnObjects;
	unsigned int m_field20;
};

class INI
{
public:
	void initFromINIMultiProc(void *what,
		void (__cdecl *buildFieldParse)(MultiIniFieldParse &));
};

ModuleData *Rva0028BB10ModuleData::create(INI *ini)
{
	Rva0028BB10ModuleData *data = new Rva0028BB10ModuleData;
	if (ini)
		ini->initFromINIMultiProc(data, &Rva0028BB10ModuleData::buildFieldParse);
	return data;
}
