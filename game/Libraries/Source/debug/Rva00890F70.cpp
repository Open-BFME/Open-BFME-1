// Retail 0x00890F70 (9 bytes): slot 2 of the DebugIOCon table; tests the byte
// member at +0x04. The name stays address-derived.

class Rva00890F70
{
public:
	bool has() const;
	char m_lead[ 0x04 ];
	char m_value;
};

// ?has@Rva00890F70@@QBE_NXZ
bool Rva00890F70::has() const
{
	if( m_value )
		return true;
	return false;
}
