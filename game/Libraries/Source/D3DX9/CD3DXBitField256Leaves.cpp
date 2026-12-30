// cl: /O1 /MD
// Reconstructed leaf methods from d3dx9.lib (Summer 2003 SDK).

#include <string.h>
#pragma intrinsic(memset)

class CD3DXBitField256
{
public:
    CD3DXBitField256();
    void Set(unsigned long bit);
    int IsSet(unsigned long bit);

private:
    unsigned long m_bits[8];
};

CD3DXBitField256::CD3DXBitField256()
{
    memset(m_bits, 0, sizeof(m_bits));
}

void CD3DXBitField256::Set(unsigned long bit)
{
    m_bits[bit >> 5] |= (1UL << (bit & 0x1f));
}

int CD3DXBitField256::IsSet(unsigned long bit)
{
    return m_bits[bit >> 5] & (1UL << (bit & 0x1f));
}
