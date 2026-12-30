// cl: /DNDEBUG /DWIN32 /MD /D_STLP_USE_STATIC_LIB
// stlport
// STLport tree payload copy at retail 0x00754D00.

#include <map>
#include <new>
#include <string>

struct Gen_t_00770a90_k4
{
	_STL::string m_key;
};

struct Gen_t_00770a90_p12cd
{
	_STL::string m_value0;
	_STL::string m_value1;
	int m_value24;
	int m_value28;

	Gen_t_00770a90_p12cd()
	{
	}

	__forceinline Gen_t_00770a90_p12cd(const Gen_t_00770a90_p12cd &other)
		: m_value0(other.m_value0),
		  m_value1(other.m_value1),
		  m_value24(other.m_value24),
		  m_value28(other.m_value28)
	{
	}
};

typedef _STL::pair<const Gen_t_00770a90_k4, Gen_t_00770a90_p12cd>
	Gen00770A90Pair;

namespace _STL
{
	template<> struct pair<const Gen_t_00770a90_k4, Gen_t_00770a90_p12cd>
	{
		_STL::string m_key;
		_STL::string m_value0;
		_STL::string m_value1;
		int m_value24;
		int m_value28;

		__declspec(noinline) pair(const pair &other)
			: m_key(other.m_key),
			  m_value0(other.m_value0),
			  m_value1(other.m_value1),
			  m_value24(other.m_value24),
			  m_value28(other.m_value28)
		{
		}
	};
}

Gen00770A90Pair *copy_gen_pair(Gen00770A90Pair *result,
	const Gen00770A90Pair &other)
{
	return new (result) Gen00770A90Pair(other);
}

// Callers name this body from outside this file differently. A member wrapper would
// call the body and return, so the jump is written on the symbol itself.
extern "C" void __cdecl __identifier( "??0?$pair@$$CBUGen_t_00770a90_k4@@UGen_t_00770a90_p12cd@@@_STL@@QAE@ABU01@@Z" )();
// ??0S4Elem007746E0@@QAE@ABV0@@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??0S4Elem007746E0@@QAE@ABV0@@Z" )()
{
	__identifier( "??0?$pair@$$CBUGen_t_00770a90_k4@@UGen_t_00770a90_p12cd@@@_STL@@QAE@ABU01@@Z" )();
}
