#pragma once

// BuffLogic (0x001B0D20) and the W3DBuffLogic built on it (0x006BC530), as their
// tables 0x0109C89C, 0x0109C8B0, 0x0111CF68 and 0x0111CF3C lay them out. The
// classes keep the names dir32_addresses.csv records for those tables:
// GODupBase is BuffLogic, Gen_006BC530 is W3DBuffLogic and BfmeSnapshotBase is
// Snapshot. See identity_evidence/001b0d20-buff-logic.md.

class Xfer;

class BfmeSnapshotBase
{
public:
	BfmeSnapshotBase() {}
	virtual ~BfmeSnapshotBase() {}

protected:
	virtual void LoadPostProcess() = 0;
	virtual const char *GetSnapshotName() = 0;
	virtual void DoXfer( Xfer &xfer ) = 0;
};

class SubsystemInterface
{
public:
	SubsystemInterface();
	virtual ~SubsystemInterface();
	virtual void init() = 0;
	virtual bool loadIniFilesFromLegend();
	virtual void postProcessLoad();
	virtual void reset() = 0;
	virtual void update() = 0;
	virtual bool rva00067940( int );
	virtual void unidentifiedSlot07();
	virtual void unidentifiedSlot08( int );

private:
	void *m_name;
};

class GODupBase : public BfmeSnapshotBase, public SubsystemInterface
{
public:
	GODupBase();
	virtual ~GODupBase();

	virtual void init();
	virtual void reset();
	virtual void update();

protected:
	virtual void LoadPostProcess();
	virtual const char *GetSnapshotName();
	virtual void DoXfer( Xfer &xfer );
};

class Gen_006BC530 : public GODupBase
{
public:
	Gen_006BC530();
	virtual ~Gen_006BC530();

	virtual void init();
	virtual void reset();
	virtual void update();

protected:
	virtual void LoadPostProcess();
	virtual const char *GetSnapshotName();
	virtual void DoXfer( Xfer &xfer );
};

// The transfer interface as far as the two DoXfer bodies use it.
struct XferVersionPair
{
	bool m_first;
	bool m_second;
};

class Xfer
{
public:
	virtual void slot00() = 0;
	virtual void slot04() = 0;
	virtual void slot08() = 0;
	virtual void slot0C() = 0;
	virtual unsigned char slot10() = 0;
	virtual void slot14() = 0;
	virtual void slot18() = 0;
	virtual void slot1C() = 0;
	virtual void slot20() = 0;
	virtual void slot24() = 0;
	virtual void slot28( const XferVersionPair &version ) = 0;
};
