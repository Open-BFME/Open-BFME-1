// LivingWorldManager::DoXfer, retail 0x00616E80: slot 3 of the manager's Snapshot
// table 0x01116BE8, so `this` arrives as LivingWorldManager+8.

struct BfmeMarkXB
{
	unsigned char m_bfmeOneXB;
	unsigned char m_bfmeTwoXB;
};

class BfmeItemXB
{
public:
	virtual void bfmeV0XB();
	virtual void bfmeV1XB();
	virtual void bfmeV2XB();
	virtual void bfmeV3XB();
	virtual void bfmeV4XB();
	virtual void bfmeV5XB();
	virtual void bfmeV6XB();
	virtual void bfmeV7XB();
	virtual void bfmeV8XB();
	virtual void bfmeV9XB();
	virtual void bfmeMarkedXB(BfmeMarkXB *mark);
};

class BfmeBaseXB
{
public:
	void bfmeAddXB(BfmeItemXB *item);
	void bfmeLinkXB(BfmeItemXB *item);
};

class Xfer;

class SubsystemInterface
{
public:
	virtual ~SubsystemInterface();

private:
	void *m_name;
};

class Snapshot
{
public:
	virtual ~Snapshot();
	virtual void LoadPostProcess() = 0;
	virtual const char *GetSnapshotName() = 0;
	virtual void DoXfer(Xfer &xfer) = 0;
};

class LivingWorldManager : public SubsystemInterface, public Snapshot
{
public:
	virtual void DoXfer(Xfer &xfer);

private:
	unsigned char m_bfmeHeadXB[0x28C - 0xC];
	Snapshot *m_bfmeSinkXB;
};

void LivingWorldManager::DoXfer(Xfer &xfer)
{
	BfmeItemXB *item = (BfmeItemXB *)&xfer;
	BfmeMarkXB mark;
	unsigned char set = 1;

	mark.m_bfmeOneXB = set;
	mark.m_bfmeTwoXB = set;
	item->bfmeMarkedXB(&mark);

	BfmeBaseXB *base = (BfmeBaseXB *)this;
	base->bfmeAddXB(item);
	base->bfmeLinkXB(item);

	if (m_bfmeSinkXB)
		m_bfmeSinkXB->DoXfer(xfer);
}
