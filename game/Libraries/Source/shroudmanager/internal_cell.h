#pragma once

#include "internal_coi.h"
#include "../xfer/xfer.h"

// A version pair written before a block of saved data.
struct XferVersionPair
{
	XferVersionPair( unsigned char version, unsigned char currentVersion )
	{
		m_version.data[0] = version;
		m_version.data[1] = currentVersion;
	}

	operator Xfer::Version &() { return m_version; }

	Xfer::Version m_version;
};

class Xfer;
class ShroudManagerImpl;

class ShroudManagerCell
{
public:
	unsigned int GetValue( int playerIndex, int valueIndex ) const { return m_player[playerIndex].m_value[valueIndex]; }
	int GetShroudStatusForPlayer( int playerIndex ) const
	{
		unsigned short lookers = m_player[playerIndex].m_numLooker;
		if( lookers == 0xffff )
			return 2;
		return lookers == 0;
	}

	unsigned int SumValue( int valueIndex, unsigned int mask ) const
	{
		unsigned int sum = 0;
		for( int player = 0; mask; mask >>= 1, ++player )
			if( mask & 1 )
				sum += GetValue( player, valueIndex );
		return sum;
	}

	// False when this mark was set already.
	bool Rva008F7BA0SetMark( int mark )
	{
		if( mark != m_mark )
		{
			m_mark = mark;
			return true;
		}
		return false;
	}

	void CopyPlayers( const ShroudManagerCell &other )
	{
		for( int i = 0; i < ShroudManager::MAX_PLAYER; ++i )
			m_player[i] = other.m_player[i];
	}

	void ChangeValue( int playerIndex, int valueIndex, int delta );
	void Rva008FC290DoXfer( Xfer &xfer );
	void InvalidateShroudedStatusForAllCOIs( int playerIndex );
	void AddLooker( ShroudManagerImpl *manager, int playerIndex );
	void RemoveLooker( ShroudManagerImpl *manager, int playerIndex );
	void ShroudIfFogged( ShroudManagerImpl *manager, int playerIndex );

private:
	friend class ShroudManagerImpl008FBA40Element;
	friend class ShroudManagerCOI;
	friend class ShroudManagerImpl;

	struct Player
	{
		unsigned short m_numLooker;		// 0xffff: shrouded; 0: fogged
		unsigned short m_value[ShroudManager::MAX_VALUES];
	};

	ShroudManagerCOI *m_firstCOI;			// +0x00
	Player m_player[ShroudManager::MAX_PLAYER];	// +0x04
	int m_mark;					// +0x64: the last rectangle fill that touched it
};

// What ShroudManagerImpl allocates. As with Element, retail hands the constructor and the
// destructor to the array helpers, and their addresses are recorded under this class name.
class ShroudManagerImpl008FBA40Element : public ShroudManagerCell
{
public:
	ShroudManagerImpl008FBA40Element()
	{
		m_firstCOI = 0;
		m_mark = 0;
		for( int i = 0; i < ShroudManager::MAX_PLAYER; ++i )
		{
			m_player[i].m_numLooker = 0xffff;
			for( int j = 0; j < ShroudManager::MAX_VALUES; ++j )
				m_player[i].m_value[j] = 0;
		}
	}
	~ShroudManagerImpl008FBA40Element() {}
};
