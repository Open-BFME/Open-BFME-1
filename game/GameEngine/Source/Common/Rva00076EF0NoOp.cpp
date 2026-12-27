// cl: /O2 /DNDEBUG /MD /EHs-c-

// RankInfoStore::update, slot 5 of vtable 0x01075F40: one `ret`.
// Evidence: targets/game/reverse/identity_evidence/000e79f0-science-and-rank-store-slots.md
class RankInfoStore
{
public:
	virtual void update();
};

void RankInfoStore::update()
{
}
