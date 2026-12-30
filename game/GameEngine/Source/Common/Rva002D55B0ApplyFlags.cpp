// cl: /DNDEBUG /MD /EHsc /O2 /Ob2

class BfmeStrF9
{
    char m_pad[4];
};


// The views below forward to the GeometryInfo members matched in
// game/Libraries/Source/geometry/Geometry.cpp.
class GeometryShape;
class AsciiString;
class GeometryInfo
{
public:
	void setFlag(const AsciiString &name, bool active);	// Geometry.cpp, 0x0087F9C0
};

class BfmeObjF9
{
public:
    void setFlag(const BfmeStrF9 &name, char flag) { ((GeometryInfo *)this)->setFlag(*(const AsciiString *)&name, *(const bool *)&flag); }
};

struct BfmeStrRangeF9
{
    BfmeStrF9 *m_begin;
    BfmeStrF9 *m_end;
};

class Rva002D55B0
{
public:
    void applyFlags(BfmeObjF9 *object, BfmeStrRangeF9 *range, char flag);
};

void Rva002D55B0::applyFlags(BfmeObjF9 *object, BfmeStrRangeF9 *range, char flag)
{
    for (BfmeStrF9 *it = range->m_begin; it != range->m_end; ++it)
        object->setFlag(*it, flag);
}
