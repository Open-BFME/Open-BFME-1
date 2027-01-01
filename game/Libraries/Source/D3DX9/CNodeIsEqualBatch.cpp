// cl: /O1 /MD /GX-
// Reconstructed from d3dx9.lib (Summer 2003) CNodeFunction::IsEqual, CD3DXCrackDecl1::CD3DXCrackDecl1,
// and F32vec1/F32vec4 SSE leaf methods.
#include <string.h>
#include <xmmintrin.h>

#pragma intrinsic(memset)

namespace D3DXShader
{
	class CNode
	{
	public:
		virtual int IsEqual(CNode* pNode);
		static int __stdcall IsEqual(CNode* pA, CNode* pB);

		unsigned char m_pad04[0x04];    // +0x04
		CNode* m_pNext;                 // +0x08
		CNode* m_pPrev;                 // +0x0c
	};

	class CNodeFunction : public CNode
	{
	public:
		virtual int IsEqual(CNode* pNode);

		unsigned int m_u10;             // +0x10
		unsigned int m_u14;             // +0x14
		unsigned int m_u18;             // +0x18
		CNode* m_p1c;                   // +0x1c
		CNode* m_p20;                   // +0x20
		CNode* m_p24;                   // +0x24
		CNode* m_p28;                   // +0x28
		CNode* m_p2c;                   // +0x2c
		CNode* m_p30;                   // +0x30
		CNode* m_p34;                   // +0x34
		unsigned int m_u38;             // +0x38
		unsigned int m_u3c;             // +0x3c
	};

	int CNodeFunction::IsEqual(CNode* pNode)
	{
		if (!CNode::IsEqual(pNode))
		{
			return 0;
		}
		CNodeFunction* pOther = (CNodeFunction*)pNode;
		if (m_u10 != pOther->m_u10
			|| m_u14 != pOther->m_u14
			|| m_u18 != pOther->m_u18
			|| m_u38 != pOther->m_u38
			|| m_u3c != pOther->m_u3c)
		{
			return 0;
		}
		if (!CNode::IsEqual(m_p1c, pOther->m_p1c)
			|| !CNode::IsEqual(m_p20, pOther->m_p20)
			|| !CNode::IsEqual(m_p24, pOther->m_p24)
			|| !CNode::IsEqual(m_p28, pOther->m_p28)
			|| !CNode::IsEqual(m_p2c, pOther->m_p2c)
			|| !CNode::IsEqual(m_p30, pOther->m_p30)
			|| !CNode::IsEqual(m_p34, pOther->m_p34))
		{
			return 0;
		}
		return 1;
	}
}

class CD3DXCrackDecl
{
public:
	CD3DXCrackDecl();
	unsigned char m_pad00[0x88];
};

class CD3DXCrackDecl1 : public CD3DXCrackDecl
{
public:
	CD3DXCrackDecl1();

	unsigned int m_u88;             // +0x88
	void* m_pWeightElem;            // +0x8c
	unsigned int m_u90;             // +0x90
	unsigned int m_u94;             // +0x94
	unsigned int m_u98;             // +0x98
	unsigned int m_u9c;             // +0x9c
	unsigned int m_auA0[8];         // +0xa0
};

CD3DXCrackDecl1::CD3DXCrackDecl1()
{
	m_u88 = 0;
	m_pWeightElem = 0;
	m_u90 = 0;
	m_u94 = 0;
	m_u98 = 0;
	m_u9c = 0;
	memset(m_auA0, 0, sizeof(m_auA0));
}

class F32vec1
{
public:
	F32vec1(int i);
	F32vec1(const float& f);

private:
	__m128 vec;
};

F32vec1::F32vec1(int i)
{
	vec = _mm_cvt_si2ss(vec, i);
}

F32vec1::F32vec1(const float& f)
{
	vec = _mm_set_ss(f);
}

class F32vec4
{
public:
	F32vec4(const float& f);
	F32vec4& operator+=(F32vec4& other);

private:
	__m128 vec;
};

F32vec4::F32vec4(const float& f)
{
	vec = _mm_set1_ps(f);
}

F32vec4& F32vec4::operator+=(F32vec4& other)
{
	vec = _mm_add_ps(vec, other.vec);
	return *this;
}
