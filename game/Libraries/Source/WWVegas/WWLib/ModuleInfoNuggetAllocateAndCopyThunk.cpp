// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB

struct ModuleInfo
{
	struct Nugget;
};

namespace _STL
{
template <class Type>
class allocator
{
};

template <class Type, class Allocator>
class vector
{
protected:
	template <class Iterator>
	Type *_M_allocate_and_copy(unsigned int, Iterator, Iterator);
};

class ModuleInfoNuggetAllocateAndCopyShim
{
public:
	ModuleInfo::Nugget *allocate_and_copy(unsigned int,
		const ModuleInfo::Nugget *, const ModuleInfo::Nugget *);
};

template <class Type, class Allocator>
template <class Iterator>
Type *vector<Type, Allocator>::_M_allocate_and_copy(
	unsigned int count, Iterator first, Iterator last)
{
	return ((ModuleInfoNuggetAllocateAndCopyShim *)this)->allocate_and_copy(
		count, (const ModuleInfo::Nugget *)first,
		(const ModuleInfo::Nugget *)last);
}

template ModuleInfo::Nugget *vector<
	ModuleInfo::Nugget, allocator<ModuleInfo::Nugget>
>::_M_allocate_and_copy<ModuleInfo::Nugget const *>(
	unsigned int, ModuleInfo::Nugget const *, ModuleInfo::Nugget const *);
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?allocate_and_copy@ModuleInfoNuggetAllocateAndCopyShim@_STL@@QAEPAUNugget@ModuleInfo@@IPBU34@0@Z=??$_M_allocate_and_copy@PBURva0013B8F0Element@@@?$vector@URva0013B8F0Element@@V?$allocator@URva0013B8F0Element@@@_STL@@@_STL@@IAEPAURva0013B8F0Element@@IPBU2@0@Z")
