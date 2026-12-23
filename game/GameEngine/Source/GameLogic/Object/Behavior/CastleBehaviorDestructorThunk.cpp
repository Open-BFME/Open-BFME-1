// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// stlport

#include <map>
#include <set>
#include <vector>

class Gen_dtor_00113f20
{
public:
	virtual ~Gen_dtor_00113f20();

private:
	const void *m_moduleData;
};

class ObjectModule : public Gen_dtor_00113f20
{
private:
	void *m_object;
};

class BehaviorModuleInterface
{
public:
	virtual void behaviorModuleInterfaceAnchor() = 0;
};

class UpdateModuleInterface
{
public:
	virtual void updateModuleInterfaceAnchor() = 0;
};

extern "C" const void *__identifier("??_7BehaviorModule@@6BObjectModule@@@")[];
extern "C" const void *__identifier("??_7BehaviorModule@@6BBehaviorModuleInterface@@@")[];

class __declspec(novtable) BehaviorModuleView : public ObjectModule, public BehaviorModuleInterface
{
public:
	virtual ~BehaviorModuleView()
	{
		*(const void ***)this = __identifier("??_7BehaviorModule@@6BObjectModule@@@");
		*(const void ***)((unsigned char *)this + sizeof(ObjectModule)) = __identifier("??_7BehaviorModule@@6BBehaviorModuleInterface@@@");
	}
};

class UpdateModule : public BehaviorModuleView, public UpdateModuleInterface
{
public:
	virtual ~UpdateModule() {}

private:
	unsigned int m_nextCallFrameAndPhase;
	int m_indexInLogic;
	int m_updateState;
};

class FoundationAIUpdateIface3
{
public:
	virtual void interface3Anchor() = 0;
};

class Gen_dtor_000b33c0
{
public:
	virtual ~Gen_dtor_000b33c0();

private:
	unsigned char m_data[0x6c];
};

class FoundationAIUpdate : public UpdateModule, public FoundationAIUpdateIface3
{
protected:
	virtual ~FoundationAIUpdate();

private:
	Gen_dtor_000b33c0 m_member;
	void *m_pendingFoundation;
	bool m_pendingFlag;
};

struct Gen_t_000ef440_k4
{
	int a[1];
	Gen_t_000ef440_k4();
	Gen_t_000ef440_k4(const Gen_t_000ef440_k4&);
	// Retail emits no out-of-line ??1Gen_t_000ef440_k4 (the 0x000EF440 body is the
	// enclosing _Rb_tree dtor), so the element dtor is trivial and inline.
	~Gen_t_000ef440_k4() {}
	Gen_t_000ef440_k4& operator=(const Gen_t_000ef440_k4&);
};

bool operator==(const Gen_t_000ef440_k4&, const Gen_t_000ef440_k4&);
bool operator<(const Gen_t_000ef440_k4&, const Gen_t_000ef440_k4&);

class Gen_00371120
{
public:
	void bfmeClear();
};

class CastleOwnedObject;

class BFMERetailAsciiString
{
public:
	~BFMERetailAsciiString() { releaseBuffer(); }

private:
	void releaseBuffer();
	void *m_data;
	int m_length;
};

class CastleBehavior : public FoundationAIUpdate
{
public:
	virtual ~CastleBehavior();

private:
	int m_at9c;
	int m_ata0;
	unsigned char m_ata4;
	unsigned char m_ata5;
	int m_ata8;
	unsigned char m_atac;
	int m_atb0;
	int m_atb4;
	_STL::vector<CastleOwnedObject *> m_vectorB8;
	_STL::vector<CastleOwnedObject *> m_vectorC4;
	_STL::vector<CastleOwnedObject *> m_vectorD0;
	_STL::vector<CastleOwnedObject *> m_vectorDC;
	_STL::vector<CastleOwnedObject *> m_vectorE8;
	_STL::set<Gen_t_000ef440_k4> m_setF4;
	BFMERetailAsciiString m_string100;
	// Its destructor is retail 0x000A3C70, the map<Int, UnsignedInt> tree
	// destructor (identity_evidence/000a3c70-000ab1c0-...).
	_STL::map<int, unsigned int> m_map108;
};

// ??1CastleBehavior@@UAE@XZ
CastleBehavior::~CastleBehavior()
{
	reinterpret_cast<Gen_00371120 *>(this)->bfmeClear();
}
