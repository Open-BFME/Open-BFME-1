// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/stlp_nodealloc /Iinputs/reference/shims/stringbaseascii /Iinputs/reference/shims/buildlistinfo /Iinputs/reference/shims/moduledata /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWLib /Igame/GameEngine/Source/GameLogic/Map
// stlport
// Retail RVA 0x0019E880: append a three-pointer inner vector to an int-keyed
// map of outer vectors at this+0x1C. Semantic owner is unproved.
// The 0x0019F1E0 caller supplies a key and vector by reference; the body
// witnesses the 16-byte tree node header and 12-byte inner-vector stride.
// Callee bodies independently establish: int tree find 0x195120;
// inner copy 0x1953B0; outer growth 0x19E030; pair construction 0x19E1A0;
// outer copy 0x197480; insertion 0x19E470; outer destruction 0x19D850.
// Keep make_pair visible but out of line: its non-escaping key reference
// lets MSVC reuse the incoming key slot for placement construction.
#define _STLP_NO_EXCEPTIONS 1
#define BFME_STLP_NODE_ALLOC 1
#include "PreRTS.h"
#include "Common/DataChunk.h"
#define protected public
#include "GameLogic/SidesList.h"
#undef protected
#include <map>
#include <vector>

// Retail inlines ~AsciiString at every scope exit and calls
// StringBase<char>::releaseBuffer (0x00887940) directly, never the
// 0x0005EE90 jmp body the out-of-line declaration would bind to.
inline AsciiString::~AsciiString() { ((StringBase<char> *)this)->releaseBuffer(); }
struct VectorPoint0019E880 { int words[3]; };
typedef _STL::vector<VectorPoint0019E880> Inner0019E880;
typedef _STL::vector<Inner0019E880> Outer0019E880;
typedef _STL::pair<int, Outer0019E880> Pair0019E880;
typedef _STL::map<int, Outer0019E880> Map0019E880;
namespace _STL {
template<> vector<Inner0019E880>::vector(const vector<Inner0019E880>&);
template<> vector<Inner0019E880>::~vector();
template<> __forceinline void vector<Inner0019E880>::push_back(const Inner0019E880& x) {
 if (_M_finish != _M_end_of_storage._M_data) {
   _Construct(_M_finish, x);
   ++_M_finish;
 } else { __false_type tag; _M_insert_overflow(_M_finish, x, tag, 1, true); }
}
template<> __declspec(noinline) Pair0019E880 make_pair(const int& key, const Outer0019E880& value) { return Pair0019E880(key, value); }
}
class MapVectorAppend0019E880 {
    unsigned char field_00[0x1c];
    Map0019E880 field_1c;
public:
    void append(int key, const Inner0019E880& value);
};
void MapVectorAppend0019E880::append(int key, const Inner0019E880& value) {
    Map0019E880::iterator it = field_1c.find(key);
    if (it != field_1c.end()) {
        it->second.push_back(value);
    } else {
        Outer0019E880 values;
        values.push_back(value);
        field_1c.insert(_STL::make_pair(key, values));
    }
}

typedef char InnerWidth0019E880[(sizeof(Inner0019E880)==12)?1:-1];
typedef char OuterWidth0019E880[(sizeof(Outer0019E880)==12)?1:-1];

// The point under the name its vector's matched _M_insert_overflow uses.
struct Rva00197EA0Element { int words[3]; };
typedef Rva00197EA0Element CastlePathPoint;

class Gen_00193D50;
class MapVectorAppend0019DE10 { public: void append(int key, const Gen_00193D50 &value); };

// Retail RVA 0x0019F1E0 (635 bytes): reads one side's record of a castle
// template chunk: a name key, its build entries, then (version 2 on) its
// paths of integer points.  BFME 2's counterpart is
// SidesList::parseCastleTemplateDataChunk (0x0032F664 there).  It stays in this
// file because retail keeps the path's vector pointers in registers across the
// calls, which needs the bodies of append and _M_insert_overflow in view.  For
// the same reason neither the point vector's copy constructor nor the outer
// _M_insert_overflow may be declared above without its body.
class BuildListsReader0019F1E0
{
public:
	bool read(DataChunkInput &input, DataChunkInfo *chunk);
};

bool BuildListsReader0019F1E0::read(DataChunkInput &input, DataChunkInfo *chunk)
{
	int key = input.readNameKey();
	BuildListInfo item;
	for (int entries = input.readInt(); entries > 0; --entries)
	{
		item.setBuildingName(input.readAsciiString());
		item.setTemplateName(input.readAsciiString());
		Coord3D pos;
		pos.x = input.readReal();
		pos.y = input.readReal();
		pos.z = input.readReal();
		Coord3D location;
		location.set(&pos);
		item.setLocation(location);
		item.setAngle(input.readReal());
		((MapVectorAppend0019DE10 *)this)->append(key, (const Gen_00193D50 &)item);
	}
	if (chunk->version >= 2)
	{
		for (int paths = input.readInt(); paths > 0; --paths)
		{
			int points = input.readInt();
			if (points)
			{
				_STL::vector<CastlePathPoint> path;
				for (int j = points; j > 0; --j)
				{
					CastlePathPoint point;
					point.words[0] = input.readInt();
					point.words[1] = input.readInt();
					point.words[2] = input.readInt();
					path.push_back(point);
				}
				((MapVectorAppend0019E880 *)this)->append(key, (const Inner0019E880 &)path);
			}
		}
	}
	return true;
}
