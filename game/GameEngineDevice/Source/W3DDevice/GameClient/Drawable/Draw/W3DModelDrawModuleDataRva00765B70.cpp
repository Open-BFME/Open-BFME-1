// ?rva00765B70@W3DModelDrawModuleData@@QBEPBURva00765B70State@@ABV?$BitFlags@$0HF@@@@Z
// cl: /DNDEBUG /MD /EHsc
//
// First condition-state lookup of BFME's W3DModelDrawModuleData, retail 0x00765B70 (473 bytes).
// Owner: the matched getPristineBonePositionsForConditionState (0x00775760) calls it through ILT
// 0x00005024 as a one-argument const method that returns a state. Its callers spell it
// findBestInfo; the ILT order contradicts that decoration, so the row is ?dup_00765b70@@YAXXZ and
// binds this member as its object symbol.
// The body walks the state vector at +0x18/+0x1C (0x128-byte records, mask at +0) and returns the
// first record whose non-empty mask is covered by the argument. An empty mask answers an empty
// argument at once. Otherwise the default index at +0x4C decides, then the last record with an
// empty mask. The mask is ten dwords wide; the template argument 117 only keeps the mangled name
// the caller files already use for the argument type.
template <int N> class BitFlags
{
public:
	bool any() const
	{
		for( unsigned int i = 0; i < 10; ++i )
			if( m_word[ i ] != 0 )
				return true;
		return false;
	}
	BitFlags &operator&=( const BitFlags &other )
	{
		for( unsigned int i = 0; i < 10; ++i )
			m_word[ i ] &= other.m_word[ i ];
		return *this;
	}
	bool operator==( const BitFlags &other ) const
	{
		for( unsigned int i = 0; i < 10; ++i )
			if( m_word[ i ] != other.m_word[ i ] )
				return false;
		return true;
	}

	unsigned int m_word[ 10 ];
};

typedef BitFlags<117> ModelConditionFlags;

struct Rva00765B70State
{
	ModelConditionFlags m_conditions;
	unsigned char m_unmodelled_28[ 0x128 - 0x28 ];
};

class W3DModelDrawModuleData
{
public:
	const Rva00765B70State *rva00765B70( const ModelConditionFlags &flags ) const;

private:
	unsigned char m_unmodelled_00[ 0x18 ];
	Rva00765B70State *m_begin;
	Rva00765B70State *m_end;
	unsigned char m_unmodelled_20[ 0x4C - 0x20 ];
	int m_default;
};

const Rva00765B70State *W3DModelDrawModuleData::rva00765B70( const ModelConditionFlags &flags ) const
{
	ModelConditionFlags wanted = flags;
	const Rva00765B70State *fallback = 0;

	if( !flags.any() && m_default >= 0 )
		return &m_begin[ m_default ];

	for( const Rva00765B70State *it = m_begin, *end = m_end; it != end; ++it )
	{
		ModelConditionFlags common = it->m_conditions;
		if( !flags.any() )
		{
			if( !common.any() )
				return it;
		}
		else if( !common.any() )
		{
			fallback = it;
			continue;
		}
		common &= wanted;
		if( common == it->m_conditions )
			return it;
	}

	if( m_default >= 0 )
		return &m_begin[ m_default ];
	return fallback;
}
