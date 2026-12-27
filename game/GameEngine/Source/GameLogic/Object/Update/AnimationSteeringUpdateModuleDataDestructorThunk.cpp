// cl: /DNDEBUG /MD /EHsc
// TerrainTypeCollection dtor, slot 0 of vtable 0x01080EE0. Filed as
// AnimationSteeringUpdate module data before, hence the file name.
// Evidence: targets/game/reverse/identity_evidence/0008a430-subsystems-not-module-data.md
// Retail SEH dtor walking the linked list at this+0x08 (m_next at +0x20),
// deleting each node via its scalar deleting destructor and storing the
// advanced head back each iteration, then calling the base class dtor
// at 0x009A1A40.

class TerrainType
{
public:
	virtual ~TerrainType();
	char m_pad[0x1c];
	TerrainType *m_next;	// +0x20
};

class SubsystemInterface
{
public:
	virtual ~SubsystemInterface();	// out-of-line; pinned at 0x009A1A40
	unsigned int m_name;
};

class TerrainTypeCollection : public SubsystemInterface
{
public:
	virtual ~TerrainTypeCollection();

private:
	TerrainType *m_head;	// +0x08
};

// ??1TerrainTypeCollection@@UAE@XZ
TerrainTypeCollection::~TerrainTypeCollection()
{
	while (m_head)
	{
		TerrainType *next = m_head->m_next;
		delete m_head;
		m_head = next;
	}
}
