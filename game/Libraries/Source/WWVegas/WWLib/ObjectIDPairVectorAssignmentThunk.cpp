// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/GameEngine/Source/Common/System /Igame/GameEngine/Include /Igame/GameEngine/Include/Precompiled /Igame/Libraries/Source/WWVegas/WWLib

#include "../../../../GameEngine/Include/Common/ObjectID.h"



namespace _STL
{
template <class First, class Second>
struct pair
{
};

template <class Type>
class allocator
{
};

template <class Type, class Allocator>
class vector
{
public:
	vector &operator=(const vector &);
};

class ObjectIDPairVectorAssignShim
{
public:
	vector<pair<ObjectID, unsigned int>, allocator<pair<ObjectID, unsigned int> > > &assign(
		const vector<pair<ObjectID, unsigned int>, allocator<pair<ObjectID, unsigned int> > > &rhs);
};

vector<pair<ObjectID, unsigned int>, allocator<pair<ObjectID, unsigned int> > > &vector<pair<ObjectID, unsigned int>, allocator<pair<ObjectID, unsigned int> > >::operator=(const vector<pair<ObjectID, unsigned int>, allocator<pair<ObjectID, unsigned int> > > &rhs)
{
	return ((ObjectIDPairVectorAssignShim *)this)->assign(rhs);
}
}

// Retail's incremental-link entry at 0x00033DAC, a jump to the ModifierList
// store's vector growth at 0x0036B490 (INIModifierList.cpp).
extern "C" void __identifier("?_M_insert_overflow@?$vector@PAVRva00369860State@@V?$allocator@PAVRva00369860State@@@_STL@@@_STL@@IAEXPAPAVRva00369860State@@ABQAV3@ABU__true_type@2@I_N@Z")() throw(...);

void j_00033dac()
{
	__identifier("?_M_insert_overflow@?$vector@PAVRva00369860State@@V?$allocator@PAVRva00369860State@@@_STL@@@_STL@@IAEXPAPAVRva00369860State@@ABQAV3@ABU__true_type@2@I_N@Z")();
}
