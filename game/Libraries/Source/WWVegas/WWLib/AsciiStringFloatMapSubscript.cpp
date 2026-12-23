// cl: /DNDEBUG /DWIN32 /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// Subscript of the AsciiString-to-float table that Player keeps at +0x1D8 and
// +0x1EC and PlayerTemplate keeps at +0x6C: look the key up, insert a zero value
// when it is missing, and return the mapped slot.
//
// The callers know the table as std::map<AsciiString, float>, so the function
// keeps that established name, but the body works on a hash table: it calls the
// hashtable find and insert, and STLport's hash_map<AsciiString, float> subscript
// compiles to these same bytes. The retail thunk table contradicts both template
// spellings, so the original type is unknown. The BFME 2 reference has the same
// function in AsciiStringTableSubscripts.cpp (rva001FDE3F).

#define _STLP_NO_EXCEPTIONS 1
#include <map>
#include "ascii_string.h"

// Retail reaches both table helpers through its incremental-link thunks: the
// find body is at 0x000D7180 and the insert body at 0x000D6770.
extern void j_00037d6c();
extern void j_0002f883();

struct Rva000D97B0Pair
{
	Rva000D97B0Pair(const AsciiString &name, float mapped) : key(name), value(mapped) {}

	AsciiString key;
	float value;
};

struct Rva000D97B0Node
{
	Rva000D97B0Node *next;
	Rva000D97B0Pair pair;
};

class Rva000D97B0Table
{
public:
	// ?find@Rva000D97B0Table@@ABEPAURva000D97B0Node@@ABVAsciiString@@@Z absent-from-retail
	__forceinline Rva000D97B0Node *find(const AsciiString &key) const
	{
		typedef Rva000D97B0Node *(Rva000D97B0Table::*Method)(const AsciiString &) const;
		union { void (__cdecl *address)(); Method method; } call;
		call.address = &j_00037d6c;
		return (this->*call.method)(key);
	}

	// ?insert@Rva000D97B0Table@@AAEAAURva000D97B0Pair@@ABU2@@Z absent-from-retail
	__forceinline Rva000D97B0Pair &insert(const Rva000D97B0Pair &pair)
	{
		typedef Rva000D97B0Pair &(Rva000D97B0Table::*Method)(const Rva000D97B0Pair &);
		union { void (__cdecl *address)(); Method method; } call;
		call.address = &j_0002f883;
		return (this->*call.method)(pair);
	}
};

namespace _STL
{

// ??A?$map@VAsciiString@@MU?$less@VAsciiString@@@_STL@@V?$allocator@U?$pair@$$CBVAsciiString@@M@_STL@@@3@@_STL@@QAEAAMABVAsciiString@@@Z
template <>
float &map<AsciiString, float>::operator[](const AsciiString &key)
{
	Rva000D97B0Table *table = reinterpret_cast<Rva000D97B0Table *>(this);
	Rva000D97B0Node *node = table->find(key);
	return node == 0 ? table->insert(Rva000D97B0Pair(key, 0.0f)).value : node->pair.value;
}

}

// The template declares this member inline, so it has to be asked for.
template float &_STL::map<AsciiString, float>::operator[](const AsciiString &);
