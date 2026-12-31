// Open-BFME5 conversions.

class BfmeMsgVJT;

// Retail 0x007E8A80 is defined by BfmeThingUPB in BfmeConv1339.cpp.
class BfmeThingUPB
{
public:
	char bfmeGoUPB(void *a, char *out, void *c);
};

class BfmeThingVJT
{
public:
	BfmeThingVJT *bfmeInitVJT(BfmeMsgVJT *m);
	BfmeMsgVJT *m_bfme00;
	char m_bfmeStart[0x20];
	char m_bfmeEnd[0x20];
};

BfmeThingVJT *BfmeThingVJT::bfmeInitVJT(BfmeMsgVJT *m)
{
	m_bfme00 = m;
	((BfmeThingUPB *)m)->bfmeGoUPB((void *)"startDate", m_bfmeStart, (void *)0x20);
	((BfmeThingUPB *)m_bfme00)->bfmeGoUPB((void *)"endDate", m_bfmeEnd, (void *)0x20);
	return this;
}
