// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: RousingSpeechUpdateModuleData dtor.

class RousingSpeechUpdateModuleDataMemberA
{
public:
	~RousingSpeechUpdateModuleDataMemberA();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00026ab2@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??1RousingSpeechUpdateModuleDataMemberA@@QAE@XZ=??1?$vector@VAsciiString@@V?$allocator@VAsciiString@@@_STL@@@_STL@@QAE@XZ")
private:
	unsigned char m_pad[0x10];
};

class RousingSpeechUpdateModuleDataMemberB
{
public:
	~RousingSpeechUpdateModuleDataMemberB();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001a401@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??1RousingSpeechUpdateModuleDataMemberB@@QAE@XZ=?j_0001a401@@YAXXZ")
private:
	unsigned char m_pad[4];
};

class RousingSpeechUpdateModuleDataBase
{
public:
	virtual ~RousingSpeechUpdateModuleDataBase();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001980d@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??1RousingSpeechUpdateModuleDataBase@@UAE@XZ=?j_0001980d@@YAXXZ")
private:
	unsigned char m_pad[0x26c];
};

class __declspec(novtable) RousingSpeechUpdateModuleData : public RousingSpeechUpdateModuleDataBase
{
public:
	virtual ~RousingSpeechUpdateModuleData();
private:
	RousingSpeechUpdateModuleDataMemberA m_a;
	RousingSpeechUpdateModuleDataMemberB m_b;
};

// ??1RousingSpeechUpdateModuleData@@UAE@XZ
RousingSpeechUpdateModuleData::~RousingSpeechUpdateModuleData()
{
}
