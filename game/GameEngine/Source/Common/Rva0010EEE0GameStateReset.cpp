// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// GameState::reset, retail 0x0010EEE0: slot 4 of the GameState table 0x010893E0,
// and the name the thunk table confirms.

#define _STLP_NO_EXCEPTIONS 1
#include <list>

struct Rva0010EEE0AuxiliaryValue
{
	unsigned first;
	unsigned second;
};

class GameState
{
public:
	virtual void reset();

private:
	void clearAvailableGames();

	char m_pad04[0x44];
	_STL::list<void *> m_snapshotList;
	_STL::list<Rva0010EEE0AuxiliaryValue> m_auxiliaryList;
	void *m_availableGames;
	bool m_isInLoadGame;
};

void GameState::reset()
{
	m_snapshotList.clear();
	m_auxiliaryList.clear();
	clearAvailableGames();
	m_isInLoadGame = false;
}
