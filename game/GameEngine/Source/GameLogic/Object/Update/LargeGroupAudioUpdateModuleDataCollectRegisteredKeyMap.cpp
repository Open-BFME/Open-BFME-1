// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport

#define _BFME_RETAIL_TREE_INSERT_LAYOUT
#include <set>

class LargeGroupAudioKeyMap
{
public:
	LargeGroupAudioKeyMap(void);
	LargeGroupAudioKeyMap(const LargeGroupAudioKeyMap &other);
	~LargeGroupAudioKeyMap(void);

	void bfmeMerge(const LargeGroupAudioKeyMap &other);

private:
	void *m_bfmeData[3];
};
// Nothing defines this name; its pin is the five-byte ILT ?j_0001e84e@@YAXXZ
// (game/gen_small/thunks_014.cpp, matched gen-thunk, target 0x007d3ba0), so bind it there.
#pragma comment(linker, "/alternatename:??0LargeGroupAudioKeyMap@@QAE@XZ=?j_0001e84e@@YAXXZ")
// Nothing defines this name either; its pin is the five-byte ILT ?j_000181c9@@YAXXZ
// (game/gen_small/thunks_011.cpp, matched gen-thunk, target 0x007d4490).
#pragma comment(linker, "/alternatename:??1LargeGroupAudioKeyMap@@QAE@XZ=??1LGA_MemberObj@@QAE@XZ")

class LargeGroupAudioUpdateModuleData
{
public:
	static LargeGroupAudioKeyMap bfmeCollectRegisteredKeyMap(void);

private:
	void *m_bfmeVtable;
	unsigned int m_bfmeBaseValue;
	LargeGroupAudioKeyMap m_keys;
};

typedef LargeGroupAudioUpdateModuleData *LargeGroupAudioUpdateModuleDataPtr;
typedef _STL::_Rb_tree<LargeGroupAudioUpdateModuleDataPtr,
	LargeGroupAudioUpdateModuleDataPtr,
	_STL::_Identity<LargeGroupAudioUpdateModuleDataPtr>,
	_STL::less<LargeGroupAudioUpdateModuleDataPtr>,
	_STL::allocator<LargeGroupAudioUpdateModuleDataPtr> >
	LargeGroupAudioUpdateModuleDataRegistry;

// The 12-byte registry tree at VA 0x012EFFA0 is defined once as
// TheBfmeObject_00C6FE10 (LargeGroupAudioUpdateRegistryGlobal.cpp, data_rows.csv);
// this TU keeps its descriptive LGA_Global for that address-derived class.
class Gen_00C6FE10Target;
typedef Gen_00C6FE10Target LGA_Global;
extern LGA_Global TheBfmeObject_00C6FE10;

// The independently matched constructors insert `this` into the tree at
// 0x012EFFA0 and the matched destructor removes it.  Each node's object has the
// LargeGroupAudioKeyMap member at +0x08, proving both the owner and operation.
LargeGroupAudioKeyMap
LargeGroupAudioUpdateModuleData::bfmeCollectRegisteredKeyMap(void)
{
	LargeGroupAudioKeyMap result;
	typedef _STL::_Rb_tree_node<LargeGroupAudioUpdateModuleDataPtr> RegistryNode;
	_STL::_Rb_tree_node_base *end =
		*(_STL::_Rb_tree_node_base **)&TheBfmeObject_00C6FE10;
	RegistryNode *it = (RegistryNode *)end->_M_left;

	for (; it != end; it = (RegistryNode *)_STL::_Rb_global<bool>::_M_increment(it))
	{
		result.bfmeMerge(it->_M_value_field->m_keys);
	}

	return result;
}
