// cl: /DNDEBUG /DWIN32 /D_WINDOWS /DBFME_STLP_NODE_ALLOC /D_STLP_USE_STATIC_LIB /MD /EHsc /Iinputs/vendor/stlport /Iinputs/reference/shims/stlp_nodealloc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main
// stlport

#include "Common/STLTypedefs.h"
#include <hash_map>
#include <list>
#include <set>

extern "C" void __identifier("?rva00694700@@YGXPAVRva00694570@@@Z")();

struct Gen_t_006939d0_p12cd
{
	int words[3];
	Gen_t_006939d0_p12cd();
	Gen_t_006939d0_p12cd(const Gen_t_006939d0_p12cd &);
	~Gen_t_006939d0_p12cd();
	Gen_t_006939d0_p12cd &operator=(const Gen_t_006939d0_p12cd &);
};

struct Rva00694710TreeValue8
{
	int words[2];
};

typedef _STL::pair<const int, Gen_t_006939d0_p12cd> Rva00694710HashPair;
typedef _STL::hash_map<int, Gen_t_006939d0_p12cd, _STL::hash<int>,
	_STL::equal_to<int>, _STL::allocator<Rva00694710HashPair> > Rva00694710HashMap;

class Rva00694710AudioWorker
{
public:
	Rva00694710AudioWorker(void *context);

private:
	Rva00694710HashMap m_files;
	_STL::list<int> m_requests[3];
	_STL::set<Rva00694710TreeValue8> m_open;
	_STL::set<int> m_complete;
	int m_state38;
	int m_state3c;
	void *m_thread;
	unsigned char m_stop;
	void *m_context;
};

Rva00694710AudioWorker::Rva00694710AudioWorker(void *context)
	: m_files(), m_requests(), m_open(), m_complete()
{
	m_state38 = 0;
	m_state3c = 0;
	m_thread = 0;
	m_stop = 0;
	m_context = context;
	m_thread = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)__identifier("?rva00694700@@YGXPAVRva00694570@@@Z"),
		this, 0, NULL);
}
