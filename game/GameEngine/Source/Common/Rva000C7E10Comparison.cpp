// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// Energy::hasSufficientPower at 0x000C7E10. BFME drops the Zero Hour sabotage test.
// Evidence: targets/game/reverse/identity_evidence/000c7e10-link-owners.md

class Energy
{
public:
	bool hasSufficientPower() const;

private:
	unsigned int m_prefix;
	int m_energyProduction;
	int m_energyConsumption;
};

bool Energy::hasSufficientPower() const
{
	return m_energyProduction >= m_energyConsumption;
}
