class BfmeSubBCF
{
public:
	void bfmeSendBCF(void *what);
};

class Gen_009CBC90
{
public:
	int bfmeAt(int index) const;
};

// The INI reader's line-number accessor: the parsed line index at +0x0C looked
// up in the line table at +0x834.
class INI
{
public:
	int getLineNum() const;
	unsigned char m_bfmeHead[0xc];
	int m_lineIndex;
	unsigned char m_bfmeGap[0x824];
	Gen_009CBC90 m_lineTable;
};

int INI::getLineNum() const
{
	return m_lineTable.bfmeAt(m_lineIndex);
}
