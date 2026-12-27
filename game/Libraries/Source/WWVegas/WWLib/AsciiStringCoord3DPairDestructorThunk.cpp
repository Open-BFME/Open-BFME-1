// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/GameEngine/Source/Common/System /Igame/GameEngine/Include /Igame/GameEngine/Include/Precompiled /Igame/Libraries/Source/WWVegas/WWLib

class AsciiString;
struct Coord3D;

namespace _STL
{
template <class First, class Second>
class pair
{
public:
	~pair();
};

extern "C" void __identifier("?releaseBuffer@?$StringBase@D@@AAEXXZ")() throw(...);
class AsciiStringCoord3DPairDestructorShim
{
public:
	__forceinline void destroy()
	{
		union { void (*symbol)(); void (AsciiStringCoord3DPairDestructorShim::*member)(); } call;
		call.symbol = &__identifier("?releaseBuffer@?$StringBase@D@@AAEXXZ");
		(this->*call.member)();
	}
};

pair<AsciiString const, Coord3D>::~pair()
{
	((AsciiStringCoord3DPairDestructorShim *)this)->destroy();
}
}
