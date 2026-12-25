// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport
#define _STLP_USE_NEWALLOC 1
#include <map>

class BfmeObjB0
{
public:
	char m_pad[0x74];
	int m_id;
};

// The integer-key find this update reaches, by its address: retail's thunk table gives the
// name of map<int, int>'s own find to 0x004A6A60.
class Rva00223160Map
{
public:
	_STL::map<int, int>::iterator find(const int &key);
};

class Gen_002281B0
{
public:
	bool bfmeUpdate(BfmeObjB0 *obj, int mode);

private:
	char m_pad[0x38];
	_STL::map<int, int> m_map;
};

// ?bfmeUpdate@Gen_002281B0@@QAE_NPAVBfmeObjB0@@H@Z
bool Gen_002281B0::bfmeUpdate(BfmeObjB0 *obj, int mode)
{
	if (obj == 0)
		return true;
	int id = obj->m_id;
	if (mode == 2)
	{
		_STL::map<int, int>::iterator it = ((Rva00223160Map *)&m_map)->find(id);
		if (it != m_map.end())
			m_map.erase(it);
	}
	else
		m_map[id] = mode;
	return true;
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?find@Rva00223160Map@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBHH@_STL@@U?$_Nonconst_traits@U?$pair@$$CBHH@_STL@@@2@@_STL@@ABH@Z=?j_000346da@@YAXXZ")
