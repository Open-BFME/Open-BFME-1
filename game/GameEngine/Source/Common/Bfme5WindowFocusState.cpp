struct BfmeWindowNode
{
	char m_bfmeFields[0x70];
	int m_bfmeFocus;
};

struct BfmeWindowResult
{
	char m_bfmeFields[0x20];
	int m_bfmeValue;
};

class Rva009A36F0Param;
class CollisionManager
{
public:
	void rva009A2590(void *collidable);
	void rva009A25A0(Rva009A36F0Param *param);
};

extern CollisionManager *TheCollisionManager;


class Gen_0028B810
{
public:
	int bfmeUpdate(void);

private:
	char m_bfmeFields[0x14];
	unsigned char m_bfmeActive;
	unsigned char m_bfmePending;
};

// ?bfmeUpdate@Gen_0028B810@@QAEHXZ
int Gen_0028B810::bfmeUpdate(void)
{
	if (m_bfmeActive) {
		if (TheCollisionManager != 0) {
			BfmeWindowNode *node = *reinterpret_cast<BfmeWindowNode **>(
				reinterpret_cast<char *>(this) - 8);
			int *focus = node != 0 ? &node->m_bfmeFocus : 0;
			TheCollisionManager->rva009A25A0((Rva009A36F0Param *)focus);
		}

		m_bfmeActive = 0;
		m_bfmePending = 0;
		BfmeWindowResult *result = *reinterpret_cast<BfmeWindowResult **>(
			reinterpret_cast<char *>(this) - 12);
		return result->m_bfmeValue;
	}

	if (!m_bfmePending && TheCollisionManager != 0) {
		BfmeWindowNode *node = *reinterpret_cast<BfmeWindowNode **>(
			reinterpret_cast<char *>(this) - 8);
		int *focus = node != 0 ? &node->m_bfmeFocus : 0;
		TheCollisionManager->rva009A2590(focus);
	}

	return 1;
}
