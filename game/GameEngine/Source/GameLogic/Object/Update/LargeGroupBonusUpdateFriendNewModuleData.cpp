// cl: /DNDEBUG /MD /EHsc

// LargeGroupBonusUpdate::friend_newModuleData, retail 0x00118BB0. The module
// data's constructor is out of line, so the allocation needs an EH frame.
class ModuleData;
class MultiIniFieldParse;

// The field-parse builder at 0x00297620. The ledger records its thunk
// 0x00043E32 under this name.
class GrantStealthBehaviorModuleData
{
public:
	static void buildFieldParse(MultiIniFieldParse &parse);
};

void *__cdecl operator new(unsigned int);
void __cdecl operator delete(void *);

class INI
{
public:
	void initFromINIMultiProc(void *what,
		void (__cdecl *buildFieldParse)(MultiIniFieldParse &));
};

class LargeGroupBonusUpdateModuleData
{
public:
	LargeGroupBonusUpdateModuleData();

private:
	unsigned char m_data[0x30];
};

class LargeGroupBonusUpdate
{
public:
	static ModuleData *friend_newModuleData(INI *ini);
};

ModuleData *LargeGroupBonusUpdate::friend_newModuleData(INI *ini)
{
	LargeGroupBonusUpdateModuleData *data = new LargeGroupBonusUpdateModuleData;
	if (ini)
		ini->initFromINIMultiProc(data, &GrantStealthBehaviorModuleData::buildFieldParse);
	return (ModuleData *)data;
}
