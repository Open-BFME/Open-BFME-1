// cl: /DNDEBUG /MD /EHsc
// readable body of ??1SidesInfo@@QAE@XZ: game/GameEngine/Source/GameLogic/Map/SidesList.cpp

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/SidesList.h
class BuildListInfo
{
public:
	virtual ~BuildListInfo();
	void deleteInstance() { if (this) delete this; }
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Dict.h
class Dict
{
	public:
	void clear();
	~Dict() { releaseData(); }

private:
	void releaseData();
	void *m_data;
};

extern "C" void __identifier("?erase@?$vector@UGen_t_00065960_p4cd@@V?$allocator@UGen_t_00065960_p4cd@@@_STL@@@_STL@@QAEPAUGen_t_00065960_p4cd@@PAU3@0@Z")() throw(...);
class SidesInfoSegmentShim
{
public:
	__forceinline void finish(void *a1, void *a2)
	{
		union { void (*symbol)(); void (SidesInfoSegmentShim::*member)(void *, void *); } call;
		call.symbol = &__identifier("?erase@?$vector@UGen_t_00065960_p4cd@@V?$allocator@UGen_t_00065960_p4cd@@@_STL@@@_STL@@QAEPAUGen_t_00065960_p4cd@@PAU3@0@Z");
		(this->*call.member)(a1, a2);
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_00024c17@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
};

class MemberA
{
public:
	~MemberA();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00026ab2@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??1MemberA@@QAE@XZ=??1?$vector@VAsciiString@@V?$allocator@VAsciiString@@@_STL@@@_STL@@QAE@XZ")
	unsigned char m_pad[8];
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Scripts.h
class ScriptList
{
public:
	virtual ~ScriptList();
	void deleteInstance() { if (this) delete this; }
};

class __declspec(novtable) SidesInfo
{
public:
	~SidesInfo();

private:
	BuildListInfo *m_pBuildList;
	Dict m_dict;
	ScriptList *m_scripts;
	MemberA m_segment;
};

// ??1SidesInfo@@QAE@XZ
SidesInfo::~SidesInfo()
{
	SidesInfo *self = this;
	m_pBuildList->deleteInstance();
	m_pBuildList = 0;
	m_dict.clear();
	m_scripts->deleteInstance();
	m_scripts = 0;
	self = (SidesInfo *)((unsigned char *)self + 0xc);
	((SidesInfoSegmentShim *)self)->finish(
		*(void **)((unsigned char *)self + 0),
		*(void **)((unsigned char *)self + 4));
}
