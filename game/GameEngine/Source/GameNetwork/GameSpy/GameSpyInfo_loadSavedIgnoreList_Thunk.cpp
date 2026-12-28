// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /DBFME_STLP_NODE_ALLOC /Iinputs/reference/shims/stlp_nodealloc /Iinputs/reference/shims/asciistringsetoutofline /Iinputs/reference/shims/psplayerstats /Iinputs/reference/shims/peerdefs /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Igame/Libraries/Source/WWVegas/WWLib
// stlport
#define Matrix4x4 Matrix4
#include "PreRTS.h"
#include "Common/IgnorePreferences.h"
#include "GameNetwork/GameSpy/PeerDefsImplementation.h"

// Retail's _Construct for this pair (76 B at 0x000A9EA0) is reached through the
// ILT at 0x0001C67A that symbols.csv pins this name to; the byte-true body is
// matched in game/gen_small/tgrid_101.cpp under its placeholder row. This TU's
// asciistringsetoutofline AsciiString view inlines the refcount copy and emits
// a different 34-byte shape under the same name. Declare the specialization
// without a body so this TU emits no copy; the name still resolves to the
// retail-shape copies the other map<int, AsciiString> TUs emit.
namespace _STL {
template <>
void _Construct<pair<const Int, AsciiString>, pair<const Int, AsciiString> >(
	pair<const Int, AsciiString> *, const pair<const Int, AsciiString> &);
template <>
_Rb_tree_node<pair<const Int, AsciiString> > *
_Rb_tree<Int, pair<const Int, AsciiString>, _Select1st<pair<const Int, AsciiString> >,
	less<Int>, allocator<pair<const Int, AsciiString> > >::_M_copy(
	_Rb_tree_node<pair<const Int, AsciiString> > *,
	_Rb_tree_node<pair<const Int, AsciiString> > *);
template <>
_Rb_tree_node<pair<const Int, AsciiString> > *
_Rb_tree<Int, pair<const Int, AsciiString>, _Select1st<pair<const Int, AsciiString> >,
	less<Int>, allocator<pair<const Int, AsciiString> > >::_M_create_node(
	const pair<const Int, AsciiString> &);
}

void GameSpyInfo::loadSavedIgnoreList()
{
	m_savedIgnoreMap.clear();
	IgnorePreferences preferences;
	m_savedIgnoreMap = preferences.getIgnores();
}
