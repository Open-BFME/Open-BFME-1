// Tracker drop: erase the node whose payload holds the given object.

class AptCIH;

class BfmeNodeVMU
{
public:
	void *m_bfmePayload;
	BfmeNodeVMU *m_bfmeNext;
};

class BfmeListVMU
{
public:
	void bfmeEraseVMU(BfmeNodeVMU **it);
	BfmeNodeVMU *m_bfmeHead;
};

class BfmeTracker4310 : public BfmeListVMU
{
public:
	__declspec(noinline) void bfmeDrop(AptCIH *obj);
};

// ?bfmeDrop@BfmeTracker4310@@QAEXPAVAptCIH@@@Z
void BfmeTracker4310::bfmeDrop(AptCIH *obj)
{
	BfmeNodeVMU *node = m_bfmeHead;
	while (node != 0)
	{
		if (*(AptCIH **)((char *)node->m_bfmePayload + 8) == obj)
		{
			BfmeNodeVMU *erase = node;
			bfmeEraseVMU(&erase);
			return;
		}
		node = node->m_bfmeNext;
	}
}
