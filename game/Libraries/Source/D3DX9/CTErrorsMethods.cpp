// cl: /O1 /MD
#include <stddef.h>
#include <string.h>

#pragma intrinsic(strlen, memcpy)

typedef long HRESULT;
typedef unsigned int UINT;

namespace D3DXShader {

class CTErrors {
public:
	struct ErrorNode {
		ErrorNode* m_pNext;
		char m_szText[1];
	};

	ErrorNode* m_pErrors;
	UINT m_cbErrors;
	UINT m_field08;
	UINT m_field0C;
	UINT m_field10;
	UINT m_uWarningCount;
	UINT* m_pWarningIDs;
	UINT* m_pWarningFlags;

	~CTErrors();
	HRESULT Clear();
	HRESULT PreformattedError(const char* szError);
};

CTErrors::~CTErrors()
{
	while (m_pErrors != NULL) {
		ErrorNode* pNext = m_pErrors->m_pNext;
		delete m_pErrors;
		m_pErrors = pNext;
	}
	delete m_pWarningIDs;
	delete m_pWarningFlags;
}

HRESULT CTErrors::Clear()
{
	while (m_pErrors != NULL) {
		ErrorNode* pNext = m_pErrors->m_pNext;
		delete m_pErrors;
		m_pErrors = pNext;
	}
	m_cbErrors = 0;
	m_field08 = 0;
	m_field0C = 0;
	for (UINT i = 0; i < m_uWarningCount; ++i) {
		m_pWarningFlags[i] &= ~0x20u;
	}
	return 0;
}

HRESULT CTErrors::PreformattedError(const char* szError)
{
	size_t cb = strlen(szError) + 1;
	ErrorNode* pNode = (ErrorNode*)operator new(cb + sizeof(ErrorNode*));
	if (!pNode) {
		return 0x8007000EL;
	}
	pNode->m_pNext = m_pErrors;
	m_cbErrors += cb - 1;
	m_pErrors = pNode;
	memcpy(pNode->m_szText, szError, cb);
	return 0;
}

} // namespace D3DXShader
