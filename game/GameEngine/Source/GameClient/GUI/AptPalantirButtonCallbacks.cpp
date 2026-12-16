class AptPalantir
{
public:
	void showSpellStore();
	void showOptions();
	// Nothing defines this name; its pin is the five-byte ILT ?j_000131a1@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?showOptions@AptPalantir@@QAEXXZ=?j_000131a1@@YAXXZ")
	void upgradeSkill();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00024ebf@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?upgradeSkill@AptPalantir@@QAEXXZ=?j_00024ebf@@YAXXZ")
};

extern AptPalantir *TheAptPalantir;

// ?aptPalantirOnButtonSpellStore@@YAXXZ
void aptPalantirOnButtonSpellStore()
{
	TheAptPalantir->showSpellStore();
}

// ?aptPalantirOnButtonOptions@@YAXXZ
void aptPalantirOnButtonOptions()
{
	TheAptPalantir->showOptions();
}

// ?aptPalantirOnButtonSkillUpgrade@@YAXXZ
void aptPalantirOnButtonSkillUpgrade()
{
	TheAptPalantir->upgradeSkill();
}
