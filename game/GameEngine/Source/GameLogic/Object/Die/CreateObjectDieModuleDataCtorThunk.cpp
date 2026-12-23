// cl: /DNDEBUG /MD /EHsc
// readable body of ??0CreateObjectDieModuleData@@: game/GameEngine/Source/GameLogic/Object/Die/CreateObjectDie.cpp

// Open-BFME5: CreateObjectDieModuleData constructor lifted from retail.

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Snapshot.h
class Xfer;

extern "C" const void *__identifier("??_7Snapshot@@6B@")[];

class __declspec(novtable) SnapshotView
{
public:
	SnapshotView() {}
	virtual ~SnapshotView() { *(const void ***)this = __identifier("??_7Snapshot@@6B@"); }
	virtual void crc(Xfer *) = 0;
	virtual void xfer(Xfer *) = 0;
	virtual void loadPostProcess() = 0;

private:
	unsigned char m_data[4];
};

class InstantDeathDieMuxData
{
public:
	InstantDeathDieMuxData();

private:
	unsigned char m_data[0x2c];
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/DieModule.h
class DieModuleData : public SnapshotView
{
public:
	DieModuleData() {}
	virtual ~DieModuleData() {}

private:
	InstantDeathDieMuxData m_dieMuxData;
};

class CreateObjectDieOCLName
{
public:
	CreateObjectDieOCLName()
		: m_data(0)
	{
	}

	// Retail destroys this AsciiString-shaped member through the narrow
	// StringBase release body at 0x00887940.
	~CreateObjectDieOCLName() { releaseBuffer(); }
	void releaseBuffer();

private:
	char *m_data;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/CreateObjectDie.h
class CreateObjectDieModuleData : public DieModuleData
{
public:
	CreateObjectDieModuleData();
	virtual ~CreateObjectDieModuleData();

private:
	unsigned int m_transferPreviousHealth;
	CreateObjectDieOCLName m_ocl;
};

// ??0CreateObjectDieModuleData@@QAE@XZ
CreateObjectDieModuleData::CreateObjectDieModuleData()
	: DieModuleData(), m_ocl()
{
	m_transferPreviousHealth = 0;
	m_ocl.releaseBuffer();
}

// MSVC applies novtable to subsequent out-of-line definitions while retaining
// the ordinary declaration used above for constructor vtable emission.
class __declspec(novtable) CreateObjectDieModuleData;

// ??1CreateObjectDieModuleData@@UAE@XZ
CreateObjectDieModuleData::~CreateObjectDieModuleData()
{
}
