// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: ObjectModule::~ObjectModule, retail 0x00113D40 (7 bytes), reached
// through ILT 0x00047C53. The scalar-deleting destructor at 0x00113F20, slot
// zero of the vtable the matched ObjectModule constructor installs, calls that
// ILT, and so do the destructors and constructor unwinds of the object modules
// built on this class. ilt_oracle.py places this exact protected spelling at
// the ILT. Every store but the last is dead, so only the innermost base's table
// (0x01073744) is written; its name is the one the address record holds.

class BfmeSnapshotBase
{
public:
	~BfmeSnapshotBase() {}

protected:
	virtual void crc() = 0;
	virtual void xfer() = 0;
	virtual void loadPostProcess() = 0;
};

class Module : public BfmeSnapshotBase
{
protected:
	virtual ~Module() {}
};

class ObjectModule : public Module
{
protected:
	virtual ~ObjectModule();
};

// ??1ObjectModule@@MAE@XZ
ObjectModule::~ObjectModule()
{
}
