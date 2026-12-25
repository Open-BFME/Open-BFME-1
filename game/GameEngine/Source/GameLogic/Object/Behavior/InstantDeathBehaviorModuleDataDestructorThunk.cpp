// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// Open-BFME5: clean C++ lift of the retail module-data destructor.

#include <vector>

class FXList;
class ObjectCreationList;
class WeaponTemplate;

class InstantDeathBehaviorModuleDataAllocator
{
public:
	~InstantDeathBehaviorModuleDataAllocator();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Snapshot.h
class Xfer;

class Snapshot
{
public:
	virtual ~Snapshot() {}
	virtual void crc(Xfer *) = 0;
	virtual void xfer(Xfer *) = 0;
	virtual void loadPostProcess() = 0;

private:
	unsigned char m_data[4];
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/DieModule.h
// Not the class whose destructor is the 0x00101EB0 body: retail inlines this one.
class DieModuleData_LocalView : public Snapshot
{
public:
	virtual ~DieModuleData_LocalView() {}

private:
	unsigned char m_data[0x2c];
};

class __declspec(novtable) InstantDeathBehaviorModuleData : public DieModuleData_LocalView
{
public:
	virtual ~InstantDeathBehaviorModuleData();

private:
	std::vector<const FXList *> m_fx;
	std::vector<const ObjectCreationList *> m_ocls;
	std::vector<const WeaponTemplate *> m_weapons;
	InstantDeathBehaviorModuleDataAllocator m_allocator;
};

// ??1InstantDeathBehaviorModuleData@@UAE@XZ
InstantDeathBehaviorModuleData::~InstantDeathBehaviorModuleData()
{
}
