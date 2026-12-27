// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /O2 /Ob2 /G6 /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/Libraries/Source/WWVegas/WWLib /Iinputs/reference/shims/sweep
// stlport

#include <vector>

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
	virtual bool rva00067940(int);
	virtual void unidentifiedSlot07();
	virtual void unidentifiedSlot08(int);

private:
	void *m_name;
};

class Xfer;

class Snapshot
{
public:
	Snapshot() {}
	virtual ~Snapshot();
	virtual void LoadPostProcess() = 0;
	virtual const char *GetSnapshotName() = 0;
	virtual void DoXfer(Xfer &xfer) = 0;
};

#include "ascii_string.h"

struct FactionVictoryParameters
{
	AsciiString m_name;
	float m_allyDeathScaleFactor;
	float m_enemyKillScaleFactor;
	float m_mapToCellVictoryRatio;
	float m_victoryThreshold;
	float m_majorUnitValue;
};

class BfmeCell
{
public:
	BfmeCell()
	{
		for (unsigned int i = 0; i < 16; ++i)
		{
			m_second[i] = 0.0f;
			m_first[i] = 0.0f;
		}
		m_secondMask = 0;
		m_firstMask = 0;
	}

private:
	float m_first[16];
	float m_second[16];
	unsigned int m_firstMask;
	unsigned int m_secondMask;
};

class CellGrid;

class VictorySystem : public SubsystemInterface, public Snapshot
{
public:
	VictorySystem();
	virtual ~VictorySystem();
	virtual void _bfme_newMap(void);
	virtual void init();
	virtual void reset();
	virtual void update();
	virtual void LoadPostProcess();
	virtual const char *GetSnapshotName();

protected:
	virtual void DoXfer(Xfer &xfer);

private:
	int m_cellSize;
	unsigned int m_field10;
	float m_firstScale;
	float m_secondScale;
	float m_field1c;
	float m_field20;
	int m_playerParameterIndex[16];
	BfmeCell m_rootCell;
	_STL::vector<FactionVictoryParameters> m_factionVictoryParameters;
	CellGrid *m_cellGrids[2];
	bool m_initialized;
	unsigned int m_activeGrid;
	unsigned int m_currentPlayer;
};

// GameEngine::init passes this slot by reference to initSubsystem<VictorySystem>.
VictorySystem *TheVictorySystem = 0;

VictorySystem::VictorySystem()
	: m_cellSize(0)
	, m_field10(0)
	, m_firstScale(0.0f)
	, m_secondScale(0.0f)
	, m_field1c(0.0f)
	, m_field20(1.0f)
	, m_initialized(false)
	, m_activeGrid(0)
	, m_currentPlayer(2)
{
	int playerZero = 0;
	for (int g = 0; g < 2; ++g)
		m_cellGrids[g] = 0;
	for (int i = 0; i < 16; ++i)
		m_playerParameterIndex[i] = playerZero;
	m_factionVictoryParameters.clear();
}
