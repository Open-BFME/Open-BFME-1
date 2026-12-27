// cl: /DNDEBUG /MD /EHsc
// Complete destructor (0x001DFF40) and its emitted scalar-deleting wrapper
// (0x001E02F0). The constructor-installed vtable 0x0109FD8C identifies both.

class SubsystemInterface
{
public:
	virtual ~SubsystemInterface();
	virtual void init() = 0;
	virtual bool loadIniFilesFromLegend();
	virtual void postProcessLoad();
	virtual void reset() = 0;
	virtual void update() = 0;
	virtual bool rva00067940(int);
	virtual void unidentifiedSlot07();
	virtual void unidentifiedSlot08(int);

private:
	unsigned int m_name;
};

class Xfer;

class Snapshot
{
public:
	virtual ~Snapshot() {}
	virtual void LoadPostProcess() = 0;
	virtual const char *GetSnapshotName() = 0;
	virtual void DoXfer(Xfer &xfer) = 0;
};

class VictoryParameterVector
{
public:
	~VictoryParameterVector();
};

class VictorySystem : public SubsystemInterface, public Snapshot
{
public:
	virtual ~VictorySystem();
	virtual void init();
	virtual void reset();
	virtual void update();
	virtual void _bfme_newMap(void);
	virtual void LoadPostProcess();
	virtual const char *GetSnapshotName();

protected:
	virtual void DoXfer(Xfer &xfer);

private:
	char m_fields[0xe0];
	VictoryParameterVector m_parameters;
};

VictorySystem::~VictorySystem()
{
}

void VictorySystem::LoadPostProcess()
{
}

const char *VictorySystem::GetSnapshotName()
{
	return "VictorySystem";
}
