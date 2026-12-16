// cl: /DNDEBUG /MD /GX- /O2 /Ob2

// Open-BFME5: StopSpecialPowerModuleData ctor.

class ModuleDataBase_StopSpecialPowerModuleData
{
public:
	ModuleDataBase_StopSpecialPowerModuleData();
// Nothing defines this name; its pin is the five-byte ILT ?j_00015c44@@YAXXZ, a
// matched gen-thunk that pin_consistency routes to the base constructor body the
// retail call encodes, so bind it there.
#pragma comment(linker, "/alternatename:??0ModuleDataBase_StopSpecialPowerModuleData@@QAE@XZ=?j_00015c44@@YAXXZ")
	virtual ~ModuleDataBase_StopSpecialPowerModuleData();
private:
	unsigned char m_base[524];
};

class StopSpecialPowerModuleData : public ModuleDataBase_StopSpecialPowerModuleData
{
public:
	StopSpecialPowerModuleData();
	virtual ~StopSpecialPowerModuleData();
private:
	unsigned int m_zero;
};

// ??0StopSpecialPowerModuleData@@QAE@XZ
StopSpecialPowerModuleData::StopSpecialPowerModuleData()
	: ModuleDataBase_StopSpecialPowerModuleData()
{
	m_zero = 0;
}
