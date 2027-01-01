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
    unsigned long Count();
    void Or(CD3DXBitField256 &a, CD3DXBitField256 &b);
    void And(CD3DXBitField256 &a, CD3DXBitField256 &b);
    int IsSubset(CD3DXBitField256 &other);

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

unsigned long CD3DXBitField256::Count()
{
    unsigned long count = 0;
    for (unsigned int i = 0; i < 8; i++)
    {
        unsigned long val = m_bits[i];
        while (val)
        {
            val &= ~(val & ~(val - 1));
            count++;
        }
    }
    return count;
}

void CD3DXBitField256::Or(CD3DXBitField256 &a, CD3DXBitField256 &b)
{
    m_bits[0] = a.m_bits[0] | b.m_bits[0];
    m_bits[1] = a.m_bits[1] | b.m_bits[1];
    m_bits[2] = a.m_bits[2] | b.m_bits[2];
    m_bits[3] = a.m_bits[3] | b.m_bits[3];
    m_bits[4] = a.m_bits[4] | b.m_bits[4];
    m_bits[5] = a.m_bits[5] | b.m_bits[5];
    m_bits[6] = a.m_bits[6] | b.m_bits[6];
    m_bits[7] = a.m_bits[7] | b.m_bits[7];
}

void CD3DXBitField256::And(CD3DXBitField256 &a, CD3DXBitField256 &b)
{
    m_bits[0] = a.m_bits[0] & b.m_bits[0];
    m_bits[1] = a.m_bits[1] & b.m_bits[1];
    m_bits[2] = a.m_bits[2] & b.m_bits[2];
    m_bits[3] = a.m_bits[3] & b.m_bits[3];
    m_bits[4] = a.m_bits[4] & b.m_bits[4];
    m_bits[5] = a.m_bits[5] & b.m_bits[5];
    m_bits[6] = a.m_bits[6] & b.m_bits[6];
    m_bits[7] = a.m_bits[7] & b.m_bits[7];
}

int CD3DXBitField256::IsSubset(CD3DXBitField256 &other)
{
    return (m_bits[0] & other.m_bits[0]) == other.m_bits[0] &&
           (m_bits[1] & other.m_bits[1]) == other.m_bits[1] &&
           (m_bits[2] & other.m_bits[2]) == other.m_bits[2] &&
           (m_bits[3] & other.m_bits[3]) == other.m_bits[3] &&
           (m_bits[4] & other.m_bits[4]) == other.m_bits[4] &&
           (m_bits[5] & other.m_bits[5]) == other.m_bits[5] &&
           (m_bits[6] & other.m_bits[6]) == other.m_bits[6] &&
           (m_bits[7] & other.m_bits[7]) == other.m_bits[7];
}
