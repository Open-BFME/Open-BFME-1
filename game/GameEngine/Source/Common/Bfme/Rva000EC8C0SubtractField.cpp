// cl: /DNDEBUG /MD /EHsc

// Retail 0x000EC8C0 is TeamPrototype::decreaseAIPriorityForFailure: the
// doTeamDecreasePriority caller at 0x002F3A60 reaches it through the ILT thunk
// at 0x0003DDBB and then prints "priority decreased to %d for failure" from
// the field at +0x1C8.  Only the two fields the body touches are modelled.
class TeamPrototype
{
public:
	void decreaseAIPriorityForFailure() const;

private:
	unsigned char m_unmodelled_000[0x1C8];
	mutable int m_productionPriority;
	unsigned char m_unmodelled_1CC[4];
	int m_productionPriorityFailureDecrease;
};

void TeamPrototype::decreaseAIPriorityForFailure() const
{
	m_productionPriority -= m_productionPriorityFailureDecrease;
}
