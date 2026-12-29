// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /DBFME_STLP_NODE_ALLOC /Iinputs/reference/shims/stlp_nodealloc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /D_STLP_NO_EXCEPTIONS
// stlport
// Open-BFME7: the string-keyed map insert_unique of the ping thread (retail 0x0064C4C0,
// 292 bytes).  PingThread.cpp emits it one byte off because retail's tree insert passes
// the hint node twice to _M_insert (_BFME_RETAIL_TREE_INSERT_LAYOUT); the port TU cannot
// take the define without disturbing its other rows, so the instantiation lives here with
// the same include block.
#define _BFME_RETAIL_TREE_INSERT_LAYOUT
#define Matrix4x4 Matrix4  // BFME renamed it
#define _STLP_USE_STATIC_LIB
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include <winsock.h>	// This one has to be here. Prevents collisions with windsock2.h
#include "GameNetwork/GameSpy/PingThread.h"
#include "mutex.h"
#include "thread.h"
#include "Common/StackDump.h"
#include "Common/SubsystemInterface.h"

typedef _STL::map<_STL::string, int> Rva0064C4C0Map;
template _STL::pair<Rva0064C4C0Map::iterator, bool> Rva0064C4C0Map::_Rep_type::insert_unique(const Rva0064C4C0Map::value_type &);
// The hinted overload (retail 0x0064CBD0, 628 bytes): what map<string, int>::operator[]
// reaches through the ILT thunk at 0x0003AFEE. INIMapCache.cpp and MapUtil.cpp had
// claimed that body as three AsciiString-keyed instantiations; the comparator it calls
// through 0x0001C01C is less<basic_string<char>> (0x006455D0, an out-of-line
// basic_string operator<), not less<AsciiString> (0x00062FA0).
template Rva0064C4C0Map::iterator Rva0064C4C0Map::_Rep_type::insert_unique(Rva0064C4C0Map::iterator, const Rva0064C4C0Map::value_type &);
// Its map-level wrapper (retail 0x0064E5F0, 31 bytes): calls the hinted insert_unique
// through the same thunk, and was claimed twice under AsciiString names as well.
template Rva0064C4C0Map::iterator Rva0064C4C0Map::insert(Rva0064C4C0Map::iterator, const Rva0064C4C0Map::value_type &);
