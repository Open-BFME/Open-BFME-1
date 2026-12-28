// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /DBFME_STLP_NODE_ALLOC /Iinputs/reference/shims/stlp_nodealloc /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// ?rva0035C400@Rva00359330StringRecordTable@@QAEHPAVAsciiString@@@Z @ 0x0035C400
// ?rva0035C620@Rva00359530StringRecordTable@@QAEHPAVAsciiString@@@Z @ 0x0035C620
//
// Hands out the record of a name and counts one more use of it. A name that is
// still held answers -1; a released one is revived; an unknown one takes the
// head of the free list, growing the table by a record when the list is empty,
// and is linked behind the active tail. The names are kept sorted through
// m_nameIndexes. Rva00359330StringRecordRelease.cpp is the counterpart.
//
// Donor: BFME 2's script set entry allocation (open-bfme-2,
// ScriptSetAllocateEntry.cpp).

#include <vector>

#include "ascii_string.h"

// The comparison's bodies have to be in sight: they tell the compiler that
// neither string escapes. Both are StringBase.cpp's (0x0005FEB0).
template <>
inline int StringBase<char>::compare( const char *str, int len ) const
{
	const int myLen = m_data ? m_data->length : 0;
	const char *data = m_data ? &m_data->data[0] : "";
	int result = memcmp( data, str, myLen < len ? myLen : len );
	if ( result == 0 )
		result = myLen - len;
	return result;
}

template <>
inline __declspec(noinline) int StringBase<char>::compare( const StringBase<char> &str ) const
{
	const int len = str.m_data ? str.m_data->length : 0;
	const char *data = str.m_data ? &str.m_data->data[0] : "";
	return compare( data, len );
}

// The element name under which the ledger holds vector<int>::reserve
// (0x00356ED0).
struct Gen_t_00356ed0_p4pod
{
	int m_value;
};
// Declared only: the matched body is linked from tgrid_111.cpp.
namespace _STL
{
template <> void vector<Gen_t_00356ed0_p4pod >::reserve(size_t);
}

// The element names are the ones the ledger holds for the two insert overflow
// helpers (0x0035AFC0 and 0x0035B130).
// The element's own copy construction (0x00355050 and 0x003550F0) is held under
// the opaque Open2 names, so _Construct forwards to those.
#define BFME_STRING_RECORD( NAME, OPAQUE, CONSTRUCT )                     \
	class OPAQUE;                                                         \
	void CONSTRUCT( OPAQUE *destination, const OPAQUE &value );            \
	                                                                      \
	namespace _STL                                                        \
	{                                                                     \
	struct NAME                                                           \
	{                                                                     \
		NAME() : m_nodes( 0 ) {}                                           \
	                                                                      \
		int m_previous;                                                    \
		int m_next;                                                        \
		AsciiString m_name;                                                \
		bool m_released;                                                   \
		unsigned short m_references;                                       \
		void *m_nodes;                                                     \
	};                                                                    \
	                                                                      \
	template <>                                                           \
	__forceinline void _Construct( NAME *destination, const NAME &value )  \
	{                                                                     \
		CONSTRUCT( reinterpret_cast<OPAQUE *>( destination ),              \
			reinterpret_cast<const OPAQUE &>( value ) );                    \
	}                                                                     \
	}

#define BFME_STRING_RECORD_TABLE( NAME, RECORD, ALLOCATE )                \
	class NAME                                                            \
	{                                                                     \
	public:                                                               \
		int ALLOCATE( AsciiString *name );                                 \
	                                                                      \
	private:                                                              \
		int findNameIndex( AsciiString *name );                            \
	                                                                      \
		void reserveNameIndexes( unsigned int count )                      \
		{                                                                 \
			reinterpret_cast<_STL::vector<Gen_t_00356ed0_p4pod> *>(         \
				&m_nameIndexes )->reserve( count );                         \
		}                                                                 \
	                                                                      \
		_STL::vector<int> m_nameIndexes;                                   \
		_STL::vector<RECORD> m_records;                                    \
		int m_freeHead;                                                    \
		int m_activeTail;                                                  \
	};                                                                    \
	                                                                      \
	int NAME::ALLOCATE( AsciiString *name )                               \
	{                                                                     \
		unsigned int nameIndex = findNameIndex( name );                    \
		int index;                                                         \
	                                                                      \
		if ( nameIndex < m_nameIndexes.size() &&                           \
			m_records[m_nameIndexes[nameIndex]].m_name                      \
				.StringBase<char>::compare( *name ) == 0 )                   \
		{                                                                 \
			index = m_nameIndexes[nameIndex];                              \
			if ( !m_records[index].m_released )                            \
				return -1;                                                   \
		}                                                                 \
		else                                                              \
		{                                                                 \
			unsigned int wanted = m_nameIndexes.size() + 1;                \
			if ( wanted > m_nameIndexes.capacity() )                       \
				reserveNameIndexes( wanted + ( wanted >> 1 ) + 8 );          \
	                                                                      \
			if ( m_freeHead == -1 )                                        \
			{                                                              \
				int freeIndex = m_records.size();                            \
				m_records.push_back( RECORD() );                             \
				m_records.back().m_previous = -1;                            \
				m_freeHead = freeIndex;                                      \
			}                                                              \
	                                                                      \
			index = m_freeHead;                                            \
			RECORD &record = m_records[index];                             \
			record.m_name = *name;                                         \
			m_nameIndexes.insert( m_nameIndexes.begin() + nameIndex, index ); \
	                                                                      \
			m_freeHead = record.m_previous;                                \
			if ( m_activeTail != -1 )                                      \
				m_records[m_activeTail].m_next = index;                      \
			record.m_previous = m_activeTail;                              \
			record.m_next = -1;                                            \
			m_activeTail = index;                                          \
			record.m_references = 0;                                       \
		}                                                                 \
	                                                                      \
		RECORD &record = m_records[index];                                 \
		++record.m_references;                                             \
		record.m_released = false;                                         \
		return index;                                                      \
	}

BFME_STRING_RECORD( Rva0035AFC0Element, Open2Rec355050, Open2Construct355050 )
BFME_STRING_RECORD( Rva0035B130Element, Open2Rec3550F0, Open2Construct3550F0 )

BFME_STRING_RECORD_TABLE( Rva00359330StringRecordTable,
	_STL::Rva0035AFC0Element, rva0035C400 )
BFME_STRING_RECORD_TABLE( Rva00359530StringRecordTable,
	_STL::Rva0035B130Element, rva0035C620 )
