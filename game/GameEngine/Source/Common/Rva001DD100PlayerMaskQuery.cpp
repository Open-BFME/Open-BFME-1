// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc

struct BfmePlayer001DD100
{
	unsigned char m_unreconstructed_00[0x24];
	int m_playerIndex;

	int getPlayerIndex( void ) const { return m_playerIndex; }
};

class PlayerList
{
public:
	unsigned short getPlayersWithRelationship( int playerIndex, int flags, bool extra );
};

extern PlayerList *ThePlayerList;
static inline PlayerList *thePlayersView() { return ThePlayerList; }

class PartitionFilterPlayerAffiliation
{
protected:
	virtual unsigned int AllowPlayer() const;

private:
	void *m_next;
	BfmePlayer001DD100 *m_player;
	bool m_match;
	unsigned char m_padding_0d[3];
	int m_affiliation;
};

unsigned int PartitionFilterPlayerAffiliation::AllowPlayer() const
{
	unsigned int result = thePlayersView()->getPlayersWithRelationship(
		m_player->getPlayerIndex(), m_affiliation | 1, 0 );
	if( !m_match )
	{
		result = ~result;
	}
	return result;
}
