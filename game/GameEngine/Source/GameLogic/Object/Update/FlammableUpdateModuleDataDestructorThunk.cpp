// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: FlammableUpdateModuleData dtor. dual members @+0x18/+0x24.

class FlammableUpdateModuleDataMemberA
{
public:
	~FlammableUpdateModuleDataMemberA();
private:
	unsigned char m_pad[0xc];
};

class FlammableUpdateModuleDataMemberB
{
public:
	~FlammableUpdateModuleDataMemberB();
private:
	unsigned char m_pad[0x4];
};

class FlammableUpdateModuleDataBase
{
public:
	virtual ~FlammableUpdateModuleDataBase() {}
private:
	unsigned char m_pad[0x14];
};

class __declspec(novtable) FlammableUpdateModuleData : public FlammableUpdateModuleDataBase
{
public:
	virtual ~FlammableUpdateModuleData();
private:
	FlammableUpdateModuleDataMemberA m_a;
	FlammableUpdateModuleDataMemberB m_b;
};

// ??1FlammableUpdateModuleData@@UAE@XZ
FlammableUpdateModuleData::~FlammableUpdateModuleData()
{
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:??1FlammableUpdateModuleDataMemberB@@QAE@XZ=??1?$vector@UGen00294280@@V?$allocator@UGen00294280@@@_STL@@@_STL@@QAE@XZ")
#pragma comment(linker, "/alternatename:??1FlammableUpdateModuleDataMemberA@@QAE@XZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
