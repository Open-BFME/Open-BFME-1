// cl: /O2 /Ob0


class Rva00592A10Resource
{
public:
	void destroy();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0003fa7b@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?destroy@Rva00592A10Resource@@QAEXXZ=?j_0003fa7b@@YAXXZ")
};

class Rva00592A10Owner
{
public:
	void reset();
	void stop();
	// Nothing defines this name; its pin is the five-byte ILT ?j_000193cb@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?stop@Rva00592A10Owner@@QAEXXZ=?j_000193cb@@YAXXZ")
	void finish();

private:
	bool m_active;
	volatile bool m_flag1;
	volatile bool m_flag2;
	char m_pad03;
	volatile int  m_index;
	Rva00592A10Resource * volatile m_first;
	Rva00592A10Resource * volatile m_second;
};

void Rva00592A10Owner::reset()
{
	if( m_active )
	{
		stop();
		m_active = false;
	}

	m_flag1 = false;
	m_flag2 = false;
	m_index = -1;

	Rva00592A10Resource *resource;
	resource = m_first;
	if( resource )
	{
		resource->destroy();
		::operator delete( resource );
	}
	m_first = 0;

	resource = m_second;
	if( resource )
	{
		resource->destroy();
		::operator delete( resource );
	}
	m_second = 0;

	finish();
}
