// ??0NameKeyGenerator@@QAE@XZ
// cl: /DNDEBUG /D_STLP_USE_STATIC_LIB /DBFME_STLP_NODE_ALLOC /MD /EHsc /Iinputs/reference/shims/stlp_nodealloc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/shims/namekeygenerator /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib
// stlport

// Zero Hour's constructor body verbatim. BFME adds its O(1) key->Bucket reverse
// index (m_keyToBucketStorage, shim-proven at this+0x2bf48) to the member init
// list: the STLport hash_map(100) inlines to the four member stores plus the
// _M_initialize_buckets call at 0x8FF00.
//
// The socket clear is the ZH `for` loop on purpose, not a spelled-out memset:
// MSVC 7.1's loop-idiom recognition lowers it to retail's
// `lea edi,[esi+8]; xor eax,eax; mov ecx,0xafcf; rep stosd` in that order,
// while memset(...,0,...) materialises the fill value one instruction earlier
// (xor eax,eax first) and misses those 5 bytes.

// The class is spelled here rather than taken from the namekeygenerator shim
// because two facts of retail's differ from it:
//  - its vtable 0x0107F984 has BFME's nine SubsystemInterface slots, not six;
//  - the index is keyed by unsigned int with STLport's default hasher. The
//    retail thunk order confirms that spelling for all four members reached
//    from this class and contradicts the shim's NameKeyType/rts:: spelling.
//    See targets/game/reverse/identity_evidence/0107f984-namekeygenerator.md.

#define __PLACEMENT_VEC_NEW_INLINE
#include <hash_map>
#include "Lib/BaseType.h"
#include "Common/AsciiString.h"

class SubsystemInterface
{
public:
	SubsystemInterface();
	virtual ~SubsystemInterface();
	virtual void init() = 0;
	virtual Bool loadIniFilesFromLegend();
	virtual void postProcessLoad();
	virtual void reset() = 0;
	virtual void update() = 0;
	virtual Bool unidentifiedSlot06(Int arg);
	virtual void unidentifiedSlot07();
	virtual void unidentifiedSlot08(Int arg);

protected:
	AsciiString m_name;
};

class Bucket;

class NameKeyGenerator : public SubsystemInterface
{
public:
	NameKeyGenerator();
	virtual ~NameKeyGenerator();

	virtual void init();
	virtual void reset();
	virtual void update();

private:
	enum { SOCKET_COUNT = 45007 };

	void freeSockets();

	Bucket *m_sockets[SOCKET_COUNT];			///< Catalog of all Buckets already generated
	UnsignedInt m_nextID;						///< Next available ID
	std::hash_map<UnsignedInt, Bucket *> m_keyToBucketStorage;	///< BFME's key -> Bucket index
};

NameKeyGenerator::NameKeyGenerator() : m_keyToBucketStorage(100)
{

	m_nextID = 0;  // NAMEKEY_INVALID: uninitialized system

	for (Int i = 0; i < SOCKET_COUNT; ++i)
		m_sockets[i] = NULL;

}  // end NameKeyGenerator

// Zero Hour's destructor body; the compiler adds the reverse index's member
// destructor and the SubsystemInterface base destructor after it.
NameKeyGenerator::~NameKeyGenerator()
{
	freeSockets();
}  // end ~NameKeyGenerator
