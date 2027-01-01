// cl: /O1 /MD /GX-

namespace D3DXCore {
class CAlloc {
public:
    unsigned char* Alloc(unsigned int size, unsigned int align);
};
} // namespace D3DXCore

static inline void* operator new(unsigned int size, D3DXCore::CAlloc* pAlloc) {
    return pAlloc->Alloc(size, 16);
}

namespace D3DXShader {

class CNode {
public:
    static D3DXCore::CAlloc* s_pAlloc;

    unsigned int m_type;
    CNode* m_pParent;
    CNode* m_pNext;

    CNode(unsigned int type) : m_type(type), m_pParent(0), m_pNext(0) {}
    virtual ~CNode() {}
    virtual CNode* Copy();
    virtual void rva00A6861B();
};

class CNodeFunction : public CNode {
public:
    unsigned int m_u10;
    unsigned int m_u14;
    unsigned long m_u18;
    CNode* m_p1C;
    CNode* m_p20;
    CNode* m_p24;
    CNode* m_p28;
    CNode* m_p2C;
    CNode* m_p30;
    CNode* m_p34;
    unsigned int m_u38;
    unsigned int m_u3C;

    CNodeFunction();
    CNodeFunction(unsigned int u10, unsigned int u14, unsigned long u18,
                  CNode* p1C, CNode* p20, CNode* p24, CNode* p28,
                  CNode* p2C, CNode* p30, CNode* p34);
    virtual ~CNodeFunction();
    virtual CNodeFunction* Copy();
    virtual void rva00A68DCC();
};

CNodeFunction::CNodeFunction() : CNode(10) {
    m_u10 = 0;
    m_u14 = 0;
    m_u18 = 0;
    m_p1C = 0;
    m_p20 = 0;
    m_p24 = 0;
    m_p28 = 0;
    m_p2C = 0;
    m_p30 = 0;
    m_p34 = 0;
    m_u38 = 0;
    m_u3C = 0;
}

CNodeFunction::CNodeFunction(unsigned int u10, unsigned int u14, unsigned long u18,
                             CNode* p1C, CNode* p20, CNode* p24, CNode* p28,
                             CNode* p2C, CNode* p30, CNode* p34)
    : CNode(10),
      m_u10(u10), m_u14(u14), m_u18(u18),
      m_p1C(p1C), m_p20(p20), m_p24(p24), m_p28(p28),
      m_p2C(p2C), m_p30(p30), m_p34(p34),
      m_u38(0), m_u3C(0) {
}

} // namespace D3DXShader
