// cl: /DNDEBUG /MD /EHsc
// The ILT at 0x0001FD3E tail-jumps to W3DRadar::~W3DRadar at 0x006C1780.
// The complete destructor is defined in W3DRadarDestructor.cpp.
class W3DRadar
{
public:
	virtual ~W3DRadar();
};

class Rva0001FD3E
{
public:
	~Rva0001FD3E();
};

Rva0001FD3E::~Rva0001FD3E()
{
	reinterpret_cast<W3DRadar *>(this)->W3DRadar::~W3DRadar();
}
