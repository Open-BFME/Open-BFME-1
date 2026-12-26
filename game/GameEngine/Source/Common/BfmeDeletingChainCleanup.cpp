// cl: /DNDEBUG /MD /EHsc

class BfmeDeleteNode
{
public:
	virtual ~BfmeDeleteNode();
	BfmeDeleteNode *m_next;
};

// OrCondition: its matched constructor 0x0034F890 stores the same table 0x010E84D8.
class OrCondition
{
public:
	virtual ~OrCondition();

private:
	BfmeDeleteNode *m_nextOr;
	BfmeDeleteNode *m_firstAnd;
};

OrCondition::~OrCondition()
{
	if (m_firstAnd != 0) {
		delete m_firstAnd;
		m_firstAnd = 0;
	}

	BfmeDeleteNode *node = m_nextOr;
	while (node != 0) {
		BfmeDeleteNode *next = node->m_next;
		node->m_next = 0;
		delete node;
		node = next;
	}
}
