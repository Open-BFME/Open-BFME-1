// cl: /O2
// Open-BFME: ParticleInfo scalar-deleting destructor wrapper, retail
// 0x005CF020 (30 bytes). Its vtable at 0x0110FE78 routes slot 0 here
// through ILT 0x004446F2; slot 2 returns "FXParticleInfo".

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeSeed@Gen_005BDC70@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?loadPostProcess@ParticleInfo@@MAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005BDC50Named@@QBEPBDXZ")() throw(...);

class ParticleInfo
{
public:
    __declspec(noinline) virtual ~ParticleInfo();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, ParticleInfo, "?loadPostProcess@ParticleInfo@@MAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, ParticleInfo, "?name@Rva005BDC50Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, ParticleInfo, "?bfmeSeed@Gen_005BDC70@@QAEXPAVBfmeSeedTarget@@@Z" )
};

ParticleInfo::~ParticleInfo()
{
}
