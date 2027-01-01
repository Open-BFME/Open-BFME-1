// cl: /O1 /MD /Ob0 /GX-
#include <stddef.h>
#include <string.h>

#pragma intrinsic(memset)

typedef long HRESULT;
typedef unsigned int UINT;

namespace D3DXShader {

class CNode {
public:
	UINT m_field00;
	UINT m_field04;
	UINT m_uNext;
	UINT m_field0C;
	UINT m_field10;
	UINT m_uSibling;
	UINT m_pad18[8];
	UINT m_uOrigin;
	UINT m_pad3C[5];
	UINT m_uRef;
};

class CInstruction {
public:
	UINT m_OpCode;
	UINT m_field04;
	UINT* m_pSrcNodes;
	UINT m_field0C;
	UINT m_field10;
	UINT m_uArgCount;
	UINT* m_pArgs;
	UINT m_uChildCount;
	UINT* m_pChildren;
	UINT m_bIssued;
	UINT m_uPhase;
	UINT m_field2C;
	UINT m_field30;
	UINT m_field34;
	UINT m_uTag;

	~CInstruction();
};

class CProgram {
public:
	UINT m_pad00[2];
	UINT m_uNodeCount;
	UINT m_uInstCount;
	UINT m_field10;
	CNode** m_ppNodes;
	CInstruction** m_ppInsts;

protected:
	HRESULT CompactInstructions();

private:
	void ReorderInstructions_MarkParents(CInstruction* pInst, UINT* pParents, UINT uTag);
	void ReorderInstructions_ComputeDependency(CInstruction* pInst, UINT* pParents, int* pScore, UINT uTag);
};

HRESULT CProgram::CompactInstructions()
{
	UINT uDst = 0;
	for (UINT i = 0; i < m_uInstCount; ++i) {
		CInstruction* pInst = m_ppInsts[i];
		if ((pInst->m_OpCode & 0xFFF00000u) == 0) {
			delete pInst;
		} else {
			m_ppInsts[uDst++] = pInst;
		}
	}
	if (uDst == m_uInstCount) {
		return 1;
	}
	memset(&m_ppInsts[uDst], 0, (m_uInstCount - uDst) * sizeof(CInstruction*));
	m_uInstCount = uDst;
	return 0;
}

void CProgram::ReorderInstructions_ComputeDependency(CInstruction* pInst, UINT* pParents, int* pScore, UINT uTag)
{
	ReorderInstructions_MarkParents(pInst, pParents, uTag);
	for (UINT i = 0; i < m_uInstCount; ++i) {
		CInstruction* pCur = m_ppInsts[i];
		if (pCur->m_bIssued != 0) {
			continue;
		}
		for (UINT j = 0; j < pCur->m_uArgCount; ++j) {
			CInstruction* pArg = m_ppInsts[pCur->m_pArgs[j]];
			if (uTag == pCur->m_uTag) {
				if (pArg->m_bIssued != 0) {
					*pScore -= 0x10000;
				}
			} else if (uTag == pArg->m_uTag) {
				*pScore += 0x10000;
			}
		}
	}
}

} // namespace D3DXShader
