// cl: /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /DNDEBUG /MD /EHsc /DBFME_STLP_NODE_ALLOC /Iinputs/reference/shims/stlp_nodealloc /Iinputs/reference/shims/sweep /Iinputs/reference/shims/namekeygenerator /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib
// stlport

// NameKeyGenerator::nameToLowercaseKey: buckets with a vtable, plus BFME's
// reverse key-to-Bucket index. The asset library's older table (0x009EDD70) is
// NameKeyGeneratorNameToLowercaseKey.cpp.

// Bucket's placement delete (retail 0x007EFFF0) is matched in
// BucketPlacementDelete.cpp. The enum appears only in its signature and in the
// file-static operator new, so renaming it keeps this unit's emitted copy apart.
#define BucketMagicEnum BucketMagicEnum_LocalView
#include "PreRTS.h"

UnsignedInt calcHashForLowercaseString(const char *name);

NameKeyType NameKeyGenerator::nameToLowercaseKey(const char *nameString)
{
	Bucket *b;
	UnsignedInt hash = calcHashForLowercaseString(nameString) % SOCKET_COUNT;

	for (b = m_sockets[hash]; b; b = b->m_nextInSocket) {
		if (_strcmpi(nameString, b->m_nameString.str()) == 0) {
			return b->m_key;
		}
	}

	b = newInstance(Bucket);
	b->m_key = (NameKeyType)m_nextID++;
	b->m_nameString = nameString;
	b->m_nextInSocket = m_sockets[hash];
	m_sockets[hash] = b;
	keyToBucketMap().insert(KeyToBucketMap::value_type(b->m_key, b));

	return b->m_key;
}
