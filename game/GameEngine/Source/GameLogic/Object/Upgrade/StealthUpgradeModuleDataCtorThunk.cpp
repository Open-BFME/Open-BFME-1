// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: lift the StealthUpgradeModuleData ctor dump to clean C++.

#include <string.h>

struct SixDwords
{
    SixDwords() { memset(this, 0, sizeof(*this)); }

    unsigned int v[6];
};

class StealthUpgradeModuleData
{
public:
    StealthUpgradeModuleData();

private:
    SixDwords m_block0;
    SixDwords m_block1;
    unsigned int m0, m1, m2, m3, m4, m5, m6, m7, m8, m9;
    unsigned char m_byte;
    int m_sentinel;
    int m_a;
    int m_b;
};

// ??0StealthUpgradeModuleData@@QAE@XZ
// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in StealthUpgradeFriendNewModuleDataThunk.cpp.
inline __declspec(noinline) StealthUpgradeModuleData::StealthUpgradeModuleData()
    : m_block0(),
      m_block1(),
      m0(0), m1(0), m2(0), m3(0), m4(0), m5(0), m6(0), m7(0), m8(0), m9(0),
      m_byte(0),
      m_sentinel(-1),
      m_a(0),
      m_b(0)
{
}

struct ForceStealthUpgradeModuleDataStealthUpgradeModuleDataTag {};
inline void *operator new(unsigned int, void *memory, ForceStealthUpgradeModuleDataStealthUpgradeModuleDataTag *)
{
	return memory;
}

// ?forceStealthUpgradeModuleDataStealthUpgradeModuleData@@YAXPAX@Z absent-from-retail
void forceStealthUpgradeModuleDataStealthUpgradeModuleData(void *memory)
{
	new (memory, (ForceStealthUpgradeModuleDataStealthUpgradeModuleDataTag *)0) StealthUpgradeModuleData();
}
