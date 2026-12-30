// cl: /O1 /MD
// Leaf methods of SLoadedFace from D3DX9 (Summer 2003).

struct SLoadedFace {
    unsigned long m_v0;
    unsigned long m_v1;
    unsigned long m_v2;
    unsigned char m_flags;

    SLoadedFace();
    void Init(unsigned long v0, unsigned long v1, unsigned long v2);
    void InitEmpty();
};

SLoadedFace::SLoadedFace() {
    m_flags &= 0xf0;
    m_v0 = 0xffffffff;
    m_v1 = 0xffffffff;
    m_v2 = 0xffffffff;
}

void SLoadedFace::Init(unsigned long v0, unsigned long v1, unsigned long v2) {
    m_flags &= 0xf0;
    m_v0 = v0;
    m_v1 = v1;
    m_v2 = v2;
}

void SLoadedFace::InitEmpty() {
    m_flags &= 0xf0;
    m_v0 = 0xffffffff;
    m_v1 = 0xffffffff;
    m_v2 = 0xffffffff;
}
