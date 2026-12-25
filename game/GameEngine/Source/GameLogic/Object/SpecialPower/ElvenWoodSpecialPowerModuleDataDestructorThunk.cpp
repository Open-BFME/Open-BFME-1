// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: ElvenWoodSpecialPowerModuleData dtor.

class ElvenWoodSpecialPowerModuleDataMemberA
{
public:
	~ElvenWoodSpecialPowerModuleDataMemberA();
private:
	unsigned char m_pad[0xc];
};

class ElvenWoodSpecialPowerModuleDataMemberB
{
public:
	~ElvenWoodSpecialPowerModuleDataMemberB();
private:
	unsigned char m_pad[4];
};

class ElvenWoodSpecialPowerModuleDataBase
{
public:
	virtual ~ElvenWoodSpecialPowerModuleDataBase();
private:
	unsigned char m_pad[0x20c];
};

class __declspec(novtable) ElvenWoodSpecialPowerModuleData : public ElvenWoodSpecialPowerModuleDataBase
{
public:
	virtual ~ElvenWoodSpecialPowerModuleData();
private:
	ElvenWoodSpecialPowerModuleDataMemberA m_a;
	ElvenWoodSpecialPowerModuleDataMemberB m_b;
};

// ??1ElvenWoodSpecialPowerModuleData@@UAE@XZ
ElvenWoodSpecialPowerModuleData::~ElvenWoodSpecialPowerModuleData()
{
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:??1ElvenWoodSpecialPowerModuleDataBase@@UAE@XZ=??1SpecialPowerModuleData@@UAE@XZ")
#pragma comment(linker, "/alternatename:??1ElvenWoodSpecialPowerModuleDataMemberA@@QAE@XZ=??1?$vector@UGen_t_0025c910_p8cd@@V?$allocator@UGen_t_0025c910_p8cd@@@_STL@@@_STL@@QAE@XZ")
#pragma comment(linker, "/alternatename:??1ElvenWoodSpecialPowerModuleDataMemberB@@QAE@XZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
