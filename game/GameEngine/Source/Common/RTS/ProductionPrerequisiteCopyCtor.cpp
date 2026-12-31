// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport

#include <vector>

#include "../../../Include/Common/Enums/ScienceType.h"



template <class Type> class BfmeIntAllocator : public std::allocator<Type>
{
public:
	// STLport 4.6's _Alloc_traits rebinds every allocator through this.
	template <class U> struct rebind { typedef BfmeIntAllocator<U> other; };
	BfmeIntAllocator() {}
	template <class U> BfmeIntAllocator(const BfmeIntAllocator<U> &) {}
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/ProductionPrerequisite.h
class ProductionPrerequisite
{
public:
	~ProductionPrerequisite();

	struct PrereqUnitRec
	{
		unsigned int m_data[3];
		~PrereqUnitRec();
	};

private:
	std::vector<PrereqUnitRec> m_prereqUnits;
	std::vector<ScienceType> m_prereqSciences;
	std::vector<int, BfmeIntAllocator<int> > m_unused;
};

// ??0ProductionPrerequisite@@QAE@ABV0@@Z
ProductionPrerequisite bfmeCopyProductionPrerequisite(
	const ProductionPrerequisite &value)
{
	return value;
}
