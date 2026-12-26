// cl: /DNDEBUG /MD /GX- /O2 /Ob2

struct FieldParse;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/INI.h
class INI
{
public:
	void initFromINI(void *object, const FieldParse *fields);
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
extern "C" void * const __identifier("??_7ModuleData@@6B@");

class ModuleData;

// novtable: the constructor stores the ModuleData table itself.
class __declspec(novtable) RvaW3DDebrisDrawModuleDataBase
{
public:
	RvaW3DDebrisDrawModuleDataBase() { *(void * const **)this = &__identifier("??_7ModuleData@@6B@"); }
	virtual void moduleDataAnchor();

private:
	int m_moduleTagNameKey;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/Module/W3DDebrisDraw.h
class W3DDebrisDraw
{
public:
	static ModuleData *friend_newModuleData(INI *ini);
};

ModuleData *W3DDebrisDraw::friend_newModuleData(INI *ini)
{
	ModuleData *data = (ModuleData *)(::new RvaW3DDebrisDrawModuleDataBase);
	if (ini)
		ini->initFromINI(data, 0);
	return data;
}
