// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// Open-BFME5: lift ModuleData dtor MASM dump to clean C++.
// Retail SEH dtor with two POD vector members (+0x14 then +0x08, reverse
// declaration order), each deallocated inline through the STLport node_alloc
// 0x80 threshold (big: operator delete; small: _M_deallocate), then the base
// vftable store. #include <vector> comes first so node_alloc is used.

#include <vector>

extern "C" const void *__identifier("??_7ModuleData@@6B@")[];

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class __declspec(novtable) ModuleDataView
{
public:
	virtual ~ModuleDataView() { *(const void ***)this = __identifier("??_7ModuleData@@6B@"); }
};

class __declspec(novtable) Squad : public ModuleDataView
{
protected:
	virtual ~Squad();

private:
	std::vector<int> m_b;	// +0x08
	std::vector<int> m_a;	// +0x14
};

// ??1Squad@@MAE@XZ
Squad::~Squad()
{
}
