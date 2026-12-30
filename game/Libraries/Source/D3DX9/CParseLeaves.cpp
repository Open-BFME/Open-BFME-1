// cl: /O1 /MD
namespace D3DXShader {

class CNode {
public:
    unsigned int m_pad00;
    unsigned int m_type;
    CNode* m_p08;
    CNode* m_p0c;
    unsigned int m_p10;
};

class CPreProcessor {
public:
    long Begin(unsigned long flags);
    long End();
};

class CParse {
protected:
    unsigned int m_pad00;
    CPreProcessor* m_pPreProc;
    unsigned int m_f08;
    unsigned int m_f0c;
    unsigned int m_f10;
    CNode* m_pUsageStack;

public:
    CParse();

protected:
    CNode* GetUsageType();
    long PopUsageType();
    CNode* AsmDecl();
};

CParse::CParse()
    : m_pPreProc(0), m_f08(0), m_f0c(0), m_f10(0), m_pUsageStack(0) {
}

CNode* CParse::GetUsageType() {
    CNode* node = m_pUsageStack;
    if (node == 0)
        return 0;
    return node->m_p08;
}

long CParse::PopUsageType() {
    CNode* node = m_pUsageStack;
    if (node != 0) {
        m_pUsageStack = node->m_p0c;
        node->m_p0c = 0;
    }
    return 0;
}

CNode* CParse::AsmDecl() {
    m_pPreProc->Begin(1);
    m_pPreProc->End();
    return 0;
}

} // namespace D3DXShader
