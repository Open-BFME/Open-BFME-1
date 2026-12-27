// cl: /O2 /EHsc /Igame/Libraries/Source/WWVegas/WWLib

#include "../../Include/Common/ScalarTypes.h"

#include "../../Include/Common/NameKeyType.h"




namespace _STL
{

// Retail 0x0082E540 is the matched node pool refill/mutex body.
static __forceinline void *vectorSmallAllocate(unsigned int bytes);
template <bool Threads, int Instance>
class __node_alloc
{
	static void *__cdecl _M_allocate(unsigned int bytes);
	friend void *vectorSmallAllocate(unsigned int bytes);
};
static __forceinline void *vectorSmallAllocate(unsigned int bytes)
{
	return __node_alloc<true, 0>::_M_allocate(bytes);
}

}

#include "ascii_string.h"

class Dict
{
public:
	AsciiString getAsciiString( NameKeyType key, Bool *exists ) const;

	char m_body[0x14];
};

class StaticNameKey
{
public:
	NameKeyType key() const;
};

extern const StaticNameKey TheKey_playerAIType;

struct Rva001A0320Record
{
	char m_prefix[4];
	Dict m_dict;
};

struct Rva0019A7D0Element
{
	int m_a;
	int m_b;
};

class Rva0019A7D0Vector
{
public:
	Rva0019A7D0Element *m_begin;
	Rva0019A7D0Element *m_end;
	Rva0019A7D0Element *m_capacity;
};

class Rva00197AE0Temporary
{
public:
	__forceinline Rva00197AE0Temporary()
		: m_header( 0 )
	{
		m_header = _STL::vectorSmallAllocate( 0x14 );
		m_count = 0;
		*(unsigned char *)m_header = 0;
		*(void **)((char *)m_header + 4) = 0;
		*(void **)((char *)m_header + 8) = m_header;
		*(void **)((char *)m_header + 12) = m_header;
	}
	~Rva00197AE0Temporary();

	void *m_header;
	int m_count;
	int m_compare;
};

class Rva0019A1D0Tree
{
public:
	~Rva0019A1D0Tree();

private:
	char m_body[0x0c];
};

class Rva0019A1D0Member
{
public:
	~Rva0019A1D0Member();

private:
	char m_body[0x0c];
};

class Rva0019A1D0Owner
{
public:
	Rva0019A1D0Owner();

	Rva0019A1D0Tree m_tree;
	Rva0019A1D0Member m_member;
	short m_a;
	short m_b;
};

class ScriptList
{
public:
	ScriptList();
	~ScriptList();

private:
	char m_body[0x4c];
};

struct Rva0019A7988Entry
{
	char m_prefix[4];
	void *m_data;
	char m_tail[8];
};

class PlayerAITypeSet
{
public:
	int find( AsciiString *name );

	char m_prefix[8];
	Rva0019A7988Entry *m_entries;
};

extern PlayerAITypeSet *ThePlayerAITypeSet;

class Rva001A0320Owner
{
public:
	void fill( int index, Rva0019A7D0Vector *out );

private:
	char m_prefix[0x28];
	int m_count;
	Rva001A0320Record m_records[1];

	void fillHelper( int index, Rva0019A7D0Vector *out, void *entry,
		Rva00197AE0Temporary *temporary, ScriptList *scripts,
		Rva0019A1D0Owner *tree );
	void buildScriptData( Rva001A0320Record *record, ScriptList *scripts,
		Rva0019A1D0Owner *tree );
};

#pragma comment(linker, "/alternatename:?getAsciiString@Dict@@QBE?AVAsciiString@@W4NameKeyType@@PA_N@Z=?j_0002ff6d@@YAXXZ")
#pragma comment(linker, "/alternatename:?fetch@GenKey@@QAEHXZ=?j_00009304@@YAXXZ")
#pragma comment(linker, "/alternatename:?find@PlayerAITypeSet@@QAEHPAVAsciiString@@@Z=?j_0000336e@@YAXXZ")
#pragma comment(linker, "/alternatename:??1Rva00197AE0Temporary@@QAE@XZ=??1?$_Rb_tree@UGen_t_00197ae0_k4@@U1@U?$_Identity@UGen_t_00197ae0_k4@@@_STL@@U?$less@UGen_t_00197ae0_k4@@@3@V?$allocator@UGen_t_00197ae0_k4@@@3@@_STL@@QAE@XZ")
#pragma comment(linker, "/alternatename:??1Rva0019A1D0Tree@@QAE@XZ=??1?$_Rb_tree@HU?$pair@$$CBHUGen_t_00197bc0_p8cd@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_00197bc0_p8cd@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_00197bc0_p8cd@@@_STL@@@2@@_STL@@QAE@XZ")
#pragma comment(linker, "/alternatename:??1Rva0019A1D0Member@@QAE@XZ=??1Mem00197C60@@QAE@XZ")
#pragma comment(linker, "/alternatename:??0Rva0019A1D0Owner@@QAE@XZ=?j_00008792@@YAXXZ")
#pragma comment(linker, "/alternatename:??0ScriptList@@QAE@XZ=?j_0002fe7d@@YAXXZ")
#pragma comment(linker, "/alternatename:??1ScriptList@@QAE@XZ=?j_0003b7ff@@YAXXZ")
#pragma comment(linker, "/alternatename:?fillHelper@Rva001A0320Owner@@AAEXHPAVRva0019A7D0Vector@@PAXPAVRva00197AE0Temporary@@PAVScriptList@@PAVRva0019A1D0Owner@@@Z=?j_00008634@@YAXXZ")
#pragma comment(linker, "/alternatename:?buildScriptData@Rva001A0320Owner@@AAEXPAURva001A0320Record@@PAVScriptList@@PAVRva0019A1D0Owner@@@Z=?j_0003dc0d@@YAXXZ")

void Rva001A0320Owner::fill( int index, Rva0019A7D0Vector *out )
{
	Rva001A0320Record *record;
	if ( index < 0 || index >= m_count )
		record = 0;
	else
		record = (Rva001A0320Record *)((char *)this + 0x2c + index * 0x18);

	Rva00197AE0Temporary temporary;
	ScriptList scripts;
	Rva0019A1D0Owner tree;
	Bool exists;
	AsciiString name = record->m_dict.getAsciiString(
		(NameKeyType)TheKey_playerAIType.key(), &exists );
	if ( exists )
	{
		int type = ThePlayerAITypeSet->find( &name );
		if ( type != -1 )
		{
			Rva0019A7988Entry *entries = ThePlayerAITypeSet->m_entries;
			fillHelper( index, out,
				&entries[type].m_data, &temporary,
				&scripts, &tree );
		}
	}
	fillHelper( index, out, (char *)record + 0x0c, &temporary,
		&scripts, &tree );
	buildScriptData( record, &scripts, &tree );
}
